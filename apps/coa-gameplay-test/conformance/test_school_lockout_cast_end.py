import unittest

from behaviours import NotModelled
from compare import Run, Verdict, judge_behaviour
from expiry import LOCKOUT_METRIC, SCHOOL_LOCKOUT, school_lockout_scenario
from profile import DBC_DIR, load_class_file
from test_expiry import EVOCATION, THROATPUNCH, throatpunch_entry

RUNEMASTER_CLASS_ID = 32
LEY_LOCK = 800995
LEY_LOCK_CAST_MS = 500
LEY_LOCK_LOCKOUT_MS = 2500.0


def ley_lock_entry(**changes) -> dict:
    entry = {'spell': LEY_LOCK, 'name': 'Ley Lock', 'kind': SCHOOL_LOCKOUT, 'variant': 'lockout',
             'label_suffix': 'lockout', 'quote': 'preventing any spell in that school from being cast for $d.',
             'interrupt_spell': LEY_LOCK, 'cast_spell': LEY_LOCK, 'channel_spell': EVOCATION,
             'lockout_from_cast_end': True, 'ten_percent_shift': True, **changes}
    return {key: value for key, value in entry.items() if value is not None}


def lockout_run(scenario: dict, expectation, end_ms: float, onset_ms: float = LEY_LOCK_CAST_MS) -> Run:
    arm = expectation.model['arms'][0]
    clock, onset, steps, values = 0.0, None, [], {label: value for label, value in arm['requires']}
    for index, step in enumerate(scenario['steps']):
        label = step.get('label', step['action'])
        elapsed = float(step['ms']) if step['action'] == 'wait' else onset_ms if label == arm['applied_label'] else 0.0
        clock += elapsed
        steps.append({'index': str(index), 'action': step['action'], 'label': label, 'elapsed_ms': str(elapsed)})
        if label == arm['applied_label']:
            onset = clock
        if label in (arm['before_label'], arm['after_label']):
            values[label] = 1.0 if clock - onset < end_ms else 0.0
    return Run('lockout-run', 'passed', '', values, steps, 25.0)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SchoolLockoutFromCastEndTest(unittest.TestCase):
    def setUp(self):
        self.runemaster = load_class_file(RUNEMASTER_CLASS_ID)

    def built(self, **changes):
        return school_lockout_scenario(self.runemaster, ley_lock_entry(**changes))

    def judged(self, end_ms: float) -> Verdict:
        scenario, (expectation,) = self.built()
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'lockout-run', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        return judge_behaviour(base, lockout_run(scenario, expectation, end_ms), expectation)

    def test_a_cast_time_interrupt_is_timed_from_the_poll_that_sees_the_lockout_begin(self):
        scenario, (expectation,) = self.built()
        arm = expectation.model['arms'][0]
        self.assertEqual((arm['expected_ms'], arm['before_margin_ms'], arm['after_margin_ms'], arm['shift_ms']),
                         (LEY_LOCK_LOCKOUT_MS, 101, 74, 250.0))
        steps = scenario['steps']
        act = next(index for index, step in enumerate(steps) if step.get('label') == arm['act_label'])
        began = steps[act + 1]
        self.assertEqual((began['action'], began['label'], began['actor'], began['metric'], began['school_mask'],
                          began['min'], began['within_ms']),
                         ('assert', arm['applied_label'], 'dummy', LOCKOUT_METRIC, 64, 1, 2500))
        self.assertIn(f'after the {LEY_LOCK_CAST_MS} ms cast ends', scenario['contract'])

    def test_without_the_opt_in_a_cast_time_stays_unmodelled(self):
        with self.assertRaisesRegex(NotModelled, 'has a cast time'):
            self.built(lockout_from_cast_end=None)

    def test_a_lockout_five_percent_cannot_bracket_from_a_poll_needs_the_ten_percent_opt_in(self):
        with self.assertRaises(NotModelled):
            self.built(ten_percent_shift=None)

    def test_an_instant_cast_or_a_non_boolean_option_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'is instant'):
            school_lockout_scenario(self.runemaster, {**throatpunch_entry(), 'lockout_from_cast_end': True})
        for raw in ('yes', 1):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                self.built(lockout_from_cast_end=raw)

    def test_the_stated_end_is_ok_and_an_end_ten_percent_off_alerts(self):
        self.assertEqual(self.judged(LEY_LOCK_LOCKOUT_MS).status, 'ok')
        for end in (LEY_LOCK_LOCKOUT_MS * 0.9, LEY_LOCK_LOCKOUT_MS * 1.1, 0.0):
            with self.subTest(end=end):
                self.assertEqual(self.judged(end).status, 'alert')

    def test_an_instant_lockout_keeps_its_act_anchored_arm(self):
        plain = school_lockout_scenario(self.runemaster, throatpunch_entry())
        self.assertIsNone(plain[1][0].model['arms'][0]['applied_label'])
        self.assertEqual(plain[1][0].spell_id, THROATPUNCH)


if __name__ == '__main__':
    unittest.main()
