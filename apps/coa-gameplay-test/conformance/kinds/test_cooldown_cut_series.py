import math
import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from kinds.cooldown_cut_series import METRIC
from profile import DBC_DIR
import run
from test_behaviours import FakeRun, base_verdict

GLAIVE = 562719
AVATAR = 705943
BLESSING = 706577
CLASS_FILE = {'class_id': 13, 'name': 'Witch Doctor', 'race': 1, 'level': 60, 'skill_lines': [],
              'reference_stats': {}}
ENTRY = {'spell': BLESSING, 'kind': 'cooldown_cut_series', 'name': "Vol'jin's Blessing (series)",
         'label_suffix': 'glaive_cut',
         'quote': 'the cooldown of Spirit Glaive is now reduced by $706803s1% every 1 sec.',
         'learn': [AVATAR], 'gated_spell': GLAIVE,
         'casts': [{'spell': GLAIVE, 'target': 'dummy', 'wait_ms': 2700},
                   {'spell': AVATAR, 'target': 'caster', 'wait_ms': 200}],
         'series': {'reads': 110, 'step_ms': 50}, 'expected_pct': 20, 'pct_source': [706803, 0],
         'expected_period_ms': 1000, 'clear_auras': [AVATAR], 'min_ticks': 4, 'cast_power': 1400,
         'dummy_distance': 15}


def series_values(reads: list, share: float, period: float, first_tick: float = 1000.0,
                  start: float = 19100.0, step: float = 50.0) -> dict:
    values, remaining, now, tick = {}, start, 0.0, first_tick
    for cooldown_label, time_label in reads:
        values[cooldown_label] = float(max(0, round(remaining)))
        values[time_label] = 50000.0 + now
        target = now + step
        while share and tick <= target:
            remaining -= tick - now
            now = tick
            remaining -= math.floor(remaining * share / 100)
            tick += period
        remaining -= target - now
        now = target
    return values


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CooldownCutSeriesTests(unittest.TestCase):
    def judged(self, share=20.0, period=1000.0, control_share=0.0, entry=ENTRY, drop=None):
        _, expectations = behaviour_scenario(CLASS_FILE, entry)
        verdicts = []
        for expectation in expectations:
            arms = expectation.model['arms']
            values = {**series_values(arms['control'], control_share, period),
                      **series_values(arms['treatment'], share, period)}
            if drop is not None:
                values.pop(arms['treatment'][drop][0])
            verdicts.append(judge_behaviour(base_verdict(expectation), FakeRun(values), expectation))
        return verdicts

    def test_the_arms_cast_for_real_and_the_talent_is_learned_between_them(self):
        scenario, expectations = behaviour_scenario(CLASS_FILE, ENTRY)
        run.validate(scenario)
        actions = [(step['action'], step.get('spell')) for step in scenario['steps']]
        learn = actions.index(('learn', BLESSING))
        avatars = [index for index, action in enumerate(actions) if action == ('cast', AVATAR)]
        glaives = [index for index, action in enumerate(actions) if action == ('cast', GLAIVE)]
        cancels = [index for index, action in enumerate(actions) if action == ('cancel_aura', AVATAR)]
        self.assertEqual(len(avatars), 2)
        self.assertTrue(glaives[0] < avatars[0] < cancels[0] < learn < glaives[1] < avatars[1] < cancels[1])
        reads = [step for step in scenario['steps'] if step.get('metric') == 'cooldown_ms']
        self.assertEqual(len(reads), 2 * ENTRY['series']['reads'])
        self.assertEqual({step['spell'] for step in reads}, {GLAIVE})
        self.assertEqual([expectation.label for expectation in expectations],
                         [f'{BLESSING} behaviour_metric_delta glaive_cut',
                          f'{BLESSING} behaviour_metric_delta glaive_cut_period'])
        self.assertEqual({expectation.model['metric'] for expectation in expectations}, {METRIC})

    def test_a_fifth_a_second_passes_both_judges(self):
        amount, period = self.judged()
        self.assertEqual((amount.status, period.status), ('ok', 'ok'), (amount.explanation, period.explanation))
        self.assertAlmostEqual(amount.measured, 20.0, delta=0.5)
        self.assertAlmostEqual(period.measured, 1000.0, delta=15.0)

    def test_a_quarter_a_tick_alerts_the_amount(self):
        amount, _ = self.judged(share=25.0)
        self.assertEqual(amount.status, 'alert')

    def test_a_slower_tick_alerts_the_period(self):
        _, period = self.judged(period=1200.0)
        self.assertEqual(period.status, 'alert')

    def test_no_cut_alerts(self):
        amount, period = self.judged(share=0.0)
        self.assertEqual((amount.status, period.status), ('alert', 'alert'))

    def test_a_cut_without_the_talent_alerts(self):
        amount, _ = self.judged(control_share=20.0)
        self.assertEqual(amount.status, 'alert')

    def test_a_missing_read_is_unmeasured(self):
        amount, _ = self.judged(drop=10)
        self.assertEqual(amount.status, 'unmeasured')

    def test_bad_entries_are_refused(self):
        for change in ({'learn': [AVATAR, BLESSING]}, {'gated_spell': 806289},
                       {'series': {'reads': 110, 'step_ms': 600}}, {'series': {'reads': 20, 'step_ms': 50}},
                       {'expected_pct': 25}, {'casts': [{'spell': GLAIVE, 'target': 'ally', 'wait_ms': 0}]}):
            with self.subTest(change=change), self.assertRaises(ValueError):
                behaviour_scenario(CLASS_FILE, {**ENTRY, **change})


WILDHEART = 803980
WILDHEART_GATED = 800180
PRIMALIST_CLASS = {'class_id': 31, 'name': 'Primalist', 'race': 1, 'level': 60, 'skill_lines': [],
                   'reference_stats': {}}
WILDHEART_ENTRY = {
    'spell': WILDHEART, 'kind': 'cooldown_cut_series', 'name': 'Wildheart (cooldown cut series)',
    'label_suffix': 'wildheart_cut',
    'quote': 'reducing the cooldown of all other non-damaging spells and abilities by $s1%, repeating every $T1 sec',
    'learn': [WILDHEART_GATED], 'gated_spell': WILDHEART_GATED,
    'casts': [{'spell': WILDHEART_GATED, 'target': 'caster', 'wait_ms': 500}],
    'treatment_casts': [{'spell': WILDHEART, 'target': 'caster', 'wait_ms': 200}],
    'series': {'reads': 160, 'step_ms': 50}, 'expected_pct': 5, 'pct_source': [WILDHEART, 0],
    'expected_period_ms': 1500, 'period_source': [WILDHEART, 0], 'clear_auras': [WILDHEART],
    'min_ticks': 4, 'cast_power': 2000,
}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class TreatmentCastsTests(unittest.TestCase):
    def judged(self, share=5.0, period=1500.0, control_share=0.0, ctrl_witness=0.0, treat_witness=1.0,
               drop_witness=None):
        _, expectations = behaviour_scenario(PRIMALIST_CLASS, WILDHEART_ENTRY)
        verdicts = []
        for expectation in expectations:
            arms = expectation.model['arms']
            values = {**series_values(arms['control'], control_share, period, first_tick=1500.0, start=60000.0),
                      **series_values(arms['treatment'], share, period, first_tick=1500.0, start=60000.0)}
            witness = expectation.model['treatment_witnesses']
            for entry in witness:
                values[entry['control']] = ctrl_witness
                values[entry['treatment']] = treat_witness
            if drop_witness is not None:
                values.pop(witness[0][drop_witness])
            verdicts.append(judge_behaviour(base_verdict(expectation), FakeRun(values), expectation))
        return verdicts

    def test_treatment_casts_run_only_in_treatment_with_witness_reads(self):
        scenario, expectations = behaviour_scenario(PRIMALIST_CLASS, WILDHEART_ENTRY)
        run.validate(scenario)
        actions = [(step['action'], step.get('spell')) for step in scenario['steps']]
        learn = actions.index(('learn', WILDHEART))
        wildhearts = [index for index, action in enumerate(actions) if action == ('cast', WILDHEART)]
        gated = [index for index, action in enumerate(actions) if action == ('cast', WILDHEART_GATED)]
        self.assertEqual(len(wildhearts), 1)
        self.assertEqual(len(gated), 2)
        self.assertTrue(gated[0] < learn < gated[1] < wildhearts[0])
        self.assertIn('treatment_witnesses', expectations[0].model)
        self.assertIn('Treatment additionally casts 803980', scenario['contract'])
        _, plain_exps = behaviour_scenario(CLASS_FILE, ENTRY)
        self.assertNotIn('treatment_witnesses', plain_exps[0].model)

    def test_treatment_casts_passes_alerts_on_control_cast_and_unmeasured_on_missing_treatment_cast(self):
        amount, period = self.judged()
        self.assertEqual((amount.status, period.status), ('ok', 'ok'), (amount.explanation, period.explanation))
        ctrl_amt, ctrl_per = self.judged(ctrl_witness=1.0)
        self.assertEqual((ctrl_amt.status, ctrl_per.status), ('alert', 'alert'))
        miss_amt, miss_per = self.judged(treat_witness=0.0)
        self.assertEqual((miss_amt.status, miss_per.status), ('unmeasured', 'unmeasured'))
        drop_amt, _ = self.judged(drop_witness='treatment')
        self.assertEqual(drop_amt.status, 'unmeasured')

    def test_treatment_casts_refusals(self):
        for bad in (
            {'treatment_casts': []},
            {'treatment_casts': 'cast'},
            {'treatment_casts': [{'spell': WILDHEART_GATED, 'target': 'caster', 'wait_ms': 0}]},
            {'treatment_casts': [{'spell': 520566, 'target': 'caster', 'wait_ms': 0}]},
            {'learn': [WILDHEART_GATED, 520566],
             'casts': [{'spell': WILDHEART_GATED, 'target': 'caster', 'wait_ms': 500},
                       {'spell': 520566, 'target': 'dummy', 'wait_ms': 200}],
             'treatment_casts': [{'spell': WILDHEART, 'target': 'caster', 'wait_ms': 200},
                                 {'spell': 520566, 'target': 'dummy', 'wait_ms': 200}]},
        ):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                behaviour_scenario(PRIMALIST_CLASS, {**WILDHEART_ENTRY, **bad})


AMBUSH = 800878
BURROW = 806154
VENOMANCER_CLASS = {'class_id': 29, 'name': 'Venomancer', 'race': 1, 'level': 60, 'skill_lines': [],
                    'reference_stats': {}}
FLAT_ENTRY = {
    'spell': AMBUSH, 'kind': 'cooldown_cut_series', 'name': 'Ambush Predator (flat cut series)',
    'label_suffix': 'cooldown_tick_ms', 'quote': 'you reduce the cooldown of Burrow by $/1000;802825S1 sec.',
    'gated_spell': BURROW,
    'casts': [{'spell': 800841, 'target': 'caster', 'wait_ms': 200},
              {'spell': BURROW, 'target': 'caster', 'wait_ms': 200}],
    'series': {'reads': 60, 'step_ms': 100}, 'expected_cut_ms': 1000, 'cut_source': [802825, 0],
    'expected_period_ms': 1000, 'period_source': [AMBUSH, 1], 'cast_power': 1500,
    'clear_auras': [800843, BURROW, 800841]}


def flat_series_values(reads: list, cut: float, period: float, start: float = 295000.0, step: float = 100.0,
                       first_tick: float = 450.0) -> dict:
    values, remaining, now, tick = {}, start, 0.0, first_tick
    for cooldown_label, time_label in reads:
        values[cooldown_label] = float(max(0, round(remaining)))
        values[time_label] = 50000.0 + now
        target = now + step
        while cut and tick <= target:
            remaining -= tick - now + cut
            now = tick
            tick += period
        remaining -= target - now
        now = target
    return values


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class FlatCutTests(unittest.TestCase):
    def judged(self, cut=1000.0, period=1000.0, control_cut=0.0):
        _, expectations = behaviour_scenario(VENOMANCER_CLASS, FLAT_ENTRY)
        verdicts = []
        for expectation in expectations:
            arms = expectation.model['arms']
            values = {**flat_series_values(arms['control'], control_cut, period),
                      **flat_series_values(arms['treatment'], cut, period)}
            verdicts.append(judge_behaviour(base_verdict(expectation), FakeRun(values), expectation))
        return verdicts

    def test_a_flat_entry_states_milliseconds_and_keeps_the_period_judge(self):
        scenario, expectations = behaviour_scenario(VENOMANCER_CLASS, FLAT_ENTRY)
        run.validate(scenario)
        amount, period = expectations
        self.assertEqual((amount.displayed, amount.model['unit'], amount.model['expected'], amount.model['band']),
                         ('1000 ms', 'ms', 1000.0, 50.0))
        self.assertEqual((period.model['expected'], period.model['judge']), (1000.0, 'period'))
        self.assertIn('a flat cut', scenario['contract'])

    def test_a_percent_entry_carries_no_unit(self):
        _, expectations = behaviour_scenario(CLASS_FILE, ENTRY)
        self.assertTrue(all('unit' not in expectation.model for expectation in expectations))

    def test_the_stated_flat_cut_passes_both_judges(self):
        amount, period = self.judged()
        self.assertEqual((amount.status, period.status), ('ok', 'ok'), (amount.explanation, period.explanation))
        self.assertAlmostEqual(amount.measured, 1000.0, delta=1.0)

    def test_a_cut_ten_percent_off_or_doubled_alerts_the_amount(self):
        for cut in (900.0, 1100.0, 2000.0):
            with self.subTest(cut=cut):
                amount, _ = self.judged(cut=cut)
                self.assertEqual(amount.status, 'alert', amount.explanation)

    def test_no_cut_or_a_cut_without_the_talent_alerts(self):
        self.assertEqual(self.judged(cut=0.0)[0].status, 'alert')
        self.assertEqual(self.judged(control_cut=1000.0)[0].status, 'alert')

    def test_bad_flat_entries_are_refused(self):
        for change in ({'expected_cut_ms': 900}, {'expected_cut_ms': 0, 'cut_source': None},
                       {'expected_pct': 20}, {'pct_source': [802825, 0]}):
            with self.subTest(change=change), self.assertRaises(ValueError):
                behaviour_scenario(VENOMANCER_CLASS, {**FLAT_ENTRY, **change})
        with self.assertRaises(ValueError):
            behaviour_scenario(CLASS_FILE, {**ENTRY, 'cut_source': [706803, 0]})
