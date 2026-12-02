import unittest

from behaviours import BEHAVIOUR_HIT_RATIO, behaviour_scenario, hit_ratio_entry_label
from compare import Verdict, behaviour_hit_ratio_verdict
import hit_ratio_stat_slope
from profile import DBC_DIR, load_class_file

KNIGHT, SHIELDGORE_TALENT, SHIELDGORE = 17, 301302, 806874
POWER_AURA, BLOCK_AURA = 10031, 10037
MAGIC_SPELL = 805074
TRIALS = 40


def entry(suffix: str) -> dict:
    return next(item for item in load_class_file(KNIGHT)['behaviours']
                if item.get('kind') == 'hit_ratio' and hit_ratio_entry_label(item) ==
                f'{SHIELDGORE_TALENT} {BEHAVIOUR_HIT_RATIO} {suffix}')


AP_ENTRY = entry('ap_slope')


class FakeRun:
    def __init__(self, values):
        self.values = values
        self.key = 'fake'
        self.status = 'completed'
        self.message = ''
        self.steps = []
        self.max_step_ms = None
        self.cast_failures = {}


def rolls(trials: int) -> list[float]:
    return [171.0 + (index * 13) % 40 for index in range(trials)]


def slope_runs(slope: float, powers=(1000.0, 3000.0), blocks=(77.0, 77.0), moved: bool = False,
               factors=(800.0, 800.0)):
    option = hit_ratio_stat_slope.model(AP_ENTRY[hit_ratio_stat_slope.NAME], 'label', TRIALS)
    reads = {arm: [(f'{arm} {mark} total', f'{arm} {mark} count') for mark in ('start', *range(1, TRIALS + 1))]
             for arm in hit_ratio_stat_slope.ARMS}
    values, total, count = {}, 0.0, 0.0
    for arm, power, block, done in zip(hit_ratio_stat_slope.ARMS, powers, blocks, factors):
        marks = reads[arm]
        values[marks[0][0]], values[marks[0][1]] = total, count
        for trial, ((total_label, count_label), roll) in enumerate(zip(marks[1:], rolls(TRIALS)), start=1):
            total, count = total + (roll + slope * power + block) * done / 1000, count + 1
            values[option['reads'][arm][hit_ratio_stat_slope.DONE_FACTOR][trial - 1]] = done
            values[total_label], values[count_label] = total, count
            read_power = power + 1 if moved and arm == 'treatment' and trial == TRIALS else power
            values[option['reads'][arm]['attack_power'][trial - 1]] = read_power
            values[option['reads'][arm]['block_value'][trial - 1]] = block
    model = {'kind': 'hit_ratio', 'reads': reads, 'expected': 0.35, 'expected_bonus': -65.0, 'trials': TRIALS,
             'trial_limit': 111, 'minimum_hits': 1, 'metric': 'spell_damage_total',
             hit_ratio_stat_slope.NAME: option}
    return model, [FakeRun(values)]


def judged(slope: float, **changes) -> Verdict:
    model, runs = slope_runs(slope, **changes)
    base = Verdict('label', 'alert', None, None, None, None, '', 'fake-key', SHIELDGORE_TALENT, SHIELDGORE,
                   BEHAVIOUR_HIT_RATIO)
    return behaviour_hit_ratio_verdict(base, runs, model)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class StatSlopeScenarioTests(unittest.TestCase):
    def test_both_stats_are_read_before_every_observed_cast_of_each_arm(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(KNIGHT), AP_ENTRY)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == SHIELDGORE]
        self.assertEqual(len(casts), 2 * TRIALS)
        for metric in ('attack_power', 'block_value', hit_ratio_stat_slope.DONE_METRIC):
            reads = [index for index, step in enumerate(steps) if step['action'] == 'assert'
                     and hit_ratio_stat_slope.NAME in step['label'] and step['metric'] == metric]
            self.assertEqual(len(reads), 2 * TRIALS)
            for read, cast in zip(reads, casts):
                self.assertLess(read, cast)
                self.assertFalse([step for step in steps[read:cast] if step['action'] == 'set_aura'])
        amounts = [step['amount'] for step in steps if step['action'] == 'set_aura' and step['spell'] == POWER_AURA
                   and 'amount' in step]
        self.assertEqual(amounts, [1000] * TRIALS + [3000] * TRIALS)
        option = expectation.model[hit_ratio_stat_slope.NAME]
        self.assertEqual((option['stat'], option['coefficient'], option['held'], option['done_factor']),
                         ('attack_power', 0.35, ['block_value'], True))
        probes = [step for step in steps if step.get('metric') == hit_ratio_stat_slope.DONE_METRIC]
        self.assertEqual({(step['spell'], step['target']) for step in probes}, {(SHIELDGORE, 'dummy')})
        self.assertIn('must differ by 0.35 times the attack_power difference', scenario['contract'])
        self.assertIn('times the damage-done factor', scenario['contract'])
        self.assertIn('the ratio of the arms is not judged', scenario['contract'])
        self.assertNotIn('must give the stated bonus', scenario['contract'])

    def test_the_block_value_entry_reads_block_value_as_its_slope_and_holds_attack_power(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(KNIGHT), entry('block_slope'))
        option = expectation.model[hit_ratio_stat_slope.NAME]
        self.assertEqual((option['stat'], option['held']), ('block_value', ['attack_power']))
        amounts = [step['amount'] for step in scenario['steps'] if step['action'] == 'set_aura'
                   and step['spell'] == BLOCK_AURA and 'amount' in step]
        self.assertEqual(amounts, [1000] * TRIALS)

    def test_an_entry_without_the_option_reads_no_stat_slope(self):
        plain = {key: value for key, value in AP_ENTRY.items() if key != hit_ratio_stat_slope.NAME}
        plain = {**plain, 'expected': 1.5}
        scenario, [expectation] = behaviour_scenario(load_class_file(KNIGHT), plain)
        self.assertNotIn(hit_ratio_stat_slope.NAME, expectation.model)
        self.assertFalse([step for step in scenario['steps'] if hit_ratio_stat_slope.NAME in step.get('label', '')])
        self.assertIn('must give the stated bonus of +50%', scenario['contract'])

    def test_the_option_is_refused_outside_its_shape(self):
        option = AP_ENTRY[hit_ratio_stat_slope.NAME]
        for raw in ({**option, 'stat': 'spell_power'}, {**option, 'coefficient': 0}, {**option, 'source': ' '},
                    {**option, 'held': ['attack_power']}, {**option, 'extra': 1}, 'yes', {**option, 'done_factor': 1},
                    {key: value for key, value in option.items() if key != 'source'}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(KNIGHT), {**AP_ENTRY, hit_ratio_stat_slope.NAME: raw})
        with self.assertRaisesRegex(ValueError, 'is the coefficient'):
            behaviour_scenario(load_class_file(KNIGHT), {**AP_ENTRY, 'expected': 1.35})
        with self.assertRaisesRegex(ValueError, 'DmgClass 1'):
            behaviour_scenario(load_class_file(KNIGHT), {**AP_ENTRY, 'observe_spell': MAGIC_SPELL,
                                                         'learn': [MAGIC_SPELL]})
        with self.assertRaisesRegex(ValueError, 'rate'):
            behaviour_scenario(load_class_file(KNIGHT), {**AP_ENTRY, 'rate': 'critical', 'expected_points': 1,
                                                         'critical': None})


class StatSlopeJudgeTests(unittest.TestCase):
    def test_the_stated_coefficient_on_the_read_attack_power_difference_passes(self):
        verdict = judged(0.35)
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.expected, 560.0)
        self.assertIn('attack_power 1000 control and 3000 treatment, block_value 77 in both arms, damage-done factor '
                      '0.8', verdict.explanation)
        self.assertIn('0.35 x 2000 x 0.8 = 560', verdict.explanation)
        self.assertIn('measured coefficient 0.35 per point', verdict.explanation)

    def test_mutant_a_server_at_another_coefficient_alerts(self):
        for slope in (0.30, 0.40, 0.70, 0.0):
            with self.subTest(slope=slope):
                self.assertEqual(judged(slope).status, 'alert')

    def test_mutant_an_unread_damage_factor_alerts(self):
        model, runs = slope_runs(0.35)
        option = model[hit_ratio_stat_slope.NAME]
        model[hit_ratio_stat_slope.NAME] = {**option, 'done_factor': False,
                                            'reads': {arm: {key: labels for key, labels in reads.items()
                                                            if key != hit_ratio_stat_slope.DONE_FACTOR}
                                                      for arm, reads in option['reads'].items()}}
        base = Verdict('label', 'alert', None, None, None, None, '', 'fake-key', SHIELDGORE_TALENT, SHIELDGORE,
                       BEHAVIOUR_HIT_RATIO)
        self.assertEqual(behaviour_hit_ratio_verdict(base, runs, model).status, 'alert')

    def test_seeded_stat_faults_are_not_judged(self):
        for changes, text in (({'powers': (1000.0, 1000.0)}, 'the arms read the same attack_power'),
                              ({'blocks': (77.0, 100.0)}, 'the held block_value differs'),
                              ({'moved': True}, 'moved between its trials'),
                              ({'factors': (800.0, 1000.0)}, 'the held done_factor differs')):
            with self.subTest(changes=changes):
                verdict = judged(0.35, **changes)
                self.assertEqual(verdict.status, 'unmeasured')
                self.assertIn(text, verdict.explanation)

    def test_a_missing_stat_read_is_not_judged(self):
        model, runs = slope_runs(0.35)
        del runs[0].values[model[hit_ratio_stat_slope.NAME]['reads']['control']['attack_power'][3]]
        base = Verdict('label', 'alert', None, None, None, None, '', 'fake-key', SHIELDGORE_TALENT, SHIELDGORE,
                       BEHAVIOUR_HIT_RATIO)
        verdict = behaviour_hit_ratio_verdict(base, runs, model)
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn('reads nothing', verdict.explanation)


if __name__ == '__main__':
    unittest.main()
