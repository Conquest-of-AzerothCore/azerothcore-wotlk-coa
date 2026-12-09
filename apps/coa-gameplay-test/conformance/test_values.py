from dataclasses import replace
import json
from pathlib import Path
import struct
import sys
import tempfile
import unittest
from unittest import mock

from classes import ClassSpell, class_spells
from conformance import selected_spells
from profile import (CASTER, armed, base_steps, caster_stats_from, class_file_paths, load_class_file, load_fixture_class_file, skill_label,
                    unfit_reason)
from test_tooltip import FIXTURE_CASTER, FIXTURE_SPELLS, FIXTURE_VARIABLES, write_fixture
from tooltip import CasterStats, DataSet, Displayed, Readout, Records, read_tooltip
from values import (ALLY, AURA_STATE_FROZEN, AURA_STATE_HEALTHLESS_20_PERCENT, AURA_STATE_HEALTHLESS_35_PERCENT,
                    CALC_AMOUNT_HOOKS_METRIC, CHECKS, FIXTURE_MAX_HEALTH, GCD_WAIT_MS, GENERIC, TARGET, UNMEASURABLE, UNREADABLE, Expectation, Unmodelled,
                    calc_amount_hooks_label, conditional_extra_values, effect_modifier_label,
                    disabled_foreign_effects, facts_of, fixture_health_step, foreign_aura_grants, foreign_effect,
                    foreign_radius, pay_power_steps, periodic_reason, required_target_health_steps, sample_labels,
                    value_scenario, HEALTH_POWER, OVER_TICKS_REASON, PER_TICK_FOREIGN_TOTALS, per_tick_ticks, PER_TICK_LITERAL_TOTALS,
                    structure_stats, REMOVED_RADIUS, REMOVED_VALUE, RankFacts, first_aura_effect)

sys.path.append(str(Path(__file__).resolve().parents[1]))
import run

DBC_DIR = Path('/srv/coa/server-data/dbc')
HEADER = Path(__file__).resolve().parents[3] / 'src/server/coa/AscensionSpellProgressionData.h'

TEMPLAR_CLASS_ID = 19
WALKING_STICK = 2495
FROSTMANE_CLUB = 2259
MACES_SKILL_LINE = 54
VINDICATION = 801446
VINDICATION_RANKS = (801446, 501589, 501590, 501591, 501592, 501593, 573324)
VINDICATION_RANK_2 = 501589
VINDICATION_ROLLED_LABEL = '501589 effect_value e0 #0'
ONE_HAND_MASK = 41105
TWO_HAND_MASK = 1378
TWO_HAND_INVENTORY_MASK = 131072
MAIN_HAND_INVENTORY_MASK = 1 << 21
SCOURGEBANE = 92111
CLASS_TUNING_AURA = 887007
ARGENT_BLADE = 804929
ARGENT_BLADE_RANK_2 = 807263
SPIRITUAL_ASCENSION = 500688
SPIRITUAL_ASCENSION_MAX_RANK = 500758
ARGENT_BLADE_RANK_2_ENERGY_COST = 50
ARGENT_BLADE_RECAST_MS = 5000
ENERGY = 3
ARGENT_BLADE_TOOLTIP_TOKENS = {
    1: ('$s2', 'read percent'),
    0: ('${$AP*0.4725+$sph*1.35+$m1+0}', 'read flat'),
}
ARGENT_BLADE_UNREADABLE = '${$801832m1*$<scalingbp>+$sph*0.25+$AP*0.25}'
HOLY_CONSTITUTION = 706323
RIGHTEOUS_UPHEAVAL = 501562
RIGHTEOUS_UPHEAVAL_MAX_RANK = 572027
OATH_CHAIN = 704576
SPELL_POWER_SCHOOLS = 6
STAT_COUNT = 5
SETTLE_MS = 5000
MALICE_OF_GULDAN = 800214
FELSTRIKE = 802678
FELSTRIKE_LABEL = '800214 effect_value 802678e0 #1'
FELSTRIKE_TOTAL = '${($d*1000/$T1)*($802678m1+$802678ppl1+$SP*.05)}'
LIBERTY = 705266
SCOURGEBANE_STRIKE = 801832
IRON_PENANCE = 523712
IRON_PENANCE_DEBUFF = 523713
KEEPING_THE_OATH = 92109
KEEPING_THE_OATH_AURA = 803237
ZEALOTRY_PASSIVE = 92108
ZEALOTRY = 801450
SACRED_OATH = 712346
GLORY = 801481
DOWNFALL = 801482
REDEMPTION = 801483
LIBRAM_OF_TENACITY = 801461
ETERNAL_BLESSING = 705300
OATH_BREAKERS = 573452
LIBRAMS = 806106
LIGHTS_HOPE = 807814
LIGHTKEEPER = 560835
RIGHTEOUS_TEMPEST = 805409
RIGHTEOUS_TEMPEST_MAX_RANK = 807274
RIGHTEOUS_TEMPEST_GATING = 300512
CHASTISE = 803157
CHASTISE_GATING = 806525
BLADE_OF_FAITH = 803872
BLADE_OF_FAITH_MAX_RANK = 803880
BLADE_OF_FAITH_TOTAL = '${($d*1000/$T1)*($m1+0+$SP*.2+$AP*0.1)}'
CRUSADERS_PRESENCE = 562302
TESTAMENT_OF_HOPE = 1397742
TESTAMENT_OF_HOPE_RADIUS_SPELL = 704409
RIGHTEOUS_CUSTODIAN = 572808
CONDEMN = 804906
NORGANNONS_WRATH = 524739
TESTAMENT_OF_RESOLVE = 804228
SACRED_RESTRAINT = 102208
TOME_OF_LIGHT = 805422
TOME_OF_LIGHT_AURAS = (806354, 807004)
NORGANNONS_WRATH_RADIUS_SPELL = 524740
NON_PERIODIC_AURA_WITH_AMPLITUDE = 43
PERIODIC_AURA_WITH_SECONDS = 44
HUMAN = 1
STAFF_SUBCLASS = 10
ITEM_RECORD = struct.Struct('<3i')
TEMPLAR_SKILL_LINES = (70, 71, 72, 136)
LEVEL_60_SKILL = 300
HOLY_CONSTITUTION_BASE_POINTS, HOLY_CONSTITUTION_PER_LEVEL, HOLY_CONSTITUTION_BASE_LEVEL = 4, 1.5, 28
TITANSTRIKE_MAX_RANK = 806835


def measured_labels(scenario):
    return {step['label'] for step in scenario['steps'] if step['action'] == 'assert'}


class ClassFileTest(unittest.TestCase):
    def test_templar_file_names_the_weapon_and_the_known_auras(self):
        templar = load_fixture_class_file(TEMPLAR_CLASS_ID)
        self.assertEqual(templar['weapon']['item'], WALKING_STICK)
        self.assertEqual(templar['known_auras'], [CLASS_TUNING_AURA])
        self.assertEqual(templar['probe_auras'], [SCOURGEBANE])
        for section in ('talent_modifiers', 'rotation', 'stack'):
            self.assertTrue(templar[section])

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_templar_weapon_subclass_is_the_item_record_subclass(self):
        table = DataSet(DBC_DIR).load('Item')[0]
        records = {item: (item_class, subclass) for item, item_class, subclass
                   in (ITEM_RECORD.unpack_from(table.record(row)) for row in range(table.rows))}
        templar = load_fixture_class_file(TEMPLAR_CLASS_ID)
        self.assertEqual(records[WALKING_STICK], (2, templar['weapon']['subclass']))
        self.assertEqual(templar['weapon']['subclass'], STAFF_SUBCLASS)

    def test_cross_class_guard_every_class_file_names_its_class(self):
        files = class_file_paths()
        self.assertTrue(files)
        for path in files:
            self.assertIn('class_id', json.loads(path.read_text(encoding='utf-8')), path.name)

    def test_cross_class_guard_class_file_paths_leaves_out_the_clause_ledger(self):
        self.assertNotIn('templar_clauses.json', [path.name for path in class_file_paths()])

    def test_cross_class_guard_unknown_class_is_refused(self):
        with self.assertRaises(ValueError):
            load_class_file(0)


def requirement(item_class=2, subclasses=0, inventory_types=0):
    return {'EquippedItemClass': item_class, 'EquippedItemSubClassMask': subclasses,
            'EquippedItemInventoryTypeMask': inventory_types}


class ArmedTest(unittest.TestCase):
    def setUp(self):
        self.templar = load_fixture_class_file(TEMPLAR_CLASS_ID)

    def test_a_spell_the_main_weapon_fits_keeps_the_class_file(self):
        for fitting in (requirement(-1, ONE_HAND_MASK), requirement(2, TWO_HAND_MASK, TWO_HAND_INVENTORY_MASK),
                        requirement(2, 0), requirement(4, 1 << 6)):
            with self.subTest(requirement=fitting):
                self.assertIs(armed(self.templar, fitting), self.templar)

    def test_a_spell_the_main_weapon_does_not_fit_takes_the_first_fitting_alternate_and_its_skill(self):
        one_hand = armed(self.templar, requirement(2, ONE_HAND_MASK))
        self.assertEqual(one_hand['weapon'], self.templar['alternate_weapons'][0])
        self.assertEqual(one_hand['skill_lines'], list(TEMPLAR_SKILL_LINES) + [MACES_SKILL_LINE])
        self.assertEqual(one_hand['reference_stats'][skill_label(MACES_SKILL_LINE)], LEVEL_60_SKILL)
        self.assertIs(armed(one_hand, requirement(2, ONE_HAND_MASK)), one_hand)
        self.assertEqual(armed(self.templar, requirement(2, 0, MAIN_HAND_INVENTORY_MASK))['weapon']['item'],
                         FROSTMANE_CLUB)

    def test_no_fitting_weapon_keeps_the_class_file_and_names_the_excluding_field(self):
        dagger_only = requirement(2, 1 << 15)
        self.assertIs(armed(self.templar, dagger_only), self.templar)
        self.assertEqual(unfit_reason(self.templar['weapon'], dagger_only),
                         'EquippedItemSubClassMask 32768 excludes the reference weapon subclass 10')
        self.assertEqual(unfit_reason(self.templar['weapon'], requirement(2, 0, MAIN_HAND_INVENTORY_MASK)),
                         'EquippedItemInventoryTypeMask 2097152 excludes the reference weapon inventory type 17')
        self.assertEqual(unfit_reason(None, dagger_only), 'EquippedItemClass 2 needs a reference weapon')
        self.assertIsNone(unfit_reason(self.templar['weapon'], requirement(-1, 1 << 15)))

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_alternate_weapon_subclass_is_the_item_record_subclass(self):
        table = DataSet(DBC_DIR).load('Item')[0]
        records = {item: (item_class, subclass) for item, item_class, subclass
                   in (ITEM_RECORD.unpack_from(table.record(row)) for row in range(table.rows))}
        for weapon in self.templar['alternate_weapons']:
            self.assertEqual(records[weapon['item']], (2, weapon['subclass']))


class BaseStepsTest(unittest.TestCase):
    def setUp(self):
        self.steps = base_steps(load_fixture_class_file(TEMPLAR_CLASS_ID))

    def test_settle_wait_comes_first_then_the_weapon_is_equipped(self):
        self.assertEqual(self.steps[0], {'action': 'wait', 'label': 'settle', 'ms': SETTLE_MS})
        add, equip = self.steps[1:3]
        self.assertEqual((add['action'], add['item']), ('add_item', WALKING_STICK))
        self.assertEqual((equip['action'], equip['item'], equip['slot']), ('equip', WALKING_STICK, 15))

    def test_aura_step_exists_for_each_known_and_probed_aura(self):
        auras = {step['label']: step['spell'] for step in self.steps if step.get('metric') == 'aura'}
        self.assertEqual(auras, {f'known_aura {CLASS_TUNING_AURA}': CLASS_TUNING_AURA,
                                 f'probe_aura {SCOURGEBANE}': SCOURGEBANE})

    def test_caster_measurements_cover_power_schools_stats_and_weapon(self):
        by_metric = {}
        for step in self.steps:
            by_metric.setdefault(step.get('metric'), []).append(step)
        self.assertEqual({step['school'] for step in by_metric['spell_power']}, set(range(1, 7)))
        self.assertEqual({step['stat'] for step in by_metric['stat']}, set(range(STAT_COUNT)))
        for metric in ('attack_power', 'ranged_attack_power', 'weapon_damage_min'):
            self.assertEqual(len(by_metric[metric]), 1)

    def test_measurements_are_assertions_with_extreme_bounds_and_unique_labels(self):
        measurements = [step for step in self.steps if step['action'] == 'assert']
        self.assertEqual(len({step['label'] for step in measurements}), len(measurements))
        for step in measurements:
            self.assertLessEqual(step['min'], -10**9)
            self.assertGreaterEqual(step['max'], 10**9)

    def test_base_steps_measure_skills(self):
        lines = []
        for position, step in enumerate(self.steps):
            if step['action'] == 'set_skill':
                self.assertEqual((step['actor'], step['value'], step['maximum']), ('caster', LEVEL_60_SKILL,
                                                                                    LEVEL_60_SKILL))
                measured = self.steps[position + 1]
                self.assertEqual((measured['label'], measured['metric'], measured['skill']),
                                 (skill_label(step['skill']), 'skill_value', step['skill']))
                lines.append(step['skill'])
        self.assertEqual(tuple(lines), TEMPLAR_SKILL_LINES)

    def test_caster_stats_are_rebuilt_from_labelled_measurements(self):
        measured = {'attack_power': 313.0, 'ranged_attack_power': 7.0, 'weapon_damage_min': 9.0}
        measured.update({f'spell_power {school}': float(school) for school in range(1, SPELL_POWER_SCHOOLS + 1)})
        measured.update({f'stat {stat}': 10.0 + stat for stat in range(STAT_COUNT)})
        measured.update({skill_label(line): 295.0 for line in TEMPLAR_SKILL_LINES[:3]})
        self.assertEqual(caster_stats_from(measured, load_fixture_class_file(TEMPLAR_CLASS_ID)), CasterStats(
            level=60, ap=313.0, rap=7.0, sp_by_school={school: float(school) for school in range(1, 7)},
            stats={stat: 10.0 + stat for stat in range(STAT_COUNT)},
            skills=dict.fromkeys(TEMPLAR_SKILL_LINES[:3], 295.0), weapon_subclass=STAFF_SUBCLASS, race=HUMAN,
            class_id=TEMPLAR_CLASS_ID))

    def test_class_file_without_weapon_or_auras_yields_only_measurements(self):
        steps = base_steps({'class_id': 1, 'race': 1, 'level': 60})
        self.assertNotIn('equip', {step['action'] for step in steps})
        self.assertNotIn('set_skill', {step['action'] for step in steps})
        self.assertNotIn('aura', {step.get('metric') for step in steps})


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class ClientDbcValueScenarioTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.class_file = load_fixture_class_file(TEMPLAR_CLASS_ID)
        cls.spells = {spell.spell_id: spell for spell in class_spells(DBC_DIR, TEMPLAR_CLASS_ID, HEADER)}
        extra = tuple(entry['spell'] for entry in cls.class_file.get('extra_spells', []))
        cls.extra_spells = {spell.spell_id: spell
                           for spell in class_spells(DBC_DIR, TEMPLAR_CLASS_ID, HEADER, extra_spells=extra)}

    def build(self, spell_id, rank_id):
        scenario, expectations, _ = value_scenario(self.class_file, self.spells[spell_id], rank_id)
        return scenario, expectations

    def build_extra(self, spell_id, rank_id):
        scenario, expectations, _ = value_scenario(self.class_file, self.extra_spells[spell_id], rank_id)
        return scenario, expectations

    def test_rank_two_of_argent_blade_learns_the_rank_and_passes_the_harness_validator(self):
        scenario, expectations = self.build(ARGENT_BLADE, ARGENT_BLADE_RANK_2)
        run.validate(scenario)
        learns = [step for step in scenario['steps'] if step['action'] == 'learn']
        self.assertEqual([(step['actor'], step['spell']) for step in learns], [('caster', ARGENT_BLADE_RANK_2)])
        self.assertLess(scenario['steps'].index(learns[0]),
                        next(index for index, step in enumerate(scenario['steps'])
                             if step.get('metric') == 'spell_effect_value'))

    def test_effect_zero_value_is_asserted_under_the_label_of_its_expectation(self):
        scenario, expectations = self.build(ARGENT_BLADE, ARGENT_BLADE_RANK_2)
        by_effect = {item.effect_index: item for item in expectations
                     if item.check == 'effect_value' and item.effect_index is not None}
        for effect, (token, rule) in ARGENT_BLADE_TOOLTIP_TOKENS.items():
            item = by_effect[effect]
            self.assertEqual((item.displayed, item.rule, item.spell_id, item.rank_id),
                             (token, rule, ARGENT_BLADE, ARGENT_BLADE_RANK_2))
            steps = [step for step in scenario['steps'] if step.get('label') == item.label]
            self.assertEqual(len(steps), 1)
            self.assertEqual((steps[0]['metric'], steps[0]['spell'], steps[0]['effect'], steps[0]['actor']),
                             ('spell_effect_value', ARGENT_BLADE_RANK_2, effect, 'caster'))

    def test_every_judged_effect_value_read_carries_a_calc_amount_hook_count_of_the_same_effect(self):
        scenario, expectations = self.build(ARGENT_BLADE, ARGENT_BLADE_RANK_2)
        judged = [item for item in expectations if item.check == 'effect_value' and item.rule.startswith('read ')]
        self.assertTrue(judged)
        for item in judged:
            read, = self.steps_of(scenario, item.label)
            hooks, = self.steps_of(scenario, calc_amount_hooks_label(item.label))
            self.assertEqual((hooks['metric'], hooks['spell'], hooks['effect'], hooks['actor']),
                             (CALC_AMOUNT_HOOKS_METRIC, read['spell'], read['effect'], read['actor']))
        run.validate(scenario)

    def test_scalingbp_token_reads_as_a_foreign_effect_value_and_gets_a_measurement(self):
        scenario, expectations = self.build(ARGENT_BLADE, ARGENT_BLADE_RANK_2)
        unreadable = [item for item in expectations if item.rule.startswith(UNREADABLE)]
        self.assertEqual(unreadable, [])
        scourgebane = next(item for item in expectations if item.displayed == ARGENT_BLADE_UNREADABLE)
        self.assertEqual(scourgebane.check, 'effect_value')
        self.assertEqual(scourgebane.model['effect_spell'], SCOURGEBANE_STRIKE)
        self.assertIn(scourgebane.label, measured_labels(scenario))

    def test_cost_and_recast_come_from_the_spell_record_and_are_measured_after_a_cast(self):
        scenario, expectations = self.build(ARGENT_BLADE, ARGENT_BLADE_RANK_2)
        by_check = {item.check: item for item in expectations if item.check in ('power_cost', 'cooldown_ms')}
        self.assertEqual((by_check['power_cost'].displayed, by_check['power_cost'].rule),
                         (str(ARGENT_BLADE_RANK_2_ENERGY_COST), 'ManaCost divisor 1'))
        self.assertEqual((by_check['cooldown_ms'].displayed, by_check['cooldown_ms'].rule),
                         (str(ARGENT_BLADE_RECAST_MS), 'max(RecoveryTime, CategoryRecoveryTime)'))
        actions = [step['action'] for step in scenario['steps']]
        cast = scenario['steps'][actions.index('cast')]
        self.assertEqual((cast['spell'], cast['target']), (ARGENT_BLADE_RANK_2, 'dummy'))
        power = scenario['steps'][actions.index('set_power')]
        self.assertEqual((power['power'], power['value']), (ENERGY, ARGENT_BLADE_RANK_2_ENERGY_COST))
        steps = {step.get('metric'): step for step in scenario['steps'] if step['action'] == 'assert'}
        self.assertEqual(steps['cooldown_ms']['label'], by_check['cooldown_ms'].label)
        self.assertEqual(steps['spell_power_cost']['label'], by_check['power_cost'].label)
        self.assertGreater(scenario['steps'].index(steps['cooldown_ms']), actions.index('cast'))
        self.assertLess(scenario['steps'].index(steps['spell_power_cost']), actions.index('cast'))
        self.assertEqual(scenario['creatures'][0]['id'], 'dummy')

    def test_known_aura_is_listed_as_an_expectation_and_measured_in_the_base_steps(self):
        scenario, expectations = self.build(ARGENT_BLADE, ARGENT_BLADE_RANK_2)
        known = {item.spell_id: item for item in expectations if item.check == 'known_aura'}
        self.assertEqual(set(known), {CLASS_TUNING_AURA})
        for spell_id, item in known.items():
            steps = [step for step in scenario['steps'] if step.get('label') == item.label]
            self.assertEqual([(step['metric'], step['spell']) for step in steps], [('aura', spell_id)])

    def test_passive_rank_is_never_cast_and_has_no_cost_or_recast_expectation(self):
        scenario, expectations = self.build(SCOURGEBANE, SCOURGEBANE)
        run.validate(scenario)
        self.assertNotIn('cast', {step['action'] for step in scenario['steps']})
        self.assertNotIn('creatures', scenario)
        self.assertFalse({'power_cost', 'cooldown_ms'} & {item.check for item in expectations})

    def test_resurrect_rank_casts_on_a_dead_ally(self):
        scenario, _ = self.build_extra(SPIRITUAL_ASCENSION, SPIRITUAL_ASCENSION_MAX_RANK)
        run.validate(scenario)
        actions = [step['action'] for step in scenario['steps']]
        die = actions.index('die')
        cast = actions.index('cast')
        self.assertEqual(scenario['steps'][die], {'action': 'die', 'actor': 'ally'})
        self.assertLess(die, cast)
        self.assertEqual((scenario['steps'][cast]['spell'], scenario['steps'][cast]['target']),
                         (SPIRITUAL_ASCENSION_MAX_RANK, 'ally'))
        self.assertEqual([player['id'] for player in scenario['players']], ['caster', 'ally'])
        self.assertNotIn('creatures', scenario)

    def test_cast_is_preceded_by_the_caster_aura_the_spell_record_requires(self):
        scenario, _ = self.build(RIGHTEOUS_UPHEAVAL, RIGHTEOUS_UPHEAVAL_MAX_RANK)
        run.validate(scenario)
        actions = [step['action'] for step in scenario['steps']]
        cast = actions.index('cast')
        self.assertEqual(scenario['steps'][cast - 1],
                         {'action': 'set_aura', 'actor': 'caster', 'spell': OATH_CHAIN, 'stacks': 1})

    def test_every_vindication_rank_and_upheaval_rank_one_equip_the_one_hand_weapon(self):
        cases = [(VINDICATION, rank) for rank in VINDICATION_RANKS] + [(RIGHTEOUS_UPHEAVAL, RIGHTEOUS_UPHEAVAL)]
        for spell_id, rank_id in cases:
            with self.subTest(rank=rank_id):
                scenario, _ = self.build(spell_id, rank_id)
                run.validate(scenario)
                equipped = [step['item'] for step in scenario['steps'] if step['action'] == 'equip']
                self.assertEqual(equipped, [FROSTMANE_CLUB])
                self.assertIn(skill_label(MACES_SKILL_LINE), measured_labels(scenario))
        scenario, _ = self.build(RIGHTEOUS_UPHEAVAL, RIGHTEOUS_UPHEAVAL_MAX_RANK)
        self.assertEqual([step['item'] for step in scenario['steps'] if step['action'] == 'equip'], [WALKING_STICK])

    def test_rolled_effect_value_is_read_as_often_as_its_mean_needs(self):
        scenario, expectations = self.build(VINDICATION, VINDICATION_RANK_2)
        run.validate(scenario)
        item = next(item for item in expectations if item.label == VINDICATION_ROLLED_LABEL)
        samples = item.model['samples']
        self.assertGreater(samples, 1)
        reads = [step for step in scenario['steps'] if step.get('label') in sample_labels(item.label, samples)]
        self.assertEqual([step['label'] for step in reads], sample_labels(item.label, samples))
        self.assertEqual({(step['metric'], step['spell'], step['effect']) for step in reads},
                         {('spell_effect_value', VINDICATION_RANK_2, 0)})

    def test_rolled_effect_value_whose_reads_exceed_the_step_limit_is_read_once(self):
        with mock.patch('values.MAX_SCENARIO_STEPS', 60):
            scenario, expectations = self.build(VINDICATION, VINDICATION_RANK_2)
        item = next(item for item in expectations if item.label == VINDICATION_ROLLED_LABEL)
        self.assertEqual(item.model['samples'], 1)
        self.assertEqual([step['label'] for step in scenario['steps'] if step.get('label', '').startswith(item.label)],
                         [item.label, calc_amount_hooks_label(item.label), effect_modifier_label(item.label, 'all'),
                          effect_modifier_label(item.label, 0)])

    def test_an_effect_value_with_a_per_level_term_reads_its_effect_modifiers(self):
        scenario, expectations = self.build(VINDICATION, VINDICATION_RANK_2)
        item = next(item for item in expectations if item.label == VINDICATION_ROLLED_LABEL)
        labels = (effect_modifier_label(item.label, 'all'), effect_modifier_label(item.label, 0))
        reads = [step for step in scenario['steps'] if step.get('label') in labels]
        self.assertEqual([(step['metric'], step['op'], step['base'], step['spell']) for step in reads],
                         [('spell_modifier', 8, 1000, VINDICATION_RANK_2),
                          ('spell_modifier', 3, 1000, VINDICATION_RANK_2)])

    def test_spell_without_a_required_caster_aura_sets_no_aura(self):
        scenario, _ = self.build(ARGENT_BLADE, ARGENT_BLADE_RANK_2)
        self.assertNotIn('set_aura', {step['action'] for step in scenario['steps']})

    def test_rank_outside_the_spell_is_refused(self):
        with self.assertRaises(ValueError):
            self.build(ARGENT_BLADE, SCOURGEBANE)

    def test_level_scaled_tooltip_is_read_through_the_skill_rank(self):
        scenario, expectations = self.build(HOLY_CONSTITUTION, HOLY_CONSTITUTION)
        self.assertFalse([item for item in expectations if item.rule.startswith(UNREADABLE)])
        item = next(item for item in expectations if item.displayed == '${$m1+0}')
        self.assertEqual((item.check, item.effect_index, item.rule), ('effect_value', 0, 'read flat'))
        readout = read_tooltip(DataSet(DBC_DIR), HOLY_CONSTITUTION, caster_stats_from(
            {**self.class_file['reference_stats'], **{skill_label(line): float(LEVEL_60_SKILL)
                                                      for line in TEMPLAR_SKILL_LINES}}, self.class_file))
        level_points = HOLY_CONSTITUTION_PER_LEVEL * (60 - HOLY_CONSTITUTION_BASE_LEVEL)
        self.assertEqual(next(value.value for value in readout.values if value.text == '${$m1+0}'),
                         HOLY_CONSTITUTION_BASE_POINTS + 1 + level_points)

    def steps_of(self, scenario, label):
        return [step for step in scenario['steps'] if step.get('label') == label]

    def test_own_seconds_token_is_measured_on_its_effect(self):
        scenario, expectations = self.build(LIBERTY, LIBERTY)
        item = next(item for item in expectations if item.displayed == '$/1000;s1')
        self.assertEqual((item.check, item.effect_index, item.rule), ('effect_value', 0, 'read duration_ms'))
        step, = self.steps_of(scenario, item.label)
        self.assertEqual((step['metric'], step['spell'], step['effect']), ('spell_effect_value', LIBERTY, 0))

    def test_periodic_total_is_left_to_the_hit_scenario(self):
        scenario, expectations, periodic_totals = value_scenario(self.class_file, self.spells[BLADE_OF_FAITH],
                                                                  BLADE_OF_FAITH_MAX_RANK)
        self.assertFalse([item for item in expectations if item.displayed == BLADE_OF_FAITH_TOTAL])
        self.assertEqual(periodic_totals, [{'label': f'{BLADE_OF_FAITH_MAX_RANK} effect_value #0', 'effect': 0}])
        self.assertFalse(self.steps_of(scenario, periodic_totals[0]['label']))

    def test_own_amplitude_token_is_measured_after_a_cast(self):
        scenario, expectations = self.build(RIGHTEOUS_TEMPEST, RIGHTEOUS_TEMPEST_MAX_RANK)
        item, = [item for item in expectations if item.displayed == '$t1']
        self.assertEqual((item.check, item.effect_index, item.rule), ('aura_amplitude_ms', 0, 'read amplitude_ms'))
        step, = self.steps_of(scenario, item.label)
        self.assertEqual((step['metric'], step['spell'], step['effect'], step['caster']),
                         ('aura_amplitude_ms', RIGHTEOUS_TEMPEST_MAX_RANK, 0, 'caster'))

    def test_own_radius_token(self):
        scenario, expectations = self.build_extra(CRUSADERS_PRESENCE, CRUSADERS_PRESENCE)
        item, = [item for item in expectations if item.displayed == '$a1']
        self.assertEqual((item.check, item.effect_index, item.rule), ('effect_radius', 0, 'read radius_yards'))
        step, = self.steps_of(scenario, item.label)
        self.assertEqual((step['metric'], step['spell'], step['effect']), ('spell_effect_radius', CRUSADERS_PRESENCE, 0))

    def test_foreign_radius_token(self):
        scenario, expectations = self.build(NORGANNONS_WRATH, NORGANNONS_WRATH)
        item, = [item for item in expectations if item.displayed == '$524740a1']
        self.assertEqual((item.check, item.effect_index, item.rule, item.model),
                         ('effect_radius', None, 'read radius_yards',
                          {'effect_spell': NORGANNONS_WRATH_RADIUS_SPELL, 'effect': 0}))
        step, = self.steps_of(scenario, item.label)
        self.assertEqual((step['metric'], step['spell'], step['effect']),
                         ('spell_effect_radius', NORGANNONS_WRATH_RADIUS_SPELL, 0))

    def test_foreign_radius_token_of_a_server_disabled_effect_stays_unmeasurable(self):
        scenario, expectations = self.build(TESTAMENT_OF_HOPE, TESTAMENT_OF_HOPE)
        item, = [item for item in expectations if item.displayed == '$704409a1']
        reason = 'effect 0 of spell 704409 is disabled by a server correction'
        self.assertEqual((item.check, item.effect_index, item.rule), ('effect_radius', None, UNMEASURABLE + reason))
        self.assertFalse(self.steps_of(scenario, item.label))

    def test_own_amplitude_token(self):
        scenario, expectations = self.build_extra(RIGHTEOUS_CUSTODIAN, RIGHTEOUS_CUSTODIAN)
        item, = [item for item in expectations if item.displayed == '$t1']
        self.assertEqual((item.check, item.effect_index, item.rule), ('aura_amplitude_ms', 0, 'read amplitude_ms'))
        step, = self.steps_of(scenario, item.label)
        self.assertEqual((step['metric'], step['spell'], step['effect'], step['caster']),
                         ('aura_amplitude_ms', RIGHTEOUS_CUSTODIAN, 0, 'caster'))

    def test_own_stack_token(self):
        scenario, expectations = self.build_extra(CONDEMN, CONDEMN)
        item, = [item for item in expectations if item.displayed == '$u']
        self.assertEqual((item.check, item.rule, item.model), ('max_stacks', 'read count', None))
        step, = self.steps_of(scenario, item.label)
        self.assertEqual((step['metric'], step['spell'], step['actor']),
                         ('spell_max_stacks', CONDEMN, 'caster'))

    def test_foreign_value_token(self):
        scenario, expectations = self.build(SCOURGEBANE, SCOURGEBANE)
        run.validate(scenario)
        item = next(item for item in expectations if item.displayed == '$801832s2')
        self.assertEqual((item.check, item.effect_index, item.rule), ('effect_value', None, 'read percent'))
        self.assertEqual(item.model, {'effect_spell': SCOURGEBANE_STRIKE, 'effect': 1})
        step, = self.steps_of(scenario, item.label)
        self.assertEqual((step['metric'], step['spell'], step['effect'], step['actor']),
                         ('spell_effect_value', SCOURGEBANE_STRIKE, 1, 'caster'))

    def test_foreign_expression_is_measured_on_its_first_effect_token(self):
        scenario, expectations = self.build(SCOURGEBANE, SCOURGEBANE)
        item = next(item for item in expectations if item.displayed.startswith('${$801832m1'))
        self.assertEqual((item.rule, item.model), ('read flat', {'effect_spell': SCOURGEBANE_STRIKE, 'effect': 0}))
        step, = self.steps_of(scenario, item.label)
        self.assertEqual((step['spell'], step['effect']), (SCOURGEBANE_STRIKE, 0))

    def test_foreign_stack_token(self):
        scenario, expectations = self.build(IRON_PENANCE, IRON_PENANCE)
        run.validate(scenario)
        item = next(item for item in expectations if item.displayed == '$523713u')
        self.assertEqual((item.check, item.rule, item.model),
                         ('max_stacks', 'read count', {'effect_spell': IRON_PENANCE_DEBUFF}))
        step, = self.steps_of(scenario, item.label)
        self.assertEqual((step['metric'], step['spell'], step['actor']),
                         ('spell_max_stacks', IRON_PENANCE_DEBUFF, 'caster'))

    def test_foreign_duration_token(self):
        scenario, expectations = self.build(KEEPING_THE_OATH, KEEPING_THE_OATH)
        run.validate(scenario)
        item = next(item for item in expectations if item.displayed == '$803237d')
        self.assertEqual((item.check, item.effect_index, item.rule, item.model),
                         ('spell_duration', None, 'read duration_ms', {'effect_spell': KEEPING_THE_OATH_AURA}))
        step, = self.steps_of(scenario, item.label)
        self.assertEqual((step['metric'], step['spell'], step['actor']),
                         ('spell_duration_ms', KEEPING_THE_OATH_AURA, 'caster'))

    def test_foreign_aura_grant_is_proven_live_on_the_actual_ally(self):
        scenario, expectations = self.build_extra(TESTAMENT_OF_RESOLVE, TESTAMENT_OF_RESOLVE)
        run.validate(scenario)
        self.assertIn((TESTAMENT_OF_RESOLVE, SACRED_RESTRAINT), foreign_aura_grants(self.class_file))
        label = f'{TESTAMENT_OF_RESOLVE} aura_duration_ms {SACRED_RESTRAINT} #1'
        item = next(item for item in expectations if item.label == label)
        self.assertEqual(item.check, 'aura_duration_ms')
        step, = self.steps_of(scenario, label)
        self.assertEqual((step['metric'], step['spell'], step['actor'], step['caster']),
                         ('aura_duration_ms', SACRED_RESTRAINT, ALLY, 'caster'))
        casts = [step for step in scenario['steps'] if step['action'] == 'cast']
        self.assertEqual([step.get('target') for step in casts], [None, ALLY])
        reset_step = next(step for step in scenario['steps'] if step['action'] == 'reset_cooldown'
                          and step['spell'] == TESTAMENT_OF_RESOLVE)
        self.assertIn(ALLY, {player['id'] for player in scenario['players']})
        own_duration_step, = self.steps_of(scenario, f'{TESTAMENT_OF_RESOLVE} aura_duration_ms #0')
        self.assertEqual(own_duration_step['actor'], 'caster')
        self.assertLess(scenario['steps'].index(own_duration_step), scenario['steps'].index(step))
        second_cast = next(step for step in scenario['steps']
                           if step['action'] == 'cast' and step.get('target') == ALLY)
        reset_index = scenario['steps'].index(reset_step)
        second_cast_index = scenario['steps'].index(second_cast)
        waits_between = [step for step in scenario['steps'][reset_index + 1:second_cast_index]
                         if step['action'] == 'wait']
        self.assertTrue(waits_between, 'the recast after reset_cooldown needs a global-cooldown wait')
        self.assertGreaterEqual(sum(w['ms'] for w in waits_between), GCD_WAIT_MS)

    def test_foreign_aura_grant_on_a_self_targeted_spell_stays_on_the_caster(self):
        scenario, expectations = self.build(TESTAMENT_OF_HOPE, TESTAMENT_OF_HOPE)
        run.validate(scenario)
        label = f'{TESTAMENT_OF_HOPE} aura_duration_ms {SACRED_RESTRAINT} #4'
        item = next(item for item in expectations if item.label == label)
        self.assertEqual(item.check, 'aura_duration_ms')
        step, = self.steps_of(scenario, label)
        self.assertEqual((step['metric'], step['spell'], step['actor']),
                         ('aura_duration_ms', SACRED_RESTRAINT, 'caster'))
        self.assertNotIn(ALLY, {player['id'] for player in scenario['players']})
        self.assertEqual([step for step in scenario['steps'] if step['action'] == 'reset_cooldown'], [])

    def test_foreign_duration_without_a_grant_entry_stays_computed_only(self):
        scenario, expectations = self.build(KEEPING_THE_OATH, KEEPING_THE_OATH)
        label = f'{KEEPING_THE_OATH} aura_duration_ms {KEEPING_THE_OATH_AURA} #0'
        self.assertNotIn((KEEPING_THE_OATH, KEEPING_THE_OATH_AURA), foreign_aura_grants(self.class_file))
        self.assertFalse([item for item in expectations if item.label == label])
        self.assertFalse(self.steps_of(scenario, label))

    def test_foreign_chance_stays_unmeasurable(self):
        scenario, expectations = self.build(SCOURGEBANE, SCOURGEBANE)
        item = next(item for item in expectations if item.displayed == '$520007h')
        self.assertTrue(item.rule.startswith(UNMEASURABLE + 'chance_pct token'), item.rule)
        self.assertIn('"92111 proc_rate"', item.rule)
        self.assertFalse(self.steps_of(scenario, item.label))
        self.assertNotIn('spell_proc_chance', {step.get('metric') for step in scenario['steps']})
        self.assertNotIn('set_aura', {step['action'] for step in scenario['steps']})

    def test_foreign_count_stays_unmeasurable_without_a_chance_cross_reference(self):
        scenario, expectations = self.build(NORGANNONS_WRATH, NORGANNONS_WRATH)
        item = next(item for item in expectations if item.displayed == '$524740i')
        self.assertEqual(item.rule, UNMEASURABLE + 'count token without a no-combat metric')
        self.assertFalse(self.steps_of(scenario, item.label))

    def test_expanded_token_is_measured_on_the_referenced_spell(self):
        scenario, expectations = self.build(ZEALOTRY_PASSIVE, ZEALOTRY_PASSIVE)
        run.validate(scenario)
        item = next(item for item in expectations if item.displayed == '$s2')
        self.assertEqual((item.check, item.effect_index, item.rule, item.model),
                         ('effect_value', None, 'read percent', {'effect_spell': ZEALOTRY, 'effect': 1}))
        step, = self.steps_of(scenario, item.label)
        self.assertEqual((step['metric'], step['spell'], step['effect']), ('spell_effect_value', ZEALOTRY, 1))
        self.assertFalse([item for item in expectations if item.rule.startswith(UNREADABLE)])

    def test_expanded_durations_are_measured_on_the_referenced_spells(self):
        scenario, expectations = self.build(GLORY, GLORY)
        run.validate(scenario)
        durations = [(item.check, item.model) for item in expectations if item.displayed == '$d']
        self.assertEqual(durations, [('aura_duration_ms', None), ('spell_duration', {'effect_spell': DOWNFALL}),
                                     ('spell_duration', {'effect_spell': REDEMPTION})])

    def test_expansion_without_token(self):
        scenario, expectations = self.build(SACRED_OATH, SACRED_OATH)
        run.validate(scenario)
        unreadable = [item.rule for item in expectations if item.rule.startswith(UNREADABLE)]
        self.assertEqual(unreadable, [])
        generic = [item.rule for item in expectations if item.rule.startswith(GENERIC)]
        self.assertEqual(generic, [GENERIC + 'tooltip has no $ token to check (prose-only effect; see README '
                                           '"Tooltip reading")'])

    def test_client_extension_note_is_classified_as_generic_not_unreadable(self):
        scenario, expectations = self.build(LIBRAM_OF_TENACITY, LIBRAM_OF_TENACITY)
        run.validate(scenario)
        self.assertFalse([item for item in expectations if item.rule.startswith(UNREADABLE)])
        generic = [item.rule for item in expectations if item.rule.startswith(GENERIC)]
        self.assertEqual(len(generic), 1)
        self.assertIn('@ext:', generic[0])

    def test_known_spells_parameter_still_adds_a_live_learn_step_for_a_future_state_dependent_conditional(self):
        scenario, _, _ = value_scenario(self.class_file, self.spells[VINDICATION], VINDICATION, frozenset({707385}))
        learns = [step['spell'] for step in scenario['steps'] if step['action'] == 'learn']
        self.assertEqual(learns, [VINDICATION, 707385])

    def test_conditional_true_branch_names_a_foreign_spells_own_effect(self):
        scenario, expectations = self.build(ETERNAL_BLESSING, ETERNAL_BLESSING)
        run.validate(scenario)
        self.assertFalse([item for item in expectations if item.rule.startswith(UNREADABLE)])
        foreign = next(item for item in expectations if item.model and item.model.get('effect_spell') == LIBRAMS)
        self.assertEqual(foreign.check, 'effect_value')
        self.assertIn('the true branch of the $?s573452 conditional', foreign.rule)
        self.assertIn(foreign.label, measured_labels(scenario))
        learns = [step['spell'] for step in scenario['steps'] if step['action'] == 'learn']
        self.assertEqual(learns, [ETERNAL_BLESSING])

    def test_conditional_true_branch_names_the_gating_spells_own_effect(self):
        scenario, expectations = self.build_extra(CHASTISE, CHASTISE)
        run.validate(scenario)
        self.assertFalse([item for item in expectations if item.rule.startswith(UNREADABLE)])
        foreign = next(item for item in expectations
                      if item.model and item.model.get('effect_spell') == CHASTISE_GATING)
        self.assertEqual((foreign.check, foreign.model['effect']), ('effect_value', 0))
        self.assertIn('the true branch of the $?s806525 conditional', foreign.rule)
        self.assertIn(foreign.label, measured_labels(scenario))
        learns = [step['spell'] for step in scenario['steps'] if step['action'] == 'learn']
        self.assertEqual(learns, [CHASTISE])

    def test_conditional_true_branch_on_a_mid_sentence_gate_is_the_token_after_it_not_a_trailing_one(self):
        scenario, expectations = self.build(RIGHTEOUS_TEMPEST, RIGHTEOUS_TEMPEST)
        run.validate(scenario)
        foreign = next(item for item in expectations
                      if item.model and item.model.get('effect_spell') == RIGHTEOUS_TEMPEST_GATING)
        self.assertEqual((foreign.check, foreign.model['effect'], foreign.displayed), ('effect_value', 1,
                                                                                       '$300512s2'))
        self.assertIn(foreign.label, measured_labels(scenario))
        self.assertTrue([item for item in expectations if item.check == 'aura_duration_ms'])

    def spell_owning_rank(self, rank_id):
        return next(spell for group in (self.spells, self.extra_spells) for spell in group.values()
                    if rank_id in spell.ranks)

    def test_every_static_conditional_entry_yields_its_declared_gating_spell_token(self):
        for entry in self.class_file['conditional_spells']:
            with self.subTest(spell=entry['spell']):
                spell = self.spell_owning_rank(entry['spell'])
                scenario, expectations, _ = value_scenario(self.class_file, spell, entry['spell'])
                run.validate(scenario)
                conditional = [item for item in expectations if 'the true branch of the $?s' in item.rule]
                self.assertEqual(len(conditional), 1, entry)
                self.assertFalse([item for item in expectations if item.rule.startswith(UNREADABLE)])

    def test_periodic_total_token_is_routed_through_the_existing_periodic_explanation(self):
        scenario, expectations, periodic_totals = value_scenario(self.class_file, self.extra_spells[LIGHTS_HOPE],
                                                                  LIGHTS_HOPE)
        run.validate(scenario)
        self.assertFalse([item for item in expectations if item.rule.startswith(UNREADABLE)])
        self.assertEqual(len(periodic_totals), 1)

    def test_a_foreign_token_totalled_over_its_own_spell_ticks_is_left_to_the_hit_scenario(self):
        for rank_id, label, effect_spell in ((500056, '500056 effect_value 500564e0 #0', 500564),
                                             (680238, '680238 effect_value 681177e0 #4', 681177)):
            with self.subTest(rank_id=rank_id):
                spell = ClassSpell(rank_id, str(rank_id), (rank_id,), rank_id, 1, False)
                scenario, expectations, periodic_totals = value_scenario(self.class_file, spell, rank_id)
                run.validate(scenario)
                self.assertNotIn(label, [item.label for item in expectations])
                self.assertIn({'label': label, 'effect': 0, 'effect_spell': effect_spell}, periodic_totals)
                self.assertFalse(self.steps_of(scenario, label))

    def test_a_foreign_token_read_per_tick_keeps_its_effect_value_read(self):
        spell = ClassSpell(500694, '500694', (500694,), 500694, 1, False)
        scenario, expectations, periodic_totals = value_scenario(self.class_file, spell, 500694)
        self.assertIn('500694 effect_value 803153e0 #0', [item.label for item in expectations])
        self.assertNotIn('500694 effect_value 803153e0 #0', [item['label'] for item in periodic_totals])

    def malice_of_guldan(self, class_file):
        spell = ClassSpell(MALICE_OF_GULDAN, str(MALICE_OF_GULDAN), (MALICE_OF_GULDAN,), MALICE_OF_GULDAN, 1, False)
        return value_scenario(class_file, spell, MALICE_OF_GULDAN)

    def test_an_expanded_foreign_total_is_probed_in_its_expansion(self):
        records = Records(DataSet(DBC_DIR))
        caster = structure_stats(self.class_file)
        values = read_tooltip(DataSet(DBC_DIR), MALICE_OF_GULDAN, caster).values
        ordinal = next(index for index, shown in enumerate(values) if shown.text == FELSTRIKE_TOTAL)
        shown = values[ordinal]
        self.assertTrue(periodic_reason(records, MALICE_OF_GULDAN, caster, shown, (FELSTRIKE, 0),
                                        ordinal).startswith(OVER_TICKS_REASON))
        self.assertIn('unreadable with a scaled duration or period',
                      periodic_reason(records, MALICE_OF_GULDAN, caster, shown, (FELSTRIKE, 0)))

    def test_an_unlisted_expanded_foreign_total_is_left_to_the_hit_scenario(self):
        scenario, expectations, periodic_totals = self.malice_of_guldan(self.class_file)
        self.assertNotIn(FELSTRIKE_LABEL, [item.label for item in expectations])
        self.assertIn({'label': FELSTRIKE_LABEL, 'effect': 0, 'effect_spell': FELSTRIKE}, periodic_totals)
        self.assertFalse(self.steps_of(scenario, FELSTRIKE_LABEL))

    def test_a_listed_foreign_total_keeps_its_effect_value_read_judged_per_tick(self):
        listed = {**self.class_file, PER_TICK_FOREIGN_TOTALS: [{'spell': FELSTRIKE, 'effect': 0, 'reason': 'x'}]}
        scenario, expectations, periodic_totals = self.malice_of_guldan(listed)
        run.validate(scenario)
        item, = [item for item in expectations if item.label == FELSTRIKE_LABEL]
        self.assertEqual((item.check, item.displayed, item.model),
                         ('effect_value', FELSTRIKE_TOTAL, {'effect_spell': FELSTRIKE, 'effect': 0, 'ticks': 6}))
        self.assertTrue(item.rule.startswith('read flat per tick'))
        self.assertNotIn(FELSTRIKE_LABEL, [entry['label'] for entry in periodic_totals])
        step, = [step for step in self.steps_of(scenario, FELSTRIKE_LABEL) if step['metric'] == 'spell_effect_value']
        self.assertEqual((step['spell'], step['effect']), (FELSTRIKE, 0))

    def test_a_foreign_ticking_token_with_an_unreadable_probe_is_unmeasurable(self):
        reason = 'periodic token read mixed with a scaled duration or period'
        original = periodic_reason

        def probe(records, rank_id, caster, shown, token=None, ordinal=None):
            if token == (FELSTRIKE, 0):
                return reason
            return original(records, rank_id, caster, shown, token, ordinal)

        with mock.patch('values.periodic_reason', side_effect=probe):
            scenario, expectations, periodic_totals = self.malice_of_guldan(self.class_file)
        item, = [item for item in expectations if item.label == FELSTRIKE_LABEL]
        self.assertEqual(item.rule, UNMEASURABLE + reason)
        self.assertNotIn(FELSTRIKE_LABEL, [entry['label'] for entry in periodic_totals])
        self.assertFalse(self.steps_of(scenario, FELSTRIKE_LABEL))

    def test_a_listed_foreign_effect_read_per_tick_is_refused(self):
        listed = {**self.class_file, PER_TICK_FOREIGN_TOTALS: [{'spell': 803153, 'effect': 0, 'reason': 'x'}]}
        spell = ClassSpell(500694, '500694', (500694,), 500694, 1, False)
        with self.assertRaisesRegex(ValueError, 'is no total over its ticks'):
            value_scenario(listed, spell, 500694)

    def test_a_listed_rolled_foreign_total_keeps_sampled_per_tick_reads(self):
        sunder = ClassSpell(705121, 'Sunder', (705121,), 705121, 0, False)
        felsworn = load_class_file(14)
        listed = {**felsworn, PER_TICK_FOREIGN_TOTALS: [{'spell': 556503, 'effect': 0, 'reason': 'x'}]}
        scenario, expectations, periodic_totals = value_scenario(listed, sunder, 705121)
        run.validate(scenario)
        item, = [entry for entry in expectations if entry.label == '705121 effect_value 556503e0 #1']
        self.assertEqual(item.model['effect_spell'], 556503)
        self.assertEqual(item.model['effect'], 0)
        self.assertEqual(item.model['ticks'], 4)
        self.assertEqual(item.model['samples'], 2)
        expected_labels = sample_labels('705121 effect_value 556503e0 #1', 2)
        sample_steps = [step for step in scenario['steps'] if step.get('label') in expected_labels]
        self.assertEqual([step['label'] for step in sample_steps], expected_labels)
        for step in sample_steps:
            self.assertEqual((step['action'], step['metric'], step['spell'], step['effect']),
                             ('assert', 'spell_effect_value', 556503, 0))
        self.assertNotIn('705121 effect_value 556503e0 #1', [entry['label'] for entry in periodic_totals])
        self.assertEqual(per_tick_ticks(Records(DataSet(DBC_DIR)), 556503, 0), 4)

    def ignite(self, rank_id, entries=None):
        class_file = {key: value for key, value in load_class_file(24).items() if key != PER_TICK_LITERAL_TOTALS}
        if entries is not None:
            class_file[PER_TICK_LITERAL_TOTALS] = entries
        spell = ClassSpell(rank_id, 'Ignite', (rank_id,), rank_id, 1, False)
        return value_scenario(class_file, spell, rank_id)

    def literal_entry(self, rank_id, effect=0):
        return {'spell': rank_id, 'effect': effect, 'reason': 'x'}

    def test_a_listed_literal_total_keeps_both_reads_judged_per_tick(self):
        for rank_id, ordinals in ((800791, (0,)), (502020, (0, 1))):
            with self.subTest(rank_id=rank_id):
                plain_scenario, plain, plain_totals = self.ignite(rank_id)
                scenario, expectations, periodic_totals = self.ignite(rank_id, [self.literal_entry(rank_id)])
                run.validate(scenario)
                self.assertEqual(scenario, plain_scenario)
                self.assertEqual(periodic_totals, plain_totals)
                self.assertEqual([item.label for item in expectations], [item.label for item in plain])
                labels = [f'{rank_id} {check} e0 #{ordinal}' for ordinal in ordinals
                          for check in ('effect_value', 'aura_amount')]
                changed = [(before, after) for before, after in zip(plain, expectations) if before != after]
                self.assertEqual(sorted(after.label for _, after in changed), sorted(labels))
                for before, after in changed:
                    self.assertEqual((after.check, after.effect_index, after.displayed),
                                     (before.check, before.effect_index, before.displayed))
                    self.assertEqual(after.model, {**(before.model or {}), 'ticks': 7})
                    self.assertTrue(after.rule.startswith("read flat per tick: the text's total over the 7 ticks of "
                                                          'effect 0 divided by its tick count'), after.rule)

    def test_an_unlisted_literal_total_is_read_as_before(self):
        _, expectations, _ = self.ignite(800791)
        item, = [item for item in expectations if item.label == '800791 aura_amount e0 #0']
        self.assertEqual((item.rule, item.model), ('read flat', None))

    def test_a_malformed_duplicated_or_unreasoned_literal_total_is_refused(self):
        entry = self.literal_entry(800791)
        for entries in ([{'spell': 800791, 'effect': 0}], [{**entry, 'reason': ' '}], [{**entry, 'extra': 1}],
                        [{**entry, 'effect': 3}], [{**entry, 'spell': '800791'}], [800791], [entry, entry]):
            with self.subTest(entries=entries):
                with self.assertRaisesRegex(ValueError, PER_TICK_LITERAL_TOTALS):
                    self.ignite(800791, entries)

    def test_a_literal_total_of_a_non_ticking_effect_is_refused(self):
        with self.assertRaisesRegex(ValueError, f'{PER_TICK_LITERAL_TOTALS}: 800791 .*no ticking aura'):
            self.ignite(800791, [self.literal_entry(800791, 1)])

    def test_a_literal_total_without_an_integer_tick_count_of_two_is_refused(self):
        for ticks in (1, 6.5):
            with self.subTest(ticks=ticks):
                with mock.patch('values.per_tick_ticks', return_value=ticks):
                    with self.assertRaisesRegex(ValueError, f'{PER_TICK_LITERAL_TOTALS}: 800791 .*at least 2'):
                        self.ignite(800791, [self.literal_entry(800791)])

    def test_a_stale_literal_total_is_refused(self):
        with mock.patch('values.read_tooltip', return_value=Readout([], [])):
            with self.assertRaisesRegex(ValueError, f'{PER_TICK_LITERAL_TOTALS}: 800791 shows no token'):
                self.ignite(800791, [self.literal_entry(800791)])

    def test_a_literal_total_with_its_own_periodic_route_is_refused(self):
        for reason in (f'{OVER_TICKS_REASON} 0; the hit scenario judges one tick', 'unreadable probe'):
            with self.subTest(reason=reason):
                with mock.patch('values.periodic_reason', return_value=reason):
                    with self.assertRaisesRegex(ValueError, f'{PER_TICK_LITERAL_TOTALS}: 800791 .*periodic route'):
                        self.ignite(800791, [self.literal_entry(800791)])

    def test_a_token_that_proves_no_literal_total_is_refused(self):
        for text in ('$s1', '${$m1*6}', '${$m1*70}', '${$m1*7.5}', '${$m1*7+1}'):
            with self.subTest(text=text):
                readout = Readout([Displayed(text, 176.0, 0, 'flat')], [])
                with mock.patch('values.read_tooltip', return_value=readout):
                    with self.assertRaisesRegex(ValueError, f'{PER_TICK_LITERAL_TOTALS}: 800791 .*no literal total'):
                        self.ignite(800791, [self.literal_entry(800791)])

    def test_trailing_digit_on_a_proc_count_token_is_unmeasurable_not_unreadable(self):
        scenario, expectations = self.build(LIGHTKEEPER, LIGHTKEEPER)
        run.validate(scenario)
        self.assertFalse([item for item in expectations if item.rule.startswith(UNREADABLE)])

    def test_every_templar_rank_has_a_valid_scenario_and_no_dropped_expectation(self):
        all_periodic_total_labels = []
        for spell in self.spells.values():
            for rank_id in spell.ranks:
                scenario, expectations, periodic_totals = value_scenario(self.class_file, spell, rank_id)
                run.validate(scenario)
                labels = [item.label for item in expectations]
                self.assertEqual(len(labels), len(set(labels)), rank_id)
                self.assertTrue([item for item in expectations if item.check != 'known_aura'], rank_id)
                measured = measured_labels(scenario)
                for item in expectations:
                    self.assertIn(item.check, CHECKS)
                    self.assertIsInstance(item, Expectation)
                    if item.label not in measured:
                        self.assertTrue(item.rule.startswith((UNREADABLE, UNMEASURABLE, GENERIC)), (rank_id, item))
                    step_labels = [step.get('label') for step in scenario['steps']]
                    self.assertLessEqual(step_labels.count(item.label), 1, (rank_id, item.label))
                total_labels = [item['label'] for item in periodic_totals]
                self.assertFalse(set(total_labels) & set(labels), rank_id)
                all_periodic_total_labels += total_labels
        self.assertEqual(len(all_periodic_total_labels), len(set(all_periodic_total_labels)))


class ConditionalExtraValuesTest(unittest.TestCase):
    def shown(self, text):
        return Displayed(text, 1.0, None, 'flat', None)

    def test_the_inserted_token_is_found_even_when_it_is_not_trailing(self):
        base = [self.shown('$a'), self.shown('$b')]
        gated = [self.shown('$a'), self.shown('$new'), self.shown('$b')]
        self.assertEqual(conditional_extra_values(base, gated, 1, 2), [gated[1]])

    def test_a_trailing_insertion_is_found_too(self):
        base = [self.shown('$a')]
        gated = [self.shown('$a'), self.shown('$new')]
        self.assertEqual(conditional_extra_values(base, gated, 1, 2), [gated[1]])

    def test_no_extra_token_raises_instead_of_silently_passing(self):
        base = [self.shown('$a')]
        with self.assertRaises(ValueError):
            conditional_extra_values(base, base, 1, 2)

    def test_a_missing_base_token_raises_instead_of_guessing(self):
        base = [self.shown('$a'), self.shown('$b')]
        gated = [self.shown('$a'), self.shown('$new')]
        with self.assertRaises(ValueError):
            conditional_extra_values(base, gated, 1, 2)


class ForeignEffectFixtureTest(unittest.TestCase):
    def test_effect_that_the_referenced_record_does_not_define_is_never_measured(self):
        with tempfile.TemporaryDirectory() as temp:
            write_fixture(Path(temp), FIXTURE_SPELLS, FIXTURE_VARIABLES)
            dbc = DataSet(Path(temp))
            shown = read_tooltip(dbc, 13, FIXTURE_CASTER).values[0]
            self.assertEqual((shown.text, shown.spell_id), ('$10s2', 10))
            self.assertEqual(foreign_effect(Records(dbc), 13, shown), (None, 'effect 1 of spell 10 does not exist'))

    def test_foreign_radius_of_a_disabled_effect_is_unmeasurable(self):
        with tempfile.TemporaryDirectory() as temp:
            write_fixture(Path(temp), FIXTURE_SPELLS, FIXTURE_VARIABLES)
            records = Records(DataSet(Path(temp)))
            shown = Displayed('$43a1', 8.0, None, 'radius_yards', 43)
            self.assertEqual(foreign_radius(records, 99, shown), ({'effect_spell': 43, 'effect': 0}, ''))
            disabled = frozenset({(43, 0)})
            self.assertEqual(foreign_radius(records, 99, shown, disabled),
                             (None, 'effect 0 of spell 43 is disabled by a server correction'))

    def test_disabled_foreign_effects_reads_the_class_file_entries(self):
        self.assertEqual(disabled_foreign_effects({'disabled_foreign_effects': [{'spell': 43, 'effect': 0}]}),
                         frozenset({(43, 0)}))
        self.assertEqual(disabled_foreign_effects({}), frozenset())

    def test_seconds_of_an_aura_with_an_amplitude_stay_a_judged_value(self):
        with tempfile.TemporaryDirectory() as temp:
            write_fixture(Path(temp), FIXTURE_SPELLS, FIXTURE_VARIABLES)
            records = Records(DataSet(Path(temp)))
            for spell_id in (NON_PERIODIC_AURA_WITH_AMPLITUDE, PERIODIC_AURA_WITH_SECONDS):
                with self.subTest(spell=spell_id):
                    shown = read_tooltip(records.dbc, spell_id, FIXTURE_CASTER).values[0]
                    self.assertEqual((shown.text, shown.effect_index, shown.kind), ('$/1000;s1', 0, 'duration_ms'))
                    self.assertEqual(periodic_reason(records, spell_id, FIXTURE_CASTER, shown), '')


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class RequiredTargetHealthStepsTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.records = Records(DataSet(DBC_DIR))

    def test_a_spell_without_a_target_aura_state_needs_no_fixture(self):
        facts = facts_of(self.records, VINDICATION_RANK_2)
        self.assertEqual(facts.target_aura_state, 0)
        self.assertEqual(required_target_health_steps(facts), [])

    def test_titanstrike_establishes_the_healthless_35_percent_fixture(self):
        facts = facts_of(self.records, TITANSTRIKE_MAX_RANK)
        self.assertEqual(facts.target_aura_state, AURA_STATE_HEALTHLESS_35_PERCENT)
        self.assertEqual(required_target_health_steps(facts),
                         [{'action': 'set_health_pct', 'actor': CASTER, 'target': TARGET, 'pct': 30},
                          {'action': 'wait', 'ms': 1000}])

    def test_a_different_target_id_is_used_verbatim(self):
        facts = facts_of(self.records, TITANSTRIKE_MAX_RANK)
        steps = required_target_health_steps(facts, 'leech_before')
        self.assertEqual(steps[0]['target'], 'leech_before')

    def test_a_frozen_target_state_is_set_by_a_frost_nova_fixture_on_the_target(self):
        facts = replace(facts_of(self.records, TITANSTRIKE_MAX_RANK), target_aura_state=AURA_STATE_FROZEN)
        self.assertEqual(required_target_health_steps(facts, 'dummy'),
                         [{'action': 'set_aura', 'actor': CASTER, 'target': 'dummy', 'spell': 122, 'stacks': 1}])

    def test_the_healthless_20_percent_state_sets_the_target_to_15_percent(self):
        facts = replace(facts_of(self.records, TITANSTRIKE_MAX_RANK),
                        target_aura_state=AURA_STATE_HEALTHLESS_20_PERCENT)
        self.assertEqual(required_target_health_steps(facts)[0]['pct'], 15)

    def test_an_unmapped_aura_state_raises_unmodelled_instead_of_a_silent_skip(self):
        facts = replace(facts_of(self.records, TITANSTRIKE_MAX_RANK), target_aura_state=99)
        with self.assertRaises(Unmodelled) as raised:
            required_target_health_steps(facts)
        self.assertIn('target aura state 99 has no scenario fixture', raised.exception.reason)


class FixtureHealthStepTest(unittest.TestCase):
    def test_sets_health_to_a_percentage_of_the_shared_fixture_maximum(self):
        self.assertEqual(fixture_health_step('ally', 50),
                         {'action': 'set_health', 'actor': 'ally', 'value': FIXTURE_MAX_HEALTH // 2,
                          'maximum': FIXTURE_MAX_HEALTH})

    def test_the_actor_is_used_verbatim(self):
        self.assertEqual(fixture_health_step(CASTER, 100)['actor'], CASTER)


IMMOLATION_AURA = 800207
IMMOLATION_AURA_HEALTH_COST = 10


def raw_power_steps(power_type, cost, actor=CASTER):
    return [{'action': 'set_power', 'actor': actor, 'power': power_type, 'value': cost}]


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class HealthPowerCostTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.records = Records(DataSet(DBC_DIR))
        cls.class_file = load_fixture_class_file(TEMPLAR_CLASS_ID)
        cls.spells = {spell.spell_id: spell for spell in class_spells(DBC_DIR, TEMPLAR_CLASS_ID, HEADER)}

    def health_paid_scenario(self, pay=pay_power_steps):
        def health_paid(records, rank_id):
            facts = facts_of(records, rank_id)
            return replace(facts, power_type=HEALTH_POWER) if rank_id == ARGENT_BLADE_RANK_2 else facts

        with mock.patch('values.facts_of', health_paid), mock.patch('values.pay_power_steps', pay):
            scenario, _, _ = value_scenario(self.class_file, self.spells[ARGENT_BLADE], ARGENT_BLADE_RANK_2)
        return scenario

    def test_immolation_aura_is_paid_from_health_after_a_health_check(self):
        facts = facts_of(self.records, IMMOLATION_AURA)
        self.assertEqual((facts.power_type, facts.mana_cost), (HEALTH_POWER, IMMOLATION_AURA_HEALTH_COST))
        self.assertEqual(pay_power_steps(facts.power_type, facts.mana_cost),
                         [{'action': 'assert', 'label': 'SETUP: caster health pays the 10 health cost',
                           'actor': CASTER, 'metric': 'health', 'min': IMMOLATION_AURA_HEALTH_COST + 1}])

    def test_other_power_types_keep_their_set_power_step(self):
        self.assertEqual(pay_power_steps(ENERGY, ARGENT_BLADE_RANK_2_ENERGY_COST, 'ally'),
                         raw_power_steps(ENERGY, ARGENT_BLADE_RANK_2_ENERGY_COST, 'ally'))
        self.assertEqual(list(pay_power_steps(ENERGY, ARGENT_BLADE_RANK_2_ENERGY_COST)[0]),
                         ['action', 'actor', 'power', 'value'])

    def test_a_health_paid_value_scenario_checks_the_health_before_the_cast_and_passes_the_validator(self):
        scenario = self.health_paid_scenario()
        run.validate(scenario)
        steps = scenario['steps']
        self.assertEqual([step for step in steps if step['action'] == 'set_power'], [])
        checks = [step for step in steps if step.get('metric') == 'health']
        self.assertEqual([(step['action'], step['actor'], step['min']) for step in checks],
                         [('assert', CASTER, ARGENT_BLADE_RANK_2_ENERGY_COST + 1)])
        cast = next(index for index, step in enumerate(steps) if step['action'] == 'cast')
        self.assertLess(steps.index(checks[0]), cast)

    def test_mutant_writing_the_health_power_type_is_refused_by_the_validator(self):
        scenario = self.health_paid_scenario(raw_power_steps)
        with self.assertRaisesRegex(ValueError, 'value is too large'):
            run.validate(scenario)


DECIMATE = 804194
LESSER_SHADOW_HOUND = 50224
HOUNDMASTERS_CALL = 802273
HOUNDMASTER = 705450


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class SummonAuraCarrierTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.class_file = {**load_fixture_class_file(TEMPLAR_CLASS_ID), 'summon_aura_carriers': [
            {'spell': DECIMATE, 'entry': LESSER_SHADOW_HOUND, 'summon': HOUNDMASTERS_CALL, 'learn': [HOUNDMASTER],
             'reason': 'test'}]}
        cls.decimate = ClassSpell(DECIMATE, 'Decimate', (DECIMATE,), DECIMATE, 0, False)

    def build(self, class_file):
        scenario, expectations, _ = value_scenario(class_file, self.decimate, DECIMATE)
        return scenario, {item.label: item for item in expectations}

    def reads(self, scenario, label):
        return [step for step in scenario['steps'] if step.get('label') == label]

    def test_an_aura_applied_to_summons_is_read_on_the_summoned_carrier(self):
        scenario, expectations = self.build(self.class_file)
        run.validate(scenario)
        read, = self.reads(scenario, f'{DECIMATE} aura_duration_ms #0')
        self.assertEqual((read['actor'], read['metric'], read['entry'], read['spell']),
                         (CASTER, 'owned_creature_aura_max_duration_ms', LESSER_SHADOW_HOUND, DECIMATE))
        self.assertTrue(expectations[f'{DECIMATE} aura_duration_ms #0'].rule.startswith('read '))
        present, = self.reads(scenario, f'{DECIMATE} aura_present')
        self.assertEqual((present['metric'], present['entry']), ('owned_creature_count', LESSER_SHADOW_HOUND))

    def test_the_carrier_is_summoned_before_the_cast_at_a_placed_dummy(self):
        scenario, _ = self.build(self.class_file)
        steps = scenario['steps']
        casts = [step for step in steps if step.get('action') == 'cast']
        self.assertEqual([(step['spell'], step.get('target')) for step in casts],
                         [(HOUNDMASTERS_CALL, TARGET), (DECIMATE, None)])
        setup = next(step for step in steps if step.get('label', '').startswith('SETUP:'))
        self.assertLess(steps.index(casts[0]), steps.index(setup))
        self.assertLess(steps.index(setup), steps.index(casts[1]))
        self.assertEqual((setup['metric'], setup['entry'], setup['equals']),
                         ('owned_creature_count', LESSER_SHADOW_HOUND, 1))
        learned = [step['spell'] for step in steps if step.get('action') == 'learn']
        self.assertLess(learned.index(HOUNDMASTER), learned.index(HOUNDMASTERS_CALL))
        self.assertEqual([creature['id'] for creature in scenario['creatures']], [TARGET])

    def test_an_amount_no_owned_metric_reads_is_unmeasurable_and_not_read(self):
        scenario, expectations = self.build(self.class_file)
        amount = expectations[f'{DECIMATE} aura_amount e0 #1']
        self.assertTrue(amount.rule.startswith(UNMEASURABLE))
        self.assertIn('summons only', amount.rule)
        self.assertFalse(self.reads(scenario, amount.label))

    def test_mutant_without_the_carrier_reads_the_caster_that_holds_no_application(self):
        plain = {key: value for key, value in self.class_file.items() if key != 'summon_aura_carriers'}
        scenario, expectations = self.build(plain)
        read, = self.reads(scenario, f'{DECIMATE} aura_duration_ms #0')
        self.assertEqual((read['actor'], read['metric']), (CASTER, 'aura_duration_ms'))
        self.assertFalse([step for step in scenario['steps'] if step.get('label', '').startswith('SETUP:')])
        self.assertTrue(expectations[f'{DECIMATE} aura_amount e0 #1'].rule.startswith('read '))


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class ValueAllyCastTest(unittest.TestCase):
    ALLY_ONLY = 503498
    BLESSED_ONLY = 804250
    BLESS = 804247

    @classmethod
    def setUpClass(cls):
        cls.class_file = load_fixture_class_file(TEMPLAR_CLASS_ID)

    def build(self, spell_id, entries):
        class_file = {**self.class_file, **({'value_ally_casts': entries} if entries is not None else {})}
        scenario, _, _ = value_scenario(class_file, ClassSpell(spell_id, 'Test', (spell_id,), spell_id, 0, False),
                                        spell_id)
        return scenario

    def casts(self, scenario):
        return [step for step in scenario['steps'] if step['action'] == 'cast']

    def test_a_listed_ally_spell_is_cast_at_the_ally_fixture(self):
        scenario = self.build(self.ALLY_ONLY, [{'spell': self.ALLY_ONLY}])
        run.validate(scenario)
        cast, = self.casts(scenario)
        self.assertEqual((cast['spell'], cast['target']), (self.ALLY_ONLY, ALLY))
        self.assertEqual([player['id'] for player in scenario['players']], [CASTER, ALLY])

    def test_without_the_list_the_cast_keeps_no_target(self):
        for entries in (None, [], [{'spell': self.BLESS}]):
            cast, = self.casts(self.build(self.ALLY_ONLY, entries))
            self.assertNotIn('target', cast)

    def test_setup_casts_are_learned_and_cast_at_the_ally_with_a_settle_before_the_cast(self):
        scenario = self.build(self.BLESSED_ONLY, [{'spell': self.BLESSED_ONLY, 'setup_casts': [self.BLESS]}])
        run.validate(scenario)
        steps = scenario['steps']
        setup, cast = self.casts(scenario)
        self.assertEqual((setup['spell'], setup['target'], cast['spell'], cast['target']),
                         (self.BLESS, ALLY, self.BLESSED_ONLY, ALLY))
        self.assertIn({'action': 'learn', 'actor': CASTER, 'spell': self.BLESS}, steps)
        between = steps[steps.index(setup) + 1:steps.index(cast)]
        self.assertEqual([step['action'] for step in between if step['action'] == 'wait'], ['wait'])
        self.assertGreaterEqual(sum(step['ms'] for step in between if step['action'] == 'wait'), 1500)

    def test_an_entry_takes_spell_and_setup_casts_only(self):
        for entry in ({'spell': self.ALLY_ONLY, 'target': 'ally'}, {'spell': self.ALLY_ONLY, 'setup_casts': 804247},
                      {'spell': self.ALLY_ONLY, 'setup_casts': ['804247']}):
            with self.assertRaises(ValueError):
                self.build(self.ALLY_ONLY, [entry])
        with self.assertRaises(ValueError):
            self.build(self.ALLY_ONLY, [{'spell': self.ALLY_ONLY}, {'spell': self.ALLY_ONLY}])

    def test_ally_cast_reads_ally_and_raid_auras_on_ally_and_groups_for_raid_targets(self):
        for spell_id, expect_group, metrics in (
                (500751, True, ('aura', 'aura_duration_ms', 'aura_amount')),
                (520345, False, ('aura', 'aura_amplitude_ms', 'aura_duration_ms')),
                (704476, False, ('aura', 'aura_duration_ms', 'aura_amount'))):
            with self.subTest(spell=spell_id):
                class_file = {**self.class_file, 'value_ally_casts': [{'spell': spell_id}]}
                scenario, _, _ = value_scenario(
                    class_file, ClassSpell(spell_id, 'Test', (spell_id,), spell_id, 0, False), spell_id)
                run.validate(scenario)
                steps = scenario['steps']
                cast, = self.casts(scenario)
                self.assertEqual((cast['spell'], cast['target']), (spell_id, ALLY))
                self.assertEqual(any(step.get('action') == 'group' for step in steps), expect_group)
                aura_steps = [step for step in steps if step.get('metric') in metrics and step.get('spell') == spell_id]
                self.assertTrue(aura_steps)
                self.assertTrue(all(step['actor'] == ALLY for step in aura_steps))
                plain, _, _ = value_scenario(
                    {k: v for k, v in self.class_file.items() if k != 'value_ally_casts'},
                    ClassSpell(spell_id, 'Test', (spell_id,), spell_id, 0, False), spell_id)
                plain_auras = [step for step in plain['steps']
                               if step.get('metric') in metrics and step.get('spell') == spell_id]
                self.assertTrue(all(step['actor'] == CASTER for step in plain_auras))

    def test_ally_cast_percentage_energy_funding_runs_after_ally_setup_steps(self):
        felsworn = load_class_file(14)
        spell_id = 523483
        setup_spell = 523495
        class_file = {**felsworn, 'value_ally_casts': [{'spell': spell_id, 'setup_casts': [setup_spell]}]}
        scenario, _, _ = value_scenario(
            class_file, ClassSpell(spell_id, 'Manari', (spell_id,), spell_id, 0, False), spell_id)
        run.validate(scenario)
        steps = scenario['steps']
        setup_settle = max(i for i, step in enumerate(steps) if step.get('label') == f'{setup_spell} ally setup settle')
        judged_cast = max(i for i, step in enumerate(steps)
                          if step.get('action') == 'cast' and step.get('spell') == spell_id)
        fund_steps = [i for i, step in enumerate(steps)
                      if step.get('action') == 'set_power' and step.get('actor') == CASTER and step.get('power') == ENERGY]
        self.assertTrue(fund_steps)
        self.assertLess(setup_settle, fund_steps[-1])
        self.assertLess(fund_steps[-1], judged_cast)


class FirstAuraEffectTest(unittest.TestCase):
    FACTS = RankFacts(passive=False, effects=(50, 28, 27), aura_names=(0, 0, 8), target_a=(47, 47, 31),
                      target_b=(0, 0, 0), power_type=0, mana_cost=0, mana_cost_per_level=0, mana_cost_percentage=11,
                      recast_ms=180000, cast_time_ms=0, caster_aura_spell=0, target_aura_state=0)

    def test_the_first_aura_effect_is_found(self):
        self.assertEqual(first_aura_effect(self.FACTS), 2)

    def test_a_removed_effect_is_no_aura(self):
        self.assertIsNone(first_aura_effect(self.FACTS, frozenset({2})))


WITCH_DOCTOR_CLASS_ID = 13
VOODOO_CAULDRON = 804684


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class RemovedOwnEffectTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        class_file = load_class_file(WITCH_DOCTOR_CLASS_ID)
        kept = [entry for entry in class_file.get('removed_own_effects', []) if entry['spell'] != VOODOO_CAULDRON]
        cls.kept = {**class_file, 'removed_own_effects': kept}
        cls.removed = {**class_file, 'removed_own_effects': kept + [
            {'spell': VOODOO_CAULDRON, 'effect': 2, 'reason': 'fixture: the load contract zeroes Effect[2]'}]}
        cls.cauldron = next(spell for spell in class_spells(DBC_DIR, WITCH_DOCTOR_CLASS_ID, HEADER)
                            if VOODOO_CAULDRON in spell.ranks)

    def read(self, class_file: dict) -> tuple[dict, dict]:
        scenario, expectations, _ = value_scenario(class_file, self.cauldron, VOODOO_CAULDRON)
        return scenario, {expectation.label: expectation.rule for expectation in expectations}

    def test_the_removed_radius_and_aura_are_unmeasurable_and_not_read(self):
        scenario, rules = self.read(self.removed)
        self.assertEqual(rules[f'{VOODOO_CAULDRON} effect_radius e2 #2'], UNMEASURABLE + REMOVED_RADIUS)
        for label in (f'{VOODOO_CAULDRON} aura_duration_ms #0', f'{VOODOO_CAULDRON} aura_duration_ms #3'):
            self.assertEqual(rules[label], UNMEASURABLE + 'the spell is passive or applies no aura')
        metrics = [step.get('metric') for step in scenario['steps']]
        self.assertNotIn('spell_effect_radius', metrics)
        self.assertNotIn('aura_duration_ms', metrics)
        self.assertIn('cooldown_ms', metrics)
        run.validate(scenario)

    def test_without_the_class_fact_the_effect_is_read(self):
        scenario, rules = self.read(self.kept)
        self.assertEqual(rules[f'{VOODOO_CAULDRON} effect_radius e2 #2'], 'read radius_yards')
        self.assertIn('spell_effect_radius', [step.get('metric') for step in scenario['steps']])


KNIGHT_OF_XOROTH_CLASS_ID = 17
DARKRIDER = 704980


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class RemovedOwnEffectValueTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        class_file = load_class_file(KNIGHT_OF_XOROTH_CLASS_ID)
        kept = [entry for entry in class_file.get('removed_own_effects', []) if entry['spell'] != DARKRIDER]
        cls.kept = {**class_file, 'removed_own_effects': kept}
        cls.removed = {**class_file, 'removed_own_effects': kept + [
            {'spell': DARKRIDER, 'effect': 1, 'reason': 'fixture: the load contract zeroes Effect[1]'}]}
        cls.darkrider = next(spell for spell in class_spells(DBC_DIR, KNIGHT_OF_XOROTH_CLASS_ID, HEADER)
                             if DARKRIDER in spell.ranks)

    def read(self, class_file: dict) -> tuple[list[tuple], dict, dict]:
        scenario, expectations, _ = value_scenario(class_file, self.darkrider, DARKRIDER)
        reads = [(step.get('spell'), step.get('effect')) for step in scenario['steps']
                 if step.get('metric') == 'spell_effect_value']
        return reads, {expectation.label: expectation.rule for expectation in expectations}, scenario

    def test_the_removed_value_is_unmeasurable_and_not_read(self):
        reads, rules, scenario = self.read(self.removed)
        self.assertEqual(rules[f'{DARKRIDER} effect_value e1 #0'], UNMEASURABLE + REMOVED_VALUE)
        self.assertEqual(rules[f'{DARKRIDER} effect_value e2 #1'], 'read flat')
        self.assertNotIn((DARKRIDER, 1), reads)
        self.assertIn((DARKRIDER, 2), reads)
        run.validate(scenario)

    def test_without_the_class_fact_the_value_is_read(self):
        reads, rules, _ = self.read(self.kept)
        self.assertEqual(rules[f'{DARKRIDER} effect_value e1 #0'], 'read percent')
        self.assertIn((DARKRIDER, 1), reads)


PYROMANCER_CLASS_ID = 24
REFERENCED_REMOVALS = {520937: (802804, 0, 1), 802780: (807402, 1, 4)}


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class RemovedReferencedEffectTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        class_file = load_class_file(PYROMANCER_CLASS_ID)
        cls.removed = class_file
        cls.kept = {**class_file, 'removed_own_effects': []}
        cls.spells = {rank: next(spell for spell in selected_spells(class_file, DBC_DIR, [rank])
                                 if rank in spell.ranks) for rank in REFERENCED_REMOVALS}

    def read(self, class_file: dict, rank: int) -> tuple[list[tuple], dict, dict]:
        scenario, expectations, _ = value_scenario(class_file, self.spells[rank], rank)
        reads = [(step.get('spell'), step.get('effect')) for step in scenario['steps']
                 if step.get('metric') == 'spell_effect_value']
        return reads, {expectation.label: expectation.rule for expectation in expectations}, scenario

    def test_a_referenced_removed_value_is_unmeasurable_and_not_read(self):
        for rank, (spell_id, effect, ordinal) in REFERENCED_REMOVALS.items():
            with self.subTest(rank=rank):
                reads, rules, scenario = self.read(self.removed, rank)
                self.assertEqual(rules[f'{rank} effect_value {spell_id}e{effect} #{ordinal}'],
                                 UNMEASURABLE + REMOVED_VALUE)
                self.assertNotIn((spell_id, effect), reads)
                run.validate(scenario)

    def test_without_the_class_fact_the_referenced_value_is_read(self):
        for rank, (spell_id, effect, ordinal) in REFERENCED_REMOVALS.items():
            with self.subTest(rank=rank):
                reads, rules, _ = self.read(self.kept, rank)
                self.assertTrue(rules[f'{rank} effect_value {spell_id}e{effect} #{ordinal}'].startswith('read '))
                self.assertIn((spell_id, effect), reads)


DREADFALL = 806175
CULTIST_CLASS_ID = 25


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class HonourMinRangeTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.cultist = load_class_file(CULTIST_CLASS_ID)
        cls.records = Records(DataSet(DBC_DIR))
        cls.dreadfall = ClassSpell(DREADFALL, 'Dreadfall', (DREADFALL,), DREADFALL, 0, False)

    def test_non_ranged_minimum_range_requires_opt_in_and_places_dummy_at_midpoint(self):
        from hits import hit_parts
        from values import DUMMY_DISTANCE, HONOUR_MIN_RANGE_KEY, cast_distance
        self.assertEqual(cast_distance(self.records, DREADFALL), DUMMY_DISTANCE)
        self.assertEqual(cast_distance(self.records, DREADFALL, min_range=True), 24.0)
        without = {key: value for key, value in self.cultist.items() if key != HONOUR_MIN_RANGE_KEY}
        with_opt = {**without, HONOUR_MIN_RANGE_KEY: True}
        sc_plain, _, _ = value_scenario(without, self.dreadfall, DREADFALL)
        sc_opt, _, _ = value_scenario(with_opt, self.dreadfall, DREADFALL)
        self.assertEqual(sc_plain['creatures'][0]['distance'], DUMMY_DISTANCE)
        self.assertEqual(sc_opt['creatures'][0]['distance'], 24.0)
        run.validate(sc_opt)
        hit_plain, = hit_parts(without, self.dreadfall, 1, DREADFALL)
        hit_opt, = hit_parts(with_opt, self.dreadfall, 1, DREADFALL)
        self.assertEqual(hit_plain[0]['creatures'][0]['distance'], DUMMY_DISTANCE)
        self.assertEqual(hit_opt[0]['creatures'][0]['distance'], 24.0)
        run.validate(hit_opt[0])

    def test_non_boolean_honour_min_range_is_refused(self):
        from values import HONOUR_MIN_RANGE_KEY, honour_min_range
        for bad in (1, 'true', None, []):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                honour_min_range({HONOUR_MIN_RANGE_KEY: bad})


CRIPPLING_SHOT = 804725
ELUDE = 801345
SPIRITUAL_ASCENSION_RANKS_ABOVE_60 = (500759, 500760)


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class RangerToolFlagsTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.templar = load_fixture_class_file(TEMPLAR_CLASS_ID)
        cls.records = Records(DataSet(DBC_DIR))

    def steps(self, class_file: dict, spell_id: int) -> tuple[list[dict], dict[str, str]]:
        scenario, expectations, _ = value_scenario(class_file, ClassSpell(spell_id, 'Test', (spell_id,), spell_id, 0,
                                                                          False), spell_id)
        run.validate(scenario)
        return scenario['steps'], {expectation.label: expectation.rule for expectation in expectations}

    def test_non_boolean_flags_are_refused(self):
        from values import (MISSILE_WAIT_AT_MELEE_DISTANCE_KEY, SKIP_RANKS_ABOVE_LEVEL_KEY,
                            missile_wait_at_melee_distance, skip_ranks_above_level)
        for key, reader in ((SKIP_RANKS_ABOVE_LEVEL_KEY, skip_ranks_above_level),
                            (MISSILE_WAIT_AT_MELEE_DISTANCE_KEY, missile_wait_at_melee_distance)):
            self.assertFalse(reader({}))
            self.assertTrue(reader({key: True}))
            for bad in (1, 'true', None, []):
                with self.subTest(key=key, bad=bad), self.assertRaises(ValueError):
                    reader({key: bad})

    def test_a_missile_at_the_melee_distance_is_waited_for_only_when_the_class_opts_in(self):
        from values import (CAST_MARGIN_MS, DUMMY_DISTANCE, MISSILE_MIN_DISTANCE_YD, MISSILE_WAIT_AT_MELEE_DISTANCE_KEY,
                            MISSILE_WAIT_LABEL, cast_distance, missile_wait_ms)
        import math
        speed = self.records.field('Spell', CRIPPLING_SHOT, 'Speed')
        self.assertGreater(speed, 0)
        self.assertEqual(cast_distance(self.records, CRIPPLING_SHOT), DUMMY_DISTANCE)
        self.assertEqual(missile_wait_ms(self.records, CRIPPLING_SHOT, DUMMY_DISTANCE), 0)
        expected_ms = math.ceil(MISSILE_MIN_DISTANCE_YD / speed * 1000) + CAST_MARGIN_MS
        self.assertEqual(missile_wait_ms(self.records, CRIPPLING_SHOT, DUMMY_DISTANCE, force=True),
                         expected_ms)
        plain, _ = self.steps(self.templar, CRIPPLING_SHOT)
        opted, _ = self.steps({**self.templar, MISSILE_WAIT_AT_MELEE_DISTANCE_KEY: True}, CRIPPLING_SHOT)
        self.assertNotIn(MISSILE_WAIT_LABEL, [step.get('label') for step in plain])
        cast = next(index for index, step in enumerate(opted) if step.get('action') == 'cast')
        wait = opted[cast + 1]
        self.assertEqual((wait['action'], wait['label'], wait['ms']), ('wait', MISSILE_WAIT_LABEL, expected_ms))
        aura_reads = [index for index, step in enumerate(opted) if step.get('metric') in ('aura_amount',
                                                                                         'aura_duration_ms')]
        self.assertTrue(aura_reads)
        self.assertTrue(all(index > cast + 1 for index in aura_reads))
        self.assertEqual([step for step in opted if step.get('label') != MISSILE_WAIT_LABEL], plain)

    def test_a_cooldown_on_event_spell_reads_its_cooldown_after_cancelling_its_own_aura(self):
        from values import COOLDOWN_ON_EVENT_RULE, SPELL_ATTR0_COOLDOWN_ON_EVENT
        self.assertTrue(self.records.field('Spell', ELUDE, 'Attributes') & SPELL_ATTR0_COOLDOWN_ON_EVENT)
        steps, rules = self.steps(self.templar, ELUDE)
        cancel = next(index for index, step in enumerate(steps) if step.get('action') == 'cancel_aura')
        self.assertEqual((steps[cancel]['actor'], steps[cancel]['spell']), (CASTER, ELUDE))
        self.assertGreater(cancel, next(index for index, step in enumerate(steps) if step.get('action') == 'cast'))
        self.assertEqual(steps[cancel + 1]['label'], f'{ELUDE} cooldown_ms')
        self.assertEqual(rules[f'{ELUDE} cooldown_ms'],
                         'max(RecoveryTime, CategoryRecoveryTime)' + COOLDOWN_ON_EVENT_RULE)

    def test_a_cooldown_starting_on_cast_is_read_without_cancelling(self):
        from values import SPELL_ATTR0_COOLDOWN_ON_EVENT
        self.assertFalse(self.records.field('Spell', CRIPPLING_SHOT, 'Attributes') & SPELL_ATTR0_COOLDOWN_ON_EVENT)
        steps, rules = self.steps(self.templar, CRIPPLING_SHOT)
        self.assertNotIn('cancel_aura', [step.get('action') for step in steps])
        self.assertEqual(rules[f'{CRIPPLING_SHOT} cooldown_ms'], 'max(RecoveryTime, CategoryRecoveryTime)')

    def test_ranks_learned_above_the_class_level_are_generated_only_without_the_opt_in(self):
        from conformance import generate
        from values import SKIP_RANKS_ABOVE_LEVEL_KEY
        extra_spells = [entry['spell'] for entry in self.templar.get('extra_spells', [])]
        spell = next(spell for spell in class_spells(DBC_DIR, TEMPLAR_CLASS_ID, HEADER, extra_spells=extra_spells)
                     if set(SPIRITUAL_ASCENSION_RANKS_ABOVE_60) <= set(spell.ranks))
        generated = {}
        for opted in (False, True):
            class_file = {**self.templar, SKIP_RANKS_ABOVE_LEVEL_KEY: True} if opted else self.templar
            with tempfile.TemporaryDirectory() as temp, \
                    mock.patch('conformance.load_class_file', lambda class_id: class_file):
                manifest = json.loads(generate(TEMPLAR_CLASS_ID, Path(temp), spells=[spell.spell_id]).read_text())
            generated[opted] = {entry['rank_id'] for entry in manifest['scenarios'] if entry['kind'] == 'value'}
        self.assertEqual(generated[False], set(spell.ranks))
        self.assertEqual(generated[True], set(spell.ranks) - set(SPIRITUAL_ASCENSION_RANKS_ABOVE_60))


VOIDBORNE = 681104


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class BaseManaPowerCostTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.cultist = load_class_file(CULTIST_CLASS_ID)
        cls.dreadfall = ClassSpell(DREADFALL, 'Dreadfall', (DREADFALL,), DREADFALL, 0, False)
        cls.voidborne = ClassSpell(VOIDBORNE, 'Voidborne', (VOIDBORNE,), VOIDBORNE, 0, False)

    def test_base_mana_power_cost_judges_mana_percent_spells_only_when_opted_in(self):
        from values import BASE_HEALTH_KEY, BASE_MANA_POWER_COST_KEY
        without = {key: value for key, value in self.cultist.items()
                   if key not in (BASE_MANA_POWER_COST_KEY, BASE_HEALTH_KEY)}
        with_opt = {**without, BASE_MANA_POWER_COST_KEY: True}
        with_health = {**with_opt, BASE_HEALTH_KEY: {'value': 1418}}
        without_opt_with_health = {**without, BASE_HEALTH_KEY: {'value': 1418}}
        sc_plain, exp_plain, _ = value_scenario(without, self.dreadfall, DREADFALL)
        sc_opt, exp_opt, _ = value_scenario(with_opt, self.dreadfall, DREADFALL)
        pc_plain = next(item for item in exp_plain if item.check == 'power_cost')
        pc_opt = next(item for item in exp_opt if item.check == 'power_cost')
        self.assertTrue(pc_plain.rule.startswith(UNREADABLE))
        self.assertNotIn('server create mana/health', sc_plain['contract'])
        self.assertEqual(pc_opt.displayed, '181')
        self.assertEqual(pc_opt.rule, 'ManaCost 0 + 12% of base_mana 1512 divisor 1')
        self.assertIn('server create mana/health', sc_opt['contract'])
        self.assertIn('CalcPowerCost', sc_opt['contract'])
        sc_health_no_key, exp_health_no_key, _ = value_scenario(with_opt, self.voidborne, VOIDBORNE)
        pc_health_no_key = next(item for item in exp_health_no_key if item.check == 'power_cost')
        self.assertTrue(pc_health_no_key.rule.startswith(UNREADABLE))
        self.assertNotIn('server create mana/health', sc_health_no_key['contract'])
        _, exp_health_no_opt, _ = value_scenario(without_opt_with_health, self.voidborne, VOIDBORNE)
        pc_health_no_opt = next(item for item in exp_health_no_opt if item.check == 'power_cost')
        self.assertTrue(pc_health_no_opt.rule.startswith(UNREADABLE))
        sc_health, exp_health, _ = value_scenario(with_health, self.voidborne, VOIDBORNE)
        pc_health = next(item for item in exp_health if item.check == 'power_cost')
        self.assertEqual(pc_health.displayed, '141')
        self.assertEqual(pc_health.rule, 'ManaCost 0 + 10% of base_health 1418 divisor 1')
        self.assertIn('server create mana/health', sc_health['contract'])

    def test_zero_base_mana_and_base_energy_percent_power_cost(self):
        from hits import base_mana_steps
        from values import BASE_ENERGY_KEY, BASE_HEALTH_KEY, BASE_MANA_POWER_COST_KEY
        felsworn = {
            **load_class_file(14),
            BASE_MANA_POWER_COST_KEY: True,
            'base_mana': {'power': 0, 'value': 0},
            BASE_HEALTH_KEY: {'value': 1563},
            BASE_ENERGY_KEY: {'power': ENERGY, 'value': 100},
        }
        twisted = ClassSpell(532229, 'Twisted Sight', (532229,), 532229, 0, False)
        greater_manari = ClassSpell(523495, 'Greater Man\'ari Intuition', (523495,), 523495, 0, False)
        betray = ClassSpell(804220, 'Betray', (804220,), 804220, 0, False)
        blood = ClassSpell(802075, 'Blood of Mannoroth', (802075,), 802075, 0, False)
        _, exp_twisted, _ = value_scenario(felsworn, twisted, 532229)
        pc_twisted = next(item for item in exp_twisted if item.check == 'power_cost')
        self.assertEqual(pc_twisted.displayed, '0')
        self.assertEqual(pc_twisted.rule, 'ManaCost 0 + 4% of base_mana 0 divisor 1')
        self.assertEqual(base_mana_steps(felsworn, facts_of(Records(DataSet(DBC_DIR)), 532229)), [])
        sc_manari, exp_manari, _ = value_scenario(felsworn, greater_manari, 523495)
        run.validate(sc_manari)
        pc_manari = next(item for item in exp_manari if item.check == 'power_cost')
        self.assertEqual(pc_manari.displayed, '24')
        self.assertEqual(pc_manari.rule, 'ManaCost 0 + 24% of base_energy 100 divisor 1')
        self.assertIn({'action': 'set_power', 'actor': CASTER, 'power': ENERGY, 'value': 24}, sc_manari['steps'])
        self.assertIn('server create energy', sc_manari['contract'])
        sc_betray, exp_betray, _ = value_scenario(felsworn, betray, 804220)
        run.validate(sc_betray)
        pc_betray = next(item for item in exp_betray if item.check == 'power_cost')
        self.assertEqual(pc_betray.displayed, '15')
        self.assertEqual(pc_betray.rule, 'ManaCost 0 + 15% of base_energy 100 divisor 1')
        self.assertIn({'action': 'set_power', 'actor': CASTER, 'power': ENERGY, 'value': 15}, sc_betray['steps'])
        _, exp_blood, _ = value_scenario(felsworn, blood, 802075)
        pc_blood = next(item for item in exp_blood if item.check == 'power_cost')
        self.assertEqual(pc_blood.displayed, '312')
        self.assertEqual(pc_blood.rule, 'ManaCost 0 + 20% of base_health 1563 divisor 1')

    def test_invalid_base_mana_power_cost_config_is_refused(self):
        from values import (BASE_ENERGY_KEY, BASE_HEALTH_KEY, BASE_MANA_POWER_COST_KEY, base_energy_for_power_cost,
                            base_health_for_power_cost, base_mana_for_power_cost)
        for bad in (
                {BASE_MANA_POWER_COST_KEY: 1},
                {BASE_MANA_POWER_COST_KEY: True},
                {BASE_MANA_POWER_COST_KEY: True, 'base_mana': {'power': 1, 'value': 1512}},
                {BASE_MANA_POWER_COST_KEY: True, 'base_mana': {'power': 0, 'value': -1}},
                {BASE_MANA_POWER_COST_KEY: True, 'base_mana': {'power': 0, 'value': True}}):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                base_mana_for_power_cost(bad)
        self.assertEqual(base_mana_for_power_cost({BASE_MANA_POWER_COST_KEY: True,
                                                   'base_mana': {'power': 0, 'value': 0}}), 0)
        valid_mana = {BASE_MANA_POWER_COST_KEY: True, 'base_mana': {'power': 0, 'value': 1512}}
        for bad_health in (1418, {}, {'value': 0}, {'value': -5}, {'value': True}):
            with self.subTest(bad_health=bad_health), self.assertRaises(ValueError):
                base_health_for_power_cost({**valid_mana, BASE_HEALTH_KEY: bad_health})
        for bad_energy in (100, {}, {'power': 0, 'value': 100}, {'power': ENERGY, 'value': 0},
                           {'power': ENERGY, 'value': -5}, {'power': ENERGY, 'value': True}):
            with self.subTest(bad_energy=bad_energy), self.assertRaises(ValueError):
                base_energy_for_power_cost({**valid_mana, BASE_ENERGY_KEY: bad_energy})
            with self.subTest(bad_energy_alone=bad_energy), self.assertRaises(ValueError):
                base_energy_for_power_cost({BASE_ENERGY_KEY: bad_energy})

    def test_base_energy_alone_gates_a_percentage_energy_cost(self):
        from values import BASE_ENERGY_KEY, BASE_MANA_POWER_COST_KEY, base_energy_for_power_cost
        energy = {'power': ENERGY, 'value': 100}
        self.assertEqual(base_energy_for_power_cost({BASE_ENERGY_KEY: energy}), 100)
        self.assertEqual(base_energy_for_power_cost({BASE_MANA_POWER_COST_KEY: False, BASE_ENERGY_KEY: energy}), 100)
        self.assertIsNone(base_energy_for_power_cost({}))
        self.assertIsNone(base_energy_for_power_cost(None))
        barbarian = load_class_file(12)
        self.assertNotIn(BASE_MANA_POWER_COST_KEY, barbarian)
        berserker_aura = ClassSpell(560543, 'Berserker Aura', (560543,), 560543, 0, False)
        scenario, expectations, _ = value_scenario(barbarian, berserker_aura, 560543)
        run.validate(scenario)
        cost = next(item for item in expectations if item.check == 'power_cost')
        self.assertEqual(cost.displayed, '50')
        self.assertEqual(cost.rule, 'ManaCost 0 + 50% of base_energy 100 divisor 1')
        self.assertIn({'action': 'set_power', 'actor': CASTER, 'power': ENERGY, 'value': 50}, scenario['steps'])


class CastAuraStacksTest(unittest.TestCase):
    def test_cast_aura_steps_supports_plain_ids_and_spell_stack_pairs(self):
        from values import cast_aura_steps
        class_file = {'cast_auras': [{'spell': 572846, 'auras': [[500706, 70], 680603]}]}
        self.assertEqual(cast_aura_steps(class_file, 572846), [
            {'action': 'set_aura', 'actor': CASTER, 'spell': 500706, 'stacks': 70},
            {'action': 'set_aura', 'actor': CASTER, 'spell': 680603, 'stacks': 1},
        ])
        self.assertEqual(cast_aura_steps(class_file, 999999), [])

    def test_invalid_cast_aura_entries_are_refused(self):
        from values import cast_aura_steps
        for bad in (0, True, [500706], [500706, 0], [500706, True], [True, 5], [500706, 70, 1], '500706'):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                cast_aura_steps({'cast_auras': [{'spell': 572846, 'auras': [bad]}]}, 572846)


class ValueReagentsTest(unittest.TestCase):
    def test_value_reagent_entry_parses_items_and_destination(self):
        from values import VALUE_REAGENTS_KEY, value_reagent_entry
        class_file = {VALUE_REAGENTS_KEY: [{'spell': 804777, 'items': [[1210, 1]], 'destination_unit': CASTER}]}
        self.assertEqual(value_reagent_entry(class_file, 804777), (((1210, 1),), CASTER))
        self.assertEqual(value_reagent_entry(class_file, 999999), ((), None))

    def test_invalid_value_reagent_entries_are_refused(self):
        from values import VALUE_REAGENTS_KEY, value_reagent_entry
        bad_entries = (
            [{'spell': 804777}],
            [{'spell': 804777, 'items': [[1210, 0]]}],
            [{'spell': 804777, 'items': [[True, 1]]}],
            [{'spell': 804777, 'items': [[1210, 1]], 'destination_unit': 'ally'}],
            [{'spell': 804777, 'items': [[1210, 1]], 'extra': 1}],
            [{'spell': 804777, 'items': [[1210, 1]]}, {'spell': 804777, 'items': [[1210, 1]]}],
        )
        for entries in bad_entries:
            with self.subTest(entries=entries), self.assertRaises(ValueError):
                value_reagent_entry({VALUE_REAGENTS_KEY: entries}, 804777)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_value_reagents_adds_items_and_destination_only_when_opted_in(self):
        from values import VALUE_REAGENTS_KEY
        cultist = load_class_file(CULTIST_CLASS_ID)
        ritual = ClassSpell(804777, 'Eldritch Ritual', (804777,), 804777, 0, False)
        without = {key: value for key, value in cultist.items() if key != VALUE_REAGENTS_KEY}
        with_opt = {**without, VALUE_REAGENTS_KEY: [{'spell': 804777, 'items': [[1210, 1]], 'destination_unit': CASTER}]}
        sc_plain, _, _ = value_scenario(without, ritual, 804777)
        sc_opt, _, _ = value_scenario(with_opt, ritual, 804777)
        cast_plain = next(step for step in sc_plain['steps'] if step.get('action') == 'cast')
        cast_opt = next(step for step in sc_opt['steps'] if step.get('action') == 'cast')
        self.assertNotIn('destination_unit', cast_plain)
        self.assertEqual(cast_opt['destination_unit'], CASTER)
        self.assertIn({'action': 'add_item', 'actor': CASTER, 'item': 1210, 'count': 1}, sc_opt['steps'])
        self.assertNotIn({'action': 'add_item', 'actor': CASTER, 'item': 1210, 'count': 1}, sc_plain['steps'])

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_destination_dummy_routes_persistent_area_aura_to_dummy_and_waits_for_missile(self):
        from values import MISSILE_WAIT_LABEL, VALUE_REAGENTS_KEY
        witch_hunter = load_class_file(15)
        caltrops = ClassSpell(503679, 'Caltrops', (503679,), 503679, 14, False)
        with_opt = {**witch_hunter, VALUE_REAGENTS_KEY: [{'spell': 503679, 'destination_unit': TARGET}]}
        scenario, expectations, _ = value_scenario(with_opt, caltrops, 503679)
        self.assertEqual([creature['id'] for creature in scenario['creatures']], [TARGET])
        cast = next(step for step in scenario['steps'] if step.get('action') == 'cast' and step.get('spell') == 503679)
        self.assertEqual(cast['destination_unit'], TARGET)
        self.assertTrue(any(step.get('label') == MISSILE_WAIT_LABEL for step in scenario['steps']))
        aura_steps = [step for step in scenario['steps']
                      if step.get('metric') in ('aura', 'aura_duration_ms') and step.get('spell') == 503679]
        self.assertEqual(len(aura_steps), 2)
        self.assertTrue(all(step['actor'] == TARGET for step in aura_steps))
        dur_exp = next(exp for exp in expectations if exp.check == 'aura_duration_ms')
        self.assertEqual(dur_exp.rule, 'read duration_ms')

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_value_reagents_target_auras_sets_buff_on_dummy_before_cast(self):
        from values import VALUE_REAGENTS_KEY
        witch_hunter = load_class_file(15)
        purge_evil = ClassSpell(572306, 'Purge Evil', (572306,), 572306, 40, False)
        loc = {'map': 0, 'x': -9617.06, 'y': -288.949, 'z': 57.3053, 'o': 0}
        with_opt = {**witch_hunter, VALUE_REAGENTS_KEY: [{'spell': 572306, 'target_auras': [[8599, 1]], 'location': loc}]}
        scenario, _, _ = value_scenario(with_opt, purge_evil, 572306)
        aura_step = {'action': 'set_aura', 'actor': CASTER, 'target': TARGET, 'spell': 8599, 'stacks': 1}
        cast_index = next(i for i, step in enumerate(scenario['steps']) if step.get('action') == 'cast')
        self.assertIn(aura_step, scenario['steps'][:cast_index])
        self.assertEqual(scenario['location'], loc)

        dark_tonic = ClassSpell(680491, 'Dark Tonic', (680491,), 680491, 10, False)
        non_hostile = {**witch_hunter, VALUE_REAGENTS_KEY: [{'spell': 680491, 'target_auras': [[8599, 1]]}]}
        nh_scenario, _, _ = value_scenario(non_hostile, dark_tonic, 680491)
        self.assertEqual([creature['id'] for creature in nh_scenario['creatures']], [TARGET])
        self.assertIn(aura_step, nh_scenario['steps'])

        passive = ClassSpell(562225, 'Night Hunter', (562225,), 562225, 1, True)
        with self.assertRaises(ValueError):
            value_scenario({**witch_hunter, VALUE_REAGENTS_KEY: [{'spell': 562225, 'target_auras': [[8599, 1]]}]},
                           passive, 562225)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_permanent_own_duration_reads_spell_duration_ms_even_with_cast_time(self):
        witch_hunter = load_class_file(15)
        infiltrate = ClassSpell(802281, 'Infiltrate', (802281,), 802281, 22, False)
        scenario, expectations, _ = value_scenario(witch_hunter, infiltrate, 802281)
        dur_exp = next(exp for exp in expectations if exp.check == 'spell_duration')
        self.assertEqual(dur_exp.displayed, '$d')
        self.assertEqual(dur_exp.rule, 'read permanent duration')
        self.assertTrue(any(step.get('metric') == 'spell_duration_ms' and step.get('spell') == 802281
                            for step in scenario['steps']))
        self.assertFalse(any(exp.rule.startswith(UNREADABLE) and '$d' in exp.rule for exp in expectations))

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_value_reagents_target_entry_and_distance_override_dummy(self):
        from values import VALUE_REAGENTS_KEY, value_reagent_entry
        witch_hunter = load_class_file(15)
        infiltrate = ClassSpell(802281, 'Infiltrate', (802281,), 802281, 22, False)
        holy_water = ClassSpell(802826, 'Holy Water Tonic', (802826,), 802826, 20, False)
        with_opt = {
            **witch_hunter,
            VALUE_REAGENTS_KEY: [
                {'spell': 802281, 'target_entry': 11200, 'distance': 15},
                {'spell': 802826, 'target_entry': 11200},
            ],
        }
        sc_inf, _, _ = value_scenario(with_opt, infiltrate, 802281)
        self.assertEqual((sc_inf['creatures'][0]['entry'], sc_inf['creatures'][0]['distance']), (11200, 15.0))
        sc_hw, _, _ = value_scenario(with_opt, holy_water, 802826)
        self.assertEqual((sc_hw['creatures'][0]['entry'], sc_hw['creatures'][0]['distance']), (11200, 3))
        for bad in ({'spell': 802281, 'target_entry': 0}, {'spell': 802281, 'distance': 0},
                    {'spell': 802281, 'distance': 150}, {'spell': 802281, 'target_entry': True}):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                value_reagent_entry({VALUE_REAGENTS_KEY: [bad]}, 802281)


class AreaAuraSettleTest(unittest.TestCase):
    def test_settle_ms_is_a_bounded_whole_number(self):
        from values import MAX_VALUE_SETTLE_MS, VALUE_REAGENTS_KEY, value_reagent_entry, value_settle_ms
        for good in (0, 1000, MAX_VALUE_SETTLE_MS):
            entries = {VALUE_REAGENTS_KEY: [{'spell': 705413, 'destination_unit': TARGET, 'settle_ms': good}]}
            with self.subTest(good=good):
                self.assertEqual(value_reagent_entry(entries, 705413), ((), TARGET))
                self.assertEqual(value_settle_ms(entries, 705413), good)
        self.assertEqual(value_reagent_entry({VALUE_REAGENTS_KEY: [{'spell': 705413, 'settle_ms': 1000}]}, 705413),
                         ((), None))
        self.assertEqual(value_settle_ms({VALUE_REAGENTS_KEY: [{'spell': 705413, 'destination_unit': TARGET}]},
                                         705413), 0)
        self.assertEqual(value_settle_ms({}, 705413), 0)
        for bad in (-1, MAX_VALUE_SETTLE_MS + 1, True, 1000.0, '1000', None):
            entries = {VALUE_REAGENTS_KEY: [{'spell': 705413, 'destination_unit': TARGET, 'settle_ms': bad}]}
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                value_reagent_entry(entries, 705413)
        with self.assertRaises(ValueError):
            value_reagent_entry({VALUE_REAGENTS_KEY: [{'spell': 705413, 'settle_ms': 0}]}, 705413)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_settle_waits_after_a_speed_zero_ground_aura_cast_before_the_reads(self):
        from values import AREA_AURA_SETTLE_LABEL, MISSILE_WAIT_LABEL, VALUE_REAGENTS_KEY
        reaper = load_class_file(30)
        grounds = ClassSpell(705413, 'Harvesting Grounds', (705413,), 705413, 1, False)
        plain = {**reaper, VALUE_REAGENTS_KEY: [{'spell': 705413, 'destination_unit': TARGET}]}
        zero = {**reaper, VALUE_REAGENTS_KEY: [{'spell': 705413, 'destination_unit': TARGET, 'settle_ms': 0}]}
        settled = {**reaper, VALUE_REAGENTS_KEY: [{'spell': 705413, 'destination_unit': TARGET, 'settle_ms': 1000}]}
        plain_scenario, plain_expectations, _ = value_scenario(plain, grounds, 705413)
        zero_scenario, zero_expectations, _ = value_scenario(zero, grounds, 705413)
        self.assertEqual(json.dumps(plain_scenario, sort_keys=True), json.dumps(zero_scenario, sort_keys=True))
        self.assertEqual(plain_expectations, zero_expectations)
        self.assertFalse(any(step.get('label') == AREA_AURA_SETTLE_LABEL for step in plain_scenario['steps']))
        scenario, expectations, _ = value_scenario(settled, grounds, 705413)
        self.assertEqual(expectations, plain_expectations)
        steps = scenario['steps']
        cast = next(index for index, step in enumerate(steps) if step.get('action') == 'cast')
        self.assertEqual(steps[cast]['destination_unit'], TARGET)
        self.assertFalse(any(step.get('label') == MISSILE_WAIT_LABEL for step in steps))
        self.assertEqual(steps[cast + 1], {'action': 'wait', 'label': AREA_AURA_SETTLE_LABEL, 'ms': 1000})
        self.assertEqual(steps[cast + 2]['label'], '705413 cast_failure')
        self.assertEqual(steps[:cast + 1] + steps[cast + 2:], plain_scenario['steps'])
        aura_reads = [step for step in steps[cast + 1:] if step.get('metric', '').startswith('aura')]
        self.assertTrue(aura_reads)
        self.assertTrue(all(step['actor'] == TARGET for step in aura_reads))
        self.assertEqual([creature['id'] for creature in scenario['creatures']], [TARGET])

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_settle_is_refused_without_a_speed_zero_ground_aura_cast(self):
        from values import VALUE_REAGENTS_KEY
        witch_hunter = load_class_file(15)
        caltrops = ClassSpell(503679, 'Caltrops', (503679,), 503679, 14, False)
        with self.assertRaises(ValueError):
            value_scenario({**witch_hunter, VALUE_REAGENTS_KEY: [
                {'spell': 503679, 'destination_unit': TARGET, 'settle_ms': 1000}]}, caltrops, 503679)
        dark_tonic = ClassSpell(680491, 'Dark Tonic', (680491,), 680491, 10, False)
        with self.assertRaises(ValueError):
            value_scenario({**witch_hunter, VALUE_REAGENTS_KEY: [{'spell': 680491, 'settle_ms': 1000}]},
                           dark_tonic, 680491)
        passive = ClassSpell(562225, 'Night Hunter', (562225,), 562225, 1, True)
        with self.assertRaises(ValueError):
            value_scenario({**witch_hunter, VALUE_REAGENTS_KEY: [{'spell': 562225, 'settle_ms': 1000}]},
                           passive, 562225)


class MissileWaitAtDummyTest(unittest.TestCase):
    def test_non_boolean_missile_wait_at_dummy_is_refused(self):
        from values import MISSILE_WAIT_AT_DUMMY_KEY, missile_wait_at_dummy
        for bad in (1, 'true', None, []):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                missile_wait_at_dummy({MISSILE_WAIT_AT_DUMMY_KEY: bad})
        self.assertFalse(missile_wait_at_dummy(None))
        self.assertFalse(missile_wait_at_dummy({}))
        self.assertTrue(missile_wait_at_dummy({MISSILE_WAIT_AT_DUMMY_KEY: True}))

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_cripple_waits_for_missile_at_dummy_only_when_opted_in(self):
        from values import MISSILE_WAIT_AT_DUMMY_KEY, MISSILE_WAIT_LABEL
        felsworn = load_class_file(14)
        cripple = ClassSpell(704371, 'Cripple', (704371,), 704371, 0, False)
        without = {key: value for key, value in felsworn.items() if key != MISSILE_WAIT_AT_DUMMY_KEY}
        with_opt = {**without, MISSILE_WAIT_AT_DUMMY_KEY: True}
        sc_plain, _, _ = value_scenario(without, cripple, 704371)
        sc_opt, _, _ = value_scenario(with_opt, cripple, 704371)
        self.assertFalse(any(step.get('label') == MISSILE_WAIT_LABEL for step in sc_plain['steps']))
        wait = next(step for step in sc_opt['steps'] if step.get('label') == MISSILE_WAIT_LABEL)
        self.assertEqual(wait['ms'], 600)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class PerTickCountProductTest(unittest.TestCase):
    LABEL = '504634 effect_value 707058e0 #1'
    PRODUCT = {'spell': 707058, 'effect': 0, 'ticks_spell': 560336, 'ticks_effect': 0, 'reason': 'x'}

    def built(self, products):
        from values import PER_TICK_COUNT_PRODUCTS
        stormbringer = {key: value for key, value in load_class_file(16).items() if key != PER_TICK_COUNT_PRODUCTS}
        if products is not None:
            stormbringer[PER_TICK_COUNT_PRODUCTS] = products
        shock = ClassSpell(504634, 'Shock', (504634,), 504634, 0, False)
        return value_scenario(stormbringer, shock, 504634)

    def test_a_listed_product_is_read_once_and_judged_per_tick_of_the_named_spell(self):
        scenario, expectations, _ = self.built([self.PRODUCT])
        run.validate(scenario)
        item, = [item for item in expectations if item.label == self.LABEL]
        self.assertEqual(item.model, {'effect_spell': 707058, 'effect': 0, 'ticks': 2})
        self.assertTrue(item.rule.startswith('read percent per tick: the points of spell 707058 effect 0 times the 2 '
                                             'ticks of spell 560336 effect 0'))
        step, = [step for step in scenario['steps'] if step.get('label') == self.LABEL]
        self.assertEqual((step['metric'], step['spell'], step['effect']), ('spell_effect_value', 707058, 0))

    def test_without_the_key_the_token_keeps_its_undivided_expectation(self):
        scenario, expectations, _ = self.built(None)
        item, = [item for item in expectations if item.label == self.LABEL]
        self.assertEqual(item.model, {'effect_spell': 707058, 'effect': 0})
        self.assertEqual(item.rule, 'read percent')
        listed, _, _ = self.built([self.PRODUCT])
        self.assertEqual(scenario['steps'], listed['steps'])

    def test_a_product_the_token_does_not_name_or_a_duplicate_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'is no product of its points'):
            self.built([{**self.PRODUCT, 'ticks_spell': 504634}])
        with self.assertRaisesRegex(ValueError, 'is no product of its points'):
            self.built([{**self.PRODUCT, 'ticks_effect': 1}])
        with self.assertRaisesRegex(ValueError, 'twice'):
            self.built([self.PRODUCT, self.PRODUCT])


class ValueReagentCastTimeTest(unittest.TestCase):
    def test_cast_time_ms_validation_and_lookup(self):
        from values import (
            MAX_VALUE_CAST_TIME_MS,
            VALUE_CAST_TIME_KEY,
            VALUE_REAGENTS_KEY,
            value_cast_time_ms,
            value_reagent_entry,
        )
        for good in (1, 1503, MAX_VALUE_CAST_TIME_MS):
            entries = {VALUE_REAGENTS_KEY: [{'spell': 524870, VALUE_CAST_TIME_KEY: good}]}
            with self.subTest(good=good):
                self.assertEqual(value_reagent_entry(entries, 524870), ((), None))
                self.assertEqual(value_cast_time_ms(entries, 524870), good)
        self.assertIsNone(value_cast_time_ms({VALUE_REAGENTS_KEY: [{'spell': 524870, 'distance': 10}]}, 524870))
        self.assertIsNone(value_cast_time_ms({}, 524870))
        for bad in (0, -1, MAX_VALUE_CAST_TIME_MS + 1, True, 1503.0, '1503', None):
            entries = {VALUE_REAGENTS_KEY: [{'spell': 524870, VALUE_CAST_TIME_KEY: bad}]}
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                value_reagent_entry(entries, 524870)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_cast_time_ms_overrides_cast_wait_only_when_opted_in_with_cast_time(self):
        from values import CAST_MARGIN_MS, CAST_WAIT_LABEL, VALUE_CAST_TIME_KEY, VALUE_REAGENTS_KEY
        ranger = load_class_file(21)
        incendiary = ClassSpell(524870, 'Incendiary Shot', (524870,), 524870, 0, False)
        without = {key: value for key, value in ranger.items() if key != VALUE_REAGENTS_KEY}
        with_opt = {**without, VALUE_REAGENTS_KEY: [{'spell': 524870, VALUE_CAST_TIME_KEY: 1503}]}
        plain_sc, plain_exp, _ = value_scenario(without, incendiary, 524870)
        opt_sc, opt_exp, _ = value_scenario(with_opt, incendiary, 524870)
        self.assertEqual(opt_exp, plain_exp)
        plain_wait = next(step for step in plain_sc['steps'] if step.get('label') == CAST_WAIT_LABEL)
        opt_wait = next(step for step in opt_sc['steps'] if step.get('label') == CAST_WAIT_LABEL)
        self.assertGreater(plain_wait['ms'], opt_wait['ms'])
        self.assertEqual(opt_wait['ms'], 1503 + CAST_MARGIN_MS)

        toxic_dart = ClassSpell(807330, 'Toxic Dart', (807330,), 807330, 0, False)
        with self.assertRaises(ValueError):
            value_scenario({**without, VALUE_REAGENTS_KEY: [{'spell': 807330, VALUE_CAST_TIME_KEY: 1000}]},
                           toxic_dart, 807330)
        passive = ClassSpell(705072, 'Razorquills', (705072,), 705072, 0, True)
        with self.assertRaises(ValueError):
            value_scenario({**without, VALUE_REAGENTS_KEY: [{'spell': 705072, VALUE_CAST_TIME_KEY: 1000}]},
                           passive, 705072)


if __name__ == '__main__':
    unittest.main()
