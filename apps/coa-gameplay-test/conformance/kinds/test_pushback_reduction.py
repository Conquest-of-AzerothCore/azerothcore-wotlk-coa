from dataclasses import replace
import unittest

from behaviours import STRIKER, behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_fixture_class_file
import run
from test_behaviours import FakeRun, base_verdict, cast_indices, cycle_one_entry


class PushbackReductionTests(unittest.TestCase):
    def built(self):
        entry = next(entry for entry in load_fixture_class_file(23)['behaviours'] if entry['kind'] == 'pushback_reduction')
        single = {**entry, 'repeats': 1, 'windows': [[2440, 2560], [2930, 3050], [2680, 2800]]}
        return behaviour_scenario(load_fixture_class_file(23), single)

    def values(self, ends: dict, strikes: dict | None = None, step_ms: float = 1.0) -> dict:
        _, [expectation] = self.built()
        found = {}
        for index, (name, phase) in enumerate(expectation.model['phases'].items()):
            start = 10000.0 * (index + 1)
            found[phase['start']] = start
            low = {'unhit': 2440, 'hit': 2930, 'reduced': 2680}[name]
            for poll, (time_label, casting_label) in enumerate(phase['polls']):
                at = start + low + poll * step_ms
                found[time_label], found[casting_label] = at, 1.0 if at - start < ends[name] else 0.0
            if 'strike' in phase:
                offset = (strikes or {}).get(name, 1000.0)
                found[phase['strike']], found[phase['struck']] = start + offset, start + offset
                found[phase['strikes'][0]], found[phase['strikes'][1]] = 0.0, 1.0
        return found

    def judged(self, ends: dict, strikes: dict | None = None) -> str:
        _, [expectation] = self.built()
        return judge_behaviour(base_verdict(expectation), FakeRun(self.values(ends, strikes)), expectation).status

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_every_poll_and_strike_is_stamped_in_game_time(self):
        scenario, [expectation] = self.built()
        run.validate(scenario)
        steps = scenario['steps']
        strikes = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['actor'] == STRIKER]
        self.assertEqual(len(strikes), 2)
        for index in strikes:
            self.assertEqual((steps[index - 1]['metric'], steps[index + 1]['metric']), ('game_time_ms', 'game_time_ms'))
        reducer = cast_indices(steps, 807813)
        self.assertEqual(len(reducer), 1)
        self.assertLess(strikes[0], reducer[0])
        self.assertLess(reducer[0], strikes[1])

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_a_halved_pushback_is_ok_and_a_full_one_alerts(self):
        self.assertEqual(self.judged({'unhit': 2495, 'hit': 2983, 'reduced': 2739}), 'ok')
        self.assertEqual(self.judged({'unhit': 2495, 'hit': 2983, 'reduced': 2790}), 'alert')
        self.assertEqual(self.judged({'unhit': 2495, 'hit': 2983, 'reduced': 2760}), 'alert')

    def conditioned(self, **changes):
        entry = next(entry for entry in load_fixture_class_file(23)['behaviours']
                     if entry['kind'] == 'pushback_reduction')
        single = {**entry, 'repeats': 1, 'windows': [[2440, 2560], [2930, 3050], [2680, 2800]],
                  'caster_auras': [[48263, 1]], **changes}
        return behaviour_scenario(load_fixture_class_file(23), single)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_caster_auras_are_set_afresh_before_every_cast_of_every_phase(self):
        scenario, [expectation] = self.conditioned()
        run.validate(scenario)
        steps = scenario['steps']
        casts = cast_indices(steps, 501978)
        self.assertEqual(len(casts), 3)
        for index in casts:
            self.assertEqual(steps[index - 3:index - 1],
                             [{'action': 'set_aura', 'actor': 'caster', 'spell': 48263, 'stacks': 0},
                              {'action': 'set_aura', 'actor': 'caster', 'spell': 48263, 'stacks': 1}])
        self.assertEqual(sum(step['action'] == 'set_aura' for step in steps), 6)
        self.assertIn('the same in every phase', scenario['contract'])
        _, [plain] = self.built()
        self.assertEqual(expectation.model, plain.model)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_without_caster_auras_no_condition_is_set(self):
        scenario, _ = self.built()
        self.assertFalse(any(step['action'] == 'set_aura' for step in scenario['steps']))
        self.assertNotIn('the same in every phase', scenario['contract'])

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_co_learn_spells_are_learned_before_the_first_cast(self):
        scenario, [expectation] = self.conditioned(caster_auras=[], co_learn=[48263])
        run.validate(scenario)
        steps = scenario['steps']
        learn = steps.index({'action': 'learn', 'actor': 'caster', 'spell': 48263})
        self.assertLess(learn, cast_indices(steps, 501978)[0])
        self.assertIn('so every phase holds them: 48263.', scenario['contract'])
        _, [plain] = self.built()
        self.assertEqual(expectation.model, plain.model)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_reducer_each_casts_the_reducer_before_every_reduced_repeat(self):
        scenario, [expectation] = self.conditioned(caster_auras=[], repeats=3, reducer_each=True)
        run.validate(scenario)
        steps = scenario['steps']
        reducers = cast_indices(steps, 807813)
        casts = cast_indices(steps, 501978)
        self.assertEqual(len(casts), 9)
        self.assertEqual(len(reducers), 3)
        self.assertTrue(all(casts[5 + index] < reducers[index] < casts[6 + index] for index in range(3)))
        self.assertIn('before every reduced cast', scenario['contract'])
        plain, [once] = self.conditioned(caster_auras=[], repeats=3)
        self.assertEqual(len(cast_indices(plain['steps'], 807813)), 1)
        self.assertEqual(expectation.model, once.model)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_reducer_each_needs_a_cast_reducer_and_repeats(self):
        for changes in ({'reducer_each': True}, {'reducer_each': True, 'repeats': 3, 'reducer_learn': True,
                                                 'windows': [[2440, 2480], [2930, 2970], [2440, 2480],
                                                             [2680, 2720]]},
                        {'reducer_each': 1, 'repeats': 3}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.conditioned(caster_auras=[], **changes)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_without_co_learn_the_scenario_is_unchanged(self):
        scenario, _ = self.built()
        empty, _ = self.conditioned(caster_auras=[], co_learn=[])
        self.assertEqual(scenario, empty)
        self.assertNotIn('so every phase holds them', scenario['contract'])

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_a_condition_aura_below_one_stack_is_refused(self):
        with self.assertRaises(ValueError):
            self.conditioned(caster_auras=[[48263, 0]])

    def placed(self, **changes):
        entry = next(entry for entry in load_fixture_class_file(23)['behaviours']
                     if entry['kind'] == 'pushback_reduction')
        single = {**entry, 'repeats': 1, 'windows': [[2440, 2560], [2930, 3050], [2680, 2800]], **changes}
        return behaviour_scenario(load_fixture_class_file(23), single)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_target_auras_are_set_on_the_dummy_before_every_cast(self):
        scenario, [expectation] = self.placed(target_auras=[[48263, 2]])
        run.validate(scenario)
        steps = scenario['steps']
        casts = cast_indices(steps, 501978)
        self.assertEqual(len(casts), 3)
        for index in casts:
            self.assertEqual(steps[index - 2], {'action': 'set_aura', 'actor': 'caster', 'target': 'dummy',
                                                'spell': 48263, 'stacks': 2})
        self.assertEqual(sum(step['action'] == 'set_aura' for step in steps), 3)
        self.assertIn('Target auras on the dummy', scenario['contract'])
        _, [plain] = self.built()
        self.assertEqual(expectation.model, plain.model)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_dummy_distance_places_the_dummy_and_nothing_else_changes(self):
        plain, [plain_expectation] = self.built()
        placed, [placed_expectation] = self.placed(dummy_distance=20)
        run.validate(placed)
        self.assertEqual(plain['creatures'][0]['distance'], 3)
        self.assertEqual(placed['creatures'][0]['distance'], 20.0)
        self.assertEqual(placed['creatures'][1:], plain['creatures'][1:])
        self.assertEqual(placed['steps'], plain['steps'])
        self.assertIn('The dummy stands 20 yd from the caster.', placed['contract'])
        self.assertNotIn('yd from the caster', plain['contract'])
        self.assertEqual(placed_expectation.model, plain_expectation.model)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_a_target_aura_below_one_stack_or_a_dummy_out_of_reach_is_refused(self):
        for changes in ({'target_auras': [[48263, 0]]}, {'dummy_distance': 0}, {'dummy_distance': 101}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.placed(**changes)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_strikes_at_different_offsets_are_invalid(self):
        self.assertEqual(self.judged({'unhit': 2495, 'hit': 2983, 'reduced': 2739},
                                     {'hit': 1000.0, 'reduced': 1012.0}), 'unmeasured')

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_the_reducer_stamps_its_own_cast_or_its_learn_as_the_contrast(self):
        own = cycle_one_entry(807813, 'pushback_game_time')
        learned = cycle_one_entry(802988, 'pushback_game_time')
        contrast = lambda entry: behaviour_scenario(load_fixture_class_file(23), entry)[1][0].model['contrast']
        self.assertEqual(contrast(own), 'own_cast')
        self.assertEqual(contrast(learned), 'learned')
        self.assertEqual(contrast({**own, 'reducer_spell': 802988}), 'condition')

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_an_own_cast_reduction_is_a_promised_state_and_a_condition_one_is_not(self):
        from compare import observed
        from coverage import promised_state
        clause = 'and reduces the pushback suffered from damaging attacks while casting by 50%'
        _, [expectation] = self.built()
        found = judge_behaviour(base_verdict(expectation),
                                FakeRun(self.values({'unhit': 2495, 'hit': 2983, 'reduced': 2739})), expectation)
        stamped = replace(found, detail={**found.detail, **observed(expectation)})
        self.assertEqual(stamped.status, 'ok')
        self.assertTrue(promised_state(stamped, clause))
        self.assertFalse(promised_state(replace(stamped, detail={**stamped.detail, 'contrast': 'condition'}), clause))
        self.assertFalse(promised_state(stamped, 'Summon an Icebound Champion'))

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_a_spell_pushback_clause_promises_the_kinds_casting_state(self):
        from compare import observed
        from coverage import STATE, metric_evidence, promised_state, state_promises
        _, [expectation] = self.built()
        found = judge_behaviour(base_verdict(expectation),
                                FakeRun(self.values({'unhit': 2495, 'hit': 2983, 'reduced': 2739})), expectation)
        stamped = replace(found, detail={**found.detail, **observed(expectation)})
        self.assertEqual(stamped.detail['metric'], 'pushback_casting')
        self.assertEqual(metric_evidence()['pushback_casting'], STATE)
        self.assertEqual(state_promises()['casting'], r'\bcast\w*|haste|all actions|interrupt\w*')
        self.assertTrue(promised_state(stamped, 'and reduces your spell pushback suffered from taking damage by 50%.'))
        self.assertFalse(promised_state(stamped, 'Increases your Intellect by 5%'))


class PushbackLearnedReducerTests(unittest.TestCase):
    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_a_learned_reducer_adds_its_own_unhit_cast_after_the_learn(self):
        entry = next(entry for entry in load_fixture_class_file(23)['behaviours']
                     if entry['kind'] == 'pushback_reduction' and entry.get('reducer_learn'))
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), entry)
        run.validate(scenario)
        steps = scenario['steps']
        learn = next(index for index, step in enumerate(steps)
                     if step['action'] == 'learn' and step['spell'] == entry['reducer_spell'])
        casts = cast_indices(steps, entry['cast_spell'])
        repeats = entry.get('repeats', 1)
        self.assertEqual(len(casts), 4 * repeats)
        self.assertLess(casts[2 * repeats - 1], learn)
        self.assertLess(learn, casts[2 * repeats])
        self.assertEqual(list(expectation.model['samples']), ['unhit', 'hit', 'reduced_unhit', 'reduced'])
        self.assertNotIn('strike', expectation.model['samples']['reduced_unhit'][0])


class PushbackSampledTests(unittest.TestCase):
    def built(self, **changes):
        entry = next(entry for entry in load_fixture_class_file(23)['behaviours']
                     if entry['kind'] == 'pushback_reduction' and entry.get('repeats', 1) > 1
                     and entry.get('reducer_learn'))
        entry = {**entry, **changes}
        return entry, behaviour_scenario(load_fixture_class_file(23), entry)

    def judged(self, ends: dict, **changes) -> str:
        entry, (_, [expectation]) = self.built(**changes)
        lows = dict(zip(('unhit', 'hit', 'reduced_unhit', 'reduced'), (low for low, _ in entry['windows'])))
        values = {}
        for kind, samples in expectation.model['samples'].items():
            for index, phase in enumerate(samples):
                start = 100000.0 * (len(values) + 1)
                values[phase['start']] = start
                end = ends[kind] + (index % 3) * 3.0
                for poll, (at, casting) in enumerate(phase['polls']):
                    offset = lows[kind] + poll * 9.0
                    values[at], values[casting] = start + offset, 1.0 if offset < end else 0.0
                if 'strike' in phase:
                    values[phase['strike']], values[phase['struck']] = start + 1012.0, start + 1016.0
                    values[phase['strikes'][0]], values[phase['strikes'][1]] = 0.0, 1.0
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation).status

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_the_mean_of_repeated_casts_is_judged_with_its_interval(self):
        entry, (scenario, [expectation]) = self.built()
        run.validate(scenario)
        self.assertEqual(len(expectation.model['samples']['hit']), entry['repeats'])
        self.assertEqual(self.judged({'unhit': 2505, 'hit': 3005, 'reduced_unhit': 2125, 'reduced': 2375}), 'ok')
        self.assertEqual(self.judged({'unhit': 2505, 'hit': 3005, 'reduced_unhit': 2125, 'reduced': 2475}), 'alert')

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_a_condition_arm_expecting_no_reduction_alerts_on_an_unconditional_one(self):
        unreduced = {'unhit': 2505, 'hit': 3005, 'reduced_unhit': 2125, 'reduced': 2625}
        halved = {**unreduced, 'reduced': 2375}
        self.assertEqual(self.judged(unreduced, expected_pct=0), 'ok')
        self.assertEqual(self.judged(halved, expected_pct=0), 'alert')
        self.assertEqual(self.judged(halved), 'ok')
