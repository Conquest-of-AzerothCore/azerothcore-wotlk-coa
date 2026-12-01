import unittest

from behaviours import BEHAVIOUR_METRIC_DELTA, LEARNED_CONTRAST, behaviour_scenario
from compare import Verdict, judge_behaviour
from coverage import (BEHAVIOUR, DATA, EVENT, METRIC_EVIDENCE, STATE, STATE_PROMISES, clause_coverage,
                      metric_evidence, state_promises)
from kinds.spirit_stable import (OPCODE_BUY_STABLE_SLOT, OPCODE_STABLE_PET, OPCODE_STABLE_SWAP_PET,
                                 STABLE_ERR_STABLE, STABLE_SUCCESS_UNSTABLE, spirit_stable_spec)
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

SPIRIT_STABLE = 573310
TALENT = 573365
ENTRY = {
    'spell': SPIRIT_STABLE, 'name': 'Spirit Stable', 'kind': 'spirit_stable',
    'variant': 'spirit_stable', 'label_suffix': 'spirit_stable',
    'quote': 'Call forth a stabled animal spirit to replace your current one.',
    'check_expiry': True,
}
TALENT_ENTRY = {
    'spell': TALENT, 'name': 'Spirit Stable (from talent)', 'kind': 'spirit_stable',
    'variant': 'spirit_stable', 'label_suffix': 'spirit_stable',
    'quote': 'Call forth a stabled animal spirit to replace your current one.',
    'quote_spell': SPIRIT_STABLE, 'active_spell': SPIRIT_STABLE,
    'check_expiry': True,
}


def seeded_values(model: dict, drop=(), **overrides) -> dict:
    reads = model['reads']
    values = {
        reads['pre_pet_entry']: float(model['second_entry']),
        reads['pre_stabled_count']: 1.0,
        reads['pre_aura']: 0.0,
        reads['control_result']: float(STABLE_ERR_STABLE),
        reads['control_pet_entry']: float(model['second_entry']),
        reads['control_stabled_count']: 1.0,
        reads['cast_failure']: 0.0,
        reads['active_aura']: 1.0,
        reads['swap_result']: float(STABLE_SUCCESS_UNSTABLE),
        reads['swapped_pet_entry']: float(model['first_entry']),
        reads['swapped_stabled_count']: 1.0,
    }
    if 'remaining_ms' in reads:
        values[reads['remaining_ms']] = float(model['duration_ms'] - model.get('cast_margin_ms', 300))
    if model['check_expiry']:
        values[reads['expired_aura']] = 0.0
        values[reads['expired_result']] = float(STABLE_ERR_STABLE)
        values[reads['expired_pet_entry']] = float(model['first_entry'])
    for key, val in overrides.items():
        values[reads[key]] = val
    for key in drop:
        values.pop(reads[key], None)
    return values


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SpiritStableTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.scenario, [cls.expectation] = behaviour_scenario(PRIMALIST_FIXTURE, ENTRY)

    def judged(self, drop=(), **overrides):
        return judge_behaviour(base_verdict(self.expectation),
                               FakeRun(seeded_values(self.expectation.model, drop, **overrides)), self.expectation)

    def test_scenario_validates_with_tames_stable_packets_control_treatment_and_expiry(self):
        run.validate(self.scenario)
        self.assertEqual(self.expectation.label, '573310 behaviour_metric_delta spirit_stable')
        self.assertEqual(self.expectation.model['metric'], 'stable_result')
        self.assertEqual(self.expectation.model['duration_ms'], 10000)
        self.assertEqual(self.expectation.model['duration_tolerance_ms'], 900)
        self.assertEqual([creature['id'] for creature in self.scenario['creatures']],
                         ['first_beast', 'second_beast', 'stable_master'])
        packets = [(step['opcode'], step['fields']) for step in self.scenario['steps']
                   if step['action'] == 'client_packet']
        self.assertEqual(packets, [
            (OPCODE_BUY_STABLE_SLOT, [{'actor_guid': 'stable_master'}]),
            (OPCODE_STABLE_PET, [{'actor_guid': 'stable_master'}]),
            (OPCODE_STABLE_SWAP_PET, [{'actor_guid': CASTER}, {'stabled_pet': 0}]),
            (OPCODE_STABLE_SWAP_PET, [{'actor_guid': CASTER}, {'stabled_pet': 0}]),
            (OPCODE_STABLE_SWAP_PET, [{'actor_guid': CASTER}, {'stabled_pet': 0}]),
        ])
        rows_assert = [step for step in self.scenario['steps']
                       if step['action'] == 'assert' and step.get('metric') == 'pet_rows']
        self.assertEqual(len(rows_assert), 1)
        self.assertEqual((rows_assert[0]['slot'], rows_assert[0]['equals']), (1, 1))

    def test_talent_wrapper_with_embedded_quote_spell_and_active_spell_validates(self):
        scenario, [expectation] = behaviour_scenario(PRIMALIST_FIXTURE, TALENT_ENTRY)
        run.validate(scenario)
        self.assertEqual(expectation.label, '573365 behaviour_metric_delta spirit_stable')
        self.assertEqual(expectation.model['active_spell'], SPIRIT_STABLE)
        learns = [step['spell'] for step in scenario['steps'] if step['action'] == 'learn']
        self.assertIn(TALENT, learns)
        self.assertIn(SPIRIT_STABLE, learns)
        self.assertEqual(judge_behaviour(base_verdict(expectation),
                                         FakeRun(seeded_values(expectation.model)), expectation).status, 'ok')

    def test_complete_spirit_stable_passes(self):
        self.assertEqual(self.judged().status, 'ok')

    def test_mutants_alert_at_every_stage(self):
        for case, overrides in (
            ('control_swap_succeeded', {'control_result': 9.0}),
            ('control_changed_pet', {'control_pet_entry': 1188.0}),
            ('control_lost_stabled', {'control_stabled_count': 0.0}),
            ('cast_failed', {'cast_failure': 1.0}),
            ('aura_missing', {'active_aura': 0.0}),
            ('minus_10_pct_duration', {'remaining_ms': 9000.0}),
            ('below_low_bound', {'remaining_ms': 9099.0}),
            ('plus_10_pct_duration', {'remaining_ms': 11000.0}),
            ('above_high_bound', {'remaining_ms': 9901.0}),
            ('swap_refused', {'swap_result': 6.0}),
            ('swap_kept_second_pet', {'swapped_pet_entry': 299.0}),
            ('swap_emptied_stable', {'swapped_stabled_count': 0.0}),
            ('aura_did_not_expire', {'expired_aura': 1.0}),
            ('swap_still_allowed_after_expiry', {'expired_result': 9.0, 'expired_pet_entry': 299.0}),
        ):
            with self.subTest(case=case):
                self.assertEqual(self.judged(**overrides).status, 'alert')

    def test_dirty_baseline_or_missing_measurement_is_unmeasured(self):
        for bad in (
            {'pre_pet_entry': 1188.0},
            {'pre_stabled_count': 0.0},
            {'pre_aura': 1.0},
        ):
            with self.subTest(bad=bad):
                self.assertEqual(self.judged(**bad).status, 'unmeasured')
        for missing in ('pre_pet_entry', 'control_result', 'remaining_ms', 'swap_result', 'expired_result'):
            with self.subTest(missing=missing):
                self.assertEqual(self.judged(drop=(missing,)).status, 'unmeasured')

    def test_no_expiry_and_no_duration_mode_validates_and_passes(self):
        entry = {**ENTRY, 'check_expiry': False, 'duration_ms': None}
        scenario, [expectation] = behaviour_scenario(PRIMALIST_FIXTURE, entry)
        run.validate(scenario)
        self.assertNotIn('remaining_ms', expectation.model['reads'])
        self.assertNotIn('expired_aura', expectation.model['reads'])
        self.assertEqual(judge_behaviour(base_verdict(expectation),
                                         FakeRun(seeded_values(expectation.model)), expectation).status, 'ok')

    def test_evidence_rows_and_clause_coverage_negative_controls(self):
        self.assertNotIn('stable_result', METRIC_EVIDENCE)
        self.assertNotIn('stabled_pet_count', METRIC_EVIDENCE)
        self.assertNotIn('stabled_pet_count', STATE_PROMISES)
        self.assertEqual(metric_evidence()['stable_result'], EVENT)
        self.assertEqual(metric_evidence()['stabled_pet_count'], STATE)
        self.assertIn('stabled_pet_count', state_promises())
        build = 'c' * 64
        label = '573310 behaviour_metric_delta spirit_stable'
        ok = Verdict(label, 'ok', 1.0, 1.0, 1.0, 1.0, '', 's', SPIRIT_STABLE, SPIRIT_STABLE,
                     BEHAVIOUR_METRIC_DELTA, build=build, detail={'metric': 'stable_result'})
        clauses = [{'spell': SPIRIT_STABLE, 'clause': ENTRY['quote'], 'kind': 'claim', 'labels': [label]}]
        self.assertEqual(clause_coverage(clauses, [ok], build).evidence[0][1], BEHAVIOUR)
        state_ok = Verdict('573310 behaviour_metric_delta cnt', 'ok', 1.0, 1.0, 1.0, 1.0, '', 's',
                           SPIRIT_STABLE, SPIRIT_STABLE, BEHAVIOUR_METRIC_DELTA, build=build,
                           detail={'metric': 'stabled_pet_count', 'contrast': LEARNED_CONTRAST})
        stable_clause = [{'spell': SPIRIT_STABLE, 'clause': 'Call forth a stabled animal spirit.',
                          'kind': 'claim', 'labels': ['573310 behaviour_metric_delta cnt']}]
        self.assertEqual(clause_coverage(stable_clause, [state_ok], build).evidence[0][1], BEHAVIOUR)
        for unrelated in ('Increases Armor by 10%.', 'Summons a pet wolf.', 'Lasts 10 sec.'):
            clause = [{'spell': SPIRIT_STABLE, 'clause': unrelated, 'kind': 'claim',
                       'labels': ['573310 behaviour_metric_delta cnt']}]
            self.assertEqual(clause_coverage(clause, [state_ok], build).evidence[0][1], DATA)

    def test_invalid_spec_fields_are_refused(self):
        for bad in (
            {'unknown': 1},
            {'first_entry': 299, 'second_entry': 299},
            {'first_level': 0},
            {'second_level': 81},
            {'distance': 0},
            {'slot_copper': 100},
            {'duration_ms': 10000, 'duration_tolerance_ms': 1000},
            {'duration_ms': None, 'check_expiry': True},
            {'check_expiry': 'yes'},
            {'label_suffix': ''},
            {'label_suffix': ' spirit'},
        ):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                spirit_stable_spec({**ENTRY, **bad})
        for bad_scenario in (
            {'quote_spell': 800146},
            {'active_spell': TALENT},
            {'duration_tolerance_ms': 1000},
            {'cast_wait_ms': 800, 'duration_tolerance_ms': 900},
        ):
            with self.subTest(bad_scenario=bad_scenario), self.assertRaises(ValueError):
                behaviour_scenario(PRIMALIST_FIXTURE, {**ENTRY, **bad_scenario})


if __name__ == '__main__':
    unittest.main()
