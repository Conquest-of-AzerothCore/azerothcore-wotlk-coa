import unittest

from behaviours import BEHAVIOUR_METRIC_DELTA, LEARNED_CONTRAST, behaviour_scenario
from compare import Verdict, judge_behaviour
from coverage import (BEHAVIOUR, DATA, EVENT, METRIC_EVIDENCE, STATE, STATE_PROMISES, clause_coverage,
                      metric_evidence, state_promises)
from kinds.portal_teleport import DEFAULT_LOCATION, portal_teleport_spec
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

DREAM_BOUGH = 809935
ENTRY = {
    'spell': DREAM_BOUGH, 'name': 'Dreamway: Dream Bough', 'kind': 'portal_teleport',
    'variant': 'portal_teleport', 'label_suffix': 'portal_teleport',
    'quote': 'Creates a Dreamway to Dream Bough in Feralas, allowing party and raid members to teleport there.',
    'portal_entry': 376296,
    'destination': {'map': 1, 'x': -2944.13, 'y': 1891.22},
    'check_expiry': True,
}


def seeded_values(model: dict, drop=(), **overrides) -> dict:
    reads = model['reads']
    start = model['location']
    dest = model['destination']
    values = {
        reads['pre_nearby_go']: 0.0, reads['pre_owned_go']: 0.0,
        reads['pre_caster_map']: float(start['map']),
        reads['pre_member_map']: float(start['map']),
        reads['pre_member_x']: float(start['x']), reads['pre_member_y']: float(start['y']),
        reads['cast_failure']: 0.0, reads['nearby_go']: 1.0, reads['owned_go']: 1.0,
        reads['member_map']: float(dest['map']),
        reads['member_x']: float(dest['x']), reads['member_y']: float(dest['y']),
        reads['caster_map']: float(start['map']),
    }
    if 'remaining_ms' in reads:
        values[reads['remaining_ms']] = 59000.0
    if model['party_only']:
        values.update({
            reads['pre_outsider_map']: float(start['map']),
            reads['pre_outsider_x']: float(start['x']), reads['pre_outsider_y']: float(start['y']),
            reads['outsider_map']: float(start['map']),
            reads['outsider_x']: float(start['x']), reads['outsider_y']: float(start['y']),
        })
    if model['check_expiry']:
        values[reads['expired_owned_go']] = 0.0
        values[reads['expired_nearby_go']] = 0.0
    for key, val in overrides.items():
        values[reads[key]] = val
    for key in drop:
        values.pop(reads[key], None)
    return values


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class PortalTeleportTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.scenario, [cls.expectation] = behaviour_scenario(PRIMALIST_FIXTURE, ENTRY)

    def judged(self, drop=(), **overrides):
        return judge_behaviour(base_verdict(self.expectation),
                               FakeRun(seeded_values(self.expectation.model, drop, **overrides)), self.expectation)

    def test_scenario_validates_with_reagent_party_control_and_expiry(self):
        run.validate(self.scenario)
        self.assertEqual(self.expectation.label, '809935 behaviour_metric_delta portal_teleport')
        self.assertEqual(self.expectation.model['metric'], 'nearby_gameobject_count')
        self.assertEqual(self.expectation.model['duration_ms'], 60000)
        self.assertEqual([player['id'] for player in self.scenario['players']], [CASTER, 'member', 'outsider'])
        reagents = [step for step in self.scenario['steps']
                    if step['action'] == 'add_item' and step['item'] == 17021]
        self.assertEqual(len(reagents), 1)
        uses = [(step['actor'], step['entry'], step['owner']) for step in self.scenario['steps']
                if step['action'] == 'use_nearby_gameobject']
        self.assertEqual(uses, [('outsider', 376296, CASTER), ('member', 376296, CASTER)])

    def test_complete_portal_teleport_passes(self):
        self.assertEqual(self.judged().status, 'ok')

    def test_mutants_alert_at_every_stage(self):
        for case, drop, overrides in (
            ('cast_failed', ('remaining_ms', 'outsider_map', 'member_map', 'expired_owned_go'),
             {'cast_failure': 1.0, 'nearby_go': 0.0, 'owned_go': 0.0}),
            ('no_portal_object', ('remaining_ms', 'outsider_map', 'member_map', 'expired_owned_go'),
             {'nearby_go': 0.0, 'owned_go': 0.0}),
            ('short_duration', (), {'remaining_ms': 10000.0}),
            ('outsider_teleported_map', (), {'outsider_map': 1.0}),
            ('outsider_teleported_pos', (), {'outsider_x': DEFAULT_LOCATION['x'] + 200.0}),
            ('member_stayed_at_start', (), {'member_map': 0.0, 'member_x': DEFAULT_LOCATION['x'],
                                            'member_y': DEFAULT_LOCATION['y']}),
            ('member_wrong_coords', (), {'member_x': -2900.0}),
            ('caster_moved', (), {'caster_map': 1.0}),
            ('portal_did_not_expire', (), {'expired_owned_go': 1.0}),
        ):
            with self.subTest(case=case):
                self.assertEqual(self.judged(drop=drop, **overrides).status, 'alert')

    def test_dirty_baseline_or_missing_measurement_is_unmeasured(self):
        self.assertEqual(self.judged(pre_nearby_go=1.0).status, 'unmeasured')
        self.assertEqual(self.judged(pre_member_map=1.0).status, 'unmeasured')
        self.assertEqual(self.judged(pre_outsider_x=DEFAULT_LOCATION['x'] + 50.0).status, 'unmeasured')
        self.assertEqual(self.judged(drop=('member_map',)).status, 'unmeasured')
        self.assertEqual(self.judged(drop=('expired_owned_go',)).status, 'unmeasured')
        self.assertEqual(judge_behaviour(base_verdict(self.expectation), FakeRun({}), self.expectation).status,
                         'unmeasured')

    def test_open_portal_without_outsider_or_expiry_validates_and_passes(self):
        open_entry = {**ENTRY, 'party_only': False, 'check_expiry': False, 'duration_ms': None}
        scenario, [expectation] = behaviour_scenario(PRIMALIST_FIXTURE, open_entry)
        run.validate(scenario)
        self.assertEqual([player['id'] for player in scenario['players']], [CASTER, 'member'])
        self.assertNotIn('remaining_ms', expectation.model['reads'])
        self.assertEqual(judge_behaviour(base_verdict(expectation),
                                         FakeRun(seeded_values(expectation.model)), expectation).status, 'ok')

    def test_evidence_rows_classify_portal_metrics_and_do_not_override_base_tables(self):
        self.assertNotIn('nearby_gameobject_count', METRIC_EVIDENCE)
        self.assertNotIn('map_id', METRIC_EVIDENCE)
        self.assertNotIn('position_y', METRIC_EVIDENCE)
        self.assertNotIn('map_id', STATE_PROMISES)
        self.assertNotIn('position_y', STATE_PROMISES)
        self.assertEqual(metric_evidence()['nearby_gameobject_count'], EVENT)
        self.assertEqual(metric_evidence()['map_id'], STATE)
        self.assertEqual(metric_evidence()['position_y'], STATE)
        self.assertIn('map_id', state_promises())
        self.assertIn('position_y', state_promises())
        build = 'c' * 64
        label = '809935 behaviour_metric_delta portal_teleport'
        ok = Verdict(label, 'ok', 1.0, 1.0, 1.0, 1.0, '', 's', DREAM_BOUGH, DREAM_BOUGH,
                     BEHAVIOUR_METRIC_DELTA, build=build, detail={'metric': 'nearby_gameobject_count'})
        clauses = [{'spell': DREAM_BOUGH, 'clause': ENTRY['quote'], 'kind': 'claim', 'labels': [label]}]
        self.assertEqual(clause_coverage(clauses, [ok], build).evidence[0][1], BEHAVIOUR)
        map_ok = Verdict('804743 behaviour_metric_delta dest', 'ok', 1.0, 1.0, 1.0, 1.0, '', 's', 804743, 804743,
                         BEHAVIOUR_METRIC_DELTA, build=build,
                         detail={'metric': 'map_id', 'contrast': LEARNED_CONTRAST})
        tp_clause = [{'spell': 804743, 'clause': 'Teleports you to Dream Bough.', 'kind': 'claim',
                      'labels': ['804743 behaviour_metric_delta dest']}]
        self.assertEqual(clause_coverage(tp_clause, [map_ok], build).evidence[0][1], BEHAVIOUR)
        non_tp = [{'spell': 804743, 'clause': 'Increases Armor by 10%.', 'kind': 'claim',
                   'labels': ['804743 behaviour_metric_delta dest']}]
        self.assertEqual(clause_coverage(non_tp, [map_ok], build).evidence[0][1], DATA)

    def test_invalid_spec_fields_are_refused(self):
        for bad in (
            {'unknown': 1},
            {'portal_entry': 0},
            {'destination': {'map': 1, 'x': -2944.13}},
            {'destination': {'map': 0, 'x': DEFAULT_LOCATION['x'] + 5.0, 'y': DEFAULT_LOCATION['y']}},
            {'destination_tolerance_yd': 0},
            {'duration_ms': 1000, 'duration_tolerance_ms': 1000},
            {'duration_ms': None, 'check_expiry': True},
            {'cast_wait_ms': 50},
            {'teleport_wait_ms': 50},
            {'party_only': 'yes'},
        ):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                portal_teleport_spec({**ENTRY, **bad})
        with self.assertRaises(ValueError):
            behaviour_scenario(PRIMALIST_FIXTURE, {**ENTRY, 'cast_wait_ms': 1000})


if __name__ == '__main__':
    unittest.main()
