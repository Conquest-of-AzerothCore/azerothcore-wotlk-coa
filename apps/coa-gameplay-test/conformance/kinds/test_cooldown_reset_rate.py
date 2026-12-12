import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_class_file, load_fixture_class_file
import run
from test_behaviours import FakeRun, base_verdict

ENTRY = {'spell': 561353, 'name': 'Unholy Runes (Corpse Explosion reset rate)', 'kind': 'cooldown_reset_rate',
         'label_suffix': 'reset_rate', 'quote': 'a $h% chance to reset the cooldown of Corpse Explosion.',
         'talent': 561353, 'trigger_spell': 500237, 'reset_spell': 533236, 'chance_pct': 5, 'casts': 3300,
         'control_casts': 200, 'cast_wait_ms': 50}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CooldownResetRateTests(unittest.TestCase):
    def judged(self, resets: float, control_resets: float = 0.0, hits: float = 3300.0):
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), ENTRY)
        reads = expectation.model['reads']
        values = {reads['control hits']: 200.0, reads['control resets']: control_resets,
                  reads['treatment hits']: 200.0 + hits, reads['treatment resets']: control_resets + resets}
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_the_resets_are_clear_cooldown_packets_of_the_reset_spell_after_the_learn(self):
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), ENTRY)
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        learn = next(index for index, step in enumerate(steps)
                     if step['action'] == 'learn' and step['spell'] == 561353)
        packets = [index for index, step in enumerate(steps) if step.get('metric') == 'server_packets']
        self.assertEqual([steps[index]['row'] for index in packets], [533236, 533236])
        self.assertEqual({steps[index]['opcode'] for index in packets}, {0x1DE})
        self.assertLess(packets[0], learn)
        self.assertLess(learn, packets[1])

    def test_a_rate_inside_the_band_passes_and_far_off_it_alerts(self):
        self.assertEqual(self.judged(153.0).status, 'ok')
        self.assertEqual(self.judged(660.0).status, 'alert')

    def test_a_control_reset_alerts(self):
        self.assertEqual(self.judged(153.0, control_resets=1.0).status, 'alert')

    def test_fewer_casts_than_the_band_needs_are_refused(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), {**ENTRY, 'casts': 500})


FLAT_COST_TRIGGER = 504868
PERCENT_COST_TRIGGER = 707402


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CooldownResetRateCastPowerTests(unittest.TestCase):
    def test_a_cast_power_refills_the_trigger_power_before_every_cast(self):
        entry = {**ENTRY, 'trigger_spell': FLAT_COST_TRIGGER, 'cast_power': 300, 'casts': 3200,
                 'control_casts': 100}
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps)
                 if step['action'] == 'cast' and step['spell'] == FLAT_COST_TRIGGER]
        self.assertEqual(len(casts), 3300)
        self.assertTrue(all(steps[index - 1] == {'action': 'set_power', 'actor': 'caster', 'power': 6, 'value': 300}
                            for index in casts))

    def test_without_a_cast_power_a_costly_trigger_is_refused(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), {**ENTRY, 'trigger_spell': FLAT_COST_TRIGGER})

    def test_a_cast_power_below_the_cost_or_on_a_percent_cost_is_refused(self):
        for trigger, power in ((FLAT_COST_TRIGGER, 299), (PERCENT_COST_TRIGGER, 1000)):
            with self.subTest(trigger=trigger), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), {**ENTRY, 'trigger_spell': trigger,
                                                                 'cast_power': power})

    def test_a_free_trigger_without_a_cast_power_sets_no_power(self):
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), ENTRY)
        self.assertFalse(any(step['action'] == 'set_power' and step.get('power') is not None
                             and step.get('value') == 300 for step in scenario['steps']))


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CooldownResetRateAttemptAuraTests(unittest.TestCase):
    AURAS = [{'spell': 803166, 'stacks': 1, 'source': 'the trigger\'s CasterAuraSpell'}]

    def test_the_auras_are_set_before_every_cast(self):
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), {**ENTRY, 'casts': 3200, 'control_casts': 10,
                                                                       'attempt_auras': self.AURAS})
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast']
        self.assertEqual(len(casts), 3210)
        self.assertTrue(all(steps[index - 1] == {'action': 'set_aura', 'actor': 'caster', 'spell': 803166, 'stacks': 1}
                            for index in casts))
        self.assertIn('Aura 803166 is set on the caster', scenario['contract'])

    def test_without_attempt_auras_no_aura_is_set(self):
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), ENTRY)
        self.assertFalse(any(step['action'] == 'set_aura' for step in scenario['steps']))

    def test_attempt_auras_name_their_spell_stacks_and_source(self):
        for raw in ([], [{'spell': 803166, 'stacks': 1}], [{'spell': '803166', 'stacks': 1, 'source': 'x'}], {}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), {**ENTRY, 'attempt_auras': raw})


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CooldownResetRatePooledTests(unittest.TestCase):
    POOLED = {**ENTRY, 'casts': 800, 'parts': 4}

    def runs(self, resets_per_part, control_resets=(0.0, 0.0, 0.0, 0.0)):
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), self.POOLED)
        reads = expectation.model['reads']
        return expectation, [FakeRun({reads['control hits']: 200.0, reads['control resets']: control,
                                      reads['treatment hits']: 1000.0, reads['treatment resets']: control + resets})
                             for resets, control in zip(resets_per_part, control_resets)]

    def test_the_parts_are_pooled_into_one_rate(self):
        from kinds.cooldown_reset_rate import POOLED_JUDGE
        expectation, runs = self.runs((40.0, 41.0, 39.0, 40.0))
        verdict = POOLED_JUDGE(base_verdict(expectation), runs, expectation.model)
        self.assertEqual(verdict.status, 'ok')
        self.assertEqual(verdict.detail, {'resets': 160.0, 'hits': 3200.0})
        self.assertIn('over 4 pooled parts', verdict.explanation)

    def test_a_pooled_rate_off_the_band_or_a_control_reset_in_one_part_alerts(self):
        from kinds.cooldown_reset_rate import POOLED_JUDGE
        expectation, runs = self.runs((80.0, 80.0, 80.0, 80.0))
        self.assertEqual(POOLED_JUDGE(base_verdict(expectation), runs, expectation.model).status, 'alert')
        expectation, runs = self.runs((40.0, 40.0, 40.0, 40.0), control_resets=(0.0, 1.0, 0.0, 0.0))
        self.assertEqual(POOLED_JUDGE(base_verdict(expectation), runs, expectation.model).status, 'alert')

    def test_the_pooled_casts_must_reach_the_band_trials(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), {**self.POOLED, 'parts': 3})
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), self.POOLED)
        self.assertIn('one of 4 identical pooled parts', scenario['contract'])
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), ENTRY)
        self.assertNotIn('pooled parts', scenario['contract'])

    def test_the_dummy_can_stand_at_a_stated_distance(self):
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), {**ENTRY, 'dummy_distance': 17.5})
        self.assertEqual(scenario['creatures'][0]['distance'], 17.5)
        self.assertIn('17.5 yd from the caster', scenario['contract'])
        plain, _ = behaviour_scenario(load_fixture_class_file(23), ENTRY)
        self.assertNotIn('yd from the caster', plain['contract'])
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), {**ENTRY, 'dummy_distance': 0})


BASE_MANA = {'power': 0, 'value': 1500, 'source': 'seeded base mana'}
RESIDUAL = {'residual_target': 0.001, 'min_detectable': 5}


def with_base_mana():
    return {**load_fixture_class_file(23), 'base_mana': BASE_MANA}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CooldownResetRateResidualTests(unittest.TestCase):
    def judged(self, resets: float, entry: dict):
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), entry)
        reads = expectation.model['reads']
        values = {reads['control hits']: 200.0, reads['control resets']: 0.0,
                  reads['treatment hits']: 3500.0, reads['treatment resets']: resets}
        return expectation, judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_the_residual_judges_at_its_confidence_and_states_its_probabilities(self):
        expectation, verdict = self.judged(165.0, {**ENTRY, **RESIDUAL})
        self.assertEqual(expectation.model['residual']['confidence'], 0.9995)
        self.assertEqual(verdict.status, 'ok')
        self.assertIn('Wilson 0.9995 interval', verdict.explanation)
        self.assertIn('residual_target 0.001 per pair', verdict.explanation)

    def test_a_rate_five_points_off_alerts_under_the_residual(self):
        self.assertEqual(self.judged(330.0, {**ENTRY, **RESIDUAL})[1].status, 'alert')

    def test_without_the_residual_fields_the_model_and_text_are_unchanged(self):
        expectation, verdict = self.judged(165.0, ENTRY)
        self.assertNotIn('residual', expectation.model)
        self.assertIn('Wilson 99% interval', verdict.explanation)
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), ENTRY)
        self.assertNotIn('residual_target', scenario['contract'])

    def test_a_min_detectable_inside_the_band_is_refused(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), {**ENTRY, 'residual_target': 0.001, 'min_detectable': 1})


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CooldownResetRateFixtureResetTests(unittest.TestCase):
    SELF_RESET = {**ENTRY, 'reset_spell': 500237, 'casts': 3200, 'control_casts': 10, 'reset_between_attempts': True,
                  'trial_casts': True}
    PERCENT_COST = {**ENTRY, 'trigger_spell': PERCENT_COST_TRIGGER, 'reset_spell': PERCENT_COST_TRIGGER,
                    'casts': 1600, 'control_casts': 10, 'parts': 2, 'reset_between_attempts': True,
                    'base_mana_per_attempt': True}

    def judged(self, control_packets: float, treatment_packets: float):
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), self.SELF_RESET)
        reads = expectation.model['reads']
        values = {reads['control hits']: 10.0, reads['control resets']: control_packets,
                  reads['treatment hits']: 3210.0, reads['treatment resets']: control_packets + treatment_packets}
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_each_cast_is_preceded_by_a_cooldown_reset_and_casts_are_the_trials(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), self.SELF_RESET)
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast']
        self.assertEqual(len(casts), 3210)
        self.assertTrue(all(steps[index - 1] == {'action': 'reset_cooldown', 'actor': 'caster', 'spell': 500237}
                            for index in casts))
        trials = [step for step in steps if step.get('label', '').endswith(' hits')]
        self.assertEqual({step['metric'] for step in trials}, {'spell_cast_count'})
        self.assertEqual(expectation.model['fixture_resets'], {'control': 10, 'treatment': 3200})
        self.assertIn('exactly one packet per fixture reset', scenario['contract'])

    def test_base_mana_is_set_before_every_cast_of_a_percent_cost_trigger(self):
        scenario, _ = behaviour_scenario(with_base_mana(), self.PERCENT_COST)
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast']
        self.assertEqual(len(casts), 1610)
        self.assertTrue(all(steps[index - 2] == {'action': 'set_power', 'actor': 'caster', 'power': 0, 'value': 1500}
                            and steps[index - 1]['action'] == 'reset_cooldown' for index in casts))
        self.assertIn('set to the base mana before each cast', scenario['contract'])

    def test_the_fixture_packets_are_subtracted_from_the_resets(self):
        verdict = self.judged(10.0, 3200.0 + 160.0)
        self.assertEqual(verdict.status, 'ok')
        self.assertEqual((verdict.detail['resets'], verdict.detail['hits']), (160.0, 3200.0))

    def test_mutant_a_reset_rate_off_the_band_alerts(self):
        self.assertEqual(self.judged(10.0, 3200.0 + 640.0).status, 'alert')

    def test_a_control_without_one_packet_per_fixture_alerts(self):
        for control in (0.0, 9.0, 11.0):
            with self.subTest(control=control):
                verdict = self.judged(control, 3200.0 + 160.0)
                self.assertEqual(verdict.status, 'alert')
                self.assertIn('not 1:1', verdict.explanation)

    def test_base_mana_is_refused_on_a_trigger_without_a_percent_cost(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(with_base_mana(), {**ENTRY, 'base_mana_per_attempt': True})

    def test_a_percent_cost_trigger_without_base_mana_stays_refused(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(with_base_mana(), {**self.PERCENT_COST, 'base_mana_per_attempt': False})

    def test_a_reset_of_another_spell_than_the_counted_row_is_no_offset(self):
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), {**self.SELF_RESET, 'reset_spell': 533236})
        self.assertNotIn('fixture_resets', expectation.model)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CooldownResetRateTwoRateTests(unittest.TestCase):
    BASE_PASSIVE = 300313
    TWO_RATE = {**ENTRY, 'base_learn': [BASE_PASSIVE], 'control_chance_pct': 6, 'chance_pct': 16,
                'control_casts': 1000, 'casts': 2200, 'parts': 9, 'residual_target': 0.001, 'min_detectable': 4}
    COND_AURAS_CTRL = [{'spell': 500706, 'stacks': 40, 'source': 'seeded at threshold'}]
    COND_AURAS_TREAT = [{'spell': 500706, 'stacks': 41, 'source': 'seeded above threshold'}]
    CONDITION = {**TWO_RATE, 'base_learn': [BASE_PASSIVE, ENTRY['talent']],
                 'control_attempt_auras': COND_AURAS_CTRL, 'attempt_auras': COND_AURAS_TREAT}

    def pooled(self, entry: dict, ctrl_resets: float, treat_resets: float,
               ctrl_hits: float = 1000.0, treat_hits: float = 2200.0):
        from kinds.cooldown_reset_rate import POOLED_JUDGE
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), entry)
        reads = expectation.model['reads']
        runs = [FakeRun({reads['control hits']: ctrl_hits, reads['control resets']: ctrl_resets,
                         reads['treatment hits']: ctrl_hits + treat_hits,
                         reads['treatment resets']: ctrl_resets + treat_resets})
                for _ in range(entry['parts'])]
        return expectation, POOLED_JUDGE(base_verdict(expectation), runs, expectation.model)

    def test_two_rate_learned_contrast_learns_base_before_control_and_judges_both_arms(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), self.TWO_RATE)
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        learns = [(index, step['spell']) for index, step in enumerate(steps) if step['action'] == 'learn']
        ctrl_read = next(index for index, step in enumerate(steps)
                         if step.get('label') == expectation.model['reads']['control resets'])
        base_idx = next(index for index, spell in learns if spell == self.BASE_PASSIVE)
        talent_idx = next(index for index, spell in learns if spell == ENTRY['talent'])
        self.assertLess(base_idx, ctrl_read)
        self.assertLess(ctrl_read, talent_idx)
        self.assertEqual(expectation.model['control_chance_pct'], 6.0)
        self.assertAlmostEqual(expectation.model['residual']['confidence'], 0.99975)
        self.assertAlmostEqual(expectation.model['pair_residual_target'], 0.001)
        self.assertIn('Combined residual_target 0.001 per pair across both arms', scenario['contract'])
        _, verdict = self.pooled(self.TWO_RATE, 60.0, 352.0)
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.detail['control_rate'], 0.06, places=4)
        self.assertAlmostEqual(verdict.detail['delta'], 0.10, places=4)

    def test_two_rate_condition_contrast_learns_talent_before_control_and_swaps_auras(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), self.CONDITION)
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        talent_learns = [index for index, step in enumerate(steps)
                         if step['action'] == 'learn' and step['spell'] == ENTRY['talent']]
        ctrl_read = next(index for index, step in enumerate(steps)
                         if step.get('label') == expectation.model['reads']['control resets'])
        self.assertEqual(len(talent_learns), 1)
        self.assertLess(talent_learns[0], ctrl_read)
        ctrl_stacks = {step['stacks'] for step in steps[:ctrl_read]
                       if step['action'] == 'set_aura' and step['spell'] == 500706}
        treat_stacks = {step['stacks'] for step in steps[ctrl_read:]
                        if step['action'] == 'set_aura' and step['spell'] == 500706}
        self.assertEqual((ctrl_stacks, treat_stacks), ({40}, {41}))
        _, verdict = self.pooled(self.CONDITION, 60.0, 352.0)
        self.assertEqual(verdict.status, 'ok')

    def test_mutant_control_or_treatment_rate_off_band_alerts(self):
        for label, ctrl, treat in (('no_bonus_mutant', 60.0, 132.0), ('control_leaked_mutant', 160.0, 352.0),
                                   ('zero_control_mutant', 0.0, 352.0), ('both_high_mutant', 160.0, 132.0)):
            with self.subTest(case=label):
                _, verdict = self.pooled(self.TWO_RATE, ctrl, treat)
                self.assertEqual(verdict.status, 'alert')

    def test_missing_read_is_unmeasured_and_short_control_or_treatment_is_insufficient(self):
        from kinds.cooldown_reset_rate import POOLED_JUDGE
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), self.TWO_RATE)
        reads = expectation.model['reads']
        missing = POOLED_JUDGE(base_verdict(expectation), [FakeRun({reads['control hits']: 1000.0})],
                               expectation.model)
        self.assertEqual(missing.status, 'unmeasured')
        _, short_ctrl = self.pooled(self.TWO_RATE, 30.0, 352.0, ctrl_hits=500.0, treat_hits=2200.0)
        self.assertEqual(short_ctrl.status, 'insufficient_trials')
        _, short_treat = self.pooled(self.TWO_RATE, 60.0, 160.0, ctrl_hits=1000.0, treat_hits=1000.0)
        self.assertEqual(short_treat.status, 'insufficient_trials')

    def test_refuses_malformed_overlapping_undersized_or_confounded_two_rate_specs(self):
        bad = [
            {**self.TWO_RATE, 'base_learn': None},
            {**self.TWO_RATE, 'base_learn': []},
            {**self.TWO_RATE, 'base_learn': [self.BASE_PASSIVE, self.BASE_PASSIVE]},
            {**self.TWO_RATE, 'base_learn': [ENTRY['trigger_spell']]},
            {**self.TWO_RATE, 'base_learn': [ENTRY['reset_spell']]},
            {**self.TWO_RATE, 'control_chance_pct': 0},
            {**self.TWO_RATE, 'control_chance_pct': 100},
            {**self.TWO_RATE, 'control_chance_pct': True},
            {**self.TWO_RATE, 'control_chance_pct': 13, 'chance_pct': 16},
            {**self.TWO_RATE, 'control_casts': 100},
            {**self.TWO_RATE, 'control_attempt_auras': self.COND_AURAS_CTRL},
            {**self.CONDITION, 'control_attempt_auras': self.COND_AURAS_TREAT},
            {**self.CONDITION, 'control_attempt_auras': None},
            {**ENTRY, 'control_attempt_auras': self.COND_AURAS_CTRL},
            {**ENTRY, 'base_learn': [ENTRY['talent']]},
        ]
        for entry in bad:
            with self.subTest(entry=entry), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), entry)

    def test_without_two_rate_fields_single_rate_model_and_contract_stay_unchanged(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), ENTRY)
        self.assertNotIn('control_chance_pct', expectation.model)
        self.assertNotIn('control_minimum_trials', expectation.model)
        self.assertNotIn('disjoint G-20', scenario['contract'])


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CooldownResetRatePrimeCastTests(unittest.TestCase):
    PRIMED = {**ENTRY, 'casts': 800, 'parts': 4, 'trial_casts': True, 'prime_casts': [ENTRY['reset_spell']],
              'prime_wait_ms': 1600}

    def judged(self, resets: float, control_resets: float):
        from kinds.cooldown_reset_rate import POOLED_JUDGE
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), self.PRIMED)
        reads = expectation.model['reads']
        runs = [FakeRun({reads['control hits']: 200.0, reads['control resets']: control_resets,
                         reads['treatment hits']: 1000.0, reads['treatment resets']: control_resets + resets})
                for _ in range(4)]
        return POOLED_JUDGE(base_verdict(expectation), runs, expectation.model)

    def test_every_trigger_cast_follows_a_fixture_reset_and_a_cast_of_each_prime(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), self.PRIMED)
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        triggers = [index for index, step in enumerate(steps)
                    if step['action'] == 'cast' and step['spell'] == ENTRY['trigger_spell']]
        self.assertEqual(len(triggers), 1000)
        for index in triggers:
            self.assertEqual([(step['action'], step.get('spell')) for step in steps[index - 3:index]],
                             [('reset_cooldown', 533236), ('cast', 533236), ('wait', None)])
            self.assertEqual(steps[index - 1]['ms'], 1600)
        self.assertEqual(expectation.model['fixture_resets'], {'control': 200, 'treatment': 800})
        self.assertIn('so they are on cooldown when', scenario['contract'])

    def test_the_fixture_packets_of_a_primed_reset_spell_are_subtracted(self):
        self.assertEqual(self.judged(40.0 + 800.0, control_resets=200.0).status, 'ok')
        self.assertEqual(self.judged(40.0 + 800.0, control_resets=199.0).status, 'alert')

    def test_a_prime_that_is_not_the_reset_spell_adds_no_fixture_packets(self):
        entry = {**self.PRIMED, 'prime_casts': [FLAT_COST_TRIGGER]}
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), entry)
        self.assertNotIn('fixture_resets', expectation.model)
        self.assertIn({'action': 'learn', 'actor': 'caster', 'spell': FLAT_COST_TRIGGER}, scenario['steps'])

    def test_prime_casts_need_trial_casts_a_wait_and_spells_other_than_the_trigger(self):
        bad = [{**self.PRIMED, 'trial_casts': False}, {**self.PRIMED, 'prime_wait_ms': 0},
               {key: value for key, value in self.PRIMED.items() if key != 'prime_wait_ms'},
               {**self.PRIMED, 'prime_casts': []}, {**self.PRIMED, 'prime_casts': [ENTRY['trigger_spell']]},
               {**self.PRIMED, 'prime_casts': [533236, 533236]}, {**ENTRY, 'prime_wait_ms': 1600}]
        for entry in bad:
            with self.subTest(entry=entry), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), entry)

    def test_without_prime_casts_no_prime_step_is_added(self):
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), ENTRY)
        self.assertFalse(any(step.get('label') == 'prime' for step in scenario['steps']))
        self.assertNotIn('on cooldown when', scenario['contract'])


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CooldownResetRateCastTargetTests(unittest.TestCase):
    AT_CASTER = {**ENTRY, 'casts': 800, 'parts': 4, 'trial_casts': True, 'prime_casts': [FLAT_COST_TRIGGER],
                 'prime_wait_ms': 1600, 'cast_target': 'caster'}

    def test_the_trigger_and_prime_casts_target_the_caster(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), self.AT_CASTER)
        run.validate(scenario, run.SIMULATED_CLOCK)
        casts = [step for step in scenario['steps'] if step['action'] == 'cast']
        self.assertEqual(len(casts), 2000)
        self.assertEqual({step['target'] for step in casts}, {'caster'})
        self.assertEqual(expectation.model['cast_target'], 'caster')
        self.assertIn('is cast at the caster itself', scenario['contract'])
        self.assertIn('casts them at the caster itself', scenario['contract'])

    def test_without_the_key_the_scenario_and_model_are_unchanged(self):
        plain = {key: value for key, value in self.AT_CASTER.items() if key != 'cast_target'}
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), plain)
        at_caster, _ = behaviour_scenario(load_fixture_class_file(23), self.AT_CASTER)
        self.assertNotIn('cast_target', expectation.model)
        self.assertEqual({step['target'] for step in scenario['steps'] if step['action'] == 'cast'}, {'dummy'})
        self.assertEqual([{**step, 'target': 'dummy'} if step['action'] == 'cast' else step
                          for step in at_caster['steps']], scenario['steps'])

    def test_cast_target_is_the_caster_with_trial_casts(self):
        bad = [{**self.AT_CASTER, 'cast_target': 'dummy'}, {**self.AT_CASTER, 'cast_target': 'ally'},
               {**self.AT_CASTER, 'cast_target': True}, {**ENTRY, 'cast_target': 'caster'}]
        for entry in bad:
            with self.subTest(entry=entry), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), entry)


def fabric_reset_entry() -> dict:
    return next(entry for entry in load_class_file(22)['behaviours']
                if entry['spell'] == 806162 and entry.get('label_suffix') == 'fabric_reset_rate')


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CooldownResetRateClearPacketsPerResetTests(unittest.TestCase):
    PARTS = 12
    CASTS = 1700
    CONTROL_CASTS = 100

    def judged(self, entry: dict, treatment_packets: float):
        from kinds.cooldown_reset_rate import POOLED_JUDGE
        _, [expectation] = behaviour_scenario(load_class_file(22), entry)
        reads = expectation.model['reads']
        values = {reads['control hits']: float(self.CONTROL_CASTS), reads['control resets']: float(self.CONTROL_CASTS),
                  reads['treatment hits']: float(self.CONTROL_CASTS + self.CASTS),
                  reads['treatment resets']: float(self.CONTROL_CASTS) + treatment_packets}
        return POOLED_JUDGE(base_verdict(expectation), [FakeRun(dict(values)) for _ in range(self.PARTS)],
                            expectation.model)

    def test_the_packets_beyond_the_fixture_count_one_reset_per_stated_packets(self):
        verdict = self.judged(fabric_reset_entry(), self.CASTS + 2 * 340.0)
        self.assertEqual(verdict.status, 'ok')
        self.assertEqual((verdict.detail['resets'], verdict.detail['hits']),
                         (340.0 * self.PARTS, float(self.CASTS * self.PARTS)))
        self.assertIn('2 clear-cooldown packets per reset', verdict.explanation)

    def test_mutant_one_packet_per_reset_read_at_twice_the_rate_alerts(self):
        plain = {key: value for key, value in fabric_reset_entry().items() if key != 'clear_packets_per_reset'}
        self.assertEqual(self.judged(plain, self.CASTS + 2 * 340.0).status, 'alert')

    def test_packets_not_a_multiple_of_one_reset_alert(self):
        verdict = self.judged(fabric_reset_entry(), self.CASTS + 2 * 340.0 + 1)
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('not a multiple', verdict.explanation)

    def test_the_contract_and_model_state_the_packets_per_reset(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(22), fabric_reset_entry())
        self.assertEqual(expectation.model['clear_packets_per_reset'], 2)
        self.assertIn('Each reset sends 2 SMSG_CLEAR_COOLDOWN of 806299', scenario['contract'])
        run.validate(scenario, run.SIMULATED_CLOCK)

    def test_without_the_key_the_scenario_and_model_are_unchanged(self):
        plain_entry = {key: value for key, value in fabric_reset_entry().items() if key != 'clear_packets_per_reset'}
        plain, [plain_expectation] = behaviour_scenario(load_class_file(22), plain_entry)
        keyed, _ = behaviour_scenario(load_class_file(22), fabric_reset_entry())
        self.assertNotIn('clear_packets_per_reset', plain_expectation.model)
        self.assertNotIn('SMSG_CLEAR_COOLDOWN of 806299:', plain['contract'])
        self.assertEqual(plain['steps'], keyed['steps'])

    def test_clear_packets_per_reset_is_an_integer_of_at_least_two(self):
        for value in (1, 0, -2, 2.0, True, '2'):
            with self.subTest(value=value), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(22), {**fabric_reset_entry(), 'clear_packets_per_reset': value})

    def test_a_reset_spell_without_a_category_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'has no Category'):
            behaviour_scenario(load_class_file(22), {**fabric_reset_entry(), 'reset_spell': 806162})

    def test_a_category_no_reset_effect_clears_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'MiscValueB 1'):
            behaviour_scenario(load_class_file(22), {**fabric_reset_entry(), 'reset_spell': 572578})
