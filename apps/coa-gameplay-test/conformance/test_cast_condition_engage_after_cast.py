import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, load_class_file

RUNEMASTER_CLASS_ID = 32
HOMEBOUND_RUNESTONE = 560316
RUNESHROUD = 500288


def homebound_entry(**changes) -> dict:
    entry = {'spell': HOMEBOUND_RUNESTONE, 'name': 'Homebound Runestone', 'kind': 'cast_condition',
             'variant': 'out_of_combat', 'quote': 'Not usable in combat.', 'condition': 'out_of_combat',
             'blocked_result': 1, **changes}
    return {key: value for key, value in entry.items() if value is not None}


def wait_before_attack(scenario: dict) -> int:
    steps = scenario['steps']
    attack = next(index for index, step in enumerate(steps) if step['action'] == 'attack')
    return steps[attack - 1]['ms']


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CastConditionEngageAfterCastTest(unittest.TestCase):
    def setUp(self):
        self.runemaster = load_class_file(RUNEMASTER_CLASS_ID)

    def built(self, **changes):
        return behaviour_scenario(self.runemaster, homebound_entry(**changes))

    def test_the_attack_waits_past_the_end_of_the_allowed_cast(self):
        plain, _ = self.built()
        timed, _ = self.built(engage_after_cast=True)
        self.assertEqual(wait_before_attack(plain), 1600)
        self.assertEqual(wait_before_attack(timed), 5500)
        self.assertIn('The allowed cast lasts 5000 ms', timed['contract'])
        self.assertNotIn('The allowed cast lasts', plain['contract'])

    def test_the_readings_and_the_other_steps_are_unchanged(self):
        plain, plain_expectations = self.built()
        timed, timed_expectations = self.built(engage_after_cast=True)
        self.assertEqual(plain_expectations, timed_expectations)
        strip = lambda scenario: [step for step in scenario['steps'] if step['action'] != 'wait']
        self.assertEqual(strip(plain), strip(timed))

    def test_an_explicit_false_is_the_plain_condition(self):
        self.assertEqual(self.built(engage_after_cast=False), self.built())

    def test_an_instant_spell_another_condition_or_a_non_boolean_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'needs a spell with a cast time'):
            behaviour_scenario(self.runemaster, homebound_entry(spell=RUNESHROUD, quote='Cannot be used while in '
                                                                'combat.', engage_after_cast=True))
        with self.assertRaises(ValueError):
            self.built(condition='outdoors', engage_after_cast=True)
        for raw in (1, 'yes', None):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(self.runemaster, {**homebound_entry(), 'engage_after_cast': raw})


if __name__ == '__main__':
    unittest.main()
