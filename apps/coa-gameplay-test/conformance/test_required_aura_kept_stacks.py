import unittest
from unittest import mock

import behaviours
from behaviours import behaviour_scenario
from profile import CASTER, DBC_DIR, load_class_file
from pathlib import Path
import sys
from values import required_aura_steps, stacks_set_since_last_cast

sys.path.append(str(Path(__file__).resolve().parents[1]))
import run

SERRATED_SHOT = 575836
ADVANTAGE = 804329
FOCUS_AURA = 801345
ENTRY = {'spell': SERRATED_SHOT, 'name': 'Serrated Shot (ticks every 3 s)', 'kind': 'metric_delta',
         'variant': 'period', 'label_suffix': 'period', 'quote': 'repeating every $t1 sec',
         'trigger_spell': SERRATED_SHOT, 'target': 'dummy', 'dummy_distance': 15, 'cast_power': 100,
         'phase_auras': [[ADVANTAGE, 1, 'caster', 'caster']], 'metric': 'event_interval_median_ms',
         'fields': {'stream': 'spell_damage', 'spell': SERRATED_SHOT, 'target': 'dummy',
                    'since_spell': SERRATED_SHOT},
         'before_expected': 3000, 'expected': 3000, 'tolerance': 100, 'wait_ms': 7600, 'expire_ms': 8500}
STACKED = {**ENTRY, 'phase_auras': [[ADVANTAGE, 5, 'caster', 'caster']]}
AFTER_STACKED = {**ENTRY, 'after_auras': [[ADVANTAGE, 3, 'caster', 'caster']]}


def cast_stacks(steps: list[dict]) -> list[int | None]:
    result = []
    for index, step in enumerate(steps):
        if step['action'] == 'cast' and step['spell'] == SERRATED_SHOT:
            previous = [prior for prior in steps[:index]
                        if prior['action'] == 'set_aura' and prior['spell'] == ADVANTAGE]
            result.append(previous[-1]['stacks'] if previous else None)
    return result


class StacksSetSinceLastCastTests(unittest.TestCase):
    def aura(self, stacks: int, **extra) -> dict:
        return {'action': 'set_aura', 'actor': CASTER, 'spell': ADVANTAGE, 'stacks': stacks, **extra}

    def test_the_last_positive_stack_count_of_the_caster_aura_is_read(self):
        steps = [self.aura(1), {'action': 'wait', 'ms': 1}, self.aura(5)]
        self.assertEqual(stacks_set_since_last_cast(steps, ADVANTAGE), 5)

    def test_a_cast_closes_the_window_so_an_earlier_arm_does_not_leak(self):
        steps = [self.aura(5), {'action': 'cast', 'actor': CASTER, 'spell': SERRATED_SHOT}, {'action': 'wait', 'ms': 1}]
        self.assertIsNone(stacks_set_since_last_cast(steps, ADVANTAGE))

    def test_removal_other_spell_and_other_unit_are_not_a_stack_count(self):
        for steps in ([self.aura(0)], [{**self.aura(5), 'spell': FOCUS_AURA}], [self.aura(5, target='dummy')], []):
            with self.subTest(steps=steps):
                self.assertIsNone(stacks_set_since_last_cast(steps, ADVANTAGE))


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class RequiredAuraKeepsEntryStacksTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.class_file = load_class_file(21)

    def built(self, entry: dict) -> list[dict]:
        scenario, _ = behaviour_scenario(self.class_file, entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        return scenario['steps']

    def facts(self):
        from classes import dataset
        from tooltip import Records
        from values import facts_of
        return facts_of(Records(dataset(Path(DBC_DIR))), SERRATED_SHOT)

    def test_the_automatic_step_without_a_preceding_list_sets_one_stack(self):
        self.assertEqual(required_aura_steps(self.facts())[0]['stacks'], 1)
        self.assertEqual(required_aura_steps(self.facts(), [])[0]['stacks'], 1)

    def test_a_phase_aura_stack_count_survives_to_the_cast(self):
        self.assertEqual(set(cast_stacks(self.built(STACKED))), {5})

    def test_an_after_arm_keeps_its_stacks_and_the_before_arm_gets_one(self):
        stacks = cast_stacks(self.built({**AFTER_STACKED, 'phase_auras': []}))
        self.assertEqual(stacks, [1, 3])

    def test_a_phase_aura_set_after_an_after_aura_decides_the_count(self):
        self.assertEqual(cast_stacks(self.built(AFTER_STACKED)), [1, 1])

    def test_one_stack_entries_are_unchanged(self):
        self.assertEqual(set(cast_stacks(self.built(ENTRY))), {1})
        self.assertEqual(set(cast_stacks(self.built({**ENTRY, 'phase_auras': []}))), {1})

    def test_a_mutant_that_resets_the_stacks_to_one_fails_the_stack_check(self):
        def legacy(facts, preceding=None):
            return required_aura_steps(facts)
        with mock.patch.object(behaviours, 'required_aura_steps', legacy):
            mutated = cast_stacks(self.built(STACKED))
        self.assertEqual(set(mutated), {1})
        with self.assertRaises(AssertionError):
            self.assertEqual(set(mutated), {5})


WOODLAND_ARROW = 806448
HELD_WOODLAND = {'spell': WOODLAND_ARROW, 'name': 'Woodland Arrow (damage grows with Advantage: 2 stacks)',
                 'kind': 'hit_ratio', 'effect': 0, 'variant': 'advantage_damage', 'label_suffix': 'advantage_damage',
                 'quote': 'Damage and cooldown reduction increased for each stack of Advantage.', 'expected': 1.6,
                 'observe_spell': WOODLAND_ARROW, 'cast_power': 100, 'dummy_distance': 15,
                 'void_on_cast_failure': True, 'control': {'auras': []}, 'treatment': {'auras': [[ADVANTAGE, 2]]},
                 'critical': False, 'trials': 2, 'parts': 2,
                 'expected_source': 'Advantage 804329 Effect[2] aura 108, +30% per stack, two stacks make x1.6.'}


def woodland_cast_stacks(steps: list[dict]) -> list[int]:
    result = []
    for index, step in enumerate(steps):
        if step['action'] == 'cast' and step['spell'] == WOODLAND_ARROW:
            result.append([prior for prior in steps[:index]
                           if prior['action'] == 'set_aura' and prior['spell'] == ADVANTAGE][-1]['stacks'])
    return result


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class HitRatioKeepsArmStacksTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.class_file = load_class_file(21)

    def built(self, entry: dict) -> list[dict]:
        scenario, _ = behaviour_scenario(self.class_file, entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        return scenario['steps']

    def test_the_treatment_arm_casts_with_its_two_stacks_and_the_control_with_one(self):
        self.assertEqual(woodland_cast_stacks(self.built(HELD_WOODLAND)), [1, 1, 2, 2])

    def test_a_three_stack_arm_reaches_the_cast(self):
        entry = {**HELD_WOODLAND, 'treatment': {'auras': [[ADVANTAGE, 3]]}}
        self.assertEqual(woodland_cast_stacks(self.built(entry)), [1, 1, 3, 3])

    def test_an_arm_without_the_caster_aura_casts_with_one_stack(self):
        entry = {**HELD_WOODLAND, 'treatment': {'auras': [[FOCUS_AURA, 2]]}}
        self.assertEqual(woodland_cast_stacks(self.built(entry)), [1, 1, 1, 1])

    def test_a_mutant_that_resets_the_stacks_to_one_fails_the_stack_check(self):
        def legacy(facts, preceding=None):
            return required_aura_steps(facts)
        with mock.patch.object(behaviours, 'required_aura_steps', legacy):
            mutated = woodland_cast_stacks(self.built(HELD_WOODLAND))
        self.assertEqual(mutated, [1, 1, 1, 1])
        with self.assertRaises(AssertionError):
            self.assertEqual(mutated, [1, 1, 2, 2])


if __name__ == '__main__':
    unittest.main()
