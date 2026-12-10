import sys
import unittest
from pathlib import Path

from behaviours import behaviour_scenario
from profile import DBC_DIR, load_class_file

sys.path.append(str(Path(__file__).resolve().parents[1]))
import run

BARBARIAN_CLASS_ID = 12
FROZEN_TANKARD = 807809
SMASH = 501034
ARM = {'auras': [[823764, 1], [705213, 1]], 'target_aura_amounts': [[673, 0, 5000]], 'learn': [705216]}
STUN_FROZEN = {'kind': 'hit_ratio', 'spell': FROZEN_TANKARD, 'quote': 'Stunned enemies are considered Frozen.',
               'observe_spell': SMASH, 'critical': False, 'trials': 4, 'name': 'Frozen Tankard (seeded)',
               'label_suffix': 'stun_frozen', 'expected': 2.00509, 'clear_target_diminishing': True,
               'control': ARM, 'treatment': {**ARM, 'casts': [{'spell': FROZEN_TANKARD, 'target': 'dummy'}]}}


def without_clear(entry: dict) -> dict:
    return {key: value for key, value in entry.items() if key != 'clear_target_diminishing'}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ClearTargetDiminishingTests(unittest.TestCase):
    def built(self, entry: dict):
        return behaviour_scenario(load_class_file(BARBARIAN_CLASS_ID), entry)

    def test_the_dummy_diminishing_returns_are_cleared_before_every_trial_casts(self):
        scenario, _ = self.built(STUN_FROZEN)
        run.validate(scenario)
        steps = scenario['steps']
        clears = [index for index, step in enumerate(steps) if step['action'] == 'clear_diminishing']
        stuns = [index for index, step in enumerate(steps) if step['action'] == 'cast'
                 and step['spell'] == FROZEN_TANKARD]
        smashes = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == SMASH]
        self.assertEqual(len(clears), len(smashes))
        self.assertEqual(len(clears), 2 * STUN_FROZEN['trials'])
        self.assertEqual({(steps[index]['actor'], steps[index]['target']) for index in clears}, {('caster', 'dummy')})
        treatment = clears[STUN_FROZEN['trials']:]
        for clear, stun, smash in zip(treatment, stuns, smashes[STUN_FROZEN['trials']:]):
            self.assertLess(clear, stun)
            self.assertLess(stun, smash)
        for clear, smash in zip(clears, smashes):
            self.assertLess(clear, smash)
        self.assertIn('the diminishing returns of dummy are cleared', scenario['contract'])

    def test_without_the_option_the_scenario_is_the_plain_one_plus_the_clears(self):
        scenario, [expectation] = self.built(STUN_FROZEN)
        plain, [plain_expectation] = self.built(without_clear(STUN_FROZEN))
        self.assertFalse([step for step in plain['steps'] if step['action'] == 'clear_diminishing'])
        self.assertEqual([step for step in scenario['steps'] if step['action'] != 'clear_diminishing'],
                         plain['steps'])
        self.assertNotIn('clear_diminishing', plain['contract'])
        self.assertEqual(expectation.model['reads'], plain_expectation.model['reads'])

    def test_the_option_is_refused_outside_its_shape(self):
        for raw in (1, 'yes', None):
            with self.subTest(raw=raw), self.assertRaisesRegex(ValueError, 'clear_target_diminishing'):
                self.built({**STUN_FROZEN, 'clear_target_diminishing': raw})
        with self.assertRaisesRegex(ValueError, 'clear_target_diminishing'):
            self.built({**STUN_FROZEN, 'target': 'caster'})


if __name__ == '__main__':
    unittest.main()
