import unittest

from behaviours import BEHAVIOUR_HIT_RATIO, behaviour_scenario, hit_ratio_entry_label
from compare import Verdict, missing_measurement
import hit_ratio_mean_ratio
from profile import DBC_DIR, load_fixture_class_file

GUIDANCE, QUICK_SHOT, HORN = 532261, 572732, 800086
QUOTE = ('Increases your Physical and Nature damage dealt by $632512s1% for each War Falcon or Dragonhawk you have '
         'active.')
BASE = {'spell': GUIDANCE, 'kind': 'hit_ratio', 'quote': QUOTE,
        'expected': 1.01, 'observe_spell': QUICK_SHOT, 'learn': [573056], 'cast_power': 100, 'dummy_distance': 10,
        'control': {'casts': [{'spell': HORN, 'target': 'caster'}]},
        'treatment': {'casts': [{'spell': HORN, 'target': 'caster'}], 'learn': [GUIDANCE]}, 'critical': False,
        'trials': 6}
PARTNER = {**BASE, 'name': 'Guidance (partner entry)', 'variant': 'partner', 'label_suffix': 'partner'}
PARTNER_LABEL = hit_ratio_entry_label(PARTNER)
OPTION = {'of': PARTNER_LABEL, 'arm': 'control', 'expected': 1.4486}
OWN = {**BASE, 'name': 'Guidance (own entry)', 'variant': 'own', 'label_suffix': 'own',
       hit_ratio_mean_ratio.NAME: OPTION, 'parts': 2}


def class_file(*entries) -> dict:
    loaded = load_fixture_class_file(23)
    return {**loaded, 'behaviours': [*loaded.get('behaviours', []), *entries]}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class MeanRatioGenerationTests(unittest.TestCase):
    def test_the_entry_adds_a_ratio_expectation_on_its_own_arm_reads(self):
        scenario, expectations = behaviour_scenario(class_file(PARTNER, OWN), OWN)
        own, ratio = expectations
        self.assertEqual(ratio.label, f'{own.label} {hit_ratio_mean_ratio.NAME}')
        self.assertEqual(ratio.check, BEHAVIOUR_HIT_RATIO)
        option = ratio.model[hit_ratio_mean_ratio.NAME]
        self.assertEqual((option['of'], option['arm'], option['expected']), (PARTNER_LABEL, 'control', 1.4486))
        self.assertEqual([list(read) for read in option['reads']],
                         [list(read) for read in own.model['reads']['control']])
        self.assertEqual((ratio.model['parts'], ratio.model['metric']), (2, 'spell_damage_total'))
        self.assertIn(f'that of "{PARTNER_LABEL}"', scenario['contract'])

    def test_an_entry_without_the_option_keeps_one_expectation(self):
        _, expectations = behaviour_scenario(class_file(PARTNER), PARTNER)
        self.assertEqual(len(expectations), 1)

    def test_the_option_is_refused_outside_its_shape(self):
        shapes = ([], {'of': PARTNER_LABEL, 'arm': 'both', 'expected': 1.4}, {'of': PARTNER_LABEL, 'arm': 'control'},
                  {**OPTION, 'expected': 0}, {**OPTION, 'band_points': 3}, {**OPTION, 'extra': 1})
        for raw in shapes:
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(class_file(PARTNER), {**OWN, hit_ratio_mean_ratio.NAME: raw})

    def test_the_partner_must_exist_differ_and_count_the_same_hits(self):
        cases = ((class_file(OWN), OWN),
                 (class_file(PARTNER, OWN), {**OWN, hit_ratio_mean_ratio.NAME: {**OPTION, 'of': 'missing label'}}),
                 (class_file(PARTNER, OWN), {**OWN, hit_ratio_mean_ratio.NAME: {
                     **OPTION, 'of': hit_ratio_entry_label(OWN)}}),
                 (class_file({**PARTNER, 'critical': True}, OWN), OWN),
                 (class_file(PARTNER, OWN), {**OWN, 'rate': 'critical', 'expected_points': 1, 'critical': None}))
        for loaded, entry in cases:
            with self.subTest(entry=entry.get('label_suffix')), self.assertRaises(ValueError):
                behaviour_scenario(loaded, entry)


class FakeRun:
    def __init__(self, values):
        self.values = values
        self.key = 'fake'
        self.status = 'completed'
        self.message = ''
        self.steps = []
        self.max_step_ms = None
        self.cast_failures = {}


def reads(prefix: str, trials: int) -> list[list[str]]:
    return [[f'{prefix} {mark} total', f'{prefix} {mark} count'] for mark in ('start', *range(1, trials + 1))]


def part(prefix: str, mean: float, trials: int) -> FakeRun:
    values, total = {}, 0.0
    for index, (total_label, count_label) in enumerate(reads(prefix, trials)):
        values[total_label], values[count_label] = total, float(index)
        total += mean + ((index * 7) % 11 - 5)
    return FakeRun(values)


TRIALS = 110


def judged(expected: float, own_parts: int = 2, partner_parts: int = 1, partner_ran: int | None = None,
           partner_metric: str = 'spell_damage_total') -> Verdict:
    option = {'of': 'partner', 'arm': 'control', 'expected': expected, 'reads': reads('own', TRIALS)}
    own_model = {'kind': 'hit_ratio', hit_ratio_mean_ratio.NAME: option, 'parts': own_parts, 'minimum_hits': 1,
                 'metric': 'spell_damage_total'}
    partner_model = {'kind': 'hit_ratio', 'reads': {'control': reads('partner', TRIALS),
                                                    'treatment': reads('partner treatment', TRIALS)},
                     'parts': partner_parts, 'minimum_hits': 1, 'metric': partner_metric}
    own_runs = [part('own', 520.0, TRIALS) for _ in range(own_parts)]
    partner_runs = [part('partner', 358.0, TRIALS)
                    for _ in range(partner_parts if partner_ran is None else partner_ran)]
    base = Verdict('own mean_ratio', 'alert', None, None, None, None, '', 'fake', 582530, 582530, BEHAVIOUR_HIT_RATIO)
    return hit_ratio_mean_ratio.judge(base, own_runs, own_model, partner_runs, partner_model, missing_measurement)


class MeanRatioJudgeTests(unittest.TestCase):
    def test_pooled_means_of_two_entries_give_the_stated_ratio(self):
        verdict = judged(520.0 / 358.0)
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.measured, (520.0 / 358.0 - 1) * 100, places=6)
        self.assertIn('of the control arm of "partner", ratio 1.4525', verdict.explanation)
        self.assertEqual(verdict.detail['parts'], [2, 1])

    def test_mutant_the_ratio_without_the_doubling_alerts(self):
        self.assertEqual(judged(0.7243).status, 'alert')

    def test_seeded_missing_parts_or_another_metric_are_not_judged(self):
        for changes in ({'partner_ran': 0}, {'partner_parts': 2, 'partner_ran': 1},
                        {'partner_metric': 'melee_damage_total'}):
            with self.subTest(changes=changes):
                self.assertEqual(judged(1.4525, **changes).status, 'unmeasured')

    def test_a_missing_read_is_not_judged(self):
        verdict = judged(1.4525)
        self.assertEqual(verdict.status, 'ok')
        option = {'of': 'partner', 'arm': 'control', 'expected': 1.4525, 'reads': reads('own', TRIALS + 1)}
        own_model = {'kind': 'hit_ratio', hit_ratio_mean_ratio.NAME: option, 'parts': 1, 'minimum_hits': 1,
                     'metric': 'spell_damage_total'}
        partner_model = {'kind': 'hit_ratio', 'reads': {'control': reads('partner', TRIALS)}, 'parts': 1,
                         'minimum_hits': 1, 'metric': 'spell_damage_total'}
        base = Verdict('own mean_ratio', 'alert', None, None, None, None, '', 'fake', 1, 1, BEHAVIOUR_HIT_RATIO)
        missing = hit_ratio_mean_ratio.judge(base, [part('own', 520.0, TRIALS)], own_model,
                                             [part('partner', 358.0, TRIALS)], partner_model, missing_measurement)
        self.assertEqual(missing.status, 'unmeasured')


AP_FIXTURE = [35785, 1]
PER_CAST = {'hits': 5, 'of_hits': 1, 'source': 'seeded: five strikes per cast of the own spell, one of the other',
            'shared_auras': [AP_FIXTURE]}
OTHER_SPELL = 573026
CAST_PARTNER = {**PARTNER, 'observe_spell': OTHER_SPELL,
                'control': {**BASE['control'], 'auras': [AP_FIXTURE]}}
CAST_OWN = {**OWN, 'control': {**BASE['control'], 'auras': [AP_FIXTURE]},
            hit_ratio_mean_ratio.NAME: {**OPTION, 'per_cast': PER_CAST}}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class PerCastGenerationTests(unittest.TestCase):
    def test_a_per_cast_ratio_compares_another_observed_spell_under_the_shared_fixture(self):
        scenario, (_, ratio) = behaviour_scenario(class_file(CAST_PARTNER, CAST_OWN), CAST_OWN)
        option = ratio.model[hit_ratio_mean_ratio.NAME]
        self.assertEqual(option['per_cast'], PER_CAST)
        self.assertIn('the per-cast mean of this entry\'s control arm (its per-hit mean times 5 landed hits per cast)',
                      scenario['contract'])
        self.assertIn(PER_CAST['source'], scenario['contract'])

    def test_without_per_cast_another_observed_spell_is_refused(self):
        own = {**CAST_OWN, hit_ratio_mean_ratio.NAME: OPTION}
        with self.assertRaises(ValueError):
            behaviour_scenario(class_file(CAST_PARTNER, own), own)

    def test_a_per_cast_ratio_needs_the_same_caster_fixture_and_the_shared_auras(self):
        no_aura = {**CAST_PARTNER, 'control': BASE['control']}
        cases = ((class_file(CAST_PARTNER), CAST_OWN),
                 (class_file({**CAST_PARTNER, 'weapon_set': 'Soul'}, CAST_OWN), CAST_OWN),
                 (class_file({**CAST_PARTNER, 'fixture': {'attack_power': 1}}, CAST_OWN), CAST_OWN),
                 (class_file({**CAST_PARTNER, 'critical': True}, CAST_OWN), CAST_OWN),
                 (class_file(no_aura, CAST_OWN), CAST_OWN))
        for loaded, entry in cases:
            with self.subTest(partner=loaded['behaviours'][-2:]), self.assertRaises(ValueError):
                behaviour_scenario(loaded, entry)

    def test_a_malformed_per_cast_is_refused(self):
        for raw in ({**PER_CAST, 'hits': 0}, {**PER_CAST, 'of_hits': True}, {**PER_CAST, 'source': ' '},
                    {**PER_CAST, 'shared_auras': []}, {**PER_CAST, 'shared_auras': [35785]},
                    {**PER_CAST, 'extra': 1}, {key: value for key, value in PER_CAST.items() if key != 'source'}):
            own = {**CAST_OWN, hit_ratio_mean_ratio.NAME: {**OPTION, 'per_cast': raw}}
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(class_file(CAST_PARTNER, own), own)


def landed_part(prefix: str, per_hit: float, hits: int, trials: int) -> FakeRun:
    values, total = {}, 0.0
    for index, (total_label, count_label) in enumerate(reads(prefix, trials)):
        values[total_label], values[count_label] = total, float(index * hits)
        total += per_hit * hits + ((index * 7) % 11 - 5)
    return FakeRun(values)


def judged_per_cast(expected: float, hits: int, landed: int = 5) -> Verdict:
    option = {'of': 'partner', 'arm': 'control', 'expected': expected, 'reads': reads('own', TRIALS),
              'per_cast': {**PER_CAST, 'hits': hits}}
    own_model = {'kind': 'hit_ratio', hit_ratio_mean_ratio.NAME: option, 'parts': 1, 'minimum_hits': 1,
                 'metric': 'spell_damage_total'}
    partner_model = {'kind': 'hit_ratio', 'reads': {'control': reads('partner', TRIALS)}, 'parts': 1,
                     'minimum_hits': 1, 'metric': 'spell_damage_total'}
    base = Verdict('own mean_ratio', 'alert', None, None, None, None, '', 'fake', 1, 1, BEHAVIOUR_HIT_RATIO)
    return hit_ratio_mean_ratio.judge(base, [landed_part('own', 104.0, landed, TRIALS)], own_model,
                                      [part('partner', 358.0, TRIALS)], partner_model, missing_measurement)


class PerCastJudgeTests(unittest.TestCase):
    def test_per_cast_means_give_the_stated_ratio(self):
        verdict = judged_per_cast(520.0 / 358.0, hits=5)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        self.assertAlmostEqual(verdict.measured, (520.0 / 358.0 - 1) * 100, places=6)
        self.assertTrue(verdict.explanation.startswith('per-cast mean 520 over 550 hits'), verdict.explanation)
        self.assertEqual(verdict.detail['per_cast']['landed_per_trial'], [5.0, 1.0])

    def test_mutant_the_per_hit_ratio_alerts(self):
        self.assertEqual(judged_per_cast(104.0 / 358.0, hits=5).status, 'alert')

    def test_a_trial_with_more_hits_than_stated_is_not_judged(self):
        verdict = judged_per_cast(520.0 / 358.0, hits=4)
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn('a trial of own landed 5 hits, over its stated count per cast', verdict.explanation)
        missed_one = judged_per_cast(520.0 / 358.0, hits=5, landed=4)
        self.assertEqual(missed_one.status, 'ok', missed_one.explanation)
        self.assertEqual(missed_one.detail['per_cast']['landed_per_trial'], [4.0, 1.0])
