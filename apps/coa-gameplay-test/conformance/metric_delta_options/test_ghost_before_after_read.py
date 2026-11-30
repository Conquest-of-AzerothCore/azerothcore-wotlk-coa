import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, for_entry, load_class_file
import run

SPIRIT_WALKER, UNDERWALK = 561082, 800797


def spirit_walker_entry(**changes) -> dict:
    entry = {'spell': SPIRIT_WALKER, 'kind': 'metric_delta', 'quote': 'Movement speed increased by',
             'name': 'Spirit Walker (ghost speed)', 'variant': 'ghost_speed', 'label_suffix': 'ghost_speed',
             'trigger_spell': UNDERWALK, 'target': 'caster', 'cast_in_before': False, 'measure_actor': 'caster',
             'metric': 'run_speed_rate', 'fields': {}, 'before_expected': 1.0, 'expected': 1.5,
             'ghost_before_after_read': True, **changes}
    return {key: value for key, value in entry.items() if value is not None}


def scenario_of(entry: dict) -> dict:
    scenario, _ = behaviour_scenario(for_entry(load_class_file(30), entry['spell'], 'Soul'), entry)
    return scenario


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class GhostBeforeAfterReadTests(unittest.TestCase):
    def test_the_caster_dies_and_releases_after_the_trigger_before_the_after_reading(self):
        scenario = scenario_of(spirit_walker_entry())
        run.validate(scenario)
        steps = scenario['steps']
        actions = [step['action'] for step in steps]
        labels = [step.get('label') for step in steps]
        before = labels.index(f'{SPIRIT_WALKER} run_speed_rate before')
        after = labels.index(f'{SPIRIT_WALKER} run_speed_rate after')
        die, release = actions.index('die'), actions.index('release_spirit')
        trigger = max(index for index, step in enumerate(steps)
                      if step['action'] == 'cast' and step['spell'] == UNDERWALK)
        self.assertEqual(actions.count('die'), 1)
        self.assertLess(before, trigger)
        self.assertEqual((die, release), (trigger + 1, trigger + 2))
        self.assertLess(release, after)
        self.assertEqual(after, len(steps) - 1)
        self.assertIn('releases its spirit', scenario['contract'])

    def test_without_the_option_nobody_dies(self):
        scenario = scenario_of(spirit_walker_entry(ghost_before_after_read=None))
        self.assertNotIn('die', [step['action'] for step in scenario['steps']])
        self.assertNotIn('releases its spirit', scenario['contract'])

    def test_the_option_reads_the_caster_last(self):
        for change in ({'ghost_before_after_read': 1}, {'measure_actor': 'dummy', 'target': 'dummy'},
                       {'fields': {'target': 'dummy'}}, {'target_casts': [475], 'target': 'dummy'}):
            with self.subTest(change=change), self.assertRaises(ValueError):
                scenario_of(spirit_walker_entry(**change))
