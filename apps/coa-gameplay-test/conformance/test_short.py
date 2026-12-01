import unittest

from proc_avoided import AVOIDED
from procs import DELTA_CHECK, PER_TRIGGER, PROC_CHECK, PROC_ENERGIZE_CHECK, entry_proc_label, residual_z
from short import (AMBIGUOUS_TRIALS, CHANCE_BUDGET, HIT_RATIO_CHECK, MISS_EXCLUSION, MISSING_PARTS, NO_POWER_GAIN,
                   NO_PROC_ENTRY, POWER_NOT_MODELLED, SCALED_BY_CHANCE, SHARED_ENTRIES, SHORT_BUDGET, SHORT_KEY,
                   SMALL_DELTA, WITHIN_BUDGET, chance_target, confirm_manifest, drop_detection, family_labels,
                   kept_parts, rate_families, scaled_manifest, short_manifest)

AURA = 704681
OTHER_AURA = 705534
THIRD_AURA = 705750
HIT_SPELL = 300958
CAST_SPELL = 801832
TRIGGER_COUNT = 'trigger_count'
MUTANTS = [{'name': 'halved', 'spell': AURA}]


def proc(aura=AURA, parts=10, attempts=231, trigger=None, entries=None, riders=(), class_entries=1, label=None,
         name=None, entry_fields=None, **model):
    entry = {'aura': aura, 'proc_spell': aura + 1, 'trigger': trigger or {'action': 'cast', 'spell': CAST_SPELL},
             **(entry_fields or {})}
    return {'class': [dict(entry) for _ in range(class_entries)], 'entry': entry, 'label': label,
            'check': PROC_CHECK, 'name': name or str(aura), 'entries': parts if entries is None else entries,
            'riders': riders, 'model': {'part': 0, 'parts': parts, 'part_attempts': attempts,
                                        'minimum_trials': 1699, 'chance_pct': 20.0, **model}}


def hit_ratio(spell=HIT_SPELL, parts=260, trials=74, riders=(), **model):
    return {'class': [], 'entry': None, 'label': f'{spell} critical rate', 'check': HIT_RATIO_CHECK,
            'name': str(spell), 'entries': parts, 'riders': riders,
            'model': {'kind': 'hit_ratio', 'rate': 'critical', 'trials': trials, 'parts': parts, **model}}


def label_of(class_file, family):
    return family['label'] or entry_proc_label(class_file, family['entry'])


def manifest(*families, extra=()):
    class_file = {'name': 'Test', 'procs': [entry for family in families for entry in family['class']]}
    scenarios = []
    for family in families:
        label = label_of(class_file, family)
        for part in range(1, family['entries'] + 1):
            expectations = [{'label': label, 'check': family['check'], 'model': {**family['model'], 'part': part - 1}}]
            expectations += [{'label': rider, 'check': check, 'model': model} for rider, check, model
                             in family['riders']]
            scenarios.append({'key': f'conformance-test-proc-{family["name"]}-part-{part}',
                              'file': f'scenarios/conformance-test-proc-{family["name"]}-part-{part}.json',
                              'kind': 'proc', 'expectations': expectations})
    return {'schema': 1, 'class_file': class_file, 'scenarios': scenarios + list(extra), 'mutants': MUTANTS}


def only(document):
    families = rate_families(document)
    assert len(families) == 1, families
    return families[0]


def percent(value):
    return round(value * 100, 1)


def power(chance_pct, trials, banded=True):
    return round(drop_detection(chance_pct / 100, trials, banded=banded), 4)


def models_of(document, label):
    return [expectation['model'] for entry in document['scenarios'] for expectation in entry['expectations']
            if expectation['label'] == label]


class RateFamilyTests(unittest.TestCase):
    def test_a_proc_family_keeps_whole_parts_up_to_the_budget(self):
        family = only(manifest(proc(parts=10, attempts=231)))
        self.assertTrue(family.reduced)
        self.assertEqual((family.parts, family.part_trials, family.kept), (10, 231, 6))

    def test_trials_per_attempt_count_toward_the_budget(self):
        self.assertEqual(kept_parts(30, 80, SHORT_BUDGET, False), 19)
        family = only(manifest(proc(parts=30, attempts=40, entry_fields={'trials_per_attempt': 2})))
        self.assertEqual((family.part_trials, family.kept), (80, 19))

    def test_proc_entries_are_matched_by_label_not_by_aura(self):
        cast = proc(parts=10, attempts=150, name=f'{AURA}-cast')
        avoided = proc(parts=10, attempts=150, trigger={'action': AVOIDED, 'strikers': 10}, name=f'{AURA}-avoided')
        families = {family.label: family for family in rate_families(manifest(cast, avoided))}
        self.assertEqual(set(families), {f'{AURA} proc_rate', f'{AURA} proc_rate {AVOIDED}'})
        cast_family = families[f'{AURA} proc_rate']
        self.assertEqual((cast_family.part_trials, cast_family.kept, cast_family.reason), (150, 10, WITHIN_BUDGET))
        avoided_family = families[f'{AURA} proc_rate {AVOIDED}']
        self.assertEqual((avoided_family.part_trials, avoided_family.kept), (1500, 1))
        self.assertTrue(avoided_family.reduced)

    def test_a_hit_ratio_rate_family_counts_casts_per_arm(self):
        family = only(manifest(hit_ratio(parts=260, trials=74)))
        self.assertEqual((family.check, family.part_trials, family.kept), (HIT_RATIO_CHECK, 74, 20))
        self.assertEqual((family.target, family.target_reason, family.kept_trials), (SHORT_BUDGET, None, 1480))
        self.assertTrue(family.reduced)

    def test_a_pooled_family_keeps_at_least_two_parts(self):
        self.assertEqual(kept_parts(5, 2000, SHORT_BUDGET, True), 2)
        self.assertEqual(kept_parts(5, 2000, SHORT_BUDGET, False), 1)
        self.assertEqual(kept_parts(1, 20, SHORT_BUDGET, True), 1)
        self.assertEqual(only(manifest(hit_ratio(parts=5, trials=2000))).kept, 2)

    def test_a_family_within_the_budget_keeps_every_part(self):
        family = only(manifest(hit_ratio(parts=48, trials=24)))
        self.assertEqual((family.kept, family.reason), (48, WITHIN_BUDGET))
        self.assertFalse(family.reduced)

    def test_non_rate_labels_are_not_families(self):
        def entry(label, check, model):
            return {'key': f'conformance-test-{label}', 'file': f'scenarios/{label}.json', 'kind': 'behaviour',
                    'expectations': [{'label': label, 'check': check, 'model': model}]}
        document = manifest(extra=[entry('no-rate', HIT_RATIO_CHECK, {'kind': 'hit_ratio', 'trials': 20, 'parts': 4}),
                                   entry('delta', DELTA_CHECK, {'parts': 2}),
                                   entry('value', 'effect_value', None)])
        self.assertEqual(rate_families(document), [])

    def test_a_family_sharing_its_entries_with_another_judged_label_stays_long(self):
        shared = only(manifest(proc(riders=[('704682 trigger_count', TRIGGER_COUNT, {'parts': 10})])))
        self.assertEqual((shared.reason, shared.kept), (SHARED_ENTRIES, 10))
        riding = only(manifest(proc(riders=[('704682 energize', PROC_ENERGIZE_CHECK, {'parts': 10})])))
        self.assertTrue(riding.reduced)

    def test_a_label_with_no_or_several_class_file_entries_stays_long(self):
        missing = only(manifest(proc(class_entries=0, label=f'{AURA} proc_rate')))
        self.assertEqual((missing.reason, missing.kept), (NO_PROC_ENTRY, 10))
        self.assertEqual(only(manifest(proc(class_entries=2))).reason, AMBIGUOUS_TRIALS)

    def test_a_family_missing_parts_in_the_manifest_stays_long(self):
        family = only(manifest(proc(parts=4, entries=3)))
        self.assertEqual((family.reason, family.kept), (MISSING_PARTS, 4))

    def test_a_miss_exclusion_family_stays_long(self):
        family = only(manifest(proc(miss_exclusion={'alternative': 0.1901})))
        self.assertEqual(family.reason, MISS_EXCLUSION)

    def test_a_hit_ratio_with_a_stated_bonus_of_two_points_or_less_stays_long(self):
        for delta in (2.0, -2.0):
            with self.subTest(delta=delta):
                self.assertEqual(only(manifest(hit_ratio(expected_delta=delta))).reason, SMALL_DELTA)
        for delta in (0.0, 3.0):
            with self.subTest(delta=delta):
                self.assertTrue(only(manifest(hit_ratio(expected_delta=delta))).reduced)


class ChanceBudgetTests(unittest.TestCase):
    def test_the_target_scales_with_the_odds_against_the_stated_chance(self):
        self.assertEqual([chance_target(chance) for chance in (40.0, 15.0, 12.0, 10.0, 8.0, 5.0)],
                         [1500, 1500, 1942, 2383, 3045, 5030])
        with self.assertRaises(ValueError):
            chance_target(0.0)

    def test_a_family_stating_fifteen_percent_or_more_keeps_its_parts(self):
        for chance in (15.0, 40.0):
            for band in (None, 0.02):
                with self.subTest(chance=chance, band=band):
                    family = only(manifest(proc(parts=10, attempts=231, chance_pct=chance, band=band)))
                    self.assertEqual((family.kept, family.target, family.target_reason, family.reason),
                                     (kept_parts(10, 231, SHORT_BUDGET, False), SHORT_BUDGET, None, None))
                    self.assertEqual((family.scaled_target, family.power_at_budget, family.power_at_scaled),
                                     (None, None, None))
                    self.assertEqual(family.kept, 6)

    def test_kept_parts_are_the_fewest_whole_parts_that_reach_the_target(self):
        for chance, attempts, parts, target, kept in ((10.0, 231, 20, 2383, 11), (5.0, 600, 10, 5030, 9)):
            with self.subTest(chance=chance):
                family = only(manifest(proc(parts=parts, attempts=attempts, chance_pct=chance)))
                self.assertEqual((family.target, family.target_reason, family.kept), (target, SCALED_BY_CHANCE, kept))
                self.assertTrue(family.reduced)
                self.assertGreaterEqual(family.kept_trials, target)
                self.assertLess((family.kept - 1) * attempts, target)

    def test_a_target_reaching_the_long_count_keeps_the_family_long(self):
        for attempts in (500, 503):
            with self.subTest(attempts=attempts):
                long = manifest(proc(parts=10, attempts=attempts, chance_pct=5.0))
                family = only(long)
                self.assertEqual((family.reason, family.kept, family.target), (CHANCE_BUDGET, 10, 5030))
                self.assertFalse(family.reduced)
                short = short_manifest(long)
                self.assertEqual(short[SHORT_KEY]['unchanged'], {f'{AURA} proc_rate': CHANCE_BUDGET})
                self.assertEqual(short['scenarios'], long['scenarios'])

    def test_a_family_takes_the_scaled_target_when_it_flags_the_drop_more_often(self):
        for chance, attempts, budget_trials, kept in ((10.0, 996, 1992, 3), (12.0, 231, 1386, 9)):
            with self.subTest(chance=chance):
                family = only(manifest(proc(parts=20, attempts=attempts, chance_pct=chance, band=0.02)))
                scaled = chance_target(chance)
                self.assertEqual((family.target, family.target_reason, family.scaled_target, family.kept),
                                 (scaled, SCALED_BY_CHANCE, scaled, kept))
                self.assertEqual((family.power_at_budget, family.power_at_scaled),
                                 (power(chance, budget_trials), power(chance, kept * attempts)))
                self.assertGreater(family.power_at_scaled, family.power_at_budget)
                self.assertTrue(family.reduced)

    def test_a_family_flagging_the_drop_no_more_often_at_the_scaled_target_keeps_the_budget(self):
        for chance, parts, attempts, kept in ((5.0, 10, 946, 2), (10.0, 10, 8960, 1)):
            with self.subTest(chance=chance, attempts=attempts):
                family = only(manifest(proc(parts=parts, attempts=attempts, chance_pct=chance, band=0.02)))
                self.assertEqual((family.target, family.target_reason, family.scaled_target, family.kept),
                                 (SHORT_BUDGET, NO_POWER_GAIN, chance_target(chance), kept))
                self.assertGreaterEqual(family.power_at_budget, family.power_at_scaled)
                self.assertTrue(family.reduced)
        family = only(manifest(proc(parts=10, attempts=946, chance_pct=5.0, band=0.02)))
        self.assertEqual((family.power_at_budget, family.power_at_scaled), (power(5.0, 1892), power(5.0, 5676)))

    def test_a_banded_family_judged_between_parts_keeps_the_budget_without_a_figure(self):
        for chance, parts, attempts, kept, at_budget in ((10.0, 41, 219, 7, power(10.0, 1533)),
                                                         (8.0, 184, 40, 38, None)):
            with self.subTest(chance=chance):
                family = only(manifest(proc(parts=parts, attempts=attempts, chance_pct=chance, band=0.02)))
                self.assertEqual((family.target, family.target_reason, family.scaled_target, family.kept),
                                 (SHORT_BUDGET, POWER_NOT_MODELLED, chance_target(chance), kept))
                self.assertEqual((family.power_at_budget, family.power_at_scaled), (at_budget, None))
                self.assertTrue(family.reduced)

    def test_a_judge_without_the_band_is_modelled_at_any_number_of_kept_parts(self):
        for fields in ({}, {'band': 0.02, PER_TRIGGER: 1}):
            with self.subTest(fields=fields):
                family = only(manifest(proc(parts=41, attempts=219, chance_pct=10.0, **fields)))
                self.assertEqual((family.target, family.target_reason, family.kept), (2383, SCALED_BY_CHANCE, 11))
                self.assertEqual((family.power_at_budget, family.power_at_scaled),
                                 (power(10.0, 1533, False), power(10.0, 2409, False)))

    def test_the_block_carries_the_choice_and_both_powers(self):
        long = manifest(proc(parts=20, attempts=231, chance_pct=10.0),
                        proc(aura=OTHER_AURA, parts=10, attempts=231, chance_pct=10.0, band=0.02),
                        proc(aura=THIRD_AURA, parts=10, attempts=231))
        families = short_manifest(long)[SHORT_KEY]['families']
        fields = ('kept', 'target', 'target_reason', 'scaled_target', 'power_at_budget', 'power_at_scaled',
                  'kept_trials')
        self.assertEqual({label: tuple(family[field] for field in fields) for label, family in families.items()},
                         {f'{AURA} proc_rate': (11, 2383, SCALED_BY_CHANCE, 2383, power(10.0, 1386, False),
                                                power(10.0, 2541, False), 2541),
                          f'{OTHER_AURA} proc_rate': (6, SHORT_BUDGET, POWER_NOT_MODELLED, 2383,
                                                      power(10.0, 1386), None, 1386),
                          f'{THIRD_AURA} proc_rate': (6, SHORT_BUDGET, None, None, None, None, 1386)})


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

    def test_a_residual_interval_flags_the_drop_less_often(self):
        self.assertEqual(percent(drop_detection(0.10, 1500, z=residual_z(0.001))), 15.9)
        self.assertEqual(percent(drop_detection(0.10, 1500, z=residual_z(0.001), banded=True)), 15.9)

    def test_a_healthy_rate_flags_about_one_family_in_a_hundred(self):
        self.assertEqual(percent(drop_detection(0.15, 1500, drop=0.0)), 1.0)
        with self.assertRaises(ValueError):
            drop_detection(0.05, 1500, drop=1.0)


class ShortManifestTests(unittest.TestCase):
    def test_part_one_is_always_kept(self):
        long = manifest(proc(parts=10, attempts=231))
        family = only(long)
        keys = [entry['key'] for entry in long['scenarios']]
        self.assertEqual(family.keys, tuple(keys))
        short = short_manifest(long)
        self.assertEqual([entry['key'] for entry in short['scenarios']], keys[:6])
        self.assertEqual(short[SHORT_KEY]['families'][family.label]['keys'], keys[:6])

    def test_a_short_manifest_keeps_the_kept_entries_and_top_level_keys(self):
        within = hit_ratio(spell=300960, parts=48, trials=24)
        long = manifest(proc(parts=10, attempts=231), within)
        short = short_manifest(long)
        self.assertEqual(set(short), set(long) | {SHORT_KEY})
        self.assertEqual(short['mutants'], MUTANTS)
        self.assertEqual(short['class_file'], long['class_file'])
        kept = [entry for entry in long['scenarios'] if entry['key'] in {e['key'] for e in short['scenarios']}]
        self.assertEqual(short['scenarios'], kept)
        self.assertEqual(len(short['scenarios']), 6 + 48)
        block = short[SHORT_KEY]
        self.assertEqual(set(block), {'budget', 'families', 'unchanged'})
        self.assertEqual(block['budget'], SHORT_BUDGET)
        self.assertEqual(block['families'][f'{AURA} proc_rate'],
                         {'check': PROC_CHECK, 'parts': 10, 'kept': 6, 'part_trials': 231, 'target': SHORT_BUDGET,
                          'target_reason': None, 'scaled_target': None, 'power_at_budget': None,
                          'power_at_scaled': None, 'kept_trials': 1386,
                          'keys': [entry['key'] for entry in long['scenarios'][:6]]})
        self.assertEqual(block['unchanged'], {'300960 critical rate': WITHIN_BUDGET})
        self.assertNotIn(SHORT_KEY, long)
        self.assertEqual(len(long['scenarios']), 10 + 48)

    def test_a_short_manifest_is_never_shortened_again(self):
        with self.assertRaises(ValueError):
            short_manifest(short_manifest(manifest(proc())))

    def test_the_confirmation_manifest_holds_every_part_of_the_named_families(self):
        energize = ('704682 energize', PROC_ENERGIZE_CHECK, {'parts': 10})
        long = manifest(proc(riders=[energize]), proc(aura=OTHER_AURA), hit_ratio())
        label = f'{AURA} proc_rate'
        confirmed = confirm_manifest(long, {label})
        self.assertEqual(confirmed['scenarios'], long['scenarios'][:10])
        self.assertEqual({key: value for key, value in confirmed.items() if key != 'scenarios'},
                         {key: value for key, value in long.items() if key != 'scenarios'})
        self.assertEqual(family_labels(long, label), {label, energize[0]})


class ScaledManifestTests(unittest.TestCase):
    def test_a_manifest_without_the_short_block_is_judged_unchanged(self):
        long = manifest(proc())
        self.assertIs(scaled_manifest(long), long)

    def test_scaled_models_keep_the_long_ratio_of_minimum_to_scheduled_trials(self):
        short = short_manifest(manifest(proc(parts=10, attempts=750, minimum_trials=3152)))
        self.assertEqual(short[SHORT_KEY]['families'][f'{AURA} proc_rate']['kept'], 2)
        scaled = scaled_manifest(short)
        self.assertNotIn(SHORT_KEY, scaled)
        scaled_models = models_of(scaled, f'{AURA} proc_rate')
        self.assertEqual([(model['parts'], model['minimum_trials']) for model in scaled_models], [(2, 630), (2, 630)])

    def test_only_reduced_families_are_scaled(self):
        energize = ('704682 energize', PROC_ENERGIZE_CHECK, {'parts': 10})
        within = hit_ratio(spell=300960, parts=48, trials=24)
        no_model = ('704682 note', PROC_ENERGIZE_CHECK, None)
        short = short_manifest(manifest(proc(riders=[energize, no_model]), within))
        scaled = scaled_manifest(short)
        self.assertEqual({model['parts'] for model in models_of(scaled, f'{AURA} proc_rate')}, {6})
        self.assertEqual({model['minimum_trials'] for model in models_of(scaled, f'{AURA} proc_rate')}, {1019})
        self.assertEqual([model['parts'] for model in models_of(scaled, energize[0])], [6] * 6)
        self.assertEqual(models_of(scaled, no_model[0]), [None] * 6)
        self.assertEqual(models_of(scaled, '300960 critical rate'), models_of(short, '300960 critical rate'))
        self.assertEqual({model['parts'] for model in models_of(short, f'{AURA} proc_rate')}, {10})

    def test_a_screened_proc_family_loses_its_residual_z(self):
        residual = {'z': 3.481, 'trials': 6000}
        short = short_manifest(manifest(proc(residual=residual)))
        scaled = scaled_manifest(short)
        self.assertTrue(all('residual' not in model for model in models_of(scaled, f'{AURA} proc_rate')))
        self.assertTrue(all(model['residual'] == residual for model in models_of(short, f'{AURA} proc_rate')))


if __name__ == '__main__':
    unittest.main()
