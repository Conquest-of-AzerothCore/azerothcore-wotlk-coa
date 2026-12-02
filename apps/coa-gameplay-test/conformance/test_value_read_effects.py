import unittest

from classes import ClassSpell
from profile import DBC_DIR, load_class_file
from values import VALUE_READ_EFFECTS_KEY, value_scenario

STARCALLER = 26
HUNTRESS_SHOT = 680589
STARFIRE_SHOT = 804469
STARFIRE_SHOT_VALUE = 801977


def spell(rank_id: int) -> ClassSpell:
    return ClassSpell(rank_id, str(rank_id), (rank_id,), rank_id, 1, False)


def reads(rank_id: int, *entries: dict) -> tuple[dict, list]:
    class_file = {**load_class_file(STARCALLER), VALUE_READ_EFFECTS_KEY: list(entries)}
    scenario, expectations, _ = value_scenario(class_file, spell(rank_id), rank_id)
    return scenario, expectations


def effect_reads(scenario: dict, label: str) -> list[tuple[int, int]]:
    return [(step['spell'], step['effect']) for step in scenario['steps']
            if step.get('label') == label and step.get('metric') == 'spell_effect_value']


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ValueReadEffectsTests(unittest.TestCase):
    def test_an_own_token_reads_the_listed_effect(self):
        _, plain = reads(HUNTRESS_SHOT)
        scenario, listed = reads(HUNTRESS_SHOT, {'spell': HUNTRESS_SHOT, 'token': [HUNTRESS_SHOT, 1],
                                                 'read': [HUNTRESS_SHOT, 0], 'reason': 'coefficients on effect 0'})
        self.assertIn('680589 effect_value e1 #2', [item.label for item in plain])
        moved = next(item for item in listed if item.label == '680589 effect_value 680589e0 #2')
        self.assertEqual(moved.model, {'effect_spell': HUNTRESS_SHOT, 'effect': 0, 'token_effect': [HUNTRESS_SHOT, 1]})
        self.assertIsNone(moved.effect_index)
        self.assertEqual(moved.rule, 'read flat')
        self.assertEqual(effect_reads(scenario, moved.label), [(HUNTRESS_SHOT, 0)])
        self.assertEqual([item for item in plain if item.label != '680589 effect_value e1 #2'],
                         [item for item in listed if item.label != moved.label])

    def test_a_foreign_token_reads_the_listed_effect(self):
        scenario, listed = reads(STARFIRE_SHOT, {'spell': STARFIRE_SHOT, 'token': [STARFIRE_SHOT_VALUE, 0],
                                                 'read': [STARFIRE_SHOT, 0], 'reason': 'coefficients on 804469'})
        labels = [item.label for item in listed]
        self.assertNotIn('804469 effect_value 801977e0 #1', labels)
        self.assertIn('804469 effect_value 804469e0 #1', labels)
        self.assertEqual(effect_reads(scenario, '804469 effect_value 804469e0 #1'), [(STARFIRE_SHOT, 0)])

    def test_a_class_without_the_key_generates_unchanged(self):
        class_file = load_class_file(STARCALLER)
        self.assertNotIn(VALUE_READ_EFFECTS_KEY, class_file)
        self.assertEqual(value_scenario(class_file, spell(HUNTRESS_SHOT), HUNTRESS_SHOT), (*reads(HUNTRESS_SHOT), []))

    def test_a_malformed_entry_is_refused(self):
        refused = {
            'no coefficient term': (HUNTRESS_SHOT, [HUNTRESS_SHOT, 2], [HUNTRESS_SHOT, 0]),
            'no such token': (HUNTRESS_SHOT, [805553, 1], [HUNTRESS_SHOT, 0]),
            'reads itself': (HUNTRESS_SHOT, [HUNTRESS_SHOT, 1], [HUNTRESS_SHOT, 1]),
            'undefined effect': (STARFIRE_SHOT, [STARFIRE_SHOT_VALUE, 0], [STARFIRE_SHOT_VALUE, 2]),
        }
        for why, (rank_id, token, read) in refused.items():
            with self.subTest(why), self.assertRaisesRegex(ValueError, VALUE_READ_EFFECTS_KEY):
                reads(rank_id, {'spell': rank_id, 'token': token, 'read': read, 'reason': why})
        with self.assertRaisesRegex(ValueError, 'listed twice'):
            entry = {'spell': HUNTRESS_SHOT, 'token': [HUNTRESS_SHOT, 1], 'read': [HUNTRESS_SHOT, 0]}
            reads(HUNTRESS_SHOT, entry, entry)


if __name__ == '__main__':
    unittest.main()
