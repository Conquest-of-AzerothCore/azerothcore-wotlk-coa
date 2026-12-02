from dataclasses import replace
import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from metric_delta_options import submerge_arms
from profile import DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict

SITE = {'map': 0, 'x': -10650, 'y': 2200, 'z': -1.75, 'o': 0, 'source': 'felsworn-sunder-water-5972.json open water'}
SUBMERGE = {'dive_dz': -3.25, 'submerged_z': -5.0, 'wait_ms': 1500}


def breathing_entry(**changes) -> dict:
    return {'spell': 803212, 'name': 'Sea Serpent Form (water breathing)', 'kind': 'metric_delta',
            'variant': 'water_breathing', 'label_suffix': 'water_breathing',
            'quote': 'allowing the Venomancer to breathe underwater.', 'trigger_spell': 803212, 'target': 'caster',
            'cast_in_before': False, 'cast_power': 1500, 'teleport_site': SITE, 'submerge_arms': SUBMERGE,
            'metric': 'server_packets', 'fields': {'opcode': 473}, 'before_expected': 1, 'expected': 0,
            'wait_ms': 500, 'expire_ms': 500, 'void_on_cast_failure': True, **changes}


def valid_reads(model: dict, before: float = 1.0, after: float = 0.0, **overrides) -> dict:
    labels = model['submerge_arms']['labels']
    values = {
        model['before_label']: before,
        model['after_label']: after,
        labels['control_surface_water']: 1.0,
        labels['control_surface_packets']: 0.0,
        labels['control_submerged_water']: 1.0,
        labels['control_submerged_z']: -5.0,
        labels['control_timer_type']: 1.0,
        labels['caster_surface_water']: 1.0,
        labels['caster_surface_packets']: 0.0,
        labels['caster_submerged_water']: 1.0,
        labels['caster_submerged_z']: -5.0,
        labels['caster_form_aura']: 1.0,
    }
    for key, value in overrides.items():
        if value is None:
            values.pop(labels[key], None)
        else:
            values[labels[key]] = value
    return values


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SubmergeArmsTests(unittest.TestCase):
    def test_generates_two_identical_arms_that_submerge_from_surface(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(29), breathing_entry())
        validated = run.validate(scenario)
        self.assertEqual([player['id'] for player in validated['players']], ['caster', 'control'])
        steps = validated['steps']
        teleports = [step for step in steps if step['action'] == 'teleport']
        self.assertEqual([(step['actor'], step['z']) for step in teleports], [('caster', -1.75), ('control', -1.75)])
        relocates = [step for step in steps if step['action'] == 'relocate']
        self.assertEqual([(step['actor'], step['dz']) for step in relocates], [('control', -3.25), ('caster', -3.25)])
        before_step = next(step for step in steps if step.get('label') == expectation.model['before_label'])
        after_step = next(step for step in steps if step.get('label') == expectation.model['after_label'])
        self.assertEqual(before_step['actor'], 'control')
        self.assertEqual(after_step['actor'], 'caster')
        self.assertEqual(expectation.model['submerge_arms']['submerged_z'], -5.0)

    def test_rejects_bad_parameters_or_incompatible_spec(self):
        class_file = load_class_file(29)
        for changes in ({'submerge_arms': {**SUBMERGE, 'dive_dz': 1.0}},
                        {'submerge_arms': {**SUBMERGE, 'submerged_z': -4.0}},
                        {'submerge_arms': {**SUBMERGE, 'wait_ms': 100}},
                        {'submerge_arms': {**SUBMERGE, 'extra': 1}},
                        {'teleport_site': None},
                        {'metric': 'swim_speed_rate', 'fields': {}}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(class_file, breathing_entry(**changes))

    def test_judge_passes_with_submersion_and_alerts_on_mutants(self):
        _, [expectation] = behaviour_scenario(load_class_file(29), breathing_entry())
        ok = judge_behaviour(base_verdict(expectation), FakeRun(valid_reads(expectation.model)), expectation)
        self.assertEqual(ok.status, 'ok')
        mutant_form_drowns = judge_behaviour(base_verdict(expectation),
                                             FakeRun(valid_reads(expectation.model, before=1.0, after=1.0)),
                                             expectation)
        self.assertEqual(mutant_form_drowns.status, 'alert')
        mutant_wrong_timer = judge_behaviour(base_verdict(expectation),
                                             FakeRun(valid_reads(expectation.model, control_timer_type=0.0)),
                                             expectation)
        self.assertEqual(mutant_wrong_timer.status, 'alert')
        for bad in ({'control_submerged_water': 0.0}, {'caster_submerged_water': 0.0},
                    {'caster_submerged_z': -1.75}, {'caster_form_aura': 0.0},
                    {'control_surface_packets': 1.0}, {'caster_surface_packets': 1.0},
                    {'control_submerged_z': None}):
            with self.subTest(bad=bad):
                voided = judge_behaviour(base_verdict(expectation),
                                         FakeRun(valid_reads(expectation.model, **bad)), expectation)
                self.assertEqual(voided.status, 'unmeasured')

    def test_judge_handles_missing_timer_type_when_base_verdict_is_not_ok(self):
        _, [expectation] = behaviour_scenario(load_class_file(29), breathing_entry())
        no_control_packet = judge_behaviour(
            base_verdict(expectation),
            FakeRun(valid_reads(expectation.model, before=0.0, after=0.0, control_timer_type=None)),
            expectation)
        self.assertEqual(no_control_packet.status, 'alert')
        self.assertIn('control timer type missing', no_control_packet.explanation)
        unmeasured = submerge_arms.verdict(
            replace(base_verdict(expectation), status='unmeasured', explanation='missing before'),
            FakeRun(valid_reads(expectation.model, control_timer_type=None)),
            expectation.model['submerge_arms'])
        self.assertEqual(unmeasured.status, 'unmeasured')
        self.assertIn('control timer type missing', unmeasured.explanation)


if __name__ == '__main__':
    unittest.main()
