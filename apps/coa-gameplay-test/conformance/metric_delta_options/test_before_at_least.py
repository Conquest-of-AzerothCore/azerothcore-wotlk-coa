import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_class_file, load_fixture_class_file
import run
from test_behaviours import FakeRun, base_verdict

EXPIRY_KEYS = ('expiry_wait_ms', 'after_expiry_expected')


def floor_entry(**changes) -> dict:
    entry = next(entry for entry in load_fixture_class_file(23)['behaviours']
                 if entry['kind'] == 'metric_delta' and entry.get('label_suffix') == 'shield_lasts')
    entry = {key: value for key, value in entry.items() if key not in EXPIRY_KEYS}
    return {**entry, 'expected': 1, 'before_expected': 5, 'before_at_least': 5, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class BeforeAtLeastTests(unittest.TestCase):
    def judged(self, before, after=1.0, **changes):
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), floor_entry(**changes))
        model = expectation.model
        values = {model['before_label']: before, model['after_label']: after}
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_the_before_reading_is_judged_as_a_floor(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), floor_entry())
        run.validate(scenario)
        self.assertEqual(expectation.model['before_at_least'], 5.0)
        self.assertIn('at least 5', scenario['contract'])
        for before in (5.0, 294.0):
            with self.subTest(before=before):
                verdict = self.judged(before)
                self.assertEqual(verdict.status, 'ok')
                self.assertIn('expected at least 5', verdict.explanation)
        self.assertEqual(self.judged(4.0).status, 'alert')

    def test_the_after_reading_is_judged_as_before(self):
        self.assertEqual(self.judged(294.0, after=2.0).status, 'alert')

    def test_mutant_without_the_option_the_before_reading_must_equal_its_value(self):
        plain = {key: value for key, value in floor_entry().items() if key != 'before_at_least'}
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), plain)
        self.assertNotIn('before_at_least', expectation.model)
        self.assertNotIn('judged as a floor', scenario['contract'])
        model = expectation.model
        values = {model['before_label']: 294.0, model['after_label']: 1.0}
        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(values), expectation).status, 'alert')

    def test_the_option_needs_a_floor_at_or_below_before_expected_and_no_gain_or_ratio(self):
        for changes in ({'before_at_least': 6}, {'before_at_least': True}, {'before_at_least': 'five'},
                        {'expected_gain': 1}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), floor_entry(**changes))

    def test_the_after_range_must_end_below_the_floor(self):
        for changes in ({'expected': 5}, {'expected': 6}, {'after_at_least': 1},
                        {'after_at_least': 1, 'after_at_most': 5}, {'after_at_least': 1, 'after_at_most': 9}):
            with self.subTest(changes=changes), self.assertRaisesRegex(ValueError, 'pass in both phases'):
                behaviour_scenario(load_fixture_class_file(23), floor_entry(**changes))

    def test_an_after_range_below_the_floor_is_accepted(self):
        for changes in ({'expected': 4}, {'after_at_least': 1, 'after_at_most': 4}):
            with self.subTest(changes=changes):
                scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), floor_entry(**changes))
                run.validate(scenario)
                self.assertEqual(expectation.model['before_at_least'], 5.0)

    def test_the_resynchronization_entry_keeps_its_disjoint_ranges(self):
        entry = next(entry for entry in load_class_file(22)['behaviours']
                     if entry.get('label_suffix') == 'resync_no_regen')
        scenario, [expectation] = behaviour_scenario(load_class_file(22), entry)
        run.validate(scenario)
        self.assertEqual((expectation.model['before_at_least'], expectation.model['expected']), (5001.0, 5000))


if __name__ == '__main__':
    unittest.main()
