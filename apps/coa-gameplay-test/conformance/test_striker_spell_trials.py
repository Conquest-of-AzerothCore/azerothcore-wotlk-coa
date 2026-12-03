from dataclasses import replace
import unittest

from compare import compare
from proc_avoided import striker_ids
from procs import (PROC_CHECK, STRIKER_SPELL_TRIALS, UNBLOCKED_DAMAGE, baseline_labels, proc_measurements, proc_plan,
                   proc_scenario, striker_spell_log_label)
from profile import DBC_DIR, load_class_file
from test_compare import Workspace, assert_step, constant_reader
from tooltip import Displayed

KNIGHT_CLASS_ID = 17
BULWARK = 801065
FIERCE_BLOW = 975011
STRIKER_ENTRY = 36
POWER_WORD_SHIELD = 17
ADDED = {'spell': FIERCE_BLOW, 'source': 'Fierce Blow replaces a striker swing and rolls the block handler'}
KEY = 'conformance-knight-of-xoroth-proc-801065-avoided-blocked-part-1'
SWINGS = 20000
BASELINE_SWINGS = 200
BASELINE_LOGS_PER_STRIKER = 2
LOGS_PER_STRIKER = 202


def bulwark_entry(blocked: bool = True, **changes) -> dict:
    entry = next(entry for entry in load_class_file(KNIGHT_CLASS_ID)['procs']
                 if entry['aura'] == BULWARK and entry['trigger'].get('block', False) is blocked)
    return {**entry, STRIKER_SPELL_TRIALS: ADDED, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class StrikerSpellTrialsPlanTest(unittest.TestCase):
    def setUp(self):
        self.knight = load_class_file(KNIGHT_CLASS_ID)

    def logs(self, steps: list[dict]) -> list[dict]:
        return [step for step in steps if step.get('metric') == 'spell_log_count' and step.get('spell') == FIERCE_BLOW]

    def test_a_blocked_entry_reads_every_strikers_logs_in_both_arms_and_guards_full_blocks(self):
        scenario, [expectation] = proc_scenario(self.knight, bulwark_entry())
        logs = self.logs(scenario['steps'])
        learn = next(index for index, step in enumerate(scenario['steps'])
                     if step['action'] == 'learn' and step.get('spell') == BULWARK)
        self.assertEqual(sorted(step['caster'] for step in logs), sorted(striker_ids(bulwark_entry()) * 2))
        self.assertTrue(all(step['target'] == 'caster' for step in logs))
        self.assertEqual(len([step for step in logs if scenario['steps'].index(step) < learn]), 10)
        model = expectation.model
        added = model[STRIKER_SPELL_TRIALS]
        self.assertEqual(model['readings'][0]['labels'][1:], added['logs'])
        self.assertEqual(model['baseline']['added_trials'][added['logs'][0]],
                         striker_spell_log_label(bulwark_entry(), 'striker', baseline=True))
        self.assertEqual(list(added['guard']), [UNBLOCKED_DAMAGE])
        [guard] = [step for step in scenario['steps'] if step.get('label') in added['guard'].values()]
        self.assertEqual((guard['metric'], guard['caster_entry'], guard['blocked']),
                         ('spell_damage_count', STRIKER_ENTRY, False))
        self.assertFalse([step for step in scenario['steps']
                          if step.get('metric') == 'spell_damage_max' and step.get('spell') == FIERCE_BLOW])
        self.assertIn('unblocked damage', expectation.rule)

    def test_an_attacked_entry_adds_every_log_without_a_block_guard(self):
        _, [expectation] = proc_scenario(self.knight, bulwark_entry(blocked=False))
        added = expectation.model[STRIKER_SPELL_TRIALS]
        self.assertEqual(added['guard'], {})
        self.assertEqual(expectation.model['readings'][0]['labels'][2:], added['logs'])
        self.assertNotIn('unblocked damage', expectation.rule)

    def test_without_the_key_the_scenario_reads_no_striker_spell(self):
        entry = {key: value for key, value in bulwark_entry().items() if key != STRIKER_SPELL_TRIALS}
        scenario, [expectation] = proc_scenario(self.knight, entry)
        self.assertFalse(self.logs(scenario['steps']))
        self.assertNotIn(STRIKER_SPELL_TRIALS, expectation.model)

    def test_the_key_is_refused_off_an_avoided_trigger_or_without_its_source(self):
        taken = next(entry for entry in self.knight['procs'] if entry['trigger']['action'] == 'taken_hit')
        for entry in ({**taken, STRIKER_SPELL_TRIALS: ADDED}, bulwark_entry(**{STRIKER_SPELL_TRIALS: {'spell': 1}}),
                      bulwark_entry(**{STRIKER_SPELL_TRIALS: [FIERCE_BLOW]}),
                      bulwark_entry(**{STRIKER_SPELL_TRIALS: {**ADDED, 'source': ' '}})):
            with self.assertRaises(ValueError):
                proc_plan(self.knight, entry)

    def test_a_blocked_entry_with_an_absorb_on_the_caster_is_refused(self):
        shield = {'spell': POWER_WORD_SHIELD, 'stacks': 1, 'source': 'absorb fixture'}
        with self.assertRaisesRegex(ValueError, 'absorb'):
            proc_plan(self.knight, bulwark_entry(attempt_auras=[shield]))
        proc_plan(self.knight, bulwark_entry(blocked=False, attempt_auras=[shield]))


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class StrikerSpellTrialsJudgeTest(unittest.TestCase):
    def setUp(self):
        self.workspace = Workspace()

    def tearDown(self):
        self.workspace.close()

    def judged(self, events: int, keyed: bool = True, unblocked: int | None = 0):
        entry = bulwark_entry()
        if not keyed:
            entry = {key: value for key, value in entry.items() if key != STRIKER_SPELL_TRIALS}
        _, [expectation] = proc_scenario(load_class_file(KNIGHT_CLASS_ID), entry)
        expectation = replace(expectation, model={**expectation.model, 'parts': 1})
        labels, held = proc_measurements(BULWARK), baseline_labels(BULWARK)
        trials = BASELINE_SWINGS + SWINGS
        steps = [assert_step(held['trials'], str(BASELINE_SWINGS)), assert_step(held['events'], '0'),
                 assert_step(labels['trials'], str(trials)), assert_step(labels['attempts'], str(trials)),
                 assert_step(f'{labels["trials"]} missed', '0'), assert_step(labels['events'], str(events)),
                 assert_step(labels['aura'], '1')]
        if keyed:
            for striker in striker_ids(entry):
                steps += [assert_step(striker_spell_log_label(entry, striker, baseline=True),
                                      str(BASELINE_LOGS_PER_STRIKER)),
                          assert_step(striker_spell_log_label(entry, striker), str(LOGS_PER_STRIKER))]
            guard = expectation.model[STRIKER_SPELL_TRIALS]['guard']
            if unblocked is not None:
                steps.append(assert_step(guard[UNBLOCKED_DAMAGE], str(unblocked)))
        self.workspace.scenario(KEY, 'proc', [expectation], steps=steps, spell=BULWARK, rank=BULWARK)
        manifest, results = self.workspace.manifest()
        verdicts = [verdict for verdict in compare(manifest, results, tooltips=constant_reader(
            Displayed('$h', 30.0, None, 'chance_pct'))) if verdict.check == PROC_CHECK]
        self.assertEqual(len(verdicts), 1)
        return verdicts[0]

    def test_blocked_fierce_blows_join_the_trials_and_the_rate_is_ok(self):
        verdict = self.judged(6600)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        self.assertAlmostEqual(verdict.measured, 6600 / 22000)

    def test_the_same_run_without_the_key_reads_the_inflated_rate_and_alerts(self):
        verdict = self.judged(6600, keyed=False)
        self.assertEqual(verdict.status, 'alert')
        self.assertAlmostEqual(verdict.measured, 6600 / 20000)

    def test_mutant_server_that_procs_more_often_alerts(self):
        self.assertEqual(self.judged(7260).status, 'alert')

    def test_full_and_partial_blocks_both_count_as_trials(self):
        verdict = self.judged(6600, unblocked=0)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        self.assertAlmostEqual(verdict.measured, 6600 / 22000)

    def test_one_unblocked_damaging_fierce_blow_leaves_the_rate_unmeasured(self):
        verdict = self.judged(6600, unblocked=1)
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn('not all blocked hits', verdict.explanation)

    def test_a_missing_guard_read_leaves_the_rate_unmeasured(self):
        self.assertEqual(self.judged(6600, unblocked=None).status, 'unmeasured')


if __name__ == '__main__':
    unittest.main()
