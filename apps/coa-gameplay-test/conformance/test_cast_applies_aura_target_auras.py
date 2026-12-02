import unittest

from behaviours import behaviour_scenario
from expiry import cast_applies_aura_expiry
from profile import CASTER, DBC_DIR, load_class_file
import run
from values import TARGET

STARFIRE_SHOT = 804469
STAR = {'action': 'set_aura', 'actor': CASTER, 'spell': 804378, 'stacks': 1, 'target': TARGET, 'caster': CASTER}
ON_THE_HUNT = {'kind': 'cast_applies_aura', 'spell': 504006, 'name': 'On The Hunt (the debuff lasts 8 sec)',
               'label_suffix': 'hunt_duration', 'quote': 'for $680811d', 'expected_ms': 8000, 'applied_aura': 680811,
               'target': 'dummy', 'cast_spell': STARFIRE_SHOT, 'cast_target': 'dummy', 'dummy_distance': 20,
               'read_after_ms': 3950, 'ranged_slot_cast': True}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CastAppliesAuraTargetAurasTests(unittest.TestCase):
    def built(self, **changes):
        return behaviour_scenario(load_class_file(26), {**ON_THE_HUNT, **changes})

    def test_the_star_is_set_on_the_dummy_after_the_absent_read_and_right_before_the_cast(self):
        scenario, _ = self.built(target_auras=[[804378, 1]])
        steps = run.validate(scenario, run.SIMULATED_CLOCK)['steps']
        star = steps.index(STAR)
        absent = next(index for index, step in enumerate(steps) if step.get('label', '').endswith(' before'))
        cast = next(index for index, step in enumerate(steps)
                    if step['action'] == 'cast' and step['spell'] == STARFIRE_SHOT)
        self.assertLess(absent, star)
        self.assertEqual(star, cast - 1)
        self.assertIn('the caster sets the fixture auras [[804378, 1]] (spell, stacks) on the dummy',
                      scenario['contract'])

    def test_the_expiry_pair_sets_the_star_before_its_cast_too(self):
        expiry, _ = cast_applies_aura_expiry(load_class_file(26), {**ON_THE_HUNT, 'target_auras': [[804378, 1]]})
        steps = expiry['steps']
        cast = next(index for index, step in enumerate(steps)
                    if step['action'] == 'cast' and step['spell'] == STARFIRE_SHOT)
        self.assertEqual(steps[cast - 1], STAR)
        self.assertIn('[[804378, 1]]', expiry['contract'])

    def test_mutant_without_the_key_the_scenario_has_no_star_and_is_otherwise_the_same(self):
        plain, plain_expectations = self.built()
        starred, starred_expectations = self.built(target_auras=[[804378, 1]])
        self.assertNotIn(STAR, plain['steps'])
        self.assertEqual(plain['steps'], [step for step in starred['steps'] if step != STAR])
        self.assertEqual(plain_expectations, starred_expectations)
        self.assertNotIn('fixture auras', plain['contract'])

    def test_malformed_pairs_and_a_cast_away_from_the_dummy_are_refused(self):
        for raw in ([804378], [[804378, 0]], [[804378, True]], 'star', [[804378, 1, 2]]):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                self.built(target_auras=raw)
        with self.assertRaisesRegex(ValueError, 'needs the dummy as its target'):
            self.built(target_auras=[[804378, 1]], cast_target='caster', target='caster')


if __name__ == '__main__':
    unittest.main()
