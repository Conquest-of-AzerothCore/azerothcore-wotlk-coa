import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, load_class_file
import run

HUNTRESS_SHOT = {'kind': 'cast_applies_aura', 'spell': 680589, 'name': 'Huntress Shot (stars last 30 sec)',
                 'label_suffix': 'star_duration', 'quote': '@s:804378:0@', 'expected_ms': 30000,
                 'applied_aura': 804378, 'target': 'dummy', 'cast_spell': 680589, 'cast_target': 'dummy',
                 'dummy_distance': 20}
RANGED_NOTE = '(500 ms of it added by SpellInfo::CalcCastTime to a ranged-slot spell)'


def class_entry(class_id: int, spell: int, suffix: str) -> dict:
    return next(entry for entry in load_class_file(class_id)['behaviours']
                if entry['spell'] == spell and entry['kind'] == 'cast_applies_aura'
                and entry.get('label_suffix') == suffix)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CastAppliesAuraRangedSlotTests(unittest.TestCase):
    def built(self, read_after_ms: int):
        return behaviour_scenario(load_class_file(26), {**HUNTRESS_SHOT, 'read_after_ms': read_after_ms})

    def test_a_ranged_slot_cast_may_be_read_after_its_cast_time_plus_the_ranged_500_ms(self):
        scenario, _ = self.built(3300)
        run.validate(scenario, run.SIMULATED_CLOCK)
        self.assertIn(f'The cast of 680589 takes 3000 ms {RANGED_NOTE}', scenario['contract'])
        self.assertIn('waits 3300 ms from the start of the cast', scenario['contract'])

    def test_mutant_a_read_at_the_ranged_cast_time_plus_the_band_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'read_after_ms 3500 is not below the 3000 ms cast time of 680589'):
            self.built(3500)

    def test_a_read_inside_the_plain_cast_time_band_keeps_the_dbc_cast_time(self):
        scenario, _ = self.built(2900)
        self.assertIn('The cast of 680589 takes 2500 ms and', scenario['contract'])
        self.assertNotIn(RANGED_NOTE, scenario['contract'])

    def test_a_spell_outside_the_ranged_slot_keeps_its_bound(self):
        entry = class_entry(31, 805867, 'duration')
        behaviour_scenario(load_class_file(31), {**entry, 'read_after_ms': 2499})
        with self.assertRaisesRegex(ValueError, 'not below the 2000 ms cast time'):
            behaviour_scenario(load_class_file(31), {**entry, 'read_after_ms': 2500})

    def test_an_instant_ranged_slot_spell_keeps_its_bound(self):
        entry = class_entry(21, 807330, 'silence')
        with self.assertRaisesRegex(ValueError, 'not below the 0 ms cast time'):
            behaviour_scenario(load_class_file(21), {**entry, 'read_after_ms': 500})


if __name__ == '__main__':
    unittest.main()
