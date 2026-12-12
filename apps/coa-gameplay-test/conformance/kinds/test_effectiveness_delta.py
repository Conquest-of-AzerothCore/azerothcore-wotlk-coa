import unittest
from dataclasses import replace
from unittest import mock

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_fixture_class_file
import run
from test_behaviours import FakeRun, base_verdict

ENTRY = {'spell': 560613, 'name': 'Improved Mandates (Grim Mandate spell power)', 'kind': 'effectiveness_delta',
         'variant': 'grim_mandate', 'label_suffix': 'grim_mandate',
         'quote': 'Increases the effectiveness of your Mandates by $s1%.', 'expected': 58, 'before_expected': 49,
         'trigger_spell': 572789, 'gate_spell': 560613, 'target': 'caster', 'expire_ms': 1801000, 'wait_ms': 1000,
         'metric': 'spell_power', 'fields': {'school': 5}}
CLAUSE = 'Increases the effectiveness of your Mandates by 20%.'
READ_METRICS_BEFORE_RESISTANCE = ('spell_power', 'stat', 'dodge_chance', 'parry_chance', 'run_speed_rate')
READ_METRICS_BEFORE_ATTACK_POWER = (*READ_METRICS_BEFORE_RESISTANCE, 'resistance')
READ_METRICS_BEFORE_ATTACK_TIME = (*READ_METRICS_BEFORE_ATTACK_POWER, 'attack_power')
READ_METRICS_BEFORE_ARMOR = (*READ_METRICS_BEFORE_ATTACK_TIME, 'attack_time_ms')
READ_METRICS_BEFORE_REGENERATION = (*READ_METRICS_BEFORE_ARMOR, 'armor', 'cast_speed_multiplier', 'spell_crit_chance')


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class EffectivenessDeltaTests(unittest.TestCase):
    def built(self, **changes):
        return behaviour_scenario(load_fixture_class_file(23), {**ENTRY, **changes})

    def judged(self, before: float, after: float):
        _, [expectation] = self.built()
        model = expectation.model
        found = judge_behaviour(base_verdict(expectation), FakeRun({model['before_label']: before,
                                                                    model['after_label']: after}), expectation)
        return found

    def test_the_effect_is_cast_without_and_with_the_learned_modifier(self):
        scenario, [expectation] = self.built()
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == 572789]
        learn = next(index for index, step in enumerate(steps) if step['action'] == 'learn' and step['spell'] == 560613)
        self.assertEqual(len(casts), 2)
        self.assertLess(casts[0], learn)
        self.assertLess(learn, casts[1])
        self.assertEqual(expectation.model['contrast'], 'learned')
        self.assertEqual(expectation.model['metric'], 'effectiveness_spell_power')

    def test_the_modified_amount_passes_and_an_unmodified_one_alerts(self):
        self.assertEqual(self.judged(49.0, 58.0).status, 'ok')
        self.assertEqual(self.judged(49.0, 49.0).status, 'alert')

    def test_an_effectiveness_clause_promises_the_read_state(self):
        from coverage import STATE, metric_evidence, promised_state
        found = self.judged(49.0, 58.0)
        self.assertEqual(found.detail['metric'], 'effectiveness_spell_power')
        self.assertEqual(metric_evidence()['effectiveness_spell_power'], STATE)
        self.assertTrue(promised_state(found, CLAUSE))
        self.assertFalse(promised_state(found, 'Increases your spell power by 49.'))
        self.assertFalse(promised_state(replace(found, detail={**found.detail, 'contrast': 'condition'}), CLAUSE))

    def test_a_dodge_or_parry_read_is_judged_as_its_effectiveness_state(self):
        from coverage import STATE, metric_evidence, promised_state
        for metric in ('dodge_chance', 'parry_chance'):
            with self.subTest(metric=metric):
                scenario, [expectation] = self.built(metric=metric, fields={}, before_expected=25, expected=32,
                                                     expected_gain=7, tolerance=0.01)
                run.validate(scenario, run.SIMULATED_CLOCK)
                model = expectation.model
                reads = [step for step in scenario['steps'] if step.get('label') in (model['before_label'],
                                                                                      model['after_label'])]
                self.assertEqual([step['metric'] for step in reads], [metric, metric])
                self.assertEqual(model['metric'], f'effectiveness_{metric}')
                self.assertEqual(metric_evidence()[f'effectiveness_{metric}'], STATE)

                def judged(before: float, after: float):
                    return judge_behaviour(base_verdict(expectation),
                                           FakeRun({model['before_label']: before, model['after_label']: after}),
                                           expectation)

                self.assertEqual(judged(29.6024, 36.6024).status, 'ok')
                self.assertEqual(judged(29.6024, 29.6024).status, 'alert')
                self.assertEqual(judged(29.6024, 37.1024).status, 'alert')
                self.assertTrue(promised_state(judged(29.6024, 36.6024), 'and increases its effectiveness by 25%.'))

    def test_a_slow_on_the_dummy_is_judged_as_its_effectiveness_state(self):
        from coverage import STATE, metric_evidence, promised_state
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), {
            'spell': 301361, 'name': 'Shadow Enchantments (Lethargy Jinx slow)', 'kind': 'effectiveness_delta',
            'label_suffix': 'jinx_effect', 'quote': 'and effectiveness of your Jinxes by $s1%',
            'trigger_spell': 802065, 'gate_spell': 301361, 'target': 'dummy', 'measure_actor': 'dummy',
            'metric': 'run_speed_rate', 'fields': {}, 'before_expected': 0.57143, 'expected': 0.285715,
            'tolerance': 0.0001, 'wait_ms': 1500, 'expire_ms': 10500})
        run.validate(scenario, run.SIMULATED_CLOCK)
        model = expectation.model
        reads = [step for step in scenario['steps'] if step.get('label') in (model['before_label'],
                                                                              model['after_label'])]
        self.assertEqual([(step['metric'], step['actor']) for step in reads],
                         [('run_speed_rate', 'dummy'), ('run_speed_rate', 'dummy')])
        self.assertEqual(metric_evidence()['effectiveness_run_speed_rate'], STATE)

        def judged(before: float, after: float):
            return judge_behaviour(base_verdict(expectation),
                                   FakeRun({model['before_label']: before, model['after_label']: after}),
                                   expectation)

        self.assertEqual(judged(0.57143, 0.285715).status, 'ok')
        self.assertEqual(judged(0.57143, 0.57143).status, 'alert')
        self.assertTrue(promised_state(judged(0.57143, 0.285715), 'and effectiveness of your Jinxes by 50%'))

    def test_an_ally_resistance_is_judged_as_its_effectiveness_state(self):
        from coverage import STATE, metric_evidence, promised_state
        entry = {'spell': 704612, 'name': 'Pact Hunter (Vengeful Pact Shadow resistance)',
                 'kind': 'effectiveness_delta', 'label_suffix': 'pact_effectiveness',
                 'quote': 'Increases the effectiveness of your Pacts by $s1%.',
                 'trigger_spell': 803885, 'gate_spell': 704612, 'target': 'dummy', 'measure_actor': 'ally',
                 'ally_arm': {'allies': 1}, 'metric': 'resistance', 'fields': {'school': 5}, 'before_expected': 65,
                 'expected': 97, 'tolerance': 0.5, 'wait_ms': 1500, 'expire_ms': 500}
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        model = expectation.model
        reads = [step for step in scenario['steps'] if step.get('label') in (model['before_label'],
                                                                              model['after_label'])]
        self.assertEqual([(step['metric'], step['actor'], step['school']) for step in reads],
                         [('resistance', 'ally', 5), ('resistance', 'ally', 5)])
        self.assertEqual(model['metric'], 'effectiveness_resistance')
        self.assertEqual(metric_evidence()['effectiveness_resistance'], STATE)

        def judged(before: float, after: float):
            return judge_behaviour(base_verdict(expectation),
                                   FakeRun({model['before_label']: before, model['after_label']: after}),
                                   expectation)

        self.assertEqual(judged(65, 97).status, 'ok')
        self.assertEqual(judged(65, 65).status, 'alert')
        self.assertEqual(judged(65, 130).status, 'alert')
        self.assertTrue(promised_state(judged(65, 97), 'Increases the effectiveness of your Pacts by 50%.'))
        self.assertFalse(promised_state(judged(65, 97), "increases nearby allies' Shadow Resistance by 65"))
        with mock.patch('kinds.effectiveness_delta.READ_METRICS', READ_METRICS_BEFORE_RESISTANCE), \
                self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), entry)

    def test_a_dummy_attack_power_debuff_is_judged_as_its_effectiveness_state(self):
        from coverage import STATE, metric_evidence, promised_state
        entry = {'spell': 706177, 'name': 'Improved Sermon of Dread (Sermon of Dread attack power debuff)',
                 'kind': 'effectiveness_delta', 'label_suffix': 'sermon_attack_power',
                 'quote': 'Increases the effectiveness of Sermon of Dread by $s1%.',
                 'trigger_spell': 620614, 'gate_spell': 706177, 'target': 'dummy', 'measure_actor': 'dummy',
                 'cast_power': 2000, 'phase_auras': [[35785, 1, 'dummy', 'dummy']],
                 'metric': 'attack_power', 'fields': {}, 'before_expected': 900, 'expected': 843,
                 'expected_gain': -57, 'tolerance': 0.5, 'wait_ms': 1000, 'expire_ms': 31000}
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        model = expectation.model
        reads = [step for step in scenario['steps'] if step.get('label') in (model['before_label'],
                                                                              model['after_label'])]
        self.assertEqual([(step['metric'], step['actor']) for step in reads],
                         [('attack_power', 'dummy'), ('attack_power', 'dummy')])
        self.assertEqual(model['metric'], 'effectiveness_attack_power')
        self.assertEqual(metric_evidence()['effectiveness_attack_power'], STATE)

        def judged(before: float | None, after: float | None):
            values = {}
            if before is not None:
                values[model['before_label']] = before
            if after is not None:
                values[model['after_label']] = after
            return judge_behaviour(replace(base_verdict(expectation), status='unmeasured'), FakeRun(values),
                                   expectation)

        self.assertEqual(judged(900.0, 843.0).status, 'ok')
        self.assertEqual(judged(900.0, 900.0).status, 'alert')
        self.assertEqual(judged(900.0, 800.0).status, 'alert')
        self.assertEqual(judged(900.0, None).status, 'unmeasured')
        self.assertTrue(promised_state(judged(900.0, 843.0),
                                       'Increases the effectiveness of Sermon of Dread by 40%.'))
        self.assertFalse(promised_state(judged(900.0, 843.0),
                                        'reducing the attack power of all enemies within 10 yds by 144'))
        with mock.patch('kinds.effectiveness_delta.READ_METRICS', READ_METRICS_BEFORE_ATTACK_POWER), \
                self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), entry)

    def test_an_attack_time_haste_buff_is_judged_as_its_effectiveness_state(self):
        from coverage import STATE, metric_evidence, promised_state
        entry = {**ENTRY, 'label_suffix': 'attack_time', 'metric': 'attack_time_ms', 'fields': {},
                 'before_expected': 2000, 'expected': 1850, 'expected_gain': -150, 'tolerance': 1.0}
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        model = expectation.model
        reads = [step for step in scenario['steps'] if step.get('label') in (model['before_label'],
                                                                              model['after_label'])]
        self.assertEqual([(step['metric'], step['actor']) for step in reads],
                         [('attack_time_ms', 'caster'), ('attack_time_ms', 'caster')])
        self.assertEqual(model['metric'], 'effectiveness_attack_time_ms')
        self.assertEqual(metric_evidence()['effectiveness_attack_time_ms'], STATE)

        def judged(before: float | None, after: float | None):
            values = {}
            if before is not None:
                values[model['before_label']] = before
            if after is not None:
                values[model['after_label']] = after
            return judge_behaviour(replace(base_verdict(expectation), status='unmeasured'), FakeRun(values),
                                   expectation)

        self.assertEqual(judged(2000.0, 1850.0).status, 'ok')
        self.assertEqual(judged(2000.0, 2000.0).status, 'alert')
        self.assertEqual(judged(2000.0, 1700.0).status, 'alert')
        self.assertEqual(judged(2000.0, None).status, 'unmeasured')
        self.assertTrue(promised_state(judged(2000.0, 1850.0), CLAUSE))
        self.assertFalse(promised_state(judged(2000.0, 1850.0), 'Increases attack speed by 10%.'))
        with mock.patch('kinds.effectiveness_delta.READ_METRICS', READ_METRICS_BEFORE_ATTACK_TIME), \
                self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), entry)

    def test_an_armor_buff_is_judged_as_its_effectiveness_state(self):
        from coverage import STATE, metric_evidence, promised_state
        entry = {'spell': 705659, 'name': 'Spellstorm Mastery (Whirlwind Aegis armor)', 'kind': 'effectiveness_delta',
                 'label_suffix': 'aegis_effectiveness', 'quote': 'Increases the effectiveness of your Aegis spells by '
                 '$s1%.', 'trigger_spell': 680594, 'gate_spell': 705659, 'target': 'caster', 'metric': 'armor',
                 'fields': {}, 'before_expected': 560, 'expected': 644, 'expected_gain': 84, 'tolerance': 0,
                 'wait_ms': 500, 'expire_ms': 500}
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        model = expectation.model
        steps = scenario['steps']
        reads = [step for step in steps if step.get('label') in (model['before_label'], model['after_label'])]
        self.assertEqual([(step['metric'], step['actor']) for step in reads],
                         [('armor', 'caster'), ('armor', 'caster')])
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == 680594]
        learn = next(index for index, step in enumerate(steps) if step['action'] == 'learn' and step['spell'] == 705659)
        self.assertEqual(len(casts), 2)
        self.assertLess(casts[0], learn)
        self.assertLess(learn, casts[1])
        self.assertEqual(model['metric'], 'effectiveness_armor')
        self.assertEqual(metric_evidence()['effectiveness_armor'], STATE)

        def judged(before: float, after: float):
            return judge_behaviour(base_verdict(expectation),
                                   FakeRun({model['before_label']: before, model['after_label']: after}), expectation)

        self.assertEqual(judged(1060.0, 1144.0).status, 'ok')
        self.assertEqual(judged(1060.0, 1060.0).status, 'alert')
        self.assertEqual(judged(1060.0, 1228.0).status, 'alert')
        self.assertTrue(promised_state(judged(1060.0, 1144.0),
                                       'Increases the effectiveness of your Aegis spells by 15%.'))
        self.assertFalse(promised_state(judged(1060.0, 1144.0), 'Increases your Armor by 560'))
        with mock.patch('kinds.effectiveness_delta.READ_METRICS', READ_METRICS_BEFORE_ARMOR), \
                self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), entry)

    def test_a_haste_or_spell_crit_read_is_judged_as_its_effectiveness_state(self):
        from coverage import STATE, metric_evidence
        for metric in ('cast_speed_multiplier', 'spell_crit_chance'):
            with self.subTest(metric=metric):
                entry = {**ENTRY, 'label_suffix': metric, 'metric': metric, 'fields': {}}
                scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), entry)
                run.validate(scenario, run.SIMULATED_CLOCK)
                model = expectation.model
                reads = [step for step in scenario['steps'] if step.get('label') in (model['before_label'],
                                                                                      model['after_label'])]
                self.assertEqual([step['metric'] for step in reads], [metric, metric])
                self.assertEqual(metric_evidence()[f'effectiveness_{metric}'], STATE)
                with mock.patch('kinds.effectiveness_delta.READ_METRICS', READ_METRICS_BEFORE_ARMOR), \
                        self.assertRaises(ValueError):
                    behaviour_scenario(load_fixture_class_file(23), entry)

    def test_a_mana_regeneration_read_is_judged_as_its_effectiveness_state(self):
        from coverage import STATE, metric_evidence, promised_state
        entry = {'spell': 705689, 'name': 'Storm Sorcery (Greater Call of the Wind regeneration)',
                 'kind': 'effectiveness_delta', 'label_suffix': 'storm_regen_effectiveness',
                 'quote': 'Increases the effectiveness of Call of the Winds and Call of the Storm by $s1%.',
                 'trigger_spell': 680291, 'gate_spell': 705689, 'target': 'caster', 'metric': 'mana_regen',
                 'fields': {}, 'before_expected': 15.64, 'expected': 16.84, 'tolerance': 0.25,
                 'ally_arm': {'allies': 1}, 'wait_ms': 500, 'expire_ms': 1500}
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        model = expectation.model
        steps = scenario['steps']
        reads = [step for step in steps if step.get('label') in (model['before_label'], model['after_label'])]
        self.assertEqual([(step['metric'], step['actor']) for step in reads],
                         [('mana_regen', 'caster'), ('mana_regen', 'caster')])
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == 680291]
        learn = next(index for index, step in enumerate(steps) if step['action'] == 'learn' and step['spell'] == 705689)
        self.assertEqual(len(casts), 2)
        self.assertLess(casts[0], learn)
        self.assertLess(learn, casts[1])
        self.assertEqual(model['metric'], 'effectiveness_mana_regen')
        self.assertEqual(metric_evidence()['effectiveness_mana_regen'], STATE)

        def judged(before: float, after: float):
            return judge_behaviour(base_verdict(expectation),
                                   FakeRun({model['before_label']: before, model['after_label']: after}), expectation)

        self.assertEqual(judged(15.6374, 16.8373).status, 'ok')
        self.assertEqual(judged(15.6374, 15.6374).status, 'alert')
        self.assertEqual(judged(15.6374, 18.0).status, 'alert')
        self.assertTrue(promised_state(
            judged(15.6374, 16.8373), 'Increases the effectiveness of Call of the Winds and Call of the Storm by 20%.'))
        self.assertFalse(promised_state(judged(15.6374, 16.8373), 'restoring 33 mana every 5 seconds'))
        with mock.patch('kinds.effectiveness_delta.READ_METRICS', READ_METRICS_BEFORE_REGENERATION), \
                self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), entry)

    def test_an_entry_without_a_modifier_or_without_the_control_cast_is_refused(self):
        for changes in ({'gate_spell': None}, {'cast_in_before': False}, {'metric': 'aura'},
                        {'gate_timing': 'start'}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.built(**changes)
