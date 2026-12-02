import unittest

from profile import DBC_DIR, load_fixture_class_file
from triggers import (cooldown_trial_label, cooldown_trial_steps, cooldown_trigger_rule, cooldown_trigger_scenario,
                      checked_cooldown_entry, trigger_plan)
import run

LIBRAM_OF_ZEAL = 801466
HOLY_CLEAVE = 801445
RIGHTEOUS_UPHEAVAL = 572027
STOP = {'action': 'stop_attack', 'actor': 'caster'}


def zeal_entry(**changes) -> dict:
    class_file = load_fixture_class_file(19)
    entry = next(entry for entry in class_file['triggers']
                 if entry['aura'] == LIBRAM_OF_ZEAL and entry.get('kind') == 'cooldown_delta')
    return class_file, {**entry, **changes}


def label_index(steps: list[dict], moment: str, index: int = 0) -> int:
    label = cooldown_trial_label(LIBRAM_OF_ZEAL, 'measured', index, moment)
    return next(position for position, step in enumerate(steps) if step.get('label') == label)


def cast_index(steps: list[dict], spell: int, start: int = 0) -> int:
    return next(position for position in range(start, len(steps))
                if steps[position]['action'] == 'cast' and steps[position]['spell'] == spell)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CooldownTrialStopAttackTests(unittest.TestCase):
    def test_without_the_key_no_auto_attack_is_stopped(self):
        class_file, entry = zeal_entry()
        self.assertNotIn(STOP, cooldown_trial_steps(class_file, entry, 2, 'measured'))
        self.assertNotIn('auto attack', cooldown_trigger_rule(entry))

    def test_the_auto_attack_stops_after_each_cast_before_each_read(self):
        class_file, entry = zeal_entry(stop_attack=True)
        steps = cooldown_trial_steps(class_file, entry, 2, 'measured')
        self.assertEqual(steps.count(STOP), 4)
        for index in range(2):
            before, after = label_index(steps, 'before', index), label_index(steps, 'after', index)
            observe = cast_index(steps, RIGHTEOUS_UPHEAVAL, label_index(steps, 'after', index - 1) if index else 0)
            trigger = cast_index(steps, HOLY_CLEAVE, before)
            self.assertEqual(steps[observe + 1:before], [{'action': 'wait', 'ms': 0}, STOP])
            self.assertEqual(steps[trigger + 1:after], [{'action': 'wait', 'ms': 0}, STOP])

    def test_the_other_steps_the_plan_and_the_reads_are_unchanged(self):
        class_file, plain = zeal_entry()
        _, stopped = zeal_entry(stop_attack=True)
        steps = cooldown_trial_steps(class_file, stopped, 3, 'baseline')
        self.assertEqual([step for step in steps if step != STOP],
                         cooldown_trial_steps(class_file, plain, 3, 'baseline'))
        self.assertEqual(trigger_plan(class_file, stopped), trigger_plan(class_file, plain))
        plain_scenario, [plain_expectation] = cooldown_trigger_scenario(class_file, plain)
        scenario, [expectation] = cooldown_trigger_scenario(class_file, stopped)
        run.validate(scenario, run.SIMULATED_CLOCK)
        self.assertEqual(expectation.model, plain_expectation.model)
        self.assertEqual(expectation.label, plain_expectation.label)
        self.assertEqual(scenario['timeout_ms'], plain_scenario['timeout_ms'])
        self.assertIn(f'the auto attack is stopped right after each cast of {RIGHTEOUS_UPHEAVAL} and {HOLY_CLEAVE}',
                      expectation.rule)

    def test_the_key_is_a_boolean_on_a_cast_trigger(self):
        _, entry = zeal_entry(stop_attack='yes')
        with self.assertRaisesRegex(ValueError, 'stop_attack'):
            checked_cooldown_entry(entry)
        _, entry = zeal_entry(stop_attack=True, trigger={'action': 'minion', 'spell': HOLY_CLEAVE, 'entry': 1})
        with self.assertRaisesRegex(ValueError, 'stop_attack'):
            checked_cooldown_entry(entry)


if __name__ == '__main__':
    unittest.main()
