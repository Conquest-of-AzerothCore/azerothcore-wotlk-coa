import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, load_class_file, load_fixture_class_file
import run


def share_entry(**changes) -> dict:
    return {'spell': 92084, 'name': "Puppeteer's Threads (the released share)", 'kind': 'metric_delta',
            'label_suffix': 'stored_share',
            'quote': "Damaging abilities now leave behind Puppeteer's Threads on enemies for $572836d.",
            'trigger_spell': 807037, 'target': 'dummy', 'measure_actor': 'caster', 'metric': 'spell_damage_total',
            'fields': {'spell': 572837, 'target': 'dummy'}, 'cast_power': 1400, 'before_expected': 0,
            'expected': 0.15, 'tolerance': 0.0002, 'wait_ms': 12600, 'expire_ms': 500,
            'ratio_to_metric': {'metric': 'spell_damage_total', 'fields': {'spell': 807037, 'target': 'dummy'}},
            'phase_since': True, **changes}


STORMBRINGER_CLASS_ID = 16
STORM_ALERT = 707905


def second_alert_entry() -> dict:
    return {'spell': 807233, 'name': 'Predictable Weather (a later Storm Alert is not instant)', 'kind': 'metric_delta',
            'label_suffix': 'second_not_instant',
            'quote': 'Every 30 sec, your next Storm Alert or Torrential Wrath is instant cast.',
            'trigger_spell': STORM_ALERT, 'gate_spell': 807233, 'setup_only_after': True, 'setup_casts': [STORM_ALERT],
            'setup_wait_ms': 2200, 'target': 'dummy', 'measure_actor': 'caster', 'metric': 'spell_go_count',
            'fields': {'spell': STORM_ALERT}, 'before_expected': 1, 'expected': 0, 'tolerance': 0, 'wait_ms': 600,
            'expire_ms': 1200, 'phase_since': True}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class PhaseSinceTests(unittest.TestCase):
    def test_each_reading_and_base_is_relative_to_its_phase_trigger(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), share_entry())
        run.validate(scenario)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == 807037]
        self.assertEqual(len(casts), 2)
        for cast, phase in zip(casts, ('before', 'after')):
            snapshots = [step['save_as'] for step in steps[cast - 2:cast] if step['action'] == 'snapshot']
            self.assertEqual(snapshots, [f'since_{phase}', f'since_{phase}_base'])
        labels = [step.get('label') for step in steps]
        for moment in ('before', 'after'):
            label = expectation.model[f'{moment}_label']
            self.assertEqual(steps[labels.index(label)]['relative_to'], f'since_{moment}')
            self.assertEqual(steps[labels.index(f'{label} ratio base')]['relative_to'], f'since_{moment}_base')
        self.assertIn('counts only its own phase', scenario['contract'])

    def test_without_the_option_no_snapshot_is_taken(self):
        entry = {key: value for key, value in share_entry().items() if key != 'phase_since'}
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), entry)
        self.assertFalse(any(step['action'] == 'snapshot' or 'relative_to' in step for step in scenario['steps']))

    def test_refused_inputs(self):
        for changes in ({'phase_since': False}, {'phase_since': 1}, {'cast_in_before': False}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), share_entry(**changes))

    def test_a_setup_cast_repeating_the_trigger_stays_out_of_each_phase(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(STORMBRINGER_CLASS_ID), second_alert_entry())
        run.validate(scenario)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == STORM_ALERT]
        self.assertEqual(len(casts), 3)
        snapshots = [index for index, step in enumerate(steps) if step['action'] == 'snapshot']
        self.assertEqual(snapshots, [casts[0] - 1, casts[2] - 1])
        self.assertEqual([steps[index]['save_as'] for index in snapshots], ['since_before', 'since_after'])
        labels = [step.get('label') for step in steps]
        for moment in ('before', 'after'):
            self.assertEqual(steps[labels.index(expectation.model[f'{moment}_label'])]['relative_to'],
                             f'since_{moment}')
        self.assertIn('the setup cast\'s own events stay out', scenario['contract'])

    def test_without_a_repeating_setup_cast_the_first_trigger_cast_still_starts_each_phase(self):
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), share_entry())
        self.assertNotIn('setup cast repeats the trigger', scenario['contract'])


if __name__ == '__main__':
    unittest.main()
