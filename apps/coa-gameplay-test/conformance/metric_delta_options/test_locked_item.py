import json
import unittest
from pathlib import Path

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR
import run
from test_behaviours import FakeRun, base_verdict

LOCKBOX = 5760


def class_file() -> dict:
    return json.load(open(Path(__file__).resolve().parents[1] / 'classes' / 'tinker.json'))


def entry(**changes) -> dict:
    base = next(item for item in class_file()['behaviours']
                if item['spell'] == 804154 and item.get('label_suffix') == 'pick_lock')
    return {**base, **changes}


def indexes(steps: list[dict], **fields) -> list[int]:
    return [index for index, step in enumerate(steps) if all(step.get(key) == value for key, value in fields.items())]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class LockedItemTests(unittest.TestCase):
    def build(self, **changes):
        return behaviour_scenario(class_file(), entry(**changes))

    def test_the_cast_targets_the_granted_item_and_each_read_opens_it_first(self):
        scenario, [expectation] = self.build()
        steps = run.validate(scenario)['steps']
        granted = indexes(steps, action='add_item', item=LOCKBOX)
        casts = indexes(steps, action='cast', spell=804154)
        opens = indexes(steps, action='open_item', item=LOCKBOX)
        reads = [index for index, step in enumerate(steps)
                 if step.get('label') in (expectation.model['before_label'], expectation.model['after_label'])]
        self.assertEqual(len(granted), 1)
        self.assertEqual(len(casts), 1)
        self.assertEqual(steps[casts[0]]['target_item'], LOCKBOX)
        self.assertNotIn('target', steps[casts[0]])
        self.assertEqual(opens, [read - 1 for read in reads])
        self.assertTrue(granted[0] < opens[0] < casts[0] < opens[1])

    def test_without_the_option_nothing_is_opened(self):
        entry_without = {key: value for key, value in entry().items() if key != 'locked_item'}
        scenario, _ = behaviour_scenario(class_file(), entry_without)
        self.assertFalse(indexes(scenario['steps'], action='open_item'))
        self.assertFalse([step for step in scenario['steps'] if 'target_item' in step])

    def test_malformed_options_are_refused(self):
        for option in ({}, {'item': 0}, {'item': True}, {'item': LOCKBOX, 'source': 'x'}, LOCKBOX):
            with self.subTest(option=option), self.assertRaises(ValueError):
                self.build(locked_item=option)
        for changes in ({'metric': 'item_count', 'fields': {'item': LOCKBOX}}, {'trigger_only_after': False},
                        {'target': 'dummy'}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.build(**changes)

    def judged(self, before, after):
        _, [expectation] = self.build()
        values = {expectation.model['before_label']: before, expectation.model['after_label']: after}
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_opened_only_after_the_cast(self):
        self.assertEqual(self.judged(0.0, 1.0).status, 'ok')
        self.assertEqual(self.judged(0.0, 3.0).status, 'ok')

    def test_seeded_mutants_alert(self):
        self.assertEqual(self.judged(0.0, 0.0).status, 'alert')
        self.assertEqual(self.judged(1.0, 1.0).status, 'alert')


if __name__ == '__main__':
    unittest.main()
