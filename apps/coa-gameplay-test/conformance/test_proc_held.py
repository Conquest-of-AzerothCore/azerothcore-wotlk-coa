import copy
import unittest

from proc_critical import SUPPRESSOR
from proc_held import SUPPRESSION_REFRESH_MS
from procs import proc_scenario
from profile import DBC_DIR, load_class_file

HELD = {'spell': 805776, 'power': 1000, 'source': 'the condition the tooltip names, not the subject'}
UNCRITICAL = {'source': 'a critical swing bypasses the roll'}


def attack_entry(class_file: dict) -> dict:
    return next(copy.deepcopy(entry) for entry in class_file['procs'] if entry['aura'] == 574354)


def cast_entry(class_file: dict) -> dict:
    return next(copy.deepcopy(entry) for entry in class_file['procs']
                if entry['aura'] == 805776 and 'modifier_casts' in entry)


def steps_of(class_file: dict, entry: dict, part: int = 0) -> list[dict]:
    scenario, _ = proc_scenario(class_file, entry, part)
    return scenario['steps']


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class HeldCastTests(unittest.TestCase):
    def setUp(self):
        self.class_file = load_class_file(29)

    def test_the_held_spell_is_cast_for_real_before_the_baseline_swings_and_asserted_after_each_block(self):
        steps = steps_of(self.class_file, attack_entry(self.class_file))
        cast = next(index for index, step in enumerate(steps)
                    if step['action'] == 'cast' and step['spell'] == 805776)
        attack = next(index for index, step in enumerate(steps) if step['action'] == 'attack')
        learn = next(index for index, step in enumerate(steps) if step['action'] == 'learn' and step['spell'] == 574354)
        self.assertLess(cast, attack)
        self.assertLess(attack, learn)
        guards = [step for step in steps if step['action'] == 'assert' and step.get('spell') == 805776]
        self.assertEqual(len(guards), 2)
        self.assertTrue(all(step['min'] == 1 and step['metric'] == 'aura_stacks' for step in guards))

    def test_a_later_part_casts_the_held_spell_again_without_a_baseline(self):
        entry = attack_entry(self.class_file)
        del entry['uncritical_swings']
        steps = steps_of(self.class_file, entry, 1)
        self.assertEqual(sum(step['action'] == 'cast' and step['spell'] == 805776 for step in steps), 1)
        self.assertEqual(sum(step['action'] == 'attack' for step in steps), 1)

    def test_uncritical_swings_refresh_the_suppressor_and_assert_no_critical_swing(self):
        steps = steps_of(self.class_file, attack_entry(self.class_file), 1)
        attacks = [index for index, step in enumerate(steps) if step['action'] == 'attack']
        stops = [index for index, step in enumerate(steps) if step['action'] == 'stop_attack']
        self.assertEqual(len(attacks), len(stops))
        self.assertGreater(len(attacks), 1)
        waits = [step['ms'] for start, end in zip(attacks, stops) for step in steps[start:end]
                 if step['action'] == 'wait']
        self.assertEqual(len(waits), len(attacks))
        self.assertTrue(all(ms <= SUPPRESSION_REFRESH_MS for ms in waits))
        for start, end in zip(attacks, stops):
            self.assertFalse(any(step['action'] == 'set_aura' and step['spell'] == SUPPRESSOR
                                 for step in steps[start:end]))
        refreshes = [step for step in steps[:stops[-1]] if step['action'] == 'set_aura' and step['spell'] == SUPPRESSOR
                     and step['stacks'] == 1 and 'effect' not in step]
        self.assertEqual(len(refreshes), len(waits))
        crit = next(step for step in steps if step['action'] == 'assert' and step.get('critical') is True)
        self.assertEqual((crit['metric'], crit['max']), ('melee_damage_count', 0))

    def test_without_the_options_the_swings_are_one_wait_and_carry_no_guard(self):
        entry = attack_entry(self.class_file)
        del entry['held_casts'], entry['uncritical_swings']
        entry['baseline'] = False
        steps = steps_of(self.class_file, entry, 1)
        attack = next(index for index, step in enumerate(steps) if step['action'] == 'attack')
        self.assertEqual([step['action'] for step in steps[attack:attack + 3]], ['attack', 'wait', 'stop_attack'])
        self.assertFalse(any(step['action'] == 'assert' and 'SETUP' in step.get('label', '') for step in steps))

    def test_held_casts_and_uncritical_swings_are_refused_off_their_trigger(self):
        entry = cast_entry(self.class_file)
        for key, value in (('held_casts', [HELD]), ('uncritical_swings', UNCRITICAL)):
            with self.subTest(key=key), self.assertRaises(ValueError):
                steps_of(self.class_file, {**entry, key: value})
        with self.assertRaises(ValueError):
            steps_of(self.class_file, {**attack_entry(self.class_file), 'held_casts': [{'spell': 805776}]})
        with self.assertRaises(ValueError):
            steps_of(self.class_file, {**attack_entry(self.class_file),
                                       'held_casts': [{**HELD, 'spell': 574354}]})


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ModifierCastTests(unittest.TestCase):
    def setUp(self):
        self.class_file = load_class_file(29)

    def test_the_modifier_is_cast_before_each_block_and_asserted_held_after_it(self):
        steps = steps_of(self.class_file, cast_entry(self.class_file), 1)
        trigger = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == 502903]
        modifier = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == 804964]
        guards = [index for index, step in enumerate(steps)
                  if step['action'] == 'assert' and step.get('spell') == 804964]
        self.assertLess(modifier[0], trigger[0])
        self.assertGreater(len(modifier), 1)
        self.assertEqual(len(guards), len(modifier))
        self.assertGreater(guards[-1], trigger[-1])
        blocks = [sum(start < index < end for index in trigger) for start, end in zip(modifier, modifier[1:])]
        self.assertEqual(len(set(blocks)), 1)

    def test_the_baseline_part_casts_no_modifier_before_the_learn(self):
        steps = steps_of(self.class_file, cast_entry(self.class_file), 0)
        learn = next(index for index, step in enumerate(steps) if step['action'] == 'learn' and step['spell'] == 804964)
        self.assertFalse(any(step['action'] == 'cast' and step['spell'] == 804964 for step in steps[:learn]))

    def test_a_modifier_outside_the_chance_modifiers_or_without_power_is_refused(self):
        entry = cast_entry(self.class_file)
        with self.assertRaises(ValueError):
            steps_of(self.class_file, {**entry, 'modifier_casts': {**entry['modifier_casts'], 'spell': 805776}})
        with self.assertRaises(ValueError):
            steps_of(self.class_file, {**entry, 'modifier_casts': {'spell': 804964, 'source': 'x'}})
