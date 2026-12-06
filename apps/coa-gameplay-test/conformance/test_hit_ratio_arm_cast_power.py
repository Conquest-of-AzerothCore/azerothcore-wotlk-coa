import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_class_file
from test_behaviours import FakeRun, base_verdict
import run

GUARDIAN_CLASS_ID = 18
CALCULATED_STRIKE = 705341
ENERGY_STRIKE = 705342
REPRISAL = 800316
TRIALS = 8


def energy_entry(**changes) -> dict:
    arm = {'auras': [[823764, 1], [504885, 1]], 'learn': [CALCULATED_STRIKE]}
    return {'spell': CALCULATED_STRIKE, 'name': 'Calculated Strike (705342 per hit at 100 over 50 Energy)',
            'kind': 'hit_ratio', 'label_suffix': 'energy', 'quote': 'for each Energy point you have',
            'expected': 2.0, 'observe_spell': ENERGY_STRIKE, 'cast_spell': REPRISAL, 'critical': False,
            'trials': TRIALS, 'restore_charges': True, 'control': {**arm, 'cast_power': 50},
            'treatment': {**arm, 'cast_power': 100}, **changes}


def observed_powers(steps: list[dict]) -> list[int]:
    powers, last = [], None
    for step in steps:
        if step['action'] == 'set_power':
            last = step['value']
        if step['action'] == 'cast' and step.get('spell') == REPRISAL:
            powers.append(last)
    return powers


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ArmCastPowerTests(unittest.TestCase):
    def built(self, entry: dict):
        return behaviour_scenario(load_class_file(GUARDIAN_CLASS_ID), entry)

    def test_each_arm_sets_its_own_power_before_every_observed_cast(self):
        scenario, expectations = self.built(energy_entry())
        run.validate(scenario)
        self.assertEqual(observed_powers(scenario['steps']), [50] * TRIALS + [100] * TRIALS)
        self.assertIn('power is set to 50 / 100 before every control / treatment observed cast',
                      scenario['contract'])
        [ratio] = [expectation for expectation in expectations if expectation.label.endswith(' energy')]
        hits = (100.0, 100.4, 99.6, 100.2, 99.8, 100.1, 99.9, 100.0)
        values = {}
        for arm, scale in (('control', 1.0), ('treatment', 2.0)):
            total = 0.0
            for trial, (total_label, count_label) in enumerate(ratio.model['reads'][arm]):
                total += scale * hits[trial - 1] if trial else 0.0
                values[total_label], values[count_label] = total, float(trial)
        verdict = judge_behaviour(base_verdict(ratio), FakeRun(values), ratio)
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.measured, 100.0)

    def test_without_arm_power_the_scenario_is_unchanged(self):
        plain = energy_entry(control={'auras': [[823764, 1], [504885, 1]]},
                             treatment={'auras': [[823764, 1], [504885, 1]], 'learn': [CALCULATED_STRIKE]},
                             cast_power=100)
        scenario, _ = self.built(plain)
        self.assertEqual(observed_powers(scenario['steps']), [100] * (2 * TRIALS))
        self.assertNotIn('before every control / treatment observed cast', scenario['contract'])

    def test_arm_power_in_one_arm_or_beside_the_entry_power_is_refused(self):
        for changes in ({'treatment': {'learn': [CALCULATED_STRIKE]}}, {'cast_power': 100},
                        {'treatment': {'cast_power': -1}}, {'treatment': {'cast_power': 1.5}}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.built(energy_entry(**changes))


if __name__ == '__main__':
    unittest.main()
