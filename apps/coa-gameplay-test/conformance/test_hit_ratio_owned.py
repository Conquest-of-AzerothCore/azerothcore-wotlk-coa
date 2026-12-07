import unittest

from behaviours import BEHAVIOUR_HIT_RATIO, behaviour_scenario
from compare import judge_behaviour
import hit_ratio_owned
from profile import DBC_DIR, for_entry, load_class_file
import run
from test_behaviours import FakeRun, base_verdict
from values import Expectation

TINKER = 28
TURRET = 50046
SYNERGY = 707278
BUILD_TURRET = 500239
X13_FIELD = 524935

SYNERGY_DAMAGE = {
    'spell': 707277, 'name': 'Machine Synergy (one stack)', 'kind': 'hit_ratio', 'variant': 'synergy_damage',
    'label_suffix': 'synergy_damage',
    'quote': 'Casting Scrap Shot now adds a stack of Machine Synergy to your active pet and Sentry Turret.',
    'expected': 1.05, 'observe_spell': 706689, 'caster_entry': TURRET, 'cast_spell': 500549, 'cast_power': 1740,
    'cast_wait_ms': 3500, 'learn': [500549, BUILD_TURRET], 'warmup': [BUILD_TURRET], 'control': {},
    'treatment': {'learn': [707277], 'owned_auras': [[SYNERGY, 0, TURRET]],
                  'gate': {'aura': SYNERGY, 'entry': TURRET, 'within_ms': 4000, 'each_trial_settle_ms': 600},
                  'retire': {'casts': [BUILD_TURRET], 'entry': TURRET, 'within_ms': 3000}},
    'critical': False, 'trials': 6, 'dummy_distance': 10}

SUMMON_DAMAGE = {
    'spell': 504680, 'name': 'Build: Battle Turret X-13 (summon aura)', 'kind': 'hit_ratio', 'variant': 'summon_damage',
    'label_suffix': 'summon_damage',
    'quote': 'emanates an aura that increases the damage of your summons by $s2%.', 'expected': 1.1,
    'observe_spell': 706689, 'caster_entry': TURRET, 'cast_spell': 500549, 'cast_power': 1740, 'cast_wait_ms': 4000,
    'learn': [500549, BUILD_TURRET, 504680], 'warmup': [BUILD_TURRET], 'control': {},
    'treatment': {'gate': {'casts': [504680], 'aura': X13_FIELD, 'entry': TURRET, 'within_ms': 6000,
                           'lasts_ms': 28000},
                  'retire': {'casts': [BUILD_TURRET], 'entry': TURRET, 'within_ms': 3000}},
    'critical': False, 'trials': 3, 'dummy_distance': 10}


def scenario(entry: dict):
    built, expectations = behaviour_scenario(for_entry(load_class_file(TINKER), entry['spell']), entry)
    return run.validate(built)['steps'], built, expectations


def arm_of(steps: list[dict], index: int) -> str:
    starts = [i for i, step in enumerate(steps) if step.get('label', '').endswith('treatment start total')]
    return 'treatment' if starts and index > starts[0] else 'control'


def labelled(steps: list[dict], text: str) -> int:
    return next(index for index, step in enumerate(steps) if step.get('label', '') == text)


def treatment(entry: dict, **changes) -> dict:
    return {**entry, 'treatment': {**entry['treatment'], **changes}}


class OwnedParseTests(unittest.TestCase):
    def test_owned_auras_take_spell_stacks_and_entry_with_zero_stacks_removing(self):
        self.assertEqual(hit_ratio_owned.parse_auras([[SYNERGY, 0, TURRET]]), ((SYNERGY, 0, TURRET),))
        for raw in ([], [[SYNERGY, 0]], [[SYNERGY, -1, TURRET]], [[0, 1, TURRET]], [[SYNERGY, '1', TURRET]]):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                hit_ratio_owned.parse_auras(raw)

    def test_a_gate_is_once_with_casts_or_every_trial_with_a_settle(self):
        once = hit_ratio_owned.parse_gate({'casts': [504680], 'aura': X13_FIELD, 'entry': TURRET, 'within_ms': 6000,
                                           'lasts_ms': 28000})
        self.assertEqual((once.casts, once.each_trial_settle_ms, once.lasts_ms), ((504680,), None, 28000))
        each = hit_ratio_owned.parse_gate({'aura': SYNERGY, 'entry': TURRET, 'within_ms': 4000,
                                           'each_trial_settle_ms': 600})
        self.assertEqual(each.each_trial_settle_ms, 600)
        for raw in ({'aura': SYNERGY, 'entry': TURRET},
                    {'aura': SYNERGY, 'entry': TURRET, 'within_ms': 40000},
                    {'casts': [504680], 'aura': SYNERGY, 'entry': TURRET, 'within_ms': 10, 'each_trial_settle_ms': 600},
                    {'aura': SYNERGY, 'entry': TURRET, 'within_ms': 10, 'each_trial_settle_ms': 600, 'lasts_ms': 9},
                    {'aura': SYNERGY, 'entry': TURRET, 'within_ms': 10, 'lasts_ms': 0},
                    {'aura': SYNERGY, 'entry': TURRET, 'within_ms': 10, 'other': 1}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                hit_ratio_owned.parse_gate(raw)

    def test_a_retire_names_casts_entry_and_window(self):
        retire = hit_ratio_owned.parse_retire({'casts': [BUILD_TURRET], 'entry': TURRET, 'within_ms': 3000})
        self.assertEqual(retire, hit_ratio_owned.Retire((BUILD_TURRET,), TURRET, 3000))
        for raw in ({'casts': [], 'entry': TURRET, 'within_ms': 3000}, {'casts': [BUILD_TURRET], 'entry': TURRET},
                    {'casts': [BUILD_TURRET], 'entry': TURRET, 'within_ms': 0}, [BUILD_TURRET]):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                hit_ratio_owned.parse_retire(raw)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class OwnedStepTests(unittest.TestCase):
    def test_only_the_treatment_trials_set_the_owned_aura(self):
        steps, _, _ = scenario(SYNERGY_DAMAGE)
        owned = [index for index, step in enumerate(steps) if step['action'] == 'set_aura'
                 and step.get('spell') == SYNERGY and step.get('owned_entry') == TURRET]
        self.assertEqual(len(owned), 6)
        self.assertEqual({arm_of(steps, index) for index in owned}, {'treatment'})
        self.assertTrue(all(steps[index]['stacks'] == 0 for index in owned))

    def test_each_trial_gate_reads_after_the_settle_in_both_arms_and_asserts_only_in_the_gated_arm(self):
        steps, built, expectations = scenario(SYNERGY_DAMAGE)
        prefix = '707277 behaviour_hit_ratio synergy_damage'
        gates = [step for step in steps
                 if step.get('metric') == 'owned_creature_count' and step.get('spell') == SYNERGY]
        self.assertEqual(len(gates), 6)
        self.assertTrue(all(step['min'] == 1 and step['within_ms'] == 4000 for step in gates))
        for arm in ('control', 'treatment'):
            settle = labelled(steps, f'{arm} trial 1 gate settle')
            mid = labelled(steps, f'{prefix} {arm} gated 1 total')
            end = labelled(steps, f'{prefix} {arm} 1 total')
            self.assertLess(settle, mid)
            self.assertLess(mid, end)
        [expectation] = expectations
        self.assertEqual(expectation.model['gate_pairs']['treatment'][0],
                         [[f'{prefix} treatment gated 1 total', f'{prefix} treatment gated 1 count'],
                          [f'{prefix} treatment 1 total', f'{prefix} treatment 1 count']])
        self.assertIn('both arms read their hits there', built['contract'])

    def test_the_retire_removes_the_earlier_turret_before_the_treatment_warmup(self):
        steps, built, _ = scenario(SYNERGY_DAMAGE)
        retired = labelled(steps, '707277 behaviour_hit_ratio synergy_damage treatment retired')
        self.assertEqual((steps[retired]['min'], steps[retired]['max'], steps[retired]['entry']), (0, 0, TURRET))
        builds = [index for index, step in enumerate(steps) if step['action'] == 'cast'
                  and step.get('spell') == BUILD_TURRET]
        self.assertEqual(len(builds), 3)
        self.assertLess(builds[1], retired)
        self.assertLess(retired, builds[2])
        self.assertLess(builds[2], labelled(steps, '707277 behaviour_hit_ratio synergy_damage treatment start total'))
        self.assertIn('so its warmup builds a new one', built['contract'])

    def test_a_retire_on_the_first_arm_or_another_entry_or_without_warmup_is_refused(self):
        retire = SYNERGY_DAMAGE['treatment']['retire']
        for entry in ({**SYNERGY_DAMAGE, 'control': {'retire': retire}},
                      treatment(SYNERGY_DAMAGE, retire={**retire, 'entry': 50045}),
                      {key: value for key, value in SYNERGY_DAMAGE.items() if key != 'warmup'}):
            with self.subTest(entry=entry), self.assertRaises(ValueError):
                behaviour_scenario(for_entry(load_class_file(TINKER), entry['spell']), entry)

    def test_a_once_gate_casts_and_asserts_before_the_first_treatment_read(self):
        steps, built, _ = scenario(SUMMON_DAMAGE)
        gate = labelled(steps, '504680 behaviour_hit_ratio summon_damage treatment gate')
        start = labelled(steps, '504680 behaviour_hit_ratio summon_damage treatment start total')
        x13 = max(index for index, step in enumerate(steps) if step['action'] == 'cast' and step.get('spell') == 504680)
        self.assertLess(x13, gate)
        self.assertLess(gate, start)
        self.assertEqual((steps[gate]['spell'], steps[gate]['min'], steps[gate]['within_ms']), (X13_FIELD, 1, 6000))
        self.assertIn('the aura stands 28000 ms after the treatment gate', built['contract'])

    def test_the_gated_aura_lifetime_caps_the_trials_and_its_mutant_does_not(self):
        _, _, [lasting] = scenario(SUMMON_DAMAGE)
        unbounded_gate = {key: value for key, value in SUMMON_DAMAGE['treatment']['gate'].items() if key != 'lasts_ms'}
        _, _, [mutant] = scenario(treatment(SUMMON_DAMAGE, gate=unbounded_gate))
        self.assertEqual(lasting.model['trial_limit'], 3)
        self.assertGreater(mutant.model['trial_limit'], 3)

    def test_a_gate_longer_than_its_aura_is_refused(self):
        with self.assertRaises(ValueError):
            scenario(treatment(SUMMON_DAMAGE, gate={**SUMMON_DAMAGE['treatment']['gate'], 'lasts_ms': 5000}))

    def test_an_owned_gate_without_its_caster_entry_is_refused(self):
        entry = {key: value for key, value in SYNERGY_DAMAGE.items() if key != 'caster_entry'}
        with self.assertRaises(ValueError):
            scenario(entry)


def gated_values(prefix: str, trials: int, before: dict, after: dict) -> dict:
    values, total, count = {}, 0.0, 0.0
    for arm in ('control', 'treatment'):
        values[f'{prefix} {arm} start total'], values[f'{prefix} {arm} start count'] = total, count
        for trial in range(1, trials + 1):
            total, count = total + 2 * before[arm], count + 2
            values[f'{prefix} {arm} gated {trial} total'], values[f'{prefix} {arm} gated {trial} count'] = total, count
            total, count = total + 2 * after[arm], count + 2
            values[f'{prefix} {arm} {trial} total'], values[f'{prefix} {arm} {trial} count'] = total, count
    return values


class GatedJudgeTests(unittest.TestCase):
    PREFIX = '707277 behaviour_hit_ratio synergy_damage'
    TRIALS = 20

    def judged(self, values: dict, paired: bool = True):
        reads = {arm: [(f'{self.PREFIX} {arm} {mark} total', f'{self.PREFIX} {arm} {mark} count')
                       for mark in ('start', *range(1, self.TRIALS + 1))] for arm in ('control', 'treatment')}
        model = {'kind': 'hit_ratio', 'reads': reads, 'expected': 1.05, 'expected_bonus': 5.0, 'trials': self.TRIALS,
                 'trial_limit': 32, 'minimum_hits': 1, 'metric': 'spell_damage_total'}
        if paired:
            model['gate_pairs'] = {arm: [[[f'{self.PREFIX} {arm} gated {trial} total',
                                           f'{self.PREFIX} {arm} gated {trial} count'],
                                          [f'{self.PREFIX} {arm} {trial} total', f'{self.PREFIX} {arm} {trial} count']]
                                         for trial in range(1, self.TRIALS + 1)] for arm in ('control', 'treatment')}
        expectation = Expectation('label', BEHAVIOUR_HIT_RATIO, 707277, 706689, None, '1.05', 'prose', model)
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_seeded_gated_hits_pass_while_the_shots_before_the_gate_are_left_out(self):
        values = gated_values(self.PREFIX, self.TRIALS, {'control': 108, 'treatment': 108},
                              {'control': 108, 'treatment': 113.4})
        self.assertEqual(self.judged(values).status, 'ok')

    def test_mutant_judging_from_the_trial_start_reads_the_unboosted_shots_and_alerts(self):
        values = gated_values(self.PREFIX, self.TRIALS, {'control': 108, 'treatment': 108},
                              {'control': 108, 'treatment': 113.4})
        self.assertEqual(self.judged(values, paired=False).status, 'alert')

    def test_mutant_without_the_aura_alerts(self):
        values = gated_values(self.PREFIX, self.TRIALS, {'control': 108, 'treatment': 108},
                              {'control': 108, 'treatment': 108})
        self.assertEqual(self.judged(values).status, 'alert')


if __name__ == '__main__':
    unittest.main()
