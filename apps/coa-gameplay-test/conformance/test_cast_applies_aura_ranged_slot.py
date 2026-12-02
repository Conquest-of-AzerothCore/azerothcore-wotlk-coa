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
    def built(self, read_after_ms: int | None, **changes):
        return behaviour_scenario(load_class_file(26), {**HUNTRESS_SHOT, 'read_after_ms': read_after_ms, **changes})

    def test_a_ranged_slot_cast_may_be_read_after_its_cast_time_plus_the_ranged_500_ms(self):
        scenario, _ = self.built(3300, ranged_slot_cast=True)
        run.validate(scenario, run.SIMULATED_CLOCK)
        self.assertIn(f'The cast of 680589 takes 3000 ms {RANGED_NOTE}', scenario['contract'])
        self.assertIn('waits 3300 ms from the start of the cast', scenario['contract'])
        with self.assertRaisesRegex(ValueError, 'read_after_ms 3500 is not below the 3000 ms cast time of 680589'):
            self.built(3500, ranged_slot_cast=True)

    def test_mutant_without_the_key_the_plain_bound_refuses_the_late_read(self):
        with self.assertRaisesRegex(ValueError, 'read_after_ms 3300 is not below the 2500 ms cast time of 680589'):
            self.built(3300)
        plain, _ = self.built(2900)
        self.assertIn('The cast of 680589 takes 2500 ms and', plain['contract'])
        self.assertNotIn(RANGED_NOTE, plain['contract'])
        self.assertEqual(self.built(2900, ranged_slot_cast=False), (plain, self.built(2900)[1]))

    def test_a_spell_outside_the_ranged_slot_an_instant_one_or_no_read_after_is_refused(self):
        refused = [(31, class_entry(31, 805867, 'duration')), (21, class_entry(21, 807330, 'silence')),
                   (26, {**HUNTRESS_SHOT})]
        for class_id, entry in refused:
            with self.subTest(spell=entry['spell']), self.assertRaisesRegex(ValueError, 'ranged_slot_cast needs'):
                behaviour_scenario(load_class_file(class_id), {**entry, 'ranged_slot_cast': True})
        for raw in (1, 'yes', None):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                self.built(3300, ranged_slot_cast=raw)


if __name__ == '__main__':
    unittest.main()
