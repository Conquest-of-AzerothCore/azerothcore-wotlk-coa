import unittest

from behaviours import behaviour_scenario
from metric_delta_options import target_health_refresh
from profile import DBC_DIR, load_class_file
from values import DUMMY_HEALTH
import run


def lasts_entry() -> dict:
    return next(entry for entry in load_class_file(28)['behaviours']
                if entry['spell'] == 807846 and entry.get('variant') == 'control_lasts')


class ParseTests(unittest.TestCase):
    def test_the_option_is_an_interval_a_count_and_a_percent(self):
        self.assertEqual(target_health_refresh.parse({'every_ms': 60000, 'count': 4, 'pct': 100}),
                         target_health_refresh.TargetHealthRefresh(60000, 4, 100))
        for raw in ({'every_ms': 60000, 'count': 4}, {'every_ms': 999, 'count': 4, 'pct': 100},
                    {'every_ms': 60000, 'count': 0, 'pct': 100}, {'every_ms': 60000, 'count': 11, 'pct': 100},
                    {'every_ms': 60000, 'count': 4, 'pct': 101}, {'every_ms': 60000, 'count': True, 'pct': 100},
                    {'every_ms': 60000.0, 'count': 4, 'pct': 100}, [60000, 4, 100]):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                target_health_refresh.parse(raw)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class FixtureTests(unittest.TestCase):
    def test_the_dummy_is_refreshed_after_the_cast_and_before_the_reading(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(28), lasts_entry())
        steps = run.validate(scenario)['steps']
        cast = max(index for index, step in enumerate(steps)
                   if step['action'] == 'cast' and step.get('spell') == 807846)
        after = next(index for index, step in enumerate(steps) if step.get('label') == expectation.model['after_label'])
        refreshes = [step for step in steps[cast:after] if step['action'] == 'set_health']
        self.assertEqual(refreshes, [{'action': 'set_health', 'actor': 'dummy', 'value': DUMMY_HEALTH}] * 4)
        self.assertEqual(steps[cast + 1], {'action': 'wait', 'label': 'health refresh 1 of 4', 'ms': 60000})
        self.assertFalse(any(step['action'] == 'set_health' for step in steps[:cast]))
        self.assertEqual(expectation.model[target_health_refresh.NAME], {'every_ms': 60000, 'count': 4, 'pct': 100})
        self.assertIn('set to 100% of its maximum 4 times, 60000 ms apart', scenario['contract'])
        waited = sum(step['ms'] for step in steps if step['action'] == 'wait')
        self.assertGreater(scenario['timeout_ms'], waited)

    def test_without_the_option_the_dummy_keeps_its_health(self):
        entry = {key: value for key, value in lasts_entry().items() if key != target_health_refresh.NAME}
        scenario, _ = behaviour_scenario(load_class_file(28), entry)
        self.assertFalse(any(step['action'] == 'set_health' for step in scenario['steps']))

    def test_a_trigger_cast_elsewhere_is_refused(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(28), {**lasts_entry(), 'target': 'caster', 'measure_actor': 'caster'})


if __name__ == '__main__':
    unittest.main()
