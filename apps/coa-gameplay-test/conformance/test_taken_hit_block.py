from dataclasses import replace
import unittest

from compare import compare
from procs import (FIERCE_BLOW, PROC_CHECK, TAKEN_HIT_BLOCK_GUARDS, entry_proc_label, proc_measurements, proc_plan,
                   proc_scenario)
from profile import DBC_DIR, load_class_file
from test_compare import Workspace, assert_step, constant_reader
from tooltip import Displayed

KNIGHT_CLASS_ID = 17
DEFIANCE = 92104
PROC_SPELL = 805966
STRIKE = 41394
STRIKER_ENTRY = 36
INTERNAL_COOLDOWN_MS = 3000
POWER_WORD_SHIELD = 17
TRIALS = 22000
KEY = 'conformance-knight-of-xoroth-proc-92104-blocked-part-1'


def defiance_entry(block: bool | None = True, **changes) -> dict:
    trigger = {'action': 'taken_hit', 'spell': STRIKE, 'striker_entry': STRIKER_ENTRY}
    if block is not None:
        trigger['block'] = block
    return {'aura': DEFIANCE, 'name': 'Defiance (blocked hits)', 'tooltip': 'seeded', 'chance_token': '$h',
            'band': True, 'trigger': trigger, 'trigger_text': 'blocking', 'event_metric': 'spell_cast_count',
            'proc_spell': PROC_SPELL, 'proc_spell_source': 'seeded', 'events_per_proc': 1, 'handler': 'seeded',
            'internal_cooldown_ms': INTERNAL_COOLDOWN_MS, **changes}


def with_procs(class_file: dict, *entries: dict) -> dict:
    return {**class_file, 'procs': list(entries)}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class TakenHitBlockPlanTest(unittest.TestCase):
    def setUp(self):
        self.knight = load_class_file(KNIGHT_CLASS_ID)

    def test_every_strike_follows_a_full_block_avoidance_and_the_trials_are_the_strike_logs(self):
        scenario, [expectation] = proc_scenario(self.knight, defiance_entry())
        steps = scenario['steps']
        strikes = [index for index, step in enumerate(steps)
                   if step['action'] == 'cast' and step.get('actor') == 'striker']
        self.assertTrue(strikes)
        for index in strikes:
            self.assertEqual({key: steps[index - 1].get(key) for key in ('action', 'dodge', 'parry', 'block')},
                             {'action': 'set_combat_avoidance', 'dodge': 0, 'parry': 0, 'block': 100})
        labels = proc_measurements(DEFIANCE)
        trials = next(step for step in steps if step.get('label') == labels['trials'])
        self.assertEqual((trials['metric'], trials['spell'], trials['caster'], trials['target']),
                         ('spell_log_count', STRIKE, 'striker', 'caster'))
        self.assertGreaterEqual(expectation.model['attempt_ms'], INTERNAL_COOLDOWN_MS)
        self.assertIn('spell_log_count', expectation.rule)

    def test_the_guards_read_unblocked_strikes_swings_and_fierce_blows_of_the_striker(self):
        scenario, [expectation] = proc_scenario(self.knight, defiance_entry())
        guards = expectation.model[TAKEN_HIT_BLOCK_GUARDS]
        reads = {step['label']: step for step in scenario['steps'] if step.get('label') in guards}
        self.assertEqual(len(reads), 3)
        unblocked, swings, fierce = (reads[label] for label in guards)
        self.assertEqual((unblocked['metric'], unblocked['spell'], unblocked['caster'], unblocked['blocked']),
                         ('spell_damage_count', STRIKE, 'striker', False))
        self.assertEqual((swings['metric'], swings['target']), ('melee_attacks_taken', 'striker'))
        self.assertEqual((fierce['metric'], fierce['spell'], fierce['caster']),
                         ('spell_log_count', FIERCE_BLOW, 'striker'))

    def test_without_block_the_scenario_is_unchanged(self):
        entry = defiance_entry(block=None)
        scenario, [expectation] = proc_scenario(self.knight, entry)
        self.assertFalse([step for step in scenario['steps'] if step['action'] == 'set_combat_avoidance'])
        trials = next(step for step in scenario['steps']
                      if step.get('label') == proc_measurements(DEFIANCE)['trials'])
        self.assertEqual(trials['metric'], 'spell_damage_count')
        self.assertNotIn(TAKEN_HIT_BLOCK_GUARDS, expectation.model)

    def test_a_block_entry_gets_its_own_label_and_leaves_the_unblocked_one_alone(self):
        plain, blocked = defiance_entry(block=None), defiance_entry()
        alone = entry_proc_label(with_procs(self.knight, plain), plain)
        self.assertEqual(entry_proc_label(with_procs(self.knight, plain, blocked), plain), alone)
        self.assertEqual(entry_proc_label(with_procs(self.knight, plain, blocked), blocked), f'{alone} blocked')

    def test_block_is_refused_off_taken_hit_with_stack_events_with_false_or_with_an_absorb(self):
        stacks = {'event_metric': 'aura_stacks', 'stack_aura': 800999, 'stack_set': 0, 'stack_per_cast': 0,
                  'baseline': True, 'stack_cap': 10,
                  'attempt_auras': [{'spell': 800999, 'stacks': 0, 'source': 'seeded'}]}
        shield = [{'spell': POWER_WORD_SHIELD, 'stacks': 1, 'source': 'absorb fixture'}]
        for entry, reason in ((defiance_entry(trigger={'action': 'cast', 'spell': STRIKE, 'block': True}), 'block'),
                              (defiance_entry(block=False), 'block'), (defiance_entry(**stacks), 'block'),
                              (defiance_entry(attempt_auras=shield), 'absorb')):
            with self.subTest(reason=reason), self.assertRaisesRegex(ValueError, reason):
                proc_plan(self.knight, entry)
        proc_plan(self.knight, defiance_entry(block=None, attempt_auras=shield))


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class TakenHitBlockJudgeTest(unittest.TestCase):
    def setUp(self):
        self.workspace = Workspace()

    def tearDown(self):
        self.workspace.close()

    def judged(self, events: int, guards: dict[int, float | None] | None = None):
        _, [expectation] = proc_scenario(load_class_file(KNIGHT_CLASS_ID), defiance_entry())
        expectation = replace(expectation, model={**expectation.model, 'parts': 1})
        labels = proc_measurements(DEFIANCE)
        steps = [assert_step(labels['trials'], str(TRIALS)), assert_step(labels['attempts'], str(TRIALS)),
                 assert_step(labels['events'], str(events)), assert_step(labels['aura'], '1')]
        for index, label in enumerate(expectation.model[TAKEN_HIT_BLOCK_GUARDS]):
            value = (guards or {}).get(index, 0)
            if value is not None:
                steps.append(assert_step(label, str(value)))
        self.workspace.scenario(KEY, 'proc', [expectation], steps=steps, spell=DEFIANCE, rank=DEFIANCE)
        manifest, results = self.workspace.manifest()
        verdicts = [verdict for verdict in compare(manifest, results, tooltips=constant_reader(
            Displayed('$h', 30.0, None, 'chance_pct'))) if verdict.check == PROC_CHECK]
        self.assertEqual(len(verdicts), 1)
        return verdicts[0]

    def test_blocked_strikes_at_the_stated_chance_are_ok(self):
        verdict = self.judged(6600)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        self.assertAlmostEqual(verdict.measured, 6600 / TRIALS)

    def test_mutant_server_that_procs_more_often_alerts(self):
        self.assertEqual(self.judged(7260).status, 'alert')

    def test_any_guard_above_zero_or_missing_leaves_the_rate_unmeasured(self):
        for index in range(3):
            for value in (1, None):
                with self.subTest(guard=index, value=value):
                    verdict = self.judged(6600, {index: value})
                    self.assertEqual(verdict.status, 'unmeasured')
                    self.assertIn('not all blocked hits', verdict.explanation)


if __name__ == '__main__':
    unittest.main()
