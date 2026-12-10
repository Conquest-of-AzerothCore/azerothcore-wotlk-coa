import json
import struct
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from classes import RANK_SLOTS, class_spells, class_type_ids, dataset, table_rows
from hits import Unmodelled, records_of, reference_hit_model, weapon_note
import profile
from profile import (ATTACK_FIELDS, EQUIP_FIELDS, FORM_BEFORE_POWER, MAIN_HAND, OFF_HAND, RANGED,
                     WEAPON_REQUIREMENT_FIELDS, armed, check_form_before_power, hoisted_forms,
                     SERVER_INVENTORY_MASKS, WEAPON_SET_SPELLS, attack_hand, base_steps, check_server_inventory_masks,
                     check_weapon_set_relearns, check_weapon_set_spells, check_weapon_sets, class_file_among,
                     for_entry, load_class_file, load_fixture_class_file, server_requirement, skill_label, unfit_reason,
                     weapon_set_unfit_reason)
from tooltip import DataSet
from values import armed_for, equip_requirement, sizing_stats, structure_stats, weapon_requirement

DBC_DIR = Path('/srv/coa/server-data/dbc')
HEADER = Path(__file__).resolve().parents[3] / 'src/server/coa/AscensionSpellProgressionData.h'
ITEM_RECORD = struct.Struct('<3i')

TEMPLAR_CLASS_ID = 19
WITCH_HUNTER_CLASS_ID = 15
STARCALLER_CLASS_ID = 26
BLACK_KNIGHT, INQUISITION, BOLTSLINGER, HOUNDMASTER = 'Black Knight', 'Inquisition', 'Boltslinger', 'Houndmaster'
TAB_WEAPON_SETS = {39: BOLTSLINGER, 40: HOUNDMASTER, 41: INQUISITION, 94: BLACK_KNIGHT}
SCIMITAR, ZWEIHANDER, HEAVY_CROSSBOW, GUN = 2027, 2529, 15809, 3025
SWORDS_LINE, TWO_HANDED_SWORDS_LINE, CROSSBOWS_LINE, GUNS_LINE = 43, 55, 226, 46
NOCTIS_BLADE = 680615
GRASP_OF_THE_UNDYING_LEECH = 680483
DAMNATION_MAX_RANK = 520217
SHADOWBLAST = 804191
DUSK_BLADE = 802020
WIDE_SWINGS = 681098
GRASP_OF_THE_UNDYING = 707064
ONE_HAND_MASK = 41105
TWO_HAND_MASK = 1378
RANGED_MASK = 262156
DAGGER_MASK = 1 << 15
MELEE, RANGED_CLASS = 2, 3
REQUIRES_MAIN_HAND, REQUIRES_OFF_HAND = 0x400, 0x1000000
LEVEL_60_SKILL = 300
TORMENTOR_RANK_6 = 501349
OFF_HAND_TYPE_MASK = 1 << 22
RANGED_TYPE, RANGED_RIGHT_TYPE = 15, 26
REPAIRED_TORMENTOR_MASK = OFF_HAND_TYPE_MASK | 1 << RANGED_TYPE | 1 << RANGED_RIGHT_TYPE
VALKYRS_GRIP = 707072
SEEDED_SET_SPELL = 900001


def spell(item_class=-1, subclasses=0, inventory_types=0, damage_class=0, attributes_ex3=0):
    fields = dict.fromkeys(WEAPON_REQUIREMENT_FIELDS, 0)
    fields.update({'EquippedItemClass': item_class, 'EquippedItemSubClassMask': subclasses,
                   'EquippedItemInventoryTypeMask': inventory_types, 'DmgClass': damage_class,
                   'AttributesEx3': attributes_ex3})
    return fields


def spec_spell(class_file, name):
    return int(next(spell_id for spell_id, set_name in class_file['spell_weapon_sets'].items() if set_name == name))


def equips(steps):
    return [(step['item'], step['slot']) for step in steps if step['action'] == 'equip']


def learned_before_first_equip(steps):
    first_equip = next(index for index, step in enumerate(steps) if step['action'] in ('add_item', 'equip'))
    return [step['spell'] for step in steps[:first_equip] if step['action'] == 'learn']


def learned(steps):
    return [step['spell'] for step in steps if step['action'] == 'learn']


class MaxManaTest(unittest.TestCase):
    MEASURED = {'attack_power': 1.0, 'ranged_attack_power': 2.0,
                **{profile.spell_power_label(school): 3.0 for school in profile.SPELL_POWER_SCHOOLS},
                **{profile.stat_label(stat): 4.0 for stat in profile.STATS}}

    def test_a_power1_token_adds_one_maximum_mana_read(self):
        self.assertEqual(profile.max_mana_steps(['${$m1+$POWER1*0.03}', '$s2']), [
            {'action': 'assert', 'label': 'max_power 0', 'actor': 'caster', 'metric': 'max_power', 'power': 0,
             'min': -profile.UNBOUNDED, 'max': profile.UNBOUNDED}])

    def test_other_tokens_add_no_read(self):
        for texts in ([], ['$s1', '${$m1+$SP*0.3}'], ['${$POWER10*2}'], ['${$m1+$power1*0.1}']):
            with self.subTest(texts=texts):
                self.assertEqual(profile.max_mana_steps(texts), [])

    def test_the_measured_maximum_mana_reaches_the_caster_stats(self):
        class_file = {'level': 60}
        self.assertIsNone(profile.caster_stats_from(self.MEASURED, class_file).max_mana)
        caster = profile.caster_stats_from({**self.MEASURED, 'max_power 0': 2566.0}, class_file)
        self.assertEqual(caster.max_mana, 2566.0)


class TooltipReadersTest(unittest.TestCase):
    MEASURED = MaxManaTest.MEASURED
    OPTED = {'level': 60, 'tooltip_readers': [{'token': 'BH', 'school': 6, 'reason': 'server'},
                                              {'token': 'f', 'reason': 'dbc'}]}
    PLAIN = {'level': 60}

    def test_an_opted_in_class_reads_bonus_healing_of_its_school(self):
        self.assertEqual(profile.bonus_healing_steps(self.OPTED, ['${$m1+$BH*.87}', '$s2']), [
            {'action': 'assert', 'label': 'healing_power 6', 'actor': 'caster', 'metric': 'healing_power',
             'school': 6, 'min': -profile.UNBOUNDED, 'max': profile.UNBOUNDED}])
        self.assertEqual(len(profile.bonus_healing_steps(self.OPTED, ['${($m1+0+$bh*0.27)*2}'])), 1)

    def test_no_bonus_healing_read_without_the_token_or_the_opt_in(self):
        for class_file, texts in ((self.OPTED, ['$s1', '${$m1+$SP*0.3}', '${$m1+$Bh*0.5}', '${$BHX}']),
                                  (self.PLAIN, ['${$m1+$BH*.87}'])):
            with self.subTest(class_file=class_file, texts=texts):
                self.assertEqual(profile.bonus_healing_steps(class_file, texts), [])

    def test_a_hit_reads_bonus_healing_only_when_the_reference_stats_hold_it(self):
        referenced = {**self.OPTED, 'reference_stats': {'healing_power 6': 0.0}}
        self.assertEqual(profile.reference_bonus_healing_steps(referenced, ['${$m1+$BH*.87}']),
                         profile.bonus_healing_steps(self.OPTED, ['${$m1+$BH*.87}']))
        for class_file, texts in ((self.OPTED, ['${$m1+$BH*.87}']), (referenced, ['${$m1+$SP*0.3}']),
                                  ({**self.OPTED, 'reference_stats': {'healing_power 2': 0.0}}, ['$BH'])):
            with self.subTest(class_file=class_file, texts=texts):
                self.assertEqual(profile.reference_bonus_healing_steps(class_file, texts), [])

    def test_the_measured_bonus_healing_reaches_only_an_opted_in_caster(self):
        measured = {**self.MEASURED, 'healing_power 6': 321.0}
        opted = profile.caster_stats_from(measured, self.OPTED)
        self.assertEqual(opted.bonus_healing, 321.0)
        self.assertEqual(opted.readers, frozenset({'BH', 'f'}))
        self.assertIsNone(profile.caster_stats_from(self.MEASURED, self.OPTED).bonus_healing)
        plain = profile.caster_stats_from(measured, self.PLAIN)
        self.assertIsNone(plain.bonus_healing)
        self.assertEqual(plain.readers, frozenset())

    def test_structure_and_sizing_stats_hold_bonus_healing_only_when_opted_in(self):
        self.assertIsNotNone(structure_stats(self.OPTED).bonus_healing)
        self.assertIsNone(structure_stats(self.PLAIN).bonus_healing)
        self.assertIsNone(sizing_stats(structure_stats(self.PLAIN)).bonus_healing)

    def test_a_malformed_entry_is_refused(self):
        for entries in ([{'token': 'POWER1'}], [{'token': 'BH'}], [{'token': 'BH', 'school': 0}],
                        [{'token': 'f'}, {'token': 'f'}]):
            with self.subTest(entries=entries), self.assertRaises(ValueError):
                profile.tooltip_readers({'level': 60, 'tooltip_readers': entries})

    def test_the_starcaller_opts_in_with_the_arcane_school(self):
        readers = profile.tooltip_readers(load_class_file(STARCALLER_CLASS_ID))
        self.assertEqual(sorted(readers), ['BH', 'f'])
        self.assertEqual(readers['BH']['school'], 6)


class WeaponSetChoiceTest(unittest.TestCase):
    def setUp(self):
        self.witch_hunter = load_class_file(WITCH_HUNTER_CLASS_ID)

    def test_a_spell_without_a_weapon_requirement_takes_its_spec_set_and_the_set_skill_lines(self):
        black_knight = armed(self.witch_hunter, spell(), spec_spell(self.witch_hunter, BLACK_KNIGHT))
        self.assertEqual(black_knight['weapon_set'], BLACK_KNIGHT)
        self.assertEqual(black_knight['weapon']['item'], ZWEIHANDER)
        self.assertIn(TWO_HANDED_SWORDS_LINE, black_knight['skill_lines'])
        self.assertEqual(black_knight['reference_stats'][skill_label(TWO_HANDED_SWORDS_LINE)], LEVEL_60_SKILL)
        self.assertEqual(armed(self.witch_hunter, spell(), None)['weapon_set'], HOUNDMASTER)

    def test_the_spell_requirement_wins_over_its_spec_set_in_the_default_then_listed_order(self):
        one_hand = armed(self.witch_hunter, spell(2, ONE_HAND_MASK, damage_class=MELEE),
                         spec_spell(self.witch_hunter, BLACK_KNIGHT))
        self.assertEqual((one_hand['weapon_set'], one_hand['weapon']['item']), (HOUNDMASTER, SCIMITAR))
        two_hand = armed(self.witch_hunter, spell(2, TWO_HAND_MASK, damage_class=MELEE),
                         spec_spell(self.witch_hunter, INQUISITION))
        self.assertEqual((two_hand['weapon_set'], two_hand['weapon']['item']), (BLACK_KNIGHT, ZWEIHANDER))

    def test_a_requirement_no_set_meets_keeps_the_spec_set(self):
        unfit = armed(self.witch_hunter, spell(2, DAGGER_MASK, damage_class=MELEE),
                      spec_spell(self.witch_hunter, BLACK_KNIGHT))
        self.assertEqual(unfit['weapon_set'], BLACK_KNIGHT)

    def test_weapon_is_the_hand_of_the_spell_attack_type(self):
        self.assertEqual(attack_hand(spell(damage_class=MELEE)), MAIN_HAND)
        self.assertEqual(attack_hand(spell(damage_class=MELEE, attributes_ex3=REQUIRES_OFF_HAND)), OFF_HAND)
        self.assertEqual(attack_hand(spell(2, RANGED_MASK, damage_class=RANGED_CLASS)), RANGED)
        self.assertEqual(attack_hand(spell(2, ONE_HAND_MASK, damage_class=RANGED_CLASS)), MAIN_HAND)
        self.assertEqual(attack_hand({name: 0 for name in EQUIP_FIELDS}), MAIN_HAND)
        houndmaster = armed(self.witch_hunter, spell(2, RANGED_MASK, damage_class=RANGED_CLASS), None)
        self.assertEqual((houndmaster['weapon_set'], houndmaster['weapon']['item']), (HOUNDMASTER, GUN))
        boltslinger_melee = armed(self.witch_hunter, spell(damage_class=MELEE),
                                  spec_spell(self.witch_hunter, BOLTSLINGER))
        self.assertEqual((boltslinger_melee['weapon_set'], boltslinger_melee['weapon']['item']),
                         (BOLTSLINGER, SCIMITAR))
        boltslinger_ranged = armed(self.witch_hunter, spell(2, RANGED_MASK, damage_class=RANGED_CLASS),
                                   spec_spell(self.witch_hunter, BOLTSLINGER))
        self.assertEqual((boltslinger_ranged['weapon_set'], boltslinger_ranged['weapon']['item']),
                         (BOLTSLINGER, HEAVY_CROSSBOW))

    def test_a_hand_attribute_needs_that_hand_to_fit(self):
        sets = self.witch_hunter['weapon_sets']
        self.assertIsNone(weapon_set_unfit_reason(sets[BOLTSLINGER], spell(2, RANGED_MASK)))
        self.assertEqual(weapon_set_unfit_reason(sets[BOLTSLINGER], spell(2, RANGED_MASK,
                                                                          attributes_ex3=REQUIRES_MAIN_HAND)),
                         'main_hand: EquippedItemSubClassMask 262156 excludes the reference weapon subclass 7')
        self.assertEqual(weapon_set_unfit_reason(sets[BLACK_KNIGHT], spell(2, TWO_HAND_MASK,
                                                                           attributes_ex3=REQUIRES_OFF_HAND)),
                         'off_hand: EquippedItemClass 2 needs a reference weapon')
        self.assertIsNone(weapon_set_unfit_reason(sets[INQUISITION], spell(2, ONE_HAND_MASK,
                                                                           attributes_ex3=REQUIRES_OFF_HAND)))

    def test_an_armed_set_that_fits_the_next_spell_is_kept_with_that_spell_hand(self):
        black_knight = armed(self.witch_hunter, spell(2, TWO_HAND_MASK, damage_class=MELEE), None)
        self.assertEqual(armed(black_knight, spell(), spec_spell(self.witch_hunter, INQUISITION)), black_knight)
        self.assertEqual(armed(black_knight, spell(2, RANGED_MASK, damage_class=RANGED_CLASS), None)['weapon_set'],
                         HOUNDMASTER)
        houndmaster = armed(self.witch_hunter, spell(damage_class=MELEE), None)
        ranged = armed(houndmaster, spell(2, RANGED_MASK, damage_class=RANGED_CLASS), None)
        self.assertEqual((ranged['weapon_set'], ranged['weapon']['item']), (HOUNDMASTER, GUN))

    def test_an_entry_wears_its_own_spell_set_unless_the_cast_spell_requirement_excludes_it(self):
        inquisition_entry = for_entry(self.witch_hunter, spec_spell(self.witch_hunter, INQUISITION))
        self.assertEqual(inquisition_entry['weapon_set'], INQUISITION)
        cast = armed(inquisition_entry, spell(damage_class=MELEE), spec_spell(self.witch_hunter, BLACK_KNIGHT))
        self.assertEqual((cast['weapon_set'], cast['weapon']['item']), (INQUISITION, SCIMITAR))
        two_hand = armed(inquisition_entry, spell(2, TWO_HAND_MASK, damage_class=MELEE),
                         spec_spell(self.witch_hunter, INQUISITION))
        self.assertEqual(two_hand['weapon_set'], BLACK_KNIGHT)
        self.assertEqual(equips(base_steps(inquisition_entry)), [(SCIMITAR, 15), (SCIMITAR, 16)])
        templar = load_fixture_class_file(TEMPLAR_CLASS_ID)
        self.assertIs(for_entry(templar, NOCTIS_BLADE), templar)

    def test_classes_without_weapon_sets_keep_the_weapon_path(self):
        templar = load_fixture_class_file(TEMPLAR_CLASS_ID)
        self.assertIs(armed(templar, spell(2, TWO_HAND_MASK, damage_class=MELEE), NOCTIS_BLADE), templar)
        self.assertNotIn('weapon_set', armed(templar, spell(2, ONE_HAND_MASK, damage_class=MELEE)))
        self.assertTrue(set(ATTACK_FIELDS).isdisjoint(EQUIP_FIELDS))


class WeaponSetStepsTest(unittest.TestCase):
    def setUp(self):
        self.witch_hunter = load_class_file(WITCH_HUNTER_CLASS_ID)

    def test_base_steps_equip_every_hand_of_the_default_set_and_set_its_skills(self):
        steps = base_steps(self.witch_hunter)
        self.assertEqual(equips(steps), [(SCIMITAR, 15), (SCIMITAR, 16), (GUN, 17)])
        skills = [step['skill'] for step in steps if step['action'] == 'set_skill']
        self.assertIn(SWORDS_LINE, skills)
        self.assertIn(GUNS_LINE, skills)
        self.assertNotIn(CROSSBOWS_LINE, skills)
        self.assertEqual(base_steps(armed(self.witch_hunter, spell(), None)), steps)

    def test_base_steps_of_an_armed_set_equip_only_its_hands(self):
        black_knight = armed(self.witch_hunter, spell(2, TWO_HAND_MASK, damage_class=MELEE), None)
        self.assertEqual(equips(base_steps(black_knight)), [(ZWEIHANDER, 15)])
        boltslinger = armed(self.witch_hunter, spell(), spec_spell(self.witch_hunter, BOLTSLINGER))
        self.assertEqual(equips(base_steps(boltslinger)), [(SCIMITAR, 15), (SCIMITAR, 16), (HEAVY_CROSSBOW, 17)])

    def test_classes_without_weapon_sets_equip_their_weapon(self):
        templar = load_fixture_class_file(TEMPLAR_CLASS_ID)
        self.assertEqual(equips(base_steps(templar)), [(templar['weapon']['item'], 15)])


class WeaponSetSpellsTest(unittest.TestCase):
    def setUp(self):
        self.plain = load_class_file(WITCH_HUNTER_CLASS_ID)
        self.witch_hunter = {**self.plain, WEAPON_SET_SPELLS: {BLACK_KNIGHT: [VALKYRS_GRIP, SEEDED_SET_SPELL]}}

    def test_the_set_spells_are_learned_after_the_settle_and_before_the_set_is_equipped(self):
        black_knight = armed(self.witch_hunter, spell(2, TWO_HAND_MASK, damage_class=MELEE), None)
        steps = base_steps(black_knight)
        self.assertEqual(steps[0]['label'], 'settle')
        self.assertEqual(learned_before_first_equip(steps), [VALKYRS_GRIP, SEEDED_SET_SPELL])
        self.assertEqual(learned(steps), [VALKYRS_GRIP, SEEDED_SET_SPELL])
        self.assertEqual(equips(steps), [(ZWEIHANDER, 15)])

    def test_only_the_scenario_set_learns_its_spells(self):
        self.assertEqual(learned(base_steps(self.witch_hunter)), [])
        for name in (INQUISITION, BOLTSLINGER, HOUNDMASTER):
            with self.subTest(set=name):
                self.assertEqual(learned(base_steps(for_entry(self.witch_hunter, spec_spell(self.witch_hunter, name)))),
                                 [])
        entry = for_entry(self.witch_hunter, spec_spell(self.witch_hunter, BLACK_KNIGHT))
        self.assertEqual(learned(base_steps(entry)), [VALKYRS_GRIP, SEEDED_SET_SPELL])
        cast = armed(entry, spell(damage_class=MELEE), spec_spell(self.witch_hunter, INQUISITION))
        self.assertEqual((cast['weapon_set'], learned(base_steps(cast))),
                         (BLACK_KNIGHT, [VALKYRS_GRIP, SEEDED_SET_SPELL]))
        switched = armed(for_entry(self.witch_hunter, spec_spell(self.witch_hunter, INQUISITION)),
                         spell(2, TWO_HAND_MASK, damage_class=MELEE), None)
        self.assertEqual((switched['weapon_set'], learned(base_steps(switched))),
                         (BLACK_KNIGHT, [VALKYRS_GRIP, SEEDED_SET_SPELL]))

    def test_without_the_field_the_steps_are_unchanged(self):
        for name in self.plain['weapon_sets']:
            with self.subTest(set=name):
                own = for_entry(self.plain, spec_spell(self.plain, name))
                seeded = for_entry(self.witch_hunter, spec_spell(self.witch_hunter, name))
                expected = base_steps(own)
                if name == BLACK_KNIGHT:
                    expected = expected[:1] + [{'action': 'learn', 'actor': 'caster', 'spell': spell_id}
                                               for spell_id in (VALKYRS_GRIP, SEEDED_SET_SPELL)] + expected[1:]
                self.assertEqual(base_steps(seeded), expected)
        templar = load_fixture_class_file(TEMPLAR_CLASS_ID)
        self.assertEqual(learned(base_steps(templar)), [])

    def test_a_mutant_that_learns_every_set_spell_is_caught(self):
        def leaking(class_file, name):
            return [spell_id for spells in class_file.get(WEAPON_SET_SPELLS, {}).values() for spell_id in spells]
        with mock.patch.object(profile, 'weapon_set_spells', leaking):
            leaked = learned(base_steps(for_entry(self.witch_hunter, spec_spell(self.witch_hunter, INQUISITION))))
        self.assertEqual(leaked, [VALKYRS_GRIP, SEEDED_SET_SPELL])
        self.assertNotEqual(leaked, learned(base_steps(for_entry(self.witch_hunter,
                                                                 spec_spell(self.witch_hunter, INQUISITION)))))

    def test_a_key_that_is_not_a_set_or_a_value_that_is_not_spell_ids_is_refused(self):
        check_weapon_set_spells(self.witch_hunter)
        check_weapon_set_spells(self.plain)
        for name, field in (('unknown set', {'Valkyr': [VALKYRS_GRIP]}),
                            ('empty', {BLACK_KNIGHT: []}),
                            ('not a list', {BLACK_KNIGHT: VALKYRS_GRIP}),
                            ('text id', {BLACK_KNIGHT: [str(VALKYRS_GRIP)]}),
                            ('boolean', {BLACK_KNIGHT: [True]}),
                            ('zero', {BLACK_KNIGHT: [0]}),
                            ('twice', {BLACK_KNIGHT: [VALKYRS_GRIP, VALKYRS_GRIP]})):
            with self.subTest(case=name), self.assertRaisesRegex(ValueError, WEAPON_SET_SPELLS):
                check_weapon_set_spells({**self.plain, WEAPON_SET_SPELLS: field})
        templar = load_fixture_class_file(TEMPLAR_CLASS_ID)
        with self.assertRaisesRegex(ValueError, 'not in weapon_sets'):
            check_weapon_set_spells({**templar, WEAPON_SET_SPELLS: {'Valkyr': [VALKYRS_GRIP]}})

    def test_loading_a_class_file_runs_the_check(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / 'seeded.json'
            path.write_text(json.dumps({**self.plain, WEAPON_SET_SPELLS: {'Valkyr': [1]}}), encoding='utf-8')
            with self.assertRaisesRegex(ValueError, 'Valkyr is not in weapon_sets'):
                class_file_among([path], WITCH_HUNTER_CLASS_ID)

    def test_a_scenario_that_learns_a_set_spell_again_while_it_is_learned_is_refused(self):
        entry = for_entry(self.witch_hunter, spec_spell(self.witch_hunter, BLACK_KNIGHT))
        relearn = {'action': 'learn', 'actor': 'caster', 'spell': VALKYRS_GRIP}
        unlearn = {'action': 'unlearn', 'actor': 'caster', 'spell': VALKYRS_GRIP}
        steps = base_steps(entry)
        check_weapon_set_relearns(entry, 'seeded', {'steps': steps})
        check_weapon_set_relearns(entry, 'seeded', {'steps': steps + [unlearn, relearn]})
        with self.assertRaisesRegex(ValueError, f'seeded learns {VALKYRS_GRIP} again'):
            check_weapon_set_relearns(entry, 'seeded', {'steps': steps + [relearn]})
        inquisition = for_entry(self.witch_hunter, spec_spell(self.witch_hunter, INQUISITION))
        check_weapon_set_relearns(inquisition, 'seeded', {'steps': base_steps(inquisition) + [relearn]})
        plain = for_entry(self.plain, spec_spell(self.plain, BLACK_KNIGHT))
        check_weapon_set_relearns(plain, 'seeded', {'steps': base_steps(plain) + [relearn, relearn]})


class WeaponSetRelearnWriterTest(unittest.TestCase):
    def test_the_manifest_writer_refuses_a_relearn_before_writing_the_scenario(self):
        from conformance import ManifestWriter
        witch_hunter = {**load_class_file(WITCH_HUNTER_CLASS_ID), WEAPON_SET_SPELLS: {BLACK_KNIGHT: [VALKYRS_GRIP]}}
        entry = for_entry(witch_hunter, spec_spell(witch_hunter, BLACK_KNIGHT))
        relearn = {'action': 'learn', 'actor': 'caster', 'spell': VALKYRS_GRIP}
        with tempfile.TemporaryDirectory() as folder:
            writer = ManifestWriter(witch_hunter, Path(folder))
            with self.assertRaisesRegex(ValueError, f'relearn-seed learns {VALKYRS_GRIP} again'):
                writer.add('relearn-seed', 'passive', None, VALKYRS_GRIP, [],
                           {'steps': base_steps(entry) + [relearn]})
            self.assertEqual((writer.entries, list(Path(folder).rglob('*'))), ([], []))


class EntryWeaponSetTest(unittest.TestCase):
    DARK_PENANCE_AGILITY = 5
    BLACK_KNIGHT_AURA = 10

    def setUp(self):
        self.witch_hunter = load_class_file(WITCH_HUNTER_CLASS_ID)

    def generated(self, entry):
        from conformance import ManifestWriter, add_behaviour
        with tempfile.TemporaryDirectory() as folder:
            (Path(folder) / 'scenarios').mkdir()
            writer = ManifestWriter(self.witch_hunter, Path(folder))
            add_behaviour(writer, entry)
            return json.loads((Path(folder) / writer.entries[0]['file']).read_text(encoding='utf-8'))

    def generated_all(self, entry):
        from conformance import ManifestWriter, add_behaviour
        with tempfile.TemporaryDirectory() as folder:
            (Path(folder) / 'scenarios').mkdir()
            writer = ManifestWriter(self.witch_hunter, Path(folder))
            add_behaviour(writer, entry)
            return [json.loads((Path(folder) / item['file']).read_text(encoding='utf-8')) for item in writer.entries]

    def test_an_entry_weapon_set_replaces_the_spell_set(self):
        black_knight_spell = spec_spell(self.witch_hunter, BLACK_KNIGHT)
        self.assertEqual(for_entry(self.witch_hunter, black_knight_spell)['weapon_set'], BLACK_KNIGHT)
        chosen = for_entry(self.witch_hunter, black_knight_spell, INQUISITION)
        self.assertEqual(chosen['weapon_set'], INQUISITION)
        self.assertEqual(equips(base_steps(chosen)), [(SCIMITAR, 15), (SCIMITAR, 16)])

    def test_an_unknown_entry_weapon_set_or_one_without_sets_is_refused(self):
        with self.assertRaisesRegex(ValueError, "weapon_set 'Shieldbearer' is not a set of weapon_sets"):
            for_entry(self.witch_hunter, NOCTIS_BLADE, 'Shieldbearer')
        with self.assertRaisesRegex(ValueError, 'is not a set of weapon_sets'):
            for_entry(load_fixture_class_file(TEMPLAR_CLASS_ID), NOCTIS_BLADE, INQUISITION)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_a_generated_entry_wears_its_weapon_set_and_says_so(self):
        entry = self.witch_hunter['behaviours'][self.DARK_PENANCE_AGILITY]
        self.assertEqual(self.witch_hunter['spell_weapon_sets'][str(entry['spell'])], BLACK_KNIGHT)
        plain = self.generated(entry)
        chosen = self.generated({**entry, 'weapon_set': INQUISITION})
        self.assertEqual(equips(plain['steps']), [(ZWEIHANDER, 15)])
        self.assertEqual(equips(chosen['steps']), [(SCIMITAR, 15), (SCIMITAR, 16)])
        self.assertEqual(entry['kind'], 'metric_delta')
        self.assertNotIn('weapon_set override', plain['contract'])
        self.assertNotIn('weapon_set field', chosen['contract'])
        self.assertIn(f' Per-entry weapon_set override equips {INQUISITION}.', chosen['contract'])

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_the_expiry_scenario_of_a_weapon_set_entry_says_so_too(self):
        entry = self.witch_hunter['behaviours'][self.BLACK_KNIGHT_AURA]
        self.assertEqual(entry['kind'], 'cast_applies_aura')
        plain = self.generated_all(entry)
        chosen = self.generated_all({**entry, 'weapon_set': INQUISITION})
        self.assertEqual(len(chosen), 2)
        self.assertNotIn('weapon_set field', plain[1]['contract'])
        for scenario in chosen:
            self.assertTrue(scenario['contract'].endswith(f'The entry starts from the {INQUISITION} weapon set (its '
                                                          f'weapon_set field), not its spell\'s set.'))
        self.assertEqual(equips(chosen[1]['steps']), [(SCIMITAR, 15), (SCIMITAR, 16)])


class WeaponSetCheckTest(unittest.TestCase):
    def setUp(self):
        self.witch_hunter = load_class_file(WITCH_HUNTER_CLASS_ID)

    def test_the_class_file_sets_pass_the_check(self):
        check_weapon_sets(self.witch_hunter)
        self.assertEqual(self.witch_hunter['default_weapon_set'], HOUNDMASTER)
        self.assertEqual(self.witch_hunter['weapon'], self.witch_hunter['weapon_sets'][HOUNDMASTER][MAIN_HAND])

    def test_an_unknown_set_name_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'Shieldbearer'):
            check_weapon_sets({**self.witch_hunter, 'spell_weapon_sets': {str(NOCTIS_BLADE): 'Shieldbearer'}})
        with self.assertRaisesRegex(ValueError, 'Shieldbearer'):
            check_weapon_sets({**self.witch_hunter, 'default_weapon_set': 'Shieldbearer'})

    def test_a_hand_in_the_wrong_slot_or_a_missing_hand_is_refused(self):
        sets = self.witch_hunter['weapon_sets']
        swapped = {**sets, INQUISITION: {**sets[INQUISITION], OFF_HAND: sets[INQUISITION][MAIN_HAND]}}
        with self.assertRaisesRegex(ValueError, 'not in slot 16'):
            check_weapon_sets({**self.witch_hunter, 'weapon_sets': swapped})
        missing = {**sets, BOLTSLINGER: {RANGED: sets[BOLTSLINGER][RANGED]}}
        with self.assertRaisesRegex(ValueError, 'needs the hands'):
            check_weapon_sets({**self.witch_hunter, 'weapon_sets': missing})

    def test_a_weapon_other_than_the_default_main_hand_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'default weapon set main hand'):
            check_weapon_sets({**self.witch_hunter,
                               'weapon': self.witch_hunter['weapon_sets'][BLACK_KNIGHT][MAIN_HAND]})


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class WeaponSetDataTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.witch_hunter = load_class_file(WITCH_HUNTER_CLASS_ID)
        cls.records = records_of(cls.witch_hunter)

    def test_every_set_weapon_subclass_is_the_item_record_subclass(self):
        table = DataSet(DBC_DIR).load('Item')[0]
        items = {item: (item_class, subclass) for item, item_class, subclass
                 in (ITEM_RECORD.unpack_from(table.record(row)) for row in range(table.rows))}
        for name, hands in self.witch_hunter['weapon_sets'].items():
            for hand, weapon in hands.items():
                if weapon is not None:
                    with self.subTest(set=name, hand=hand):
                        self.assertEqual(items[weapon['item']], (2, weapon['subclass']))

    def test_spell_weapon_sets_follow_the_advancement_tab_unless_the_dbc_requirement_excludes_it(self):
        dbc = dataset(DBC_DIR)
        types = class_type_ids(dbc, WITCH_HUNTER_CLASS_ID)
        rank_fields = [f'RankSpell[{slot}]' for slot in range(RANK_SLOTS)]
        tab_of = {fields[field]: fields['Tab']
                  for _, fields in table_rows(dbc, 'CharacterAdvancement', ['ClassType', 'Tab'] + rank_fields)
                  if fields['ClassType'] in types for field in rank_fields if fields[field]}
        extra_ids = [entry['spell'] for entry in self.witch_hunter.get('extra_spells', [])]
        extra_ranks = set()
        expected = {}
        for class_spell in class_spells(DBC_DIR, WITCH_HUNTER_CLASS_ID, HEADER, self.witch_hunter['level'],
                                        extra_ids):
            tab = next((tab_of[rank] for rank in class_spell.ranks if rank in tab_of), None)
            if tab in TAB_WEAPON_SETS:
                for rank in class_spell.ranks:
                    expected[str(rank)] = armed_for(
                        {**self.witch_hunter, 'spell_weapon_sets': {str(rank): TAB_WEAPON_SETS[tab]}},
                        self.records, rank)['weapon_set']
            elif class_spell.spell_id in extra_ids:
                extra_ranks.update(str(rank) for rank in class_spell.ranks)
        actual = self.witch_hunter['spell_weapon_sets']
        self.assertEqual({spell: name for spell, name in actual.items() if spell not in extra_ranks}, expected)
        for spell in sorted(extra_ranks):
            with self.subTest(extra_spell=spell):
                self.assertIn(spell, actual)
                self.assertEqual(armed_for(self.witch_hunter, self.records, int(spell))['weapon_set'], actual[spell])

    def test_two_handed_and_ranged_spells_take_their_sets_from_the_dbc(self):
        for spell_id in (NOCTIS_BLADE, GRASP_OF_THE_UNDYING_LEECH, WIDE_SWINGS, GRASP_OF_THE_UNDYING):
            with self.subTest(spell=spell_id):
                black_knight = armed_for(self.witch_hunter, self.records, spell_id)
                self.assertEqual(black_knight['weapon_set'], BLACK_KNIGHT)
        damnation = armed_for(self.witch_hunter, self.records, DAMNATION_MAX_RANK)
        self.assertEqual((damnation['weapon_set'], damnation['weapon']['item']), (BOLTSLINGER, HEAVY_CROSSBOW))
        dusk_blade = armed_for(self.witch_hunter, self.records, DUSK_BLADE)
        self.assertEqual((dusk_blade['weapon_set'], equips(base_steps(dusk_blade))),
                         (INQUISITION, [(SCIMITAR, 15), (SCIMITAR, 16)]))

    def test_the_weapon_note_names_a_set_taken_over_the_spec_set(self):
        self.assertEqual(weapon_note(self.witch_hunter, armed_for(self.witch_hunter, self.records, NOCTIS_BLADE),
                                     self.records, NOCTIS_BLADE), '')
        note = weapon_note(self.witch_hunter,
                           armed_for(self.witch_hunter, self.records, GRASP_OF_THE_UNDYING_LEECH),
                           self.records, GRASP_OF_THE_UNDYING_LEECH)
        self.assertTrue(note.startswith(f'; weapon set {BLACK_KNIGHT} ({HOUNDMASTER}: '), note)


def with_masks(class_file, masks):
    return {**class_file, SERVER_INVENTORY_MASKS: masks}


class ServerInventoryMaskCheckTest(unittest.TestCase):
    def setUp(self):
        self.witch_hunter = load_class_file(WITCH_HUNTER_CLASS_ID)
        self.entry = {'mask': REPAIRED_TORMENTOR_MASK, 'source': 'AscensionClassMechanics.cpp:1006-1019'}

    def test_the_class_file_entry_passes_and_carries_the_repaired_mask(self):
        check_server_inventory_masks(self.witch_hunter)
        self.assertEqual(self.witch_hunter[SERVER_INVENTORY_MASKS][str(TORMENTOR_RANK_6)]['mask'],
                         REPAIRED_TORMENTOR_MASK)
        check_server_inventory_masks({'class_id': 0})

    def test_an_entry_without_a_server_source_is_refused(self):
        for entry in ({'mask': REPAIRED_TORMENTOR_MASK}, {**self.entry, 'source': ' '},
                      {**self.entry, 'source': 7}):
            with self.subTest(entry=entry), self.assertRaisesRegex(ValueError, 'mask and source|server source'):
                check_server_inventory_masks(with_masks(self.witch_hunter, {'1': entry}))

    def test_an_entry_with_an_extra_field_or_a_mask_that_is_not_a_positive_integer_is_refused(self):
        cases = ({**self.entry, 'reason': 'x'}, {**self.entry, 'mask': 0}, {**self.entry, 'mask': True},
                 {**self.entry, 'mask': '71335936'})
        for entry in cases:
            with self.subTest(entry=entry), self.assertRaises(ValueError):
                check_server_inventory_masks(with_masks(self.witch_hunter, {'1': entry}))

    def test_an_absent_entry_keeps_the_dbc_requirement_and_a_mask_dropping_dbc_bits_is_refused(self):
        requirement = spell(2, RANGED_MASK, OFF_HAND_TYPE_MASK)
        self.assertIs(server_requirement({'class_id': 0}, TORMENTOR_RANK_6, requirement), requirement)
        self.assertIs(server_requirement(self.witch_hunter, 1, requirement), requirement)
        self.assertEqual(server_requirement(self.witch_hunter, TORMENTOR_RANK_6, requirement)
                         ['EquippedItemInventoryTypeMask'], REPAIRED_TORMENTOR_MASK)
        dropping = with_masks(self.witch_hunter, {str(TORMENTOR_RANK_6): {**self.entry, 'mask': 1 << RANGED_TYPE}})
        with self.assertRaisesRegex(ValueError, 'drops bits of the DBC mask 4194304'):
            server_requirement(dropping, TORMENTOR_RANK_6, requirement)


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class ServerInventoryMaskDataTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.witch_hunter = load_class_file(WITCH_HUNTER_CLASS_ID)
        cls.records = records_of(cls.witch_hunter)
        cls.without = {key: value for key, value in cls.witch_hunter.items() if key != SERVER_INVENTORY_MASKS}
        cls.mutant = with_masks(cls.witch_hunter, {str(TORMENTOR_RANK_6): {
            'mask': OFF_HAND_TYPE_MASK | 1 << RANGED_TYPE, 'source': 'mutant without INVTYPE_RANGEDRIGHT'}})

    def crossbow(self, class_file):
        return armed_for(class_file, self.records, TORMENTOR_RANK_6)['weapon']

    def test_the_raw_dbc_mask_excludes_the_boltslinger_crossbow(self):
        weapon = self.crossbow(self.without)
        self.assertEqual((weapon['item'], weapon['inventory_type']), (HEAVY_CROSSBOW, RANGED_RIGHT_TYPE))
        self.assertEqual(equip_requirement(self.records, TORMENTOR_RANK_6)['EquippedItemInventoryTypeMask'],
                         OFF_HAND_TYPE_MASK)
        self.assertEqual(unfit_reason(weapon, equip_requirement(self.records, TORMENTOR_RANK_6, self.without)),
                         'EquippedItemInventoryTypeMask 4194304 excludes the reference weapon inventory type 26')

    def test_the_server_repaired_mask_fits_the_crossbow_and_the_mutant_stays_unmodelled(self):
        weapon = self.crossbow(self.witch_hunter)
        self.assertEqual(weapon['item'], HEAVY_CROSSBOW)
        self.assertEqual(weapon_requirement(self.records, TORMENTOR_RANK_6, self.witch_hunter)
                         ['EquippedItemInventoryTypeMask'], REPAIRED_TORMENTOR_MASK)
        self.assertIsNone(unfit_reason(weapon, equip_requirement(self.records, TORMENTOR_RANK_6, self.witch_hunter)))
        unsplit = {key: value for key, value in self.witch_hunter.items() if key != 'rank_hit_effects'}
        with self.assertRaises(Unmodelled) as passed:
            reference_hit_model(unsplit, TORMENTOR_RANK_6)
        self.assertEqual(str(passed.exception), "effects of several hit models: ['periodic_damage', 'school']")
        for class_file, mask in ((self.without, OFF_HAND_TYPE_MASK), (self.mutant, OFF_HAND_TYPE_MASK | 1 << 15)):
            with self.subTest(mask=mask), self.assertRaises(Unmodelled) as raised:
                reference_hit_model(class_file, TORMENTOR_RANK_6)
            self.assertEqual(str(raised.exception),
                             f'EquippedItemInventoryTypeMask {mask} excludes the reference weapon inventory type 26')


class OffHandGrantTests(unittest.TestCase):
    WEAPON = {'item': 30754, 'slot': 16, 'subclass': 4, 'min_damage': 51.63, 'max_damage': 82.65, 'speed_ms': 1800,
              'inventory_type': 13, 'normalized_speed': 2.4, 'skill_line': 54}

    def test_grants_are_learned_before_the_off_hand_is_equipped(self):
        steps = profile.off_hand_steps(30754, (707072,))
        self.assertEqual([(step['action'], step.get('spell', step.get('item'))) for step in steps],
                         [('learn', 707072), ('add_item', 30754), ('equip', 30754)])

    def test_mutant_without_grants_the_steps_are_today_s(self):
        self.assertEqual(profile.off_hand_steps(30754), profile.off_hand_steps(30754, ()))
        self.assertNotIn('learn', [step['action'] for step in profile.off_hand_steps(30754)])

    def test_off_hand_grants_are_a_list_of_spell_ids(self):
        class_file = {'off_hand_weapons': [{**self.WEAPON, 'grants': [707072]}]}
        self.assertEqual(profile.off_hand_weapon(class_file, 30754)['grants'], [707072])
        for grants in (707072, [0], ['707072'], [True]):
            with self.subTest(grants=grants), self.assertRaisesRegex(ValueError, 'grants'):
                profile.off_hand_weapon({'off_hand_weapons': [{**self.WEAPON, 'grants': grants}]}, 30754)


class TokenReadsTest(unittest.TestCase):
    CLASS_FILE = {'level': 60, 'race': 1, 'class_id': 29}

    def measured(self, healing):
        values = {'attack_power': 1.0, 'ranged_attack_power': 1.0}
        values.update({f'spell_power {school}': 0.0 for school in range(1, 7)})
        values.update({f'stat {stat}': 0.0 for stat in range(5)})
        values.update({f'healing_power {school}': amount for school, amount in zip(range(1, 7), healing)})
        return values

    def test_a_class_without_token_reads_keeps_every_switch_off(self):
        caster = profile.caster_stats_from(self.measured([30.0] * 6), self.CLASS_FILE)
        self.assertEqual(caster.token_reads, frozenset())
        self.assertIsNone(caster.bonus_healing)
        self.assertEqual(profile.healing_power_steps(self.CLASS_FILE), [])

    def test_an_unknown_token_read_is_refused(self):
        with self.assertRaises(ValueError):
            profile.token_reads({**self.CLASS_FILE, 'token_reads': ['misc_value', 'guess']})

    def test_bonus_healing_reads_six_equal_school_reads_or_nothing(self):
        class_file = {**self.CLASS_FILE, 'token_reads': ['bonus_healing']}
        steps = profile.healing_power_steps(class_file)
        self.assertEqual([(step['label'], step['metric'], step['school']) for step in steps],
                         [(f'healing_power {school}', 'healing_power', school) for school in range(1, 7)])
        self.assertEqual(profile.caster_stats_from(self.measured([30.0] * 6), class_file).bonus_healing, 30.0)
        self.assertIsNone(profile.caster_stats_from(self.measured([30.0] * 5 + [40.0]), class_file).bonus_healing)
        self.assertIsNone(profile.caster_stats_from(self.measured([30.0] * 5), class_file).bonus_healing)


BEETLE_FORM, SPIDER_FORM = 803183, 800841
FORM_CLASS = {'class_id': 29, FORM_BEFORE_POWER: [BEETLE_FORM, SPIDER_FORM]}
POWER = {'action': 'set_power', 'actor': 'caster', 'power': 1, 'value': 500}
RESET = {'action': 'reset_cooldown', 'actor': 'caster', 'spell': 803193}
BEETLE = {'action': 'set_aura', 'actor': 'caster', 'spell': BEETLE_FORM, 'stacks': 1}
OTHER_AURA = {'action': 'set_aura', 'actor': 'caster', 'spell': 823764, 'stacks': 1}
CAST = {'action': 'cast', 'actor': 'caster', 'spell': 803193, 'target': 'dummy'}
READ = {'action': 'assert', 'actor': 'caster', 'metric': 'power', 'label': 'rage'}


class FormBeforePowerTest(unittest.TestCase):
    def test_a_listed_form_moves_before_the_first_power_step_of_its_fixture_run(self):
        scenario = {'name': 's', 'steps': [POWER, RESET, BEETLE, CAST, READ]}
        self.assertEqual(hoisted_forms(FORM_CLASS, scenario)['steps'], [BEETLE, POWER, RESET, CAST, READ])
        self.assertEqual(scenario['steps'], [POWER, RESET, BEETLE, CAST, READ])

    def test_other_auras_keep_their_place_and_hoisted_forms_keep_their_order(self):
        spider = {**BEETLE, 'spell': SPIDER_FORM}
        steps = [OTHER_AURA, POWER, OTHER_AURA, spider, RESET, BEETLE, CAST]
        self.assertEqual(hoisted_forms(FORM_CLASS, {'steps': steps})['steps'],
                         [OTHER_AURA, spider, BEETLE, POWER, OTHER_AURA, RESET, CAST])

    def test_a_form_never_crosses_a_cast_a_read_or_a_wait(self):
        for barrier in (CAST, READ, {'action': 'wait', 'ms': 100}, {**POWER, 'actor': 'dummy'}):
            with self.subTest(barrier=barrier):
                steps = [POWER, barrier, BEETLE, CAST]
                scenario = {'steps': steps}
                self.assertIs(hoisted_forms(FORM_CLASS, scenario), scenario)
        steps = [POWER, CAST, POWER, BEETLE, READ]
        self.assertEqual(hoisted_forms(FORM_CLASS, {'steps': steps})['steps'], [POWER, CAST, BEETLE, POWER, READ])

    def test_without_the_key_or_a_power_step_the_scenario_is_returned_untouched(self):
        scenario = {'steps': [POWER, RESET, BEETLE, CAST]}
        self.assertIs(hoisted_forms({'class_id': 29}, scenario), scenario)
        unpowered = {'steps': [RESET, BEETLE, CAST]}
        self.assertIs(hoisted_forms(FORM_CLASS, unpowered), unpowered)
        targeted = {'steps': [POWER, {**BEETLE, 'target': 'dummy'}, CAST]}
        self.assertIs(hoisted_forms(FORM_CLASS, targeted), targeted)

    def test_the_key_must_be_a_non_empty_list_of_distinct_positive_ids(self):
        check_form_before_power({'class_id': 29})
        check_form_before_power(FORM_CLASS)
        for forms in ([], [BEETLE_FORM, BEETLE_FORM], [0], [True], ['803183'], BEETLE_FORM):
            with self.subTest(forms=forms), self.assertRaisesRegex(ValueError, FORM_BEFORE_POWER):
                check_form_before_power({FORM_BEFORE_POWER: forms})

    def test_the_manifest_writer_writes_the_hoisted_scenario(self):
        from conformance import ManifestWriter
        with tempfile.TemporaryDirectory() as folder, \
                mock.patch('conformance.run.validate', side_effect=lambda scenario, clock: scenario):
            writer = ManifestWriter(FORM_CLASS, Path(folder))
            (Path(folder) / 'scenarios').mkdir()
            writer.add('form-seed', 'passive', None, BEETLE_FORM, [], {'steps': [POWER, RESET, BEETLE, CAST]})
            written = json.loads((Path(folder) / 'scenarios' / 'form-seed.json').read_text(encoding='utf-8'))
            self.assertEqual([step['action'] for step in written['steps']],
                             ['set_aura', 'set_power', 'reset_cooldown', 'cast'])



class ClassFileAmongTest(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.first = Path(folder.name) / 'first.json'
        self.second = Path(folder.name) / 'second.json'
        self.first.write_text(json.dumps({'class_id': 91, 'spells': [1, 2]}), encoding='utf-8')
        self.second.write_text(json.dumps({'class_id': 92, 'spells': [3]}), encoding='utf-8')

    def test_a_repeated_load_parses_each_unchanged_file_once(self):
        with mock.patch('profile.json.loads', wraps=json.loads) as loads:
            for _ in range(3):
                self.assertEqual(class_file_among([self.first, self.second], 92), {'class_id': 92, 'spells': [3]})
        self.assertEqual(loads.call_count, 2)

    def test_every_load_returns_its_own_copy(self):
        loaded = class_file_among([self.first], 91)
        loaded['spells'].append(99)
        loaded['added'] = True
        self.assertEqual(class_file_among([self.first], 91), {'class_id': 91, 'spells': [1, 2]})
        self.assertIsNot(class_file_among([self.first], 91), class_file_among([self.first], 91))

    def test_a_rewritten_file_is_parsed_again(self):
        self.assertEqual(class_file_among([self.first], 91)['spells'], [1, 2])
        self.first.write_text(json.dumps({'class_id': 91, 'spells': [7, 8]}), encoding='utf-8')
        self.assertEqual(class_file_among([self.first], 91)['spells'], [7, 8])
        self.first.write_text(json.dumps({'class_id': 93, 'spells': [7, 8]}), encoding='utf-8')
        with self.assertRaisesRegex(ValueError, 'No class file for class 91'):
            class_file_among([self.first], 91)

    def test_the_first_listed_file_of_the_class_wins_and_checks_still_run(self):
        self.second.write_text(json.dumps({'class_id': 91, 'spells': [4]}), encoding='utf-8')
        self.assertEqual(class_file_among([self.second, self.first], 91)['spells'], [4])
        self.first.write_text(json.dumps({'class_id': 91, WEAPON_SET_SPELLS: {'Valkyr': [1]}}), encoding='utf-8')
        for _ in range(2):
            with self.assertRaisesRegex(ValueError, 'weapon_sets'):
                class_file_among([self.first], 91)


if __name__ == '__main__':
    unittest.main()
