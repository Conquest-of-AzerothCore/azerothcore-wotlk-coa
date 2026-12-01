import unittest
from dataclasses import replace

from behaviours import behaviour_scenario
from compare import Verdict, judge_behaviour
from profile import CASTER, DBC_DIR, load_class_file, load_fixture_class_file
import run
from test_behaviours import FakeRun


ECLIPSE_PERIOD = {
    'spell': 811117, 'kind': 'hit_period', 'variant': 'eclipse_period', 'label_suffix': 'eclipse_period',
    'name': 'Spirit Eclipse', 'quote': 'every $t1 sec', 'trigger_spell': 811117, 'hit_spell': 802717,
    'expected_ms': 250, 'window': [50, 2000],
    'setup_casts': [{'actor': 'caster', 'spell': 501136, 'target': 'caster', 'wait_ms': 1700},
                    {'actor': 'dummy', 'spell': 132, 'target': 'dummy', 'wait_ms': 300}]}


def chain_period_entry() -> dict:
    return next(entry for entry in load_fixture_class_file(23)['behaviours']
                if entry['kind'] == 'hit_period' and entry['label_suffix'] == 'chain_period')


def at_cast_entry(**changes) -> dict:
    return {**chain_period_entry(), 'window': [0, 2500], 'read_at_cast': True, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class HitPeriodTests(unittest.TestCase):
    def judged(self, period: float, first: float = 1330.0) -> Verdict:
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), chain_period_entry())
        model = expectation.model
        values = {model['control_label']: 0.0, model['start_label']: 0.0}
        for index, (time_label, hits_label) in enumerate(model['reads']):
            now = 1259.0 + index * 10.0
            values[time_label] = now
            values[hits_label] = float(sum(1 for hit in range(3) if first + hit * period <= now))
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'fake', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        return judge_behaviour(base, FakeRun(values), expectation)

    def test_the_fixtures_precede_the_cast_and_the_polls_follow_it(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), chain_period_entry())
        steps = run.validate(scenario)['steps']
        cast = next(index for index, step in enumerate(steps) if step['action'] == 'cast')
        self.assertTrue(any(step['action'] == 'set_aura' and step['spell'] == 22856 for step in steps[:cast]))
        self.assertGreater(len(expectation.model['reads']), 100)

    def test_a_one_second_tick_passes_and_a_slower_one_alerts(self):
        self.assertEqual(self.judged(1000.0).status, 'ok')
        self.assertEqual(self.judged(1100.0).status, 'alert')

    def test_setup_casts_follow_the_control_read_and_precede_the_trigger(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(13), ECLIPSE_PERIOD)
        steps = run.validate(scenario)['steps']
        casts = [(step['actor'], step['spell']) for step in steps if step['action'] == 'cast']
        self.assertEqual(casts, [(CASTER, 501136), ('dummy', 132), (CASTER, 811117)])
        control = next(index for index, step in enumerate(steps) if step.get('label') == expectation.model[
            'control_label'])
        mirage = next(index for index, step in enumerate(steps) if step.get('spell') == 501136
                      and step['action'] == 'cast')
        self.assertLess(control, mirage)
        self.assertTrue(any(step['action'] == 'learn' and step['spell'] == 501136 for step in steps[:control]))
        self.assertIn('real setup casts', scenario['contract'])

    def test_no_setup_casts_leaves_the_scenario_unchanged(self):
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), chain_period_entry())
        self.assertNotIn('setup', scenario['contract'])
        self.assertEqual(sum(step['action'] == 'learn' for step in scenario['steps']), 1)

    def test_a_setup_cast_by_another_actor_is_refused(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(13), {**ECLIPSE_PERIOD, 'setup_casts': [
                {'actor': 'ally', 'spell': 132, 'target': 'dummy', 'wait_ms': 300}]})

    def test_learn_adds_learned_spells_before_the_control_read(self):
        entry = {**ECLIPSE_PERIOD, 'setup_casts': [], 'learn': [560545]}
        scenario, _ = behaviour_scenario(load_class_file(13), entry)
        learned = [step['spell'] for step in scenario['steps'] if step['action'] == 'learn']
        self.assertEqual(learned, [811117, 560545])
        self.assertIn('[560545] learned at the start', scenario['contract'])

    def judged_at_cast(self, ticks: list[float], at_cast: float = 0.0, step: float = 10.0,
                       first_at_cast: bool = True) -> Verdict:
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), at_cast_entry())
        model = expectation.model
        if not first_at_cast:
            model = {key: value for key, value in model.items() if key != 'first_at_cast'}
            expectation = replace(expectation, model=model)
        values = {model['control_label']: 0.0, model['start_label']: 0.0}
        [start, first_read], *polls = model['reads']
        self.assertEqual(start, model['start_label'])
        values[first_read] = at_cast
        for index, (time_label, hits_label) in enumerate(polls):
            now = step + index * step
            values[time_label] = now
            values[hits_label] = float(sum(1 for tick in ticks if tick <= now))
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'fake', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        return judge_behaviour(base, FakeRun(values), expectation)

    def test_read_at_cast_reads_the_hits_between_the_start_stamp_and_the_cast(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), at_cast_entry())
        steps = run.validate(scenario)['steps']
        labels = [step.get('label') for step in steps]
        start = labels.index(expectation.model['start_label'])
        self.assertEqual(expectation.model['reads'][0], [expectation.model['start_label'], labels[start + 1]])
        self.assertEqual(steps[start + 1]['metric'], 'spell_damage_count')
        self.assertEqual(steps[start + 2]['action'], 'cast')
        self.assertIn('read between the start stamp and the cast', scenario['contract'])

    def test_read_at_cast_false_leaves_the_scenario_unchanged(self):
        plain = behaviour_scenario(load_fixture_class_file(23), chain_period_entry())
        off = behaviour_scenario(load_fixture_class_file(23), {**chain_period_entry(), 'read_at_cast': False})
        self.assertEqual(plain, off)

    def test_a_tick_at_the_cast_then_every_second_passes(self):
        self.assertEqual(self.judged_at_cast([2.0, 1002.0, 2002.0]).status, 'ok')

    def test_a_period_of_800_ms_alerts(self):
        self.assertEqual(self.judged_at_cast([2.0, 802.0, 1602.0, 2402.0]).status, 'alert')

    def test_a_hit_before_the_cast_alerts(self):
        self.assertEqual(self.judged_at_cast([0.0, 1002.0, 2002.0], at_cast=1.0).status, 'alert')

    def test_a_first_tick_one_period_late_is_not_ok(self):
        self.assertNotEqual(self.judged_at_cast([1002.0, 2002.0, 3002.0]).status, 'ok')

    def test_a_late_first_tick_alerts_when_the_clock_overruns_the_window(self):
        verdict = self.judged_at_cast([1002.0, 2002.0, 3002.0], step=25.0)
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('no tick at the cast', verdict.explanation)

    def test_without_the_first_tick_check_an_overrunning_clock_passes_a_late_first_tick(self):
        self.assertEqual(self.judged_at_cast([1002.0, 2002.0, 3002.0], step=25.0, first_at_cast=False).status, 'ok')

    def test_a_tick_at_the_cast_passes_when_the_clock_overruns_the_window(self):
        self.assertEqual(self.judged_at_cast([2.0, 1002.0, 2002.0, 3002.0], step=25.0).status, 'ok')

    def test_read_at_cast_false_leaves_the_model_without_the_first_tick_check(self):
        _, [plain] = behaviour_scenario(load_fixture_class_file(23), chain_period_entry())
        _, [at_cast] = behaviour_scenario(load_fixture_class_file(23), at_cast_entry())
        self.assertNotIn('first_at_cast', plain.model)
        self.assertTrue(at_cast.model['first_at_cast'])

    def test_read_at_cast_refuses_a_window_that_holds_a_late_third_tick(self):
        for window in ([0, 3000], [10, 2500], [0, 2000]):
            with self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), at_cast_entry(window=window))

    def test_read_at_cast_is_a_boolean(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), at_cast_entry(read_at_cast='yes'))


TOXIC_DART = 807330


def toxic_dart_entry(**changes) -> dict:
    return {'spell': 92115, 'kind': 'hit_period', 'variant': 'toxic_dart_period_control',
            'label_suffix': 'toxic_dart_period_control', 'name': 'Skirmisher',
            'quote': 'Increases the damage and tick rate of', 'trigger_spell': TOXIC_DART, 'hit_spell': TOXIC_DART,
            'expected_ms': 3000, 'window': [0, 7500], 'fixtures': [[801345, 'caster']], 'poll_ms': 10, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class HitPeriodDummyDistanceTests(unittest.TestCase):
    def test_a_dummy_distance_moves_only_the_dummy_and_names_it(self):
        class_file = load_fixture_class_file(23)
        plain, plain_expectations = behaviour_scenario(class_file, toxic_dart_entry())
        placed, placed_expectations = behaviour_scenario(class_file, toxic_dart_entry(dummy_distance=10))
        run.validate(placed)
        self.assertEqual([creature['distance'] for creature in plain['creatures']], [3])
        self.assertEqual([creature['distance'] for creature in placed['creatures']], [10.0])
        self.assertEqual(placed['steps'], plain['steps'])
        self.assertEqual(placed_expectations, plain_expectations)
        self.assertEqual(placed['contract'], plain['contract'] + ' The dummy stands 10 yd from the caster.')

    def test_a_dummy_distance_outside_the_limit_is_refused(self):
        for distance in (0, -5, 1000):
            with self.subTest(distance=distance):
                with self.assertRaises(ValueError):
                    behaviour_scenario(load_fixture_class_file(23), toxic_dart_entry(dummy_distance=distance))


SERRATED_SHOT = 575836


def at_apply_entry(**changes) -> dict:
    return {**chain_period_entry(), 'window': [0, 2500], 'first_tick_at_apply': True, 'hit_spell': SERRATED_SHOT,
            **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class HitPeriodFirstTickAtApplyTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.scenario, [cls.expectation] = behaviour_scenario(load_fixture_class_file(23), at_apply_entry())

    def judged(self, ticks: list[float], flagged: bool = True) -> Verdict:
        expectation = self.expectation
        model = expectation.model
        if not flagged:
            model = {key: value for key, value in model.items() if key != 'first_tick_at_apply'}
            expectation = replace(expectation, model=model)
        values = {model['control_label']: 0.0, model['start_label']: 0.0}
        for index, (time_label, hits_label) in enumerate(model['reads']):
            now = 10.0 + index * 10.0
            values[time_label] = now
            values[hits_label] = float(sum(1 for tick in ticks if tick <= now))
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'fake', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        return judge_behaviour(base, FakeRun(values), expectation)

    def test_a_first_tick_before_or_after_the_first_poll_reads_the_same_period(self):
        for first in (5.0, 15.0, 225.0):
            with self.subTest(first=first):
                verdict = self.judged([first, first + 1000.0, first + 2000.0])
                self.assertEqual(verdict.status, 'ok', verdict.explanation)

    def test_without_the_option_a_tick_already_at_the_first_read_alerts(self):
        self.assertEqual(self.judged([5.0, 1005.0, 2005.0], flagged=False).status, 'alert')

    def test_a_wrong_period_two_ticks_at_the_first_read_or_a_late_first_tick_is_not_ok(self):
        self.assertEqual(self.judged([5.0, 805.0, 1605.0, 2405.0]).status, 'alert')
        self.assertEqual(self.judged([1.0, 2.0, 1002.0, 2002.0]).status, 'alert')
        self.assertEqual(self.judged([1002.0, 2002.0, 3002.0]).status, 'unmeasured')

    def test_the_option_changes_only_the_contract_and_the_model(self):
        plain_scenario, [plain] = behaviour_scenario(load_fixture_class_file(23), {**at_apply_entry(),
                                                                                 'first_tick_at_apply': False})
        scenario, expectation = self.scenario, self.expectation
        run.validate(scenario)
        self.assertEqual(scenario['steps'], plain_scenario['steps'])
        self.assertTrue(expectation.model['first_tick_at_apply'])
        self.assertNotIn('first_tick_at_apply', plain.model)
        self.assertIn('first tick lands at the aura apply', scenario['contract'])
        self.assertTrue(scenario['contract'].startswith(plain_scenario['contract']))

    def test_the_option_needs_a_hit_spell_with_the_extra_initial_period_attribute(self):
        entry = chain_period_entry()
        self.assertNotEqual(entry['hit_spell'], SERRATED_SHOT)
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), {**at_apply_entry(), 'hit_spell': entry['hit_spell']})
        behaviour_scenario(load_fixture_class_file(23), {**entry, 'window': [0, 2500]})
        behaviour_scenario(load_fixture_class_file(23), at_apply_entry())

    def test_entries_outside_the_rules_are_refused(self):
        for changes in ({'first_tick_at_apply': 'yes'}, {'read_at_cast': True}, {'window': [0, 3000]},
                        {'window': [10, 2500]}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), at_apply_entry(**changes))
