import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, load_class_file
import run

LUNAR_LANCE = 801132
CRIT_LANCE = {'spell': 706572, 'kind': 'hit_ratio', 'name': "Tyrande's Guidance (Lunar Lance critical damage +15%)",
              'label_suffix': 'crit_lance',
              'quote': 'Increases the critical damage dealt by Starfire Shot and Lunar Lance by $s1%.',
              'observe_spell': LUNAR_LANCE, 'cast_power': 2000, 'dummy_distance': 20, 'cast_wait_ms': 3500,
              'target_auras': [[804378, 1]], 'critical': True, 'control': {'auras': [[823764, 1]]},
              'treatment': {'auras': [[823764, 1], [706572, 1]]}, 'trials': 2, 'expected': 1.15}
RATINGS = ('melee_crit_rating', 'ranged_crit_rating', 'spell_crit_rating')


def ratings(scenario: dict) -> dict:
    return {name: value for name, value in scenario['players'][0].items() if name in RATINGS}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class HitRatioWeaponCritTests(unittest.TestCase):
    def built(self, **changes):
        return behaviour_scenario(load_class_file(26), {**CRIT_LANCE, **changes})

    def test_a_weapon_crit_forces_the_melee_and_ranged_crit_ratings(self):
        scenario, _ = self.built(force_crit='weapon')
        run.validate(scenario, run.SIMULATED_CLOCK)
        self.assertEqual(ratings(scenario), {'melee_crit_rating': 100000, 'ranged_crit_rating': 100000})
        self.assertIn('melee_crit_rating and ranged_crit_rating 100000', scenario['contract'])

    def test_mutant_a_spell_crit_leaves_the_weapon_ratings_unforced(self):
        scenario, _ = self.built(force_crit='spell')
        self.assertEqual(ratings(scenario), {'spell_crit_rating': 100000})
        self.assertNotIn('ranged_crit_rating', scenario['contract'])

    def test_the_readings_match_the_single_rating_build(self):
        weapon, weapon_expectations = self.built(force_crit='weapon')
        ranged, ranged_expectations = self.built(force_crit='ranged')
        self.assertEqual(weapon['steps'], ranged['steps'])
        self.assertEqual(weapon_expectations, ranged_expectations)

    def test_an_unknown_force_crit_is_refused(self):
        with self.assertRaisesRegex(ValueError, "force_crit 'arcane' is not one of"):
            self.built(force_crit='arcane')


if __name__ == '__main__':
    unittest.main()
