import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, for_entry, load_class_file
import run

HARVESTING_GROUNDS = 705413
WALK = {'dx': 30, 'walk_ms': 6000}


def harvesting_entry(**changes) -> dict:
    entry = {'spell': HARVESTING_GROUNDS, 'kind': 'metric_delta',
             'quote': 'enemies that try to exit the harvesting ground will be pulled back to its center',
             'name': 'Harvesting Grounds (pull back)', 'variant': 'pull_back', 'label_suffix': 'pull_back',
             'trigger_spell': HARVESTING_GROUNDS, 'target': 'dummy', 'gate_timing': 'start',
             'trigger_only_after': True, 'measure_actor': 'caster', 'metric': 'distance_2d',
             'fields': {'target': 'dummy'}, 'before_expected': 33, 'expected': 3, 'tolerance': 1,
             'dummy_walk_out': WALK, **changes}
    return {key: value for key, value in entry.items() if value is not None}


def scenario_of(entry: dict) -> dict:
    scenario, _ = behaviour_scenario(for_entry(load_class_file(30), entry['spell'], 'Soul'), entry)
    return scenario


def moves(scenario: dict) -> list[tuple[int, float]]:
    return [(index, step['dx']) for index, step in enumerate(scenario['steps']) if step['action'] == 'move_point']


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class DummyWalkOutTests(unittest.TestCase):
    def test_the_dummy_walks_out_in_both_phases_and_back_before_the_trigger(self):
        scenario = scenario_of(harvesting_entry())
        run.validate(scenario)
        steps = scenario['steps']
        labels = [step.get('label') for step in steps]
        before = labels.index(f'{HARVESTING_GROUNDS} distance_2d before')
        after = labels.index(f'{HARVESTING_GROUNDS} distance_2d after')
        trigger, = [index for index, step in enumerate(steps)
                    if step['action'] == 'cast' and step['spell'] == HARVESTING_GROUNDS]
        (out, control), (back, back_dx), (pulled, out_dx) = moves(scenario)
        self.assertEqual((control, back_dx, out_dx), (30.0, -30.0, 30.0))
        self.assertLess(out, before)
        self.assertLess(before, back)
        self.assertLess(back, trigger)
        self.assertEqual(pulled, trigger + 1)
        self.assertLess(pulled, after)
        self.assertFalse(scenario['creatures'][0]['stationary'])
        self.assertIn('The dummy is movable', scenario['contract'])

    def test_without_the_option_the_dummy_stays_stationary(self):
        scenario = scenario_of(harvesting_entry(dummy_walk_out=None))
        self.assertEqual(moves(scenario), [])
        self.assertTrue(scenario['creatures'][0]['stationary'])

    def test_the_option_needs_an_uncast_before_phase_and_a_dummy_distance(self):
        for change in ({'trigger_only_after': None}, {'metric': 'aura', 'fields': {'spell': HARVESTING_GROUNDS}},
                       {'dummy_walk_out': {'dx': 0, 'walk_ms': 6000}}, {'dummy_walk_out': {'dx': 30}},
                       {'dummy_walk_out': {'dx': 130, 'walk_ms': 6000}},
                       {'dummy_walk_out': {**WALK, 'dz': 1}}):
            with self.subTest(change=change), self.assertRaises(ValueError):
                scenario_of(harvesting_entry(**change))
