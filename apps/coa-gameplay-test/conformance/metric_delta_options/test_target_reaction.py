import unittest

from behaviours import behaviour_scenario
from metric_delta_options.test_hour import haste_entry
from profile import DBC_DIR, load_fixture_class_file
import run


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class TargetReactionTests(unittest.TestCase):
    def test_the_dummy_takes_the_react_state_and_the_contract_names_it(self):
        for reaction, word in ((1, 'defensive'), (2, 'aggressive')):
            with self.subTest(reaction=reaction):
                scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23),
                                                             haste_entry(target_reaction=reaction))
                run.validate(scenario)
                [dummy] = [creature for creature in scenario['creatures'] if creature['id'] == 'dummy']
                self.assertEqual(dummy['reaction'], reaction)
                self.assertIn(f'The dummy is {word} (react state {reaction})', scenario['contract'])
                self.assertEqual(expectation.model['target_reaction'], reaction)

    def test_without_the_option_the_dummy_keeps_the_harness_default(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), haste_entry())
        self.assertFalse([creature for creature in scenario['creatures'] if 'reaction' in creature])
        self.assertNotIn('target_reaction', expectation.model)

    def test_a_value_other_than_defensive_or_aggressive_is_refused(self):
        for raw in (0, 3, True, '2', 2.0):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), haste_entry(target_reaction=raw))
