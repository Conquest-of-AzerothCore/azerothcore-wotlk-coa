import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_fixture_class_file
import run
from test_behaviours import FakeRun, base_verdict

QUOTE = 'When you kill an enemy that yields experience or honor they now spawn a Mushroom beneath them.'
KILL = {'spell': 504855, 'name': 'From Life Comes Death (kill mushroom)', 'kind': 'spawn_placement',
        'variant': 'kill_mushroom', 'label_suffix': 'kill_mushroom', 'quote': QUOTE, 'trigger_spell': 800946,
        'talent': 504855, 'kill': True, 'no_xp_entry': 2914, 'entry': 506018, 'copies': 1, 'radius_spell': 680764,
        'radius_effect': 0, 'dummy_distance': 15, 'read_ms': 1000, 'cast_power': 1500}
THREE = {'spell': 804989, 'name': 'Sporelord (three mushrooms)', 'kind': 'spawn_placement',
         'variant': 'three_mushrooms', 'label_suffix': 'three_mushrooms',
         'quote': 'Fungal Assailant now spawns 3 Mushrooms below the target.', 'trigger_spell': 504344,
         'talent': 804989, 'entry': 506018, 'copies': 3, 'radius_spell': 680764, 'radius_effect': 0,
         'dummy_distance': 15, 'read_ms': 600, 'cast_power': 1500}
TRAP = {'spell': 803525, 'name': 'Brood Trap (spiderlings)', 'kind': 'spawn_placement',
        'variant': 'spiderlings_attack', 'label_suffix': 'spiderlings_attack',
        'quote': 'and then attacked by Spiderlings.', 'trigger_spell': 803525, 'trigger_target': 'caster',
        'entry': 999298, 'copies': [2, 6], 'victim': True, 'dummy_distance': 3, 'read_ms': 1500, 'cast_power': 100}
RING = {'spell': 805238, 'name': 'Mycelial Ring (twelve mushrooms around the caster)', 'kind': 'spawn_placement',
        'variant': 'ring_mushrooms', 'label_suffix': 'ring_mushrooms',
        'quote': 'and teaches you Mycelial Ring.', 'trigger_spell': 681056,
        'trigger_target': 'caster', 'centre': 'caster', 'entry': 506018, 'copies': 12, 'radius_spell': 680764,
        'radius_effect': 0, 'dummy_distance': 15, 'read_ms': 1000, 'cast_power': 1500}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SpawnPlacementTests(unittest.TestCase):
    def generated(self, entry: dict):
        return behaviour_scenario(load_fixture_class_file(23), entry)

    def judged(self, entry: dict, **overrides):
        _, [expectation] = self.generated(entry)
        reads = expectation.model['reads']
        copies = [(15.0, 0.0), (15.5, 0.5), (14.2, -1.0)][:expectation.model['copies'][0]]
        copies += [(3.0, 0.0)] * (expectation.model['copies'][0] - len(copies))
        values = {label: 0.0 for label in reads.values()}
        if expectation.model['radius'] is not None:
            for index, (x, y) in enumerate(copies):
                values[reads[f'copy {index} x']], values[reads[f'copy {index} y']] = x, y
        values.update({reads['treatment spawns after']: float(len(copies)), reads['live']: float(len(copies))})
        if expectation.model['radius'] is not None:
            values.update({reads['target x']: 15.0, reads['target y']: 0.0, reads['caster distance']: 15.0})
        if expectation.model['victim']:
            values[reads['attacking']] = float(len(copies))
        if expectation.model['kill']:
            values.update({reads['control reward level']: 60.0, reads['treatment reward level']: 60.0,
                           reads['no_xp creature type']: 8.0})
        values.update({reads[key]: value for key, value in overrides.items()})
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_the_kill_arms_use_their_own_creatures_and_validate(self):
        scenario, [expectation] = self.generated(KILL)
        run.validate(scenario, run.SIMULATED_CLOCK)
        casts = [step['target'] for step in scenario['steps'] if step['action'] == 'cast']
        self.assertEqual(casts, ['spawn_control', 'spawn_no_xp', 'dummy'])
        learn = next(index for index, step in enumerate(scenario['steps'])
                     if step['action'] == 'learn' and step['spell'] == 504855)
        first_cast = next(index for index, step in enumerate(scenario['steps']) if step['action'] == 'cast')
        self.assertLess(first_cast, learn)
        self.assertEqual(expectation.model['radius'], 4.0)
        self.assertEqual(expectation.model['grey_cap'], 51)

    def test_the_trigger_that_summons_itself_has_an_uncast_control(self):
        scenario, [expectation] = self.generated(TRAP)
        run.validate(scenario, run.SIMULATED_CLOCK)
        self.assertEqual([step['target'] for step in scenario['steps'] if step['action'] == 'cast'], ['caster'])
        self.assertEqual(expectation.displayed, '2-6')

    def test_a_placed_attacking_or_killed_spawn_passes(self):
        self.assertEqual(self.judged(KILL).status, 'ok')
        self.assertEqual(self.judged(THREE).status, 'ok')
        self.assertEqual(self.judged(TRAP).status, 'ok')

    def test_no_spawn_or_one_too_many_alerts(self):
        self.assertEqual(self.judged(THREE, **{'treatment spawns after': 0.0}).status, 'alert')
        self.assertEqual(self.judged(THREE, **{'treatment spawns after': 4.0, 'live': 4.0}).status, 'alert')
        self.assertEqual(self.judged(THREE, **{'live': 2.0}).status, 'alert')
        self.assertEqual(self.judged(TRAP, **{'treatment spawns after': 7.0, 'live': 7.0}).status, 'alert')

    def test_a_spawn_in_a_contrast_arm_alerts(self):
        self.assertEqual(self.judged(KILL, **{'control spawns after': 1.0}).status, 'alert')
        self.assertEqual(self.judged(KILL, **{'no_xp spawns after': 1.0}).status, 'alert')
        self.assertEqual(self.judged(TRAP, **{'control spawns after': 2.0}).status, 'alert')

    def test_a_spawn_away_from_the_target_or_not_attacking_alerts(self):
        self.assertEqual(self.judged(THREE, **{'copy 2 x': 2.0, 'copy 2 y': 0.0}).status, 'alert')
        self.assertEqual(self.judged(TRAP, **{'attacking': 1.0}).status, 'alert')

    def test_a_broken_fixture_is_unmeasured(self):
        self.assertEqual(self.judged(KILL, **{'treatment alive': 1.0}).status, 'unmeasured')
        self.assertEqual(self.judged(KILL, **{'no_xp creature type': 7.0}).status, 'unmeasured')
        self.assertEqual(self.judged(KILL, **{'control reward level': 51.0}).status, 'unmeasured')
        self.assertEqual(self.judged(KILL, **{'treatment cast failure': 12.0}).status, 'unmeasured')
        self.assertEqual(self.judged(THREE, **{'caster distance': 5.0}).status, 'unmeasured')

    def test_a_caster_inside_the_radius_or_a_no_xp_arm_without_a_kill_is_refused(self):
        with self.assertRaises(ValueError):
            self.generated({**THREE, 'dummy_distance': 6})
        with self.assertRaises(ValueError):
            self.generated({**THREE, 'no_xp_entry': 2914})
        with self.assertRaises(ValueError):
            self.generated({**THREE, 'unknown': 1})
        with self.assertRaises(ValueError):
            self.generated({**THREE, 'copies': [2, 3]})

    def ring_judged(self, distances, **overrides):
        _, [expectation] = self.generated(RING)
        reads = expectation.model['reads']
        values = {label: 0.0 for label in reads.values()}
        for index, distance in enumerate(distances):
            values[reads[f'copy {index} x']], values[reads[f'copy {index} y']] = 100.0 + distance, 50.0
        values.update({reads['treatment spawns after']: float(len(distances)), reads['live']: float(len(distances)),
                       reads['target x']: 100.0, reads['target y']: 50.0, reads['caster distance']: 15.0})
        values.update({reads[key]: value for key, value in overrides.items()})
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_a_caster_centred_ring_reads_the_caster_position_and_validates(self):
        scenario, [expectation] = self.generated(RING)
        run.validate(scenario, run.SIMULATED_CLOCK)
        reads = expectation.model['reads']
        by_label = {step.get('label'): step for step in scenario['steps']}
        self.assertEqual((by_label[reads['target x']]['actor'], by_label[reads['target y']]['actor']),
                         ('caster', 'caster'))
        self.assertEqual(by_label[reads['caster distance']]['target'], 'dummy')
        self.assertEqual([step['target'] for step in scenario['steps'] if step['action'] == 'cast'], ['caster'])
        self.assertEqual(expectation.model['centre'], 'caster')
        self.assertIn('of the caster', scenario['contract'])

    def test_twelve_mushrooms_inside_the_radius_around_the_caster_pass(self):
        self.assertEqual(self.ring_judged([1.0, 2.5, 3.9] + [2.0] * 9).status, 'ok')

    def test_a_mushroom_beyond_the_radius_or_a_wrong_count_alerts_around_the_caster(self):
        far = self.ring_judged([1.0] * 11 + [15.0])
        self.assertEqual(far.status, 'alert')
        self.assertIn('from the caster', far.explanation)
        self.assertEqual(self.ring_judged([1.0] * 11).status, 'alert')

    def test_a_caster_centre_needs_a_radius_and_no_kill_or_victim_arms(self):
        for changes in ({'centre': 'ally'}, {'radius_spell': None}, {'victim': True}, {'dummy_distance': 6}):
            entry = {key: value for key, value in {**RING, **changes}.items() if value is not None}
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.generated(entry)

    def test_without_a_centre_the_dummy_centred_model_is_unchanged(self):
        _, [expectation] = self.generated(THREE)
        self.assertNotIn('centre', expectation.model)
