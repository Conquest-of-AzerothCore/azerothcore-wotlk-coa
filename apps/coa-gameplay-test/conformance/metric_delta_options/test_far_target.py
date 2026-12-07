import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, for_entry, load_class_file
import run

SPECTRAL_SCYTHE, SOUL_STRIKE, SCYTHE_SWEEP, SCYTHE, REAPED_SOUL = 500484, 500646, 500489, 250305, 500363
FAR_TARGET = {'dx': -45, 'moves': [-20, -20, -2]}


def scythe_entry(**changes) -> dict:
    entry = {'spell': SPECTRAL_SCYTHE, 'kind': 'metric_delta',
             'quote': 'Striking enemies with Soul Strike causes the Spectral Scythe to attack that enemy',
             'name': 'Spectral Scythe (follows the Soul Strike target)', 'variant': 'follows_strike',
             'label_suffix': 'follows_strike', 'trigger_spell': SOUL_STRIKE, 'target': 'dummy',
             'setup_casts': [SPECTRAL_SCYTHE], 'cast_in_before': False, 'measure_actor': 'caster',
             'metric': 'spell_damage_count',
             'fields': {'spell': SCYTHE_SWEEP, 'caster_entry': SCYTHE, 'target': 'far'},
             'phase_auras': [[REAPED_SOUL, 3, 'caster', 'caster']],
             'before_expected': 0, 'expected': 1, 'wait_ms': 10000, 'expire_ms': 500,
             'far_target': FAR_TARGET, **changes}
    return {key: value for key, value in entry.items() if value is not None}


def scenario_of(entry: dict) -> tuple[dict, list]:
    return behaviour_scenario(for_entry(load_class_file(30), entry['spell'], 'Harvest'), entry)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class FarTargetTests(unittest.TestCase):
    def test_the_one_trigger_cast_follows_chained_moves_and_targets_the_far_creature(self):
        scenario, [expectation] = scenario_of(scythe_entry())
        steps = run.validate(scenario)['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == SOUL_STRIKE]
        self.assertEqual(len(casts), 1)
        self.assertEqual(steps[casts[0]]['target'], 'far')
        moves = [step['dx'] for step in steps[casts[0] - 3:casts[0]] if step['action'] == 'relocate']
        self.assertEqual(moves, [-20, -20, -2])
        far = next(creature for creature in scenario['creatures'] if creature['id'] == 'far')
        self.assertEqual((far['dx'], far['dy'], far['stationary']), (-45, 0, True))
        self.assertNotIn('distance', far)
        self.assertTrue(any(step['action'] == 'cast' and step['spell'] == SPECTRAL_SCYTHE
                            and step.get('target') == 'dummy' for step in steps))
        self.assertIn('A second stationary creature, the far one', scenario['contract'])
        self.assertEqual(expectation.model['far_target'], {'dx': -45.0, 'moves': [-20.0, -20.0, -2.0]})

    def test_without_the_option_nothing_moves_and_no_far_creature_is_spawned(self):
        scenario, [expectation] = scenario_of(scythe_entry(far_target=None, fields={'spell': SCYTHE_SWEEP}))
        self.assertFalse(any(creature['id'] == 'far' for creature in scenario['creatures']))
        self.assertFalse(any(step['action'] == 'relocate' for step in scenario['steps']))
        self.assertNotIn('far_target', expectation.model)

    def test_the_far_target_needs_one_trigger_cast(self):
        with self.assertRaisesRegex(ValueError, 'exactly one cast'):
            scenario_of(scythe_entry(cast_in_before=True))

    def test_the_far_target_turns_a_cast_at_the_dummy(self):
        with self.assertRaises(ValueError):
            scenario_of(scythe_entry(target='caster'))

    def test_a_far_target_has_short_moves_toward_it_that_end_within_reach(self):
        for raw in ({'dx': -45, 'moves': [-25, -18]}, {'dx': -45, 'moves': [-20, -15]},
                    {'dx': -45, 'moves': [20, 20, 2]}, {'dx': -45, 'moves': []}, {'dx': 0, 'moves': [-2]},
                    {'dx': -120, 'moves': [-20]}, {'dx': -45, 'moves': [-20, -20, -2], 'entry': 0},
                    {'dx': -45}, {'dx': True, 'moves': [-1]}, {'dx': -45, 'moves': [-20, -20, -2], 'dy': 1},
                    {'dx': -45, 'moves': [-20, -15], 'reach': 5}, {'dx': -45, 'moves': [-20], 'reach': 41},
                    {'dx': -45, 'moves': [-20, -15], 'reach': 9}, {'dx': -45, 'moves': [-20, -20], 'reach': True}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                scenario_of(scythe_entry(far_target=raw))

    def test_a_reach_lets_a_ranged_trigger_end_farther_than_five_yards(self):
        scenario, [expectation] = scenario_of(scythe_entry(far_target={'dx': -45, 'moves': [-20, -15], 'reach': 10}))
        steps = run.validate(scenario)['steps']
        cast = next(index for index, step in enumerate(steps)
                    if step['action'] == 'cast' and step['spell'] == SOUL_STRIKE)
        self.assertEqual([step['dx'] for step in steps[cast - 2:cast]], [-20, -15])
        self.assertIn('10 yd short of the far creature', scenario['contract'])
        self.assertEqual(expectation.model['far_target'], {'dx': -45.0, 'moves': [-20.0, -15.0], 'reach': 10.0})
