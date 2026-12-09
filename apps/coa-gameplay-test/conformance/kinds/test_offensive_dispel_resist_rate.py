import unittest

from behaviours import STRIKER, behaviour_scenario
from kinds.offensive_dispel_resist_rate import (CONTROL, GATE_OFF, TREATMENT, TREATMENT_CAST, TREATMENT_CONTROL,
                                                arm_risk, arm_trials, before_label, cast_label, clamped_survive_rate,
                                                gate_label, offensive_dispel_resist_spec,
                                                offensive_dispel_resist_verdict, read_label)
from profile import CASTER, DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict
from values import ALLY

BASE_ENTRY = {
    'spell': 804633, 'kind': 'offensive_dispel_resist_rate', 'variant': 'dispel_resist',
    'label_suffix': 'dispel_resist', 'name': 'Void-Enchanted Armor',
    'quote': 'Increases your chance to resist dispel effects by $s1%.',
    'buff_spell': 48161, 'treatment_resist_pct': 20, 'parts': 6}
GATED_ENTRY = {
    'spell': 300287, 'kind': 'offensive_dispel_resist_rate', 'variant': 'dispel_resist',
    'label_suffix': 'dispel_resist', 'name': 'Forbidden Resilience',
    'quote': 'and have a $s1% increased chance to resist dispel effects.',
    'buff_spell': 48161, 'treatment_resist_pct': 25, 'learn': [92131, 520326], 'gate_cast': 520326, 'parts': 6}
ALLY_ENTRY = {
    'spell': 525060, 'kind': 'offensive_dispel_resist_rate', 'variant': 'dispel_resist',
    'label_suffix': 'dispel_resist', 'name': 'Crystalline Reflection',
    'quote': 'Increases the chance for Void Shield to resist dispel effects on allies by $s2%',
    'buff_spell': 578115, 'target': ALLY, 'treatment_resist_pct': 50, 'parts': 6}


def scenario_of(entry: dict):
    return behaviour_scenario(load_class_file(25), entry)


def survived_reads(prefix: str, arm: str, trials: int, survived: int) -> dict:
    return {read_label(prefix, arm, trial): 1.0 if trial <= survived else 0.0 for trial in range(1, trials + 1)}


def seeded_runs(model: dict, rates: dict, parts: int, gate_values: dict | None = None) -> list[FakeRun]:
    runs = []
    for _ in range(parts):
        values = {}
        for arm in model['arms']:
            trials = model['trials'][arm]
            values.update(survived_reads(model['prefix'], arm, trials, round(rates[arm] * trials)))
            if model.get('gate_cast') is not None:
                default = 0.0 if arm == GATE_OFF else 1.0
                for edge in ('before', 'after'):
                    val = (gate_values or {}).get((arm, edge), default)
                    values[gate_label(model['prefix'], arm, edge)] = val
        runs.append(FakeRun(values))
    return runs


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class OffensiveDispelResistRateTests(unittest.TestCase):
    def test_clamped_survive_rate_follows_calc_dispel_chance_bounds(self):
        self.assertEqual(clamped_survive_rate(-20), 0.0)
        self.assertEqual(clamped_survive_rate(0), 0.0)
        self.assertEqual(clamped_survive_rate(20), 0.2)
        self.assertEqual(clamped_survive_rate(100), 1.0)
        self.assertEqual(clamped_survive_rate(135), 1.0)

    def test_generates_valid_scenarios_for_caster_gated_and_ally_entries(self):
        for entry, expected_labels in (
                (BASE_ENTRY, ['804633 behaviour_metric_delta dispel_resist']),
                (GATED_ENTRY, ['300287 behaviour_metric_delta dispel_resist',
                               '300287 behaviour_metric_delta dispel_resist_gate_off']),
                (ALLY_ENTRY, ['525060 behaviour_metric_delta dispel_resist'])):
            with self.subTest(spell=entry['spell']):
                scenario, expectations = scenario_of(entry)
                validated = run.validate(scenario)
                self.assertEqual([item.label for item in expectations], expected_labels)
                striker = next(creature for creature in validated['creatures'] if creature['id'] == STRIKER)
                self.assertEqual(striker['spell_hit_bonus'], 100)
                self.assertEqual(striker['reaction'], 0)
                steps = validated['steps']
                learn = next(index for index, step in enumerate(steps)
                             if step['action'] == 'learn' and step.get('spell') == entry['spell'])
                dispels = [index for index, step in enumerate(steps)
                           if step['action'] == 'cast' and step['actor'] == STRIKER and step['spell'] == 527]
                trials = expectations[0].model['trials']
                self.assertEqual(len(dispels), sum(trials.values()))
                self.assertEqual(sum(index < learn for index in dispels), trials[CONTROL])
                if entry.get('target') == ALLY:
                    self.assertEqual([player['id'] for player in validated['players']], [CASTER, ALLY])
                    self.assertTrue(all(steps[index]['target'] == ALLY for index in dispels))
                else:
                    self.assertTrue(all(steps[index]['target'] == CASTER for index in dispels))
                if entry.get('gate_cast') == 520326:
                    self.assertTrue(any(step['action'] == 'set_aura' and step.get('spell') == 680604
                                        for step in steps))

    def test_trials_are_sized_within_residual_for_both_false_fail_and_false_pass(self):
        for entry in (BASE_ENTRY, GATED_ENTRY, ALLY_ENTRY):
            with self.subTest(spell=entry['spell']):
                spec = offensive_dispel_resist_spec(entry)
                risk = arm_risk(spec)
                self.assertLessEqual(risk['false_fail_pair'], spec.residual)
                self.assertLessEqual(risk['max_false_pass_pair'], spec.residual)

    def test_seeded_ok_for_interior_gated_and_clamped_boundary_rates(self):
        _, [exp] = scenario_of(BASE_ENTRY)
        verdict = offensive_dispel_resist_verdict(base_verdict(exp),
                                                  seeded_runs(exp.model, {CONTROL: 0.0, TREATMENT: 0.2}, 6),
                                                  exp.model)
        self.assertEqual(verdict.status, 'ok')

        _, [main_exp, gate_exp] = scenario_of(GATED_ENTRY)
        self.assertEqual(offensive_dispel_resist_verdict(
            base_verdict(main_exp), seeded_runs(main_exp.model, {CONTROL: 0.0, TREATMENT: 0.25}, 6),
            main_exp.model).status, 'ok')
        self.assertEqual(offensive_dispel_resist_verdict(
            base_verdict(gate_exp), seeded_runs(gate_exp.model, {CONTROL: 0.0, GATE_OFF: 0.0}, 6),
            gate_exp.model).status, 'ok')

        clamped_entry = {**BASE_ENTRY, 'control_resist_pct': -20, 'treatment_resist_pct': 125, 'parts': 1}
        _, [clamped_exp] = scenario_of(clamped_entry)
        self.assertEqual(clamped_exp.model['rates'], {CONTROL: 0.0, TREATMENT: 1.0})
        self.assertEqual(offensive_dispel_resist_verdict(
            base_verdict(clamped_exp), seeded_runs(clamped_exp.model, {CONTROL: 0.0, TREATMENT: 1.0}, 1),
            clamped_exp.model).status, 'ok')

    def test_mutant_wrong_expectation_alerts(self):
        mutant_entry = {**BASE_ENTRY, 'treatment_resist_pct': 30}
        _, [exp] = scenario_of(mutant_entry)
        verdict = offensive_dispel_resist_verdict(base_verdict(exp),
                                                  seeded_runs(exp.model, {CONTROL: 0.0, TREATMENT: 0.2}, 6),
                                                  exp.model)
        self.assertEqual(verdict.status, 'alert')

    def test_alerts_when_treatment_fails_control_leaks_or_clamped_boundary_leaks(self):
        _, [exp] = scenario_of(BASE_ENTRY)
        self.assertEqual(offensive_dispel_resist_verdict(
            base_verdict(exp), seeded_runs(exp.model, {CONTROL: 0.0, TREATMENT: 0.0}, 6), exp.model).status, 'alert')
        self.assertEqual(offensive_dispel_resist_verdict(
            base_verdict(exp), seeded_runs(exp.model, {CONTROL: 0.2, TREATMENT: 0.2}, 6), exp.model).status, 'alert')
        _, [_, gate_exp] = scenario_of(GATED_ENTRY)
        self.assertEqual(offensive_dispel_resist_verdict(
            base_verdict(gate_exp), seeded_runs(gate_exp.model, {CONTROL: 0.0, GATE_OFF: 0.25}, 6),
            gate_exp.model).status, 'alert')
        clamped_entry = {**BASE_ENTRY, 'control_resist_pct': 0, 'treatment_resist_pct': 120, 'parts': 1}
        _, [clamped_exp] = scenario_of(clamped_entry)
        self.assertEqual(offensive_dispel_resist_verdict(
            base_verdict(clamped_exp), seeded_runs(clamped_exp.model, {CONTROL: 0.0, TREATMENT: 0.9}, 1),
            clamped_exp.model).status, 'alert')

    def test_unmeasured_on_missing_read_or_failed_gate_precondition(self):
        _, [exp] = scenario_of(BASE_ENTRY)
        runs = seeded_runs(exp.model, {CONTROL: 0.0, TREATMENT: 0.2}, 6)
        runs[0].values.pop(read_label(exp.model['prefix'], TREATMENT, 1))
        self.assertEqual(offensive_dispel_resist_verdict(base_verdict(exp), runs, exp.model).status, 'unmeasured')

        _, [main_exp, gate_exp] = scenario_of(GATED_ENTRY)
        self.assertEqual(offensive_dispel_resist_verdict(
            base_verdict(main_exp),
            seeded_runs(main_exp.model, {CONTROL: 0.0, TREATMENT: 0.25}, 6, {(TREATMENT, 'after'): 0.0}),
            main_exp.model).status, 'unmeasured')
        self.assertEqual(offensive_dispel_resist_verdict(
            base_verdict(gate_exp),
            seeded_runs(gate_exp.model, {CONTROL: 0.0, GATE_OFF: 0.0}, 6, {(GATE_OFF, 'before'): 1.0}),
            gate_exp.model).status, 'unmeasured')

    def test_refuses_inseparable_rates_clamped_equal_undersized_and_bad_spells(self):
        for bad in (
                {**BASE_ENTRY, 'control_resist_pct': 20, 'treatment_resist_pct': 20},
                {**BASE_ENTRY, 'control_resist_pct': -20, 'treatment_resist_pct': 0},
                {**BASE_ENTRY, 'control_resist_pct': 100, 'treatment_resist_pct': 130},
                {**BASE_ENTRY, 'control_resist_pct': 0, 'treatment_resist_pct': 1.5, 'parts': 1},
                {**BASE_ENTRY, 'control_resist_pct': 20, 'treatment_resist_pct': 23},
                {**BASE_ENTRY, 'control_trials': 1},
                {**BASE_ENTRY, 'control_trials': 5},
                {**BASE_ENTRY, 'trials': 50},
                {**BASE_ENTRY, 'target': 'dummy'},
                {**BASE_ENTRY, 'learn': [804633]},
                {**BASE_ENTRY, 'parts': 1}):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                scenario_of(bad)
        for bad_spell in (
                {**BASE_ENTRY, 'buff_spell': 804633},
                {**BASE_ENTRY, 'dispel_spell': 48161}):
            with self.subTest(bad_spell=bad_spell), self.assertRaises(ValueError):
                scenario_of(bad_spell)

    def test_interior_to_interior_rates_separate_cleanly(self):
        entry = {**BASE_ENTRY, 'control_resist_pct': 20, 'treatment_resist_pct': 35, 'parts': 12}
        spec = offensive_dispel_resist_spec(entry)
        trials = arm_trials(spec)
        self.assertGreater(trials[CONTROL], 0)
        self.assertGreater(trials[TREATMENT], 0)
        _, [exp] = scenario_of(entry)
        self.assertEqual(offensive_dispel_resist_verdict(
            base_verdict(exp), seeded_runs(exp.model, {CONTROL: 0.20, TREATMENT: 0.35}, 12), exp.model).status, 'ok')
        self.assertEqual(offensive_dispel_resist_verdict(
            base_verdict(exp), seeded_runs(exp.model, {CONTROL: 0.20, TREATMENT: 0.20}, 12), exp.model).status, 'alert')

    def test_gate_auras_sets_precondition_symmetrically_across_all_arms(self):
        plain, plain_exp = scenario_of(GATED_ENTRY)
        gated = {**GATED_ENTRY, 'gate_auras': [[500706, 95]]}
        scenario, expectations = scenario_of(gated)
        validated = run.validate(scenario)
        self.assertEqual([e.label for e in expectations], [e.label for e in plain_exp])
        steps = validated['steps']
        insanity_steps = [i for i, s in enumerate(steps)
                          if s['action'] == 'set_aura' and s.get('spell') == 500706 and s.get('stacks') == 95]
        self.assertEqual(len(insanity_steps), 3)
        for idx in insanity_steps[:2]:
            self.assertEqual(steps[idx]['actor'], CASTER)
            self.assertEqual(steps[idx + 1]['action'], 'set_aura')
            self.assertEqual(steps[idx + 1]['spell'], 680604)
            self.assertEqual(steps[idx + 2]['action'], 'cast')
            self.assertEqual(steps[idx + 2]['spell'], 520326)
        gate_off_idx = insanity_steps[2]
        self.assertEqual(steps[gate_off_idx]['actor'], CASTER)
        self.assertEqual(steps[gate_off_idx - 1],
                         {'action': 'set_aura', 'actor': CASTER, 'spell': 520326, 'stacks': 0})
        self.assertEqual(steps[gate_off_idx + 1]['action'], 'wait')
        self.assertEqual(steps[gate_off_idx + 1]['label'], 'offensive_dispel_resist_rate gate off settle')
        without_gate_auras = [s for s in steps
                              if not (s['action'] == 'set_aura' and s.get('spell') == 500706 and s.get('stacks') == 95)]
        self.assertEqual(without_gate_auras, plain['steps'])

    def test_refuses_invalid_gate_auras_or_gate_auras_without_gate_cast(self):
        for bad in (
                {**BASE_ENTRY, 'gate_auras': [[500706, 95]]},
                {**GATED_ENTRY, 'gate_auras': 500706},
                {**GATED_ENTRY, 'gate_auras': [[500706]]},
                {**GATED_ENTRY, 'gate_auras': [[0, 95]]},
                {**GATED_ENTRY, 'gate_auras': [[500706, -1]]},
                {**GATED_ENTRY, 'gate_auras': [[True, 95]]},
                {**GATED_ENTRY, 'gate_auras': [[500706, False]]}):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                scenario_of(bad)


UNDISPELLABLE_ENTRY = {
    'spell': 502537, 'kind': 'offensive_dispel_resist_rate', 'variant': 'undispellable',
    'label_suffix': 'undispellable', 'name': 'Nanobot Cleanser', 'quote': "can't be dispelled",
    'buff_spell': 502537, 'control_buff_spell': 48161, 'target': ALLY}


def tinker_scenario_of(entry: dict):
    return behaviour_scenario(load_class_file(28), entry)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class UndispellableBuffTests(unittest.TestCase):
    def test_the_control_dispels_the_magic_buff_and_the_treatment_holds_both_buffs_in_each_trial(self):
        scenario, [expectation] = tinker_scenario_of(UNDISPELLABLE_ENTRY)
        steps = run.validate(scenario)['steps']
        model = expectation.model
        self.assertEqual(model['arms'], [CONTROL, TREATMENT_CONTROL, TREATMENT])
        self.assertEqual(model['rates'], {CONTROL: 0.0, TREATMENT: 1.0, TREATMENT_CONTROL: 0.0})
        self.assertEqual(model['control_buff_spell'], 48161)
        self.assertEqual(expectation.displayed, '1.0000')
        learn = next(index for index, step in enumerate(steps)
                     if step['action'] == 'learn' and step.get('spell') == 502537)
        applied = [(index, step['spell']) for index, step in enumerate(steps)
                   if step['action'] == 'set_aura' and step.get('stacks') == 1]
        self.assertEqual({spell for index, spell in applied if index < learn}, {48161})
        self.assertEqual(sum(spell == 502537 for index, spell in applied if index > learn), model['trials'][TREATMENT])
        self.assertEqual(sum(spell == 48161 for index, spell in applied if index > learn), model['trials'][TREATMENT])
        dispels = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['actor'] == STRIKER]
        self.assertEqual(len(dispels), model['trials'][CONTROL] + model['trials'][TREATMENT])
        first = next(index for index in dispels if index > learn)
        self.assertEqual([(step['label'], step['spell']) for step in steps[first + 1:first + 3]],
                         [(read_label(model['prefix'], TREATMENT, 1), 502537),
                          (read_label(model['prefix'], TREATMENT_CONTROL, 1), 48161)])
        self.assertIn('Dispel 0', scenario['contract'])

    def test_a_held_buff_beside_a_dispelled_control_passes(self):
        _, [expectation] = tinker_scenario_of(UNDISPELLABLE_ENTRY)
        rates = {CONTROL: 0.0, TREATMENT_CONTROL: 0.0, TREATMENT: 1.0}
        verdict = offensive_dispel_resist_verdict(base_verdict(expectation),
                                                  seeded_runs(expectation.model, rates, 2), expectation.model)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        self.assertEqual(verdict.measured, 1.0)

    def test_a_dispelled_buff_or_a_dispel_that_never_lands_alerts(self):
        _, [expectation] = tinker_scenario_of(UNDISPELLABLE_ENTRY)
        for rates in ({CONTROL: 0.0, TREATMENT_CONTROL: 0.0, TREATMENT: 0.9},
                      {CONTROL: 0.0, TREATMENT_CONTROL: 0.0, TREATMENT: 0.0},
                      {CONTROL: 0.0, TREATMENT_CONTROL: 1.0, TREATMENT: 1.0},
                      {CONTROL: 1.0, TREATMENT_CONTROL: 0.0, TREATMENT: 1.0}):
            with self.subTest(rates=rates):
                verdict = offensive_dispel_resist_verdict(base_verdict(expectation),
                                                          seeded_runs(expectation.model, rates, 2), expectation.model)
                self.assertEqual(verdict.status, 'alert', verdict.explanation)

    def test_a_missing_control_read_in_a_treatment_trial_is_unmeasured(self):
        _, [expectation] = tinker_scenario_of(UNDISPELLABLE_ENTRY)
        runs = seeded_runs(expectation.model, {CONTROL: 0.0, TREATMENT_CONTROL: 0.0, TREATMENT: 1.0}, 2)
        runs[1].values.pop(read_label(expectation.model['prefix'], TREATMENT_CONTROL, 3))
        verdict = offensive_dispel_resist_verdict(base_verdict(expectation), runs, expectation.model)
        self.assertEqual(verdict.status, 'unmeasured')

    def test_refuses_a_dispellable_buff_a_bad_control_or_a_rate_other_than_held(self):
        for bad in ({**UNDISPELLABLE_ENTRY, 'buff_spell': 48161, 'control_buff_spell': 1243},
                    {**UNDISPELLABLE_ENTRY, 'control_buff_spell': 803449},
                    {**UNDISPELLABLE_ENTRY, 'control_buff_spell': 502537},
                    {**UNDISPELLABLE_ENTRY, 'treatment_resist_pct': 50},
                    {**UNDISPELLABLE_ENTRY, 'control_resist_pct': 20},
                    {**UNDISPELLABLE_ENTRY, 'learn': [520326], 'gate_cast': 520326},
                    {**{key: value for key, value in UNDISPELLABLE_ENTRY.items() if key != 'control_buff_spell'},
                     'treatment_resist_pct': 100}):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                tinker_scenario_of(bad)

    def test_without_a_control_buff_the_model_keeps_two_arms(self):
        _, [expectation] = scenario_of(BASE_ENTRY)
        self.assertEqual(expectation.model['arms'], [CONTROL, TREATMENT])
        self.assertNotIn('control_buff_spell', expectation.model)
        self.assertNotIn(TREATMENT_CONTROL, expectation.model['rates'])


RENEWED_ENTRY = {**GATED_ENTRY, 'gate_renew_every': 10, 'parts': 15}


def renewed_runs(model: dict, rates: dict, parts: int, skip: tuple | None = None, zero: tuple | None = None) -> list:
    runs = seeded_runs(model, rates, parts)
    every = model['gate_renew_every']
    for run_ in runs:
        for arm in (CONTROL, TREATMENT):
            for trial in range(every + 1, model['trials'][arm] + 1, every):
                label = gate_label(model['prefix'], arm, f'renewed before trial {trial}')
                if (arm, trial) != skip:
                    run_.values[label] = 0.0 if (arm, trial) == zero else 1.0
    return runs


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class GateRenewalTests(unittest.TestCase):
    def test_the_gate_is_cast_again_every_n_trials_of_the_control_and_treatment_arms_only(self):
        scenario, [expectation, _] = scenario_of(RENEWED_ENTRY)
        steps = run.validate(scenario)['steps']
        trials = expectation.model['trials']
        every = RENEWED_ENTRY['gate_renew_every']
        renewals = {arm: len(range(every + 1, trials[arm] + 1, every)) for arm in (CONTROL, TREATMENT)}
        self.assertGreater(renewals[TREATMENT], 0)
        casts = [step for step in steps if step['action'] == 'cast' and step['actor'] == CASTER
                 and step['spell'] == GATED_ENTRY['gate_cast']]
        self.assertEqual(len(casts), 2 + sum(renewals.values()))
        reads = [step['label'] for step in steps
                 if step['action'] == 'assert' and 'renewed before trial' in step['label']]
        self.assertEqual(len(reads), sum(renewals.values()))
        self.assertFalse([label for label in reads if f' {GATE_OFF} ' in label])

    def test_a_renewal_comes_right_before_the_dispel_trial_it_covers(self):
        scenario, [expectation, _] = scenario_of(RENEWED_ENTRY)
        steps = run.validate(scenario)['steps']
        every = RENEWED_ENTRY['gate_renew_every']
        read = next(index for index, step in enumerate(steps)
                    if step['action'] == 'assert' and step['label'].endswith(f'{TREATMENT} gate renewed before trial '
                                                                              f'{every + 1}'))
        self.assertEqual(steps[read - 1]['action'], 'wait')
        self.assertEqual(steps[read - 2]['action'], 'cast')
        self.assertEqual(steps[read - 2]['spell'], GATED_ENTRY['gate_cast'])
        self.assertEqual(steps[read + 1]['action'], 'set_aura')
        self.assertEqual(steps[read + 1]['spell'], GATED_ENTRY['buff_spell'])

    def test_a_renewed_gate_that_is_absent_or_unread_leaves_the_arm_unmeasured(self):
        _, [expectation, _] = scenario_of(RENEWED_ENTRY)
        model = expectation.model
        rates = {CONTROL: 0.0, TREATMENT: 0.25}
        every = RENEWED_ENTRY['gate_renew_every']
        ok = offensive_dispel_resist_verdict(base_verdict(expectation), renewed_runs(model, rates, 15), model)
        self.assertEqual(ok.status, 'ok')
        for kind in ('zero', 'skip'):
            with self.subTest(kind=kind):
                runs = renewed_runs(model, rates, 15, **{kind: (TREATMENT, every + 1)})
                verdict = offensive_dispel_resist_verdict(base_verdict(expectation), runs, model)
                self.assertEqual(verdict.status, 'unmeasured')
                self.assertIn(f'before trial {every + 1}', verdict.explanation)

    def test_without_the_key_the_scenario_and_the_model_are_unchanged(self):
        plain, [plain_expectation, _] = scenario_of(GATED_ENTRY)
        self.assertNotIn('gate_renew_every', plain_expectation.model)
        self.assertFalse([step for step in plain['steps'] if 'renewed' in step.get('label', '')])

    def test_refuses_a_renewal_without_a_gate_or_with_a_bad_count(self):
        for bad in ({**BASE_ENTRY, 'gate_renew_every': 10}, {**GATED_ENTRY, 'gate_renew_every': 0},
                    {**GATED_ENTRY, 'gate_renew_every': -5}, {**GATED_ENTRY, 'gate_renew_every': True},
                    {**GATED_ENTRY, 'gate_renew_every': 2.5}, {**GATED_ENTRY, 'gate_renew_every': '100'}):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                scenario_of(bad)


RESISTED_ENTRY = {
    'spell': 807622, 'kind': 'offensive_dispel_resist_rate', 'variant': 'dispel_resist',
    'label_suffix': 'dispel_resist', 'name': 'Volcanic Shell',
    'quote': 'While active, you have $s3% increased resistance to Dispel mechanics.',
    'buff_spell': 807622, 'control_buff_spell': 48161, 'treatment_resist_pct': 70, 'parts': 6}


def pyromancer_scenario_of(entry: dict):
    return behaviour_scenario(load_class_file(24), entry)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ResistedBuffTests(unittest.TestCase):
    def test_the_control_dispels_the_magic_buff_and_the_treatment_holds_the_resisted_buff_alone(self):
        scenario, [expectation] = pyromancer_scenario_of(RESISTED_ENTRY)
        steps = run.validate(scenario)['steps']
        model = expectation.model
        self.assertEqual(model['arms'], [CONTROL, TREATMENT])
        self.assertEqual(model['rates'], {CONTROL: 0.0, TREATMENT: 0.7})
        self.assertEqual(model['control_buff_spell'], 48161)
        self.assertEqual(expectation.displayed, '0.7000')
        learn = next(index for index, step in enumerate(steps)
                     if step['action'] == 'learn' and step.get('spell') == 807622)
        applied = [(index, step['spell']) for index, step in enumerate(steps)
                   if step['action'] == 'set_aura' and step.get('stacks') == 1]
        self.assertEqual({spell for index, spell in applied if index < learn}, {48161})
        self.assertEqual([spell for index, spell in applied if index > learn],
                         [807622] * model['trials'][TREATMENT])
        dispels = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['actor'] == STRIKER]
        self.assertEqual(len(dispels), model['trials'][CONTROL] + model['trials'][TREATMENT])
        first = next(index for index in dispels if index > learn)
        self.assertEqual((steps[first + 1]['label'], steps[first + 1]['spell']),
                         (read_label(model['prefix'], TREATMENT, 1), 807622))
        self.assertEqual(steps[first + 2]['action'], 'set_aura')
        self.assertIn('SPELL_AURA_MOD_DISPEL_RESIST (235)', scenario['contract'])
        self.assertIn('expected 0.7000', scenario['contract'])

    def test_one_draw_per_dispel_gives_the_resist_as_the_survive_rate(self):
        spec = offensive_dispel_resist_spec(RESISTED_ENTRY)
        self.assertEqual(clamped_survive_rate(spec.treatment_resist_pct), 0.7)
        risk = arm_risk(spec)
        self.assertLessEqual(risk['false_fail_pair'], spec.residual)
        self.assertLessEqual(risk['max_false_pass_pair'], spec.residual)

    def test_a_resist_at_the_expected_rate_passes(self):
        _, [expectation] = pyromancer_scenario_of(RESISTED_ENTRY)
        verdict = offensive_dispel_resist_verdict(base_verdict(expectation),
                                                  seeded_runs(expectation.model, {CONTROL: 0.0, TREATMENT: 0.7}, 6),
                                                  expectation.model)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        self.assertAlmostEqual(verdict.measured, 0.7, places=3)

    def test_no_resist_a_dispel_that_never_lands_or_a_shared_draw_alerts(self):
        _, [expectation] = pyromancer_scenario_of(RESISTED_ENTRY)
        for rates in ({CONTROL: 0.0, TREATMENT: 0.0},
                      {CONTROL: 0.0, TREATMENT: 1.0},
                      {CONTROL: 0.0, TREATMENT: 0.6},
                      {CONTROL: 0.5, TREATMENT: 0.7}):
            with self.subTest(rates=rates):
                verdict = offensive_dispel_resist_verdict(base_verdict(expectation),
                                                          seeded_runs(expectation.model, rates, 6), expectation.model)
                self.assertEqual(verdict.status, 'alert', verdict.explanation)

    def test_refuses_a_buff_without_its_own_resist_a_resisting_control_or_a_multiple_dispel(self):
        for bad in ({**RESISTED_ENTRY, 'buff_spell': 48161, 'control_buff_spell': 1243},
                    {**RESISTED_ENTRY, 'control_buff_spell': 807623},
                    {**RESISTED_ENTRY, 'control_buff_spell': 807622},
                    {**RESISTED_ENTRY, 'treatment_resist_pct': 0},
                    {**RESISTED_ENTRY, 'control_resist_pct': 20},
                    {**RESISTED_ENTRY, 'learn': [520326], 'gate_cast': 520326},
                    {**RESISTED_ENTRY, 'dispel_spell': 988}):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                pyromancer_scenario_of(bad)


if __name__ == '__main__':
    unittest.main()


CAST_ENTRY = {
    'spell': 804833, 'kind': 'offensive_dispel_resist_rate', 'variant': 'resist_cast',
    'label_suffix': 'resist_cast', 'name': 'Stormcloak (the companion aura resists a dispel)',
    'quote': 'has a $805161s2% chance to resist dispel effects', 'buff_spell': 805161, 'control_buff': 48161,
    'cast_buff': True, 'treatment_resist_pct': 60, 'gate_settle_ms': 1600, 'parts': 40}


def cast_runs(model: dict, parts: int, survived: float = 0.6, cast_present: float = 0.8) -> list:
    runs = seeded_runs(model, {CONTROL: 0.0, TREATMENT: survived}, parts)
    for run_ in runs:
        run_.values.update(survived_reads(model['prefix'], TREATMENT_CAST, model['trials'][TREATMENT],
                                          round(cast_present * model['trials'][TREATMENT])))
        run_.values.update({before_label(model['prefix'], trial): 1.0
                            for trial in range(1, model['trials'][TREATMENT] + 1)})
    return runs


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CastBuffTests(unittest.TestCase):
    def test_each_treatment_trial_removes_and_casts_the_spell_afresh_then_reads_both_auras(self):
        scenario, [expectation] = scenario_of(CAST_ENTRY)
        steps = run.validate(scenario)['steps']
        model = expectation.model
        self.assertEqual(model['arms'], [CONTROL, TREATMENT])
        self.assertEqual(model['cast_aura'], 804833)
        learn = next(index for index, step in enumerate(steps)
                     if step['action'] == 'learn' and step.get('spell') == 804833)
        self.assertEqual([step['spell'] for step in steps[:learn] if step['action'] == 'set_aura'
                          and step['stacks'] == 1], [48161] * model['trials'][CONTROL])
        casts = [index for index, step in enumerate(steps)
                 if step['action'] == 'cast' and step['actor'] == CASTER and step['spell'] == 804833]
        self.assertEqual(len(casts), model['trials'][TREATMENT])
        self.assertTrue(all(index > learn for index in casts))
        first = casts[0]
        self.assertEqual([(step['action'], step.get('spell')) for step in steps[first - 3:first]],
                         [('set_aura', 804833), ('set_aura', 805161), ('reset_cooldown', 804833)])
        self.assertEqual((steps[first + 1]['action'], steps[first + 1]['ms']), ('wait', 1600))
        self.assertEqual([(step['label'], step['spell']) for step in steps[first + 2:first + 3]]
                         + [(step['label'], step['spell']) for step in steps[first + 4:first + 6]],
                         [(before_label(model['prefix'], 1), 805161),
                          (read_label(model['prefix'], TREATMENT, 1), 805161),
                          (cast_label(model['prefix'], 1), 804833)])
        self.assertEqual((steps[first + 3]['actor'], steps[first + 3]['spell']), (STRIKER, 527))
        self.assertEqual(sum(step['action'] == 'cast' and step['actor'] == STRIKER for step in steps),
                         model['trials'][CONTROL] + model['trials'][TREATMENT])
        self.assertIn('afresh', scenario['contract'])

    def test_the_companion_survival_is_judged_and_the_cast_aura_is_recorded(self):
        _, [expectation] = scenario_of(CAST_ENTRY)
        verdict = offensive_dispel_resist_verdict(base_verdict(expectation), cast_runs(expectation.model, 40),
                                                  expectation.model)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        self.assertIn('was present in 7840 of 9800 treatment trials (recorded, not judged)', verdict.explanation)
        self.assertEqual(verdict.detail[TREATMENT_CAST], {'trials': 9800, 'present': 7840, 'before': 9800})
        for survived in (0.5, 0.7):
            self.assertEqual(offensive_dispel_resist_verdict(
                base_verdict(expectation), cast_runs(expectation.model, 40, survived), expectation.model).status,
                'alert')

    def test_a_companion_missing_before_the_dispel_is_unmeasured(self):
        _, [expectation] = scenario_of(CAST_ENTRY)
        runs = cast_runs(expectation.model, 40)
        runs[5].values[before_label(expectation.model['prefix'], 9)] = 0.0
        verdict = offensive_dispel_resist_verdict(base_verdict(expectation), runs, expectation.model)
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn('was on the caster before the dispel in 9799 of 9800', verdict.explanation)

    def test_a_dispel_that_misses_the_control_buff_or_a_missing_cast_read_is_not_ok(self):
        _, [expectation] = scenario_of(CAST_ENTRY)
        runs = seeded_runs(expectation.model, {CONTROL: 1.0, TREATMENT: 0.6}, 40)
        for run_ in runs:
            run_.values.update(survived_reads(expectation.model['prefix'], TREATMENT_CAST, 245, 245))
            run_.values.update({before_label(expectation.model['prefix'], trial): 1.0 for trial in range(1, 246)})
        self.assertEqual(offensive_dispel_resist_verdict(base_verdict(expectation), runs, expectation.model).status,
                         'alert')
        runs = cast_runs(expectation.model, 40)
        runs[3].values.pop(cast_label(expectation.model['prefix'], 7))
        self.assertEqual(offensive_dispel_resist_verdict(base_verdict(expectation), runs, expectation.model).status,
                         'unmeasured')

    def test_refuses_a_cast_buff_without_its_control_or_with_a_gate_or_a_repeated_buff(self):
        for bad in ({key: value for key, value in CAST_ENTRY.items() if key != 'control_buff'},
                    {**CAST_ENTRY, 'control_buff': 805161},
                    {**CAST_ENTRY, 'control_buff': 804833},
                    {**CAST_ENTRY, 'control_buff': 502537},
                    {**CAST_ENTRY, 'gate_cast': 520326, 'learn': [520326]},
                    {**CAST_ENTRY, 'control_buff_spell': 48161},
                    {**CAST_ENTRY, 'target': ALLY},
                    {**CAST_ENTRY, 'cast_buff': 1},
                    {key: value for key, value in CAST_ENTRY.items() if key != 'cast_buff'}):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                scenario_of(bad)

    def test_without_cast_buff_the_scenario_and_the_model_are_unchanged(self):
        _, [expectation] = scenario_of(BASE_ENTRY)
        self.assertNotIn('cast_aura', expectation.model)
        self.assertNotIn(TREATMENT_CAST, expectation.model['rates'])
