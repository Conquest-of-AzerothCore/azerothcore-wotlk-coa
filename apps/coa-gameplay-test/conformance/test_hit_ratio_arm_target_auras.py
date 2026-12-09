import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, load_class_file
import run

STORMBRINGER_CLASS_ID = 16
SHOCK = 504634
FLURRY = 707543
FLURRY_DEBUFF = 807464
TRIALS = 6


def debuff_entry(**changes) -> dict:
    return {'spell': FLURRY, 'name': 'Flurry (Magic damage taken by the target)', 'kind': 'hit_ratio',
            'label_suffix': 'debuff_damage', 'quote': 'increasing their Magic damage taken by $807464s2%',
            'expected': 1.02, 'observe_spell': SHOCK, 'cast_power': 1535, 'critical': False, 'trials': TRIALS,
            'control': {'auras': [[823764, 1]]},
            'treatment': {'auras': [[823764, 1]], 'target_auras': [[FLURRY_DEBUFF, 1]]}, **changes}


def indexes(steps: list[dict], **match) -> list[int]:
    return [index for index, step in enumerate(steps) if all(step.get(key) == value for key, value in match.items())]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ArmTargetAurasTests(unittest.TestCase):
    def built(self, entry: dict):
        return behaviour_scenario(load_class_file(STORMBRINGER_CLASS_ID), entry)

    def test_only_the_treatment_arm_holds_the_aura_on_the_dummy_before_every_observed_cast(self):
        scenario, _ = self.built(debuff_entry())
        steps = run.validate(scenario)['steps']
        held = indexes(steps, action='set_aura', spell=FLURRY_DEBUFF, stacks=1, target='dummy', caster='caster')
        removed = indexes(steps, action='set_aura', spell=FLURRY_DEBUFF, stacks=0, target='dummy', caster='caster')
        casts = indexes(steps, action='cast', spell=SHOCK, target='dummy')
        self.assertEqual(len(held), TRIALS)
        self.assertEqual(len(casts), 2 * TRIALS)
        self.assertTrue(all(index > casts[TRIALS - 1] for index in held))
        for aura, cast in zip(held, casts[TRIALS:]):
            self.assertLess(aura, cast)
        self.assertEqual(len(removed), 1)
        self.assertGreater(removed[0], held[-1])
        self.assertIn('the arm fixture auras [spell, stacks] [] / [[807464, 1]] are set on the dummy',
                      scenario['contract'])

    def test_a_control_arm_can_hold_one_too_and_both_are_removed_after_their_arm(self):
        entry = debuff_entry(control={'auras': [[823764, 1]], 'target_auras': [[FLURRY_DEBUFF, 1]]})
        scenario, _ = self.built(entry)
        steps = run.validate(scenario)['steps']
        self.assertEqual(len(indexes(steps, action='set_aura', spell=FLURRY_DEBUFF, stacks=1)), 2 * TRIALS)
        self.assertEqual(len(indexes(steps, action='set_aura', spell=FLURRY_DEBUFF, stacks=0)), 2)

    def test_an_entry_level_fixture_and_an_arm_fixture_both_apply(self):
        entry = debuff_entry(target_auras=[[807465, 1]])
        scenario, _ = self.built(entry)
        steps = run.validate(scenario)['steps']
        self.assertEqual(len(indexes(steps, action='set_aura', spell=807465, stacks=1)), 2 * TRIALS)
        self.assertEqual(len(indexes(steps, action='set_aura', spell=FLURRY_DEBUFF, stacks=1)), TRIALS)

    def test_a_bad_arm_fixture_or_a_caster_target_is_refused(self):
        for bad in (debuff_entry(treatment={'auras': [[823764, 1]], 'target_auras': [[FLURRY_DEBUFF, 0]]}),
                    debuff_entry(treatment={'auras': [[823764, 1]], 'target_auras': [[FLURRY_DEBUFF, 256]]}),
                    debuff_entry(treatment={'auras': [[823764, 1]], 'target_auras': [[0, 1]]}),
                    debuff_entry(treatment={'auras': [[823764, 1]],
                                            'target_auras': [[FLURRY_DEBUFF, 1], [FLURRY_DEBUFF, 2]]}),
                    debuff_entry(target='caster')):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                self.built(bad)

    def test_without_an_arm_fixture_the_scenario_is_unchanged(self):
        scenario, _ = self.built(debuff_entry(treatment={'auras': [[823764, 1]]}))
        self.assertEqual(indexes(scenario['steps'], spell=FLURRY_DEBUFF), [])
        self.assertNotIn('the arm fixture auras [spell, stacks]', scenario['contract'])


if __name__ == '__main__':
    unittest.main()
