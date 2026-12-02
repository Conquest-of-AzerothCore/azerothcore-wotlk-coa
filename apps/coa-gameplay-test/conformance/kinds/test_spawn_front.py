import math
import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_fixture_class_file
import run
from test_behaviours import FakeRun, base_verdict

ENTRY = {'spell': 803525, 'name': 'Brood Trap (eggs in front)', 'kind': 'spawn_front', 'variant': 'eggs_front',
         'label_suffix': 'eggs_front', 'quote': 'Lay a clutch of eggs in front of you', 'trigger_spell': 803525,
         'entry': 52121, 'min_distance': 1.0, 'read_ms': 1500, 'cast_power': 100}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SpawnFrontTests(unittest.TestCase):
    def judged(self, facing=0.0, spawn=(2.0, 0.0), control=0.0, count=1.0):
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), ENTRY)
        reads = expectation.model['reads']
        values = {reads['control count']: control, reads['count']: count, reads['origin x']: 10.0,
                  reads['origin y']: 20.0, reads['origin o']: facing, reads['spawn x']: 10.0 + spawn[0],
                  reads['spawn y']: 20.0 + spawn[1]}
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_the_reads_bracket_the_cast_and_the_relocation_and_validate(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), ENTRY)
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        index = {step.get('label', step['action']): position for position, step in enumerate(steps)}
        reads = expectation.model['reads']
        cast = next(position for position, step in enumerate(steps) if step['action'] == 'cast')
        relocate = next(position for position, step in enumerate(steps) if step['action'] == 'relocate_to_creature')
        self.assertLess(index[reads['origin o']], cast)
        self.assertLess(cast, index[reads['count']])
        self.assertLess(index[reads['count']], relocate)
        self.assertLess(relocate, index[reads['spawn x']])

    def test_a_spawn_ahead_of_the_facing_passes(self):
        self.assertEqual(self.judged().status, 'ok')
        self.assertEqual(self.judged(facing=math.pi / 2, spawn=(0.0, 2.0)).status, 'ok')

    def test_a_spawn_behind_beside_or_at_the_feet_alerts(self):
        self.assertEqual(self.judged(spawn=(-2.0, 0.0)).status, 'alert')
        self.assertEqual(self.judged(facing=math.pi / 2, spawn=(2.0, 0.0)).status, 'alert')
        self.assertEqual(self.judged(spawn=(0.2, 0.0)).status, 'alert')

    def test_a_control_creature_or_a_second_spawn_alerts_and_none_is_unmeasured(self):
        self.assertEqual(self.judged(control=1.0).status, 'alert')
        self.assertEqual(self.judged(count=2.0).status, 'alert')
        self.assertEqual(self.judged(count=0.0).status, 'unmeasured')

    def test_an_unknown_field_is_refused(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), {**ENTRY, 'radius': 3})
