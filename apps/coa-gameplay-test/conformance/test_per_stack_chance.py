from dataclasses import replace
import unittest
from unittest import mock

from compare import compare
from procs import (CHANCE_REDUCTION, PER_STACK_CHANCE, PERCENT_OF_BASE, PROC_CHECK, entry_proc_label, proc_measurements,
                   proc_plan, proc_scenario)
from profile import DBC_DIR, load_class_file
from test_compare import FakeTooltips, Workspace, assert_step, constant_reader
from tooltip import Displayed

KNIGHT_CLASS_ID = 17
BRIMSTONE_SPLINTERS = 805703
SEEKING_FLAME = 560668
DEMONFIRE = 500906
PER_STACK_TOKEN = '$707630s2'
ADDED = {'token': PER_STACK_TOKEN, 'aura': DEMONFIRE, 'added': 2,
         'source': 'Seeking Flame 805671 Effect[1] triggers 524955, whose Effect[0] adds 2 stacks of 500906'}
TRIALS = 20000
KEY = 'conformance-knight-of-xoroth-proc-805703-held-0-part-1'


def splinters_entry(held: int = 0, **changes) -> dict:
    entry = {
        'aura': BRIMSTONE_SPLINTERS, 'name': 'Brimstone Splinters (Seeking Flame: additional Demonfire)',
        'tooltip': 'seeded', 'chance_token': '$h', 'band': True, 'baseline': True,
        'trigger': {'action': 'cast', 'spell': SEEKING_FLAME}, 'trigger_text': 'when it deals damage',
        'event_metric': 'aura_stacks', 'stack_aura': DEMONFIRE, 'stack_set': held, 'stack_per_cast': 2,
        'events_per_proc': 1, 'proc_spell': DEMONFIRE, 'proc_spell_source': 'seeded',
        'attempt_auras': [{'spell': DEMONFIRE, 'stacks': held, 'source': 'seeded'}], 'handler': 'seeded',
        'spell_proc': {}, 'internal_cooldown_ms': 0, PER_STACK_CHANCE: ADDED, **changes}
    return {key: value for key, value in entry.items() if value is not None}


def counted_entry(held: int = 0, **changes) -> dict:
    return splinters_entry(held, event_metric='spell_cast_count', stack_aura=None, stack_set=None, stack_per_cast=None,
                           proc_spell=BRIMSTONE_SPLINTERS, baseline=None, **changes)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class PerStackChancePlanTest(unittest.TestCase):
    def setUp(self):
        self.knight = load_class_file(KNIGHT_CLASS_ID)

    def test_none_held_and_two_added_derive_forty(self):
        self.assertEqual(proc_plan(self.knight, splinters_entry(0)).chance_pct, 40.0)
        _, [expectation] = proc_scenario(self.knight, splinters_entry(0))
        self.assertEqual(expectation.model[PER_STACK_CHANCE],
                         {'tooltip': BRIMSTONE_SPLINTERS, 'token': PER_STACK_TOKEN, 'stacks': 2})
        self.assertIn('plus $707630s2 for each 500906 stack', expectation.rule)

    def test_two_held_and_two_added_derive_fifty(self):
        self.assertEqual(proc_plan(self.knight, splinters_entry(2)).chance_pct, 50.0)

    def test_the_stacks_are_capped_at_the_aura_maximum(self):
        self.assertEqual(proc_plan(self.knight, counted_entry(5)).chance_pct, 60.0)

    def test_without_the_key_the_chance_is_the_tooltip_chance(self):
        self.assertEqual(proc_plan(self.knight, splinters_entry(2, **{PER_STACK_CHANCE: None})).chance_pct, 30.0)

    def test_entries_at_two_held_counts_get_their_own_labels(self):
        none, two = splinters_entry(0), splinters_entry(2)
        both = {**self.knight, 'procs': [none, two]}
        self.assertNotEqual(entry_proc_label(both, none), entry_proc_label(both, two))
        self.assertTrue(entry_proc_label(both, two).endswith('held 2'))

    def test_the_key_is_refused_without_a_source_a_held_fixture_or_a_shown_token(self):
        for changes in ({PER_STACK_CHANCE: {**ADDED, 'source': ' '}}, {PER_STACK_CHANCE: {**ADDED, 'added': -1}},
                        {PER_STACK_CHANCE: {**ADDED, 'added': True}}, {PER_STACK_CHANCE: [PER_STACK_TOKEN]},
                        {'attempt_auras': [{'spell': 804703, 'stacks': 1, 'source': 'seeded'}]},
                        {'attempt_auras': None}, {PER_STACK_CHANCE: {**ADDED, 'token': '$707630s9'}}):
            with self.subTest(changes=changes), self.assertRaisesRegex(ValueError, PER_STACK_CHANCE):
                proc_plan(self.knight, counted_entry(**changes))
        with self.assertRaises(ValueError):
            proc_plan(self.knight, counted_entry(**{CHANCE_REDUCTION: True}))


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class PerStackChanceJudgeTest(unittest.TestCase):
    def setUp(self):
        self.workspace = Workspace()

    def tearDown(self):
        self.workspace.close()

    def judged(self, events: int, per_stack: float = 5.0):
        _, [expectation] = proc_scenario(load_class_file(KNIGHT_CLASS_ID), counted_entry())
        expectation = replace(expectation, model={**expectation.model, 'parts': 1})
        labels = proc_measurements(BRIMSTONE_SPLINTERS)
        steps = [assert_step(labels['trials'], str(TRIALS)), assert_step(labels['attempts'], str(TRIALS)),
                 assert_step(labels['events'], str(events)), assert_step(labels['aura'], '1')]
        self.workspace.scenario(KEY, 'proc', [expectation], steps=steps, spell=BRIMSTONE_SPLINTERS,
                                rank=BRIMSTONE_SPLINTERS)
        manifest, results = self.workspace.manifest()
        verdicts = [verdict for verdict in compare(manifest, results, tooltips=constant_reader(
            Displayed('$h', 30.0, None, 'chance_pct'), Displayed(PER_STACK_TOKEN, per_stack, None, 'percent')))
            if verdict.check == PROC_CHECK]
        self.assertEqual(len(verdicts), 1)
        return verdicts[0]

    def test_a_rate_at_the_derived_chance_is_ok(self):
        verdict = self.judged(8000)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        self.assertAlmostEqual(verdict.expected, 0.40)

    def test_mutant_server_that_ignores_the_stacks_alerts(self):
        self.assertEqual(self.judged(6000).status, 'alert')

    def test_a_changed_per_stack_value_is_not_judged_against_the_generated_chance(self):
        verdict = self.judged(8000, per_stack=10.0)
        self.assertNotEqual(verdict.status, 'ok')
        self.assertIn('generated as 40%', verdict.explanation)


STORMBRINGER_CLASS_ID = 16
ELECTROCUTIONER = 92096
LIGHTNING_ROD = 300609
STATIC = 803102
SHOCK = 504634
PERCENT_ADDED = {'mode': PERCENT_OF_BASE, 'aura': STATIC, 'effect': 1, 'added': 0,
                 'source': 'seeded: Shock rolls before it adds Static'}
PERCENT_KEY = 'conformance-stormbringer-proc-92096-held-50-part-1'
CHANCE_TOKENS = {ELECTROCUTIONER: '$92096h', LIGHTNING_ROD: '$h'}


def static_entry(held: int = 50, aura: int = ELECTROCUTIONER, **changes) -> dict:
    entry = {
        'aura': aura, 'name': 'Electrocutioner (chance with Static)', 'tooltip': 'seeded',
        'chance_token': CHANCE_TOKENS[aura], 'band': True, 'trigger': {'action': 'cast', 'spell': SHOCK},
        'trigger_text': 'Dealing spell damage', 'event_metric': 'spell_cast_count', 'proc_spell': 804592,
        'events_per_proc': 1, 'base_mana_per_attempt': True, 'proc_spell_source': 'seeded', 'handler': 'seeded',
        'spell_proc': {}, 'internal_cooldown_ms': 0,
        'attempt_auras': [{'spell': STATIC, 'stacks': held, 'source': 'seeded'}],
        PER_STACK_CHANCE: PERCENT_ADDED, **changes}
    return {key: value for key, value in entry.items() if value is not None}


class StaticFamilyless:
    def __init__(self, records):
        self.records = records

    def field(self, table, identity, name):
        if (table, identity, name) == ('Spell', ELECTROCUTIONER, 'SpellFamilyFlags[2]'):
            return 0
        return self.records.field(table, identity, name)

    def __getattr__(self, name):
        return getattr(self.records, name)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class PercentOfBasePlanTest(unittest.TestCase):
    def setUp(self):
        self.stormbringer = load_class_file(STORMBRINGER_CLASS_ID)

    def test_the_chance_is_the_base_times_one_plus_five_percent_per_static(self):
        self.assertAlmostEqual(proc_plan(self.stormbringer, static_entry(50)).chance_pct, 17.5)
        self.assertAlmostEqual(proc_plan(self.stormbringer, static_entry(100)).chance_pct, 30.0)
        self.assertAlmostEqual(proc_plan(self.stormbringer, static_entry(100, LIGHTNING_ROD)).chance_pct, 90.0)
        self.assertAlmostEqual(proc_plan(self.stormbringer, static_entry(0)).chance_pct, 5.0)
        _, [expectation] = proc_scenario(self.stormbringer, static_entry(50))
        self.assertEqual(expectation.model[PER_STACK_CHANCE],
                         {'mode': PERCENT_OF_BASE, 'aura': STATIC, 'effect': 1, 'stacks': 50})
        self.assertIn('times (1 + 5% for each 803102 stack', expectation.rule)

    def test_the_points_mode_and_no_key_keep_their_chance(self):
        self.assertEqual(proc_plan(self.stormbringer, static_entry(50, **{PER_STACK_CHANCE: None})).chance_pct, 5.0)
        self.assertEqual(proc_plan(load_class_file(KNIGHT_CLASS_ID), splinters_entry(2)).chance_pct, 50.0)

    def test_the_mode_is_refused_on_another_effect_family_or_shape(self):
        for changes in ({'effect': 0}, {'effect': 2}, {'effect': 3}, {'mode': 'points'}, {'token': '$h'},
                        {'source': ''}):
            with self.subTest(changes=changes), self.assertRaisesRegex(ValueError, PER_STACK_CHANCE):
                proc_plan(self.stormbringer, static_entry(50, **{PER_STACK_CHANCE: {**PERCENT_ADDED, **changes}}))
        from hits import records_of
        familyless = StaticFamilyless(records_of(self.stormbringer))
        with mock.patch('procs.records_of', return_value=familyless), \
                self.assertRaisesRegex(ValueError, 'does not modify 92096'):
            proc_plan(self.stormbringer, static_entry(50))


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class PercentOfBaseJudgeTest(unittest.TestCase):
    def setUp(self):
        self.workspace = Workspace()

    def tearDown(self):
        self.workspace.close()

    def judged(self, events: int, static_points: tuple[int, int] = (4, 1)):
        _, [expectation] = proc_scenario(load_class_file(STORMBRINGER_CLASS_ID), static_entry(50))
        expectation = replace(expectation, model={**expectation.model, 'parts': 1})
        labels = proc_measurements(ELECTROCUTIONER)
        steps = [assert_step(labels['trials'], str(TRIALS)), assert_step(labels['attempts'], str(TRIALS)),
                 assert_step(labels['events'], str(events)), assert_step(labels['aura'], '1')]
        self.workspace.scenario(PERCENT_KEY, 'proc', [expectation], steps=steps, spell=ELECTROCUTIONER,
                                rank=ELECTROCUTIONER)
        manifest, results = self.workspace.manifest()
        reader = FakeTooltips([Displayed('$92096h', 5.0, None, 'chance_pct')], {(STATIC, 1): static_points},
                              {(STATIC, 'EffectApplyAuraName[1]'): 108, (STATIC, 'EffectMiscValue[1]'): 18})
        verdicts = [verdict for verdict in compare(manifest, results, tooltips=reader) if verdict.check == PROC_CHECK]
        self.assertEqual(len(verdicts), 1)
        return verdicts[0]

    def test_a_rate_at_the_static_scaled_chance_is_ok(self):
        verdict = self.judged(3500)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        self.assertAlmostEqual(verdict.expected, 0.175)

    def test_mutant_server_that_adds_one_point_per_five_static_alerts(self):
        self.assertEqual(self.judged(3000).status, 'alert')

    def test_a_changed_static_record_is_not_judged_against_the_generated_chance(self):
        verdict = self.judged(3500, static_points=(9, 1))
        self.assertNotEqual(verdict.status, 'ok')
        self.assertIn('generated as 17.5%', verdict.explanation)


if __name__ == '__main__':
    unittest.main()
