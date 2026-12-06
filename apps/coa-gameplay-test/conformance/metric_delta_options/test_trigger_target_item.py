from pathlib import Path
import re
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
sys.path.insert(0, str(Path(__file__).resolve().parents[2]))

from behaviours import behaviour_scenario
from coverage import metric_evidence, state_promises
from profile import DBC_DIR, load_class_file
import run

WEIGHTED_REINFORCEMENT = 653277
SHIELD = 17190


def reinforcement_entry(**changes) -> dict:
    return {'kind': 'metric_delta', 'spell': WEIGHTED_REINFORCEMENT, 'name': 'Weighted Reinforcement',
            'label_suffix': 'shield_enchant', 'quote': 'Reinforce your shield with heavy alloys,',
            'trigger_spell': WEIGHTED_REINFORCEMENT, 'trigger_target_item': SHIELD, 'cast_in_before': False,
            'target': 'caster', 'metric': 'item_enchantment', 'fields': {'item': SHIELD, 'slot': 1},
            'before_expected': 0, 'expected': 1017, 'tolerance': 0, 'wait_ms': 3600, 'expire_ms': 500, **changes}


def trigger_casts(scenario: dict) -> list[dict]:
    return [step for step in scenario['steps']
            if step['action'] == 'cast' and step['spell'] == WEIGHTED_REINFORCEMENT]


class TriggerTargetItemRowTests(unittest.TestCase):
    def test_the_enchantment_read_is_state_promised_by_the_reinforcement(self):
        self.assertEqual(metric_evidence()['item_enchantment'], 'state')
        self.assertIn('enchant', state_promises()['item_enchantment'])

    def test_the_enchantment_duration_read_is_state_promised_by_an_hour(self):
        self.assertEqual(metric_evidence()['item_enchantment_duration'], 'state')
        for words in ('for 1 hour', 'Lasts 1 hr.'):
            with self.subTest(words=words):
                self.assertRegex(words, rf"\b(?:{state_promises()['item_enchantment_duration']})\b")
        self.assertRegex('Engrave a fire rune onto your weapon',
                         re.compile(rf"\b(?:{state_promises()['item_enchantment']})\b", re.IGNORECASE))


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class TriggerTargetItemTests(unittest.TestCase):
    def test_the_trigger_is_cast_at_the_item_instead_of_a_unit(self):
        scenario, _ = behaviour_scenario(load_class_file(18), reinforcement_entry())
        run.validate(scenario, run.SIMULATED_CLOCK)
        [cast] = trigger_casts(scenario)
        self.assertEqual(cast['target_item'], SHIELD)
        self.assertNotIn('target', cast)
        self.assertIn(f'targets the carried item {SHIELD}', scenario['contract'])

    def test_without_the_option_the_trigger_is_cast_at_the_unit(self):
        entry = {key: value for key, value in reinforcement_entry().items() if key != 'trigger_target_item'}
        with_item, _ = behaviour_scenario(load_class_file(18), reinforcement_entry())
        without, _ = behaviour_scenario(load_class_file(18), entry)
        [cast] = trigger_casts(without)
        self.assertEqual(cast['target'], 'caster')
        self.assertNotIn('target_item', cast)
        retargeted = [{**{key: value for key, value in step.items() if key != 'target'}, 'target_item': SHIELD}
                      if step in trigger_casts(without) else step for step in without['steps']]
        self.assertEqual(with_item['steps'], retargeted)

    def test_the_duration_read_names_the_item_and_its_enchantment_slot(self):
        entry = reinforcement_entry(metric='item_enchantment_duration', expected=3597000, tolerance=1000)
        scenario, _ = behaviour_scenario(load_class_file(18), entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        reads = [step for step in scenario['steps'] if step.get('metric') == 'item_enchantment_duration']
        self.assertEqual(len(reads), 2)
        for read in reads:
            self.assertEqual((read['item'], read['slot']), (SHIELD, 1))
        without_slot = {**scenario, 'steps': [{key: value for key, value in step.items() if key != 'slot'}
                                              if step in reads else step for step in scenario['steps']]}
        with self.assertRaisesRegex(ValueError, 'slot'):
            run.validate(without_slot, run.SIMULATED_CLOCK)

    def test_refused_inputs(self):
        for changes in ({'trigger_target_item': 0}, {'trigger_target_item': True},
                        {'trigger_target_item': '17190'}, {'target': 'dummy'},
                        {'trigger_item': SHIELD, 'setup_only_after': True, 'setup_casts': [WEIGHTED_REINFORCEMENT]}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(18), reinforcement_entry(**changes))


if __name__ == '__main__':
    unittest.main()
