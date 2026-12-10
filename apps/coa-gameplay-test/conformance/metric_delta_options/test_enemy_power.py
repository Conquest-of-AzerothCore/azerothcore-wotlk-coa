import unittest

from behaviours import ENEMY_PLAYER, behaviour_scenario
from profile import DBC_DIR, load_class_file
import run


def spend_entry(**changes) -> dict:
    return {'spell': 707764, 'name': 'Spirit of Conflict (the enemy mage spends 15% more mana)',
            'kind': 'metric_delta', 'variant': 'enemy_spend', 'label_suffix': 'enemy_spend',
            'quote': 'Your spirit feeds on the clash of combat, increasing the resource costs of nearby enemies by '
                     '$s1%', 'trigger_spell': 707764, 'target': 'caster', 'enemy_player_race': 2,
            'enemy_player_class': 8, 'measure_actor': 'enemy', 'cast_in_before': False, 'enemy_casts': [10202],
            'enemy_casts_in_before': True, 'enemy_cast_wait_ms': 500, 'enemy_regeneration_off': True,
            'enemy_power': [0, 1000], 'metric': 'power', 'fields': {'power': 0}, 'before_expected': 734,
            'expected': 694.1, 'tolerance': 1, 'wait_ms': 1500, 'expire_ms': 500, **changes}


def power_steps(scenario: dict) -> list[int]:
    return [index for index, step in enumerate(scenario['steps'])
            if step['action'] == 'set_power' and step['actor'] == ENEMY_PLAYER]


def enemy_casts(scenario: dict) -> list[int]:
    return [index for index, step in enumerate(scenario['steps'])
            if step['action'] == 'cast' and step['actor'] == ENEMY_PLAYER]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class EnemyPowerTests(unittest.TestCase):
    def test_each_phase_sets_the_enemy_power_before_the_enemy_cast(self):
        scenario, _ = behaviour_scenario(load_class_file(12), spend_entry())
        run.validate(scenario)
        powers, casts = power_steps(scenario), enemy_casts(scenario)
        self.assertEqual(len(powers), 2)
        self.assertEqual(len(casts), 2)
        self.assertTrue(powers[0] < casts[0] < powers[1] < casts[1])
        self.assertEqual({(scenario['steps'][index]['power'], scenario['steps'][index]['value']) for index in powers},
                         {(0, 1000)})
        self.assertIn("enemy player's power 0 is set to 1000", scenario['contract'])

    def test_without_the_option_the_enemy_power_is_not_set(self):
        entry = spend_entry()
        del entry['enemy_power']
        scenario, _ = behaviour_scenario(load_class_file(12), entry)
        self.assertEqual(power_steps(scenario), [])
        self.assertNotIn('set_power fixture', scenario['contract'])

    def test_the_option_is_a_power_type_and_a_positive_value(self):
        for raw in ([0], [0, 0], [7, 100], [0, 10.5], (0, 100), 'mana', True):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(12), spend_entry(enemy_power=raw))

    def test_the_option_needs_enemy_casts_and_no_enemy_regeneration(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(12), spend_entry(enemy_casts=[], enemy_casts_in_before=False))
        entry = spend_entry()
        del entry['enemy_regeneration_off']
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(12), entry)


if __name__ == '__main__':
    unittest.main()
