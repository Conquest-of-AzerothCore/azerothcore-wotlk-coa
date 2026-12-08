import unittest

from behaviours import behaviour_scenario
from metric_delta_options import recorded_shift
from profile import DBC_DIR, load_class_file
import run

CHRONOMANCER = 22
REWIND, CLONE, STUN = 801294, 804492, 853


def entry(suffix: str, **changes) -> dict:
    found = next(item for item in load_class_file(CHRONOMANCER)['behaviours']
                 if item.get('spell') == REWIND and item.get('label_suffix') == suffix)
    return {**found, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class RecordedShiftTests(unittest.TestCase):
    def built(self, item):
        scenario, [expectation] = behaviour_scenario(load_class_file(CHRONOMANCER), item)
        run.validate(scenario)
        return scenario, expectation

    def test_each_phase_records_away_and_returns_with_the_presets_before_its_reading(self):
        scenario, expectation = self.built(entry('rewind_stunned'))
        steps = scenario['steps']
        clones = [index for index, step in enumerate(steps) if step.get('action') == 'cast' and step['spell'] == CLONE]
        rewinds = [index for index, step in enumerate(steps)
                   if step.get('action') == 'cast' and step['spell'] == REWIND]
        reads = [steps.index(next(step for step in steps if step.get('label') == expectation.model[name]))
                 for name in ('before_label', 'after_label')]
        self.assertEqual(len(clones), 2)
        self.assertEqual(len(rewinds), 1)
        for clone in clones:
            away = max(index for index in range(clone) if steps[index]['action'] == 'relocate')
            self.assertEqual(steps[away]['dx'], -15.0)
            self.assertEqual(steps[clone + 1:clone + 4],
                             [{'action': 'relocate', 'actor': 'caster', 'dx': 15.0},
                              {'action': 'set_health', 'actor': 'caster', 'value': 500},
                              {'action': 'set_aura', 'actor': 'caster', 'spell': STUN, 'stacks': 1}])
        self.assertTrue(clones[0] < reads[0] < clones[1] < rewinds[0] < reads[1])
        self.assertIn('moving the caster -15 yd along x', scenario['contract'])
        self.assertIn('and its health is set to 500,', scenario['contract'])
        self.assertEqual(expectation.model[recorded_shift.NAME], {'index': 0, 'dx': -15.0, 'health': 500})

    def test_a_mana_preset_follows_the_setup_cast(self):
        scenario, _ = self.built(entry('rewind_mana'))
        steps = scenario['steps']
        clones = [index for index, step in enumerate(steps) if step.get('action') == 'cast' and step['spell'] == CLONE]
        for clone in clones:
            self.assertEqual(steps[clone + 2], {'action': 'set_power', 'actor': 'caster', 'power': 0, 'value': 400})

    def test_the_shift_is_refused_outside_a_repeated_setup_cast(self):
        refused = [
            {'setup_in_before': False},
            {'recorded_shift': {'index': 1, 'dx': -15}},
            {'recorded_shift': {'index': 0, 'dx': -15, 'health': 1000}},
            {'recorded_shift': {'index': 0, 'dx': -15, 'health': 2500}},
            {'caster_health': None},
        ]
        for changes in refused:
            with self.subTest(changes=changes):
                with self.assertRaises(ValueError):
                    self.built(entry('rewind_health', **changes))

    def test_the_mana_preset_needs_a_cast_power(self):
        with self.assertRaises(ValueError):
            self.built(entry('rewind_mana', cast_power=None))

    def test_parse_refuses_malformed_values(self):
        for raw in ({'dx': -15}, {'index': 0}, {'index': -1, 'dx': 5}, {'index': 0, 'dx': 0},
                    {'index': 0, 'dx': 25}, {'index': 0, 'dx': True}, {'index': 0, 'dx': 5, 'health': 0},
                    {'index': 0, 'dx': 5, 'mana': -1}, {'index': 0, 'dx': 5, 'speed': 1}):
            with self.subTest(raw=raw):
                with self.assertRaises(ValueError):
                    recorded_shift.parse(raw)


if __name__ == '__main__':
    unittest.main()
