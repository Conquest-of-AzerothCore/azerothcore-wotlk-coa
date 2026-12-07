import copy
from pathlib import Path
import sys
import unittest

from classes import ClassSpell
from hits import CAST_AURA_READS, cast_aura_label, hit_parts, measured_hit_model
from profile import DBC_DIR, load_class_file

sys.path.append(str(Path(__file__).resolve().parents[1]))
import run

TINKER = 28
LASER_BEAM = 807291
SUIT_HELPER = 801385
SUIT_BONUS = 1.10


def laser_beam_parts(class_file: dict):
    spell = ClassSpell(LASER_BEAM, 'Mechsuit: Laser Beam', (LASER_BEAM,), LASER_BEAM, 1, False)
    return hit_parts(class_file, spell, 2)


def without_model_auras(class_file: dict) -> dict:
    stripped = copy.deepcopy(class_file)
    for entry in stripped['cast_auras']:
        entry.pop('model_auras', None)
    return stripped


def hit_of(parts):
    scenario, expectations = parts[0]
    return scenario, next(expectation for expectation in expectations if expectation.check == 'hit_mean'
                          and expectation.model is not None)


def measured_for(class_file: dict, expectation, helper: float) -> dict:
    measured = {label: 0.0 for label in expectation.model['measurements'].values()}
    measured.update(class_file['reference_stats'])
    measured.update({expectation.model['measurements']['armor']: 0, expectation.model['measurements']['view_level']: 60,
                     'known_aura 887016': 1, cast_aura_label(SUIT_HELPER): helper})
    return measured


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CastAuraModelTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tinker = load_class_file(TINKER)
        cls.scenario, cls.hit = hit_of(laser_beam_parts(cls.tinker))
        cls.plain_scenario, cls.plain = hit_of(laser_beam_parts(without_model_auras(cls.tinker)))

    def test_the_helper_is_read_right_before_the_first_cast_only(self):
        run.validate(self.scenario)
        steps = self.scenario['steps']
        reads = [index for index, step in enumerate(steps) if step.get('label') == cast_aura_label(SUIT_HELPER)]
        first_cast = next(index for index, step in enumerate(steps) if step['action'] == 'cast')
        self.assertEqual(reads, [first_cast - 1])
        self.assertEqual(steps[first_cast - 1]['metric'], 'aura')
        self.assertEqual(self.hit.model[CAST_AURA_READS], [[SUIT_HELPER, cast_aura_label(SUIT_HELPER)]])
        self.assertIn('cast auras [801385]', self.hit.rule)

    def test_the_reference_mean_carries_the_suit_bonus(self):
        self.assertAlmostEqual(self.hit.model['reference']['mean'],
                               self.plain.model['reference']['mean'] * SUIT_BONUS, delta=1.0)
        self.assertNotIn(CAST_AURA_READS, self.plain.model)
        self.assertNotIn(cast_aura_label(SUIT_HELPER), [step.get('label') for step in self.plain_scenario['steps']])

    def test_seeded_helper_present_at_the_cast_is_modelled(self):
        present = measured_hit_model(self.tinker, self.hit, measured_for(self.tinker, self.hit, 1)).mean
        absent = measured_hit_model(self.tinker, self.plain, measured_for(self.tinker, self.plain, 1)).mean
        self.assertAlmostEqual(present, absent * SUIT_BONUS, delta=1.0)

    def test_mutant_helper_missing_at_the_cast_drops_the_bonus(self):
        missing = measured_hit_model(self.tinker, self.hit, measured_for(self.tinker, self.hit, 0)).mean
        absent = measured_hit_model(self.tinker, self.plain, measured_for(self.tinker, self.plain, 0)).mean
        self.assertAlmostEqual(missing, absent, places=6)

    def test_malformed_or_known_model_auras_are_refused(self):
        for value in ([], [0], [SUIT_HELPER, SUIT_HELPER], SUIT_HELPER, ['801385'], [887016]):
            broken = copy.deepcopy(self.tinker)
            next(entry for entry in broken['cast_auras'] if entry['spell'] == LASER_BEAM)['model_auras'] = value
            with self.subTest(value=value), self.assertRaises(ValueError):
                laser_beam_parts(broken)


if __name__ == '__main__':
    unittest.main()
