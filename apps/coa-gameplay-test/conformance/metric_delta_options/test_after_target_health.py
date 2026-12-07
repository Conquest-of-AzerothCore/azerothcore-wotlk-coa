import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, load_class_file, load_fixture_class_file
import run


def kill_entry(**changes) -> dict:
    return {'spell': 501146, 'name': 'Shadowflare (a kill grants a Spirit)', 'kind': 'metric_delta',
            'label_suffix': 'kill_spirit', 'quote': 'Killing an enemy with this spell grants you a', 'expected': 1,
            'before_expected': 0, 'trigger_spell': 501146, 'target': 'dummy', 'measure_actor': 'caster',
            'metric': 'aura_stacks', 'fields': {'spell': 561136}, 'cast_power': 1400, 'wait_ms': 3500,
            'expire_ms': 500, 'after_target_health': 1, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AfterTargetHealthTests(unittest.TestCase):
    def test_the_treatment_dummy_alone_is_set_to_the_health(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), kill_entry())
        run.validate(scenario)
        steps = scenario['steps']
        health = [index for index, step in enumerate(steps) if step['action'] == 'set_health']
        self.assertEqual(len(health), 1)
        self.assertEqual((steps[health[0]]['actor'], steps[health[0]]['value']), ('dummy', 1))
        labels = [step.get('label') for step in steps]
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == 501146]
        self.assertLess(labels.index(expectation.model['before_label']), health[0])
        self.assertLess(health[0], casts[-1])

    def test_without_the_option_the_dummy_keeps_its_health(self):
        entry = {key: value for key, value in kill_entry().items() if key != 'after_target_health'}
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), entry)
        self.assertFalse(any(step['action'] == 'set_health' for step in scenario['steps']))

    def test_refused_inputs(self):
        for changes in ({'after_target_health': 0}, {'after_target_health': True},
                        {'after_target_health': 50000000}, {'trigger_only_after': True, 'gate_timing': 'start'},
                        {'target_health_pct': 50}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), kill_entry(**changes))

    def test_a_before_percentage_sets_the_control_and_the_treatment_health_wins(self):
        entry = {'spell': 500258, 'name': 'Final Verdict (a killing blow resets the cooldown)', 'kind': 'metric_delta',
                 'label_suffix': 'kill_reset', 'quote': 'Killing blows reset the cooldown of this ability.',
                 'trigger_spell': 500258, 'target': 'dummy', 'metric': 'client_cooldown_clears',
                 'fields': {'spell': 500258}, 'phase_target_health_pct': [30, 29], 'after_target_health': 1,
                 'cast_power': 100, 'before_expected': 0, 'expected': 1, 'tolerance': 0, 'wait_ms': 1500,
                 'expire_ms': 31000}
        scenario, [expectation] = behaviour_scenario(load_class_file(18), entry)
        run.validate(scenario)
        steps = scenario['steps']
        health = [(index, step['action'], step.get('pct', step.get('value'))) for index, step in enumerate(steps)
                  if step['action'] in ('set_health', 'set_health_pct')]
        self.assertEqual([(action, value) for _, action, value in health],
                         [('set_health_pct', 30), ('set_health_pct', 29), ('set_health', 1)])
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == 500258]
        before = [step.get('label') for step in steps].index(expectation.model['before_label'])
        self.assertLess(health[0][0], casts[0])
        self.assertLess(casts[0], before)
        self.assertLess(before, health[1][0])
        self.assertLess(health[1][0], health[2][0])
        self.assertLess(health[2][0], casts[1])
        self.assertIn('before after_target_health lowers it further', scenario['contract'])
        self.assertIn('The treatment health wins', scenario['contract'])
        boundary, _ = behaviour_scenario(load_class_file(18),
                                         {**entry, 'after_target_health': 29 * 50000000 // 100})
        self.assertIn('The treatment health wins', boundary['contract'])
        with self.assertRaisesRegex(ValueError, 'lies above phase_target_health_pct'):
            behaviour_scenario(load_class_file(18), {**entry, 'after_target_health': 29 * 50000000 // 100 + 1})

    def test_without_a_before_percentage_the_contract_is_unchanged(self):
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), kill_entry())
        self.assertIn('casts at the dummy at its full', scenario['contract'])
        self.assertNotIn('The treatment health wins', scenario['contract'])


if __name__ == '__main__':
    unittest.main()
