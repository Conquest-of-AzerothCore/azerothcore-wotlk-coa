from dataclasses import replace
import unittest

from compare import compare
from procs import (PROC_CHECK, TAKEN_HIT_BLOCK_GUARDS, VOLLEY_ICD, entry_proc_label, logged_volley_odds,
                   proc_measurements, proc_plan, proc_scenario, volley_odds)
from profile import DBC_DIR, load_class_file
from test_compare import Workspace, assert_step, constant_reader
from tooltip import Displayed

KNIGHT_CLASS_ID = 17
DEFIANCE = 92104
PESTILENT_RETALIATION = 704971
PROC_SPELL = 800443
STRIKE = 2816
STRIKER_ENTRY = 36
STRIKES = 10
VOLLEYS = 5
KEY = 'conformance-knight-of-xoroth-proc-92104-blocked-volley-part-1'


def defiance_entry(volley: dict | None = None, **changes) -> dict:
    entry = {'aura': DEFIANCE, 'name': 'Defiance (blocked hits)', 'tooltip': 'seeded', 'chance_token': '$h',
             'band': True, 'trigger': {'action': 'taken_hit', 'spell': STRIKE, 'striker_entry': STRIKER_ENTRY,
                                       'block': True},
             'trigger_text': 'blocking', 'event_metric': 'spell_cast_count', 'proc_spell': PROC_SPELL,
             'proc_spell_source': 'seeded', 'events_per_proc': 1, 'handler': 'seeded', 'internal_cooldown_ms': 3000}
    if volley is not None:
        entry[VOLLEY_ICD] = volley
    return {**entry, **changes}


def volley_entry(**volley) -> dict:
    return defiance_entry({'strikes': STRIKES, 'volleys': VOLLEYS, **volley})


def pestilent_entry(volleys: int) -> dict:
    return {**defiance_entry({'strikes': 20, 'volleys': volleys}), 'aura': PESTILENT_RETALIATION,
            'proc_spell': 801055, 'internal_cooldown_ms': 5000,
            'attempt_auras': [{'spell': 801054, 'stacks': 1, 'source': 'seeded'}]}


def with_procs(class_file: dict, *entries: dict) -> dict:
    return {**class_file, 'procs': list(entries)}


def strikes_of(steps: list[dict]) -> list[int]:
    return [index for index, step in enumerate(steps) if step['action'] == 'cast' and step.get('actor') == 'striker']


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class TakenHitVolleyPlanTest(unittest.TestCase):
    def setUp(self):
        self.knight = load_class_file(KNIGHT_CLASS_ID)

    def test_volleys_strike_together_and_wait_beyond_the_cooldown_before_each_read(self):
        scenario, [expectation] = proc_scenario(self.knight, volley_entry())
        steps = scenario['steps']
        strikes = strikes_of(steps)
        self.assertEqual(len(strikes), STRIKES * VOLLEYS)
        marks = expectation.model[VOLLEY_ICD]['marks']
        self.assertEqual(len(marks), VOLLEYS + 1)
        reads = [index for index, step in enumerate(steps) if step.get('label') == marks[0]['events']]
        self.assertLess(reads[0], strikes[0])
        for volley in range(VOLLEYS):
            first, last = strikes[volley * STRIKES], strikes[(volley + 1) * STRIKES - 1]
            self.assertFalse([step for step in steps[first:last] if step['action'] == 'wait'])
            self.assertEqual(steps[last + 1]['action'], 'wait')
            self.assertGreater(steps[last + 1]['ms'], 3000)
            events = steps[last + 2]
            self.assertEqual((events['label'], events['metric'], events['spell']),
                             (marks[volley + 1]['events'], 'spell_cast_count', PROC_SPELL))
            trials = steps[last + 3]
            self.assertEqual((trials['label'], trials['metric'], trials['caster']),
                             (marks[volley + 1]['trials'], 'spell_log_count', 'striker'))
        self.assertTrue(expectation.model[TAKEN_HIT_BLOCK_GUARDS])
        self.assertEqual((expectation.model['part_attempts'], expectation.model['parts']), (VOLLEYS, 1))
        self.assertIn('q^V', expectation.rule)

    def test_inside_volleys_follow_each_volley_within_the_cooldown(self):
        scenario, [expectation] = proc_scenario(self.knight, volley_entry(inside_ms=1500))
        steps = scenario['steps']
        strikes = strikes_of(steps)
        self.assertEqual(len(strikes), 2 * STRIKES * VOLLEYS)
        marks = expectation.model[VOLLEY_ICD]['marks']
        self.assertEqual([mark['inside'] for mark in marks[1:3]], [False, True])
        self.assertEqual(steps[strikes[STRIKES - 1] + 1], {'action': 'wait', 'label': 'volley 1 inside the cooldown',
                                                         'ms': 1500})
        self.assertLess(expectation.model[VOLLEY_ICD]['window_ms'], 3000)

    def test_the_volley_entry_has_its_own_label_and_leaves_the_rate_entry_alone(self):
        rate, volley = defiance_entry(), volley_entry()
        alone = entry_proc_label(with_procs(self.knight, rate), rate)
        self.assertEqual(entry_proc_label(with_procs(self.knight, rate, volley), rate), alone)
        self.assertEqual(entry_proc_label(with_procs(self.knight, rate, volley), volley), f'{alone} volley')
        scenario, _ = proc_scenario(self.knight, rate)
        self.assertNotIn('volley', scenario['contract'])

    def test_sizing_follows_the_contract_formula(self):
        odds = volley_odds(5, 20, 30)
        self.assertAlmostEqual(odds['per_volley_at_most_one'], 0.95 ** 20 + 20 * 0.05 * 0.95 ** 19)
        self.assertLess(odds['all_at_most_one'], 1e-3)
        self.assertEqual(proc_plan(self.knight, pestilent_entry(23)).scheduled, 23)
        with self.assertRaisesRegex(ValueError, 'both must be under'):
            proc_plan(self.knight, pestilent_entry(22))

    def test_the_volley_key_is_refused_outside_its_shape(self):
        refused = (volley_entry(strikes=1), defiance_entry({'strikes': 10}), volley_entry(inside_ms=0),
                   volley_entry(extra=1), defiance_entry({'strikes': 10, 'volleys': 5}, internal_cooldown_ms=0),
                   defiance_entry({'strikes': 10, 'volleys': 5}, baseline=True),
                   defiance_entry({'strikes': 10, 'volleys': 5}, trigger={'action': 'cast', 'spell': STRIKE}),
                   volley_entry(inside_ms=2900), volley_entry(volleys=2), volley_entry(strikes=200),
                   volley_entry(logged_trials=False), volley_entry(logged_trials=1))
        for entry in refused:
            with self.subTest(volley=entry.get(VOLLEY_ICD), trigger=entry['trigger']['action']), \
                    self.assertRaises(ValueError):
                proc_plan(self.knight, entry)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class TakenHitVolleyJudgeTest(unittest.TestCase):
    def judged(self, events: list[int], trials: list[int] | None = None, guard: float = 0, inside: bool = False,
               logged: bool = False):
        entry = volley_entry(**({'inside_ms': 1500} if inside else {}), **({'logged_trials': True} if logged else {}))
        _, [expectation] = proc_scenario(load_class_file(KNIGHT_CLASS_ID), entry)
        expectation = replace(expectation, model={**expectation.model, 'parts': 1})
        marks = expectation.model[VOLLEY_ICD]['marks']
        trials = trials or [STRIKES] * (len(marks) - 1)
        steps, total_events, total_trials = [], 0, 0
        for mark, (count, logged) in zip(marks, [(0, 0)] + list(zip(events, trials))):
            total_events, total_trials = total_events + count, total_trials + logged
            steps += [assert_step(mark['events'], str(total_events)), assert_step(mark['trials'], str(total_trials))]
        steps += [assert_step(label, str(guard)) for label in expectation.model[TAKEN_HIT_BLOCK_GUARDS]]
        steps.append(assert_step(proc_measurements(DEFIANCE)['aura'], '1'))
        workspace = Workspace()
        self.addCleanup(workspace.close)
        workspace.scenario(KEY, 'proc', [expectation], steps=steps, spell=DEFIANCE, rank=DEFIANCE)
        manifest, results = workspace.manifest()
        verdicts = [verdict for verdict in compare(manifest, results, tooltips=constant_reader(
            Displayed('$h', 30.0, None, 'chance_pct'))) if verdict.check == PROC_CHECK]
        self.assertEqual(len(verdicts), 1)
        return verdicts[0]

    def test_seeded_volleys_with_at_most_one_event_are_ok(self):
        verdict = self.judged([1, 0, 1, 1, 0])
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        self.assertEqual((verdict.measured, verdict.expected), (1.0, 1.0))

    def test_mutant_server_without_the_cooldown_alerts(self):
        verdict = self.judged([1, 3, 1, 2, 0])
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('more than 1 event', verdict.explanation)

    def test_mutant_server_that_never_procs_alerts(self):
        self.assertEqual(self.judged([0, 0, 0, 0, 0]).status, 'alert')

    def test_an_inside_volley_after_an_event_must_stay_silent(self):
        self.assertEqual(self.judged([1, 0, 0, 1, 1, 0, 0, 0, 1, 0], inside=True).status, 'ok')
        verdict = self.judged([1, 1, 0, 1, 1, 0, 0, 0, 1, 0], inside=True)
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('inside the cooldown', verdict.explanation)

    def test_a_short_volley_or_an_unblocked_hit_is_unmeasured(self):
        self.assertEqual(self.judged([1, 0, 1, 1, 0], trials=[10, 9, 10, 10, 10]).status, 'unmeasured')
        self.assertEqual(self.judged([1, 0, 1, 1, 0], guard=1).status, 'unmeasured')


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class TakenHitVolleyLoggedTrialsTest(unittest.TestCase):
    SHORT = [10, 8, 9, 10, 8]
    judged = TakenHitVolleyJudgeTest.judged

    def test_the_key_changes_only_the_judge_rule_and_its_model_flag(self):
        knight = load_class_file(KNIGHT_CLASS_ID)
        plain, [plain_expectation] = proc_scenario(knight, volley_entry())
        logged, [logged_expectation] = proc_scenario(knight, volley_entry(logged_trials=True))
        self.assertEqual(plain['steps'], logged['steps'])
        self.assertNotIn('logged_trials', plain_expectation.model[VOLLEY_ICD])
        self.assertIs(logged_expectation.model[VOLLEY_ICD]['logged_trials'], True)
        self.assertIn('judged on the trials it logged', logged_expectation.rule)
        self.assertNotIn('judged on the trials it logged', plain_expectation.rule)

    def test_logged_odds_follow_the_per_volley_formula(self):
        odds = logged_volley_odds(30, [10, 8, 0])
        self.assertAlmostEqual(odds['all_at_most_one'], (0.7 ** 10 + 10 * 0.3 * 0.7 ** 9)
                               * (0.7 ** 8 + 8 * 0.3 * 0.7 ** 7))
        self.assertAlmostEqual(odds['silent'], 0.7 ** 18)
        self.assertEqual(logged_volley_odds(30, [10] * VOLLEYS)['all_at_most_one'],
                         volley_odds(30, STRIKES, VOLLEYS)['all_at_most_one'])

    def test_seeded_short_volleys_are_judged_on_their_logged_trials(self):
        verdict = self.judged([1, 0, 1, 1, 0], trials=self.SHORT, logged=True)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        self.assertIn('45 logged trials', verdict.explanation)
        self.assertEqual(self.judged([1, 0, 1, 1, 0], trials=[10, 0, 10, 10, 10], logged=True).status, 'ok')

    def test_mutant_without_the_cooldown_alerts_on_short_volleys(self):
        verdict = self.judged([1, 2, 1, 0, 1], trials=self.SHORT, logged=True)
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('more than 1 event', verdict.explanation)
        self.assertEqual(self.judged([0, 0, 0, 0, 0], trials=self.SHORT, logged=True).status, 'alert')

    def test_too_few_logged_trials_or_a_foreign_count_is_unmeasured(self):
        verdict = self.judged([1, 0, 1, 1, 0], trials=[10, 2, 2, 2, 2], logged=True)
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn('both must be under', verdict.explanation)
        self.assertEqual(self.judged([1, 0, 1, 1, 0], trials=[10, 11, 10, 10, 10], logged=True).status, 'unmeasured')


if __name__ == '__main__':
    unittest.main()
