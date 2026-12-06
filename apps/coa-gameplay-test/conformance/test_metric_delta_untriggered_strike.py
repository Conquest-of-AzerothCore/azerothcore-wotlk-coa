from pathlib import Path
import sys
import unittest

from behaviours import STRIKER, behaviour_scenario, metric_delta_strike
from profile import DBC_DIR, load_class_file

sys.path.append(str(Path(__file__).resolve().parents[1]))
import run

GUARDIAN = 18
SHIELD_UNIT = 804891
LIGHT_OF_THE_NAARU = 41394


def shield_unit_entry(**strike: object) -> dict:
    return {'kind': 'metric_delta', 'spell': SHIELD_UNIT, 'name': 'Shield Unit', 'variant': 'ap_from_damage',
            'label_suffix': 'ap_from_damage', 'quote': 'Each time you take damage',
            'trigger_spell': 60235, 'gate_spell': SHIELD_UNIT, 'cast_in_before': False, 'target': 'caster',
            'strike': {'spell': LIGHT_OF_THE_NAARU, 'health': 100000, 'max_health': 100000, 'wait_ms': 500,
                       'in_before': True, **strike},
            'metric': 'attack_power', 'fields': {}, 'before_expected': 408, 'expected': 463, 'tolerance': 1.0,
            'wait_ms': 200, 'expire_ms': 11000}


def striker_casts(scenario: dict) -> list[dict]:
    return [step for step in scenario['steps'] if step['action'] == 'cast' and step['actor'] == STRIKER]


class StrikeTriggeredParseTests(unittest.TestCase):
    def test_a_strike_is_triggered_unless_it_says_otherwise(self):
        base = {'spell': LIGHT_OF_THE_NAARU, 'health': 1, 'max_health': 1}
        self.assertTrue(metric_delta_strike(base).triggered)
        self.assertFalse(metric_delta_strike({**base, 'triggered': False}).triggered)

    def test_a_strike_triggered_value_must_be_a_boolean(self):
        for value in (0, 1, 'false', None):
            with self.subTest(value=value), self.assertRaises(ValueError):
                metric_delta_strike({'spell': LIGHT_OF_THE_NAARU, 'health': 1, 'max_health': 1, 'triggered': value})


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class StrikeTriggeredScenarioTests(unittest.TestCase):
    def test_a_default_strike_writes_no_triggered_key(self):
        scenario, _ = behaviour_scenario(load_class_file(GUARDIAN), shield_unit_entry())
        run.validate(scenario, run.SIMULATED_CLOCK)
        casts = striker_casts(scenario)
        self.assertEqual(len(casts), 2)
        self.assertTrue(all('triggered' not in cast for cast in casts))
        self.assertNotIn('untriggered', scenario['contract'])

    def test_an_untriggered_strike_casts_every_strike_untriggered(self):
        scenario, _ = behaviour_scenario(load_class_file(GUARDIAN), shield_unit_entry(triggered=False))
        run.validate(scenario, run.SIMULATED_CLOCK)
        casts = striker_casts(scenario)
        self.assertEqual(len(casts), 2)
        self.assertTrue(all(cast['triggered'] is False for cast in casts))
        self.assertIn('untriggered', scenario['contract'])

    def test_the_untriggered_strike_changes_only_the_cast_steps(self):
        default, default_expectations = behaviour_scenario(load_class_file(GUARDIAN), shield_unit_entry())
        untriggered, expectations = behaviour_scenario(load_class_file(GUARDIAN), shield_unit_entry(triggered=False))
        strip = [{key: value for key, value in step.items() if key != 'triggered'} for step in untriggered['steps']]
        self.assertEqual(strip, default['steps'])
        self.assertEqual([item.displayed for item in expectations],
                         [item.displayed for item in default_expectations])


if __name__ == '__main__':
    unittest.main()
