from pathlib import Path
import tempfile
import unittest

from compare import LINKED_FROM, Verdict
from diff import diff, significance
from procs import PROC_CHECK, PROC_ENERGIZE_CHECK
from screen import (ALERT, CASES, CONFIRMED, FLAGGED, NOT_CONFIRMED, NOTHING_FLAGGED, ONE_SIDE, QUIET, SCREEN_FILE,
                    SHIFT, SHIFT_NOT_JUDGED, UNJUDGED, VOID, FamilyScreen, category, confirmation, drop_detection,
                    screen_family, screen_verdicts, shifted, write_screen)
from short import HIT_RATIO_CHECK, SHORT_KEY

PROC_LABEL = '704681 proc_rate'
CRIT_LABEL = '300958 critical rate'
ENERGIZE_LABEL = '704681 proc_energize_amount'
OTHER_LABEL = '1001 effect_value e0 #0'
LINKED_LABEL = '300313 effect_value e0 #0'
PROC_FAMILY = {'check': PROC_CHECK, 'parts': 10, 'kept': 6, 'part_trials': 231, 'target': 1500, 'kept_trials': 1386,
               'keys': []}
CRIT_FAMILY = {'check': HIT_RATIO_CHECK, 'parts': 260, 'kept': 20, 'part_trials': 74, 'target': 1500,
               'kept_trials': 1480, 'keys': []}


def verdict(label, check, status, measured=0.2, low=0.18, high=0.22, scenario='s', half=None, detail=None):
    detail = {**(detail or {}), **({'bonus': {'measured': measured, 'half': half}} if half is not None else {})}
    return Verdict(label, status, measured, None, low, high, 'read', scenario=scenario, spell_id=1001, rank_id=1001,
                   check=check, detail=detail or None)


def proc_verdict(status, measured=0.2, low=0.18, high=0.22, **fields):
    return verdict(PROC_LABEL, PROC_CHECK, status, measured, low, high, **fields)


def crit_verdict(status, measured, half, **fields):
    low, high = (None, None) if half is None else (measured - half, measured + half)
    return verdict(CRIT_LABEL, HIT_RATIO_CHECK, status, measured, low, high, half=half, **fields)


def short_document(families=None):
    families = {PROC_LABEL: PROC_FAMILY, CRIT_LABEL: CRIT_FAMILY} if families is None else families
    return {'schema': 1, 'scenarios': [], SHORT_KEY: {'budget': 1500, 'families': families, 'unchanged': {}}}


def screened(family, label, before, after, problems=0):
    return screen_family(family, label, before, after, problems)


def linked(status, reference, scenario):
    return Verdict(LINKED_LABEL, status, None, None, None, None,
                   f'checked by {reference} rule (verdict "{reference}" (status measured))', scenario=scenario,
                   spell_id=300313, rank_id=300313, check='unmodelled', detail={LINKED_FROM: 'unmodelled'})


class ScreenFamilyTests(unittest.TestCase):
    def test_a_conformant_proc_family_flags_on_a_short_alert(self):
        result = screened(PROC_FAMILY, PROC_LABEL, proc_verdict('ok'), proc_verdict('alert'))
        self.assertEqual((result.state, result.reason), (FLAGGED, ALERT))
        self.assertEqual((result.status_before, result.status_after), ('ok', 'alert'))
        self.assertEqual((result.label, result.check, result.kept, result.parts), (PROC_LABEL, PROC_CHECK, 6, 10))
        self.assertEqual((result.kept_trials, result.target), (1386, 1500))
        self.assertIsNone(result.confirmation)

    def test_measured_and_insufficient_trials_are_the_short_vocabulary(self):
        proc = screened(PROC_FAMILY, PROC_LABEL, proc_verdict('ok'), proc_verdict('measured', 0.21, 0.17, 0.25))
        self.assertEqual((proc.state, proc.reason), (QUIET, None))
        crit = screened(CRIT_FAMILY, CRIT_LABEL, crit_verdict('ok', 3.0, 0.8),
                        crit_verdict('insufficient_trials', 3.0, 2.4))
        self.assertEqual((crit.state, crit.reason), (QUIET, None))

    def test_a_hit_ratio_flags_on_a_shift_even_when_the_short_status_is_quiet(self):
        record = crit_verdict('ok', 3.0, 0.8)
        broken = screened(CRIT_FAMILY, CRIT_LABEL, record, crit_verdict('insufficient_trials', 0.0, 2.4))
        self.assertEqual((broken.state, broken.reason), (FLAGGED, SHIFT))
        healthy = screened(CRIT_FAMILY, CRIT_LABEL, record, crit_verdict('insufficient_trials', 2.5, 2.4))
        self.assertEqual((healthy.state, healthy.reason), (QUIET, None))

    def test_a_void_flags_and_a_void_equal_to_the_record_does_not(self):
        void = proc_verdict('unmeasured', None, None, None)
        flagged = screened(PROC_FAMILY, PROC_LABEL, proc_verdict('ok'), void)
        self.assertEqual((flagged.state, flagged.reason), (FLAGGED, VOID))
        self.assertEqual(screened(PROC_FAMILY, PROC_LABEL, void, void).state, QUIET)
        crit_void = crit_verdict('unmeasured', None, None)
        self.assertEqual(screened(CRIT_FAMILY, CRIT_LABEL, crit_verdict('ok', 3.0, 0.8), crit_void).reason, VOID)
        self.assertEqual(screened(CRIT_FAMILY, CRIT_LABEL, crit_void, crit_void).state, QUIET)

    def test_a_chronic_proc_alert_flags_only_on_a_shift_against_the_record(self):
        record = proc_verdict('alert', 0.10, 0.09, 0.11)
        steady = screened(PROC_FAMILY, PROC_LABEL, record, proc_verdict('alert', 0.105, 0.09, 0.12))
        self.assertEqual((steady.state, steady.reason), (QUIET, None))
        moved = screened(PROC_FAMILY, PROC_LABEL, record, proc_verdict('alert', 0.05, 0.03, 0.07))
        self.assertEqual((moved.state, moved.reason), (FLAGGED, SHIFT))

    def test_a_conformant_proc_record_is_not_screened_for_a_shift(self):
        moved = screened(PROC_FAMILY, PROC_LABEL, proc_verdict('ok', 0.20, 0.19, 0.21),
                         proc_verdict('ok', 0.15, 0.14, 0.16))
        self.assertEqual((moved.state, moved.reason), (QUIET, None))

    def test_a_shift_without_interval_on_a_side_flags(self):
        record = crit_verdict('ok', 3.0, 0.8)
        unknown = screened(CRIT_FAMILY, CRIT_LABEL, record, crit_verdict('insufficient_trials', 2.9, None))
        self.assertEqual((unknown.state, unknown.reason), (FLAGGED, SHIFT_NOT_JUDGED))
        same = screened(CRIT_FAMILY, CRIT_LABEL, record, crit_verdict('insufficient_trials', 3.0, None))
        self.assertEqual(same.state, QUIET)
        chronic = screened(PROC_FAMILY, PROC_LABEL, proc_verdict('alert', 0.10, 0.09, 0.11),
                           proc_verdict('alert', 0.12, None, None))
        self.assertEqual((chronic.state, chronic.reason), (FLAGGED, SHIFT_NOT_JUDGED))

    def test_failed_or_missing_kept_parts_flag_the_family(self):
        result = screened(PROC_FAMILY, PROC_LABEL, proc_verdict('ok'), proc_verdict('ok'), problems=1)
        self.assertEqual((result.state, result.reason), (FLAGGED, CASES))
        missing = screened(PROC_FAMILY, PROC_LABEL, proc_verdict('ok'), None, problems=2)
        self.assertEqual((missing.reason, missing.status_after), (CASES, None))
        families, _ = screen_verdicts(short_document(), [proc_verdict('ok'), crit_verdict('ok', 3.0, 0.8)],
                                      [proc_verdict('ok'), crit_verdict('ok', 3.0, 0.8)], {CRIT_LABEL: 1})
        self.assertEqual([(family.label, family.reason) for family in families],
                         [(PROC_LABEL, None), (CRIT_LABEL, CASES)])

    def test_a_label_on_one_side_only_flags(self):
        gone = screened(PROC_FAMILY, PROC_LABEL, proc_verdict('ok'), None)
        self.assertEqual((gone.state, gone.reason, gone.status_before, gone.status_after),
                         (FLAGGED, ONE_SIDE, 'ok', None))
        new = screened(PROC_FAMILY, PROC_LABEL, None, proc_verdict('ok'))
        self.assertEqual((new.state, new.reason, new.status_before), (FLAGGED, ONE_SIDE, None))


class ShiftTests(unittest.TestCase):
    def test_a_hit_ratio_shift_uses_the_bonus_half_widths(self):
        record = verdict(CRIT_LABEL, HIT_RATIO_CHECK, 'ok', 23.0, half=0.7)
        self.assertTrue(shifted(record, verdict(CRIT_LABEL, HIT_RATIO_CHECK, 'ok', 17.0, half=3.0)))
        self.assertFalse(shifted(record, verdict(CRIT_LABEL, HIT_RATIO_CHECK, 'ok', 21.0, half=3.0)))

    def test_zero_values_with_zero_half_widths_are_not_shifted(self):
        zero = crit_verdict('ok', 0.0, 0.0)
        self.assertIs(shifted(zero, crit_verdict('ok', 0.0, 0.0)), False)
        self.assertIs(shifted(crit_verdict('ok', 0.3, 0.0), crit_verdict('ok', 0.1 + 0.2, 0.0)), False)


class ScreenVerdictsTests(unittest.TestCase):
    def test_verdicts_are_matched_on_label_and_check_not_on_the_pooled_scenario(self):
        document = short_document({CRIT_LABEL: CRIT_FAMILY})
        families, changes = screen_verdicts(document, [crit_verdict('ok', 3.0, 0.8, scenario='a + b + c + d')],
                                            [crit_verdict('ok', 3.0, 0.8, scenario='a + b')], {})
        self.assertEqual([(family.label, family.state) for family in families], [(CRIT_LABEL, QUIET)])
        self.assertEqual(changes, [])

    def test_a_linked_label_is_compared_on_its_own_status(self):
        document = short_document({PROC_LABEL: PROC_FAMILY})
        before = [proc_verdict('ok'), linked('closed', PROC_LABEL, 's1'), linked('closed', OTHER_LABEL, 's2')]
        after = [proc_verdict('measured'), linked('unmodelled', PROC_LABEL, 's1'),
                 linked('unmodelled', OTHER_LABEL, 's2')]
        _, changes = screen_verdicts(document, before, after, {})
        self.assertEqual([(change.scenario, change.status_before, change.status_after) for change in changes],
                         [('s2', 'closed', 'unmodelled')])

    def test_other_labels_are_diffed_as_in_the_long_rerun(self):
        other_before = [verdict(OTHER_LABEL, 'effect_value', 'ok', 50.0, 49.5, 50.5),
                        verdict(ENERGIZE_LABEL, PROC_ENERGIZE_CHECK, 'ok', 12.0, 12.0, 12.0)]
        other_after = [verdict(OTHER_LABEL, 'effect_value', 'alert', 40.0, 39.5, 40.5),
                       verdict(ENERGIZE_LABEL, PROC_ENERGIZE_CHECK, 'alert', 9.0, 12.0, 12.0)]
        families, changes = screen_verdicts(short_document(),
                                            [proc_verdict('ok'), crit_verdict('ok', 3.0, 0.8), *other_before],
                                            [proc_verdict('alert'), crit_verdict('ok', 3.0, 0.8, scenario='x'),
                                             *other_after], {})
        self.assertEqual(changes, diff(other_before, other_after, set()))
        self.assertEqual({change.label for change in changes}, {OTHER_LABEL, ENERGIZE_LABEL})
        self.assertEqual([family.reason for family in families], [ALERT, None])

    def test_a_family_label_under_another_check_is_diffed(self):
        before = [proc_verdict('ok'), verdict(PROC_LABEL, 'effect_value', 'ok', 50.0, 49.5, 50.5)]
        after = [proc_verdict('ok'), verdict(PROC_LABEL, 'effect_value', 'alert', 40.0, 39.5, 40.5)]
        families, changes = screen_verdicts(short_document({PROC_LABEL: PROC_FAMILY}), before, after, {})
        self.assertEqual([family.state for family in families], [QUIET])
        self.assertEqual(changes, diff(before[1:], after[1:], set()))
        self.assertEqual([(change.label, change.status_before, change.status_after) for change in changes],
                         [(PROC_LABEL, 'ok', 'alert')])

    def test_two_verdicts_for_one_family_label_are_refused(self):
        twice = [proc_verdict('ok', scenario='a'), proc_verdict('ok', scenario='b')]
        with self.assertRaisesRegex(ValueError, PROC_LABEL):
            screen_verdicts(short_document({PROC_LABEL: PROC_FAMILY}), twice, [proc_verdict('ok')], {})
        with self.assertRaisesRegex(ValueError, PROC_LABEL):
            screen_verdicts(short_document({PROC_LABEL: PROC_FAMILY}), [proc_verdict('ok')], twice, {})

    def test_families_are_listed_in_block_order(self):
        document = short_document({CRIT_LABEL: CRIT_FAMILY, PROC_LABEL: PROC_FAMILY})
        families, _ = screen_verdicts(document, [], [], {})
        self.assertEqual([family.label for family in families], [CRIT_LABEL, PROC_LABEL])


class ConfirmationTests(unittest.TestCase):
    def test_a_hit_ratio_confirmation_is_statistical_not_the_deterministic_tolerance(self):
        record = crit_verdict('ok', 50.46, 1.01)
        near = crit_verdict('ok', 49.31, 1.01)
        self.assertTrue(significance(record, near)[0])
        self.assertEqual(confirmation([record], [near], {CRIT_LABEL}, 0), NOT_CONFIRMED)
        self.assertEqual(confirmation([record], [crit_verdict('ok', 46.0, 1.01)], {CRIT_LABEL}, 0), CONFIRMED)

    def test_a_proc_confirmation_is_the_long_listing_of_the_family_labels(self):
        record = [proc_verdict('ok'), verdict(ENERGIZE_LABEL, PROC_ENERGIZE_CHECK, 'ok', 12.0, 12.0, 12.0),
                  verdict(OTHER_LABEL, 'effect_value', 'ok', 50.0, 49.5, 50.5)]
        labels = {PROC_LABEL, ENERGIZE_LABEL}
        self.assertEqual(confirmation(record, [proc_verdict('alert'), *record[1:]], labels, 0), CONFIRMED)
        self.assertEqual(confirmation(record, list(record), labels, 0), NOT_CONFIRMED)
        outside = verdict(OTHER_LABEL, 'effect_value', 'alert', 40.0, 39.5, 40.5)
        self.assertEqual(confirmation(record, [*record[:2], outside], labels, 0), NOT_CONFIRMED)
        moved = proc_verdict('ok', 0.15, 0.14, 0.16)
        self.assertEqual(confirmation(record, [moved, *record[1:]], labels, 0), CONFIRMED)
        energize = verdict(ENERGIZE_LABEL, PROC_ENERGIZE_CHECK, 'alert', 9.0, 12.0, 12.0)
        self.assertEqual(confirmation(record, [record[0], energize, record[2]], labels, 0), CONFIRMED)
        self.assertEqual(confirmation(record, [record[0], record[2]], labels, 0), CONFIRMED)
        unjudged = proc_verdict('ok', 0.19, None, None)
        self.assertEqual(confirmation(record, [unjudged, *record[1:]], labels, 0), CONFIRMED)

    def test_a_confirmation_with_failed_cases_could_not_be_judged(self):
        self.assertEqual(confirmation([proc_verdict('ok')], [proc_verdict('alert')], {PROC_LABEL}, 1), UNJUDGED)
        self.assertEqual(confirmation([proc_verdict('ok')], [proc_verdict('ok')], {PROC_LABEL}, 1), UNJUDGED)

    def test_a_confirmation_without_a_verdict_of_the_family_could_not_be_judged(self):
        outside = [verdict(OTHER_LABEL, 'effect_value', 'ok', 50.0, 49.5, 50.5)]
        self.assertEqual(confirmation(outside, outside, {PROC_LABEL}, 0), UNJUDGED)
        self.assertEqual(confirmation([proc_verdict('ok'), *outside], outside, {PROC_LABEL}, 0), UNJUDGED)
        self.assertEqual(confirmation([proc_verdict('ok')], [proc_verdict('ok')], {PROC_LABEL}, 0), NOT_CONFIRMED)


def family_screen(state, reason=None, confirmed=None, label=PROC_LABEL):
    return FamilyScreen(label, PROC_CHECK, 6, 10, state, reason, 'ok', 'alert' if reason else 'ok', confirmed)


class OutputTests(unittest.TestCase):
    def test_every_family_falls_in_one_category(self):
        cases = [(family_screen(QUIET), NOTHING_FLAGGED),
                 (family_screen(FLAGGED, ALERT, CONFIRMED), CONFIRMED),
                 (family_screen(FLAGGED, SHIFT, NOT_CONFIRMED), NOT_CONFIRMED),
                 (family_screen(FLAGGED, CASES, NOT_CONFIRMED), NOT_CONFIRMED),
                 (family_screen(FLAGGED, VOID, UNJUDGED), UNJUDGED),
                 (family_screen(FLAGGED, ONE_SIDE), UNJUDGED)]
        self.assertEqual([category(family) for family, _ in cases], [expected for _, expected in cases])

    def test_screen_md_lists_every_family(self):
        families = [family_screen(QUIET),
                    FamilyScreen(CRIT_LABEL, HIT_RATIO_CHECK, 20, 260, FLAGGED, SHIFT, 'ok', 'insufficient_trials',
                                 NOT_CONFIRMED, 1480, 1500),
                    FamilyScreen(ENERGIZE_LABEL, PROC_CHECK, 3, 9, FLAGGED, ONE_SIDE, None, 'ok')]
        with tempfile.TemporaryDirectory() as directory:
            path = write_screen(families, Path(directory) / 'compare')
            self.assertEqual(path, Path(directory) / 'compare' / SCREEN_FILE)
            lines = path.read_text(encoding='utf-8').splitlines()
        self.assertIn('| label | check | kept | trials of target | record | short | state | reason | confirmation |',
                      lines)
        self.assertIn(f'| {PROC_LABEL} | {PROC_CHECK} | 6 of 10 | - | ok | ok | quiet | - | - |', lines)
        self.assertIn(f'| {CRIT_LABEL} | {HIT_RATIO_CHECK} | 20 of 260 | 1480 of 1500 | ok | insufficient_trials | '
                      f'flagged | shift | not_confirmed |', lines)
        self.assertIn(f'| {ENERGIZE_LABEL} | {PROC_CHECK} | 3 of 9 | - | - | ok | flagged | one_side | - |', lines)


def percent(value):
    return round(value * 100, 1)


class DetectionPowerTests(unittest.TestCase):
    def test_a_twenty_percent_drop_at_1500_trials_is_seen_less_often_at_lower_chances(self):
        for banded in (False, True):
            with self.subTest(banded=banded):
                self.assertEqual([percent(drop_detection(chance, 1500, banded=banded))
                                  for chance in (0.15, 0.10, 0.08, 0.05)], [77.6, 52.4, 36.1, 19.7])

    def test_the_chance_targets_restore_the_power_of_fifteen_percent(self):
        self.assertEqual([percent(drop_detection(chance, trials))
                          for chance, trials in ((0.10, 2383), (0.08, 3045), (0.05, 5030))], [77.3, 78.5, 77.2])

    def test_a_band_holding_the_drop_reads_it_as_conformant(self):
        self.assertEqual(percent(drop_detection(0.05, 5030, banded=True)), 8.8)
        self.assertEqual(percent(drop_detection(0.05, 1500, drop=0.5, banded=True)), 99.4)

    def test_a_healthy_rate_flags_about_one_family_in_a_hundred(self):
        self.assertEqual(percent(drop_detection(0.15, 1500, drop=0.0)), 1.0)
        with self.assertRaises(ValueError):
            drop_detection(0.05, 1500, drop=1.0)


if __name__ == '__main__':
    unittest.main()
