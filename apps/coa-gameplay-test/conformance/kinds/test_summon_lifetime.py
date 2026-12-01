from dataclasses import replace
import math
import unittest
from unittest import mock

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_fixture_class_file
import run
from test_behaviours import FakeRun, base_verdict, cast_indices


class SummonLifetimeTests(unittest.TestCase):
    def built(self):
        entry = next(entry for entry in load_fixture_class_file(23)['behaviours']
                     if entry['kind'] == 'summon_lifetime' and entry['spell'] == 705747)
        return behaviour_scenario(load_fixture_class_file(23), entry)

    def judged(self, spawn_ms: float, end_ms: float, control: float = 0.0) -> str:
        _, [expectation] = self.built()
        model = expectation.model
        values = {model['control']: control, model['released']: 0.0, model['starts']['control']: 0.0,
                  model['starts']['treatment']: 100000.0}
        for window, low in (('spawn', 2500), ('end', 16500)):
            for index, (at, count) in enumerate(model['polls'][window]):
                offset = low + index * 25.0
                values[at], values[count] = 100000.0 + offset, 1.0 if spawn_ms <= offset < end_ms else 0.0
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation).status

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_the_talent_is_forced_and_learned_after_the_control_cast(self):
        scenario, _ = self.built()
        run.validate(scenario)
        steps = scenario['steps']
        mutant = next(index for index, step in enumerate(steps) if step['action'] == 'spell_mod_mutant')
        learn = next(index for index, step in enumerate(steps) if step['action'] == 'learn' and step['spell'] == 705747)
        casts = cast_indices(steps, 500968)
        self.assertEqual(len(casts), 2)
        self.assertLess(mutant, casts[0])
        self.assertLess(casts[0], learn)
        self.assertLess(learn, casts[1])

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_the_stated_lifetime_is_ok_and_a_short_or_control_summon_alerts(self):
        self.assertEqual(self.judged(3010.0, 18010.0), 'ok')
        self.assertEqual(self.judged(3010.0, 16010.0), 'unmeasured')
        self.assertEqual(self.judged(3010.0, 17010.0), 'alert')
        self.assertEqual(self.judged(3010.0, 18010.0, control=1.0), 'alert')


class SummonLifetimePooledTests(unittest.TestCase):
    def expectation(self):
        entry = next(entry for entry in load_fixture_class_file(23)['behaviours']
                     if entry['kind'] == 'summon_lifetime' and entry['spell'] == 807700)
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), entry)
        return replace(expectation, model={**expectation.model, 'parts': entry['parts']})

    def values(self, model: dict, end_ms: float | None) -> dict:
        found = {model['control']: 0.0, model['released']: 0.0, model['starts']['control']: 0.0,
                 model['starts']['treatment']: 100000.0}
        for window, low in (('spawn', 2500), ('end', 11500)):
            for index, (at, count) in enumerate(model['polls'][window]):
                offset = low + index * 25.0
                present = end_ms is not None and 3010.0 <= offset < end_ms
                found[at], found[count] = 100000.0 + offset, 1.0 if present else 0.0
        return found

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_parts_without_a_summon_are_left_out_and_a_summoned_part_is_judged(self):
        from kinds.summon_lifetime import behaviour_summon_lifetime_pooled_verdict
        expectation = self.expectation()
        model = expectation.model
        judged = lambda ends: behaviour_summon_lifetime_pooled_verdict(
            base_verdict(expectation), [FakeRun(self.values(model, end)) for end in ends], model).status
        self.assertEqual(judged([None, 13010.0, None]), 'ok')
        self.assertEqual(judged([None, None]), 'unmeasured')
        self.assertEqual(judged([13010.0, 12010.0]), 'alert')

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_the_pooled_entry_writes_one_scenario_per_part(self):
        entry = next(entry for entry in load_fixture_class_file(23)['behaviours']
                     if entry['kind'] == 'summon_lifetime' and entry['spell'] == 807700)
        self.assertGreaterEqual(entry['parts'], 40)


class SummonLifetimeBaselineTests(unittest.TestCase):
    BASELINE = {'baseline_count': 2, 'baseline_ms': 20000, 'roll_source': 'Example.cpp:1-2 (roll_chance_i)'}

    def entry(self, **changes) -> dict:
        entry = next(entry for entry in load_fixture_class_file(23)['behaviours']
                     if entry['kind'] == 'summon_lifetime' and entry['spell'] == 807700)
        return {**entry, **self.BASELINE, **changes}

    def built(self, **changes):
        return behaviour_scenario(load_fixture_class_file(23), self.entry(**changes))

    def values(self, model: dict, end_ms: float | None, control: float = 2.0, expired: float = 0.0,
               pre: float = 0.0, stray: float | None = None, end_low: int = 11500) -> dict:
        found = {model['control']: control, model['released']: 0.0, model['starts']['control']: 0.0,
                 model['starts']['treatment']: 100000.0, model['baseline']['expired']: expired}
        pre_time, pre_count = model['polls']['spawn'][0]
        self.assertEqual(pre_time, model['starts']['treatment'])
        found[pre_count] = pre
        for window, low, marks in (('spawn', 2500, model['polls']['spawn'][1:]), ('end', end_low, model['polls']['end'])):
            for index, (at, count) in enumerate(marks):
                offset = low + index * 25.0
                present = end_ms is not None and 3010.0 <= offset < end_ms
                found[at], found[count] = 100000.0 + offset, 3.0 if present else 2.0
        if stray is not None:
            found[model['polls']['end'][-1][1]] = stray
        return found

    def status(self, end_ms: float | None, **reads) -> str:
        _, [expectation] = self.built()
        return judge_behaviour(base_verdict(expectation), FakeRun(self.values(expectation.model, end_ms, **reads)),
                               expectation).status

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_the_baseline_expires_before_the_talent_and_the_treatment_starts_empty(self):
        scenario, [expectation] = self.built()
        run.validate(scenario)
        steps = scenario['steps']
        labels = [step.get('label') for step in steps]
        model = expectation.model
        learn = next(index for index, step in enumerate(steps) if step['action'] == 'learn' and step['spell'] == 807700)
        casts = cast_indices(steps, 500968)
        self.assertLess(labels.index(model['control']), labels.index(model['baseline']['expired']))
        self.assertLess(labels.index(model['baseline']['expired']), learn)
        self.assertLess(learn, labels.index(model['polls']['spawn'][0][1]))
        self.assertLess(labels.index(model['polls']['spawn'][0][1]), casts[1])
        wait = steps[labels.index('let the control baseline expire')]['ms']
        self.assertEqual(wait, 20000 - 3500 - 1600 + 1000)
        self.assertIn('Example.cpp:1-2', scenario['contract'])

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_the_extra_creature_is_judged_above_the_baseline(self):
        self.assertEqual(self.status(13010.0), 'ok')

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_a_lifetime_past_or_before_the_end_window_alerts(self):
        self.assertEqual(self.status(30000.0), 'alert')
        self.assertEqual(self.status(11000.0), 'alert')
        self.assertEqual(self.status(12010.0), 'alert')

    def windowed(self, end_window: list[int], end_ms: float) -> str:
        _, [expectation] = self.built(end_window=end_window)
        values = self.values(expectation.model, end_ms, end_low=end_window[0])
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation).status

    @staticmethod
    def collapsed_edges():
        from kinds.summon_lifetime import baseline_edges

        def collapsed(run, model, start):
            spawn, end = baseline_edges(run, model, start)
            if isinstance(end, tuple) and math.isinf(end[1]):
                return spawn, (end[0], end[0], end[2])
            if isinstance(end, tuple) and math.isinf(end[0]):
                return spawn, (end[1], end[1], end[2])
            return spawn, end
        return collapsed

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_an_unchanged_end_window_bounds_one_side_and_never_reads_ok(self):
        outlives, gone_before = ([11500, 13000], 30000.0), ([13000, 14000], 5000.0)
        self.assertEqual(self.windowed(*outlives), 'unmeasured')
        self.assertEqual(self.windowed(*gone_before), 'unmeasured')
        with mock.patch('kinds.summon_lifetime.baseline_edges', self.collapsed_edges()):
            self.assertEqual(self.windowed(*outlives), 'ok')
            self.assertEqual(self.windowed(*gone_before), 'ok')

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_a_one_sided_bound_outside_the_band_alerts_with_finite_detail(self):
        _, [expectation] = self.built()
        verdict = judge_behaviour(base_verdict(expectation), FakeRun(self.values(expectation.model, 30000.0)),
                                  expectation)
        self.assertEqual(verdict.status, 'alert')
        self.assertIsNone(verdict.detail['lifetime_range'][1])
        self.assertIn('at least', verdict.explanation)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_a_control_with_the_extra_creature_alerts_and_broken_baselines_are_unmeasured(self):
        self.assertEqual(self.status(13010.0, control=3.0), 'alert')
        self.assertEqual(self.status(13010.0, expired=1.0), 'unmeasured')
        self.assertEqual(self.status(13010.0, pre=2.0), 'unmeasured')
        self.assertEqual(self.status(13010.0, stray=1.0), 'unmeasured')

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_pooled_parts_at_the_baseline_are_left_out(self):
        from kinds.summon_lifetime import behaviour_summon_lifetime_pooled_verdict
        _, [expectation] = self.built()
        model = {**expectation.model, 'parts': 3}
        judged = lambda ends: behaviour_summon_lifetime_pooled_verdict(
            base_verdict(expectation), [FakeRun(self.values(model, end)) for end in ends], model).status
        self.assertEqual(judged([None, 13010.0, None]), 'ok')
        self.assertEqual(judged([None, None]), 'unmeasured')
        self.assertEqual(judged([13010.0, 30000.0]), 'alert')

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_baseline_fields_are_refused_alone_or_inside_the_end_window(self):
        for changes in ({'baseline_ms': None}, {'baseline_count': 0}, {'baseline_ms': 15000}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.built(**changes)
        entry = {key: value for key, value in self.entry().items() if key not in self.BASELINE}
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), {**entry, 'roll_source': 'Example.cpp:1'})
        _, [plain] = behaviour_scenario(load_fixture_class_file(23), entry)
        self.assertNotIn('baseline', plain.model)


class SummonLifetimeSpawnAtCastTests(unittest.TestCase):
    def entry(self, **changes) -> dict:
        entry = next(entry for entry in load_fixture_class_file(23)['behaviours']
                     if entry['kind'] == 'summon_lifetime' and entry['spell'] == 705747)
        return {**entry, 'spawn_window': [1, 300], 'end_window': [14000, 16000], **changes}

    def judged(self, spawn_at_cast: bool, pre: float = 0.0, gone_ms: float = 15001.0, end_low: int = 14000) -> str:
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23),
                                              self.entry(spawn_at_cast=spawn_at_cast, end_window=[end_low, 16000]))
        model = expectation.model
        values = {model['control']: 0.0, model['released']: 0.0, model['starts']['control']: 0.0,
                  model['starts']['treatment']: 100000.0}
        spawn = model['polls']['spawn']
        if spawn_at_cast:
            self.assertEqual(spawn[0][0], model['starts']['treatment'])
            values[spawn[0][1]] = pre
            spawn = spawn[1:]
        for window, low, marks in (('spawn', 1, spawn), ('end', end_low, model['polls']['end'])):
            for index, (at, count) in enumerate(marks):
                offset = low + index * 25.0
                values[at], values[count] = 100000.0 + offset, 1.0 if offset < gone_ms else 0.0
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation).status

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_spawn_at_cast_reads_the_count_before_the_cast_and_changes_nothing_else(self):
        plain, [plain_expectation] = behaviour_scenario(load_fixture_class_file(23), self.entry())
        at_cast, [expectation] = behaviour_scenario(load_fixture_class_file(23), self.entry(spawn_at_cast=True))
        run.validate(at_cast)
        pre = expectation.model['polls']['spawn'][0][1]
        steps = at_cast['steps']
        labels = [step.get('label') for step in steps]
        self.assertEqual([step for step in steps if step.get('label') != pre], plain['steps'])
        self.assertLess(labels.index(pre), labels.index(expectation.model['starts']['treatment']))
        self.assertEqual(expectation.model['polls']['spawn'][1:], plain_expectation.model['polls']['spawn'])
        self.assertTrue(at_cast['contract'].startswith(plain['contract']))

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_a_creature_present_from_the_first_poll_is_judged_only_with_the_read_before_the_cast(self):
        self.assertEqual(self.judged(True), 'ok')
        self.assertEqual(self.judged(False), 'unmeasured')
        self.assertEqual(self.judged(True, pre=1.0), 'unmeasured')

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_a_creature_gone_well_before_the_stated_lifetime_alerts_with_the_read_before_the_cast(self):
        self.assertEqual(self.judged(True, gone_ms=13000.0, end_low=12000), 'alert')
        self.assertEqual(self.judged(True, gone_ms=15001.0, end_low=12000), 'ok')

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_spawn_at_cast_is_a_boolean(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), self.entry(spawn_at_cast='yes'))


QUICK_SHOT = 572732
ADVANTAGE = 804329


class SummonLifetimeSetupTests(unittest.TestCase):
    def entry(self, **changes) -> dict:
        entry = next(entry for entry in load_fixture_class_file(23)['behaviours']
                     if entry['kind'] == 'summon_lifetime' and entry['spell'] == 705747)
        return {**entry, 'spawn_window': [1, 300], 'end_window': [14000, 16000], 'setup_casts': [QUICK_SHOT],
                'setup_auras': [[ADVANTAGE, 5]], 'dummy_distance': 10, **changes}

    def judged(self, pre: float = 0.0, gone_ms: float = 15001.0, end_low: int = 14000) -> str:
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), self.entry(end_window=[end_low, 16000]))
        model = expectation.model
        values = {model['control']: 0.0, model['released']: 0.0, model['starts']['control']: 0.0,
                  model['starts']['treatment']: 100000.0}
        spawn = model['polls']['spawn']
        self.assertEqual(spawn[0][0], model['starts']['treatment'])
        values[spawn[0][1]] = pre
        for low, marks in ((1, spawn[1:]), (end_low, model['polls']['end'])):
            for index, (at, count) in enumerate(marks):
                offset = low + index * 25.0
                values[at], values[count] = 100000.0 + offset, 1.0 if offset < gone_ms else 0.0
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation).status

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_the_setup_precedes_the_start_stamp_of_each_arm_and_the_treatment_reads_the_count_after_it(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), self.entry())
        run.validate(scenario)
        steps = scenario['steps']
        trigger = cast_indices(steps, 500968)
        setup = cast_indices(steps, QUICK_SHOT)
        self.assertEqual((len(trigger), len(setup)), (2, 2))
        advantage = [index for index, step in enumerate(steps)
                     if step['action'] == 'set_aura' and step['spell'] == ADVANTAGE]
        self.assertEqual([steps[index]['stacks'] for index in advantage], [5, 5, 0])
        pre = next(index for index, step in enumerate(steps)
                   if step.get('label') == expectation.model['polls']['spawn'][0][1])
        for arm, (first, second) in enumerate(zip(setup, trigger)):
            self.assertLess(first, advantage[arm])
            self.assertLess(advantage[arm], second)
        self.assertLess(advantage[1], pre)
        self.assertLess(pre, trigger[1])
        self.assertIn({'action': 'learn', 'actor': 'caster', 'spell': QUICK_SHOT}, steps)
        self.assertEqual(scenario['creatures'][0]['distance'], 10.0)
        for words in ('Setup before each trigger cast', f'{ADVANTAGE} is set on the caster with 5 stack(s)',
                      'not the subject of any check', 'The dummy stands 10 yd from the caster.'):
            self.assertIn(words, scenario['contract'])

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_without_the_fields_nothing_is_set_up_and_the_dummy_stays_at_three_yards(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), {
            key: value for key, value in self.entry().items()
            if key not in ('setup_casts', 'setup_auras', 'dummy_distance')})
        self.assertEqual(cast_indices(scenario['steps'], QUICK_SHOT), [])
        self.assertFalse([step for step in scenario['steps'] if step.get('spell') == ADVANTAGE])
        self.assertNotIn('Setup before', scenario['contract'])
        self.assertEqual(scenario['creatures'][0]['distance'], 3)
        self.assertNotIn('pre count', ' '.join(label for pair in expectation.model['polls']['spawn'] for label in pair))

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_a_creature_already_present_after_the_setup_is_unmeasured(self):
        self.assertEqual(self.judged(), 'ok')
        self.assertEqual(self.judged(pre=1.0), 'unmeasured')

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_a_creature_gone_before_the_band_after_the_setup_alerts(self):
        self.assertEqual(self.judged(gone_ms=15001.0, end_low=12000), 'ok')
        self.assertEqual(self.judged(gone_ms=13000.0, end_low=12000), 'alert')

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_malformed_setup_fields_are_refused(self):
        for changes in ({'setup_casts': QUICK_SHOT}, {'setup_casts': [0]}, {'setup_casts': ['572732']},
                        {'setup_auras': [ADVANTAGE]}, {'setup_auras': [[ADVANTAGE, 0]]},
                        {'setup_auras': [[ADVANTAGE, 5, 1]]}, {'dummy_distance': 0}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), self.entry(**changes))
