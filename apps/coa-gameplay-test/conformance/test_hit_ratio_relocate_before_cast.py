import sys
import unittest
from pathlib import Path

from behaviours import behaviour_scenario
from profile import DBC_DIR, load_class_file

sys.path.append(str(Path(__file__).resolve().parents[1]))
import run

GUARDIAN_CLASS_ID = 18
BATTLE_RUSH = 501548
STEP_BACK_YD = -10.0


def battle_rush_entry(**changes) -> dict:
    found = next(item for item in load_class_file(GUARDIAN_CLASS_ID)['behaviours']
                 if item.get('kind') == 'hit_ratio' and item['spell'] == BATTLE_RUSH
                 and item.get('variant') == 'ap_slope')
    return {**found, **changes}


def without_relocation(entry: dict) -> dict:
    return {key: value for key, value in entry.items() if key != 'relocate_before_cast'}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class RelocateBeforeCastTests(unittest.TestCase):
    def built(self, entry: dict):
        return behaviour_scenario(load_class_file(GUARDIAN_CLASS_ID), entry)

    def test_the_caster_steps_back_right_before_every_observed_cast(self):
        scenario, _ = self.built(battle_rush_entry())
        run.validate(scenario)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast'
                 and step['spell'] == BATTLE_RUSH]
        relocations = [index for index, step in enumerate(steps) if step['action'] == 'relocate']
        self.assertEqual(len(relocations), len(casts))
        self.assertEqual({(steps[index]['actor'], steps[index]['dx']) for index in relocations},
                         {('caster', STEP_BACK_YD)})
        for relocation, cast in zip(relocations, casts):
            self.assertLess(relocation, cast)
            self.assertFalse([step for step in steps[relocation + 1:cast]
                              if step['action'] in ('cast', 'relocate', 'wait')])
        self.assertIn('the caster is moved -10 yd along x from where it stands', scenario['contract'])

    def test_without_the_option_the_scenario_is_the_plain_one_plus_the_relocations(self):
        scenario, _ = self.built(battle_rush_entry())
        plain, _ = self.built(without_relocation(battle_rush_entry()))
        self.assertFalse([step for step in plain['steps'] if step['action'] == 'relocate'])
        self.assertEqual([step for step in scenario['steps'] if step['action'] != 'relocate'], plain['steps'])
        self.assertNotIn('yd along x from where it stands', plain['contract'])

    def test_the_option_is_refused_outside_its_shape(self):
        for raw in ({'dx': 0}, {'dx': 20.5}, {'dx': -21}, {'dx': True}, {'dx': '5'}, {'dy': 5}, {'dx': 5, 'dy': 1},
                    5, 'back'):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                self.built(battle_rush_entry(relocate_before_cast=raw))
        for changes in ({'swing_hand': 0}, {'caster': 'ally'}, {'second_hit_expected': 1.0}):
            with self.subTest(changes=changes), self.assertRaisesRegex(ValueError, 'relocate_before_cast'):
                self.built(battle_rush_entry(**changes))
        with self.assertRaisesRegex(ValueError, 'SPELL_EFFECT_CHARGE'):
            self.built(battle_rush_entry(cast_spell=500258))


if __name__ == '__main__':
    unittest.main()
