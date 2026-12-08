import copy
import unittest

from expiry import trigger_expiry
from profile import DBC_DIR, load_fixture_class_file
from triggers import (checked_entry, cooldown_trigger_scenario, duration_trigger_scenario, gate_absence_scenario,
                      magnitude_ratio_scenario, self_trigger_scenario, trigger_dummy_distance, trigger_scenario)
from values import DUMMY_DISTANCE, TARGET

CLASS_FILE = load_fixture_class_file(19)
SENTENCE = ' The dummy stands 15 yd from the caster.'
BUILDERS = {None: trigger_scenario, 'cooldown_delta': cooldown_trigger_scenario,
            'duration_delta': duration_trigger_scenario, 'gate_absence': gate_absence_scenario,
            'magnitude_ratio': magnitude_ratio_scenario, 'self_trigger': self_trigger_scenario}


def first_entry(kind: str | None, action: str, target: str | None) -> dict:
    return next(entry for entry in CLASS_FILE['triggers']
                if not entry.get('status') and entry.get('kind') == kind and not entry.get('away_yd')
                and entry['trigger']['action'] == action and entry['trigger'].get('target') == target)


def dummy(scenario: dict) -> dict:
    return next(creature for creature in scenario['creatures'] if creature['id'] == TARGET)


DUMMY_ENTRIES = [first_entry(None, 'cast', TARGET), first_entry(None, 'attack', None),
                 first_entry('cooldown_delta', 'cast', TARGET), first_entry('duration_delta', 'cast', TARGET),
                 first_entry('gate_absence', 'cast', TARGET), first_entry('magnitude_ratio', 'cast', TARGET),
                 first_entry('magnitude_ratio', 'attack', None), first_entry('self_trigger', 'cast', TARGET)]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class TriggerDummyDistanceTest(unittest.TestCase):
    def built(self, entry: dict) -> dict:
        scenario, _ = BUILDERS[entry.get('kind')](CLASS_FILE, entry, 0)
        return scenario

    def test_without_the_field_every_kind_keeps_the_default_dummy_and_contract(self):
        for entry in DUMMY_ENTRIES:
            with self.subTest(aura=entry['aura'], kind=entry.get('kind')):
                scenario = self.built(entry)
                self.assertEqual(dummy(scenario)['distance'], DUMMY_DISTANCE)
                self.assertIs(type(dummy(scenario)['distance']), int)
                self.assertNotIn('The dummy stands', scenario['contract'])

    def test_the_field_moves_only_the_dummy_and_states_it_in_the_contract(self):
        for entry in DUMMY_ENTRIES:
            with self.subTest(aura=entry['aura'], kind=entry.get('kind')):
                default = self.built(copy.deepcopy(entry))
                moved = self.built({**copy.deepcopy(entry), 'dummy_distance': 15})
                self.assertEqual(dummy(moved)['distance'], 15.0)
                self.assertEqual(moved['contract'], default['contract'] + SENTENCE)
                dummy(moved)['distance'] = dummy(default)['distance']
                moved['contract'] = default['contract']
                self.assertEqual(moved, default)

    def test_the_duration_delta_expiry_companion_moves_its_dummy_too(self):
        entry = first_entry('duration_delta', 'cast', TARGET)
        default, _ = trigger_expiry(CLASS_FILE, entry)
        moved, _ = trigger_expiry(CLASS_FILE, {**entry, 'dummy_distance': 15})
        self.assertEqual(dummy(default)['distance'], DUMMY_DISTANCE)
        self.assertEqual(dummy(moved)['distance'], 15.0)
        self.assertEqual(moved['contract'], default['contract'] + SENTENCE)

    def test_a_distance_outside_the_range_or_not_a_number_is_refused(self):
        entry = first_entry(None, 'cast', TARGET)
        for stated in (0, -3, 100.5, True, '15'):
            with self.subTest(stated=stated), self.assertRaises(ValueError):
                checked_entry({**entry, 'dummy_distance': stated})
        self.assertEqual(trigger_dummy_distance({**entry, 'dummy_distance': 100}), 100.0)
        self.assertEqual(trigger_dummy_distance(entry), DUMMY_DISTANCE)

    def test_a_layout_beside_the_dummy_is_refused_rather_than_guessed(self):
        refused = [first_entry(None, 'cast', 'ally'), first_entry('magnitude_ratio', 'taken_hit', None),
                   first_entry('gate_absence', 'taken_hit', None),
                   {**first_entry('gate_absence', 'cast', TARGET), 'away_yd': 10}]
        for entry in refused:
            with self.subTest(aura=entry['aura'], kind=entry.get('kind')), self.assertRaises(ValueError):
                checked_entry({**entry, 'dummy_distance': 15})
        minion = {'aura': 1, 'trigger': {'action': 'minion'}, 'dummy_distance': 15}
        with self.assertRaises(ValueError):
            checked_entry(minion)

    def test_a_scenario_without_a_dummy_refuses_the_field(self):
        entry = first_entry(None, 'cast', 'self')
        with self.assertRaises(ValueError):
            trigger_scenario(CLASS_FILE, {**entry, 'dummy_distance': 15})


if __name__ == '__main__':
    unittest.main()
