import copy
from unittest import mock
from pathlib import Path
import sys
import unittest

import hits
from classes import ClassSpell
from hits import DUMMY_ENTRY, HIT_TARGET_ENTRY, hit_parts, hit_target_entry, measured_hit_model
from mitigation import REFERENCE_TARGET, TargetProfile
from profile import DBC_DIR, load_class_file

sys.path.append(str(Path(__file__).resolve().parents[1]))
import run

TINKER = 28
SPANNER_SMASH = 805656
KOBOLD_VERMIN = 6
OTHER_RANK = 805655


def smash_parts(class_file: dict):
    spell = ClassSpell(SPANNER_SMASH, 'Spanner Smash', (SPANNER_SMASH,), SPANNER_SMASH, 1, False)
    return hit_parts(class_file, spell, 2)


def with_entry(class_file: dict, **changes) -> dict:
    edited = copy.deepcopy(class_file)
    entry = next(entry for entry in edited[HIT_TARGET_ENTRY] if entry['spell'] == SPANNER_SMASH)
    entry.update(changes)
    return edited


def without_entry(class_file: dict) -> dict:
    return {key: value for key, value in class_file.items() if key != HIT_TARGET_ENTRY}


def hit_of(parts):
    scenario, expectations = parts[0]
    return scenario, next(expectation for expectation in expectations if expectation.check == 'hit_mean'
                          and expectation.model is not None)


def measured_for(class_file: dict, expectation) -> dict:
    measured = {label: 0.0 for label in expectation.model['measurements'].values()}
    measured.update(class_file['reference_stats'])
    measured.update({expectation.model['measurements']['armor']: REFERENCE_TARGET.armor,
                     expectation.model['measurements']['view_level']: REFERENCE_TARGET.level,
                     'known_aura 887016': 1})
    return measured


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class HitTargetEntryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tinker = load_class_file(TINKER)
        cls.scenario, cls.hit = hit_of(smash_parts(cls.tinker))
        cls.plain_scenario, cls.plain = hit_of(smash_parts(without_entry(cls.tinker)))

    def test_the_dummy_is_the_listed_creature_entry_and_nothing_else_changes(self):
        run.validate(self.scenario)
        [dummy] = self.scenario['creatures']
        [plain_dummy] = self.plain_scenario['creatures']
        self.assertEqual(dummy['entry'], KOBOLD_VERMIN)
        self.assertEqual(plain_dummy['entry'], DUMMY_ENTRY)
        self.assertEqual({key: value for key, value in dummy.items() if key != 'entry'},
                         {key: value for key, value in plain_dummy.items() if key != 'entry'})
        self.assertEqual(self.scenario['steps'], self.plain_scenario['steps'])
        self.assertEqual(self.hit.model[HIT_TARGET_ENTRY], KOBOLD_VERMIN)
        self.assertIn(f'listed in {HIT_TARGET_ENTRY}: the target is creature entry {KOBOLD_VERMIN}', self.hit.rule)

    def test_without_the_key_the_scenario_is_unchanged(self):
        self.assertNotIn(HIT_TARGET_ENTRY, self.plain.model)
        self.assertNotIn(HIT_TARGET_ENTRY, self.plain.rule)
        self.assertIsNone(hit_target_entry(self.tinker, OTHER_RANK))
        self.assertIsNone(hit_target_entry({}, SPANNER_SMASH))

    def measured_profile_entries(self, expectation) -> list[int]:
        profiles = []

        def spy(**fields):
            profiles.append(fields['entry'])
            return TargetProfile(**fields)

        with mock.patch.object(hits, 'TargetProfile', spy):
            measured_hit_model(self.tinker, expectation, measured_for(self.tinker, expectation))
        return profiles

    def test_the_measured_model_takes_the_listed_entry_into_the_target_profile(self):
        self.assertEqual(self.measured_profile_entries(self.hit), [KOBOLD_VERMIN])

    def test_mutant_without_the_key_the_profile_keeps_the_default_entry(self):
        self.assertEqual(self.measured_profile_entries(self.plain), [DUMMY_ENTRY])

    def test_mutant_listing_the_default_entry_leaves_the_dummy_at_36(self):
        mutant = with_entry(self.tinker, entry=DUMMY_ENTRY)
        scenario, hit = hit_of(smash_parts(mutant))
        self.assertEqual(scenario['creatures'][0]['entry'], DUMMY_ENTRY)
        self.assertEqual(hit.model[HIT_TARGET_ENTRY], DUMMY_ENTRY)

    def test_a_malformed_or_duplicate_entry_is_refused(self):
        for changes in ({'entry': 0}, {'entry': -6}, {'entry': True}, {'entry': '6'}, {'entry': None},
                        {'reason': ''}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                smash_parts(with_entry(self.tinker, **changes))
        duplicated = copy.deepcopy(self.tinker)
        duplicated[HIT_TARGET_ENTRY].append(dict(duplicated[HIT_TARGET_ENTRY][0]))
        with self.assertRaises(ValueError):
            smash_parts(duplicated)


if __name__ == '__main__':
    unittest.main()
