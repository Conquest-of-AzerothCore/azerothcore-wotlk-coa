from pathlib import Path
import sys
import unittest

from behaviours import behaviour_scenario, hit_ratio_entry_label
from profile import DBC_DIR, load_fixture_class_file

sys.path.append(str(Path(__file__).resolve().parents[1]))
import run

ARMOR_AURA = 673
HEROIC_STRIKE = 78
FROSTBOLT = 116
CLASS_FILE = load_fixture_class_file(19)


def swing_entry(**changes) -> dict:
    entry = next(entry for entry in CLASS_FILE['behaviours']
                 if entry['kind'] == 'hit_ratio' and entry.get('swing_hand') is not None)
    return {**entry, 'trials': 3, 'parts': 1, **changes}


def armored_swing_entry(**changes) -> dict:
    entry = swing_entry()
    return {**entry, 'treatment': {**entry['treatment'], 'target_aura_amounts': [[ARMOR_AURA, 0, 5500]]},
            'armor_probe_spell': HEROIC_STRIKE, **changes}


def indexes(steps: list[dict], **match) -> list[int]:
    return [index for index, step in enumerate(steps) if all(step.get(key) == value for key, value in match.items())]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SwingTargetArmorTests(unittest.TestCase):
    def test_the_treatment_arm_sets_the_dummy_armor_before_every_swing_and_reads_it_before_removal(self):
        entry = armored_swing_entry()
        scenario, (expectation,) = behaviour_scenario(CLASS_FILE, entry)
        steps = run.validate(scenario)['steps']
        label = hit_ratio_entry_label(entry)
        armored = indexes(steps, action='set_aura', spell=ARMOR_AURA, stacks=1)
        attacks = indexes(steps, action='attack')
        treatment = steps.index(next(step for step in steps if step.get('label') == f'{label} treatment start total'))
        treatment_attacks = [index for index in attacks if index > treatment]
        self.assertEqual(len(armored), entry['trials'])
        for set_at, attack in zip(armored, treatment_attacks):
            self.assertLess(set_at, attack)
            self.assertEqual((steps[set_at]['target'], steps[set_at]['effect'], steps[set_at]['amount']),
                             ('dummy', 0, 5500))
        removed = indexes(steps, action='set_aura', spell=ARMOR_AURA, stacks=0)
        armor = indexes(steps, label=f'{label} treatment target armor')
        probe = indexes(steps, label=f'{label} treatment target armor armor_reduced_damage')
        self.assertEqual(len(removed), 1)
        self.assertTrue(treatment_attacks[-1] < armor[0] < probe[0] < removed[0])
        self.assertEqual((steps[armor[0]]['actor'], steps[armor[0]]['metric']), ('dummy', 'armor'))
        self.assertEqual((steps[probe[0]]['actor'], steps[probe[0]]['metric'], steps[probe[0]]['spell'],
                          steps[probe[0]]['target']), ('caster', 'armor_reduced_damage', HEROIC_STRIKE, 'dummy'))
        self.assertLess(indexes(steps, label=f'{label} control target armor')[0], treatment)
        self.assertEqual(expectation.model['target_armor_probe_reads'],
                         {name: f'{label} {name} target armor armor_reduced_damage'
                          for name in ('control', 'treatment')})

    def test_a_swing_entry_without_the_keys_is_unchanged(self):
        scenario, (expectation,) = behaviour_scenario(CLASS_FILE, swing_entry())
        self.assertFalse([step for step in scenario['steps'] if 'target armor' in str(step.get('label', ''))])
        self.assertNotIn('target_armor_reads', expectation.model)
        self.assertNotIn('target_armor_probe_reads', expectation.model)

    def test_a_probe_without_an_armor_fixture_or_on_a_non_physical_spell_is_refused(self):
        for entry in (swing_entry(armor_probe_spell=HEROIC_STRIKE), armored_swing_entry(armor_probe_spell=FROSTBOLT),
                      armored_swing_entry(armor_probe_spell=True)):
            with self.subTest(probe=entry['armor_probe_spell']), self.assertRaises(ValueError):
                behaviour_scenario(CLASS_FILE, entry)


if __name__ == '__main__':
    unittest.main()
