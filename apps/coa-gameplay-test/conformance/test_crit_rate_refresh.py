import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, load_fixture_class_file
from pathlib import Path
import sys

sys.path.append(str(Path(__file__).resolve().parents[1]))
import run

BRUTAL_SHOT = 570014
SKIRMISH = 802039
TRIALS = 6
ENTRY = {'spell': BRUTAL_SHOT, 'kind': 'crit_rate', 'name': 'Brutal Shot (guaranteed critical strike under Skirmish)',
         'variant': 'skirmish_crit', 'label_suffix': 'skirmish_crit',
         'quote': 'While Skirmish is active this ability is guaranteed to critically strike.',
         'expected': 100, 'treatment_share': 100, 'observe_spell': BRUTAL_SHOT, 'learn': [BRUTAL_SHOT],
         'control': {}, 'treatment': {'auras': [[SKIRMISH, 1]]}, 'trials': TRIALS, 'cast_power': 100,
         'dummy_distance': 15}
REFRESHED = {**ENTRY, 'treatment': {**ENTRY['treatment'], 'refresh': True}}


def aura_steps(steps: list[dict]) -> list[tuple[int, int]]:
    return [(index, step['stacks']) for index, step in enumerate(steps)
            if step['action'] == 'set_aura' and step['spell'] == SKIRMISH]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CritRateRefreshTests(unittest.TestCase):
    def built(self, entry: dict):
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        return scenario

    def test_a_refreshed_arm_removes_and_sets_its_aura_before_every_cast(self):
        scenario = self.built(REFRESHED)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == BRUTAL_SHOT]
        auras = aura_steps(steps)
        self.assertEqual([stacks for _, stacks in auras], [0, 1] * TRIALS + [0])
        self.assertEqual(len(casts), 2 * TRIALS)
        treatment_casts = casts[TRIALS:]
        for position, cast in enumerate(treatment_casts):
            removal, setting = auras[2 * position], auras[2 * position + 1]
            self.assertEqual((removal[1], setting[1]), (0, 1))
            self.assertLess(removal[0], setting[0])
            self.assertLess(setting[0], cast)
            self.assertGreater(removal[0], casts[position + TRIALS - 1])
        self.assertIn('treatment arm removes its auras before setting them for every cast', scenario['contract'])

    def test_without_the_field_the_aura_is_only_set_and_the_contract_is_unchanged(self):
        scenario = self.built(ENTRY)
        self.assertEqual([stacks for _, stacks in aura_steps(scenario['steps'])], [1] * TRIALS + [0])
        self.assertNotIn('removes its auras', scenario['contract'])
        self.assertEqual(self.built({**ENTRY, 'treatment': {**ENTRY['treatment'], 'refresh': False}}), scenario)

    def test_a_refresh_without_auras_or_not_a_boolean_is_refused(self):
        for arm, changes in (('control', {'refresh': True}), ('treatment', {'auras': [[SKIRMISH, 1]], 'refresh': 1})):
            with self.subTest(arm=arm):
                with self.assertRaises(ValueError):
                    behaviour_scenario(load_fixture_class_file(23), {**ENTRY, arm: changes})

    def test_other_kinds_refuse_the_field(self):
        entry = {**ENTRY, 'kind': 'hit_ratio', 'expected': 1.3, 'force_crit': 'ranged', 'critical': True}
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), {**entry, 'treatment': {'auras': [[SKIRMISH, 1]],
                                                                                   'refresh': True}})


if __name__ == '__main__':
    unittest.main()
