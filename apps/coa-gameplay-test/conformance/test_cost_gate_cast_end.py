import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, load_fixture_class_file

STARCALL = 302569
MOONMANCER = {'kind': 'cost_gate', 'spell': 680810, 'name': 'Moonmancer (Starcall cooldown)',
              'quote': 'Reduces the cooldown of Starcall by $s1%.', 'gated_spell': STARCALL, 'resource': 'cooldown',
              'reduction': 6000, 'target': 'dummy', 'dummy_distance': 20}
NIGHT_HUNTER = {'kind': 'cost_gate', 'spell': 801146, 'name': 'Night Hunter (Huntress Saber cooldown)',
                'quote': 'Reduces the cooldown of Huntress Saber by $/1000;s1 sec.', 'gated_spell': 524643,
                'resource': 'cooldown', 'reduction': 60000, 'target': 'dummy', 'dummy_distance': 20}


def waits(scenario: dict) -> dict[str, int]:
    return {step['label']: step['ms'] for step in scenario['steps'] if step['action'] == 'wait' and 'label' in step}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CostGateCooldownFromCastEndTests(unittest.TestCase):
    def built(self, **changes):
        return behaviour_scenario(load_fixture_class_file(19), {**MOONMANCER, **changes})

    def test_each_attempt_and_arm_waits_the_gated_cast_longer(self):
        plain, _ = self.built()
        timed, _ = self.built(cooldown_from_cast_end=True)
        plain_waits, timed_waits = waits(plain), waits(timed)
        self.assertEqual(plain_waits['with cooldown wait'], 6500)
        self.assertEqual(timed_waits['with cooldown wait'], 8500)
        self.assertEqual(timed_waits['without cooldown wait'], 8500)
        self.assertEqual(timed_waits['beyond cooldown wait'], 7500)
        for arm in ('without', 'with', 'beyond'):
            self.assertEqual(timed_waits[f'{arm} global cooldown'], plain_waits[f'{arm} global cooldown'] + 2000)
        self.assertIn(f'{STARCALL} casts for 2000 ms and its cooldown starts when the cast ends', timed['contract'])
        self.assertNotIn('when the cast ends', plain['contract'])

    def test_the_readings_and_the_other_steps_are_unchanged(self):
        plain, plain_expectations = self.built()
        timed, timed_expectations = self.built(cooldown_from_cast_end=True)
        self.assertEqual(plain_expectations, timed_expectations)
        strip = lambda scenario: [step for step in scenario['steps'] if step['action'] != 'wait']
        self.assertEqual(strip(plain), strip(timed))

    def test_an_explicit_false_is_the_plain_gate(self):
        self.assertEqual(self.built(cooldown_from_cast_end=False), self.built())

    def test_an_instant_gated_spell_or_a_non_boolean_is_refused(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(19), {**NIGHT_HUNTER, 'cooldown_from_cast_end': True})
        for raw in (1, 'yes', None):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                self.built(cooldown_from_cast_end=raw)

    def test_a_gate_with_after_casts_is_refused(self):
        with self.assertRaises(ValueError):
            self.built(cooldown_from_cast_end=True, after_casts=[[STARCALL, 'dummy']], after_wait_ms=100)


if __name__ == '__main__':
    unittest.main()
