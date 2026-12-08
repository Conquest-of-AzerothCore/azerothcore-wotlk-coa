import sys
import unittest
from pathlib import Path

from behaviours import behaviour_scenario
import hit_ratio_swing_cast
import hit_ratio_void
from profile import DBC_DIR, load_class_file

sys.path.append(str(Path(__file__).resolve().parents[1]))
import run

BARBARIAN_CLASS_ID = 12
BLOODY_FIGHTER = 705167
BRUTAL_SWING = 501001
SMASH = 501034
TRIALS = 3


def swing_entry(**changes) -> dict:
    found = next(item for item in load_class_file(BARBARIAN_CLASS_ID)['behaviours']
                 if item.get('kind') == 'hit_ratio' and item['spell'] == BLOODY_FIGHTER
                 and item.get('label_suffix') == 'smash_crit')
    entry = {key: value for key, value in found.items() if key != 'observe_spell'}
    entry.update({'label_suffix': 'brutal_swing_crit', 'swing_hand': 0, 'metric': 'spell_damage_total',
                  'swing_cast': BRUTAL_SWING, 'trials': TRIALS, 'parts': 1})
    entry.update(changes)
    return entry


def without_swing_cast(entry: dict) -> dict:
    plain = {key: value for key, value in entry.items() if key != 'swing_cast'}
    return {**plain, 'metric': 'melee_damage_total'}


class ParseTests(unittest.TestCase):
    def test_absent_is_none(self):
        self.assertIsNone(hit_ratio_swing_cast.parse({'spell': 1, 'swing_hand': 0}))

    def test_a_spell_id_on_a_main_hand_swing_entry_is_kept(self):
        self.assertEqual(hit_ratio_swing_cast.parse({'spell': 1, 'swing_hand': 0, 'swing_cast': BRUTAL_SWING}),
                         BRUTAL_SWING)

    def test_a_malformed_value_or_another_hand_is_refused(self):
        for entry in ({'swing_cast': 0, 'swing_hand': 0}, {'swing_cast': True, 'swing_hand': 0},
                      {'swing_cast': '501001', 'swing_hand': 0}, {'swing_cast': BRUTAL_SWING, 'swing_hand': 1},
                      {'swing_cast': BRUTAL_SWING}):
            with self.subTest(entry=entry), self.assertRaises(ValueError):
                hit_ratio_swing_cast.parse({'spell': 1, **entry})

    def test_trials_without_a_hit_are_not_counted(self):
        self.assertEqual(hit_ratio_swing_cast.landed([3.0, 0.0, 5.0, 1.0], [1.0, 0.0, 1.0, 1.0]),
                         ([3.0, 5.0, 1.0], [1.0, 1.0, 1.0]))


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SwingCastScenarioTests(unittest.TestCase):
    def built(self, entry: dict):
        return behaviour_scenario(load_class_file(BARBARIAN_CLASS_ID), entry)

    def test_every_swing_is_preceded_by_the_next_swing_cast(self):
        scenario, _ = self.built(swing_entry())
        run.validate(scenario)
        steps = scenario['steps']
        attacks = [index for index, step in enumerate(steps) if step['action'] == 'attack']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast']
        self.assertEqual(len(attacks), 2 * TRIALS)
        self.assertEqual(len(casts), len(attacks))
        for cast, attack in zip(casts, attacks):
            self.assertEqual(steps[cast]['spell'], BRUTAL_SWING)
            self.assertEqual(steps[cast]['target'], 'dummy')
            self.assertLess(cast, attack)
            self.assertEqual([step['action'] for step in steps[cast + 1:attack]], ['wait'])
        self.assertIn({'action': 'learn', 'actor': 'caster', 'spell': BRUTAL_SWING}, steps)

    def test_the_arms_read_the_spell_hits_of_the_swing_cast(self):
        scenario, [expectation] = self.built(swing_entry())
        reads = [step for step in scenario['steps'] if step['action'] == 'assert'
                 and step['label'].startswith(f'{BLOODY_FIGHTER} behaviour_hit_ratio brutal_swing_crit')]
        self.assertTrue(reads)
        self.assertEqual({(step['metric'], step['spell'], step['target']) for step in reads},
                         {('spell_damage_count', BRUTAL_SWING, 'dummy')})
        self.assertFalse([step for step in reads if 'hand' in step or 'glancing' in step])
        self.assertEqual(expectation.model[hit_ratio_swing_cast.NAME], BRUTAL_SWING)
        self.assertTrue(expectation.model[hit_ratio_void.NAME])
        self.assertEqual(expectation.rank_id, BRUTAL_SWING)
        self.assertIn(hit_ratio_swing_cast.contract(BRUTAL_SWING, 'dummy'), scenario['contract'])
        self.assertIn(hit_ratio_void.CONTRACT, scenario['contract'])

    def test_without_the_field_the_swing_entry_reads_melee_hits_and_casts_nothing(self):
        scenario, [expectation] = self.built(without_swing_cast(swing_entry()))
        self.assertFalse([step for step in scenario['steps'] if step['action'] == 'cast'])
        self.assertNotIn(hit_ratio_swing_cast.NAME, expectation.model)
        self.assertNotIn(hit_ratio_void.NAME, expectation.model)
        self.assertNotIn('before every swing the caster casts', scenario['contract'])

    def test_a_spell_without_the_next_swing_attribute_is_refused(self):
        with self.assertRaises(ValueError):
            self.built(swing_entry(swing_cast=SMASH))

    def test_the_swing_options_it_cannot_read_stay_refused(self):
        for changes in ({'metric': 'melee_damage_total'}, {'expected_token': '$s1'}, {'rate': 'landed'},
                        {'cast_spell': SMASH}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.built(swing_entry(**changes))


if __name__ == '__main__':
    unittest.main()
