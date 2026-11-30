import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_fixture_class_file
import run
from test_behaviours import FakeRun, base_verdict


class EnergizeRangeTests(unittest.TestCase):
    def built(self):
        entry = next(entry for entry in load_fixture_class_file(23)['behaviours'] if entry['kind'] == 'energize_range')
        return behaviour_scenario(load_fixture_class_file(23), entry)

    def judged(self, amounts: list[int]) -> str:
        _, [expectation] = self.built()
        marks = expectation.model['marks']
        values, total, count = {}, 0.0, 0.0
        for index, (total_label, count_label) in enumerate(marks):
            if 0 < index <= len(amounts):
                total, count = total + amounts[index - 1], count + 1
            values[total_label], values[count_label] = total, count
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation).status

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_every_poll_reads_the_energize_total_and_count(self):
        scenario, [expectation] = self.built()
        run.validate(scenario)
        self.assertEqual(len(expectation.model['marks']), 1 + 160 * 13)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_both_ends_inside_the_roll_are_ok_and_a_missing_end_or_an_outlier_alerts(self):
        full = [30 + index % 51 for index in range(400)]
        self.assertEqual(self.judged(full), 'ok')
        self.assertEqual(self.judged([amount if amount != 80 else 79 for amount in full]), 'alert')
        self.assertEqual(self.judged(full[:-1] + [81]), 'alert')
        self.assertEqual(self.judged(full[:100]), 'unmeasured')

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_a_learned_talent_is_learned_after_the_cast_spell_and_its_shifted_roll_is_judged(self):
        base = next(entry for entry in load_fixture_class_file(23)['behaviours'] if entry['kind'] == 'energize_range')
        entry = {**base, 'learn': [704528], 'low': 50, 'high': 100}
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), entry)
        run.validate(scenario)
        learned = [step['spell'] for step in scenario['steps'] if step['action'] == 'learn']
        self.assertEqual(learned[-2:], [801724, 704528])
        marks = expectation.model['marks']

        def judged(amounts: list[int]) -> str:
            values, total, count = {}, 0.0, 0.0
            for index, (total_label, count_label) in enumerate(marks):
                if 0 < index <= len(amounts):
                    total, count = total + amounts[index - 1], count + 1
                values[total_label], values[count_label] = total, count
            return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation).status

        self.assertEqual(judged([50 + index % 51 for index in range(400)]), 'ok')
        self.assertEqual(judged([30 + index % 51 for index in range(400)]), 'alert')
        without = {key: value for key, value in base.items() if key != 'learn'}
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), without)
        self.assertNotIn(704528, [step.get('spell') for step in scenario['steps'] if step['action'] == 'learn'])


class EnergizeBoundTests(unittest.TestCase):
    def base(self) -> dict:
        return next(entry for entry in load_fixture_class_file(23)['behaviours'] if entry['kind'] == 'energize_range')

    def bounded(self, bound: str, limit: int, **changes) -> dict:
        ends = {'low': limit, 'high': None} if bound == 'low' else {'low': None, 'high': limit}
        return {**self.base(), 'bound': bound, 'minimum_events': 5, **ends, **changes}

    def judged(self, entry: dict, amounts: list[int]) -> str:
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), entry)
        values, total, count = {}, 0.0, 0.0
        for index, (total_label, count_label) in enumerate(expectation.model['marks']):
            if 0 < index <= len(amounts):
                total, count = total + amounts[index - 1], count + 1
            values[total_label], values[count_label] = total, count
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation).status

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_a_low_bound_holds_every_amount_at_or_above_it_with_no_end_to_see(self):
        entry = self.bounded('low', 55)
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), entry)
        run.validate(scenario)
        self.assertEqual(expectation.displayed, '>= 55')
        self.assertIn('every amount must be at least 55; no end of the roll needs to be seen', scenario['contract'])
        self.assertEqual(self.judged(entry, [55, 60, 70, 56, 58]), 'ok')
        self.assertEqual(self.judged(entry, [55, 60, 54, 56, 58, 59]), 'alert')
        self.assertEqual(self.judged(entry, [55, 60, 70, 56]), 'unmeasured')

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_a_high_bound_holds_every_amount_at_or_below_it(self):
        entry = self.bounded('high', 60)
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), entry)
        self.assertEqual(expectation.displayed, '<= 60')
        self.assertEqual(self.judged(entry, [30, 60, 45, 31, 50]), 'ok')
        self.assertEqual(self.judged(entry, [30, 60, 45, 61, 50]), 'alert')

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_a_bound_states_only_its_own_positive_end(self):
        for entry in (self.bounded('mid', 55), self.bounded('low', 55, high=80), self.bounded('low', 0),
                      self.bounded('high', 60, low=30), {**self.bounded('high', 60), 'high': None}):
            with self.subTest(entry={key: entry.get(key) for key in ('bound', 'low', 'high')}):
                with self.assertRaises(ValueError):
                    behaviour_scenario(load_fixture_class_file(23), entry)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_without_a_bound_the_scenario_and_expectation_are_unchanged(self):
        plain, [plain_expectation] = behaviour_scenario(load_fixture_class_file(23), self.base())
        self.assertNotIn('bound', plain_expectation.model)
        self.assertIn('both ends must be seen', plain['contract'])
