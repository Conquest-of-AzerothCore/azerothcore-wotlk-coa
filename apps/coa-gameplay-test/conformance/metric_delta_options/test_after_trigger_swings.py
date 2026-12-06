import unittest

from behaviours import BEHAVIOUR_METRIC_DELTA, behaviour_scenario
from compare import Verdict
from metric_delta_options.after_trigger_swings import parse, verdict
from profile import CASTER, DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun

SWINGS = {'ms': 11500, 'min_swings': 4}


def reverberations_entry(**changes) -> dict:
    return {'spell': 520650, 'name': 'Reverberations (three swings after Ram)', 'kind': 'metric_delta',
            'label_suffix': 'swing_charges', 'quote': 'Casting Ram now causes your next 3 melee attacks',
            'trigger_spell': 573211, 'gate_spell': 520650, 'target': 'dummy', 'metric': 'spell_damage_count',
            'fields': {'spell': 520651}, 'before_expected': 0, 'expected': 3, 'expected_gain': 3, 'tolerance': 0,
            'wait_ms': 500, 'expire_ms': 2000, 'cast_power': 100, 'after_trigger_swings': SWINGS, **changes}


def base_verdict() -> Verdict:
    return Verdict(label='520650 behaviour_metric_delta swing_charges', status='ok', measured=3.0, expected=3.0,
                   low=3.0, high=3.0, explanation='base', scenario='s', spell_id=520650, rank_id=520650,
                   check=BEHAVIOUR_METRIC_DELTA, build='a' * 64)


SWING_MODEL = {'min_swings': 4, 'witness': {'before': ['b start', 'b end'], 'after': ['a start', 'a end']}}


class AfterTriggerSwingsUnitTests(unittest.TestCase):
    def test_parse_accepts_a_window_and_a_least_count(self):
        self.assertEqual(parse({'ms': 100, 'min_swings': 1, 'delay_ms': 0}).ms, 100)
        self.assertEqual(parse(SWINGS).delay_ms, 0)

    def test_parse_refuses_bad_windows_and_counts(self):
        for bad in ({'ms': 99, 'min_swings': 1}, {'ms': 30001, 'min_swings': 1}, {'ms': 1000, 'min_swings': 0},
                    {'ms': 1000}, {'ms': 1000, 'min_swings': 1, 'delay_ms': -1}, {'ms': True, 'min_swings': 1},
                    {'ms': 1000, 'min_swings': 1, 'actor': 'ally'}, [1000, 1]):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                parse(bad)

    def test_enough_swings_in_both_phases_keep_the_verdict(self):
        judged = verdict(base_verdict(), FakeRun({'b start': 0, 'b end': 5, 'a start': 5, 'a end': 10}), SWING_MODEL)
        self.assertEqual(judged.status, 'ok')
        self.assertIn('swung 5 and 5 times', judged.explanation)

    def test_too_few_swings_or_a_missing_read_void_the_trial(self):
        for values in ({'b start': 0, 'b end': 5, 'a start': 5, 'a end': 8},
                       {'b start': 0, 'b end': 3, 'a start': 3, 'a end': 8},
                       {'b start': 0, 'b end': 5, 'a start': 5}):
            with self.subTest(values=values):
                self.assertEqual(verdict(base_verdict(), FakeRun(values), SWING_MODEL).status, 'unmeasured')


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AfterTriggerSwingsScenarioTests(unittest.TestCase):
    def test_the_caster_swings_after_the_trigger_of_both_phases(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(18), reverberations_entry())
        run.validate(scenario)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == 573211]
        attacks = [index for index, step in enumerate(steps) if step['action'] == 'attack']
        labels = [step.get('label') for step in steps]
        before, after = labels.index(expectation.model['before_label']), labels.index(expectation.model['after_label'])
        self.assertEqual(len(casts), 2)
        self.assertEqual(len(attacks), 2)
        self.assertTrue(casts[0] < attacks[0] < before < casts[1] < attacks[1] < after)
        for index in attacks:
            self.assertEqual(steps[index], {'action': 'attack', 'actor': CASTER, 'target': 'dummy'})
            self.assertEqual(steps[index + 1], {'action': 'wait', 'label': 'the caster swings at the dummy',
                                                'ms': 11500})
            self.assertEqual(steps[index + 2], {'action': 'stop_attack', 'actor': CASTER})
            self.assertEqual((steps[index - 1]['metric'], steps[index + 3]['metric']),
                             ('melee_attack_count', 'melee_attack_count'))
        witness = expectation.model['after_trigger_swings']['witness']
        self.assertEqual(witness['before'], [steps[attacks[0] - 1]['label'], steps[attacks[0] + 3]['label']])
        self.assertEqual(witness['after'], [steps[attacks[1] - 1]['label'], steps[attacks[1] + 3]['label']])
        self.assertIn('fewer than 4 swings voids the trial', scenario['contract'])

    def test_a_delay_waits_before_the_first_witness(self):
        scenario, _ = behaviour_scenario(load_class_file(18),
                                         reverberations_entry(after_trigger_swings={**SWINGS, 'delay_ms': 700}))
        steps = scenario['steps']
        attacks = [index for index, step in enumerate(steps) if step['action'] == 'attack']
        self.assertEqual(steps[attacks[0] - 2], {'action': 'wait', 'label': 'before the caster swings', 'ms': 700})

    def test_without_the_option_the_caster_does_not_attack(self):
        entry = {key: value for key, value in reverberations_entry().items() if key != 'after_trigger_swings'}
        scenario, [expectation] = behaviour_scenario(load_class_file(18), entry)
        self.assertFalse(any(step['action'] in ('attack', 'stop_attack') for step in scenario['steps']))
        self.assertNotIn('after_trigger_swings', expectation.model)

    def test_refused_shapes(self):
        for changes in ({'cast_in_before': False}, {'gate_timing': 'start', 'trigger_only_after': True},
                        {'target': 'caster'}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(18), reverberations_entry(**changes))


if __name__ == '__main__':
    unittest.main()
