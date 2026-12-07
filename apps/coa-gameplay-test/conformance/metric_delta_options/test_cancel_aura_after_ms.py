import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, load_fixture_class_file
import run


def channel_entry(**changes) -> dict:
    return {'spell': 803546, 'name': 'Supernova (cannot be cancelled)', 'kind': 'metric_delta',
            'label_suffix': 'cannot_cancel',
            'quote': 'While channeling, you are immune to crowd control but cannot move or cancel the effect once '
                     'begun.',
            'trigger_spell': 803546, 'metric': 'aura', 'fields': {'spell': 803546}, 'before_expected': 0,
            'expected': 1, 'target': 'caster', 'measure_actor': 'caster', 'select_dummy': True, 'learn': [803546],
            'cast_in_before': False, 'wait_ms': 3000, **changes}


OPTION = {'spell': 803546, 'ms': 2000}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CancelAuraAfterTests(unittest.TestCase):
    def test_the_treatment_cast_is_followed_by_the_cancel_and_the_rest_of_the_wait(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(24),
                                                     channel_entry(cancel_aura_after_ms=OPTION))
        run.validate(scenario)
        steps = scenario['steps']
        cast = next(index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == 803546)
        self.assertEqual(steps[cast + 1:cast + 4],
                         [{'action': 'wait', 'label': 'before the cancel', 'ms': 2000},
                          {'action': 'cancel_aura', 'actor': 'caster', 'spell': 803546},
                          {'action': 'wait', 'ms': 1000}])
        self.assertEqual(sum(step['action'] == 'cancel_aura' for step in steps), 1)
        self.assertEqual(expectation.model['cancel_aura_after_ms'], OPTION)
        self.assertIn('2000 ms after the cast of 803546', scenario['contract'])

    def test_a_cast_in_the_control_phase_is_not_cancelled(self):
        scenario, _ = behaviour_scenario(load_fixture_class_file(24),
                                         channel_entry(cancel_aura_after_ms=OPTION, cast_in_before=True,
                                                       before_expected=1))
        steps = scenario['steps']
        self.assertEqual(sum(step['action'] == 'cast' and step['spell'] == 803546 for step in steps), 2)
        self.assertEqual(sum(step['action'] == 'cancel_aura' for step in steps), 1)

    def test_without_the_option_nothing_is_cancelled(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(24), channel_entry())
        self.assertFalse(any(step['action'] == 'cancel_aura' for step in scenario['steps']))
        self.assertIn({'action': 'wait', 'ms': 3000}, scenario['steps'])
        self.assertNotIn('cancel_aura_after_ms', expectation.model)

    def test_a_malformed_or_badly_timed_option_is_refused(self):
        for raw in ({'spell': 803546, 'ms': 3000}, {'spell': 803546, 'ms': 0}, {'spell': 0, 'ms': 2000},
                    {'spell': -1, 'ms': 2000}, {'spell': 803546.0, 'ms': 2000}, {'spell': True, 'ms': 2000},
                    {'spell': 803546}, {'spell': 803546, 'ms': 2000, 'actor': 'caster'}, 803546):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(24), channel_entry(cancel_aura_after_ms=raw))

    def test_a_second_after_trigger_timing_is_refused(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(24), channel_entry(
                cancel_aura_after_ms=OPTION, relocate_during_wait={'every_ms': 500, 'count': 2, 'dy': 1.5}))


if __name__ == '__main__':
    unittest.main()
