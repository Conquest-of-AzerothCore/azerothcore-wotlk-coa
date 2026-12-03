import copy
import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, load_class_file
import run

LESSER_PESTILENCE = 300398


def entry(**changes) -> dict:
    found = next(entry for entry in load_class_file(17)['behaviours']
                 if entry['spell'] == LESSER_PESTILENCE and entry.get('label_suffix') == 'lesser_damage')
    return {**copy.deepcopy(found), **changes}


def pet_power_steps(scenario) -> list[int]:
    return [index for index, step in enumerate(scenario['steps']) if step['action'] == 'set_power' and step.get('pet')]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SummonedPetPowerTests(unittest.TestCase):
    def build(self, **changes):
        return behaviour_scenario(load_class_file(17), entry(**changes))

    def test_the_pet_power_is_set_after_the_last_setup_cast_and_before_the_trigger_in_both_phases(self):
        scenario, [expectation] = self.build(summoned_pet_power={'power': 0, 'value': 0})
        run.validate(scenario)
        steps = scenario['steps']
        powers = pet_power_steps(scenario)
        summons = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == 520661]
        triggers = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == 804786]
        self.assertEqual(len(powers), 2)
        for summon, power, trigger in zip(summons, powers, triggers):
            self.assertLess(summon, power)
            self.assertLess(power, trigger)
        self.assertEqual(steps[powers[0]], {'action': 'set_power', 'actor': 'caster', 'pet': True, 'power': 0,
                                            'value': 0})
        self.assertIn('current pet\'s power 0 is set to 0', scenario['contract'])
        self.assertEqual(expectation.model['summoned_pet_power'], {'power': 0, 'value': 0})

    def test_absent_leaves_the_scenario_unchanged(self):
        self.assertEqual(self.build(), self.build(summoned_pet_power=None))
        self.assertFalse(pet_power_steps(self.build()[0]))

    def test_the_option_is_refused_without_a_setup_cast(self):
        bare = {key: value for key, value in entry(summoned_pet_power={'power': 0, 'value': 0}).items()
                if key not in ('setup_casts', 'setup_target', 'setup_wait_ms', 'void_on_cast_failure')}
        with self.assertRaisesRegex(ValueError, 'needs setup_casts'):
            behaviour_scenario(load_class_file(17), bare)

    def test_the_option_is_refused_in_a_faulty_shape(self):
        for changes in ({'summoned_pet_power': {'power': 0}}, {'summoned_pet_power': {'power': 7, 'value': 0}},
                        {'summoned_pet_power': {'power': 0, 'value': -1}},
                        {'summoned_pet_power': {'power': True, 'value': 0}}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.build(**{'summoned_pet_power': {'power': 0, 'value': 0}, **changes})


if __name__ == '__main__':
    unittest.main()
