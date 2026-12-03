from dataclasses import replace
import unittest

from classes import ClassSpell
from hits import (SCRIPTED_FACTOR, SCRIPTED_HIT_FACTORS, HitModel, hit_parts, measured_hit_model, records_of,
                  scaled_hit, scripted_hit_factor)
from profile import DBC_DIR, load_class_file
from values import facts_of

KNIGHT_CLASS_ID = 17
IMPLOSION = 524897
FLAMES, FLAMES_TOP_RANK = 801059, 573448
SKULLTAKER, SKULLTAKER_TOP_RANK = 800168, 803900
DEMONFIRE = 500906
SOURCE = 'AscensionXorothAbilities.cpp:382'


def factor_entry(**changes) -> dict:
    return {'root': IMPLOSION, 'factor_per_consumed': 1.0, 'consumed': 1, 'source': SOURCE, **changes}


def without_factors(class_file: dict) -> dict:
    return {key: value for key, value in class_file.items() if key != SCRIPTED_HIT_FACTORS}


class ScaledHitTest(unittest.TestCase):
    def test_a_factor_of_one_returns_the_same_model(self):
        model = HitModel(kind='school', mean=150.0, sigma=15.0, tooltip_mean=200.0)
        self.assertIs(scaled_hit(model, 1.0), model)

    def test_scales_the_mean_the_spread_and_the_engine_model(self):
        engine = HitModel(kind='school', mean=149.0, sigma=14.0, tooltip_mean=200.0)
        model = HitModel(kind='school', mean=150.0, sigma=15.0, tooltip_mean=200.0, engine=engine)
        scaled = scaled_hit(model, 1.5)
        self.assertEqual((scaled.mean, scaled.sigma, scaled.tooltip_mean), (225.0, 22.5, 200.0))
        self.assertEqual((scaled.engine.mean, scaled.engine.sigma), (223.5, 21.0))


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ScriptedHitFactorTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.knight = load_class_file(KNIGHT_CLASS_ID)
        cls.facts = facts_of(records_of(cls.knight), IMPLOSION)

    def test_an_unlisted_root_has_no_factor(self):
        self.assertEqual(scripted_hit_factor({}, IMPLOSION, self.facts), (1.0, ''))

    def test_the_factor_is_one_plus_the_step_times_the_consumed_count(self):
        factor, text = scripted_hit_factor({SCRIPTED_HIT_FACTORS: [factor_entry()]}, IMPLOSION, self.facts)
        self.assertEqual(factor, 2.0)
        self.assertIn(f'consumed {DEMONFIRE}', text)
        self.assertIn(SOURCE, text)

    def test_a_consumed_count_the_scenario_does_not_set_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'sets its CasterAuraSpell stacks'):
            scripted_hit_factor({SCRIPTED_HIT_FACTORS: [factor_entry(consumed=3)]}, IMPLOSION, self.facts)

    def test_a_root_without_a_caster_aura_is_refused(self):
        facts = replace(self.facts, caster_aura_spell=0)
        with self.assertRaisesRegex(ValueError, 'nothing'):
            scripted_hit_factor({SCRIPTED_HIT_FACTORS: [factor_entry()]}, IMPLOSION, facts)

    def test_malformed_entries_are_refused(self):
        for entries in ([factor_entry(), factor_entry()], [factor_entry(extra=1)], [factor_entry(source='')],
                        [factor_entry(consumed=0)], [factor_entry(factor_per_consumed='1')]):
            with self.subTest(entries=entries), self.assertRaises(ValueError):
                scripted_hit_factor({SCRIPTED_HIT_FACTORS: entries}, IMPLOSION, self.facts)

    def test_the_knight_file_lists_the_spender_roots_of_the_class_code(self):
        rows = {entry['root']: entry['factor_per_consumed'] for entry in self.knight[SCRIPTED_HIT_FACTORS]}
        self.assertEqual(rows, {SKULLTAKER: 0.2, IMPLOSION: 1.0, FLAMES: 0.5, 802581: 0.18, 806965: 0.2})


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ScriptedHitFactorScenarioTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.knight = load_class_file(KNIGHT_CLASS_ID)

    def expectation(self, class_file: dict, root: int, rank: int):
        spell = ClassSpell(root, 'spender', (rank,), rank, 1, False)
        return hit_parts(class_file, spell, 30)[0][1][0]

    def test_the_hit_model_carries_the_factor_and_the_plain_file_does_not(self):
        for root, rank, factor in ((IMPLOSION, IMPLOSION, 2.0), (FLAMES, FLAMES_TOP_RANK, 1.5),
                                   (SKULLTAKER, SKULLTAKER_TOP_RANK, 1.2)):
            with self.subTest(rank=rank):
                folded = self.expectation(self.knight, root, rank)
                plain = self.expectation(without_factors(self.knight), root, rank)
                self.assertEqual(folded.model[SCRIPTED_FACTOR], factor)
                self.assertNotIn(SCRIPTED_FACTOR, plain.model)
                self.assertAlmostEqual(folded.model['reference']['mean'], plain.model['reference']['mean'] * factor)
                self.assertAlmostEqual(folded.model['reference']['sigma'],
                                       plain.model['reference']['sigma'] * factor)
                self.assertIn('scripted hit factor', folded.rule)
                self.assertNotIn('scripted hit factor', plain.rule)

    def test_the_compare_model_applies_the_recorded_factor(self):
        folded = self.expectation(self.knight, IMPLOSION, IMPLOSION)
        plain = self.expectation(without_factors(self.knight), IMPLOSION, IMPLOSION)
        measured = {label: value for label, value in self.knight['reference_stats'].items()}
        measured.update({'known_aura 887005': 1.0, 'target armor': 0.0, 'target view_level': 60.0,
                         'target resistance 2': 0.0})
        with_factor = measured_hit_model(self.knight, folded, measured)
        without = measured_hit_model(self.knight, plain, measured)
        self.assertAlmostEqual(with_factor.mean, without.mean * 2.0)
        self.assertAlmostEqual(with_factor.sigma, without.sigma * 2.0)

    def test_a_seeded_wrong_step_moves_the_expected_mean(self):
        wrong = {**self.knight, SCRIPTED_HIT_FACTORS: [factor_entry(factor_per_consumed=0.5)]}
        right = self.expectation(self.knight, IMPLOSION, IMPLOSION)
        seeded = self.expectation(wrong, IMPLOSION, IMPLOSION)
        self.assertNotAlmostEqual(right.model['reference']['mean'], seeded.model['reference']['mean'])


if __name__ == '__main__':
    unittest.main()
