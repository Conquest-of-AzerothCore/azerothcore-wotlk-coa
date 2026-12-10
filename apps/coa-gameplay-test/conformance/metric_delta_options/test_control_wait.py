import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from metric_delta_options.control_wait import LABEL
from profile import DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict

RUNEMASTER = 32
WATER_TATTOO = 803785
WAIT_MS = 10000


def tattoo_entry(**changes) -> dict:
    entry = {'spell': WATER_TATTOO, 'name': 'Runic Tattoos: Water', 'kind': 'metric_delta', 'variant': 'mana_regen',
             'label_suffix': 'mana_regen', 'quote': 'Attune yourself with water, restoring ${$m1} mana every 5 seconds',
             'trigger_spell': WATER_TATTOO, 'target': 'caster', 'measure_actor': 'caster', 'metric': 'power',
             'fields': {'power': 0}, 'before_expected': 1480, 'expected': 1406, 'tolerance': 4, 'wait_ms': WAIT_MS,
             'expire_ms': 500, 'cast_power': 1480, 'cast_in_before': False, 'phase_power': [0, 1480, 1480],
             'phase_power_in_uncast_before': True, 'control_wait': True, **changes}
    return {key: value for key, value in entry.items() if value is not None}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ControlWaitTests(unittest.TestCase):
    def scenario(self, entry: dict):
        return behaviour_scenario(load_class_file(RUNEMASTER), entry)

    def test_the_uncast_before_phase_waits_the_treatment_interval_after_its_power_fixture(self):
        scenario, [expectation] = self.scenario(tattoo_entry())
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        labels = [step.get('label') for step in steps]
        wait = labels.index(LABEL)
        before = labels.index(expectation.model['before_label'])
        power = max(index for index, step in enumerate(steps[:wait]) if step['action'] == 'set_power')
        self.assertEqual(steps[wait]['ms'], WAIT_MS)
        self.assertLess(power, wait)
        self.assertEqual([step['action'] for step in steps[wait + 1:before]], [])
        cast = next(index for index, step in enumerate(steps)
                    if step['action'] == 'cast' and step['spell'] == WATER_TATTOO)
        self.assertLess(before, cast)
        self.assertEqual(expectation.model['control_wait'], WAIT_MS)
        self.assertIn('timed no-cast control on the caster', scenario['contract'])

    def test_without_the_option_the_uncast_before_phase_reads_at_once(self):
        scenario, [expectation] = self.scenario(tattoo_entry(control_wait=None))
        self.assertNotIn(LABEL, [step.get('label') for step in scenario['steps']])
        self.assertNotIn('control_wait', expectation.model)

    def test_the_option_is_refused_off_an_uncast_before_phase_or_with_an_after_only_act(self):
        for changes in ({'control_wait': 1}, {'control_wait': False}, {'cast_in_before': None},
                        {'trigger_only_after': True, 'cast_in_before': None}, {'caster_health': [1, 2]},
                        {'attack_swings': 2},
                        {'ally_arm': {'allies': 0, 'control_wait': True, 'arms': [
                            {'actors': ['caster'], 'metric': 'power', 'fields': {'power': 0}, 'before_expected': 0,
                             'expected': 0, 'tolerance': 0, 'source': 'x'}]}}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.scenario(tattoo_entry(**changes))

    def test_a_treatment_interval_lengthened_by_another_option_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'both intervals match'):
            self.scenario(tattoo_entry(relocate_during_wait={'every_ms': 500, 'count': 2, 'dy': 1}))

    def test_the_regeneration_isolated_by_the_control_passes_and_the_unwaited_baseline_alerts(self):
        _, [expectation] = self.scenario(tattoo_entry())
        before, after = expectation.model['before_label'], expectation.model['after_label']

        def judged(before_value: float, after_value: float) -> str:
            return judge_behaviour(base_verdict(expectation), FakeRun({before: before_value, after: after_value}),
                                   expectation).status

        self.assertEqual(judged(1480, 1406), 'ok')
        self.assertEqual(judged(1520, 1406), 'alert')


if __name__ == '__main__':
    unittest.main()
