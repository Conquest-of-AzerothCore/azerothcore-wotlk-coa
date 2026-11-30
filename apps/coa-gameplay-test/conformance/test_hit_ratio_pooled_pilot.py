import math
import unittest

from behaviours import (BEHAVIOUR_HIT_RATIO, NotModelled, behaviour_scenario, hit_ratio_entry_label,
                        pooled_pilot_size, sized_behaviour)
from compare import Verdict, behaviour_hit_ratio_verdict
import hit_ratio_amounts
from profile import DBC_DIR, load_fixture_class_file

GUIDANCE, QUICK_SHOT, HORN = 532261, 572732, 800086
PILOT_TRIALS = 20
ENTRY = {'spell': GUIDANCE, 'name': 'Guidance (+1% Physical damage with one Dragonhawk)', 'kind': 'hit_ratio',
         'variant': 'one_dragonhawk_damage', 'label_suffix': 'one_dragonhawk_damage',
         'quote': 'Increases your Physical and Nature damage dealt by $632512s1% for each War Falcon or Dragonhawk '
                  'you have active.',
         'expected': 1.01, 'observe_spell': QUICK_SHOT, 'learn': [573056], 'cast_wait_ms': 10300, 'cast_power': 100,
         'dummy_distance': 10, 'control': {'casts': [{'spell': HORN, 'target': 'caster'}]},
         'treatment': {'casts': [{'spell': HORN, 'target': 'caster'}], 'learn': [GUIDANCE]}, 'critical': False,
         'trials': 15, 'parts': 18}
AMOUNTS = [[GUIDANCE, 0, 1]]


class FakeRun:
    def __init__(self, values):
        self.values = values
        self.key = 'fake'
        self.status = 'completed'
        self.message = ''
        self.steps = []
        self.max_step_ms = None
        self.cast_failures = {}


def class_file() -> dict:
    return load_fixture_class_file(23)


def trial_limit(entry: dict) -> int:
    _, [expectation] = behaviour_scenario(class_file(), {**entry, 'trials': 1, 'parts': 1})
    return int(expectation.model['trial_limit'])


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class PooledPilotSizeTests(unittest.TestCase):
    def test_a_pilot_that_fits_one_scenario_keeps_its_twenty_trials(self):
        short = {**ENTRY, 'cast_wait_ms': 0}
        self.assertGreaterEqual(trial_limit(short), PILOT_TRIALS)
        self.assertEqual(pooled_pilot_size(class_file(), short, PILOT_TRIALS), PILOT_TRIALS)

    def test_a_long_trial_pilot_pools_its_twenty_trials_over_parts_that_each_fit(self):
        limit = trial_limit(ENTRY)
        self.assertLess(limit, PILOT_TRIALS)
        with self.assertRaises(NotModelled):
            behaviour_scenario(class_file(), {**ENTRY, 'trials': PILOT_TRIALS})
        size = pooled_pilot_size(class_file(), ENTRY, PILOT_TRIALS)
        parts = math.ceil(PILOT_TRIALS / limit)
        self.assertEqual(size, {'trials': math.ceil(PILOT_TRIALS / parts), 'parts': parts})
        self.assertGreaterEqual(size['trials'] * size['parts'], PILOT_TRIALS)
        sized = sized_behaviour(ENTRY, {hit_ratio_entry_label(ENTRY): size})
        self.assertEqual((sized['trials'], sized['parts']), (size['trials'], size['parts']))
        behaviour_scenario(class_file(), sized)

    def test_a_plain_trial_count_still_sizes_the_entry_trials_only(self):
        sized = sized_behaviour(ENTRY, {hit_ratio_entry_label(ENTRY): 12})
        self.assertEqual((sized['trials'], sized['parts']), (12, ENTRY['parts']))

    def test_the_prove_pilot_sizes_each_hit_ratio_label_of_its_entries(self):
        from conformance import pooled_pilot_sizes
        label = hit_ratio_entry_label(ENTRY)
        sizes = pooled_pilot_sizes(class_file(), [ENTRY], {label: PILOT_TRIALS, 'other label': PILOT_TRIALS})
        self.assertEqual(list(sizes), [label])
        self.assertIsInstance(sizes[label], dict)


    def test_generated_trials_beyond_one_scenario_get_the_scenario_limit_as_their_ceiling(self):
        from conformance import generated_trial_ceilings
        limit = trial_limit(ENTRY)
        over, fits = {**ENTRY, 'trials': limit + 1}, {**ENTRY, 'trials': limit}
        with self.assertRaises(NotModelled):
            behaviour_scenario(class_file(), over)
        self.assertEqual(generated_trial_ceilings(class_file(), [over]), {hit_ratio_entry_label(over): limit})
        self.assertEqual(generated_trial_ceilings(class_file(), [fits]), {})
        behaviour_scenario(class_file(), sized_behaviour(over, {hit_ratio_entry_label(over): limit}))


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class TreatmentAmountReadTests(unittest.TestCase):
    def test_the_amount_is_read_before_every_treatment_observed_cast_and_never_in_the_control_arm(self):
        scenario, [expectation] = behaviour_scenario(class_file(), {**ENTRY, hit_ratio_amounts.NAME: AMOUNTS})
        steps = scenario['steps']
        reads = [index for index, step in enumerate(steps) if step['action'] == 'assert'
                 and step['metric'] == 'aura_amount' and step.get('spell') == GUIDANCE]
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == QUICK_SHOT]
        self.assertEqual(len(casts), 2 * ENTRY['trials'])
        self.assertEqual(len(reads), ENTRY['trials'])
        for read, cast in zip(reads, casts[ENTRY['trials']:]):
            self.assertLess(read, cast)
            self.assertFalse([step for step in steps[read + 1:cast] if step['action'] == 'cast'
                              and step['spell'] == HORN])
        self.assertLess(casts[ENTRY['trials'] - 1], reads[0])
        self.assertEqual(steps[reads[0]]['effect'], 0)
        self.assertEqual(len(expectation.model[hit_ratio_amounts.NAME]['reads']), ENTRY['trials'])
        self.assertIn(f'{GUIDANCE} effect 0 = 1 are read before every treatment observed cast', scenario['contract'])

    def test_an_entry_without_the_option_is_unchanged(self):
        plain, [plain_expectation] = behaviour_scenario(class_file(), ENTRY)
        self.assertNotIn(hit_ratio_amounts.NAME, plain_expectation.model)
        self.assertFalse([step for step in plain['steps'] if step.get('metric') == 'aura_amount'])

    def test_the_option_is_refused_outside_its_shape(self):
        for raw in ([], [[GUIDANCE, 3, 1]], [[GUIDANCE, 0]], [[GUIDANCE, 0, 1.5]], 'yes'):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(class_file(), {**ENTRY, hit_ratio_amounts.NAME: raw})
        with self.assertRaisesRegex(ValueError, hit_ratio_amounts.NAME):
            behaviour_scenario(class_file(), {**ENTRY, hit_ratio_amounts.NAME: AMOUNTS, 'rate': 'critical',
                                              'expected_points': 1, 'critical': None})


def hits(trials: int) -> list[float]:
    return [1000.0 + 10.0 * ((index * 7) % 11 - 5) for index in range(trials)]


def pooled_runs(parts: int, trials: int, ratio: float, amount: float | None = 1.0, missing_part: int | None = None):
    reads = {arm: [(f'{arm} {mark} total', f'{arm} {mark} count') for mark in ('start', *range(1, trials + 1))]
             for arm in ('control', 'treatment')}
    option = hit_ratio_amounts.model([tuple(AMOUNTS[0])], 'label', trials)
    runs = []
    for part in range(parts):
        values, total, count = {}, 0.0, 0.0
        for arm, factor in (('control', 1.0), ('treatment', ratio)):
            marks = reads[arm]
            values[marks[0][0]], values[marks[0][1]] = total, count
            for (total_label, count_label), hit in zip(marks[1:], hits(trials)):
                total, count = total + hit * factor, count + 1
                values[total_label], values[count_label] = total, count
        for read, _ in option['reads']:
            if amount is not None and part != missing_part:
                values[read] = amount
        runs.append(FakeRun(values))
    return reads, option, runs


def judged(expected: float, ratio: float = 1.01, **changes) -> Verdict:
    parts, trials = 4, 100
    reads, option, runs = pooled_runs(parts, trials, ratio, **changes)
    model = {'kind': 'hit_ratio', 'reads': reads, 'expected': expected, 'expected_bonus': (expected - 1) * 100,
             'trials': trials, 'trial_limit': 111, 'minimum_hits': 1, 'metric': 'spell_damage_total',
             'parts': parts, hit_ratio_amounts.NAME: option}
    base = Verdict('label', 'alert', None, None, None, None, '', 'fake-key', GUIDANCE, GUIDANCE, BEHAVIOUR_HIT_RATIO)
    return behaviour_hit_ratio_verdict(base, runs, model)


class TreatmentAmountJudgeTests(unittest.TestCase):
    def test_pooled_parts_with_the_cause_held_at_every_trial_are_judged(self):
        verdict = judged(1.01)
        self.assertEqual(verdict.status, 'ok')
        self.assertIn('the treatment aura amounts held at all 400 reads', verdict.explanation)
        self.assertIn('4 parts pooled', verdict.explanation)

    def test_mutant_a_stated_five_percent_bonus_alerts_on_the_same_pooled_hits(self):
        self.assertEqual(judged(1.05).status, 'alert')

    def test_seeded_absent_cause_is_not_judged(self):
        for changes in ({'amount': 0.0}, {'amount': 2.0}, {'missing_part': 2}):
            with self.subTest(changes=changes):
                verdict = judged(1.01, **changes)
                self.assertEqual(verdict.status, 'unmeasured')
                self.assertIn('the treatment cause was absent', verdict.explanation)
