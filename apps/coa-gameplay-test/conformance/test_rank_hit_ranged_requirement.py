import copy
import sys
from pathlib import Path
import unittest

from classes import PROGRESSION_HEADER, class_spells
from hits import (ATTACK_POWER_PER_DPS, CHARGE_RESTORED_HITS, cast_unfit_reason, charge_restore_steps, hit_parts,
                  records_of, reference_caster, reference_hit_model)
from profile import DBC_DIR, MAIN_HAND, load_class_file, unfit_reason
from values import armed_for, equip_requirement

sys.path.append(str(Path(__file__).resolve().parents[1]))
import run  # noqa: E402

TINKER = 28
WITCH_HUNTER = 15
DYNAMITE = 572888
TRAP_LAUNCHER = 802272
GUN = 3025
TRUNCHEON = 2524
TWO_HAND = 17
DYNAMITE_FLAT = 210


def armed(class_file: dict, rank_id: int) -> dict:
    return armed_for(class_file, records_of(class_file), rank_id)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class RangedRequirementTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tinker = load_class_file(TINKER)
        cls.records = records_of(cls.tinker)

    def test_the_main_hand_meets_the_requirement_and_the_gun_deals_the_damage(self):
        armed_file = armed(self.tinker, DYNAMITE)
        self.assertEqual(armed_file['weapon_sets'][armed_file['weapon_set']][MAIN_HAND]['item'], TRUNCHEON)
        self.assertEqual(armed_file['weapon']['item'], GUN)
        self.assertIsNone(cast_unfit_reason(armed_file, self.records, DYNAMITE))

    def test_mutant_checking_the_damage_weapon_alone_refuses_the_cast(self):
        armed_file = armed(self.tinker, DYNAMITE)
        reason = unfit_reason(armed_file['weapon'], equip_requirement(self.records, DYNAMITE, armed_file))
        self.assertIn('inventory type 26', reason)

    def test_a_set_without_a_fitting_hand_is_refused(self):
        armed_file = copy.deepcopy(armed(self.tinker, DYNAMITE))
        armed_file['weapon_sets'][armed_file['weapon_set']][MAIN_HAND]['inventory_type'] = TWO_HAND
        self.assertEqual(cast_unfit_reason(armed_file, self.records, DYNAMITE),
                         unfit_reason(armed_file['weapon'], equip_requirement(self.records, DYNAMITE, armed_file)))

    def test_a_rank_without_ranged_damage_keeps_the_damage_weapon_check(self):
        witch_hunter = load_class_file(WITCH_HUNTER)
        records = records_of(witch_hunter)
        armed_file = armed(witch_hunter, TRAP_LAUNCHER)
        expected = unfit_reason(armed_file.get('weapon'), equip_requirement(records, TRAP_LAUNCHER, armed_file))
        self.assertIsNotNone(expected)
        self.assertEqual(cast_unfit_reason(armed_file, records, TRAP_LAUNCHER), expected)

    def test_the_reference_model_rolls_the_gun_with_ranged_attack_power(self):
        model = reference_hit_model(self.tinker, DYNAMITE)
        armed_file = armed(self.tinker, DYNAMITE)
        gun = armed_file['weapon']
        rap = reference_caster(armed_file).rap
        expected = ((gun['min_damage'] + gun['max_damage']) / 2 + rap / ATTACK_POWER_PER_DPS * gun['normalized_speed']
                    + DYNAMITE_FLAT)
        self.assertEqual(model.kind, 'weapon')
        self.assertAlmostEqual(model.tooltip_mean, expected, places=6)

    def test_mutant_rolling_the_main_hand_misses_the_reference_mean(self):
        armed_file = armed(self.tinker, DYNAMITE)
        main_hand = armed_file['weapon_sets'][armed_file['weapon_set']][MAIN_HAND]
        caster = reference_caster(armed_file)
        mutant = ((main_hand['min_damage'] + main_hand['max_damage']) / 2
                  + caster.ap / ATTACK_POWER_PER_DPS * main_hand['normalized_speed'] + DYNAMITE_FLAT)
        self.assertNotAlmostEqual(reference_hit_model(self.tinker, DYNAMITE).tooltip_mean, mutant, places=1)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ChargeRestoreTests(unittest.TestCase):
    CASTS = 3

    @classmethod
    def setUpClass(cls):
        cls.tinker = load_class_file(TINKER)
        cls.dynamite = next(spell for spell in class_spells(DBC_DIR, TINKER, PROGRESSION_HEADER)
                            if DYNAMITE in spell.ranks)

    def scenario(self, listed: list) -> tuple[dict, list]:
        class_file = {**self.tinker, CHARGE_RESTORED_HITS: listed}
        return hit_parts(class_file, self.dynamite, self.CASTS, rank_id=DYNAMITE)[0]

    def test_a_listed_rank_restores_its_charges_before_every_cast(self):
        scenario, expectations = self.scenario([DYNAMITE])
        run.validate(scenario)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast']
        restores = [index for index, step in enumerate(steps)
                    if step == {'action': 'restore_charges', 'actor': 'caster', 'spell': DYNAMITE}]
        self.assertEqual(restores, [cast - 1 for cast in casts])
        self.assertIn(CHARGE_RESTORED_HITS, expectations[0].rule)

    def test_mutant_without_the_listing_restores_nothing(self):
        scenario, expectations = self.scenario([])
        self.assertFalse(any(step['action'] == 'restore_charges' for step in scenario['steps']))
        self.assertNotIn(CHARGE_RESTORED_HITS, expectations[0].rule)

    def test_a_malformed_listing_is_refused(self):
        for listed in ('572888', [0], [DYNAMITE, DYNAMITE], [True], [str(DYNAMITE)]):
            with self.subTest(listed=listed), self.assertRaises(ValueError):
                charge_restore_steps({CHARGE_RESTORED_HITS: listed}, DYNAMITE)


if __name__ == '__main__':
    unittest.main()
