import unittest

from behaviours import behaviour_scenario
from metric_delta_options import airborne_before_reading
from profile import DBC_DIR, load_class_file
import run


def blast_entry() -> dict:
    return next(entry for entry in load_class_file(28)['behaviours']
                if entry['spell'] == 801389 and entry.get('variant') == 'landing_blast')


class ParseTests(unittest.TestCase):
    def test_the_option_is_two_positive_waits(self):
        self.assertEqual(airborne_before_reading.parse({'airborne_ms': 750, 'landed_ms': 500}), (750, 500))
        for raw in ({'airborne_ms': 750}, {'airborne_ms': 0, 'landed_ms': 500}, {'airborne_ms': 750, 'landed_ms': True},
                    {'airborne_ms': 750, 'landed_ms': 500.0}, {'airborne_ms': 750, 'landed_ms': 10001},
                    {'airborne_ms': 750, 'landed_ms': 500, 'flag': 'falling'}, [750, 500]):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                airborne_before_reading.parse(raw)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class FixtureTests(unittest.TestCase):
    def test_each_judged_reading_follows_a_fall_and_a_landing(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(28), blast_entry())
        steps = run.validate(scenario)['steps']
        for label in (expectation.model['before_label'], expectation.model['after_label']):
            index = next(index for index, step in enumerate(steps) if step.get('label') == label)
            self.assertEqual(steps[index - 4:index], [
                {'action': 'set_moving', 'actor': 'caster', 'enabled': True, 'flag': 'falling'},
                {'action': 'wait', 'label': 'airborne', 'ms': 750},
                {'action': 'set_moving', 'actor': 'caster', 'enabled': False, 'flag': 'falling'},
                {'action': 'wait', 'label': 'landed', 'ms': 750}])
        self.assertEqual(expectation.model[airborne_before_reading.NAME], {'airborne_ms': 750, 'landed_ms': 750})
        self.assertIn('native falling movement flag for 750 ms', scenario['contract'])
        waited = sum(step['ms'] for step in steps if step['action'] == 'wait')
        self.assertGreater(scenario['timeout_ms'], waited)

    def test_without_the_option_the_scenario_has_no_fall(self):
        entry = {key: value for key, value in blast_entry().items() if key != airborne_before_reading.NAME}
        scenario, _ = behaviour_scenario(load_class_file(28), entry)
        self.assertFalse(any(step['action'] == 'set_moving' for step in scenario['steps']))

    def test_another_measured_actor_or_an_expiry_reading_is_refused(self):
        for changes in ({'measure_actor': 'dummy'}, {'expiry_wait_ms': 1000, 'after_expiry_expected': 0,
                                                     'gate_timing': 'start'}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(28), {**blast_entry(), **changes})


if __name__ == '__main__':
    unittest.main()
