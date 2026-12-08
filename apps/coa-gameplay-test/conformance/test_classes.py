from pathlib import Path
import re
import struct
import tempfile
import unittest

from classes import (PROGRESSION_HEADER, ClassSpell, DataSet, advancement_levels, class_skill_lines, class_spells,
                     code_rank_chains, dataset, progression_chains, ranks_above_level, reached_class_ranks,
                     reached_replacement_ranks, replacement_header_for, table_rows, talent_replacement_chains)
from profile import load_class_file, load_fixture_class_file
from snapshots import FINISHED_CLASSES
import schemas

DBC_DIR = Path('/srv/coa/server-data/dbc')
HEADER = Path(__file__).resolve().parents[3] / 'src/server/coa/AscensionSpellProgressionData.h'

TEMPLAR_CLASS_ID = 19
NECROMANCER_CLASS_ID = 23
KIT_CITATION = re.compile(
    r'^ascensionsidekick data\.js coaKits Necromancer (Death|Rime|Animation) kit, fetched \d{4}-\d\d-\d\d$')
OWNER_RULING_CITATION = re.compile(r'^owner ruling Q-[a-z0-9-]+, \d{4}-\d\d-\d\d$')
NECROMANCER_LOGGED_UNDER_ANOTHER_NAME = {500970: 'Raise: Greater Skeletal Warrior', 562210: 'Siphon Mana'}
TEMPLAR_SPELL_IDS = 172
TEMPLAR_SPELL_IDS_WITH_RANKS = 221
SHARED_CLASS_TYPE = 12
ARGENT_BLADE = 804929
ARGENT_BLADE_RANKS = (804929, 807263, 807264, 807265, 807266, 807267, 807268)
RIGHTEOUS_LUNGE = 801443
HOLY_CLEAVE = 801445
RIGHTEOUS_TEMPEST = 805410
STAFF_SUBCLASS = 10
TEMPLAR_SKILL_LINES = [70, 71, 72, 136]

SPELL_RECORD_BYTES = 936
ADVANCEMENT_RECORD_BYTES = 692
CLASS_TYPE_RECORD_BYTES = 92
PASSIVE = 0x40
CITATION = re.compile(r'^\d{4}-\d\d-\d\d \d\d:\d\d:\d\d\.\d{3}, spell (\d+) (.+), '
                      r'Ascension combat log, private archive$')
TEMPLE_GUARDIAN = 801165
TEMPLE_GUARDIAN_RANK_6 = 803796
KNIGHT_OF_XOROTH_CLASS_ID = 17
WARBRINGER_CHAIN = [(802582, 18), (802583, 28), (802584, 36), (802585, 44), (802586, 52)]
SHIELDGORE_CHAIN = [(806869, 18), (806870, 26), (806871, 34), (806872, 42), (806873, 50), (806874, 58)]
SINGLE_RANK_REPLACEMENT_CLASSES = (12, 14, 15, 20, 30, 32)
FINISHED_CLASS_IDS = (12, 13, 14, 15, 19, 21, 23, 25, 26, 27, 30, 31)
PYROMANCER_CLASS_ID = 24
ECHO_OF_NOZDORMU_RANKS = [802174, 803407, 803408, 803409, 803410, 578307, 578308, 578309, 567589, 567590]
ECHO_OF_NOZDORMU_LEVELS = [11, 18, 24, 30, 34, 40, 44, 50, 56, 60]


def wdbc(rows, fields, size, strings):
    return struct.pack('<4s4I', b'WDBC', len(rows), fields, size, len(strings)) + b''.join(rows) + strings


def write_fixture(directory: Path, header: Path):
    registry = schemas.registry()
    offsets = {table: {column.name: column.offset for column in registry[table].columns}
               for table in ('Spell', 'CharacterAdvancement', 'CharacterAdvancementClassTypes')}
    names = {100: 'Alpha', 101: 'Beta', 200: 'Gamma', 300: 'Delta', 400: 'Epsilon', 500: 'Zeta', 600: 'Eta',
             601: 'Eta', 700: 'Eta', 701: 'Eta', 800: 'Theta', 801: 'Theta', 900: 'Theta'}
    strings, name_offset = b'\0', {}
    for spell_id, name in names.items():
        name_offset[spell_id] = len(strings)
        strings += name.encode() + b'\0'

    def spell(spell_id, attributes, base_level=0, triggered=0):
        row = bytearray(SPELL_RECORD_BYTES)
        struct.pack_into('<I', row, offsets['Spell']['Id'], spell_id)
        struct.pack_into('<I', row, offsets['Spell']['Attributes'], attributes)
        struct.pack_into('<I', row, offsets['Spell']['BaseLevel'], base_level)
        struct.pack_into('<I', row, offsets['Spell']['SpellName[enUS]'], name_offset[spell_id])
        struct.pack_into('<I', row, offsets['Spell']['EffectTriggerSpell[1]'], triggered)
        return bytes(row)

    def advancement(identity, class_type, level, *rank_spells):
        row = bytearray(ADVANCEMENT_RECORD_BYTES)
        struct.pack_into('<I', row, offsets['CharacterAdvancement']['ID'], identity)
        struct.pack_into('<I', row, offsets['CharacterAdvancement']['ClassType'], class_type)
        struct.pack_into('<I', row, offsets['CharacterAdvancement']['RequiredLevel'], level)
        for slot, spell_id in enumerate(rank_spells):
            struct.pack_into('<I', row, offsets['CharacterAdvancement'][f'RankSpell[{slot}]'], spell_id)
        return bytes(row)

    def class_type(identity, class_id, custom):
        row = bytearray(CLASS_TYPE_RECORD_BYTES)
        struct.pack_into('<I', row, offsets['CharacterAdvancementClassTypes']['ID'], identity)
        struct.pack_into('<I', row, offsets['CharacterAdvancementClassTypes']['ClassID'], class_id)
        struct.pack_into('<I', row, offsets['CharacterAdvancementClassTypes']['CustomClass'], custom)
        return bytes(row)

    spells = [spell(100, 0), spell(101, 0), spell(200, PASSIVE), spell(300, 0), spell(400, 0, 7), spell(500, 0),
              spell(600, 0, 11, 700), spell(601, 0, 20, 701), spell(700, 0, 11), spell(701, 0, 20),
              spell(800, 0, 11, 900), spell(801, 0, 20), spell(900, 0, 11)]
    advancements = [advancement(1, 5, 10, 100, 101), advancement(2, 5, 20, 200), advancement(3, 6, 30, 300),
                    advancement(4, 7, 40, 400), advancement(5, 8, 50, 500)]
    class_types = [class_type(5, 19, 1), class_type(6, 19, 0), class_type(7, 20, 1), class_type(8, 10, 0),
                   class_type(9, 21, 1)]
    (directory / 'Spell.dbc').write_bytes(wdbc(spells, 234, SPELL_RECORD_BYTES, strings))
    (directory / 'CharacterAdvancement.dbc').write_bytes(wdbc(advancements, 179, ADVANCEMENT_RECORD_BYTES, b'\0'))
    (directory / 'CharacterAdvancementClassTypes.dbc').write_bytes(
        wdbc(class_types, 23, CLASS_TYPE_RECORD_BYTES, b'\0'))
    header.write_text('\n'.join([
        'inline constexpr std::array<Rank, 5> Ranks =', '{{',
        '    { 19, 200, 201, 30 },', '    { 19, 200, 202, 58 },', '    { 19, 200, 203, 64 },',
        '    { 19, 999, 998, 12 },', '    { 20, 400, 401, 10 },', '    { 21, 600, 601, 20 },',
        '    { 21, 800, 801, 20 },', '}};', '']), encoding='utf-8')
    replacement_header_for(header).write_text('\n'.join([
        'inline constexpr std::array<TalentReplacement, 4> TalentReplacements =', '{{',
        '    { 22, 7, 900, 400, {{', '        { 500, 0 }, { 501, 18 },', '        { 502, 52 }', '    }} },',
        '    { 22, 7, 901, 300, {{ { 600, 0 } }} },', '    { 19, 5, 902, 100, {{ { 200, 0 }, { 204, 40 } }} },',
        '    { 32, 0, 903, 101, {{ { 700, 0 }, { 701, 10 } }}, true, 3 }', '}};', '']), encoding='utf-8')


class FixtureClassSpellTest(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.directory = Path(self.temp.name)
        self.header = self.directory / 'progression.h'
        write_fixture(self.directory, self.header)

    def tearDown(self):
        self.temp.cleanup()

    def test_only_custom_class_types_of_the_class_are_listed(self):
        spells = class_spells(self.directory, 19, self.header)
        self.assertEqual([spell.spell_id for spell in spells], [100, 101, 200])
        self.assertEqual([spell.spell_id for spell in class_spells(self.directory, 20, self.header)], [400])

    def test_non_custom_class_id_is_rejected(self):
        with self.assertRaises(ValueError):
            class_spells(self.directory, 10, self.header)

    def test_ranks_follow_the_progression_header_in_order(self):
        spells = {spell.spell_id: spell for spell in class_spells(self.directory, 19, self.header)}
        self.assertEqual(spells[200].ranks, (200, 201, 202, 203))
        self.assertEqual(spells[100].ranks, (100,))
        self.assertEqual({spell.spell_id: spell.ranks for spell in class_spells(self.directory, 20, self.header)},
                         {400: (400, 401)})

    def test_max_rank_depends_on_the_character_level(self):
        by_level = {level: {spell.spell_id: spell.max_rank
                            for spell in class_spells(self.directory, 19, self.header, level)}
                    for level in (20, 30, 57, 58, 60, 64)}
        self.assertEqual([by_level[level][200] for level in (20, 30, 57, 58, 60, 64)],
                         [200, 201, 201, 202, 202, 203])
        self.assertEqual(by_level[60][100], 100)

    def test_ranks_above_level_are_the_progression_ranks_learned_past_the_character_level(self):
        self.assertEqual(ranks_above_level(self.directory, 19, self.header, 60), {203})
        self.assertEqual(ranks_above_level(self.directory, 19, self.header, 64), set())
        self.assertEqual(ranks_above_level(self.directory, 19, self.header, 20), {201, 202, 203})
        self.assertEqual(ranks_above_level(self.directory, 20, self.header, 9), {401})

    def test_ranks_above_level_include_the_ranks_a_class_file_chains(self):
        chains = {100: [(101, 30)]}
        self.assertEqual(ranks_above_level(self.directory, 19, self.header, 20, chains), {101, 201, 202, 203})
        self.assertEqual(ranks_above_level(self.directory, 19, self.header, 60, chains), {203})

    def test_multi_rank_talent_replacements_of_the_class_chain_from_their_first_rank(self):
        replacements = replacement_header_for(self.header)
        self.assertEqual(talent_replacement_chains(replacements, 22), {500: [(501, 18), (502, 52)]})
        self.assertEqual(talent_replacement_chains(replacements, 32), {700: [(701, 10)]})
        self.assertEqual(progression_chains(dataset(self.directory), self.header, 22), {500: [(501, 18), (502, 52)]})
        self.assertEqual(progression_chains(dataset(self.directory), self.header, 20), {400: [(401, 10)]})

    def test_a_progression_header_row_wins_over_a_replacement_chain_of_the_same_first_rank(self):
        chains = progression_chains(dataset(self.directory), self.header, 19)
        self.assertEqual(chains[200], [(201, 30), (202, 58), (203, 64)])

    def test_a_missing_replacement_header_adds_no_chain(self):
        replacement_header_for(self.header).unlink()
        self.assertEqual(progression_chains(dataset(self.directory), self.header, 22), {})

    def test_a_replaced_spell_resolves_to_the_rank_reached_at_the_caster_level(self):
        self.assertEqual([reached_replacement_ranks(self.header, 22, level) for level in (17, 18, 52, 60)],
                         [((500, 500),), ((500, 501),), ((500, 502),), ((500, 502),)])
        self.assertEqual(reached_replacement_ranks(self.header, 21, 60), ())
        self.assertEqual(reached_replacement_ranks(self.header, None, 60), ())

    def test_extra_spells_join_with_their_progression_ranks_and_base_level(self):
        spells = {spell.spell_id: spell for spell in class_spells(self.directory, 19, self.header,
                                                                  extra_spells=(400,))}
        self.assertEqual(sorted(spells), [100, 101, 200, 400])
        self.assertEqual(spells[400], ClassSpell(400, 'Epsilon', (400,), 400, 7, False))

    def test_extra_spell_takes_the_ranks_its_chained_cast_ranks_trigger(self):
        by_level = {level: {spell.spell_id: spell for spell in class_spells(self.directory, 21, self.header, level,
                                                                            extra_spells=(700, 900))}
                    for level in (19, 20)}
        self.assertEqual(by_level[20][700].ranks, (700, 701))
        self.assertEqual([by_level[level][700].max_rank for level in (19, 20)], [700, 701])
        self.assertEqual(by_level[20][700].required_level, 11)

    def test_extra_spell_has_no_chain_when_a_cast_rank_triggers_nothing(self):
        spells = {spell.spell_id: spell for spell in class_spells(self.directory, 21, self.header, extra_spells=(900,))}
        self.assertEqual(spells[900].ranks, (900,))

    def test_extra_spell_already_in_the_set_is_rejected(self):
        with self.assertRaises(ValueError):
            class_spells(self.directory, 19, self.header, extra_spells=(200,))

    def test_extra_spell_listed_twice_is_rejected(self):
        with self.assertRaises(ValueError):
            class_spells(self.directory, 19, self.header, extra_spells=(400, 400))

    def test_extra_spell_missing_from_the_spell_records_is_rejected(self):
        with self.assertRaises(ValueError):
            class_spells(self.directory, 19, self.header, extra_spells=(999,))

    def test_fields_come_from_the_dbc_records(self):
        spells = {spell.spell_id: spell for spell in class_spells(self.directory, 19, self.header)}
        self.assertEqual(spells[200], ClassSpell(200, 'Gamma', (200, 201, 202, 203), 202, 20, True))
        self.assertEqual(spells[101], ClassSpell(101, 'Beta', (101,), 101, 10, False))


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class ClientDbcClassSpellTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.templar = class_spells(DBC_DIR, TEMPLAR_CLASS_ID, HEADER)

    def test_templar_has_the_documented_number_of_spell_ids(self):
        self.assertEqual(len(self.templar), TEMPLAR_SPELL_IDS)
        self.assertEqual(len({spell.spell_id for spell in self.templar}), TEMPLAR_SPELL_IDS)
        self.assertEqual(sum(len(spell.ranks) for spell in self.templar), TEMPLAR_SPELL_IDS_WITH_RANKS)

    def test_argent_blade_ranks_come_from_the_progression_header(self):
        blade = next(spell for spell in self.templar if spell.spell_id == ARGENT_BLADE)
        self.assertEqual(blade.name, 'Argent Blade')
        self.assertEqual(blade.ranks, ARGENT_BLADE_RANKS)
        self.assertEqual(blade.max_rank, 807268)
        self.assertFalse(blade.passive)

    def test_shared_class_type_spells_are_never_returned_for_a_coa_class(self):
        shared = set(class_spells_of_class_type(SHARED_CLASS_TYPE))
        self.assertTrue(shared)
        for class_id in (12, TEMPLAR_CLASS_ID, 32):
            listed = {spell.spell_id for spell in class_spells(DBC_DIR, class_id, HEADER)}
            self.assertFalse(listed & shared, class_id)

    def test_skill_lines_are_the_ability_lines_of_the_class_spells_and_the_weapon(self):
        self.assertEqual(class_skill_lines(DBC_DIR, self.templar, STAFF_SUBCLASS), TEMPLAR_SKILL_LINES)
        self.assertEqual(class_skill_lines(DBC_DIR, self.templar, None), TEMPLAR_SKILL_LINES[:3])
        self.assertEqual(load_fixture_class_file(TEMPLAR_CLASS_ID)['skill_lines'], TEMPLAR_SKILL_LINES)

    def test_extra_spells_join_the_set(self):
        extended = {spell.spell_id: spell for spell in class_spells(DBC_DIR, TEMPLAR_CLASS_ID, HEADER,
                                                                    extra_spells=(RIGHTEOUS_LUNGE, HOLY_CLEAVE))}
        self.assertEqual(extended[RIGHTEOUS_LUNGE].max_rank, 570233)
        self.assertEqual(len(extended[RIGHTEOUS_LUNGE].ranks), 8)
        self.assertEqual(extended[HOLY_CLEAVE].max_rank, 573049)
        self.assertEqual(len(extended[HOLY_CLEAVE].ranks), 9)
        self.assertEqual(len(extended), TEMPLAR_SPELL_IDS + 2)
        self.assertEqual(len(self.templar), TEMPLAR_SPELL_IDS)
        self.assertFalse({RIGHTEOUS_LUNGE, HOLY_CLEAVE} & {spell.spell_id for spell in self.templar})

    def test_righteous_tempest_extra_spell_joins_the_set(self):
        extended = {spell.spell_id: spell for spell in class_spells(DBC_DIR, TEMPLAR_CLASS_ID, HEADER,
                                                                    extra_spells=(RIGHTEOUS_TEMPEST,))}
        self.assertEqual(extended[RIGHTEOUS_TEMPEST].max_rank, 570205)
        self.assertEqual(len(extended[RIGHTEOUS_TEMPEST].ranks), 7)

    def test_templar_extra_spells_cite_a_logged_rank_of_their_chain(self):
        entries = load_fixture_class_file(TEMPLAR_CLASS_ID)['extra_spells']
        extended = {spell.spell_id: spell for spell in class_spells(
            DBC_DIR, TEMPLAR_CLASS_ID, HEADER, extra_spells=[entry['spell'] for entry in entries])}
        records = {identity: fields for identity, fields in table_rows(DataSet(DBC_DIR), 'Spell',
                                                                       ['SpellName[enUS]', 'Rank[enUS]'])}
        outside_chain = {}
        for entry in entries:
            citation = CITATION.match(entry['citation'])
            self.assertIsNotNone(citation, entry['spell'])
            logged_id, logged_name = int(citation.group(1)), citation.group(2)
            self.assertEqual({records[entry['spell']]['SpellName[enUS]'], records[logged_id]['SpellName[enUS]'],
                              logged_name}, {entry['name']}, entry['spell'])
            if logged_id not in extended[entry['spell']].ranks:
                outside_chain[entry['spell']] = logged_id
        self.assertEqual(outside_chain, {TEMPLE_GUARDIAN: TEMPLE_GUARDIAN_RANK_6})
        self.assertEqual(records[TEMPLE_GUARDIAN_RANK_6]['Rank[enUS]'], 'Rank 6')
        self.assertEqual(len(extended), TEMPLAR_SPELL_IDS + len(entries))

    def test_necromancer_extra_spells_cite_a_logged_rank_of_their_chain(self):
        entries = load_fixture_class_file(NECROMANCER_CLASS_ID)['extra_spells']
        extended = {spell.spell_id: spell for spell in class_spells(
            DBC_DIR, NECROMANCER_CLASS_ID, HEADER, extra_spells=[entry['spell'] for entry in entries])}
        records = {identity: fields for identity, fields in table_rows(DataSet(DBC_DIR), 'Spell', ['SpellName[enUS]'])}
        renamed, kits, rulings = {}, [], []
        for entry in entries:
            self.assertEqual(records[entry['spell']]['SpellName[enUS]'], entry['name'], entry['spell'])
            if KIT_CITATION.match(entry['citation']):
                kits.append(entry['spell'])
                continue
            if OWNER_RULING_CITATION.match(entry['citation']):
                rulings.append(entry['spell'])
                continue
            citation = CITATION.match(entry['citation'])
            self.assertIsNotNone(citation, entry['spell'])
            logged_id, logged_name = int(citation.group(1)), citation.group(2)
            self.assertIn(logged_id, extended[entry['spell']].ranks, entry['spell'])
            if logged_name != entry['name']:
                renamed[entry['spell']] = logged_name
        self.assertEqual(renamed, NECROMANCER_LOGGED_UNDER_ANOTHER_NAME)
        self.assertEqual((len(entries) - len(kits) - len(rulings), len(kits), len(rulings)), (29, 11, 1))

    def test_passive_flag_is_present_for_some_but_not_all_spells(self):
        passives = [spell for spell in self.templar if spell.passive]
        self.assertTrue(passives)
        self.assertLess(len(passives), len(self.templar))


def class_spells_of_class_type(class_type: int):
    return advancement_levels(DataSet(DBC_DIR), {class_type})


if __name__ == '__main__':
    unittest.main()


class TalentReplacementChainTest(unittest.TestCase):
    def setUp(self):
        self.header = replacement_header_for(PROGRESSION_HEADER)

    def test_knight_of_xoroth_warbringer_and_shieldgore_chain_their_replacement_ranks(self):
        self.assertEqual(talent_replacement_chains(self.header, KNIGHT_OF_XOROTH_CLASS_ID),
                         {802581: WARBRINGER_CHAIN, 804353: SHIELDGORE_CHAIN})
        self.assertEqual(reached_replacement_ranks(PROGRESSION_HEADER, KNIGHT_OF_XOROTH_CLASS_ID, 60),
                         ((802581, 802586), (804353, 806874)))

    def test_single_rank_replacements_never_chain(self):
        for class_id in SINGLE_RANK_REPLACEMENT_CLASSES:
            self.assertEqual(talent_replacement_chains(self.header, class_id), {}, class_id)

    def test_no_finished_class_reads_a_replacement_chain(self):
        for class_id in FINISHED_CLASS_IDS:
            self.assertEqual(reached_replacement_ranks(PROGRESSION_HEADER, class_id, 60), (), class_id)


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class CodeRankChainTest(unittest.TestCase):
    def setUp(self):
        self.pyromancer = load_class_file(PYROMANCER_CLASS_ID)

    def declared(self, **entry):
        return {'level': 60, 'code_rank_chains': [{'first': ECHO_OF_NOZDORMU_RANKS[0],
                                                   'ranks': ECHO_OF_NOZDORMU_RANKS, 'citation': 'code', **entry}]}

    def test_the_pyromancer_chains_the_echo_of_nozdormu_ranks_at_their_spell_levels(self):
        self.assertEqual(code_rank_chains(DBC_DIR, self.pyromancer),
                         {802174: list(zip(ECHO_OF_NOZDORMU_RANKS[1:], ECHO_OF_NOZDORMU_LEVELS[1:]))})

    def test_the_reached_echo_of_nozdormu_rank_follows_the_class_file_level(self):
        reached = [reached_class_ranks(DBC_DIR, PROGRESSION_HEADER, {**self.pyromancer, 'level': level})
                   for level in (10, 17, 18, 59, 60)]
        self.assertEqual(reached, [((802174, 802174),), ((802174, 802174),), ((802174, 803407),),
                                   ((802174, 567589),), ((802174, 567590),)])

    def test_a_declared_chain_needs_its_first_rank_distinct_ranks_in_spell_level_order_and_a_citation(self):
        invalid = [{'first': 567590, 'ranks': list(reversed(ECHO_OF_NOZDORMU_RANKS))}, {'citation': ''},
                   {'first': 803407}, {'ranks': [802174, 802174]}, {'ranks': [802174]},
                   {'ranks': [802174, 1999999999]}]
        for entry in invalid:
            with self.subTest(entry=entry), self.assertRaises(ValueError):
                code_rank_chains(DBC_DIR, self.declared(**entry))

    def test_a_boolean_is_not_a_declared_rank(self):
        with self.assertRaisesRegex(ValueError, 'two or more distinct "ranks"'):
            code_rank_chains(DBC_DIR, self.declared(ranks=[ECHO_OF_NOZDORMU_RANKS[0], True]))

    def test_a_declared_chain_cannot_take_a_rank_that_a_server_header_chains(self):
        with self.assertRaises(ValueError):
            progression_chains(dataset(DBC_DIR), PROGRESSION_HEADER, KNIGHT_OF_XOROTH_CLASS_ID,
                               {802582: [(802583, 28)]})

    def test_the_declared_chain_joins_the_progression_chains_of_its_class(self):
        chains = progression_chains(dataset(DBC_DIR), PROGRESSION_HEADER, PYROMANCER_CLASS_ID,
                                    code_rank_chains(DBC_DIR, self.pyromancer))
        self.assertEqual(chains[802174], list(zip(ECHO_OF_NOZDORMU_RANKS[1:], ECHO_OF_NOZDORMU_LEVELS[1:])))
        self.assertNotIn(802174, progression_chains(dataset(DBC_DIR), PROGRESSION_HEADER, PYROMANCER_CLASS_ID))

    def test_no_finished_class_declares_a_code_rank_chain(self):
        for class_id in FINISHED_CLASSES:
            class_file = load_class_file(class_id)
            self.assertNotIn('code_rank_chains', class_file, class_id)
            self.assertEqual(reached_class_ranks(DBC_DIR, PROGRESSION_HEADER, class_file),
                             reached_replacement_ranks(PROGRESSION_HEADER, class_id, class_file['level']), class_id)
