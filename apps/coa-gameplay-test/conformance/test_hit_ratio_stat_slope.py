import unittest

from behaviours import BEHAVIOUR_HIT_RATIO, behaviour_scenario, hit_ratio_entry_label
from compare import Verdict, behaviour_hit_ratio_verdict
import hit_ratio_stat_slope
from profile import DBC_DIR, load_class_file

KNIGHT, SHIELDGORE_TALENT, SHIELDGORE = 17, 301302, 806874
POWER_AURA, BLOCK_AURA = 10031, 10037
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

    def test_a_stamina_slope_reads_the_stamina_stat_and_holds_attack_power(self):
        raw = {**AP_ENTRY[hit_ratio_stat_slope.NAME], 'stat': 'stamina', 'held': ['attack_power']}
        scenario, [expectation] = behaviour_scenario(load_class_file(KNIGHT),
                                                     {**AP_ENTRY, hit_ratio_stat_slope.NAME: raw})
        option = expectation.model[hit_ratio_stat_slope.NAME]
        self.assertEqual((option['stat'], option['held']), ('stamina', ['attack_power']))
        reads = [step for step in scenario['steps'] if step['action'] == 'assert'
                 and step['label'].endswith(' 1') and f'{hit_ratio_stat_slope.NAME} stamina' in step['label']]
        self.assertEqual([(step['metric'], step['stat'], step['actor']) for step in reads],
                         [('stat', 2, 'caster'), ('stat', 2, 'caster')])
        self.assertIn('must differ by 0.35 times the stamina difference', scenario['contract'])

    def test_an_entry_without_the_option_reads_no_stat_slope(self):
        plain = {key: value for key, value in AP_ENTRY.items() if key != hit_ratio_stat_slope.NAME}
        plain = {**plain, 'expected': 1.5}
        scenario, [expectation] = behaviour_scenario(load_class_file(KNIGHT), plain)
        self.assertNotIn(hit_ratio_stat_slope.NAME, expectation.model)
        self.assertFalse([step for step in scenario['steps'] if hit_ratio_stat_slope.NAME in step.get('label', '')])
        self.assertIn('must give the stated bonus of +50%', scenario['contract'])

    def test_the_option_is_refused_outside_its_shape(self):
        option = AP_ENTRY[hit_ratio_stat_slope.NAME]
        for raw in ({**option, 'stat': 'spell_power'}, {**option, 'school': 2}, {**option, 'coefficient': 0},
                    {**option, 'stat': 'spell_power', 'school': 0}, {**option, 'stat': 'spell_power', 'school': 7},
                    {**option, 'stat': 'spell_power', 'school': True}, {**option, 'source': ' '},
                    {**option, 'held': ['attack_power']}, {**option, 'extra': 1}, 'yes', {**option, 'done_factor': 1},
                    {key: value for key, value in option.items() if key != 'source'}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(KNIGHT), {**AP_ENTRY, hit_ratio_stat_slope.NAME: raw})
        with self.assertRaisesRegex(ValueError, 'is the coefficient'):
            behaviour_scenario(load_class_file(KNIGHT), {**AP_ENTRY, 'expected': 1.35})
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


SEEKING_FLAME = 560668
SP_ENTRY = next(item for item in load_class_file(KNIGHT)['behaviours']
                if item.get('kind') == 'hit_ratio' and hit_ratio_entry_label(item) ==
                f'{SEEKING_FLAME} {BEHAVIOUR_HIT_RATIO} sp_slope')


def spell_power_runs(slope: float, powers=(1000.0, 3000.0), factors=(800.0, 800.0)):
    option = hit_ratio_stat_slope.model(SP_ENTRY[hit_ratio_stat_slope.NAME], 'label', TRIALS, 1)
    reads = {arm: [(f'{arm} {mark} total', f'{arm} {mark} count') for mark in ('start', *range(1, TRIALS + 1))]
             for arm in hit_ratio_stat_slope.ARMS}
    values, total, count = {}, 0.0, 0.0
    for arm, power, done in zip(hit_ratio_stat_slope.ARMS, powers, factors):
        marks = reads[arm]
        values[marks[0][0]], values[marks[0][1]] = total, count
        for trial, ((total_label, count_label), roll) in enumerate(zip(marks[1:], rolls(TRIALS)), start=1):
            total, count = total + (roll + 600 + slope * power + 0.33 * 400) * done / 1000, count + 1
            values[total_label], values[count_label] = total, count
            values[option['reads'][arm][hit_ratio_stat_slope.DONE_FACTOR][trial - 1]] = done
            values[option['reads'][arm]['spell_power'][trial - 1]] = power
            values[option['reads'][arm]['attack_power'][trial - 1]] = 400.0
    model = {'kind': 'hit_ratio', 'reads': reads, 'expected': 0.336188, 'expected_bonus': -65.0, 'trials': TRIALS,
             'trial_limit': 111, 'minimum_hits': 1, 'metric': 'spell_damage_total',
             hit_ratio_stat_slope.NAME: option}
    base = Verdict('label', 'alert', None, None, None, None, '', 'fake-key', SEEKING_FLAME, SEEKING_FLAME,
                   BEHAVIOUR_HIT_RATIO)
    return behaviour_hit_ratio_verdict(base, [FakeRun(values)], model)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SpellPowerSlopeScenarioTests(unittest.TestCase):
    def test_the_school_spell_power_and_the_magic_done_factor_are_read_before_every_cast(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(KNIGHT), SP_ENTRY)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast'
                 and step['spell'] == SEEKING_FLAME]
        self.assertEqual(len(casts), 2 * TRIALS)
        for metric in ('spell_power', 'attack_power', hit_ratio_stat_slope.MAGIC_DONE_METRIC):
            reads = [index for index, step in enumerate(steps) if step['action'] == 'assert'
                     and hit_ratio_stat_slope.NAME in step['label'] and step['metric'] == metric]
            self.assertEqual(len(reads), 2 * TRIALS)
            for read, cast in zip(reads, casts):
                self.assertLess(read, cast)
        self.assertEqual({step['school'] for step in steps if step.get('metric') == 'spell_power'
                          and hit_ratio_stat_slope.NAME in step.get('label', '')}, {2})
        self.assertFalse([step for step in steps if step.get('metric') == hit_ratio_stat_slope.DONE_METRIC])
        option = expectation.model[hit_ratio_stat_slope.NAME]
        self.assertEqual((option['stat'], option['school'], option['done_metric']),
                         ('spell_power', 2, hit_ratio_stat_slope.MAGIC_DONE_METRIC))
        self.assertIn('spell_damage_done of a 1000 probe', scenario['contract'])
        self.assertIn('Unit::SpellDamageBonusDone', scenario['contract'])

    def test_a_weapon_entry_keeps_its_melee_probe_and_model(self):
        _, [expectation] = behaviour_scenario(load_class_file(KNIGHT), AP_ENTRY)
        self.assertNotIn('done_metric', expectation.model[hit_ratio_stat_slope.NAME])
        self.assertNotIn('school', expectation.model[hit_ratio_stat_slope.NAME])


class SpellPowerSlopeJudgeTests(unittest.TestCase):
    def test_the_stated_spell_power_coefficient_passes(self):
        verdict = spell_power_runs(0.336188)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        self.assertAlmostEqual(verdict.expected, 0.336188 * 2000 * 0.8)
        self.assertIn('spell_power 1000 control and 3000 treatment', verdict.explanation)
        self.assertIn('(spell_damage_done 800 of 1000)', verdict.explanation)

    def test_mutant_servers_that_ignore_or_misscale_spell_power_alert(self):
        for slope in (0.0, 0.25, 0.42):
            with self.subTest(slope=slope):
                self.assertEqual(spell_power_runs(slope).status, 'alert')

    def test_a_done_factor_that_moves_with_the_spell_power_is_not_judged(self):
        verdict = spell_power_runs(0.336188, factors=(800.0, 1337.0))
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn('the held done_factor differs', verdict.explanation)


GUARDIAN, HEAVY_BLOW = 18, 503125
DUMMY_ARMOR, DUMMY_LEVEL = 528.0, 60.0
ARMOR_FACTOR = 1 - 528 / (528 + 5500)


def heavy_blow_entry(**changes) -> dict:
    found = next(item for item in load_class_file(GUARDIAN)['behaviours']
                 if item.get('kind') == 'hit_ratio' and item['spell'] == HEAVY_BLOW
                 and item.get('variant') == 'ap_slope')
    return {**found, **changes}


def armor_runs(slope: float, armors=(DUMMY_ARMOR, DUMMY_ARMOR)):
    raw = {'stat': 'attack_power', 'coefficient': 0.37, 'source': 'seeded', 'held': ['block_value'],
           'done_factor': True, 'armor': True}
    option = hit_ratio_stat_slope.model(hit_ratio_stat_slope.parse(raw), 'label', TRIALS, 2, 60)
    reads = {arm: [(f'{arm} {mark} total', f'{arm} {mark} count') for mark in ('start', *range(1, TRIALS + 1))]
             for arm in hit_ratio_stat_slope.ARMS}
    values, total, count = {}, 0.0, 0.0
    for arm, power, armor in zip(hit_ratio_stat_slope.ARMS, (1000.0, 3000.0), armors):
        marks = reads[arm]
        values[marks[0][0]], values[marks[0][1]] = total, count
        for trial, ((total_label, count_label), roll) in enumerate(zip(marks[1:], rolls(TRIALS)), start=1):
            total, count = total + (roll + slope * power) * ARMOR_FACTOR, count + 1
            values[total_label], values[count_label] = total, count
            arm_reads = option['reads'][arm]
            values[arm_reads['attack_power'][trial - 1]] = power
            values[arm_reads['block_value'][trial - 1]] = 72.0
            values[arm_reads[hit_ratio_stat_slope.DONE_FACTOR][trial - 1]] = 1000.0
            values[arm_reads[hit_ratio_stat_slope.TARGET_ARMOR][trial - 1]] = armor
            values[arm_reads[hit_ratio_stat_slope.TARGET_LEVEL][trial - 1]] = DUMMY_LEVEL
    model = {'kind': 'hit_ratio', 'reads': reads, 'expected': 0.37, 'expected_bonus': -65.0, 'trials': TRIALS,
             'trial_limit': 111, 'minimum_hits': 1, 'metric': 'spell_damage_total',
             hit_ratio_stat_slope.NAME: option}
    base = Verdict('label', 'alert', None, None, None, None, '', 'fake-key', HEAVY_BLOW, HEAVY_BLOW,
                   BEHAVIOUR_HIT_RATIO)
    return behaviour_hit_ratio_verdict(base, [FakeRun(values)], model)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ArmorSlopeScenarioTests(unittest.TestCase):
    def test_the_target_armor_and_level_are_read_before_every_cast(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(GUARDIAN), heavy_blow_entry())
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast'
                 and step['spell'] == HEAVY_BLOW]
        armor = [index for index, step in enumerate(steps) if step['action'] == 'assert'
                 and step['label'].endswith(tuple(f'target_armor {trial}' for trial in range(1, TRIALS + 1)))]
        level = [step for step in steps if step['action'] == 'assert' and 'target_level' in step['label']]
        self.assertEqual(len(armor), len(casts))
        self.assertTrue(all(read < cast for read, cast in zip(armor, casts)))
        self.assertTrue(all(steps[index]['actor'] == 'dummy' and steps[index]['metric'] == 'armor'
                            for index in armor))
        self.assertTrue(all(step['metric'] == 'view_level' and step['target'] == 'dummy' for step in level))
        self.assertEqual(expectation.model[hit_ratio_stat_slope.NAME]['caster_level'], 60)
        self.assertIn('armor reduction of the target', scenario['contract'])

    def test_an_entry_without_armor_reads_no_target_armor(self):
        entry = heavy_blow_entry()
        entry = {**entry, hit_ratio_stat_slope.NAME: {key: value for key, value in
                                                      entry[hit_ratio_stat_slope.NAME].items() if key != 'armor'}}
        scenario, [expectation] = behaviour_scenario(load_class_file(GUARDIAN), entry)
        self.assertFalse([step for step in scenario['steps'] if 'target_armor' in step.get('label', '')])
        self.assertNotIn('caster_level', expectation.model[hit_ratio_stat_slope.NAME])
        self.assertNotIn('armor reduction', scenario['contract'])

    def test_armor_is_a_boolean_on_a_physical_hit(self):
        for value in (1, 'yes'):
            with self.subTest(value=value), self.assertRaises(ValueError):
                hit_ratio_stat_slope.parse({'stat': 'attack_power', 'coefficient': 0.37, 'source': 's',
                                            'armor': value})
        with self.assertRaises(ValueError):
            hit_ratio_stat_slope.check_armor(SEEKING_FLAME, {'armor': True}, SEEKING_FLAME, 4)


class ArmorSlopeJudgeTests(unittest.TestCase):
    def test_the_stated_coefficient_times_the_armor_factor_passes(self):
        verdict = armor_runs(0.37)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        self.assertAlmostEqual(verdict.expected, 0.37 * 2000 * ARMOR_FACTOR)
        self.assertIn('armor factor 0.912409 (target armor 528 at level 60, caster level 60)', verdict.explanation)
        self.assertIn('damage-done factor 1 (', verdict.explanation)

    def test_mutant_coefficients_alert(self):
        for slope in (0.30, 0.0, 0.45):
            with self.subTest(slope=slope):
                self.assertEqual(armor_runs(slope).status, 'alert')

    def test_an_armor_that_differs_between_the_arms_is_not_judged(self):
        verdict = armor_runs(0.37, armors=(528.0, 0.0))
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn('the held target_armor differs', verdict.explanation)


SHIELD_OF_DENIAL, HARROWING_MELODY = 707704, 572821
TOWER_FORMATION_FACTOR = 900.0


def spell_path_entry(spell: int) -> dict:
    return next(item for item in load_class_file(GUARDIAN)['behaviours']
                if item.get('kind') == 'hit_ratio' and item['spell'] == spell and item.get('variant') == 'ap_slope')


def spell_path_runs(slope: float, points=(TOWER_FORMATION_FACTOR, TOWER_FORMATION_FACTOR), coefficient: float = 0.33):
    raw = {'stat': 'attack_power', 'coefficient': coefficient, 'source': 'seeded', 'done_factor': True,
           'done_effect': 1}
    option = hit_ratio_stat_slope.model(hit_ratio_stat_slope.parse(raw), 'label', TRIALS, 2)
    reads = {arm: [(f'{arm} {mark} total', f'{arm} {mark} count') for mark in ('start', *range(1, TRIALS + 1))]
             for arm in hit_ratio_stat_slope.ARMS}
    values, total, count = {}, 0.0, 0.0
    for arm, power, done in zip(hit_ratio_stat_slope.ARMS, (1000.0, 3000.0), points):
        marks = reads[arm]
        values[marks[0][0]], values[marks[0][1]] = total, count
        own_term = 0.33 * power * done / 1000
        for trial, ((total_label, count_label), roll) in enumerate(zip(marks[1:], rolls(TRIALS)), start=1):
            total, count = total + (roll + slope * power) * done / 1000, count + 1
            values[total_label], values[count_label] = total, count
            arm_reads = option['reads'][arm]
            values[arm_reads['attack_power'][trial - 1]] = power
            values[arm_reads[hit_ratio_stat_slope.DONE_LOW][trial - 1]] = float(int(1000 * done / 1000 + own_term))
            values[arm_reads[hit_ratio_stat_slope.DONE_HIGH][trial - 1]] = float(int(2000 * done / 1000 + own_term))
    model = {'kind': 'hit_ratio', 'reads': reads, 'expected': coefficient, 'expected_bonus': -65.0, 'trials': TRIALS,
             'trial_limit': 111, 'minimum_hits': 1, 'metric': 'spell_damage_total',
             hit_ratio_stat_slope.NAME: option}
    base = Verdict('label', 'alert', None, None, None, None, '', 'fake-key', SHIELD_OF_DENIAL, SHIELD_OF_DENIAL,
                   BEHAVIOUR_HIT_RATIO)
    return behaviour_hit_ratio_verdict(base, [FakeRun(values)], model)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SpellPathDoneFactorScenarioTests(unittest.TestCase):
    def test_both_spell_path_probes_of_the_damage_effect_are_read_before_every_cast(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(GUARDIAN), spell_path_entry(SHIELD_OF_DENIAL))
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast'
                 and step['spell'] == SHIELD_OF_DENIAL]
        for read, base in hit_ratio_stat_slope.SPELL_PATH_BASES.items():
            probes = [index for index, step in enumerate(steps) if step['action'] == 'assert'
                      and step['label'].endswith(tuple(f' {read} {trial}' for trial in range(1, TRIALS + 1)))]
            self.assertEqual(len(probes), len(casts))
            self.assertTrue(all(probe < cast for probe, cast in zip(probes, casts)))
            self.assertEqual({(steps[index]['metric'], steps[index]['base'], steps[index]['effect'],
                               steps[index]['spell'], steps[index]['target']) for index in probes},
                             {(hit_ratio_stat_slope.MAGIC_DONE_METRIC, base, 1, SHIELD_OF_DENIAL, 'dummy')})
        self.assertFalse([step for step in steps if step.get('metric') == hit_ratio_stat_slope.DONE_METRIC])
        option = expectation.model[hit_ratio_stat_slope.NAME]
        self.assertEqual((option['done_effect'], option['done_metric']), (1, hit_ratio_stat_slope.MAGIC_DONE_METRIC))
        self.assertIn('spell_damage_done of a 2000 probe minus a 1000 probe', scenario['contract'])

    def test_the_magic_entry_reads_the_spell_path_without_armor(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(GUARDIAN), spell_path_entry(HARROWING_MELODY))
        self.assertNotIn(hit_ratio_stat_slope.DONE_FACTOR, expectation.model[hit_ratio_stat_slope.NAME]['reads']
                         ['control'])
        self.assertFalse([step for step in scenario['steps'] if 'target_armor' in step.get('label', '')])

    def test_the_spell_path_is_refused_outside_its_shape(self):
        raw = {'stat': 'attack_power', 'coefficient': 0.33, 'source': 's', 'done_factor': True}
        for effect in (True, 3, -1, '1', 1.0):
            with self.subTest(effect=effect), self.assertRaises(ValueError):
                hit_ratio_stat_slope.parse({**raw, 'done_effect': effect})
        with self.assertRaises(ValueError):
            hit_ratio_stat_slope.parse({**raw, 'done_factor': False, 'done_effect': 1})
        entry = spell_path_entry(SHIELD_OF_DENIAL)
        with self.assertRaisesRegex(ValueError, 'SPELL_EFFECT_SCHOOL_DAMAGE'):
            behaviour_scenario(load_class_file(GUARDIAN), {**entry, hit_ratio_stat_slope.NAME: {
                **entry[hit_ratio_stat_slope.NAME], 'done_effect': 0}})


class SpellPathDoneFactorJudgeTests(unittest.TestCase):
    def test_the_probe_difference_cancels_the_spells_own_attack_power_term(self):
        verdict = spell_path_runs(0.33)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        self.assertAlmostEqual(verdict.expected, 0.33 * 2000 * 0.9)
        self.assertIn('damage-done factor 0.9 (spell_damage_done Effect[1] 2000 - 1000 probes: control 2097 - 1197; '
                      'treatment 2691 - 1791, of 1000)', verdict.explanation)

    def test_mutant_coefficients_alert(self):
        for slope in (0.297, 0.0, 0.40):
            with self.subTest(slope=slope):
                self.assertEqual(spell_path_runs(slope).status, 'alert')

    def test_one_point_of_truncation_between_the_arms_is_judged(self):
        self.assertEqual(spell_path_runs(0.33, points=(900.0, 901.0)).status, 'ok')

    def test_a_done_factor_that_moves_between_the_arms_is_not_judged(self):
        verdict = spell_path_runs(0.33, points=(900.0, 1000.0))
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn('the held done_factor differs', verdict.explanation)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class RangedAttackPowerSlopeTests(unittest.TestCase):
    RAW = {'stat': 'ranged_attack_power', 'coefficient': 0.365, 'source': 'tooltip ${$m1+0+$RAP*.365}',
           'held': ['attack_power']}

    def test_a_ranged_attack_power_slope_reads_it_before_every_cast_and_holds_attack_power(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(KNIGHT),
                                                     {**AP_ENTRY, hit_ratio_stat_slope.NAME: dict(self.RAW),
                                                      'expected': 0.365})
        option = expectation.model[hit_ratio_stat_slope.NAME]
        self.assertEqual((option['stat'], option['held']), ('ranged_attack_power', ['attack_power']))
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == SHIELDGORE]
        reads = [index for index, step in enumerate(steps) if step['action'] == 'assert'
                 and step['label'].startswith(f'{SHIELDGORE_TALENT} ') and step['metric'] == 'ranged_attack_power'
                 and hit_ratio_stat_slope.NAME in step['label']]
        self.assertEqual(len(reads), len(casts))
        for read, cast in zip(reads, casts):
            self.assertLess(read, cast)
        self.assertIn('must differ by 0.365 times the ranged_attack_power difference', scenario['contract'])

    def test_the_judge_scales_the_ranged_attack_power_difference(self):
        option = hit_ratio_stat_slope.model(hit_ratio_stat_slope.parse(dict(self.RAW)), 'label', 2)
        values = {}
        for arm, power in zip(hit_ratio_stat_slope.ARMS, (1000.0, 3000.0)):
            for read in option['reads'][arm]['ranged_attack_power']:
                values[read] = power
            for read in option['reads'][arm]['attack_power']:
                values[read] = 379.0
        found = hit_ratio_stat_slope.arm_values([FakeRun(values)], option)
        self.assertAlmostEqual(hit_ratio_stat_slope.expected_delta(option, found), 730.0)
        values[option['reads']['treatment']['attack_power'][0]] = 380.0
        values[option['reads']['treatment']['attack_power'][1]] = 380.0
        self.assertIn('the held attack_power differs', hit_ratio_stat_slope.arm_values([FakeRun(values)], option))

    def test_a_ranged_slope_cannot_hold_its_own_stat(self):
        with self.assertRaises(ValueError):
            hit_ratio_stat_slope.parse({**self.RAW, 'held': ['ranged_attack_power']})


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SpiritSlopeTests(unittest.TestCase):
    RAW = {'stat': 'spirit', 'coefficient': 0.25, 'source': 'tooltip $spi*0.25', 'held': ['attack_power']}

    def test_a_spirit_slope_reads_the_spirit_stat_before_every_cast(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(KNIGHT),
                                                     {**AP_ENTRY, hit_ratio_stat_slope.NAME: dict(self.RAW),
                                                      'expected': 0.25})
        option = expectation.model[hit_ratio_stat_slope.NAME]
        self.assertEqual((option['stat'], option['held']), ('spirit', ['attack_power']))
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == SHIELDGORE]
        reads = [index for index, step in enumerate(steps) if step['action'] == 'assert'
                 and f'{hit_ratio_stat_slope.NAME} spirit' in step['label']]
        self.assertEqual(len(reads), len(casts))
        self.assertEqual({(steps[read]['metric'], steps[read]['stat'], steps[read]['actor']) for read in reads},
                         {('stat', 4, 'caster')})
        for read, cast in zip(reads, casts):
            self.assertLess(read, cast)
        self.assertIn('must differ by 0.25 times the spirit difference', scenario['contract'])

    def test_the_judge_scales_the_spirit_difference(self):
        option = hit_ratio_stat_slope.model(hit_ratio_stat_slope.parse(dict(self.RAW)), 'label', 2)
        values = {}
        for arm, spirit in zip(hit_ratio_stat_slope.ARMS, (1135.0, 3135.0)):
            for read in option['reads'][arm]['spirit']:
                values[read] = spirit
            for read in option['reads'][arm]['attack_power']:
                values[read] = 23.0
        found = hit_ratio_stat_slope.arm_values([FakeRun(values)], option)
        self.assertAlmostEqual(hit_ratio_stat_slope.expected_delta(option, found), 500.0)

    def test_a_spirit_slope_cannot_hold_spirit(self):
        with self.assertRaises(ValueError):
            hit_ratio_stat_slope.parse({**self.RAW, 'held': ['spirit']})


if __name__ == '__main__':
    unittest.main()
