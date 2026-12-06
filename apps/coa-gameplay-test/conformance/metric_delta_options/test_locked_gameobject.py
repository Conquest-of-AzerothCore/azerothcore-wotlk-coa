import json
import unittest
from pathlib import Path

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR
import run
from test_behaviours import FakeRun, base_verdict

PICK_LOCK = 804154
DOOR = 150137
CHEST = 75297


def class_file() -> dict:
    return json.load(open(Path(__file__).resolve().parents[1] / 'classes' / 'tinker.json'))


def entry(variant: str, **changes) -> dict:
    base = next(item for item in class_file()['behaviours']
                if item['spell'] == PICK_LOCK and item.get('variant') == variant)
    return {**base, **changes}


def indexes(steps: list[dict], **fields) -> list[int]:
    return [index for index, step in enumerate(steps) if all(step.get(key) == value for key, value in fields.items())]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class LockedGameobjectTests(unittest.TestCase):
    def build(self, variant: str, **changes):
        return behaviour_scenario(class_file(), entry(variant, **changes))

    def test_the_object_is_summoned_before_the_control_and_the_cast_targets_it(self):
        for variant, gameobject in (('pick_lock_door', DOOR), ('pick_lock_chest', CHEST)):
            with self.subTest(variant=variant):
                scenario, [expectation] = self.build(variant)
                steps = run.validate(scenario)['steps']
                summons = indexes(steps, action='summon_gameobject', entry=gameobject)
                casts = indexes(steps, action='cast', spell=PICK_LOCK)
                before = indexes(steps, label=expectation.model['before_label'])
                after = indexes(steps, label=expectation.model['after_label'])
                self.assertEqual(len(summons), 1)
                self.assertEqual(len(casts), 1)
                self.assertEqual(steps[casts[0]]['target_gameobject'], gameobject)
                self.assertNotIn('target', steps[casts[0]])
                self.assertTrue(summons[0] < before[0] < casts[0] < after[0])

    def test_the_door_reads_its_own_state(self):
        scenario, _ = self.build('pick_lock_door')
        reads = [step for step in scenario['steps'] if step.get('metric') == 'nearby_gameobject_state']
        self.assertEqual([step['entry'] for step in reads], [DOOR, DOOR])

    def test_without_the_option_nothing_is_summoned(self):
        option_free = {key: value for key, value in entry('pick_lock_chest').items() if key != 'locked_gameobject'}
        scenario, _ = behaviour_scenario(class_file(), option_free)
        self.assertFalse(indexes(scenario['steps'], action='summon_gameobject'))
        self.assertFalse([step for step in scenario['steps'] if 'target_gameobject' in step])

    def test_malformed_options_are_refused(self):
        for option in ({}, {'entry': CHEST}, {'entry': 0, 'distance': 3}, {'entry': True, 'distance': 3},
                       {'entry': CHEST, 'distance': 0}, {'entry': CHEST, 'distance': 30},
                       {'entry': CHEST, 'distance': '3'}, {'entry': CHEST, 'distance': 3, 'source': 'x'}, CHEST):
            with self.subTest(option=option), self.assertRaises(ValueError):
                self.build('pick_lock_chest', locked_gameobject=option)
        for variant, changes in (('pick_lock_chest', {'metric': 'item_count', 'fields': {'item': 1}}),
                                 ('pick_lock_chest', {'trigger_only_after': False}),
                                 ('pick_lock_chest', {'target': 'dummy'}),
                                 ('pick_lock_chest', {'locked_item': {'item': 5760}}),
                                 ('pick_lock_door', {'fields': {'entry': CHEST}}),
                                 ('pick_lock_door', {'fields': {}})):
            with self.subTest(variant=variant, changes=changes), self.assertRaises(ValueError):
                self.build(variant, **changes)

    def judged(self, variant: str, before, after):
        _, [expectation] = self.build(variant)
        values = {expectation.model['before_label']: before, expectation.model['after_label']: after}
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_seeded_door_opened_only_after_the_cast_is_ok(self):
        self.assertEqual(self.judged('pick_lock_door', 1.0, 0.0).status, 'ok')

    def test_seeded_chest_looted_only_after_the_cast_is_ok(self):
        self.assertEqual(self.judged('pick_lock_chest', 0.0, 1.0).status, 'ok')
        self.assertEqual(self.judged('pick_lock_chest', 0.0, 5.0).status, 'ok')

    def test_mutant_door_left_locked_or_already_open_alerts(self):
        self.assertEqual(self.judged('pick_lock_door', 1.0, 1.0).status, 'alert')
        self.assertEqual(self.judged('pick_lock_door', 0.0, 0.0).status, 'alert')

    def test_mutant_chest_left_locked_or_open_without_the_cast_alerts(self):
        self.assertEqual(self.judged('pick_lock_chest', 0.0, 0.0).status, 'alert')
        self.assertEqual(self.judged('pick_lock_chest', 5.0, 5.0).status, 'alert')


if __name__ == '__main__':
    unittest.main()
