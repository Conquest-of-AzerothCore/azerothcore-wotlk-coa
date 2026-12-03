from dataclasses import replace
import unittest

from compare import compare
from procs import (CHANCE_REDUCTION, PROC_CHECK, baseline_labels, proc_measurements, proc_plan, proc_scenario)
from profile import DBC_DIR, load_class_file
from test_compare import Workspace, assert_step, constant_reader
from tooltip import Displayed

KNIGHT_CLASS_ID = 17
BLOODRIDER = 704964
LOSING_MOMENTUM = 805746
WARSTEED = 804703
PATH_OF_HELLFIRE = 804787
STRIKER_SPELL = 41394
REDUCTION_TOKEN = '$s1'
BASELINE_TRIALS = 20
TREATMENT_TRIALS = 4000
KEY = 'conformance-knight-of-xoroth-proc-704964-part-1'


def bloodrider_entry(**changes) -> dict:
    entry = {
        'aura': BLOODRIDER, 'name': 'Bloodrider', 'chance_token': REDUCTION_TOKEN, CHANCE_REDUCTION: True,
        'band': True, 'baseline': True,
        'trigger': {'action': 'taken_hit', 'spell': STRIKER_SPELL, 'striker_entry': 36},
        'trigger_text': 'from taking damage', 'event_metric': 'spell_cast_count', 'proc_spell': LOSING_MOMENTUM,
        'proc_spell_source': 'OnDamage casts Losing Momentum unless the keep roll passes', 'events_per_proc': 1,
        'attempt_auras': [{'spell': WARSTEED, 'stacks': 1, 'source': 'mounted'},
                          {'spell': PATH_OF_HELLFIRE, 'stacks': 1, 'source': 'a stack to lose'},
                          {'spell': LOSING_MOMENTUM, 'stacks': 0, 'source': 'no loss carried over'}],
        'handler': 'OnDamage', 'spell_proc': {}, 'internal_cooldown_ms': 0, **changes}
    return {key: value for key, value in entry.items() if value is not None}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ChanceReductionPlanTest(unittest.TestCase):
    def setUp(self):
        self.knight = load_class_file(KNIGHT_CLASS_ID)

    def test_the_event_rate_is_the_complement_of_the_absolute_reduction(self):
        _, [expectation] = proc_scenario(self.knight, bloodrider_entry())
        self.assertEqual(expectation.model['chance_pct'], 75.0)
        self.assertEqual(expectation.model['chance_kind'], 'percent')
        self.assertTrue(expectation.model[CHANCE_REDUCTION])
        self.assertEqual(expectation.model['baseline']['attempts'], BASELINE_TRIALS)
        self.assertIn('exactly one event per trial', expectation.rule)

    def test_without_the_key_the_percent_token_is_no_chance(self):
        with self.assertRaises(ValueError):
            proc_plan(self.knight, bloodrider_entry(chance_reduction=None))

    def test_the_key_is_refused_without_a_baseline_or_a_taken_hit_trigger(self):
        for changes in ({'baseline': None}, {'chance_reduction': 'yes'},
                        {'trigger': {'action': 'attack', 'spell': 0}}, {'events_per_proc': 2}):
            with self.assertRaises(ValueError):
                proc_plan(self.knight, bloodrider_entry(**changes))


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ChanceReductionJudgeTest(unittest.TestCase):
    def setUp(self):
        self.workspace = Workspace()

    def tearDown(self):
        self.workspace.close()

    def judged(self, treatment_events: int, baseline_events: int = BASELINE_TRIALS,
               baseline_trials: int = BASELINE_TRIALS):
        _, [expectation] = proc_scenario(load_class_file(KNIGHT_CLASS_ID), bloodrider_entry())
        expectation = replace(expectation, model={**expectation.model, 'parts': 1})
        labels, held = proc_measurements(BLOODRIDER), baseline_labels(BLOODRIDER)
        steps = [assert_step(held['trials'], str(baseline_trials)), assert_step(held['events'], str(baseline_events)),
                 assert_step(labels['trials'], str(baseline_trials + TREATMENT_TRIALS)),
                 assert_step(labels['events'], str(baseline_events + treatment_events)),
                 assert_step(labels['aura'], '1')]
        self.workspace.scenario(KEY, 'proc', [expectation], steps=steps, spell=BLOODRIDER, rank=BLOODRIDER)
        manifest, results = self.workspace.manifest()
        verdicts = [verdict for verdict in compare(manifest, results, tooltips=constant_reader(
            Displayed(REDUCTION_TOKEN, -25.0, 0, 'percent'))) if verdict.check == PROC_CHECK]
        self.assertEqual(len(verdicts), 1)
        return verdicts[0]

    def test_three_losses_in_four_strikes_with_one_loss_per_baseline_strike_is_ok(self):
        verdict = self.judged(3000)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        self.assertAlmostEqual(verdict.measured, 0.75)
        self.assertAlmostEqual(verdict.expected, 0.75)
        self.assertIn('exactly one event per trial in the 20 baseline trials', verdict.explanation)

    def test_mutant_server_that_ignores_the_reduction_alerts(self):
        self.assertEqual(self.judged(TREATMENT_TRIALS).status, 'alert')

    def test_mutant_server_that_keeps_at_the_reduction_instead_of_losing_alerts(self):
        self.assertEqual(self.judged(1000).status, 'alert')

    def test_mutant_baseline_that_keeps_stacks_without_the_passive_alerts(self):
        verdict = self.judged(3000, baseline_events=15)
        self.assertEqual(verdict.status, 'alert')
        self.assertAlmostEqual(verdict.measured, 0.75)
        self.assertEqual(verdict.expected, 1.0)

    def test_an_empty_baseline_arm_leaves_the_rate_unmeasured(self):
        self.assertEqual(self.judged(3000, baseline_events=0, baseline_trials=0).status, 'unmeasured')


if __name__ == '__main__':
    unittest.main()
