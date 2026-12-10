import unittest

from behaviours import STRIKER, behaviour_scenario
from kinds.debuff_resist_rate import (ADDED_ARMS, CASTER_HEALTH, PAIR_RUNS, RATE_ARMS, boosted,
                                      debuff_resist_rate_spec, debuff_resist_rate_verdict, exact_false_fail, label,
                                      primed_share, rate_chances, rate_trials, read_label)
from profile import CASTER, DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict

QUOTE = 'While at full health, your chance to resist the next Curse or Magic effect on you is increased by 100%.'
RATE_ENTRY = {
    'spell': 804613, 'kind': 'debuff_resist_rate', 'variant': 'curse', 'label_suffix': 'resist_curse',
    'name': 'Doomstride', 'quote': QUOTE, 'strike_spell': 702, 'base_chance_pct': 4, 'clear_auras': [706818],
    'low_health_pct': 90, 'parts': 11}
LOCKOUT_ENTRY = {
    'spell': 804613, 'kind': 'debuff_resist_rate', 'variant': 'lockout', 'label_suffix': 'resist_lockout',
    'name': 'Doomstride', 'quote': 'Can only occur once every 10 sec.', 'mode': 'lockout', 'strike_spell': 702,
    'base_chance_pct': 20, 'striker_level': 56, 'clear_auras': [706818], 'lockout_aura': 706818,
    'lockout_ms': 10000, 'locked_gap_ms': 300, 'locked_trials': 460, 'expiry_trials': 10,
    'expiry_margin_ms': 500, 'parts': 10}
ADDED_ENTRY = {
    'spell': 705044, 'kind': 'debuff_resist_rate', 'variant': 'root_resist', 'label_suffix': 'root_resist',
    'name': 'Dirty Fighter', 'quote': 'and increases your chance to resist root effects by $s2%.', 'mode': 'added',
    'strike_spell': 993738, 'base_chance_pct': 3.99, 'added_chance_pct': 25, 'parts': 16}


def scenario_of(entry: dict):
    return behaviour_scenario(load_class_file(14), entry)


def applied_reads(prefix: str, arm: str, trials: int, resisted: int) -> dict:
    return {read_label(prefix, arm, trial, 'applied'): 0.0 if trial <= resisted else 1.0
            for trial in range(1, trials + 1)}


def rate_runs(model: dict, rates: dict) -> list[FakeRun]:
    runs = []
    for _ in range(RATE_ENTRY['parts']):
        values = {}
        for arm, rate in rates.items():
            trials = model['trials'][arm]
            values.update(applied_reads(model['prefix'], arm, trials, round(rate * trials)))
        runs.append(FakeRun(values))
    return runs


def locked_runs(model: dict, primed_rate: float, unprimed_rate: float, share: float = primed_share(0.20),
                parts: int = 10) -> list[FakeRun]:
    runs = []
    trials = model['trials']['locked']
    primed = round(trials * share)
    for _ in range(parts):
        values = {}
        for trial in range(1, trials + 1):
            is_primed = trial <= primed
            index = trial if is_primed else trial - primed
            rate, count = (primed_rate, primed) if is_primed else (unprimed_rate, trials - primed)
            values[read_label(model['prefix'], 'locked', trial, 'primed')] = 1.0 if is_primed else 0.0
            values[read_label(model['prefix'], 'locked', trial, 'applied')] = (
                0.0 if index <= round(rate * count) else 1.0)
        runs.append(FakeRun(values))
    return runs


def expiry_runs(model: dict, held: float, ended: float) -> list[FakeRun]:
    values = {}
    for trial in range(1, model['trials']['expiry'] + 1):
        primed = trial % 3 == 0
        values[read_label(model['prefix'], 'expiry', trial, 'primed')] = 1.0 if primed else 0.0
        values[read_label(model['prefix'], 'expiry', trial, 'held')] = held if primed else 0.0
        values[read_label(model['prefix'], 'expiry', trial, 'ended')] = ended if primed else 0.0
    return [FakeRun(values)]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class DebuffResistRateTests(unittest.TestCase):
    def rate(self, rates: dict, low_health: bool = False):
        _, expectations = scenario_of(RATE_ENTRY)
        expectation = expectations[1 if low_health else 0]
        model = expectation.model
        return debuff_resist_rate_verdict(base_verdict(expectation), rate_runs(model, rates), model)

    def test_the_control_strikes_before_the_real_learn_and_the_striker_has_no_hit_bonus(self):
        scenario, expectations = scenario_of(RATE_ENTRY)
        steps = run.validate(scenario)['steps']
        striker = next(creature for creature in scenario['creatures'] if creature['id'] == STRIKER)
        self.assertNotIn('spell_hit_bonus', striker)
        learn = next(index for index, step in enumerate(steps)
                     if step['action'] == 'learn' and step.get('spell') == 804613)
        trials = expectations[0].model['trials']
        strikes = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['actor'] == STRIKER]
        self.assertEqual(len(strikes), sum(trials.values()))
        self.assertEqual(sum(index < learn for index in strikes), trials['control'])
        self.assertFalse(any(step['action'] == 'set_aura' and step.get('spell') == 804613 for step in steps))
        healths = {step['value'] for step in steps if step['action'] == 'set_health' and step['actor'] == CASTER}
        self.assertEqual(healths, {CASTER_HEALTH, CASTER_HEALTH * 90 // 100})
        self.assertEqual([expectation.label for expectation in expectations],
                         ['804613 behaviour_metric_delta resist_curse',
                          '804613 behaviour_metric_delta resist_curse_low_health'])
        self.assertEqual({expectation.model['metric'] for expectation in expectations}, {'aura'})

    def test_the_trials_are_sized_for_the_stated_residual(self):
        scenario, expectations = scenario_of(RATE_ENTRY)
        model = expectations[0].model
        self.assertEqual(model['trials'], {'control': 406, 'treatment': 696, 'low_health': 406})
        self.assertEqual(model['minimum'], {'control': 4466, 'treatment': 7656, 'low_health': 4466})
        self.assertIn('exact binomial through the judge', scenario['contract'])
        self.assertIn('9.8e-04 for the 3 arms over a pair of 2 runs', scenario['contract'])

    def test_the_class_rate_entries_meet_the_residual_by_the_exact_false_fail_of_the_judge(self):
        entries = [entry for entry in load_class_file(14)['behaviours']
                   if entry['kind'] == 'debuff_resist_rate' and entry.get('mode', 'rate') == 'rate']
        self.assertEqual({entry['label_suffix'] for entry in entries}, {'resist_curse', 'resist_magic'})
        for entry in entries:
            spec = debuff_resist_rate_spec(entry)
            trials, chances = rate_trials(spec), rate_chances(spec)
            arms = {arm: exact_false_fail(trials[arm] * spec.parts, chances[arm]) for arm in RATE_ARMS}
            for arm, risk in arms.items():
                self.assertLessEqual(risk, spec.residual / (PAIR_RUNS * len(RATE_ARMS)), (entry['label_suffix'], arm))
            self.assertLessEqual(PAIR_RUNS * sum(arms.values()), 1e-3, entry['label_suffix'])

    def test_the_normal_approximation_sizing_misses_the_residual(self):
        arm_run = 1e-3 / (PAIR_RUNS * len(RATE_ARMS))
        control, treatment = exact_false_fail(3860, 0.04), exact_false_fail(7270, boosted(0.04))
        self.assertGreater(control, arm_run)
        self.assertGreater(PAIR_RUNS * (2 * control + treatment), 1e-3)

    def test_the_lockout_states_its_pair_residual(self):
        scenario, expectations = scenario_of(LOCKOUT_ENTRY)
        self.assertEqual(expectations[0].model['minimum'], {'primed': 642, 'unprimed': 642})
        self.assertAlmostEqual(expectations[0].model['hold_z'], 3.93, places=2)
        self.assertIn('at most 6.4e-04 per pair of 2 runs', scenario['contract'])
        with self.assertRaises(ValueError):
            scenario_of({**LOCKOUT_ENTRY, 'locked_trials': 430})

    def test_the_second_stock_roll_passes_and_the_mutants_alert(self):
        conformant = {'control': 0.04, 'treatment': boosted(0.04), 'low_health': 0.04}
        self.assertEqual(self.rate(conformant).status, 'ok')
        self.assertEqual(self.rate({**conformant, 'treatment': 0.04}).status, 'alert')
        self.assertEqual(self.rate({**conformant, 'treatment': 1.0}).status, 'alert')
        self.assertEqual(self.rate({**conformant, 'control': 0.0}).status, 'alert')

    def test_the_low_health_arm_resists_at_the_stock_chance(self):
        conformant = {'control': 0.04, 'treatment': boosted(0.04), 'low_health': 0.04}
        self.assertEqual(self.rate(conformant, low_health=True).status, 'ok')
        self.assertEqual(self.rate({**conformant, 'low_health': boosted(0.04)}, low_health=True).status, 'alert')

    def test_a_missing_read_is_unmeasured(self):
        _, expectations = scenario_of(RATE_ENTRY)
        expectation = expectations[0]
        verdict = debuff_resist_rate_verdict(base_verdict(expectation), [FakeRun({})], expectation.model)
        self.assertEqual(verdict.status, 'unmeasured')

    def test_the_lockout_blocks_the_second_roll_on_primed_trials(self):
        scenario, expectations = scenario_of(LOCKOUT_ENTRY)
        run.validate(scenario)
        striker = next(creature for creature in scenario['creatures'] if creature['id'] == STRIKER)
        self.assertEqual(striker['level'], 56)
        locked = expectations[0]
        model = locked.model

        def status(primed, unprimed, share=primed_share(0.20)):
            return debuff_resist_rate_verdict(base_verdict(locked), locked_runs(model, primed, unprimed, share),
                                              model).status
        self.assertEqual(status(0.20, boosted(0.20)), 'ok')
        self.assertEqual(status(boosted(0.20), boosted(0.20)), 'alert')
        self.assertEqual(status(0.20, 0.20), 'alert')

    def test_a_lockout_started_by_any_landing_alerts_on_the_primed_share(self):
        _, expectations = scenario_of(LOCKOUT_ENTRY)
        locked = expectations[0]
        model = locked.model
        landed = (1 - 0.20) ** 2
        verdict = debuff_resist_rate_verdict(base_verdict(locked),
                                             locked_runs(model, 0.20, boosted(0.20), share=landed), model)
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('excludes (1 - p) p = 0.1600', verdict.explanation)

    def test_the_lockout_aura_holds_inside_and_ends_after(self):
        _, expectations = scenario_of(LOCKOUT_ENTRY)
        expiry = expectations[1]
        model = expiry.model
        self.assertEqual(expiry.label, '804613 behaviour_metric_delta resist_lockout_expiry')
        for held, ended, expected in ((1.0, 0.0, 'ok'), (0.0, 0.0, 'alert'), (1.0, 1.0, 'alert')):
            verdict = debuff_resist_rate_verdict(base_verdict(expiry), expiry_runs(model, held, ended), model)
            self.assertEqual(verdict.status, expected)

    def test_an_incomplete_entry_is_refused(self):
        with self.assertRaises(ValueError):
            debuff_resist_rate_spec({**RATE_ENTRY, 'low_health_pct': 100})
        with self.assertRaises(ValueError):
            debuff_resist_rate_spec({**LOCKOUT_ENTRY, 'expiry_margin_ms': 10000})
        with self.assertRaises(ValueError):
            debuff_resist_rate_spec({**RATE_ENTRY, 'mode': 'other'})



@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class DebuffResistRateAddedTests(unittest.TestCase):
    def scenario(self):
        return behaviour_scenario(load_class_file(21), ADDED_ENTRY)

    def verdict(self, rates: dict):
        _, [expectation] = self.scenario()
        model = expectation.model
        runs = []
        for _ in range(ADDED_ENTRY['parts']):
            values = {}
            for arm, rate in rates.items():
                trials = model['trials'][arm]
                values.update(applied_reads(model['prefix'], arm, trials, round(rate * trials)))
            runs.append(FakeRun(values))
        return debuff_resist_rate_verdict(base_verdict(expectation), runs, model)

    def test_a_control_then_a_treatment_after_the_real_learn_and_no_low_health_arm(self):
        scenario, expectations = self.scenario()
        steps = run.validate(scenario)['steps']
        self.assertEqual([expectation.label for expectation in expectations],
                         ['705044 behaviour_metric_delta root_resist'])
        self.assertEqual(label(ADDED_ENTRY), ['705044 behaviour_metric_delta root_resist'])
        model = expectations[0].model
        self.assertEqual(model['trials'], {'control': 272, 'treatment': 1253})
        self.assertEqual(model['arms'], list(ADDED_ARMS))
        self.assertAlmostEqual(model['treatment'], 0.2899)
        learn = next(index for index, step in enumerate(steps)
                     if step['action'] == 'learn' and step.get('spell') == 705044)
        strikes = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['actor'] == STRIKER]
        self.assertEqual(len(strikes), 272 + 1253)
        self.assertEqual(sum(index < learn for index in strikes), 272)
        self.assertTrue(all(step['spell'] == 993738 for step in steps if step['action'] == 'cast'))
        healths = {step['value'] for step in steps if step['action'] == 'set_health' and step['actor'] == CASTER}
        self.assertEqual(healths, {CASTER_HEALTH})
        self.assertIn('the stock chance plus 0.2500, added to the same roll', scenario['contract'])
        self.assertIn('9.6e-04 for the 2 arms over a pair of 2 runs', scenario['contract'])

    def test_the_added_chance_passes_and_the_mutants_alert(self):
        conformant = {'control': 0.0399, 'treatment': 0.2899}
        self.assertEqual(self.verdict(conformant).status, 'ok')
        self.assertEqual(self.verdict({**conformant, 'treatment': 0.0399}).status, 'alert')
        self.assertEqual(self.verdict({**conformant, 'treatment': 0.25}).status, 'alert')
        self.assertEqual(self.verdict({**conformant, 'treatment': boosted(0.0399)}).status, 'alert')
        self.assertEqual(self.verdict({**conformant, 'control': 0.0}).status, 'alert')

    def test_the_rate_entries_keep_their_model(self):
        _, expectations = scenario_of(RATE_ENTRY)
        self.assertNotIn('treatment', expectations[0].model)
        self.assertEqual(expectations[0].model['arms'], ['control', 'treatment'])

    def test_an_incomplete_added_entry_is_refused(self):
        for changes in ({'added_chance_pct': 0}, {'low_health_pct': 90}, {'added_chance_pct': 97}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                debuff_resist_rate_spec({**ADDED_ENTRY, **changes})
        with self.assertRaises(ValueError):
            debuff_resist_rate_spec({**RATE_ENTRY, 'added_chance_pct': 25})

    def test_treatment_auras_are_held_before_every_strike_after_the_learn(self):
        entry = {**ADDED_ENTRY, 'treatment_auras': [[802630, 1]]}
        scenario, [expectation] = behaviour_scenario(load_class_file(21), entry)
        steps = run.validate(scenario)['steps']
        learn = next(index for index, step in enumerate(steps)
                     if step['action'] == 'learn' and step.get('spell') == 705044)
        held, strikes = [], []
        for index, step in enumerate(steps):
            if step['action'] == 'set_aura' and step['spell'] == 802630:
                self.assertEqual((step['actor'], step['stacks']), (CASTER, 1))
                held.append(index)
            elif step['action'] == 'cast' and step['actor'] == STRIKER:
                strikes.append(index)
        self.assertTrue(held and min(held) > learn)
        after = [index for index in strikes if index > learn]
        self.assertEqual(len(held), len(after))
        previous = [max([learn, *(index for index in strikes if index < strike)]) for strike in after]
        self.assertTrue(all(any(start < index < strike for index in held) for start, strike in zip(previous, after)))
        self.assertIn('[[802630, 1]] (spell, stacks) are set on the caster before every strike', scenario['contract'])
        plain, [plain_expectation] = self.scenario()
        self.assertFalse([step for step in plain['steps'] if step['action'] == 'set_aura' and step['spell'] == 802630])
        self.assertNotIn('After the learn', plain['contract'])
        self.assertEqual(expectation.model, plain_expectation.model)
        for wrong in ([[802630, 0]], [[802630]], [802630], [[802630, 1], [802630, 2]], [[993738, 1]], 802630):
            with self.subTest(treatment_auras=wrong), self.assertRaises(ValueError):
                debuff_resist_rate_spec({**ADDED_ENTRY, 'treatment_auras': wrong})


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class DebuffResistRateFixtureTests(unittest.TestCase):
    FEAR = {**ADDED_ENTRY, 'strike_spell': 6215, 'parts': 20, 'clear_diminishing': True, 'return_to_striker': True}

    def test_every_strike_follows_a_diminishing_clear_and_a_return_to_the_striker(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(21), self.FEAR)
        steps = run.validate(scenario)['steps']
        strikes = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['actor'] == STRIKER]
        self.assertEqual(len(strikes), sum(expectation.model['trials'].values()))
        for index in strikes:
            self.assertEqual([step['action'] for step in steps[index - 4:index]],
                             ['set_aura', 'clear_diminishing', 'relocate_to_creature', 'set_health'])
            self.assertEqual(steps[index - 2]['entry'], 36)
        self.assertIn("the caster's diminishing returns are cleared", scenario['contract'])
        self.assertIn('moved back onto the striker', scenario['contract'])

    def test_each_fixture_is_optional_and_absent_leaves_the_scenario_unchanged(self):
        scenario, _ = behaviour_scenario(load_class_file(21), {**self.FEAR, 'return_to_striker': False})
        actions = {step['action'] for step in scenario['steps']}
        self.assertIn('clear_diminishing', actions)
        self.assertNotIn('relocate_to_creature', actions)
        plain, _ = behaviour_scenario(load_class_file(21), ADDED_ENTRY)
        self.assertFalse({'clear_diminishing', 'relocate_to_creature'} & {step['action'] for step in plain['steps']})
        self.assertNotIn('diminishing returns are cleared', plain['contract'])

    def test_the_fixtures_are_booleans(self):
        for name in ('clear_diminishing', 'return_to_striker'):
            for raw in (1, 'yes', None):
                with self.subTest(name=name, raw=raw), self.assertRaises(ValueError):
                    debuff_resist_rate_spec({**ADDED_ENTRY, name: raw})


if __name__ == '__main__':
    unittest.main()
