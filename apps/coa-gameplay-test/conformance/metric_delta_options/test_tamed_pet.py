import unittest

from behaviours import BEHAVIOUR_METRIC_DELTA, LEARNED_CONTRAST, behaviour_scenario
from compare import Verdict, judge_behaviour
from coverage import (BEHAVIOUR, DATA, EVENT, METRIC_EVIDENCE, READBACK, STATE, STATE_PROMISES, clause_coverage,
                      metric_evidence, state_promises)
from metric_delta_options import tamed_pet
from profile import CASTER, DBC_DIR
import run
from test_behaviours import FakeRun, base_verdict

PRIMALIST_FIXTURE = {
    'class_id': 31, 'name': 'Primalist', 'race': 1, 'level': 60,
    'weapon': {'item': 2533, 'slot': 15, 'subclass': 5, 'min_damage': 84.53, 'max_damage': 119.41,
               'speed_ms': 3300, 'inventory_type': 17, 'normalized_speed': 3.3, 'skill_line': 160},
    'skill_lines': [110, 112, 114, 160, 496],
    'ratings': {'spell_hit_rating': 10000, 'melee_hit_rating': 10000, 'expertise_rating': 10000},
    'reference_stats': {'attack_power': 126.0, 'ranged_attack_power': 47.0,
                        'spell_power 1': 0.0, 'spell_power 2': 0.0, 'spell_power 3': 0.0,
                        'spell_power 4': 0.0, 'spell_power 5': 0.0, 'spell_power 6': 0.0,
                        'stat 0': 73.0, 'stat 1': 57.0, 'stat 2': 75.0, 'stat 3': 100.0, 'stat 4': 108.0,
                        'skill 110': 300.0, 'skill 112': 300.0, 'skill 114': 300.0, 'skill 160': 300.0,
                        'skill 496': 300.0},
}


def bestial_wrath_entry(**changes) -> dict:
    return {
        'spell': 803347, 'name': 'Bestial Wrath (owner crit restores pet Focus)', 'kind': 'metric_delta',
        'label_suffix': 'owner_crit_focus',
        'quote': 'When you critically strike, your pet restores $803348s1 Focus.',
        'expected': 10, 'before_expected': 0, 'trigger_spell': 706342, 'target': 'dummy',
        'measure_actor': 'caster', 'metric': 'spell_energize_total',
        'fields': {'spell': 803348, 'target': 'caster', 'target_pet': True, 'power': 2},
        'force_crit': 'melee', 'cast_power': 1000, 'wait_ms': 1000, 'expire_ms': 2000,
        'tamed_pet': {'pet_power': [2, 0], 'pet_auras': [[82888, 1]]},
        **changes,
    }


def dismiss_entry(**changes) -> dict:
    return {
        'spell': 574302, 'name': 'Call Animal Spirit', 'kind': 'metric_delta', 'label_suffix': 'call',
        'quote': 'Summon your animal spirit to you.', 'expected': 1188, 'before_expected': 0,
        'trigger_spell': 574302, 'target': 'caster', 'measure_actor': 'caster', 'metric': 'pet_entry',
        'fields': {}, 'gate_timing': 'start', 'trigger_only_after': True, 'wait_ms': 2000, 'expire_ms': 500,
        'tamed_pet': {'initial_state': 'dismissed'},
        **changes,
    }


def recall_entry(**changes) -> dict:
    return {
        'spell': 500860, 'name': 'Recall Animal Spirit', 'kind': 'metric_delta', 'label_suffix': 'revive',
        'quote': 'Revives your animal spirit pet, recalling them back to this world.',
        'expected': 1, 'before_expected': 0, 'after_at_least': 1, 'trigger_spell': 500860, 'target': 'caster',
        'measure_actor': 'caster', 'metric': 'pet_health', 'fields': {}, 'gate_timing': 'start',
        'trigger_only_after': True, 'wait_ms': 9000, 'expire_ms': 500,
        'tamed_pet': {'initial_state': 'dead'},
        **changes,
    }


def mend_entry(**changes) -> dict:
    return {
        'spell': 570335, 'name': 'Mend Animal Spirit', 'kind': 'metric_delta', 'label_suffix': 'heal_pet',
        'quote': 'Heal your pet for $o1 health over $d.', 'expected': 1, 'before_expected': 0,
        'after_at_least': 1, 'trigger_spell': 570335, 'target': 'caster', 'measure_actor': 'caster',
        'metric': 'spell_heal_total', 'fields': {'spell': 570335, 'target': 'caster', 'target_pet': True},
        'gate_timing': 'start', 'trigger_only_after': True, 'wait_ms': 4000, 'expire_ms': 500,
        'tamed_pet': {'pet_health': [100, 10000], 'target_pet': True},
        **changes,
    }


def swing_entry(**changes) -> dict:
    return {
        'spell': 803347, 'name': 'Bestial Wrath (auto swings)', 'kind': 'metric_delta',
        'label_suffix': 'pet_swings',
        'quote': 'When you critically strike, your pet restores $803348s1 Focus.',
        'expected': 10, 'before_expected': 0, 'trigger_spell': 706342, 'attack_swings': 2, 'target': 'dummy',
        'measure_actor': 'caster', 'metric': 'pet_melee_swings', 'fields': {}, 'wait_ms': 500, 'expire_ms': 2000,
        'tamed_pet': {'pet_attack_ms': 1500, 'pet_stance': 1, 'pet_power': [2, 0], 'pet_health': [500, 5000],
                      'pet_auras': [[82888, 1]], 'after_pet_auras': [[82888, 2, 'caster']]},
        **changes,
    }


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class TamedPetTests(unittest.TestCase):
    def test_tamed_pet_scenario_validates_with_tame_steps_and_pet_fixtures(self):
        scenario, [expectation] = behaviour_scenario(PRIMALIST_FIXTURE, bestial_wrath_entry())
        run.validate(scenario, run.SIMULATED_CLOCK)
        creatures = {creature['id']: creature for creature in scenario['creatures']}
        self.assertEqual(set(creatures), {'dummy', 'spirit'})
        self.assertEqual((creatures['spirit']['entry'], creatures['spirit']['level']), (1188, 19))
        steps = scenario['steps']
        specs = [step for step in steps if step['action'] == 'specialization']
        self.assertEqual(specs, [{'action': 'specialization', 'actor': CASTER, 'id': 59}])
        tame_cast = next(index for index, step in enumerate(steps)
                         if step['action'] == 'cast' and step['spell'] == 574301)
        self.assertEqual(steps[tame_cast]['target'], 'spirit')
        self.assertEqual(steps[tame_cast + 1]['metric'], 'pet_entry')
        self.assertEqual(steps[tame_cast + 1]['equals'], 1188)
        self.assertEqual(steps[tame_cast + 1]['within_ms'], 24000)
        pet_powers = [step for step in steps if step['action'] == 'set_power' and step.get('pet')]
        self.assertEqual(len(pet_powers), 2)
        self.assertTrue(all(step['power'] == 2 and step['value'] == 0 for step in pet_powers))
        pet_auras = [step for step in steps if step['action'] == 'set_aura' and step.get('pet')]
        self.assertEqual(len(pet_auras), 2)
        self.assertEqual(pet_auras[0]['spell'], 82888)
        reads = [step for step in steps if step.get('metric') == 'spell_energize_total']
        self.assertTrue(all(step.get('target_pet') is True for step in reads))
        self.assertEqual(expectation.model['tamed_pet']['entry'], 1188)

    def test_pass_alert_and_unmeasured_on_pet_precondition_mutant(self):
        _, [expectation] = behaviour_scenario(PRIMALIST_FIXTURE, bestial_wrath_entry())
        model = expectation.model
        good = {model['tamed_pet']['ready_label']: 1188.0, model['before_label']: 0.0, model['after_label']: 10.0}
        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(good), expectation).status, 'ok')
        mutant = {**good, model['after_label']: 0.0}
        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(mutant), expectation).status, 'alert')
        untamed = {**good, model['tamed_pet']['ready_label']: 0.0}
        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(untamed), expectation).status, 'unmeasured')
        missing = {model['before_label']: 0.0, model['after_label']: 10.0}
        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(missing), expectation).status, 'unmeasured')

    def test_dismissed_and_dead_initial_states_validate_and_guard_preconditions(self):
        dismissed_scenario, [dismissed_exp] = behaviour_scenario(PRIMALIST_FIXTURE, dismiss_entry())
        run.validate(dismissed_scenario, run.SIMULATED_CLOCK)
        dismiss_casts = [step for step in dismissed_scenario['steps']
                         if step['action'] == 'cast' and step['spell'] == 574303]
        self.assertEqual(len(dismiss_casts), 1)
        d_model = dismissed_exp.model
        d_ok = {d_model['tamed_pet']['ready_label']: 1188.0, d_model['tamed_pet']['state_label']: 0.0,
                d_model['before_label']: 0.0, d_model['after_label']: 1188.0}
        self.assertEqual(judge_behaviour(base_verdict(dismissed_exp), FakeRun(d_ok), dismissed_exp).status, 'ok')
        d_bad = {**d_ok, d_model['tamed_pet']['state_label']: 1188.0}
        self.assertEqual(judge_behaviour(base_verdict(dismissed_exp), FakeRun(d_bad), dismissed_exp).status,
                         'unmeasured')
        d_mutant = {**d_ok, d_model['after_label']: 0.0}
        self.assertEqual(judge_behaviour(base_verdict(dismissed_exp), FakeRun(d_mutant), dismissed_exp).status, 'alert')

        dead_scenario, [dead_exp] = behaviour_scenario(PRIMALIST_FIXTURE, recall_entry())
        run.validate(dead_scenario, run.SIMULATED_CLOCK)
        die_steps = [step for step in dead_scenario['steps'] if step['action'] == 'die']
        self.assertEqual(die_steps, [{'action': 'die', 'actor': CASTER, 'pet': True}])
        r_model = dead_exp.model
        r_ok = {r_model['tamed_pet']['ready_label']: 1188.0, r_model['tamed_pet']['state_label']: 0.0,
                r_model['before_label']: 0.0, r_model['after_label']: 4200.0}
        self.assertEqual(judge_behaviour(base_verdict(dead_exp), FakeRun(r_ok), dead_exp).status, 'ok')
        r_alive = {**r_ok, r_model['tamed_pet']['state_label']: 1500.0}
        self.assertEqual(judge_behaviour(base_verdict(dead_exp), FakeRun(r_alive), dead_exp).status, 'unmeasured')
        r_mutant = {**r_ok, r_model['after_label']: 0.0}
        self.assertEqual(judge_behaviour(base_verdict(dead_exp), FakeRun(r_mutant), dead_exp).status, 'alert')

    def test_target_pet_pet_health_pet_attack_stance_and_pet_casts_validate(self):
        mend_scenario, _ = behaviour_scenario(PRIMALIST_FIXTURE, mend_entry())
        run.validate(mend_scenario, run.SIMULATED_CLOCK)
        mend_casts = [step for step in mend_scenario['steps']
                      if step['action'] == 'cast' and step['spell'] == 570335]
        self.assertEqual(len(mend_casts), 1)
        self.assertTrue(mend_casts[0]['target_pet'])
        self.assertNotIn('target', mend_casts[0])
        pet_healths = [step for step in mend_scenario['steps'] if step['action'] == 'set_health' and step.get('pet')]
        self.assertEqual(len(pet_healths), 2)

        attack_entry = bestial_wrath_entry(
            tamed_pet={'pet_attack_ms': 1500, 'pet_stance': 1, 'pet_autocast': [[504669, False]],
                       'after_pet_auras': [[82888, 1, 'caster']], 'unlearn_after_tame': [92148],
                       'pet_casts': [{'spell': 504669, 'delay_ms': 200, 'target': 'dummy', 'in_before': True}]})
        attack_scenario, _ = behaviour_scenario(PRIMALIST_FIXTURE, attack_entry)
        run.validate(attack_scenario, run.SIMULATED_CLOCK)
        steps = attack_scenario['steps']
        self.assertEqual(sum(1 for step in steps if step['action'] == 'attack' and step.get('pet')), 2)
        stances = [step['stance'] for step in steps if step['action'] == 'pet_stance']
        self.assertEqual(stances, [1, 1, 0, 1, 0])
        self.assertEqual(sum(1 for step in steps if step['action'] == 'cast_charm' and step.get('pet')), 2)
        self.assertEqual(sum(1 for step in steps if step['action'] == 'unlearn' and step['spell'] == 92148), 1)
        self.assertEqual(sum(1 for step in steps if step['action'] == 'set_aura' and step.get('pet')
                             and step.get('caster') == CASTER), 1)

    def test_attack_swings_keeps_pet_phase_fixtures_and_restores_stance(self):
        scenario, _ = behaviour_scenario(PRIMALIST_FIXTURE, swing_entry())
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        self.assertEqual(sum(1 for step in steps if step['action'] == 'set_aura' and step.get('pet')), 3)
        self.assertEqual(sum(1 for step in steps if step['action'] == 'set_power' and step.get('pet')), 2)
        self.assertEqual(sum(1 for step in steps if step['action'] == 'set_health' and step.get('pet')), 2)
        self.assertEqual(sum(1 for step in steps if step['action'] == 'attack' and step.get('pet')), 2)
        stances = [step['stance'] for step in steps if step['action'] == 'pet_stance']
        self.assertEqual(stances, [1, 1, 0, 1, 0])

    def test_uncast_before_accepts_explicit_pet_attack_in_before_false(self):
        entry = bestial_wrath_entry(cast_in_before=False, tamed_pet={'pet_attack_ms': 1500,
                                                                     'pet_attack_in_before': False})
        scenario, _ = behaviour_scenario(PRIMALIST_FIXTURE, entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        self.assertEqual(sum(1 for step in scenario['steps'] if step['action'] == 'attack' and step.get('pet')), 1)

    def test_pet_metrics_have_evidence_rows_and_do_not_override_base_tables(self):
        for metric in ('pet_entry', 'pet_health'):
            with self.subTest(base_metric=metric):
                self.assertEqual(METRIC_EVIDENCE[metric], STATE)
                self.assertIn(metric, STATE_PROMISES)
                self.assertNotIn(metric, tamed_pet.METRIC_EVIDENCE)
                self.assertNotIn(metric, tamed_pet.STATE_PROMISES)
        expected_classes = {
            'pet_aura_stacks': EVENT, 'pet_melee_swings': EVENT, 'pet_melee_damage': EVENT,
            'pet_aura_amount': READBACK, 'pet_aura_duration_ms': READBACK,
            'pet_power': STATE, 'pet_max_power': STATE, 'pet_max_health': STATE,
            'pet_attack_power': STATE, 'pet_attack_time_ms': STATE, 'pet_run_speed_rate': STATE,
            'pet_free_talent_points': STATE, 'pet_distance': STATE, 'pet_stat': STATE,
        }
        merged_evidence = metric_evidence()
        merged_promises = state_promises()
        for metric, kind in expected_classes.items():
            with self.subTest(metric=metric):
                self.assertNotIn(metric, METRIC_EVIDENCE)
                self.assertEqual(merged_evidence[metric], kind)
                if kind == STATE:
                    self.assertNotIn(metric, STATE_PROMISES)
                    self.assertIn(metric, merged_promises)
        build = 'c' * 64
        for metric, label, good_clause, bad_clause in (
            ('pet_run_speed_rate', '806549 behaviour_metric_delta pet_speed',
             'and attack speed and movement speed by $s3%.', 'increasing damage dealt by $s1%,'),
            ('pet_power', '803347 behaviour_metric_delta pet_focus',
             'Your pet restores $803348s1 Focus.', 'Increases pet attack power by 20%.'),
            ('pet_max_power', '803347 behaviour_metric_delta pet_max_focus',
             'Increases pet maximum Focus by 20.', 'Increases pet attack power by 20%.'),
            ('pet_free_talent_points', '574301 behaviour_metric_delta pet_talents',
             'Grants 1 additional talent point.', 'You may now tame beasts in Azeroth.'),
            ('pet_entry', '92148 behaviour_metric_delta tame_beast',
             'You may now tame beasts in Azeroth to aid you as a companion.', 'Grants 1 additional talent point.'),
        ):
            verdict = Verdict(label, 'ok', 1.0, 1.0, 1.0, 1.0, '', 's', 806549, 806549,
                              BEHAVIOUR_METRIC_DELTA, build=build,
                              detail={'metric': metric, 'contrast': LEARNED_CONTRAST})
            with self.subTest(metric=metric):
                good = [{'spell': 806549, 'clause': good_clause, 'kind': 'claim', 'labels': [label]}]
                bad = [{'spell': 806549, 'clause': bad_clause, 'kind': 'claim', 'labels': [label]}]
                self.assertEqual(clause_coverage(good, [verdict], build).evidence[0][1], BEHAVIOUR)
                self.assertEqual(clause_coverage(bad, [verdict], build).evidence[0][1], DATA)

    def test_refused_inputs(self):
        for bad in (
            {'tamed_pet': 'yes'},
            {'tamed_pet': {'unknown': 1}},
            {'tamed_pet': {'entry': 0}},
            {'tamed_pet': {'level': 81}},
            {'tamed_pet': {'distance': 0}},
            {'tamed_pet': {'initial_state': 'sleeping'}},
            {'tamed_pet': {'dismiss_spell': 574303}},
            {'tamed_pet': {'initial_state': 'dismissed', 'pet_power': [2, 0]}},
            {'tamed_pet': {'pet_power': [7, 0]}},
            {'tamed_pet': {'pet_health': [500, 100]}},
            {'tamed_pet': {'pet_auras': [[82888, 1, 'dummy']]}},
            {'tamed_pet': {'pet_attack_in_before': False}},
            {'tamed_pet': {'pet_attack_ms': 1000}, 'target': 'caster', 'fields': {}},
            {'tamed_pet': {'pet_attack_ms': 1000}, 'cast_in_before': False},
            {'tamed_pet': {'pet_attack_ms': 1000}, 'gate_timing': 'start', 'trigger_only_after': True},
            {'tamed_pet': {'pet_attack_ms': 1000}, 'setup_only_after': True, 'trigger_item': 17021,
             'setup_casts': [574301]},
            {'tamed_pet': {'pet_casts': [{'spell': 504669, 'delay_ms': 200, 'in_before': True}]},
             'setup_only_after': True, 'trigger_item': 17021, 'setup_casts': [574301]},
            {'tamed_pet': {'target_pet': True}},
            {'tamed_pet': {'specialization': 59}, 'specialization': 59},
            {'tamed_pet': {'specialization': None}, 'specialization': 59},
        ):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                behaviour_scenario(PRIMALIST_FIXTURE, bestial_wrath_entry(**bad))
        with self.assertRaises(ValueError):
            tamed_pet.parse({'pet_autocast': [[504669, True], [504669, False]]})


if __name__ == '__main__':
    unittest.main()
