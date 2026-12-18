import ast
from dataclasses import replace
import json
from pathlib import Path
import re
import shutil
import tempfile
from types import SimpleNamespace
import unittest
from unittest import mock

from behaviours import (BEHAVIOUR_ABSORB_PIERCE_RATIO, BEHAVIOUR_AGGRO_REDIRECT, BEHAVIOUR_CAST_APPLIES_AURA,
                        BEHAVIOUR_CAST_COMBAT, BEHAVIOUR_CAST_CONDITION, BEHAVIOUR_CAST_GATE,
                        BEHAVIOUR_CHARGE_RECHARGE, BEHAVIOUR_FIXED_COUNT, BEHAVIOUR_HEAL_BLOCK, BEHAVIOUR_IMMUNITY,
                        BEHAVIOUR_INTERNAL_COOLDOWN, BEHAVIOUR_METRIC_DELTA, BEHAVIOUR_METRIC_RATIO_DELTA,
                        BEHAVIOUR_MOUNT_GRANT, BEHAVIOUR_PARTY_STAT_RATIO, BEHAVIOUR_THREAT_SLOPE, CONDITION_CONTRAST,
                        LEARNED_CONTRAST, OWN_CAST_CONTRAST)
from compare import DATA_ONLY, NOT_MEASURED, Verdict, evaluate, judge_behaviour, observed, read_verdicts, write_verdicts
from conformance import DIFF_EXIT, main
from coverage import (BEHAVIOUR, BY_METRIC, CONSUMED, CONTRAST_PROOF, COVERAGE_FILE, DATA, EFFECTIVENESS_OF, EVENT, EVIDENCE, K3,
                      PARTNERED_CONTRASTS, conditional_text,
                      METRIC_EVIDENCE, NOT_CONSUMED, READBACK, STATE, STATE_PROMISES, UNPROVEN, Consumption,
                      KIND_ROW_OVERRIDES, EvidenceError, acting, kind_row_overrides,
                      clause_coverage, clause_coverage_lines, coverage, TOOL_GAP, TOOL_GAP_ACCEPTED, TOOL_GAP_PENDING,
                      NO_BEHAVIOUR_ROUTE, NO_ROUTE_NOT_DATA, NO_ROUTE_PENDING, NO_ROUTE_TERMINAL,
                      fragment_entries, load_clauses, metric_evidence, read_fragment, require_claims,
                      require_text_sources, states_value, write_coverage, write_fragment)
from expiry import BEHAVIOUR_EXPIRY
from profile import (CLASSES_DIR, DBC_DIR, DbcSetMismatch, class_file_paths, ledger_consumption_path, load_class_file,
                     server_dbc_dir, spell_dbc_sha256)
from hits import NEVER_CAST, NO_HIT_EFFECT, UNMODELLED
from passives import PASSIVE_DELTA, POWER_NAMES, RATING_NAMES
from procs import PROC_CHECK
from streamed import streamed_texts
from triggers import TRIGGER_CHECK
from values import GAP_CLOSER_DISTANCE, Expectation
import coverage as coverage_module

CLASS = {'class_id': 19, 'class_name': 'Templar', 'level': 60}
CLASS_AURA = 887007
ARGENT_BLADE = 807268
SACRED_SWING = 572769
SERENDIPITY = 300929
FERVENT_CASTIGATION = 707606


def verdict(label, status, spell, scenario, check, explanation=''):
    measured = None if status in ('unmodelled', 'unreadable') else 1.0
    return Verdict(label, status, measured, measured, measured, measured, explanation, scenario, spell, spell, check,
                   build=BUILD)


def value(spell, status='ok', check='effect_value'):
    return verdict(f'{spell} {check} #0', status, spell, f'conformance-templar-value-{spell}', check)


def known_aura(rank):
    return verdict(f'known_aura {CLASS_AURA}', 'ok', CLASS_AURA, f'conformance-templar-value-{rank}', 'known_aura')


def placeholder(spell):
    return verdict(f'{spell} hit_mean', 'unmodelled', spell, f'conformance-templar-hit-{spell}', 'unmodelled',
                   UNMODELLED + NEVER_CAST)


def hit(spell, status='ok', explanation=''):
    return verdict(f'{spell} hit_mean', status, spell, f'conformance-templar-hit-{spell}', 'hit_mean', explanation)


def passive(spell, status='ok'):
    return verdict(f'{spell} passive_delta #0', status, spell, f'conformance-templar-passive-{spell}', PASSIVE_DELTA)


def proc(aura, status='ok'):
    return verdict(f'proc_rate {aura}', status, aura, f'conformance-templar-proc-{aura}-part-1', PROC_CHECK)


def trigger(aura, status='alert'):
    return verdict(f'trigger_count {aura}', status, aura, f'conformance-templar-trigger-{aura}-part-1',
                   TRIGGER_CHECK)


def phase_one_set(passives: int) -> list[Verdict]:
    verdicts = []
    for spell in range(1000, 1000 + passives):
        verdicts += [value(spell), known_aura(spell), placeholder(spell)]
    return verdicts + [value(ARGENT_BLADE), known_aura(ARGENT_BLADE), hit(ARGENT_BLADE)]


class CoverageTests(unittest.TestCase):
    def setUp(self):
        self.root = Path(tempfile.mkdtemp(prefix='conformance-coverage-'))

    def tearDown(self):
        shutil.rmtree(self.root)

    def compare_output(self, name, verdicts, header=CLASS):
        out = self.root / name
        out.mkdir()
        write_verdicts(header, out / 'manifest.json', self.root / 'stamp', verdicts, out)
        return out

    def test_placeholders_left_out(self):
        result = coverage(CLASS, phase_one_set(145))
        self.assertEqual(result.statuses.get('unmodelled', 0), 0)
        self.assertEqual(result.statuses['ok'], 145 * 2 + 3)
        self.assertEqual((result.passives, result.actives, result.spells), (145, 1, 146))

    def test_judged_spells(self):
        verdicts = [value(ARGENT_BLADE), value(ARGENT_BLADE, 'unmodelled', 'power_cost'),
                    value(SACRED_SWING, 'unmodelled'), value(SACRED_SWING, 'unreadable', 'cooldown_ms')]
        result = coverage(CLASS, verdicts)
        self.assertEqual((result.judged_spells, result.spells), (1, 2))

    def test_known_aura_alone_does_not_judge_a_spell(self):
        result = coverage(CLASS, [known_aura(ARGENT_BLADE), value(ARGENT_BLADE, 'unreadable')])
        self.assertEqual((result.judged_spells, result.spells), (0, 1))

    def test_proc_of_a_class_spell_judges_it_and_counts_as_behaviour(self):
        verdicts = [value(SERENDIPITY, 'unmodelled'), placeholder(SERENDIPITY), proc(SERENDIPITY), proc(92000)]
        result = coverage(CLASS, verdicts)
        self.assertEqual((result.judged_spells, result.spells), (1, 1))
        self.assertEqual((result.passives_with_behaviour, result.passives), (1, 1))

    def test_behaviour_needs_a_judged_behaviour_check(self):
        verdicts = [value(SERENDIPITY), passive(SERENDIPITY, 'unmodelled'),
                    value(FERVENT_CASTIGATION, 'unreadable'), passive(FERVENT_CASTIGATION, 'measured'),
                    trigger(FERVENT_CASTIGATION)]
        result = coverage(CLASS, verdicts)
        self.assertEqual((result.passives_with_behaviour, result.passives), (1, 2))
        self.assertEqual(result.judged_spells, 2)

    def test_actives_with_a_judged_hit_model(self):
        verdicts = [value(ARGENT_BLADE), hit(ARGENT_BLADE), value(SACRED_SWING), hit(SACRED_SWING, 'alert'),
                    value(801443), hit(801443, 'unmodelled'), value(1000), passive(1000)]
        result = coverage(CLASS, verdicts)
        self.assertEqual((result.actives_with_hit, result.actives), (2, 3))
        self.assertEqual(result.passives, 1)

    def test_actives_with_effect_denominator(self):
        verdicts = [value(ARGENT_BLADE), hit(ARGENT_BLADE),
                    value(SACRED_SWING), hit(SACRED_SWING, 'unmodelled', UNMODELLED + NO_HIT_EFFECT +
                                             ' among effects [6]'),
                    value(801443), hit(801443, 'unmodelled', UNMODELLED + 'effect 2 has no readable tooltip value')]
        result = coverage(CLASS, verdicts)
        self.assertEqual(result.actives_with_hit, 1)
        self.assertEqual(result.actives, 3)
        self.assertEqual(result.actives_with_effect, 2)

    def test_coverage_markdown(self):
        before = self.compare_output('before', phase_one_set(2))
        after = self.compare_output('after', [value(1000), passive(1000), value(1001, 'unreadable'),
                                              passive(1001, 'alert'), value(ARGENT_BLADE, 'unreadable'),
                                              hit(ARGENT_BLADE)])
        path = write_coverage(before, after, self.root / 'out')
        text = path.read_text(encoding='utf-8')
        self.assertEqual(path, self.root / 'out' / COVERAGE_FILE)
        self.assertIn('| | before | after | difference |', text)
        self.assertIn('| spells judged | 3 of 3 (100.0%) | 3 of 3 (100.0%) | +0 |', text)
        self.assertIn('| passives with a behaviour check | 0 of 2 (0.0%) | 2 of 2 (100.0%) | +2 |', text)
        self.assertIn('| actives with a hit model | 1 of 1 (100.0%) | 1 of 1 (100.0%) | +0 |', text)
        self.assertIn('| ok | 7 | 3 | -4 |', text)
        self.assertIn('| alert | 0 | 1 | +1 |', text)
        self.assertIn(f'{2} phase-1 placeholders', text)

    def test_coverage_markdown_has_both_denominators(self):
        before = self.compare_output('before', phase_one_set(1))
        after = self.compare_output('after', [value(ARGENT_BLADE), hit(ARGENT_BLADE),
                                              value(SACRED_SWING), hit(SACRED_SWING, 'unmodelled',
                                                                       UNMODELLED + NO_HIT_EFFECT +
                                                                       ' among effects [6]')])
        text = write_coverage(before, after, self.root / 'out').read_text(encoding='utf-8')
        self.assertIn('actives with a hit model |', text)
        self.assertIn('actives with a hit model (of those with an effect) |', text)
        self.assertIn('| actives with a hit model | 1 of 1 (100.0%) | 1 of 2 (50.0%) | +0 |', text)
        self.assertIn('| actives with a hit model (of those with an effect) | 1 of 1 (100.0%) | 1 of 1 (100.0%) | '
                      '+0 |', text)

    def test_coverage_lists_spells_judged_only_on_one_side(self):
        before = self.compare_output('before', [value(ARGENT_BLADE), value(SACRED_SWING, 'unreadable')])
        after = self.compare_output('after', [value(ARGENT_BLADE, 'unreadable'), value(SACRED_SWING)])
        text = write_coverage(before, after, self.root / 'out').read_text(encoding='utf-8')
        self.assertIn(f'## Spells judged before, not after\n\n{ARGENT_BLADE}', text)
        self.assertIn(f'## Spells judged after, not before\n\n{SACRED_SWING}', text)

    def test_coverage_command_writes_into_the_after_directory(self):
        before = self.compare_output('before', [value(ARGENT_BLADE)])
        after = self.compare_output('after', [value(ARGENT_BLADE)])
        self.assertEqual(main(['coverage', '--before', str(before), '--after', str(after)]), 0)
        self.assertTrue((after / COVERAGE_FILE).is_file())

    def test_coverage_command_refuses_other_classes(self):
        before = self.compare_output('before', [value(ARGENT_BLADE)])
        after = self.compare_output('after', [value(ARGENT_BLADE)], {**CLASS, 'class_id': 20})
        self.assertEqual(main(['coverage', '--before', str(before), '--after', str(after)]), DIFF_EXIT)
        self.assertFalse((after / COVERAGE_FILE).exists())


class ClauseCoverageTest(unittest.TestCase):
    def test_a_claim_with_every_label_conformant_is_proven(self):
        clauses = [{'spell': ARGENT_BLADE, 'clause': 'deals extra damage', 'kind': 'claim',
                   'labels': [f'{ARGENT_BLADE} effect_value #0']}]
        result = clause_coverage(clauses, [value(ARGENT_BLADE)], BUILD)
        self.assertEqual((result.proven, result.total, result.unproven), (1, 1, []))

    def test_a_tolerated_verdict_counts_as_proven(self):
        clauses = [{'spell': ARGENT_BLADE, 'clause': 'deals extra damage', 'kind': 'claim',
                   'labels': [f'{ARGENT_BLADE} effect_value #0']}]
        result = clause_coverage(clauses, [value(ARGENT_BLADE, 'tolerated')], BUILD)
        self.assertEqual((result.proven, result.unproven), (1, []))

    def test_an_alerting_label_leaves_the_claim_unproven(self):
        clauses = [{'spell': ARGENT_BLADE, 'clause': 'deals extra damage', 'kind': 'claim',
                   'labels': [f'{ARGENT_BLADE} effect_value #0']}]
        result = clause_coverage(clauses, [value(ARGENT_BLADE, 'alert')], BUILD)
        self.assertEqual((result.proven, result.total), (0, 1))
        self.assertEqual(result.unproven[0]['clause'], 'deals extra damage')

    def test_a_claim_with_no_labels_is_unproven(self):
        clauses = [{'spell': ARGENT_BLADE, 'clause': 'deals extra damage', 'kind': 'claim', 'labels': []}]
        result = clause_coverage(clauses, [value(ARGENT_BLADE)], BUILD)
        self.assertEqual((result.proven, result.total, len(result.unproven)), (0, 1, 1))

    def test_no_claim_entries_are_excluded_from_the_total(self):
        clauses = [{'spell': ARGENT_BLADE, 'clause': 'Level 10 Passive', 'kind': 'no_claim',
                   'reason': 'a level-gate label', 'labels': []}]
        result = clause_coverage(clauses, [], BUILD)
        self.assertEqual((result.proven, result.total, result.unproven), (0, 0, []))

    def test_an_ordinal_free_label_matches_the_real_ordinal_suffixed_verdict(self):
        clauses = [{'spell': ARGENT_BLADE, 'clause': 'deals extra damage', 'kind': 'claim',
                   'labels': [f'{ARGENT_BLADE} effect_value 801832e1']}]
        verdicts = [verdict(f'{ARGENT_BLADE} effect_value 801832e1 #1', 'ok', ARGENT_BLADE,
                           f'conformance-templar-value-{ARGENT_BLADE}', 'effect_value')]
        result = clause_coverage(clauses, verdicts, BUILD)
        self.assertEqual((result.proven, result.total, result.unproven), (1, 1, []))

    def test_an_ordinal_free_label_needs_every_matching_occurrence_conformant(self):
        clauses = [{'spell': ARGENT_BLADE, 'clause': 'deals extra damage twice', 'kind': 'claim',
                   'labels': [f'{ARGENT_BLADE} effect_value 801832e1']}]
        verdicts = [verdict(f'{ARGENT_BLADE} effect_value 801832e1 #1', 'ok', ARGENT_BLADE,
                           f'conformance-templar-value-{ARGENT_BLADE}', 'effect_value'),
                   verdict(f'{ARGENT_BLADE} effect_value 801832e1 #2', 'alert', ARGENT_BLADE,
                           f'conformance-templar-value-{ARGENT_BLADE}', 'effect_value')]
        result = clause_coverage(clauses, verdicts, BUILD)
        self.assertEqual((result.proven, result.total), (0, 1))

    def test_an_ordinal_free_label_with_no_matching_verdict_is_unproven(self):
        clauses = [{'spell': ARGENT_BLADE, 'clause': 'deals extra damage', 'kind': 'claim',
                   'labels': [f'{ARGENT_BLADE} effect_value 801832e1']}]
        result = clause_coverage(clauses, [], BUILD)
        self.assertEqual((result.proven, result.total), (0, 1))

    def test_a_label_already_carrying_an_ordinal_is_not_expanded(self):
        clauses = [{'spell': ARGENT_BLADE, 'clause': 'deals extra damage', 'kind': 'claim',
                   'labels': [f'{ARGENT_BLADE} effect_value 801832e1 #1']}]
        verdicts = [verdict(f'{ARGENT_BLADE} effect_value 801832e1 #10', 'ok', ARGENT_BLADE,
                           f'conformance-templar-value-{ARGENT_BLADE}', 'effect_value')]
        result = clause_coverage(clauses, verdicts, BUILD)
        self.assertEqual((result.proven, result.total), (0, 1))


SERVER_SHA = 'a' * 64
CLIENT_SHA = 'b' * 64
BUILD = 'c' * 64
OTHER_BUILD = 'd' * 64
CODE_MODULES = ('values.py', 'hits.py', 'passives.py', 'procs.py', 'triggers.py', 'behaviours.py', 'stack.py',
                'expiry.py')


def claim(text, *labels, spell=ARGENT_BLADE):
    return {'spell': spell, 'clause': text, 'kind': 'claim', 'labels': list(labels)}


def judged(label, check, metric=None, status='ok', **detail):
    stamp = {**({'metric': metric} if metric else {}), **detail}
    return replace(verdict(label, status, ARGENT_BLADE, f'conformance-templar-value-{ARGENT_BLADE}', check),
                   detail=stamp or None)


def evidence_of(clauses, verdicts, build=BUILD):
    result = clause_coverage(clauses, verdicts, build)
    return [status for _, status in result.evidence], result


class StreamedTextSourceTest(unittest.TestCase):
    def sourced(self, basis: str, clause: str = 'deals damage', dbc_clause: str | None = None) -> dict:
        entry = {**claim(clause, f'{ARGENT_BLADE} hit_mean'),
                 'text_source': {'spell': ARGENT_BLADE, 'file': 'f.sql', 'commit': 'c', 'pr': None, 'basis': basis,
                                 'ruling': None, 'dbc_differs': 'Description'}}
        return {**entry, 'dbc_clause': dbc_clause} if dbc_clause is not None else entry

    def coverage(self, clauses: list[dict]):
        return clause_coverage(clauses, [hit(ARGENT_BLADE)], BUILD, streamed=frozenset({ARGENT_BLADE}))

    def test_a_streamed_spell_without_its_text_source_is_refused(self):
        with self.assertRaises(EvidenceError):
            self.coverage([claim('deals damage', f'{ARGENT_BLADE} hit_mean')])
        with self.assertRaises(EvidenceError):
            self.coverage([self.sourced('guess')])

    def test_a_changed_project_text_is_counted_unproven_and_listed(self):
        changed = self.sourced('align_to_server', 'deals 12 damage', 'deals 10 damage')
        result = self.coverage([changed])
        self.assertEqual(([status for _, status in result.evidence], result.project_text), ([UNPROVEN], [changed]))
        unchanged = self.sourced('align_to_server')
        self.assertEqual([status for _, status in self.coverage([unchanged]).evidence], [BEHAVIOUR])
        ruled = self.sourced('owner_ruling', 'deals 12 damage', 'deals 10 damage')
        self.assertEqual([status for _, status in self.coverage([ruled]).evidence], [BEHAVIOUR])

    def test_a_text_correction_counts_only_when_every_figure_is_the_same(self):
        spelled = self.sourced('text_correction', 'Only occurs once every 0.5 sec.',
                               'Cnly occur once every 0.5 sec.')
        renumbered = self.sourced('text_correction', 'Only occurs once every 0.5 sec.',
                                  'Cnly occur once every 1.5 sec.')
        self.assertEqual([status for _, status in self.coverage([spelled]).evidence], [BEHAVIOUR])
        result = self.coverage([renumbered])
        self.assertEqual(([status for _, status in result.evidence], result.project_text), ([UNPROVEN], [renumbered]))


class EvidenceStatusTest(unittest.TestCase):
    def test_a_readback_proves_data_only(self):
        statuses, result = evidence_of([claim('deals extra damage', f'{ARGENT_BLADE} effect_value #0')],
                                       [value(ARGENT_BLADE)])
        self.assertEqual(statuses, [DATA])
        self.assertEqual((result.proven, result.behaviour, result.data), (1, 0, 1))

    def test_an_observed_hit_proves_behaviour(self):
        statuses, result = evidence_of([claim('deals damage', f'{ARGENT_BLADE} hit_mean')], [hit(ARGENT_BLADE)])
        self.assertEqual(statuses, [BEHAVIOUR])
        self.assertEqual((result.proven, result.behaviour, result.data), (1, 1, 0))

    def test_one_behaviour_label_among_readbacks_makes_the_clause_behaviour(self):
        clauses = [claim('deals extra damage', f'{ARGENT_BLADE} effect_value #0', f'{ARGENT_BLADE} hit_mean')]
        self.assertEqual(evidence_of(clauses, [value(ARGENT_BLADE), hit(ARGENT_BLADE)])[0], [BEHAVIOUR])

    def test_an_alerting_behaviour_label_leaves_the_clause_unproven(self):
        clauses = [claim('deals extra damage', f'{ARGENT_BLADE} effect_value #0', f'{ARGENT_BLADE} hit_mean')]
        statuses, result = evidence_of(clauses, [value(ARGENT_BLADE), hit(ARGENT_BLADE, 'alert')])
        self.assertEqual((statuses, result.proven, result.behaviour), ([UNPROVEN], 0, 0))

    def test_a_promised_stat_in_a_learned_contrast_is_behaviour(self):
        verdicts = [judged('1 e0 armor', PASSIVE_DELTA, 'armor')]
        self.assertEqual(evidence_of([claim('Increases your Armor by $s1%.', '1 e0 armor')], verdicts)[0],
                         [BEHAVIOUR])

    def effectiveness(self, *buff_clauses, named=2):
        martyr = {**claim('Increases the effectiveness of Gift of Zeal by $s2%.', '1 behaviour_metric_delta gift',
                          spell=1), EFFECTIVENESS_OF: named}
        verdicts = [judged('1 behaviour_metric_delta gift', BEHAVIOUR_METRIC_DELTA, 'stat',
                           contrast=LEARNED_CONTRAST)]
        buff = [entry if isinstance(entry, dict) else claim(entry, spell=2) for entry in buff_clauses]
        return evidence_of([martyr, *buff], verdicts)[0][0]

    def test_the_effectiveness_of_a_single_value_buff_promises_that_value(self):
        self.assertEqual(self.effectiveness('Places a Gift on a friendly target, increasing Agility by $s1',
                                            'for $d', 'within $a1 yds'), BEHAVIOUR)

    def test_the_effectiveness_of_a_buff_with_two_values_promises_neither(self):
        self.assertEqual(self.effectiveness('Places a Gift on a friendly target, increasing Agility by $s1',
                                            'and Stamina by $s2', 'for $d'), DATA)

    def test_two_values_in_one_entry_promise_neither(self):
        self.assertEqual(self.effectiveness('Places a Gift on a friendly target, increasing Agility by $s1 and '
                                            'Stamina by $s2', 'for $d'), DATA)

    def test_a_second_value_in_a_no_claim_entry_promises_neither(self):
        second = {'spell': 2, 'clause': 'and Stamina by $s2', 'kind': 'no_claim', 'labels': [], 'reason': 'r'}
        self.assertEqual(self.effectiveness('Places a Gift on a friendly target, increasing Agility by $s1', second,
                                            'for $d'), DATA)

    def test_one_value_named_in_two_entries_is_still_one_value(self):
        self.assertEqual(self.effectiveness('increasing Agility by $s1', 'Agility by $S1 for $d'), BEHAVIOUR)

    def test_a_period_or_stack_count_beside_the_value_is_a_second_value(self):
        self.assertEqual(self.effectiveness('increasing Agility by $s1 every $t1 sec, stacking $u times'), DATA)

    def test_an_effectiveness_clause_without_a_named_subject_stays_data(self):
        self.assertEqual(self.effectiveness('increasing Agility by $s1', named=3), DATA)

    def test_a_literal_number_of_an_extension_row_is_not_a_second_value(self):
        self.assertEqual(self.effectiveness('increasing Agility by $s1', 'Lasts $d.',
                                            '@ext:Can only have 1 Gift active on a target at a time.:ext@'),
                         BEHAVIOUR)

    def test_duration_and_range_are_not_stated_values(self):
        for text, stated in (('for $d', False), ('for $803237d', False), ('within $a1 yds', False),
                             ('increasing Agility by $s1', True), ('by 20%', True), ('for ${$m1+1} sec', True),
                             ('a $/1000;s1 sec cast time', True)):
            with self.subTest(text=text):
                self.assertEqual(states_value(text), stated)

    def test_malformed_effectiveness_subjects_are_refused(self):
        cases = {'does not increase': {**claim('Increases your Agility by $s1%.', 'l1'), EFFECTIVENESS_OF: 2},
                 'spell id': {**claim('Increases the effectiveness of Gift of Zeal.', 'l1'), EFFECTIVENESS_OF: '2'},
                 'not a claim entry': {**claim('Increases the effectiveness of Gift of Zeal.', 'l1'),
                                       'kind': 'no_claim', EFFECTIVENESS_OF: 2}}
        for message, clause in cases.items():
            with self.subTest(message=message), self.assertRaisesRegex(EvidenceError, message):
                clause_coverage([clause], [], BUILD)

    def promised(self, **changes):
        source = claim('and your critical strike chance against them by $s1%,', '1 behaviour_metric_delta crit',
                       spell=1)
        ramp = {**claim('increasing by $s1% every $t1 sec.', '1 behaviour_metric_delta ramp', spell=1), **changes}
        verdicts = [judged(label, BEHAVIOUR_METRIC_DELTA, 'melee_crit_chance_against', contrast=LEARNED_CONTRAST)
                    for label in ('1 behaviour_metric_delta crit', '1 behaviour_metric_delta ramp')]
        return evidence_of([source, ramp], verdicts)[0]

    def test_a_promise_source_lends_its_words_to_a_later_claim_of_the_spell(self):
        self.assertEqual(self.promised(), [BEHAVIOUR, DATA])
        named = 'and your critical strike chance against them by $s1%,'
        self.assertEqual(self.promised(promise_of=named), [BEHAVIOUR, BEHAVIOUR])

    def test_a_promise_source_without_the_promised_words_changes_nothing(self):
        clauses = [claim('Mark an enemy for $d.', 'l0', spell=1),
                   {**claim('increasing by $s1% every $t1 sec.', '1 behaviour_metric_delta ramp', spell=1),
                    'promise_of': 'Mark an enemy for $d.'}]
        verdicts = [judged('l0', BEHAVIOUR_METRIC_DELTA, 'melee_crit_chance_against', contrast=LEARNED_CONTRAST),
                    judged('1 behaviour_metric_delta ramp', BEHAVIOUR_METRIC_DELTA, 'melee_crit_chance_against',
                           contrast=LEARNED_CONTRAST)]
        self.assertEqual(evidence_of(clauses, verdicts)[0][1], DATA)

    def test_malformed_promise_sources_are_refused(self):
        source = claim('and your critical strike chance against them by $s1%,', 'l0', spell=1)
        cases = {'no earlier clause': [{**claim('increasing by $s1%.', 'l1', spell=1),
                                        'promise_of': source['clause']}, source],
                 'other spell': [source, {**claim('increasing by $s1%.', 'l1', spell=2),
                                          'promise_of': source['clause']}],
                 'not a claim entry': [source, {**claim('increasing by $s1%.', 'l1', spell=1), 'kind': 'no_claim',
                                                'promise_of': source['clause']}],
                 'not text': [source, {**claim('increasing by $s1%.', 'l1', spell=1), 'promise_of': 1}]}
        for case, clauses in cases.items():
            with self.subTest(case=case), self.assertRaises(EvidenceError):
                clause_coverage(clauses, [], BUILD)

    def channel_claims(self, words='you can channel while moving', **promise):
        return {'spell': 1, 'clause': f'@ext:Can dodge while channeling and {words}.:ext@', 'kind': 'claim',
                'claims': [{'claim': 'Can dodge while channeling', 'labels': ['1 behaviour_metric_delta dodge']},
                           {'claim': words, 'labels': ['1 behaviour_metric_delta moving'], **promise}]}

    def channel_verdicts(self):
        return [judged('1 behaviour_metric_delta dodge', BEHAVIOUR_METRIC_DELTA, 'casting', contrast=LEARNED_CONTRAST),
                judged('1 behaviour_metric_delta moving', BEHAVIOUR_METRIC_DELTA, 'casting',
                       contrast=LEARNED_CONTRAST)]

    def test_a_claim_scoped_channel_promise_lets_a_casting_state_prove_its_own_claim(self):
        plain = clause_coverage([self.channel_claims()], self.channel_verdicts(), BUILD)
        self.assertEqual(plain.claim_evidence, [[DATA, DATA]])
        promised = clause_coverage([self.channel_claims(state_promise='casting')], self.channel_verdicts(), BUILD)
        self.assertEqual(promised.claim_evidence, [[DATA, BEHAVIOUR]])

    def test_a_claim_scoped_promise_reaches_only_the_casting_metric(self):
        verdicts = [judged('1 behaviour_metric_delta dodge', BEHAVIOUR_METRIC_DELTA, 'dodge_chance',
                           contrast=LEARNED_CONTRAST),
                    judged('1 behaviour_metric_delta moving', BEHAVIOUR_METRIC_DELTA, 'moving',
                           contrast=LEARNED_CONTRAST)]
        promised = clause_coverage([self.channel_claims('you can channel while still', state_promise='casting')],
                                   verdicts, BUILD)
        self.assertEqual(promised.claim_evidence, [[BEHAVIOUR, DATA]])

    def test_malformed_claim_scoped_promises_are_refused(self):
        cases = {"do not say 'channel": self.channel_claims('you can cast while moving', state_promise='casting'),
                 'only': self.channel_claims(state_promise='moving'),
                 'belongs to a declared claim': {**self.channel_claims(), 'state_promise': 'casting'}}
        for message, clause in cases.items():
            with self.subTest(message=message), self.assertRaisesRegex(EvidenceError, message):
                clause_coverage([clause], self.channel_verdicts(), BUILD)

    def test_a_displacement_from_a_point_is_a_state_that_a_range_or_leap_promises(self):
        verdicts = [judged('1 behaviour_metric_delta vault', BEHAVIOUR_METRIC_DELTA, 'point_distance_2d',
                           contrast=LEARNED_CONTRAST)]
        self.assertEqual(METRIC_EVIDENCE['point_distance_2d'], STATE)
        promised = claim('Increases the base range of Vault by $s1 yds.', '1 behaviour_metric_delta vault')
        self.assertEqual(evidence_of([promised], verdicts)[0], [BEHAVIOUR])
        unpromised = claim('Vault now also removes snares.', '1 behaviour_metric_delta vault')
        self.assertEqual(evidence_of([unpromised], verdicts)[0], [DATA])

    def test_a_heal_absorb_read_is_an_event_that_proves_the_absorbed_healing(self):
        label = '561201 behaviour_metric_delta heal_absorb'
        self.assertEqual(METRIC_EVIDENCE['spell_heal_absorb_total'], EVENT)
        clauses = [claim('Damage dealt by Ruin now absorbs the next 99 healing on the target based on rank,', label)]
        learned = [judged(label, BEHAVIOUR_METRIC_DELTA, 'spell_heal_absorb_total', contrast=LEARNED_CONTRAST)]
        self.assertEqual(evidence_of(clauses, learned)[0], [BEHAVIOUR])
        alerted = [judged(label, BEHAVIOUR_METRIC_DELTA, 'spell_heal_absorb_total', contrast=LEARNED_CONTRAST,
                          status='alert')]
        self.assertEqual(evidence_of(clauses, alerted)[0], [UNPROVEN])

    def test_a_detection_read_is_a_state_that_seen_or_stealth_promises(self):
        label = '1 behaviour_metric_delta witchblood_seen'
        self.assertEqual(METRIC_EVIDENCE['can_detect'], STATE)
        promised = claim('Enemies affected by Witchblood Fever can be seen while stealthed.', label)
        unpromised = claim('Witchblood Fever increases Magic damage taken.', label)
        learned = [judged(label, BEHAVIOUR_METRIC_DELTA, 'can_detect', contrast=LEARNED_CONTRAST)]
        self.assertEqual(evidence_of([promised], learned)[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([unpromised], learned)[0], [DATA])
        self.assertEqual(evidence_of([promised], [judged(label, BEHAVIOUR_METRIC_DELTA, 'can_detect')])[0], [DATA])
        self.assertEqual(evidence_of([promised], [judged(label, BEHAVIOUR_METRIC_DELTA, 'can_detect',
                                                        contrast=LEARNED_CONTRAST, status='alert')])[0],
                         [UNPROVEN])

    def test_a_stun_read_is_a_state_that_unable_to_move_promises(self):
        label = '1 behaviour_metric_delta stunned'
        self.assertEqual(METRIC_EVIDENCE['stunned'], STATE)
        promised = claim('but unable to move', label)
        unpromised = claim('becoming immune to all physical attacks', label)
        learned = [judged(label, BEHAVIOUR_METRIC_DELTA, 'stunned', contrast=LEARNED_CONTRAST)]
        self.assertEqual(evidence_of([promised], learned)[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([unpromised], learned)[0], [DATA])
        self.assertEqual(evidence_of([promised], [judged(label, BEHAVIOUR_METRIC_DELTA, 'stunned')])[0], [DATA])

    def test_a_ground_effect_count_is_a_state_that_a_ring_beneath_you_promises(self):
        label = '300983 behaviour_metric_delta ring_held'
        metric = 'dynamic_object_count'
        self.assertEqual(METRIC_EVIDENCE[metric], STATE)
        promised = claim('Create a $a1 yd ring beneath you for $d.', label)
        unpromised = claim('Increases your armor by 285.', label)
        own_cast = [judged(label, BEHAVIOUR_METRIC_DELTA, metric, contrast=OWN_CAST_CONTRAST)]
        self.assertEqual(evidence_of([promised], own_cast)[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([unpromised], own_cast)[0], [DATA])
        self.assertEqual(evidence_of([promised], [judged(label, BEHAVIOUR_METRIC_DELTA, metric)])[0], [DATA])
        alerted = [judged(label, BEHAVIOUR_METRIC_DELTA, metric, contrast=OWN_CAST_CONTRAST, status='alert')]
        self.assertEqual(evidence_of([promised], alerted)[0], [UNPROVEN])
        unclassed = {key: kind for key, kind in METRIC_EVIDENCE.items() if key != metric}
        with mock.patch.dict(METRIC_EVIDENCE, unclassed, clear=True), self.assertRaises(EvidenceError):
            evidence_of([promised], own_cast)

    def test_a_spell_replacement_read_is_a_state_that_the_last_tonic_promises(self):
        label = '1 behaviour_metric_delta last_witchblood'
        metric = 'temporary_spell_replacement'
        self.assertEqual(METRIC_EVIDENCE[metric], STATE)
        promised = claim('based on the last Tonic consumed', label)
        unpromised = claim('and increase your haste by $s2% for $d.', label)
        learned = [judged(label, BEHAVIOUR_METRIC_DELTA, metric, contrast=LEARNED_CONTRAST)]
        self.assertEqual(evidence_of([promised], learned)[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('Drinking a Tonic will transform your Dawn Blade', label)], learned)[0],
                         [BEHAVIOUR])
        self.assertEqual(evidence_of([unpromised], learned)[0], [DATA])
        misspelt = claim('tranforming your Conjure Storm into Updraft and Call Lightning into Aeroblast.', label)
        self.assertEqual(evidence_of([misspelt], learned)[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([promised], [judged(label, BEHAVIOUR_METRIC_DELTA, metric)])[0], [DATA])
        self.assertEqual(evidence_of([promised], [judged(label, BEHAVIOUR_METRIC_DELTA, metric,
                                                        contrast=LEARNED_CONTRAST, status='alert')])[0],
                         [UNPROVEN])
        unclassed = {key: kind for key, kind in METRIC_EVIDENCE.items() if key != metric}
        with mock.patch.dict(METRIC_EVIDENCE, unclassed, clear=True), self.assertRaises(EvidenceError):
            evidence_of([promised], learned)

    def test_a_bare_speed_raised_or_lowered_on_a_unit_promises_the_run_speed_rate(self):
        label = '804054 behaviour_metric_delta speed_inside'
        verdicts = [judged(label, BEHAVIOUR_METRIC_DELTA, 'run_speed_rate', contrast=OWN_CAST_CONTRAST)]
        for words in ('Mark an enemy target and increase your speed by 40% while within 20 yds of them.',
                      'Increases your speed while in Ghost Form by 40%.', 'Increases your movement speed by 40%.',
                      'Mounted speed increased by 30%.', 'Increases the mount speed of Xorothian Warsteed by 20%.'):
            with self.subTest(words=words):
                self.assertEqual(evidence_of([claim(words, label)], verdicts)[0], [BEHAVIOUR])
        for words in ('Increases your attack speed by 40%.', 'Increases your casting speed by 40%.',
                      'Increases the speed of your Scythes by 40%.', 'Summons a mount.'):
            with self.subTest(words=words):
                self.assertEqual(evidence_of([claim(words, label)], verdicts)[0], [DATA])

    def test_maximum_or_total_health_promises_the_maximum_health(self):
        label = '92104 behaviour_metric_delta total_health'
        verdicts = [judged(label, BEHAVIOUR_METRIC_DELTA, 'max_health', contrast=LEARNED_CONTRAST)]
        for words in ("In addition, increases your total health by 1% for each stack of Demon's Blood.",
                      'Increases your maximum health by 10%.'):
            with self.subTest(words=words):
                self.assertEqual(evidence_of([claim(words, label)], verdicts)[0], [BEHAVIOUR])
        for words in ('Heals you for 10% of your health.', 'Increases your armor by 10%.'):
            with self.subTest(words=words):
                self.assertEqual(evidence_of([claim(words, label)], verdicts)[0], [DATA])

    def test_total_or_all_stats_promise_a_stat_read(self):
        for metric in ('stat', 'stat_exact'):
            label = f'561236 behaviour_metric_delta total_stats {metric}'
            verdicts = [judged(label, BEHAVIOUR_METRIC_DELTA, metric, contrast=LEARNED_CONTRAST)]
            for words in ('Enhance an ally, increasing their total stats by $s1%.',
                          'Enhance all party and raid members, increasing their total stats by $s1%.',
                          'all stats by $s2', 'Increases your Agility by 10%.'):
                with self.subTest(metric=metric, words=words):
                    self.assertEqual(evidence_of([claim(words, label)], verdicts)[0], [BEHAVIOUR])
            for words in ('Increases your armor by 10%.', 'Increases all primary attributes by $s1%.',
                          'Increases your stats by 10%.'):
                with self.subTest(metric=metric, words=words):
                    self.assertEqual(evidence_of([claim(words, label)], verdicts)[0], [DATA])

    def test_the_point_distance_rows_leave_the_unit_distance_rows_alone(self):
        self.assertEqual(STATE_PROMISES['distance_2d'],
                         r'location|hook\w*|pull\w*|knock(?:s|ed|ing)?(?: \w+){0,3} (?:back|away)|knockback\w*'
                         r'|drag(?:s|ged|ging)?')

    def test_a_height_is_a_state_read_where_the_clause_promises_a_knock_up(self):
        label = '526362 behaviour_metric_delta knock_up'
        learned = [judged(label, BEHAVIOUR_METRIC_DELTA, 'position_z', contrast=LEARNED_CONTRAST)]
        for words in ('After $t3 sec, enemy players in the area are knocked up into the air.',
                      'knocks all nearby enemies up', 'Ascend into the air', 'lifting the target'):
            with self.subTest(words=words):
                self.assertEqual(evidence_of([claim(words, label)], learned)[0], [BEHAVIOUR])
        for words in ('Knocks back all nearby enemies.', 'Gives up the air of it.', 'Slows the target.'):
            with self.subTest(words=words):
                self.assertEqual(evidence_of([claim(words, label)], learned)[0], [DATA])
        self.assertEqual(STATE_PROMISES['position_y'], r'teleport\w*')

    def test_teleport_coordinates_and_viewpoint_entry_are_promised_states(self):
        for metric in ('position_y', 'position_z'):
            label = f'535595 behaviour_metric_delta {metric}'
            self.assertEqual(METRIC_EVIDENCE[metric], STATE)
            verdicts = [judged(label, BEHAVIOUR_METRIC_DELTA, metric, contrast=OWN_CAST_CONTRAST)]
            promised = claim('Break open a rift through the nether, teleporting group members to Stormwind.', label)
            unpromised = claim('Increases your armor by 285.', label)
            self.assertEqual(evidence_of([promised], verdicts)[0], [BEHAVIOUR])
            self.assertEqual(evidence_of([unpromised], verdicts)[0], [DATA])
        self.assertEqual(METRIC_EVIDENCE['map_id'], READBACK)
        self.assertNotIn('map_id', STATE_PROMISES)
        map_label = '535595 behaviour_metric_delta ally_map'
        map_verdicts = [judged(map_label, BEHAVIOUR_METRIC_DELTA, 'map_id', contrast=OWN_CAST_CONTRAST)]
        map_claim = claim('Break open a rift through the nether, teleporting group members to Stormwind.', map_label)
        self.assertEqual(evidence_of([map_claim], map_verdicts)[0], [DATA])
        label = '532229 behaviour_metric_delta viewpoint'
        self.assertEqual(METRIC_EVIDENCE['viewpoint_entry'], STATE)
        verdicts = [judged(label, BEHAVIOUR_METRIC_DELTA, 'viewpoint_entry', contrast=OWN_CAST_CONTRAST)]
        promised = claim('bind your vision to it', label)
        unpromised = claim('Increases your armor by 285.', label)
        self.assertEqual(evidence_of([promised], verdicts)[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([unpromised], verdicts)[0], [DATA])
        self.assertEqual(METRIC_EVIDENCE['distance_2d'], STATE)

    def test_spell_damage_promises_the_spell_power_stat(self):
        verdicts = [judged('1 e2 spell_power 1', PASSIVE_DELTA, 'spell_power')]
        promised = claim('Increases your Holy spell damage by $s3% of your Agility.', '1 e2 spell_power 1')
        self.assertEqual(evidence_of([promised], verdicts)[0], [BEHAVIOUR])
        proxy = claim('Increases your Holy damage by $s3%.', '1 e2 spell_power 1')
        self.assertEqual(evidence_of([proxy], verdicts)[0], [DATA])

    def test_a_split_clause_names_the_power_without_its_maximum(self):
        verdicts = [judged('1 e1 max_power 3', PASSIVE_DELTA, 'max_power')]
        promised = claim('and Energy by $s1%', '1 e1 max_power 3')
        self.assertEqual(evidence_of([promised], verdicts)[0], [BEHAVIOUR])
        proxy = claim('Increases your maximum health by $s1%', '1 e1 max_power 3')
        self.assertEqual(evidence_of([proxy], verdicts)[0], [DATA])

    def test_armor_penetration_promises_its_combat_rating(self):
        verdicts = [judged('1 e1 combat_rating 24', PASSIVE_DELTA, 'combat_rating')]
        promised = claim('and your Armor penetration by $s2% of your Intellect', '1 e1 combat_rating 24')
        self.assertEqual(evidence_of([promised], verdicts)[0], [BEHAVIOUR])
        proxy = claim('and your Armor by $s2% of your Intellect', '1 e1 combat_rating 24')
        self.assertEqual(evidence_of([proxy], verdicts)[0], [DATA])

    def test_state_promises_name_every_phrase_of_the_passive_tables(self):
        for metric, names in (('max_power', POWER_NAMES.values()), ('combat_rating', RATING_NAMES.values())):
            for name in names:
                with self.subTest(metric=metric, name=name):
                    self.assertRegex(name, rf'(?i)\b(?:{STATE_PROMISES[metric]})\b')

    def test_control_and_sight_reads_are_state_promised_by_their_words(self):
        quote = 'Build a Destructo-Bot that you can see through and directly control.'
        for metric in ('charm_entry', 'controls_self', 'viewpoint_entry'):
            with self.subTest(metric=metric):
                self.assertEqual(METRIC_EVIDENCE[metric], STATE)
                self.assertRegex(quote, rf'(?i)\b(?:{STATE_PROMISES[metric]})\b')
        self.assertNotRegex('Summon a bot nearby.', rf'(?i)\b(?:{STATE_PROMISES["charm_entry"]})\b')

    def test_immunity_and_threat_slope_checks_are_behaviour(self):
        self.assertEqual(EVIDENCE[BEHAVIOUR_IMMUNITY], BEHAVIOUR)
        self.assertEqual(EVIDENCE[BEHAVIOUR_THREAT_SLOPE], BEHAVIOUR)

    def test_a_promised_stat_the_floor_alone_accepted_is_data(self):
        verdicts = [replace(judged('1 e0 stat 1', PASSIVE_DELTA, 'stat'),
                            detail={'metric': 'stat', DATA_ONLY: 'the 1-point floor is wider than the band'})]
        clauses = [claim('Increases your Agility by $s1%', '1 e0 stat 1')]
        self.assertEqual(evidence_of(clauses, verdicts)[0], [DATA])
        powered = [replace(verdicts[0], detail={'metric': 'stat'})]
        self.assertEqual(evidence_of(clauses, powered)[0], [BEHAVIOUR])

    def test_a_stat_read_as_a_proxy_stays_data(self):
        verdicts = [judged('1 e0 armor', PASSIVE_DELTA, 'armor')]
        self.assertEqual(evidence_of([claim('Reduces Physical damage taken by $s1%.', '1 e0 armor')], verdicts)[0],
                         [DATA])

    def test_a_stat_read_without_a_learned_contrast_stays_data(self):
        verdicts = [judged('1 behaviour_metric_delta', BEHAVIOUR_METRIC_DELTA, 'armor',
                           contrast=CONDITION_CONTRAST)]
        clauses = [claim('increases your Armor by 10%', '1 behaviour_metric_delta')]
        self.assertEqual(evidence_of(clauses, verdicts)[0], [DATA])
        learned = [replace(verdicts[0], detail={'metric': 'armor', 'contrast': LEARNED_CONTRAST})]
        self.assertEqual(evidence_of(clauses, learned)[0], [BEHAVIOUR])

    def test_primary_attributes_promise_requires_all_five_stat_exact_reads(self):
        names = ('strength', 'agility', 'stamina', 'intellect', 'spirit')
        labels = [f'1 behaviour_metric_delta {name}' for name in names]
        clause = claim('Increases all primary attributes by $s1%.', *labels)
        verdicts = [replace(judged(label, BEHAVIOUR_METRIC_DELTA, 'stat_exact', contrast=LEARNED_CONTRAST),
                            detail={'metric': 'stat_exact', 'contrast': LEARNED_CONTRAST, 'stat': stat})
                    for stat, label in enumerate(labels)]
        self.assertEqual(evidence_of([clause], verdicts)[0], [BEHAVIOUR])
        missing_spirit = claim('Increases all primary attributes by $s1%.', *labels[:4])
        self.assertEqual(evidence_of([missing_spirit], verdicts[:4])[0], [DATA])
        duplicate_stat = [*verdicts[:4], replace(verdicts[4], detail={'metric': 'stat_exact',
                                                                      'contrast': LEARNED_CONTRAST, 'stat': 0})]
        self.assertEqual(evidence_of([clause], duplicate_stat)[0], [DATA])
        unstamped = [replace(verdict, detail={'metric': 'stat_exact', 'contrast': LEARNED_CONTRAST})
                     for verdict in verdicts]
        self.assertEqual(evidence_of([clause], unstamped)[0], [DATA])
        condition_only = [*verdicts[:4], replace(verdicts[4], detail={'metric': 'stat_exact',
                                                                      'contrast': CONDITION_CONTRAST, 'stat': 4})]
        self.assertEqual(evidence_of([clause], condition_only)[0], [DATA])
        wrong_sentence = claim('Increases your spell power by $s1%.', *labels)
        self.assertEqual(evidence_of([wrong_sentence], verdicts)[0], [DATA])
        rounded_stat = [replace(verdict, detail={'metric': 'stat', 'contrast': LEARNED_CONTRAST, 'stat': stat})
                        for stat, verdict in enumerate(verdicts)]
        self.assertEqual(evidence_of([clause], rounded_stat)[0], [DATA])
        alerted = [*verdicts[:4], replace(verdicts[4], status='alert')]
        self.assertEqual(evidence_of([clause], alerted)[0], [UNPROVEN])
        unmeasured = [*verdicts[:4], replace(verdicts[4], status='unmeasured')]
        self.assertEqual(evidence_of([clause], unmeasured)[0], [UNPROVEN])
        split_row = {'spell': 1, 'clause': 'Increases all primary attributes by $s1% and armor.', 'kind': 'claim',
                     'claims': [{'claim': 'Increases all primary attributes by $s1%', 'labels': labels[:4]},
                                {'claim': 'and armor', 'labels': [labels[4]]}]}
        self.assertEqual(clause_coverage([split_row], verdicts, BUILD).claim_evidence, [[DATA, DATA]])

    def test_stat_exact_stamps_stat_only_when_quote_names_primary_attributes(self):
        from behaviours import behaviour_scenario
        from compare import judge_behaviour
        from profile import DBC_DIR, load_fixture_class_file
        from test_behaviours import FakeRun, base_verdict
        if not DBC_DIR.is_dir():
            self.skipTest(f'server DBC set not found at {DBC_DIR}')
        templar = load_fixture_class_file(19)
        base_stat = next(entry for entry in templar['behaviours']
                         if entry.get('spell') == 300923 and entry.get('metric') == 'stat')
        single = {**base_stat, 'metric': 'stat_exact'}
        _, [single_exp] = behaviour_scenario(templar, single)
        self.assertNotIn('stat', single_exp.model)
        primary = {**single, 'quote': 'Increases all primary attributes by $s1%.'}
        with mock.patch('behaviours.behaviour_entry') as mocked:
            from behaviours import BehaviourEntry
            mocked.return_value = BehaviourEntry(single['spell'], single['name'],
                                                 'Increases all primary attributes by $s1%.', 'metric_delta',
                                                 'Increases all primary attributes by $s1%.', single['expected'])
            _, [primary_exp] = behaviour_scenario(templar, primary)
        self.assertEqual(primary_exp.model['stat'], single['fields']['stat'])
        run_values = {primary_exp.model['before_label']: float(single['before_expected']),
                      primary_exp.model['after_label']: float(single['expected'])}
        verdict = judge_behaviour(base_verdict(primary_exp), FakeRun(run_values), primary_exp)
        self.assertEqual(verdict.status, 'ok')
        self.assertEqual(verdict.detail['stat'], single['fields']['stat'])

    def test_a_condition_contrast_proves_a_condition_claim_only(self):
        verdicts = [judged('1 behaviour_metric_delta', BEHAVIOUR_METRIC_DELTA, 'owned_creature_crit_chance',
                           contrast=CONDITION_CONTRAST)]
        condition = [claim('While a Skeletal Mage is active', '1 behaviour_metric_delta')]
        self.assertEqual(evidence_of(condition, verdicts)[0], [BEHAVIOUR])
        effect = [claim('the critical strike chance of your Undead minions is increased', '1 behaviour_metric_delta')]
        self.assertEqual(evidence_of(effect, verdicts)[0], [DATA])
        readback = [replace(verdicts[0], detail={'metric': 'aura_amount', 'contrast': CONDITION_CONTRAST})]
        self.assertEqual(evidence_of(condition, readback)[0], [DATA])

    def test_a_condition_contrast_proves_a_kill_condition_claim(self):
        verdicts = [judged('1 behaviour_metric_delta', BEHAVIOUR_METRIC_DELTA, 'power', contrast=CONDITION_CONTRAST)]
        kill = [claim('After killing an enemy you generate $/10;359018s1 Runic Power every $t2 sec.',
                      '1 behaviour_metric_delta')]
        self.assertEqual(evidence_of(kill, verdicts)[0], [BEHAVIOUR])
        later = [claim('After 5 sec you generate Runic Power.', '1 behaviour_metric_delta')]
        self.assertEqual(evidence_of(later, verdicts)[0], [DATA])

    def test_a_modifier_readback_in_a_learned_contrast_stays_data(self):
        verdicts = [judged('1 e0 spell_modifier 2', PASSIVE_DELTA, 'spell_modifier')]
        clauses = [claim('Increases the damage of Reckoning by $s1%.', '1 e0 spell_modifier 2')]
        self.assertEqual(evidence_of(clauses, verdicts)[0], [DATA])

    def test_an_event_metric_of_a_metric_check_is_behaviour(self):
        verdicts = [judged('1 behaviour_metric_delta', BEHAVIOUR_METRIC_DELTA, 'owned_creature_count',
                           contrast=LEARNED_CONTRAST)]
        self.assertEqual(evidence_of([claim('summons a copy', '1 behaviour_metric_delta')], verdicts)[0],
                         [BEHAVIOUR])

    def test_an_outcome_check_of_round_ten_is_behaviour(self):
        clauses = [claim('acts on the target', '1 outcome')]
        for check in (BEHAVIOUR_ABSORB_PIERCE_RATIO, BEHAVIOUR_AGGRO_REDIRECT, BEHAVIOUR_EXPIRY, BEHAVIOUR_CAST_COMBAT,
                      BEHAVIOUR_CAST_CONDITION, BEHAVIOUR_CAST_GATE, BEHAVIOUR_CHARGE_RECHARGE, BEHAVIOUR_FIXED_COUNT,
                      BEHAVIOUR_HEAL_BLOCK, BEHAVIOUR_INTERNAL_COOLDOWN, BEHAVIOUR_METRIC_RATIO_DELTA,
                      BEHAVIOUR_MOUNT_GRANT, GAP_CLOSER_DISTANCE):
            with self.subTest(check=check):
                self.assertEqual(evidence_of(clauses, [judged('1 outcome', check)])[0], [BEHAVIOUR])

    def test_a_remaining_time_readback_after_a_cast_is_data(self):
        clauses = [claim('Applies Sacred Restraint for $102208d.', '1 readback')]
        self.assertEqual(evidence_of(clauses, [judged('1 readback', BEHAVIOUR_CAST_APPLIES_AURA)])[0], [DATA])
        with mock.patch.dict(EVIDENCE, {BEHAVIOUR_CAST_APPLIES_AURA: BEHAVIOUR}):
            self.assertNotEqual(evidence_of(clauses, [judged('1 readback', BEHAVIOUR_CAST_APPLIES_AURA)])[0],
                                [DATA])

    def test_an_expiry_pair_lifts_a_readback_clause_to_behaviour(self):
        clauses = [claim('Applies Sacred Restraint for $102208d.', '1 readback', '1 expiry')]
        verdicts = [judged('1 readback', BEHAVIOUR_CAST_APPLIES_AURA), judged('1 expiry', BEHAVIOUR_EXPIRY)]
        self.assertEqual(evidence_of(clauses, verdicts)[0], [BEHAVIOUR])
        unmeasured = [verdicts[0], judged('1 expiry', BEHAVIOUR_EXPIRY, status='unmeasured')]
        self.assertEqual(evidence_of(clauses, unmeasured)[0], [UNPROVEN])

    def test_a_party_stat_ratio_proves_behaviour_only_for_the_promised_stat(self):
        clauses = [claim('Increases the attack power of all party and raid members $s1%.', '1 party')]
        promised = judged('1 party', BEHAVIOUR_PARTY_STAT_RATIO, 'attack_power')
        probe = judged('1 party', BEHAVIOUR_PARTY_STAT_RATIO, 'spell_damage_done')
        proxy = judged('1 party', BEHAVIOUR_PARTY_STAT_RATIO, 'armor')
        self.assertEqual(evidence_of(clauses, [promised])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of(clauses, [probe])[0], [DATA])
        self.assertEqual(evidence_of(clauses, [proxy])[0], [DATA])

    def test_a_party_stat_ratio_without_its_metric_fails_the_run(self):
        with self.assertRaises(EvidenceError):
            evidence_of([claim('Increases attack power.', '1 party')], [judged('1 party', BEHAVIOUR_PARTY_STAT_RATIO)])

    def test_a_water_walk_read_after_the_cast_is_behaviour(self):
        verdicts = [judged('1 behaviour_aura_presence', BEHAVIOUR_METRIC_DELTA, 'water_walk')]
        clauses = [claim('and granting the ability to walk on water.', '1 behaviour_aura_presence')]
        self.assertEqual(evidence_of(clauses, verdicts)[0], [BEHAVIOUR])

    def test_seeded_wrong_class_of_a_round_ten_check_is_caught(self):
        clauses = [claim('Holds 2 charges.', '1 behaviour_charge_recharge')]
        verdicts = [judged('1 behaviour_charge_recharge', BEHAVIOUR_CHARGE_RECHARGE)]
        with mock.patch.dict(EVIDENCE, {BEHAVIOUR_CHARGE_RECHARGE: DATA}):
            self.assertEqual(evidence_of(clauses, verdicts)[0], [DATA])
        self.assertEqual(evidence_of(clauses, verdicts)[0], [BEHAVIOUR])

    def test_event_time_reads_of_a_metric_check_are_behaviour(self):
        label = '1 behaviour_metric_delta'
        clauses = [claim('Deals Holy damage every 3 sec.', label)]
        for metric in ('event_first_ms', 'event_interval_min_ms', 'event_interval_max_ms',
                       'event_interval_median_ms'):
            with self.subTest(metric=metric):
                self.assertEqual(METRIC_EVIDENCE[metric], EVENT)
                read = judged(label, BEHAVIOUR_METRIC_DELTA, metric, contrast=LEARNED_CONTRAST)
                self.assertEqual(evidence_of(clauses, [read])[0], [BEHAVIOUR])
                with mock.patch.dict(METRIC_EVIDENCE, {metric: READBACK}):
                    self.assertEqual(evidence_of(clauses, [read])[0], [DATA])

    def test_an_item_count_is_a_state_read_where_the_clause_promises_a_creation(self):
        label = '1 behaviour_metric_delta count'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'item_count', contrast=LEARNED_CONTRAST)
        self.assertEqual(METRIC_EVIDENCE['item_count'], STATE)
        self.assertEqual(evidence_of([claim('Create $s1 Bone Reliquaries', label)], [read])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('Shares a cooldown with similar effects.', label)], [read])[0], [DATA])

    def test_an_item_count_is_promised_by_a_brew(self):
        label = '1 behaviour_metric_delta items'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'item_count', contrast=LEARNED_CONTRAST)
        self.assertEqual(evidence_of([claim('Brews $s1 Black Lotus Bisque', label)], [read])[0], [BEHAVIOUR])

    def test_an_item_count_is_promised_by_a_receipt(self):
        label = '807849 behaviour_metric_delta keg_ally_ale'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'item_count', contrast=LEARNED_CONTRAST)
        promised = claim('Players in your party or raid may interact with it to receive $807850s1 tankards of '
                         'Thunderale.', label)
        self.assertEqual(evidence_of([promised], [read])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('Shares a cooldown with similar effects.', label)], [read])[0], [DATA])

    def test_a_root_state_is_promised_by_a_root(self):
        label = '1 behaviour_metric_delta root'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'rooted', contrast=LEARNED_CONTRAST)
        self.assertEqual(METRIC_EVIDENCE['rooted'], STATE)
        self.assertEqual(evidence_of([claim('Root yourself for 8 sec', label)], [read])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('Stuns the target for 8 sec', label)], [read])[0], [DATA])

    def test_a_distracted_state_is_promised_by_a_distraction(self):
        label = '1 behaviour_metric_delta distract'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'distracted', contrast=LEARNED_CONTRAST)
        self.assertEqual(METRIC_EVIDENCE['distracted'], STATE)
        self.assertEqual(evidence_of([claim('Distract enemies in target area with a faint whisper', label)],
                                     [read])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('Stuns the target for 8 sec', label)], [read])[0], [DATA])

    def test_a_loot_count_is_a_state_read_where_the_clause_promises_a_pocket_or_loot(self):
        label = '1 behaviour_metric_delta pick_pocket'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'loot_count', contrast=LEARNED_CONTRAST)
        self.assertEqual(METRIC_EVIDENCE['loot_count'], STATE)
        self.assertEqual(evidence_of([claim("Pick an enemy target's pocket.", label)], [read])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('Increases the loot you find.', label)], [read])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('Stuns the target for 4 sec.', label)], [read])[0], [DATA])
        unlearned = judged(label, BEHAVIOUR_METRIC_DELTA, 'loot_count')
        self.assertEqual(evidence_of([claim("Pick an enemy target's pocket.", label)], [unlearned])[0], [DATA])

    def test_a_loot_count_is_promised_by_opening_something_locked(self):
        label = '1 behaviour_metric_delta pick_lock'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'loot_count', contrast=LEARNED_CONTRAST)
        self.assertEqual(evidence_of([claim('Allows opening of locked chests and doors.', label)], [read])[0],
                         [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('Opens a portal to Dalaran.', label)], [read])[0], [DATA])
        self.assertEqual(evidence_of([claim('Your chests are locked.', label)], [read])[0], [DATA])

    def test_a_loot_count_is_promised_by_smashing_something_open(self):
        label = '1 behaviour_metric_delta smash_lock'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'loot_count', contrast=LEARNED_CONTRAST)
        smash = 'Target a locked chest or item to smash them open!'
        self.assertEqual(evidence_of([claim(smash, label)], [read])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('Smash the target for 50% weapon damage.', label)], [read])[0], [DATA])
        self.assertEqual(evidence_of([claim('Smash the target, opening a wound.', label)], [read])[0], [DATA])
        unlearned = judged(label, BEHAVIOUR_METRIC_DELTA, 'loot_count')
        self.assertEqual(evidence_of([claim(smash, label)], [unlearned])[0], [DATA])

    def test_an_honor_gain_is_promised_by_its_honor_words(self):
        label = '1 behaviour_metric_delta honor_gain'
        self.assertEqual(METRIC_EVIDENCE['honor_points'], STATE)
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'honor_points', contrast=OWN_CAST_CONTRAST)
        self.assertEqual(evidence_of([claim('and gain $s2% increased honor.', label)], [read])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('Deals 50 Fire damage.', label)], [read])[0], [DATA])
        uncontrasted = judged(label, BEHAVIOUR_METRIC_DELTA, 'honor_points')
        self.assertEqual(evidence_of([claim('and gain $s2% increased honor.', label)], [uncontrasted])[0], [DATA])

    def test_mutant_a_loot_count_without_its_row_fails_the_coverage_run(self):
        label = '1 behaviour_metric_delta pick_pocket'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'loot_count', contrast=LEARNED_CONTRAST)
        rows = {metric: kind for metric, kind in METRIC_EVIDENCE.items() if metric != 'loot_count'}
        with mock.patch.dict(METRIC_EVIDENCE, rows, clear=True), \
                self.assertRaisesRegex(EvidenceError, "metric 'loot_count' has no evidence class"):
            evidence_of([claim("Pick an enemy target's pocket.", label)], [read])

    def test_a_carried_aura_count_is_promised_by_an_empowerment(self):
        label = '1 behaviour_metric_delta empowerment'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'carried_aura_count', contrast=LEARNED_CONTRAST)
        self.assertEqual(METRIC_EVIDENCE['carried_aura_count'], STATE)
        self.assertEqual(evidence_of([claim('now applies a random empowerment to the target ally.', label)],
                                     [read])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('Heals the target ally.', label)], [read])[0], [DATA])

    def test_a_carried_aura_count_is_promised_by_a_steal(self):
        label = '1 behaviour_metric_delta stolen_effects'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'carried_aura_count', contrast=LEARNED_CONTRAST)
        stolen = 'Increases the amount of beneficial magic effects stolen by your Consume Magic by $s1.'
        self.assertEqual(evidence_of([claim(stolen, label)], [read])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('Steal $s1 beneficial magic effect.', label)], [read])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('Enter stealth for 10 sec.', label)], [read])[0], [DATA])
        unlearned = judged(label, BEHAVIOUR_METRIC_DELTA, 'carried_aura_count')
        self.assertEqual(evidence_of([claim(stolen, label)], [unlearned])[0], [DATA])
        with mock.patch.dict(STATE_PROMISES, {'carried_aura_count': r'empower\w*'}):
            self.assertEqual(evidence_of([claim(stolen, label)], [read])[0], [DATA])
        stealing = judged(label, BEHAVIOUR_METRIC_DELTA, 'item_count', contrast=LEARNED_CONTRAST)
        self.assertEqual(evidence_of([claim(stolen, label)], [stealing])[0], [DATA])

    def test_a_cast_state_is_a_state_read_where_the_clause_promises_a_cast(self):
        label = '1 behaviour_metric_delta instant'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'casting', contrast=LEARNED_CONTRAST)
        self.assertEqual(METRIC_EVIDENCE['casting'], STATE)
        self.assertEqual(evidence_of([claim('this spell is instant cast.', label)], [read])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('Only affects Humanoids.', label)], [read])[0], [DATA])

    def test_a_cast_state_is_a_state_read_where_the_clause_promises_an_interrupt(self):
        label = '547214 behaviour_metric_delta interrupted'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'casting', contrast=LEARNED_CONTRAST)
        interrupt = 'and causes Horusath Blast to interrupt the target for $547217d.'
        self.assertEqual(evidence_of([claim(interrupt, label)], [read])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('and causes Horusath Blast to stun the target.', label)], [read])[0],
                         [DATA])
        unlearned = judged(label, BEHAVIOUR_METRIC_DELTA, 'casting')
        self.assertEqual(evidence_of([claim(interrupt, label)], [unlearned])[0], [DATA])

    def test_a_school_lockout_is_a_state_read_where_the_clause_promises_an_interrupt(self):
        label = '547214 behaviour_metric_delta lockout_held'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'school_prohibited', contrast=LEARNED_CONTRAST)
        interrupt = 'and causes Horusath Blast to interrupt the target for $547217d.'
        self.assertEqual(METRIC_EVIDENCE['school_prohibited'], STATE)
        self.assertEqual(evidence_of([claim(interrupt, label)], [read])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('locks out that school of magic.', label)], [read])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('Increases the mana restored by $s1%', label)], [read])[0], [DATA])
        unlearned = judged(label, BEHAVIOUR_METRIC_DELTA, 'school_prohibited')
        self.assertEqual(evidence_of([claim('for $547217d', label)], [unlearned])[0], [DATA])
        self.assertEqual(evidence_of([claim(interrupt, label)], [unlearned])[0], [DATA])
        with mock.patch.dict(METRIC_EVIDENCE, {'school_prohibited': READBACK}):
            self.assertEqual(evidence_of([claim(interrupt, label)], [read])[0], [DATA])
            self.assertEqual(evidence_of([claim('for $547217d', label)], [read])[0], [DATA])

    def test_a_school_lockout_duration_claim_is_promised_by_its_stated_duration(self):
        label = '547214 behaviour_metric_delta lockout_held'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'school_prohibited', contrast=LEARNED_CONTRAST)
        self.assertEqual(evidence_of([claim('for $547217d', label)], [read])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('for $d.', label)], [read])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('for $s1 sec.', label)], [read])[0], [DATA])
        cast = judged(label, BEHAVIOUR_METRIC_DELTA, 'casting', contrast=LEARNED_CONTRAST)
        self.assertEqual(evidence_of([claim('for $547217d', label)], [cast])[0], [DATA])
        with mock.patch.dict(STATE_PROMISES, {'school_prohibited': r'interrupt\w*|lock(?:s|ed|ing)? out|lockout'}):
            self.assertEqual(evidence_of([claim('for $547217d', label)], [read])[0], [DATA])

    def test_a_cast_state_is_a_state_read_where_the_clause_promises_haste(self):
        label = '1 behaviour_metric_delta cast_done'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'casting', contrast=LEARNED_CONTRAST)
        self.assertEqual(evidence_of([claim('increases your haste by 5%.', label)], [read])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('increases your armor by 5%.', label)], [read])[0], [DATA])
        unlearned = judged(label, BEHAVIOUR_METRIC_DELTA, 'casting')
        self.assertEqual(evidence_of([claim('increases your haste by 5%.', label)], [unlearned])[0], [DATA])
        with mock.patch.dict(METRIC_EVIDENCE, {'casting': READBACK}):
            self.assertEqual(evidence_of([claim('increases your haste by 5%.', label)], [read])[0], [DATA])
        self.assertEqual(evidence_of([claim('banishing them, preventing all actions', label)], [read])[0], [BEHAVIOUR])

    def test_a_state_read_after_the_spells_own_cast_counts_where_the_clause_promises_it(self):
        label = '1 behaviour_metric_delta pushback_held'
        clause = [claim('reduces the pushback suffered from damaging attacks while casting by 50%', label)]
        own = judged(label, BEHAVIOUR_METRIC_DELTA, 'casting', contrast='own_cast')
        self.assertEqual(evidence_of(clause, [own])[0], [BEHAVIOUR])
        condition = judged(label, BEHAVIOUR_METRIC_DELTA, 'casting', contrast='condition')
        self.assertEqual(evidence_of(clause, [condition])[0], [DATA])
        self.assertEqual(evidence_of([claim('Summon an Icebound Champion', label)], [own])[0], [DATA])

    def test_a_distance_is_a_state_read_where_the_clause_promises_a_pull(self):
        label = '1 behaviour_metric_delta hook_pull'
        clause = [claim('Command your Abominations to hook an enemy to their location', label)]
        self.assertEqual(METRIC_EVIDENCE['distance_2d'], STATE)
        learned = judged(label, BEHAVIOUR_METRIC_DELTA, 'distance_2d', contrast=LEARNED_CONTRAST)
        self.assertEqual(evidence_of(clause, [learned])[0], [BEHAVIOUR])
        condition = judged(label, BEHAVIOUR_METRIC_DELTA, 'distance_2d', contrast='condition')
        self.assertEqual(evidence_of(clause, [condition])[0], [DATA])
        self.assertEqual(evidence_of([claim('Raise an Abomination', label)], [learned])[0], [DATA])
        with mock.patch.dict(METRIC_EVIDENCE, {'distance_2d': READBACK}):
            self.assertEqual(evidence_of(clause, [learned])[0], [DATA])

    def test_a_distance_is_a_state_read_where_the_clause_promises_a_knock_back(self):
        label = '800501 behaviour_metric_delta knock_late'
        learned = judged(label, BEHAVIOUR_METRIC_DELTA, 'distance_2d', contrast=LEARNED_CONTRAST)
        for words in ('After $d, you knock back all nearby enemies a great distance.',
                      'Knocks enemies back a great distance', 'dealing 10 Physical damage and knocking them back.',
                      'Your next Bolt will knock your enemy back.', 'Your Bolt gains a knockback.'):
            with self.subTest(words=words):
                self.assertEqual(evidence_of([claim(words, label)], [learned])[0], [BEHAVIOUR])
        for words in ('Knock an enemy out, incapacitating them for $706762d',
                      'Reduces the cooldown of Knockout by 5 sec.',
                      'and knocking them off their mounts, making them unable to mount again for $d.',
                      'that knocks all enemies to the side'):
            with self.subTest(words=words):
                self.assertEqual(evidence_of([claim(words, label)], [learned])[0], [DATA])
        condition = judged(label, BEHAVIOUR_METRIC_DELTA, 'distance_2d', contrast='condition')
        self.assertEqual(evidence_of([claim('After $d, you knock back all nearby enemies.', label)], [condition])[0],
                         [DATA])

    def test_a_distance_is_a_state_read_where_the_clause_promises_a_knock_away(self):
        label = '801838 behaviour_metric_delta knockback'
        learned = judged(label, BEHAVIOUR_METRIC_DELTA, 'distance_2d', contrast=LEARNED_CONTRAST)
        for words in ('Create a mighty gust of wind that knocks away all nearby enemies.',
                      'knocking nearby enemies away'):
            with self.subTest(words=words):
                self.assertEqual(evidence_of([claim(words, label)], [learned])[0], [BEHAVIOUR])
        for words in ('Create a mighty gust of wind that blows away all nearby enemies.',
                      'Your attacks wear away the armor of your target.'):
            with self.subTest(words=words):
                self.assertEqual(evidence_of([claim(words, label)], [learned])[0], [DATA])

    def test_a_distance_is_a_state_read_where_the_clause_promises_a_drag(self):
        label = '803185 behaviour_metric_delta drag_control'
        own = judged(label, BEHAVIOUR_METRIC_DELTA, 'distance_2d', contrast=OWN_CAST_CONTRAST)
        for words in ('Enemies that cannot be stunned or rooted cannot be dragged.',
                      'Lock an enemy down with magical chains, stunning them and dragging them with you for $d.',
                      'Your chains drag the enemy to you.', 'Each strike drags its target 3 yards.'):
            with self.subTest(words=words):
                self.assertEqual(evidence_of([claim(words, label)], [own])[0], [BEHAVIOUR])
        for words in ('Increases your damage against Beasts and Dragonkin by $s1%',
                      'Your War Falcons and Dragonhawks now grant you a stack of Coordination.',
                      'Lock an enemy down with magical chains, stunning them for $d.'):
            with self.subTest(words=words):
                self.assertEqual(evidence_of([claim(words, label)], [own])[0], [DATA])
        condition = judged(label, BEHAVIOUR_METRIC_DELTA, 'distance_2d', contrast='condition')
        self.assertEqual(evidence_of([claim('Enemies that cannot be stunned or rooted cannot be dragged.', label)],
                                     [condition])[0], [DATA])
        with mock.patch.dict(STATE_PROMISES, {'distance_2d': r'location|hook\w*|pull\w*'}):
            self.assertEqual(evidence_of([claim('Your chains drag the enemy to you.', label)], [own])[0], [DATA])

    def test_a_minion_maximum_health_is_a_state_read_where_the_clause_promises_it(self):
        label = '1 behaviour_metric_delta'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'owned_creature_max_health', contrast=LEARNED_CONTRAST)
        self.assertEqual(METRIC_EVIDENCE['owned_creature_max_health'], STATE)
        self.assertEqual(evidence_of([claim('the maximum health of your summons by 5%', label)], [read])[0],
                         [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('The tentacle gains health based on your Stamina.', label)], [read])[0],
                         [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('Raise a Ghoul', label)], [read])[0], [DATA])

    def test_a_power_read_counts_where_the_clause_states_a_cost(self):
        label = '1 behaviour_metric_delta'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'power', contrast=LEARNED_CONTRAST)
        self.assertEqual(evidence_of([claim('Reduces the cost of all Raises by 20%', label)], [read])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('reducing their resource costs by $s1%.', label)], [read])[0],
                         [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('Raise a Ghoul', label)], [read])[0], [DATA])

    def test_a_cast_count_proves_only_a_clause_that_states_a_cast(self):
        label = '1 behaviour_metric_delta'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'spell_go_count', contrast=LEARNED_CONTRAST)
        self.assertEqual(evidence_of([claim('Command: Unleash a powerful attack', label)], [read])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('dealing Weapon Damage plus 100 to all enemies', label)], [read])[0],
                         [DATA])

    def test_minion_casts_and_swings_are_event_reads(self):
        label = '1 behaviour_metric_delta'
        clauses = [claim('your Undead minions are guaranteed to critically strike', label)]
        for metric in ('pet_melee_crits', 'pet_melee_plain_count', 'pet_melee_hits', 'pet_melee_blocked'):
            with self.subTest(metric=metric):
                self.assertEqual(METRIC_EVIDENCE[metric], EVENT)
                read = judged(label, BEHAVIOUR_METRIC_DELTA, metric, contrast=LEARNED_CONTRAST)
                self.assertEqual(evidence_of(clauses, [read])[0], [BEHAVIOUR])

    def test_a_damage_taken_probe_without_a_hit_is_a_readback(self):
        label = '1 behaviour_metric_delta damage_taken'
        clauses = [claim('reduces damage taken by an additional 5% per copy', label)]
        for metric in ('melee_damage_taken', 'spell_damage_taken'):
            with self.subTest(metric=metric):
                self.assertEqual(METRIC_EVIDENCE[metric], READBACK)
                read = judged(label, BEHAVIOUR_METRIC_DELTA, metric, contrast=LEARNED_CONTRAST)
                self.assertEqual(evidence_of(clauses, [read])[0], [DATA])
        self.assertEqual(METRIC_EVIDENCE['spell_absorb_total'], EVENT)

    def test_the_armor_and_script_melee_probes_are_readbacks(self):
        label = '1 behaviour_metric_delta probe'
        cases = {'armor_reduced_damage': "Glorious Execution ignores 25% of the target's armor",
                 'script_melee_damage_dealt': 'increases your melee damage done by 10%'}
        self.assertEqual(METRIC_EVIDENCE['spell_done_crit_chance_scripted'], READBACK)
        for metric, text in cases.items():
            with self.subTest(metric=metric):
                self.assertEqual(METRIC_EVIDENCE[metric], READBACK)
                self.assertNotIn(metric, CONTRAST_PROOF)
                clauses = [claim(text, label)]
                read = judged(label, BEHAVIOUR_METRIC_DELTA, metric, contrast=LEARNED_CONTRAST)
                self.assertEqual(evidence_of(clauses, [read])[0], [DATA])
                with mock.patch.dict(METRIC_EVIDENCE, {metric: EVENT}):
                    self.assertEqual(evidence_of(clauses, [read])[0], [BEHAVIOUR])
                unclassed = {key: kind for key, kind in METRIC_EVIDENCE.items() if key != metric}
                with mock.patch.dict(METRIC_EVIDENCE, unclassed, clear=True), self.assertRaises(EvidenceError):
                    evidence_of(clauses, [read])

    def test_a_block_value_is_a_state_read_where_the_clause_promises_block_value(self):
        label = '1 behaviour_metric_delta block_value'
        metric = 'block_value'
        self.assertEqual(METRIC_EVIDENCE[metric], STATE)
        promised = [claim('Increases your shield block value by 30%', label)]
        unpromised = [claim('Increases your Holy damage by 5%', label)]
        chance = [claim('Increases your chance to block by 5%', label)]
        learned = judged(label, BEHAVIOUR_METRIC_DELTA, metric, contrast=LEARNED_CONTRAST)
        self.assertEqual(evidence_of(promised, [learned])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of(unpromised, [learned])[0], [DATA])
        self.assertEqual(evidence_of(chance, [learned])[0], [DATA])
        self.assertEqual(evidence_of(promised, [judged(label, BEHAVIOUR_METRIC_DELTA, metric)])[0], [DATA])
        with mock.patch.dict(METRIC_EVIDENCE, {metric: READBACK}):
            self.assertEqual(evidence_of(promised, [learned])[0], [DATA])
        unclassed = {key: kind for key, kind in METRIC_EVIDENCE.items() if key != metric}
        with mock.patch.dict(METRIC_EVIDENCE, unclassed, clear=True), self.assertRaises(EvidenceError):
            evidence_of(promised, [learned])

    def test_a_threat_read_counts_only_where_the_clause_promises_threat(self):
        label = '1 behaviour_metric_delta'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'threat', contrast=LEARNED_CONTRAST)
        self.assertEqual(METRIC_EVIDENCE['threat'], STATE)
        self.assertEqual(evidence_of([claim('dealing High Threat Holy damage', label)], [read])[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([claim('dealing Holy damage', label)], [read])[0], [DATA])

    def test_a_linked_label_takes_the_evidence_of_what_checks_it(self):
        linked = verdict('1 e0 passive', 'closed', 1, 'conformance-templar-passive-1', 'unmodelled',
                         f'checked by "{ARGENT_BLADE} hit_mean" (status ok)')
        clauses = [claim('deals damage', '1 e0 passive')]
        self.assertEqual(evidence_of(clauses, [linked, hit(ARGENT_BLADE)])[0], [BEHAVIOUR])
        readback = replace(linked, explanation=f'checked by "{ARGENT_BLADE} effect_value #0" (status ok)')
        self.assertEqual(evidence_of(clauses, [readback, value(ARGENT_BLADE)])[0], [DATA])

    def test_a_check_closed_by_rule_is_data(self):
        closed = verdict(f'{ARGENT_BLADE} hit_mean', 'closed', ARGENT_BLADE, 'conformance-templar-hit-1', 'hit_mean',
                         'closed: cosmetic')
        self.assertEqual(evidence_of([claim('deals damage', f'{ARGENT_BLADE} hit_mean')], [closed])[0], [DATA])

    def test_an_unknown_check_fails_the_run(self):
        with self.assertRaisesRegex(EvidenceError, 'behaviour_not_in_the_table'):
            clause_coverage([], [judged('1 behaviour_not_in_the_table', 'behaviour_not_in_the_table')], BUILD)

    def test_a_metric_check_without_its_metric_fails(self):
        with self.assertRaisesRegex(EvidenceError, 'no observed metric'):
            clause_coverage([claim('x', '1 e0 armor')], [judged('1 e0 armor', PASSIVE_DELTA)], BUILD)

    def test_an_unknown_metric_fails(self):
        with self.assertRaisesRegex(EvidenceError, 'quest_status'):
            clause_coverage([claim('x', '1 e0 q')], [judged('1 e0 q', PASSIVE_DELTA, 'quest_status')], BUILD)

    def test_seeded_wrong_evidence_class_is_caught(self):
        with mock.patch.dict(EVIDENCE, {'effect_value': BEHAVIOUR}):
            statuses, _ = evidence_of([claim('x', f'{ARGENT_BLADE} effect_value #0')], [value(ARGENT_BLADE)])
        self.assertNotEqual(statuses, [DATA])
        self.assertEqual(evidence_of([claim('x', f'{ARGENT_BLADE} effect_value #0')], [value(ARGENT_BLADE)])[0],
                         [DATA])


def consumed(label, result=CONSUMED, build=BUILD):
    return Consumption(label, K3, ARGENT_BLADE, 0, build, 'k3.json', result)


class ConsumptionTest(unittest.TestCase):
    READBACK = f'{ARGENT_BLADE} effect_value #0'

    def coverage(self, rows, status='ok'):
        return clause_coverage([claim('deals extra damage', self.READBACK)], [value(ARGENT_BLADE, status)], BUILD,
                               rows)

    def test_a_consumed_k3_row_of_the_same_build_promotes_a_readback_to_behaviour(self):
        result = self.coverage([consumed(self.READBACK)])
        self.assertEqual(([status for _, status in result.evidence], result.behaviour), ([BEHAVIOUR], 1))
        self.assertEqual(result.promoted, {self.READBACK})
        self.assertIn('readbacks promoted by a K3 consumption row (the acting reading moved under a server '
                      'mutant): 1', clause_coverage_lines(result))

    def test_seeded_row_of_another_build_promotes_nothing(self):
        result = self.coverage([consumed(self.READBACK, build=OTHER_BUILD)])
        self.assertEqual([status for _, status in result.evidence], [DATA])

    def test_a_not_consumed_row_keeps_the_readback_data_and_is_listed(self):
        result = self.coverage([consumed(self.READBACK, NOT_CONSUMED)])
        self.assertEqual(([status for _, status in result.evidence], result.not_consumed), ([DATA], {self.READBACK}))

    def test_one_not_consumed_row_outranks_a_consumed_row_of_the_same_label(self):
        result = self.coverage([consumed(self.READBACK), consumed(self.READBACK, NOT_CONSUMED)])
        self.assertEqual([status for _, status in result.evidence], [DATA])

    def test_a_consumed_row_never_proves_an_alerting_readback(self):
        result = self.coverage([consumed(self.READBACK)], 'alert')
        self.assertEqual([status for _, status in result.evidence], [UNPROVEN])

    def test_acting_observations_exclude_readbacks_and_data_only_reads(self):
        self.assertTrue(acting(hit(ARGENT_BLADE)))
        self.assertFalse(acting(value(ARGENT_BLADE)))
        self.assertFalse(acting(judged('1 e0 armor', PASSIVE_DELTA, 'armor', **{DATA_ONLY: 'floor'})))
        self.assertFalse(acting(hit(ARGENT_BLADE, 'alert')))

    def test_the_client_visible_set_acts_where_the_detection_predicate_is_a_readback(self):
        self.assertTrue(acting(judged('300513 behaviour_detection client stealth revealed', BEHAVIOUR_METRIC_DELTA,
                                      'nearby_creature_at_client')))
        self.assertFalse(acting(judged('300513 behaviour_detection stealth revealed', BEHAVIOUR_METRIC_DELTA,
                                       'can_detect')))

    def test_cross_class_guard_consumption_files_are_not_class_files(self):
        self.assertEqual(ledger_consumption_path(CLASSES_DIR / 'templar_clauses.json'),
                         CLASSES_DIR / 'templar_consumption.json')
        self.assertNotIn(CLASSES_DIR / 'templar_consumption.json', class_file_paths())


class EvidenceTablesTest(unittest.TestCase):
    def defined_checks(self) -> set[str]:
        found = set()
        for name in CODE_MODULES:
            tree = ast.parse((Path(__file__).parent / name).read_text(encoding='utf-8'))
            for node in ast.walk(tree):
                if isinstance(node, ast.Assign) and len(node.targets) == 1 and isinstance(node.targets[0], ast.Name):
                    target = node.targets[0].id
                    if target.endswith('_CHECK') or (target.startswith('BEHAVIOUR_') and target != 'BEHAVIOUR_CHECKS'):
                        if isinstance(node.value, ast.Constant) and isinstance(node.value.value, str):
                            found.add(node.value.value)
        return found

    def test_every_check_the_package_defines_has_an_evidence_class(self):
        from hits import HIT_CHECKS
        from stack import STACK_CHECKS
        from values import CHECKS
        checks = self.defined_checks() | set(HIT_CHECKS) | set(STACK_CHECKS) | set(CHECKS)
        self.assertGreater(len(checks), 40)
        self.assertEqual(sorted(checks - EVIDENCE.keys()), [])

    def unclassed_metrics(self, evidence: dict[str, str]) -> dict[str, list[str]]:
        unclassed = {}
        for path in class_file_paths():
            class_file = load_class_file(json.loads(path.read_text(encoding='utf-8'))['class_id'])
            metrics = {entry.get('metric') or entry.get('observe', {}).get('metric')
                       for entry in class_file.get('behaviours', [])} - {None}
            metrics |= {entry['observe_metric'] for entry in class_file.get('triggers', [])
                        if 'observe_metric' in entry}
            if missing := sorted(metrics - evidence.keys()):
                unclassed[path.name] = missing
        return unclassed

    def test_cross_class_guard_every_metric_of_the_class_checks_has_an_evidence_class(self):
        self.assertEqual(self.unclassed_metrics(metric_evidence()), {})

    def test_the_witch_hunter_taken_crit_read_without_its_evidence_row_is_found(self):
        seeded = {metric: kind for metric, kind in metric_evidence().items() if metric != 'spell_taken_crit_chance'}
        self.assertEqual(self.unclassed_metrics(seeded)['witch_hunter.json'], ['spell_taken_crit_chance'])

    def test_cross_class_guard_a_metric_without_its_evidence_row_is_found(self):
        seeded = {metric: kind for metric, kind in metric_evidence().items() if metric != 'owned_creature_distance_2d'}
        self.assertEqual(self.unclassed_metrics(seeded), {'necromancer.json': ['owned_creature_distance_2d'],
                                                          'ranger.json': ['owned_creature_distance_2d'],
                                                          'witch_doctor.json': ['owned_creature_distance_2d']})

    def test_cross_class_guard_the_sun_cleric_lockout_read_without_its_evidence_row_is_found(self):
        seeded = {metric: kind for metric, kind in metric_evidence().items() if metric != 'school_prohibited'}
        found = self.unclassed_metrics(seeded)
        self.assertIn('sun_cleric.json', found)
        self.assertEqual({tuple(metrics) for metrics in found.values()}, {('school_prohibited',)})

    @unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
    def test_cross_class_guard_every_metric_classed_expectation_of_the_class_files_carries_its_metric(self):
        from behaviours import behaviour_scenario
        for path in class_file_paths():
            class_file = load_class_file(json.loads(path.read_text(encoding='utf-8'))['class_id'])
            unstamped = [expectation.label for entry in class_file.get('behaviours', [])
                         for expectations in (behaviour_scenario(class_file, entry)[1],)
                         for expectation in expectations
                         if EVIDENCE[expectation.check] == BY_METRIC
                         and observed(expectation).get('metric') not in metric_evidence()]
            self.assertEqual(unstamped, [], path.name)

    def test_cross_class_guard_every_streamed_spell_in_the_class_ledgers_names_text_source(self):
        streamed = frozenset(streamed_texts())
        ledger_paths = sorted(CLASSES_DIR.glob('*_clauses.json'))
        self.assertTrue(ledger_paths)
        for path in ledger_paths:
            with self.subTest(ledger=path.name):
                require_text_sources(load_clauses(path), streamed)
        sample = next(entry for path in ledger_paths for entry in load_clauses(path)
                      if entry.get('spell') in streamed)
        without_source = {key: value for key, value in sample.items() if key != 'text_source'}
        with self.assertRaisesRegex(EvidenceError, 'text_source'):
            require_text_sources([without_source], streamed)

    def test_the_summon_remaining_lifetime_is_a_state_read_promised_by_a_lasting_duration(self):
        self.assertEqual(METRIC_EVIDENCE['owned_creature_remaining_ms'], STATE)
        words = STATE_PROMISES['owned_creature_remaining_ms']
        self.assertRegex('Your Pavise now lasts $/1000;s2 additional sec', rf'(?i)\b(?:{words})\b')
        self.assertNotRegex('Summons a Pavise.', rf'(?i)\b(?:{words})\b')

    def test_forced_forward_is_a_state_read_promised_by_roll_or_forced_forward_text(self):
        self.assertEqual(METRIC_EVIDENCE['forced_forward'], STATE)
        words = STATE_PROMISES['forced_forward']
        for text in ('For 4 sec, you roll forward at 100% increased movement speed',
                     'forces you forward across the ground', 'forced to move forward',
                     'forcing the target forward', 'target moves forward', 'and forcing players to move.'):
            with self.subTest(text=text):
                self.assertRegex(text, rf'(?i)\b(?:{words})\b')
        for text in ('Increases movement speed by 50%.', 'Leaps to a target location.', 'Deals 200 Physical damage.',
                     'Unleashes a force of nature that charges forward.',
                     'Forces the target to attack you while you leap forward.'):
            with self.subTest(text=text):
                self.assertNotRegex(text, rf'(?i)\b(?:{words})\b')
        ok = Verdict('500692 behaviour_metric_delta roll', 'ok', 1.0, 1.0, 1.0, 1.0, '', 's', 500692, 500692,
                     BEHAVIOUR_METRIC_DELTA, build=BUILD, detail={'metric': 'forced_forward', 'contrast': 'learned'})
        for text in ('you roll forward at 100% increased movement speed', 'forces you forward'):
            with self.subTest(positive=text):
                self.assertEqual(evidence_of([claim(text, ok.label, spell=500692)], [ok])[0], [BEHAVIOUR])
        for text in ('Increases movement speed by 100%.', 'Unleashes a force of nature that charges forward.',
                     'Forces the target to attack you while you leap forward.'):
            with self.subTest(negative=text):
                self.assertEqual(evidence_of([claim(text, ok.label, spell=500692)], [ok])[0], [DATA])

    def test_every_state_metric_names_its_promise(self):
        states = {metric for metric, kind in METRIC_EVIDENCE.items() if kind == STATE}
        self.assertEqual(states, set(STATE_PROMISES) - {metric for metric in CONTRAST_PROOF if metric not in states})

    def test_a_promise_beyond_the_state_metrics_gates_a_contrast_proof(self):
        states = {metric for metric, kind in METRIC_EVIDENCE.items() if kind == STATE}
        self.assertEqual({metric for metric in STATE_PROMISES if metric not in states},
                         {'spell_done_crit_chance', 'spell_done_crit_chance_scripted', 'spell_taken_crit_chance',
                          'spell_hit_bonus_taken', 'critical_block_chance', 'aura_crit_chance'})
        self.assertEqual(METRIC_EVIDENCE['critical_block_chance'], READBACK)
        self.assertEqual(METRIC_EVIDENCE['aura_crit_chance'], READBACK)
        self.assertEqual(METRIC_EVIDENCE['spell_done_crit_chance'], READBACK)
        self.assertEqual(METRIC_EVIDENCE['spell_done_crit_chance_scripted'], READBACK)
        self.assertEqual(METRIC_EVIDENCE['spell_taken_crit_chance'], READBACK)
        self.assertEqual(METRIC_EVIDENCE['spell_hit_bonus_taken'], READBACK)
        self.assertEqual(METRIC_EVIDENCE['aura'], EVENT)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class WitchingBoltTakenCritTest(unittest.TestCase):
    GAINS = {'undead': (201, 520217, 25), 'demon': (416, 520217, 25), 'humanoid': (6, 520217, 0),
             'other_spell': (201, 802258, 0)}

    def built(self, suffix: str):
        from behaviours import behaviour_scenario
        class_file = load_class_file(15)
        [entry] = [entry for entry in class_file['behaviours']
                   if entry['spell'] == 680322 and entry.get('label_suffix') == suffix]
        scenario, [expectation] = behaviour_scenario(class_file, entry)
        return scenario, expectation

    def judged(self, expectation, before: float, after: float) -> str:
        from test_behaviours import FakeRun, base_verdict
        refreshed = dict.fromkeys(expectation.model['crit_field_refresh']['labels'], 5.0)
        values = {expectation.model['before_label']: before, expectation.model['after_label']: after, **refreshed}
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation).status

    def test_each_arm_reads_the_taken_crit_of_its_spell_at_its_creature_around_the_learn(self):
        for suffix, (entry, spell, gain) in self.GAINS.items():
            with self.subTest(suffix=suffix):
                scenario, expectation = self.built(suffix)
                self.assertEqual(expectation.label, f'680322 behaviour_metric_delta {suffix}')
                self.assertEqual(scenario['creatures'][0]['entry'], entry)
                reads = [step for step in scenario['steps'] if step.get('metric') == 'spell_taken_crit_chance']
                self.assertEqual([(read['spell'], read['target']) for read in reads], [(spell, 'dummy')] * 2)
                learn = scenario['steps'].index({'action': 'learn', 'actor': 'caster', 'spell': 680322})
                self.assertLess(scenario['steps'].index(reads[0]), learn)
                self.assertLess(learn, scenario['steps'].index(reads[1]))
                self.assertEqual(expectation.model['expected_gain'], gain)

    def test_the_stated_gain_passes_and_a_rule_that_ignores_the_creature_type_or_the_class_mask_alerts(self):
        for suffix, (_, _, gain) in self.GAINS.items():
            with self.subTest(suffix=suffix):
                _, expectation = self.built(suffix)
                self.assertEqual(self.judged(expectation, 12.5, 12.5 + gain), 'ok')
                self.assertEqual(self.judged(expectation, 12.5, 12.5 + 25 - gain), 'alert')
                self.assertEqual(self.judged(expectation, 12.5, 12.5 + gain + 0.02), 'alert')


class ContrastProofTest(unittest.TestCase):
    LABEL = '1 behaviour_metric_delta'

    def evidence(self, text, metric, **detail):
        return evidence_of([claim(text, self.LABEL)], [judged(self.LABEL, BEHAVIOUR_METRIC_DELTA, metric, **detail)])[0]

    ROW = 'Increases the Frost critical strike chance of you and your summons by $s2%.'

    def row_evidence(self, row, metric, **detail):
        clauses = [declared(row, ('Increases the Frost critical strike chance of you', 'x'),
                            ('and your summons by $s2%', self.LABEL))]
        verdicts = [judged(self.LABEL, BEHAVIOUR_METRIC_DELTA, metric, **detail),
                    judged('x', BEHAVIOUR_METRIC_DELTA, 'armor', contrast=LEARNED_CONTRAST)]
        return evidence_of(clauses, verdicts)[1].claim_evidence[0][1]

    def test_a_summon_crit_read_proves_a_split_claim_with_its_row_words_only_with_the_learned_contrast(self):
        for metric in ('owned_creature_spell_crit_chance', 'owned_creature_school_spell_crit_chance'):
            self.assertEqual(self.row_evidence(self.ROW, metric, contrast=LEARNED_CONTRAST), BEHAVIOUR)
            self.assertEqual(self.row_evidence(self.ROW, metric, contrast=CONDITION_CONTRAST), DATA)
            self.assertEqual(self.row_evidence(self.ROW, metric), DATA)

    def test_a_summon_crit_read_does_not_prove_a_row_that_does_not_promise_crit(self):
        self.assertEqual(self.row_evidence('Increases the range of your Rime spells by $s1 yds',
                                           'owned_creature_spell_crit_chance', contrast=LEARNED_CONTRAST), DATA)

    def test_an_enemy_player_duration_read_proves_its_claim_only_with_the_learned_contrast(self):
        text = '(8 sec vs players).'
        self.assertEqual(self.evidence(text, 'enemy_player_aura_duration_ms', contrast=LEARNED_CONTRAST), [BEHAVIOUR])
        self.assertEqual(self.evidence(text, 'enemy_player_aura_duration_ms', contrast=CONDITION_CONTRAST), [DATA])
        self.assertEqual(self.evidence(text, 'aura_duration_ms', contrast=LEARNED_CONTRAST), [DATA])

    def test_a_spell_crit_read_proves_a_crit_chance_claim_only_with_the_learned_contrast(self):
        crit = 'Increases the critical strike chance of Shadowblast by 25%.'
        self.assertEqual(self.evidence(crit, 'spell_done_crit_chance', contrast=LEARNED_CONTRAST), [BEHAVIOUR])
        self.assertEqual(self.evidence(crit, 'spell_done_crit_chance', contrast=CONDITION_CONTRAST), [DATA])
        self.assertEqual(self.evidence(crit, 'spell_done_crit_chance'), [DATA])

    def test_a_taken_crit_read_proves_a_crit_chance_claim_only_with_the_learned_contrast(self):
        crit = 'Increases the critical strike chance of Damnation against Undead and Demons by $s1%.'
        self.assertEqual(STATE_PROMISES['spell_taken_crit_chance'], STATE_PROMISES['spell_done_crit_chance'])
        self.assertEqual(CONTRAST_PROOF['spell_taken_crit_chance'], LEARNED_CONTRAST)
        self.assertEqual(self.evidence(crit, 'spell_taken_crit_chance', contrast=LEARNED_CONTRAST), [BEHAVIOUR])
        self.assertEqual(self.evidence(crit, 'spell_taken_crit_chance', contrast=CONDITION_CONTRAST), [DATA])
        self.assertEqual(self.evidence(crit, 'spell_taken_crit_chance'), [DATA])

    def test_a_periodic_aura_crit_read_proves_a_crit_claim_only_with_the_learned_contrast(self):
        self.assertEqual(STATE_PROMISES['aura_crit_chance'], STATE_PROMISES['spell_done_crit_chance'])
        self.assertEqual(CONTRAST_PROOF['aura_crit_chance'], LEARNED_CONTRAST)
        for text in ('Increases the critical strike chance of Unmake by $s1%.',
                     'Your periodic damage and healing effects can now critically strike.'):
            self.assertEqual(self.evidence(text, 'aura_crit_chance', contrast=LEARNED_CONTRAST), [BEHAVIOUR])
            self.assertEqual(self.evidence(text, 'aura_crit_chance', contrast=CONDITION_CONTRAST), [DATA])
            self.assertEqual(self.evidence(text, 'aura_crit_chance'), [DATA])

    def test_a_periodic_aura_crit_read_does_not_prove_a_claim_without_crit_words(self):
        self.assertEqual(self.evidence('Increases the duration of Unmake by $s1 sec.', 'aura_crit_chance',
                                       contrast=LEARNED_CONTRAST), [DATA])

    def test_a_crit_read_proves_a_critically_strike_or_struck_wording(self):
        cases = {'spell_done_crit_chance': 'and guarantees them to critically strike and deal $s3% more damage.',
                 'spell_taken_crit_chance': 'Increases the chance for enemies to be critically struck by $s1%.'}
        for metric, text in cases.items():
            with self.subTest(metric=metric):
                self.assertEqual(self.evidence(text, metric, contrast=LEARNED_CONTRAST), [BEHAVIOUR])
                self.assertEqual(self.evidence(text, metric, contrast=CONDITION_CONTRAST), [DATA])
                self.assertEqual(self.evidence(text, metric), [DATA])

    def test_a_taken_crit_read_does_not_prove_a_claim_that_does_not_promise_crit(self):
        damage = 'Increases the damage of Damnation against Undead and Demons by $s1%.'
        self.assertEqual(self.evidence(damage, 'spell_taken_crit_chance', contrast=LEARNED_CONTRAST), [DATA])

    def test_a_taken_hit_bonus_read_proves_a_hit_chance_claim_only_with_the_learned_contrast(self):
        hit = 'Increases the chance for allies to hit with all spells against the afflicted enemy by $560943s1%.'
        self.assertEqual(METRIC_EVIDENCE['spell_hit_bonus_taken'], READBACK)
        self.assertEqual(CONTRAST_PROOF['spell_hit_bonus_taken'], LEARNED_CONTRAST)
        self.assertEqual(self.evidence(hit, 'spell_hit_bonus_taken', contrast=LEARNED_CONTRAST), [BEHAVIOUR])
        self.assertEqual(self.evidence(hit, 'spell_hit_bonus_taken', contrast=CONDITION_CONTRAST), [DATA])
        self.assertEqual(self.evidence(hit, 'spell_hit_bonus_taken'), [DATA])
        for status in ('alert', 'unmeasured'):
            with self.subTest(status=status):
                verdicts = [judged(self.LABEL, BEHAVIOUR_METRIC_DELTA, 'spell_hit_bonus_taken', status=status,
                                   contrast=LEARNED_CONTRAST)]
                self.assertEqual(evidence_of([claim(hit, self.LABEL)], verdicts)[0], [UNPROVEN])
        unclassed = {key: kind for key, kind in METRIC_EVIDENCE.items() if key != 'spell_hit_bonus_taken'}
        with mock.patch.dict(METRIC_EVIDENCE, unclassed, clear=True), self.assertRaises(EvidenceError):
            self.evidence(hit, 'spell_hit_bonus_taken', contrast=LEARNED_CONTRAST)

    def test_a_taken_hit_bonus_read_proves_a_chance_to_be_hit_claim_only_with_the_learned_contrast(self):
        hit = 'In addition, reduces your chance to be hit by spells by $s2%.'
        self.assertEqual(self.evidence(hit, 'spell_hit_bonus_taken', contrast=LEARNED_CONTRAST), [BEHAVIOUR])
        self.assertEqual(self.evidence(hit, 'spell_hit_bonus_taken', contrast=CONDITION_CONTRAST), [DATA])
        self.assertEqual(self.evidence(hit, 'spell_hit_bonus_taken'), [DATA])

    def test_a_taken_hit_bonus_read_proves_a_reduced_chance_for_spells_to_hit_you(self):
        hit = 'and reduces the chance for spells to hit you by $s2%.'
        self.assertEqual(self.evidence(hit, 'spell_hit_bonus_taken', contrast=LEARNED_CONTRAST), [BEHAVIOUR])
        self.assertEqual(self.evidence(hit, 'spell_hit_bonus_taken', contrast=CONDITION_CONTRAST), [DATA])
        self.assertEqual(self.evidence('Reduces the chance for melee attacks to hit you by 3%.',
                                       'spell_hit_bonus_taken', contrast=LEARNED_CONTRAST), [DATA])

    def test_a_taken_hit_bonus_read_does_not_prove_a_claim_that_does_not_promise_hit_chance(self):
        for text in ('Increases the damage of Horrorbolt by 3%.', 'Increases your critical strike chance by 3%.'):
            with self.subTest(text=text):
                self.assertEqual(self.evidence(text, 'spell_hit_bonus_taken', contrast=LEARNED_CONTRAST), [DATA])

    def test_a_ranged_crit_read_is_a_state_that_proves_a_crit_chance_claim_only_with_the_learned_contrast(self):
        crit = 'Increases your critical strike chance by $s2%.'
        self.assertEqual(METRIC_EVIDENCE['ranged_taken_crit_chance'], STATE)
        self.assertEqual(STATE_PROMISES['ranged_taken_crit_chance'], STATE_PROMISES['melee_crit_chance'])
        self.assertEqual(CONTRAST_PROOF['ranged_taken_crit_chance'], LEARNED_CONTRAST)
        self.assertEqual(self.evidence(crit, 'ranged_taken_crit_chance', contrast=LEARNED_CONTRAST), [BEHAVIOUR])
        self.assertEqual(self.evidence(crit, 'ranged_taken_crit_chance', contrast=CONDITION_CONTRAST), [DATA])
        self.assertEqual(self.evidence(crit, 'ranged_taken_crit_chance'), [DATA])

    def test_a_refreshed_melee_crit_read_proves_an_unable_to_critically_strike_claim(self):
        refused = 'Unable to critically strike.'
        self.assertEqual(self.evidence(refused, 'melee_crit_chance_refreshed', contrast=LEARNED_CONTRAST),
                         [BEHAVIOUR])
        self.assertEqual(self.evidence(refused, 'melee_crit_chance_refreshed', contrast=CONDITION_CONTRAST), [DATA])
        self.assertEqual(self.evidence('Movement speed slowed by $s1%.', 'melee_crit_chance_refreshed',
                                       contrast=LEARNED_CONTRAST), [DATA])
        self.assertEqual(self.evidence(refused, 'melee_crit_chance', contrast=LEARNED_CONTRAST), [DATA])

    def test_a_ranged_crit_read_does_not_prove_a_claim_that_does_not_promise_crit(self):
        damage = 'Increases the damage of Auto Shot by 25%.'
        self.assertEqual(self.evidence(damage, 'ranged_taken_crit_chance', contrast=LEARNED_CONTRAST), [DATA])

    def test_a_spell_crit_read_does_not_prove_a_claim_that_does_not_promise_crit(self):
        damage = 'Increases the damage of Shadowblast by 25%.'
        self.assertEqual(self.evidence(damage, 'spell_done_crit_chance', contrast=LEARNED_CONTRAST), [DATA])

    def test_a_failed_contrast_read_is_not_evidence(self):
        verdicts = [judged(self.LABEL, BEHAVIOUR_METRIC_DELTA, 'enemy_player_aura_duration_ms', status='alert',
                           contrast=LEARNED_CONTRAST)]
        self.assertEqual(evidence_of([claim('(8 sec vs players).', self.LABEL)], verdicts)[0], [UNPROVEN])


class KindRowOverrideGuardTest(unittest.TestCase):
    def test_cross_class_guard_no_kind_module_overrides_a_base_row_unless_allowed(self):
        overrides = kind_row_overrides()
        self.assertEqual(sorted({(table, key) for table, key, _ in overrides} - KIND_ROW_OVERRIDES), [])

    def test_cross_class_guard_a_seeded_override_of_a_base_row_is_found(self):
        seeded = SimpleNamespace(KIND='seeded', METRIC_EVIDENCE={'distance_2d': EVENT, 'a_new_metric': EVENT})
        self.assertEqual(kind_row_overrides([seeded]), [('METRIC_EVIDENCE', 'distance_2d', 'seeded')])
        self.assertNotIn(('METRIC_EVIDENCE', 'distance_2d'), KIND_ROW_OVERRIDES)


class StampTest(unittest.TestCase):
    def test_observed_reads_the_model(self):
        expectation = Expectation('1 behaviour_metric_delta', BEHAVIOUR_METRIC_DELTA, 1, 1, None, '1', 'r',
                                         {'metric': 'aura', 'contrast': LEARNED_CONTRAST})
        self.assertEqual(observed(expectation), {'metric': 'aura', 'contrast': LEARNED_CONTRAST})
        trigger = replace(expectation, model={'observe_metric': 'spell_damage_count'})
        self.assertEqual(observed(trigger), {'metric': 'spell_damage_count'})

    def test_judge_behaviour_stamps_even_an_unmeasured_verdict(self):
        expectation = Expectation('1 behaviour_metric_delta', BEHAVIOUR_METRIC_DELTA, 1, 1, None, '1', 'r',
                                         {'metric': 'aura', 'contrast': LEARNED_CONTRAST})
        base = Verdict('1 behaviour_metric_delta', 'alert', None, None, None, None, '', 's', 1, 1,
                       BEHAVIOUR_METRIC_DELTA)
        self.assertEqual(judge_behaviour(base, None, expectation).detail, {'metric': 'aura', 'contrast': 'learned'})


class SpellDbcGuardTest(unittest.TestCase):
    def setUp(self):
        self.root = Path(tempfile.mkdtemp(prefix='conformance-dbc-guard-'))

    def tearDown(self):
        shutil.rmtree(self.root)

    def dbc_set(self, name, content):
        directory = self.root / name
        directory.mkdir()
        (directory / 'Spell.dbc').write_bytes(content)
        return directory

    def test_a_set_with_another_spell_dbc_is_refused(self):
        server = self.dbc_set('server', b'server')
        client = self.dbc_set('client', b'client')
        copy = self.dbc_set('copy', b'server')
        with mock.patch('profile.DBC_DIR', server):
            self.assertEqual(server_dbc_dir(copy), copy)
            with self.assertRaises(DbcSetMismatch):
                server_dbc_dir(client)
        with self.assertRaises(DbcSetMismatch):
            spell_dbc_sha256(self.root / 'missing')

    def test_a_class_file_pointing_at_another_set_is_refused(self):
        server = self.dbc_set('server', b'server')
        client = self.dbc_set('client', b'client')
        classes = self.root / 'classes'
        classes.mkdir()
        (classes / 'probe.json').write_text(json.dumps({'class_id': 99, 'dbc_dir': str(client)}), encoding='utf-8')
        with mock.patch('profile.DBC_DIR', server), mock.patch('profile.CLASSES_DIR', classes):
            with self.assertRaises(DbcSetMismatch):
                load_class_file(99)
            (classes / 'probe.json').write_text(json.dumps({'class_id': 99, 'dbc_dir': str(server)}),
                                                encoding='utf-8')
            self.assertEqual(load_class_file(99)['class_id'], 99)

    def test_compare_refuses_a_manifest_generated_on_another_set(self):
        manifest = self.root / 'manifest.json'
        manifest.write_text(json.dumps({'spell_dbc_sha256': CLIENT_SHA, 'scenarios': []}), encoding='utf-8')
        with mock.patch('profile.server_spell_dbc_sha256', return_value=SERVER_SHA):
            with self.assertRaises(DbcSetMismatch):
                evaluate(manifest, self.root)

    def test_verdicts_record_the_set_and_the_build_of_their_verdicts(self):
        out = self.root / 'out'
        out.mkdir()
        stamped = [replace(value(ARGENT_BLADE), server_commit='801527e9aaa4', runs=['r1'])]
        path = write_verdicts({**CLASS, 'spell_dbc_sha256': SERVER_SHA}, out / 'manifest.json', self.root / 'results',
                              stamped, out)
        document = json.loads(path.read_text(encoding='utf-8'))
        self.assertEqual((document['spell_dbc_sha256'], document['build'], document['server_commit']),
                         (SERVER_SHA, BUILD, '801527e9aaa4'))
        mixed = stamped + [replace(value(SACRED_SWING), build=OTHER_BUILD)]
        document = json.loads(write_verdicts(CLASS, out / 'manifest.json', self.root / 'results', mixed,
                                             out).read_text(encoding='utf-8'))
        self.assertIsNone(document['build'])


class BuildRefusalTest(unittest.TestCase):
    CLAUSES = [claim('deals extra damage', f'{ARGENT_BLADE} effect_value #0')]

    def test_a_proof_from_another_build_is_refused(self):
        with self.assertRaisesRegex(EvidenceError, 'another build'):
            clause_coverage(self.CLAUSES, [value(ARGENT_BLADE)], OTHER_BUILD)

    def test_an_alert_from_another_build_is_refused_too(self):
        verdicts = [value(ARGENT_BLADE), replace(value(SACRED_SWING, 'alert'), build=OTHER_BUILD)]
        with self.assertRaisesRegex(EvidenceError, f'1 verdicts come from another build than {BUILD}.*{SACRED_SWING}'):
            clause_coverage(self.CLAUSES, verdicts, BUILD)

    def test_a_verdict_without_a_build_is_refused(self):
        with self.assertRaisesRegex(EvidenceError, 'another build'):
            clause_coverage(self.CLAUSES, [replace(value(ARGENT_BLADE), build=None)], BUILD)
        with self.assertRaisesRegex(EvidenceError, 'no single build'):
            clause_coverage(self.CLAUSES, [value(ARGENT_BLADE)], None)

    def test_the_same_build_is_judged(self):
        result = clause_coverage(self.CLAUSES, [value(ARGENT_BLADE)], BUILD)
        self.assertEqual((result.proven, result.not_measured), (1, []))

    def test_a_not_measured_read_is_unproven_and_listed(self):
        result = clause_coverage(self.CLAUSES, [value(ARGENT_BLADE, NOT_MEASURED)], BUILD)
        self.assertEqual((result.proven, result.not_measured), (0, [f'{ARGENT_BLADE} effect_value #0']))
        self.assertEqual([status for _, status in result.evidence], [UNPROVEN])
        self.assertIn(f'  {ARGENT_BLADE} effect_value #0', clause_coverage_lines(result))

    def test_spell_coverage_refuses_a_set_holding_another_build(self):
        root = Path(tempfile.mkdtemp(prefix='conformance-build-'))
        self.addCleanup(shutil.rmtree, root)
        before, after = root / 'before', root / 'after'
        for directory in (before, after):
            directory.mkdir()
            write_verdicts(CLASS, directory / 'manifest.json', root / 'stamp', [value(ARGENT_BLADE)], directory)
        self.assertTrue(write_coverage(before, after, root / 'out').is_file())
        header, verdicts = read_verdicts(after)
        document = json.loads((after / 'verdicts.json').read_text(encoding='utf-8'))
        document['verdicts'][0]['build'] = OTHER_BUILD
        (after / 'verdicts.json').write_text(json.dumps(document), encoding='utf-8')
        with self.assertRaisesRegex(EvidenceError, 'another build'):
            write_coverage(before, after, root / 'out')
        self.assertEqual(main(['coverage', '--before', str(before), '--after', str(after)]), DIFF_EXIT)


def declared(text, *claims, spell=ARGENT_BLADE):
    return {'spell': spell, 'clause': text, 'kind': 'claim',
            'claims': [{'claim': words, 'labels': list(labels)} for words, *labels in claims]}


DUTY_CALLS_TEXT = 'increases your damage dealt and movement speed by $560834s1%'


class DeclaredClaimsTest(unittest.TestCase):
    def test_seeded_clause_proven_by_one_of_its_two_claims_is_unproven(self):
        verdicts = [value(ARGENT_BLADE)]
        partial = [declared(DUTY_CALLS_TEXT, ('damage dealt', f'{ARGENT_BLADE} effect_value #0'), ('movement speed',))]
        statuses, result = evidence_of(partial, verdicts)
        self.assertEqual((statuses, result.proven, result.total), ([UNPROVEN], 0, 1))
        self.assertEqual(result.claim_evidence, [[DATA, UNPROVEN]])
        self.assertEqual(evidence_of([claim(DUTY_CALLS_TEXT, f'{ARGENT_BLADE} effect_value #0')], verdicts)[0], [DATA])

    def test_every_claim_proven_closes_the_clause(self):
        clauses = [declared('deals damage for $d', ('deals damage', f'{ARGENT_BLADE} hit_mean'),
                            ('for $d', f'{ARGENT_BLADE} effect_value #0'))]
        statuses, result = evidence_of(clauses, [hit(ARGENT_BLADE), value(ARGENT_BLADE)])
        self.assertEqual((statuses, result.proven, result.behaviour, result.data), ([DATA], 1, 0, 1))
        self.assertEqual(result.claim_evidence, [[BEHAVIOUR, DATA]])

    def test_seeded_mixed_proof_is_data_and_every_claim_in_game_is_behaviour(self):
        mixed = declared('deals damage for $d', ('deals damage', f'{ARGENT_BLADE} hit_mean'),
                         ('for $d', f'{ARGENT_BLADE} effect_value #0'))
        in_game = declared('deals damage for $d', ('deals damage', f'{ARGENT_BLADE} hit_mean'),
                           ('for $d', f'{ARGENT_BLADE} behaviour_expiry'))
        verdicts = [hit(ARGENT_BLADE), value(ARGENT_BLADE),
                    judged(f'{ARGENT_BLADE} behaviour_expiry', BEHAVIOUR_EXPIRY, 'aura')]
        statuses, result = evidence_of([mixed, in_game], verdicts)
        self.assertEqual(statuses, [DATA, BEHAVIOUR])
        self.assertEqual((result.behaviour, result.data), (1, 1))
        with mock.patch('coverage.claims_evidence',
                        lambda found: UNPROVEN if UNPROVEN in found else BEHAVIOUR if BEHAVIOUR in found else DATA):
            self.assertEqual(evidence_of([mixed, in_game], verdicts)[0], [BEHAVIOUR, BEHAVIOUR])

    def test_seeded_alert_on_one_claim_leaves_the_clause_unproven(self):
        clauses = [declared('deals damage for $d', ('deals damage', f'{ARGENT_BLADE} hit_mean'),
                            ('for $d', f'{ARGENT_BLADE} effect_value #0'))]
        statuses, _ = evidence_of(clauses, [hit(ARGENT_BLADE), value(ARGENT_BLADE, 'alert')])
        self.assertEqual(statuses, [UNPROVEN])

    def test_a_claim_promises_a_stat_by_its_own_words(self):
        verdicts = [judged('1 e0 armor', PASSIVE_DELTA, 'armor'), judged('1 e1 armor', PASSIVE_DELTA, 'armor')]
        clauses = [declared('increases your armor and damage dealt', ('armor', '1 e0 armor'),
                            ('damage dealt', '1 e1 armor'))]
        self.assertEqual(evidence_of(clauses, verdicts)[1].claim_evidence, [[BEHAVIOUR, DATA]])

    def test_undeclared_entries_keep_one_claim_of_their_labels(self):
        _, result = evidence_of([claim('deals damage', f'{ARGENT_BLADE} hit_mean')], [hit(ARGENT_BLADE)])
        self.assertEqual(result.claim_evidence, [[BEHAVIOUR]])

    def test_malformed_declarations_are_refused(self):
        cases = {'clause labels': {**declared('x', ('a', 'l1'), ('b', 'l2')), 'labels': ['l1']},
                 'at least 2': declared('x', ('a', 'l1')),
                 'not a claim entry': {**declared('x', ('a', 'l1'), ('b', 'l2')), 'kind': 'no_claim'},
                 'a claim is': {**declared('x', ('a', 'l1')), 'claims': [{'claim': 'a', 'labels': []}, 'b']}}
        for message, clause in cases.items():
            with self.subTest(message=message), self.assertRaisesRegex(EvidenceError, message):
                clause_coverage([clause], [], BUILD)

    def test_an_unproven_declared_clause_lists_each_claim_status(self):
        result = clause_coverage([declared(DUTY_CALLS_TEXT, ('damage dealt', f'{ARGENT_BLADE} effect_value #0'),
                                           ('movement speed',))], [value(ARGENT_BLADE)], BUILD)
        lines = clause_coverage_lines(result)
        self.assertIn("    claim 'damage dealt': data (labels ['807268 effect_value #0'])", lines)
        self.assertIn("    claim 'movement speed': unproven (labels [])", lines)

    def test_cross_class_guard_every_declared_clause_of_the_class_ledgers_is_well_formed(self):
        for path in sorted(Path(__file__).parent.joinpath('classes').glob('*_clauses.json')):
            with self.subTest(ledger=path.name):
                require_claims(load_clauses(path))


def gapped(text, *agents, ruling=None, labels=()):
    gap = {'reason': 'no fixture forces an off-hand swing',
           'attempts': [{'agent': agent, 'report': f'round/{agent}.md'} for agent in agents]}
    if ruling:
        gap['owner_acceptance'] = {'ruling': ruling}
    return {**claim(text, *labels), TOOL_GAP: gap}


class ToolGapTest(unittest.TestCase):
    def test_one_agents_attempt_is_a_pending_gap_counted_unresolved(self):
        result = clause_coverage([gapped('off-hand swings trigger', 'arm-a'), claim('open')], [], BUILD)
        self.assertEqual((result.accepted_tool_gaps, result.pending_tool_gaps, result.resolved), (0, 1, 0))
        self.assertEqual([state for _, state in result.tool_gaps], [TOOL_GAP_PENDING])

    def test_a_second_attempt_by_another_agent_resolves_the_gap(self):
        result = clause_coverage([gapped('off-hand swings trigger', 'arm-a', 'arm-b')], [], BUILD)
        self.assertEqual((result.proven, result.accepted_tool_gaps, result.resolved), (0, 1, 1))

    def test_two_attempts_by_the_same_agent_stay_pending(self):
        result = clause_coverage([gapped('off-hand swings trigger', 'arm-a', ' arm-a')], [], BUILD)
        self.assertEqual(result.pending_tool_gaps, 1)
        with mock.patch('coverage.MIN_TOOL_GAP_AGENTS', 1):
            seeded = clause_coverage([gapped('off-hand swings trigger', 'arm-a', 'arm-a')], [], BUILD)
        self.assertNotEqual(seeded.pending_tool_gaps, 1)

    def test_an_owner_acceptance_resolves_a_single_attempt(self):
        result = clause_coverage([gapped('off-hand swings trigger', 'arm-a', ruling='owner-rulings.md#gaps')], [],
                                 BUILD)
        self.assertEqual((result.accepted_tool_gaps, result.resolved), (1, 1))

    def test_a_proven_clause_is_not_a_tool_gap(self):
        result = clause_coverage([gapped('extra', 'arm-a', labels=(f'{ARGENT_BLADE} effect_value #0',))],
                                 [value(ARGENT_BLADE)], BUILD)
        self.assertEqual((result.proven, result.tool_gaps, result.resolved), (1, [], 1))

    def test_a_malformed_tool_gap_is_refused(self):
        bad = [{**claim('x'), TOOL_GAP: {'reason': 'r', 'attempts': []}},
               {**claim('x'), TOOL_GAP: {'attempts': [{'agent': 'a', 'report': 'r'}]}},
               {**claim('x'), TOOL_GAP: {'reason': 'r', 'attempts': [{'agent': 'a'}]}},
               {**gapped('x', 'a'), 'kind': 'no_claim'},
               {**gapped('x', 'a'), TOOL_GAP: {**gapped('x', 'a')[TOOL_GAP], 'owner_acceptance': {}}}]
        for clause in bad:
            with self.subTest(clause=clause), self.assertRaises(EvidenceError):
                clause_coverage([clause], [], BUILD)

    def test_the_report_counts_both_states_and_lists_the_gaps(self):
        result = clause_coverage([gapped('off-hand swings trigger', 'arm-a'),
                                  gapped('cone of 8 yds', 'arm-a', 'arm-b')], [], BUILD)
        lines = clause_coverage_lines(result)
        self.assertIn('tool gaps pending (one agent\'s attempt only, counted unresolved): 1', lines)
        self.assertIn('clauses resolved (proven or accepted tool gap): 1 of 2 (50.0%)', lines)
        self.assertIn(f'  spell {ARGENT_BLADE}: cone of 8 yds: {TOOL_GAP_ACCEPTED} (no fixture forces an off-hand '
                      f'swing; attempts by arm-a, arm-b)', lines)

    def test_fragment_rows_carry_the_gap_and_its_state(self):
        result = clause_coverage([gapped('off-hand swings trigger', 'arm-a')], [], BUILD)
        with mock.patch('profile.server_spell_dbc_sha256', return_value=SERVER_SHA):
            entries = fragment_entries(result, {'spell_dbc_sha256': SERVER_SHA, 'results': 'r'})
        self.assertEqual([(entry['evidence'], entry['tool_gap_state']) for entry in entries],
                         [(UNPROVEN, TOOL_GAP_PENDING)])
        self.assertEqual(entries[0][TOOL_GAP]['attempts'][0]['agent'], 'arm-a')


def routeless(text, *agents, labels=(f'{ARGENT_BLADE} effect_value #0',)):
    declared = {'reason': 'a 180 s cooldown leaves no cast-timing pair in one scenario',
                'attempts': [{'agent': agent, 'report': f'round/{agent}.md'} for agent in agents]}
    return {**claim(text, *labels), NO_BEHAVIOUR_ROUTE: declared}


class NoBehaviourRouteTest(unittest.TestCase):
    def test_seeded_one_agent_keeps_the_clause_open_and_a_second_agent_closes_it(self):
        pending = clause_coverage([routeless('reduces the cooldown', 'author')], [value(ARGENT_BLADE)], BUILD)
        terminal = clause_coverage([routeless('reduces the cooldown', 'author', 'route')], [value(ARGENT_BLADE)],
                                   BUILD)
        self.assertEqual([state for _, state in pending.no_routes], [NO_ROUTE_PENDING])
        self.assertEqual((pending.data, pending.terminal_no_route, pending.open_data), (1, 0, 1))
        self.assertEqual([state for _, state in terminal.no_routes], [NO_ROUTE_TERMINAL])
        self.assertEqual((terminal.data, terminal.terminal_no_route, terminal.open_data, terminal.resolved),
                         (1, 1, 0, 1))
        with mock.patch('coverage.MIN_NO_ROUTE_AGENTS', 1):
            seeded = clause_coverage([routeless('reduces the cooldown', 'author')], [value(ARGENT_BLADE)], BUILD)
        self.assertEqual(seeded.terminal_no_route, 1)

    def test_two_attempts_by_the_same_agent_stay_pending(self):
        result = clause_coverage([routeless('reduces the cooldown', 'author', ' author')], [value(ARGENT_BLADE)],
                                 BUILD)
        self.assertEqual(result.terminal_no_route, 0)

    def test_an_unproven_or_behaviour_clause_is_not_closed(self):
        unproven = clause_coverage([routeless('reduces the cooldown', 'author', 'route')], [], BUILD)
        hit_label = f'{ARGENT_BLADE} hit_mean'
        behaviour = clause_coverage([routeless('deals damage', 'author', 'route', labels=(hit_label,))],
                                    [hit(ARGENT_BLADE)], BUILD)
        self.assertEqual([state for _, state in unproven.no_routes], [NO_ROUTE_NOT_DATA])
        self.assertEqual([state for _, state in behaviour.no_routes], [NO_ROUTE_NOT_DATA])
        self.assertEqual((unproven.terminal_no_route, behaviour.terminal_no_route, behaviour.behaviour), (0, 0, 1))

    def test_a_malformed_declaration_is_refused(self):
        bad = [{**claim('x'), NO_BEHAVIOUR_ROUTE: {'reason': 'r', 'attempts': []}},
               {**claim('x'), NO_BEHAVIOUR_ROUTE: {'attempts': [{'agent': 'a', 'report': 'r'}]}},
               {**claim('x'), NO_BEHAVIOUR_ROUTE: {'reason': ' ', 'attempts': [{'agent': 'a', 'report': 'r'}]}},
               {**routeless('x', 'a'), 'kind': 'no_claim'},
               {**routeless('x', 'a'), TOOL_GAP: gapped('x', 'a')[TOOL_GAP]}]
        for clause in bad:
            with self.subTest(clause=clause), self.assertRaises(EvidenceError):
                clause_coverage([clause], [value(ARGENT_BLADE)], BUILD)

    def test_the_report_shows_the_terminal_column_and_lists_the_clauses(self):
        result = clause_coverage([routeless('reduces the cooldown', 'author', 'route'), claim('open')],
                                 [value(ARGENT_BLADE)], BUILD)
        lines = clause_coverage_lines(result)
        self.assertIn('data conformant, no behaviour route (terminal: a stated reason and attempts by two agents, '
                      'closed, not resolved): 1 of 2 (50.0%)', lines)
        self.assertIn('data conformant, still open: 0 of 2 (0.0%)', lines)
        self.assertIn(f'  spell {ARGENT_BLADE}: reduces the cooldown: {NO_ROUTE_TERMINAL} (a 180 s cooldown leaves '
                      f'no cast-timing pair in one scenario; attempts by author, route)', lines)

    def test_fragment_rows_carry_the_declaration_and_its_state(self):
        result = clause_coverage([routeless('reduces the cooldown', 'author', 'route')], [value(ARGENT_BLADE)], BUILD)
        with mock.patch('profile.server_spell_dbc_sha256', return_value=SERVER_SHA):
            entries = fragment_entries(result, {'spell_dbc_sha256': SERVER_SHA, 'results': 'r'})
        self.assertEqual([(entry['evidence'], entry['no_behaviour_route_state']) for entry in entries],
                         [(DATA, NO_ROUTE_TERMINAL)])


class FragmentTest(unittest.TestCase):
    def setUp(self):
        self.root = Path(tempfile.mkdtemp(prefix='conformance-fragment-'))
        self.result = clause_coverage([claim('deals damage', f'{ARGENT_BLADE} hit_mean'),
                                       claim('extra', f'{ARGENT_BLADE} effect_value #0'), claim('open')],
                                      [hit(ARGENT_BLADE), value(ARGENT_BLADE)], BUILD)

    def tearDown(self):
        shutil.rmtree(self.root)

    def test_entries_carry_the_computed_evidence_and_the_set(self):
        with mock.patch('profile.server_spell_dbc_sha256', return_value=SERVER_SHA):
            entries = fragment_entries(self.result, {'spell_dbc_sha256': SERVER_SHA, 'results': 'r'})
            path = write_fragment(self.root / 'fragment.json', entries)
            self.assertEqual([entry['evidence'] for entry in read_fragment(path)], [BEHAVIOUR, DATA, UNPROVEN])
        self.assertEqual({entry['spell_dbc_sha256'] for entry in entries}, {SERVER_SHA})
        with self.assertRaises(FileExistsError):
            write_fragment(path, entries)

    def test_an_unproven_declared_clause_gives_one_row_per_claim(self):
        result = clause_coverage([declared(DUTY_CALLS_TEXT, ('damage dealt', f'{ARGENT_BLADE} effect_value #0'),
                                           ('movement speed',))], [value(ARGENT_BLADE)], BUILD)
        with mock.patch('profile.server_spell_dbc_sha256', return_value=SERVER_SHA):
            entries = fragment_entries(result, {'spell_dbc_sha256': SERVER_SHA, 'results': 'r'})
        self.assertEqual([(entry['claim'], entry['labels'], entry['evidence']) for entry in entries],
                         [('damage dealt', [f'{ARGENT_BLADE} effect_value #0'], DATA),
                          ('movement speed', [], UNPROVEN)])
        self.assertEqual({entry['clause'] for entry in entries}, {DUTY_CALLS_TEXT})
        self.assertFalse(any('claims' in entry for entry in entries))

    def test_a_proven_declared_clause_gives_one_row_with_its_claims(self):
        result = clause_coverage([declared('deals damage for $d', ('deals damage', f'{ARGENT_BLADE} hit_mean'),
                                           ('for $d', f'{ARGENT_BLADE} effect_value #0'))],
                                 [hit(ARGENT_BLADE), value(ARGENT_BLADE)], BUILD)
        with mock.patch('profile.server_spell_dbc_sha256', return_value=SERVER_SHA):
            entries = fragment_entries(result, {'spell_dbc_sha256': SERVER_SHA, 'results': 'r'})
        self.assertEqual([entry['evidence'] for entry in entries], [DATA])
        self.assertEqual([claim['evidence'] for claim in entries[0]['claims']], [BEHAVIOUR, DATA])

    def test_verdicts_of_another_set_give_no_fragment(self):
        with mock.patch('profile.server_spell_dbc_sha256', return_value=SERVER_SHA):
            for sha in (CLIENT_SHA, None):
                with self.assertRaises(DbcSetMismatch):
                    fragment_entries(self.result, {'spell_dbc_sha256': sha, 'results': 'r'})

    def test_a_fragment_of_another_set_is_refused(self):
        path = self.root / 'fragment.json'
        path.write_text(json.dumps([{**claim('x'), 'evidence': DATA, 'spell_dbc_sha256': CLIENT_SHA}]),
                        encoding='utf-8')
        with mock.patch('profile.server_spell_dbc_sha256', return_value=SERVER_SHA):
            with self.assertRaisesRegex(EvidenceError, CLIENT_SHA):
                read_fragment(path)

    def test_coverage_command_prints_both_counts_and_writes_the_fragment(self):
        before = self.root / 'before'
        after = self.root / 'after'
        for directory in (before, after):
            directory.mkdir()
            write_verdicts({**CLASS, 'spell_dbc_sha256': SERVER_SHA}, directory / 'manifest.json', self.root / 'r',
                           [hit(ARGENT_BLADE), value(ARGENT_BLADE)], directory)
        ledger = self.root / 'ledger.json'
        ledger.write_text(json.dumps([claim('deals damage', f'{ARGENT_BLADE} hit_mean'),
                                      claim('extra', f'{ARGENT_BLADE} effect_value #0')]), encoding='utf-8')
        fragment = self.root / 'fragment.json'
        with mock.patch('profile.server_spell_dbc_sha256', return_value=SERVER_SHA), \
                mock.patch('sys.stdout') as stdout:
            code = main(['coverage', '--before', str(before), '--after', str(after), '--clauses', str(ledger),
                         '--fragment', str(fragment)])
        printed = ''.join(call.args[0] for call in stdout.write.call_args_list)
        self.assertEqual(code, 0)
        self.assertIn('behaviour proven: 1 of 2 (50.0%)', printed)
        self.assertIn('data conformant: 1 of 2 (50.0%)', printed)
        self.assertEqual([entry['evidence'] for entry in json.loads(fragment.read_text(encoding='utf-8'))],
                         [BEHAVIOUR, DATA])

    def test_coverage_command_refuses_unknown_checks(self):
        after = self.root / 'after'
        after.mkdir()
        write_verdicts(CLASS, after / 'manifest.json', self.root / 'r', [judged('1 gap', 'behaviour_not_in_the_table')],
                       after)
        ledger = self.root / 'ledger.json'
        ledger.write_text('[]', encoding='utf-8')
        with mock.patch('sys.stderr'):
            self.assertEqual(main(['coverage', '--before', str(after), '--after', str(after), '--clauses',
                                   str(ledger)]), DIFF_EXIT)


class CastSpeedPromiseTest(unittest.TestCase):
    def test_a_learned_cast_speed_contrast_proves_a_casting_speed_clause(self):
        verdicts = [judged('1 behaviour_metric_delta poison_speed', BEHAVIOUR_METRIC_DELTA, 'cast_speed_multiplier',
                           contrast=LEARNED_CONTRAST)]
        promised = claim("reducing the target's casting speed by $805024s1%", '1 behaviour_metric_delta poison_speed')
        self.assertEqual(evidence_of([promised], verdicts)[0], [BEHAVIOUR])
        proxy = claim('reducing their Armor by $570216s1%', '1 behaviour_metric_delta poison_speed')
        self.assertEqual(evidence_of([proxy], verdicts)[0], [DATA])

    def test_a_learned_display_contrast_proves_a_transform_clause(self):
        verdicts = [judged('1 behaviour_metric_delta transform', BEHAVIOUR_METRIC_DELTA, 'display_id',
                           contrast=LEARNED_CONTRAST)]
        promised = claim('Transform an enemy into a ghoul', '1 behaviour_metric_delta transform')
        self.assertEqual(evidence_of([promised], verdicts)[0], [BEHAVIOUR])
        proxy = claim('fearing them for $d', '1 behaviour_metric_delta transform')
        self.assertEqual(evidence_of([proxy], verdicts)[0], [DATA])

    def test_a_learned_threat_per_damage_contrast_proves_a_threat_clause(self):
        verdicts = [judged('1 behaviour_metric_delta protect_threat_generated', BEHAVIOUR_METRIC_DELTA,
                           'threat_per_damage', contrast=LEARNED_CONTRAST)]
        promised = claim('Undead: Protect: Reduces your threat generated by $s3%.',
                         '1 behaviour_metric_delta protect_threat_generated')
        self.assertEqual(evidence_of([promised], verdicts)[0], [BEHAVIOUR])

    def test_a_health_loss_hit_ratio_is_behaviour(self):
        self.assertEqual(METRIC_EVIDENCE['health'], EVENT)


class NoStackStatePromiseTest(unittest.TestCase):
    def capped(self, status: str = 'ok', stacked_same: bool = True) -> list:
        from behaviours import BEHAVIOUR_GROUP_STACK_CAP
        return [judged('1 behaviour_group_stack_cap', BEHAVIOUR_GROUP_STACK_CAP, 'spell_crit_chance', status=status,
                       stacked_same=stacked_same)]

    def test_a_stack_cap_state_read_proves_a_no_stack_clause(self):
        clause = claim('Does not stack with similar effects.', '1 behaviour_group_stack_cap')
        self.assertEqual(evidence_of([clause], self.capped())[0], [BEHAVIOUR])

    def test_a_stack_cap_state_read_proves_no_other_clause(self):
        clause = claim('In addition, increases the critical strike chance of Ice Barrage',
                       '1 behaviour_group_stack_cap')
        self.assertEqual(evidence_of([clause], self.capped())[0], [DATA])

    def test_a_summed_reading_leaves_the_clause_unproven(self):
        clause = claim('Does not stack with similar effects.', '1 behaviour_group_stack_cap')
        self.assertEqual(evidence_of([clause], self.capped('alert'))[0], [UNPROVEN])

    def test_a_second_application_that_changes_the_consumed_value_proves_no_no_stack_clause(self):
        clause = claim('Does not stack with similar effects.', '1 behaviour_group_stack_cap')
        self.assertEqual(evidence_of([clause], self.capped(stacked_same=False))[0], [DATA])


class OwnedHealthAndItemCountTest(unittest.TestCase):
    def test_a_minion_health_is_an_event_and_a_created_item_count_a_promised_state(self):
        self.assertEqual(METRIC_EVIDENCE['owned_creature_health'], EVENT)
        self.assertEqual(METRIC_EVIDENCE['item_count'], STATE)


class SpellHasteAndNoStackPromiseTest(unittest.TestCase):
    def test_a_party_cast_speed_ratio_proves_a_spell_haste_clause(self):
        clauses = [claim('Increases the spell haste of all party and raid members by $s1%.', '1 party')]
        promised = judged('1 party', BEHAVIOUR_PARTY_STAT_RATIO, 'cast_speed_multiplier')
        self.assertEqual(evidence_of(clauses, [promised])[0], [BEHAVIOUR])
        proxy = [claim('Increases the attack power of all party and raid members $s1%.', '1 party')]
        self.assertEqual(evidence_of(proxy, [promised])[0], [DATA])

    def test_a_learned_state_contrast_does_not_prove_a_no_stack_clause(self):
        verdicts = [judged('1 behaviour_metric_delta no_stack', BEHAVIOUR_METRIC_DELTA, 'cast_speed_multiplier',
                           contrast=LEARNED_CONTRAST)]
        promised = claim('Does not stack with similar effects.', '1 behaviour_metric_delta no_stack')
        self.assertEqual(evidence_of([promised], verdicts)[0], [DATA])

    def test_seeded_no_stack_words_on_a_metric_delta_are_caught(self):
        verdicts = [judged('1 behaviour_metric_delta no_stack', BEHAVIOUR_METRIC_DELTA, 'cast_speed_multiplier',
                           contrast=LEARNED_CONTRAST)]
        promised = claim('Does not stack with similar effects.', '1 behaviour_metric_delta no_stack')
        with mock.patch.dict(STATE_PROMISES, {'cast_speed_multiplier': r'does not stack'}):
            self.assertEqual(evidence_of([promised], verdicts)[0], [BEHAVIOUR])
        self.assertEqual(evidence_of([promised], verdicts)[0], [DATA])


class ReturnDistancePromiseTest(unittest.TestCase):
    def test_a_learned_distance_contrast_proves_a_return_clause(self):
        verdicts = [judged('1 behaviour_metric_delta ritual_return_position', BEHAVIOUR_METRIC_DELTA,
                           'nearest_creature_distance',
                           contrast=LEARNED_CONTRAST)]
        promised = claim('to return to it', '1 behaviour_metric_delta ritual_return_position')
        self.assertEqual(evidence_of([promised], verdicts)[0], [BEHAVIOUR])
        proxy = claim('increases your Frost damage by $s1%', '1 behaviour_metric_delta ritual_return_position')
        self.assertEqual(evidence_of([proxy], verdicts)[0], [DATA])

    def test_a_distance_read_is_a_state_read(self):
        self.assertEqual(METRIC_EVIDENCE['nearest_creature_distance'], STATE)


class SlowPromiseTest(unittest.TestCase):
    def test_a_learned_run_speed_contrast_proves_a_slow_clause(self):
        verdicts = [judged('1 behaviour_metric_delta slow', BEHAVIOUR_METRIC_DELTA, 'run_speed_rate',
                           contrast=LEARNED_CONTRAST)]
        promised = claim('Increases the amount slowed by Lichfrost by $s1%.', '1 behaviour_metric_delta slow')
        self.assertEqual(evidence_of([promised], verdicts)[0], [BEHAVIOUR])
        proxy = claim('Increases your Frost damage by $s1%.', '1 behaviour_metric_delta slow')
        self.assertEqual(evidence_of([proxy], verdicts)[0], [DATA])



class TrackCreaturePromiseTest(unittest.TestCase):
    def test_a_cast_tracking_contrast_proves_a_location_clause(self):
        verdicts = [judged('1 behaviour_metric_delta track_undead', BEHAVIOUR_METRIC_DELTA, 'track_creature_type',
                           contrast=LEARNED_CONTRAST)]
        promised = claim('Shows the location of all nearby Undead on the minimap',
                         '1 behaviour_metric_delta track_undead')
        self.assertEqual(evidence_of([promised], verdicts)[0], [BEHAVIOUR])
        proxy = claim('and increases damage dealt to Undead by $s2% while active',
                      '1 behaviour_metric_delta track_undead')
        self.assertEqual(evidence_of([proxy], verdicts)[0], [DATA])

    def test_a_tracking_read_is_a_state_read(self):
        self.assertEqual(METRIC_EVIDENCE['track_creature_type'], STATE)


class OwnedCreatureStatPromiseTest(unittest.TestCase):
    def test_a_learned_minion_stat_contrast_proves_a_minion_stamina_clause(self):
        verdicts = [judged('1 behaviour_metric_delta minion_stamina', BEHAVIOUR_METRIC_DELTA, 'owned_creature_stat',
                           contrast=LEARNED_CONTRAST)]
        promised = claim("and your Undead minion's Stamina by $s2%.", '1 behaviour_metric_delta minion_stamina')
        self.assertEqual(evidence_of([promised], verdicts)[0], [BEHAVIOUR])
        proxy = claim('Increases your maximum Life Force by $s1', '1 behaviour_metric_delta minion_stamina')
        self.assertEqual(evidence_of([proxy], verdicts)[0], [DATA])

    def test_a_minion_stat_read_is_a_state_read(self):
        self.assertEqual(METRIC_EVIDENCE['owned_creature_stat'], STATE)


class OwnedCreatureAuraDurationReadbackTest(unittest.TestCase):
    def test_a_minion_aura_duration_read_is_a_readback(self):
        self.assertEqual(METRIC_EVIDENCE['owned_creature_aura_max_duration_ms'], READBACK)


class OwnedCreatureDisplayPromiseTest(unittest.TestCase):
    def test_a_learned_minion_display_contrast_proves_a_transform_clause(self):
        verdicts = [judged('1 behaviour_metric_delta frenzied_display', BEHAVIOUR_METRIC_DELTA,
                           'owned_creature_display', contrast=LEARNED_CONTRAST)]
        promised = claim('Transformed into a Frenzied Ghoul', '1 behaviour_metric_delta frenzied_display')
        self.assertEqual(evidence_of([promised], verdicts)[0], [BEHAVIOUR])
        self.assertEqual(METRIC_EVIDENCE['owned_creature_display'], STATE)


class OwnedCreatureSlowPromiseTest(unittest.TestCase):
    def test_a_learned_minion_run_speed_contrast_proves_a_movement_slowing_clause(self):
        verdicts = [judged('1 behaviour_metric_delta snare', BEHAVIOUR_METRIC_DELTA,
                           'owned_creature_run_speed_rate', contrast=LEARNED_CONTRAST)]
        promised = claim('Immune to movement slowing effects.', '1 behaviour_metric_delta snare')
        self.assertEqual(evidence_of([promised], verdicts)[0], [BEHAVIOUR])
        proxy = claim('Increases your maximum health by $s1%.', '1 behaviour_metric_delta snare')
        self.assertEqual(evidence_of([proxy], verdicts)[0], [DATA])


class RunicPowerPromiseTest(unittest.TestCase):
    def test_a_learned_power_contrast_proves_a_runic_power_gain_clause(self):
        verdicts = [judged('1 behaviour_metric_delta runic_power', BEHAVIOUR_METRIC_DELTA, 'power',
                           contrast=LEARNED_CONTRAST)]
        promised = claim('Your Glacial Impact now generates $/10;804111s1 Runic Power.',
                         '1 behaviour_metric_delta runic_power')
        self.assertEqual(evidence_of([promised], verdicts)[0], [BEHAVIOUR])
        proxy = claim('Increases your Frost damage by $s1%.', '1 behaviour_metric_delta runic_power')
        self.assertEqual(evidence_of([proxy], verdicts)[0], [DATA])

    def test_the_power_promise_keeps_its_other_resources(self):
        verdicts = [judged('1 behaviour_metric_delta spent', BEHAVIOUR_METRIC_DELTA, 'power',
                           contrast=LEARNED_CONTRAST)]
        for words in ('Reduces the mana cost of Sacrifice Undead by $s1%.', 'restores $s1 Energy',
                      'Reduces the Runic Power cost of Corpse Explosion by $/10;s1.'):
            self.assertEqual(evidence_of([claim(words, '1 behaviour_metric_delta spent')], verdicts)[0], [BEHAVIOUR])


class OwnedCreatureSchoolSpellCritPromiseTest(unittest.TestCase):
    def test_a_learned_minion_school_crit_contrast_proves_a_summon_crit_clause(self):
        verdicts = [judged('1 behaviour_metric_delta summon_school_crit', BEHAVIOUR_METRIC_DELTA,
                           'owned_creature_school_spell_crit_chance', contrast=LEARNED_CONTRAST)]
        promised = claim('increases the Frost critical strike chance of your summons by $s2%.',
                         '1 behaviour_metric_delta summon_school_crit')
        self.assertEqual(evidence_of([promised], verdicts)[0], [BEHAVIOUR])
        proxy = claim('Increases the range of your Rime spells by $s1 yds',
                      '1 behaviour_metric_delta summon_school_crit')
        self.assertEqual(evidence_of([proxy], verdicts)[0], [DATA])
        self.assertEqual(METRIC_EVIDENCE['owned_creature_school_spell_crit_chance'], STATE)


class ServerPacketEvidenceTest(unittest.TestCase):
    def test_a_learned_damage_shield_packet_read_is_an_event(self):
        verdicts = [judged('1 behaviour_metric_delta shield_damage', BEHAVIOUR_METRIC_DELTA, 'server_packet_u32',
                           contrast=LEARNED_CONTRAST),
                    judged('1 behaviour_metric_delta shield_hits', BEHAVIOUR_METRIC_DELTA, 'server_packets',
                           contrast=LEARNED_CONTRAST)]
        for label in ('1 behaviour_metric_delta shield_damage', '1 behaviour_metric_delta shield_hits'):
            proved = claim('causing ${$m1+0} Frost damage to attackers when hit.', label)
            self.assertEqual(evidence_of([proved], verdicts)[0], [BEHAVIOUR])

    def test_server_packet_reads_are_event_reads(self):
        self.assertEqual({METRIC_EVIDENCE[name]
                          for name in ('server_packets', 'server_packet_u32', 'server_packet_float')}, {EVENT})

    def test_a_server_packet_float_read_is_behaviour_for_a_leap_clause(self):
        label = '1 behaviour_metric_delta backstep_backwards'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'server_packet_float', contrast=LEARNED_CONTRAST)
        self.assertEqual(evidence_of([claim('Leap backwards up to $a1 yds.', label)], [read])[0], [BEHAVIOUR])

    def test_mutant_a_server_packet_float_without_its_row_fails_the_coverage_run(self):
        label = '1 behaviour_metric_delta backstep_backwards'
        read = judged(label, BEHAVIOUR_METRIC_DELTA, 'server_packet_float', contrast=LEARNED_CONTRAST)
        rows = {metric: kind for metric, kind in METRIC_EVIDENCE.items() if metric != 'server_packet_float'}
        with mock.patch.dict(METRIC_EVIDENCE, rows, clear=True), \
                self.assertRaisesRegex(EvidenceError, "metric 'server_packet_float' has no evidence class"):
            evidence_of([claim('Leap backwards up to $a1 yds.', label)], [read])


class BonusTermProofTest(unittest.TestCase):
    VALUE = f'{ARGENT_BLADE} effect_value e0 #0'
    HIT = f'{ARGENT_BLADE} hit_mean'
    PULSE = f'{ARGENT_BLADE} behaviour_metric_delta pulse'

    def bonus(self, direct_bonus):
        return judged(self.VALUE, 'effect_value', bonus_data={'entry': ARGENT_BLADE, 'direct_bonus': direct_bonus,
                                                              'ap_bonus': 0.55, 'ap_term': 155.0, 'sp_term': 0.0})

    def evidence(self, labels, verdicts):
        return evidence_of([claim('deals ${$m1+$AP*0.55} Fire damage', *labels)], verdicts)[0]

    def test_a_modelled_bonus_read_alone_is_refused(self):
        self.assertEqual(self.evidence([self.VALUE], [self.bonus(0.0)]), [UNPROVEN])
        self.assertEqual(self.evidence([self.VALUE], [judged(self.VALUE, 'effect_value')]), [DATA])

    def test_an_attack_power_row_counts_with_a_passing_hit_of_the_same_claim(self):
        self.assertEqual(self.evidence([self.VALUE, self.HIT], [self.bonus(0.0), hit(ARGENT_BLADE)]), [BEHAVIOUR])
        pulse = judged(self.PULSE, BEHAVIOUR_METRIC_DELTA, 'spell_damage_total', contrast=LEARNED_CONTRAST)
        self.assertEqual(self.evidence([self.VALUE, self.PULSE], [self.bonus(0.0), pulse]), [BEHAVIOUR])

    def test_a_hit_of_another_claim_or_a_non_hit_read_does_not_count(self):
        clauses = [claim('deals ${$m1+$AP*0.55} Fire damage', self.VALUE), claim('to nearby enemies', self.HIT)]
        self.assertEqual(evidence_of(clauses, [self.bonus(0.0), hit(ARGENT_BLADE)])[0], [UNPROVEN, BEHAVIOUR])
        armor = judged(self.PULSE, BEHAVIOUR_METRIC_DELTA, 'armor', contrast=LEARNED_CONTRAST)
        self.assertEqual(self.evidence([self.VALUE, self.PULSE], [self.bonus(0.0), armor]), [UNPROVEN])

    def test_a_spell_power_row_counts_only_with_a_hit_at_non_zero_spell_power(self):
        at_zero = replace(hit(ARGENT_BLADE), detail={'spell_power': 0})
        at_power = replace(hit(ARGENT_BLADE), detail={'spell_power': 120})
        for proof in (hit(ARGENT_BLADE), at_zero):
            self.assertEqual(self.evidence([self.VALUE, self.HIT], [self.bonus(0.45), proof]), [UNPROVEN])
        self.assertEqual(self.evidence([self.VALUE, self.HIT], [self.bonus(0.45), at_power]), [BEHAVIOUR])

    def test_mutant_without_the_refusal_a_modelled_bonus_read_alone_would_count(self):
        with mock.patch('coverage.bonus_terms_unproven', return_value=False):
            self.assertEqual(self.evidence([self.VALUE], [self.bonus(0.0)]), [DATA])
            self.assertEqual(self.evidence([self.VALUE, self.HIT], [self.bonus(0.45), hit(ARGENT_BLADE)]),
                             [BEHAVIOUR])
        self.assertEqual(self.evidence([self.VALUE], [self.bonus(0.0)]), [UNPROVEN])


class ScriptedCritPartnerTest(unittest.TestCase):
    METRIC = 'spell_done_crit_chance_scripted'
    GIFT = ('Increases your critical strike chance with Holy spells and abilities by $s1% on enemies above 80% '
            'health.')
    PLAIN = 'Increases the critical strike chance of Horusath Blast by $s1%.'
    ABOVE = '680618 behaviour_metric_delta above'
    BELOW = '680618 behaviour_metric_delta below'

    def arm(self, label, gain, contrast=LEARNED_CONTRAST, metric=METRIC, status='ok'):
        return replace(judged(label, BEHAVIOUR_METRIC_DELTA, metric, status=status, contrast=contrast),
                       expected=gain)

    def evidence(self, text, *verdicts):
        return evidence_of([claim(text, *(verdict.label for verdict in verdicts))], list(verdicts))[0]

    def test_the_row_proves_a_conditional_crit_clause_with_both_arms(self):
        self.assertEqual(CONTRAST_PROOF[self.METRIC], LEARNED_CONTRAST)
        self.assertEqual(STATE_PROMISES[self.METRIC], STATE_PROMISES['spell_done_crit_chance'])
        self.assertIn(self.METRIC, PARTNERED_CONTRASTS)
        self.assertEqual(self.evidence(self.GIFT, self.arm(self.ABOVE, 50), self.arm(self.BELOW, 0)), [BEHAVIOUR])

    def test_a_conditional_clause_with_the_non_zero_arm_only_stays_data(self):
        self.assertEqual(self.evidence(self.GIFT, self.arm(self.ABOVE, 50)), [DATA])

    def test_a_critical_chance_wording_is_promised_and_still_needs_both_arms(self):
        ram = 'and increase its critical chance by $524615s2%.'
        self.assertTrue(conditional_text(ram))
        self.assertEqual(self.evidence(ram, self.arm(self.ABOVE, 10), self.arm(self.BELOW, 0)), [BEHAVIOUR])
        self.assertEqual(self.evidence(ram, self.arm(self.ABOVE, 10)), [DATA])
        self.assertEqual(self.evidence('and increase its critical damage by $s2%.', self.arm(self.ABOVE, 10),
                                       self.arm(self.BELOW, 0)), [DATA])

    def test_a_zero_gain_arm_alone_stays_data(self):
        self.assertEqual(self.evidence(self.GIFT, self.arm(self.BELOW, 0)), [DATA])
        self.assertEqual(self.evidence(self.PLAIN, self.arm(self.BELOW, 0)), [DATA])

    def test_an_unconditional_crit_clause_needs_the_non_zero_arm_only(self):
        self.assertEqual(self.evidence(self.PLAIN, self.arm(self.ABOVE, 10)), [BEHAVIOUR])

    def test_a_condition_contrast_stays_data(self):
        self.assertEqual(self.evidence(self.GIFT, self.arm(self.ABOVE, 50, CONDITION_CONTRAST),
                                       self.arm(self.BELOW, 0, CONDITION_CONTRAST)), [DATA])

    def test_a_clause_that_does_not_promise_crit_stays_data(self):
        damage = 'Increases the damage of Holy spells by $s1% on enemies above 80% health.'
        self.assertEqual(self.evidence(damage, self.arm(self.ABOVE, 50), self.arm(self.BELOW, 0)), [DATA])

    def test_a_partner_of_another_metric_does_not_count(self):
        other = self.arm(self.BELOW, 0, metric='spell_critical_damage')
        self.assertEqual(self.evidence(self.GIFT, self.arm(self.ABOVE, 50), other), [DATA])

    def test_the_partner_arm_may_sit_in_another_claim_of_the_same_row(self):
        clauses = [declared(self.GIFT, ('Increases your critical strike chance with Holy spells', self.ABOVE),
                            ('on enemies above 80% health', self.BELOW))]
        verdicts = [self.arm(self.ABOVE, 50), self.arm(self.BELOW, 0)]
        self.assertEqual(evidence_of(clauses, verdicts)[1].claim_evidence[0][0], BEHAVIOUR)

    def test_mutant_without_the_partner_gate_passes_the_one_arm_row(self):
        with mock.patch('coverage.partners_hold', lambda verdict, text, partners: True):
            self.assertEqual(self.evidence(self.GIFT, self.arm(self.ABOVE, 50)), [BEHAVIOUR])

    def test_mutant_with_every_sentence_plain_passes_the_one_arm_row(self):
        with mock.patch('coverage.PLAIN_CRIT_SENTENCE', re.compile(r'.*', re.DOTALL)):
            self.assertEqual(self.evidence(self.GIFT, self.arm(self.ABOVE, 50)), [BEHAVIOUR])

    def test_mutant_reading_its_own_row_only_misses_the_sibling_condition(self):
        clauses = [claim('While only 1 Abomination is active,', spell=1),
                   claim('Increases your critical strike chance by $s1%.', self.ABOVE, spell=1)]
        with mock.patch('coverage.spell_sentence', lambda clause, clauses: clause.get('clause', '')):
            self.assertEqual(evidence_of(clauses, [self.arm(self.ABOVE, 10)])[1].claim_evidence[1][0], BEHAVIOUR)

    def test_mutant_without_the_row_keeps_the_paired_arms_at_data(self):
        with mock.patch.dict(CONTRAST_PROOF):
            del CONTRAST_PROOF[self.METRIC]
            self.assertEqual(self.evidence(self.GIFT, self.arm(self.ABOVE, 50), self.arm(self.BELOW, 0)), [DATA])

    def test_every_hook_clause_of_the_sun_cleric_is_conditional(self):
        for text in (self.GIFT, 'Increases your critical strike chance on targets below 20% health by $s1%.',
                     'and your critical strike chance against Undead by $s2%.',
                     'Radiant Cascade is now guaranteed to critically strike on allies affected by Bless.'):
            with self.subTest(text=text):
                self.assertTrue(conditional_text(text))

    def test_only_a_plain_stat_sentence_is_unconditional(self):
        for text in (self.PLAIN, 'Increases your critical strike chance by $s1%',
                     "Increases the critical strike chance of Valkyr's Calling by $s1%.",
                     'Increases the critical strike chance of Gavels and Dawnbreak by $s1%.'):
            with self.subTest(text=text):
                self.assertFalse(conditional_text(text))

    def test_trigger_duration_stack_and_next_conditions_are_conditional(self):
        for text in ('Expending Angelic Presence increases your critical strike chance and healing by $681254s1% '
                     'for $681254d,',
                     'Casting Hammer of Kings now also increases your critical strike chance by $524998s1% for '
                     '$524998d.',
                     'Each stack of Sunwalker now increases the critical strike chance of Shine by $s1%.',
                     'Your Oath: Condemn now provides $s1% additional critical strike chance.',
                     'and critical strike chance of your next Argent Blade by $s1%.',
                     'Dawn Blade now increases the critical strike chance of Noctis Blade by $680495s1% for '
                     '$680495d.',
                     'melee haste, movement speed, and critical strike chance for $504790d.',
                     'the critical strike chance of your Ghouls is increased by $525388s2%',
                     'Increases your Holy critical strike chance by $s1%',
                     'Increases your critical strike chance with Fire spells by $s1%',
                     'Increases the critical strike chance of you and your Shadow Hound by $s1%.'):
            with self.subTest(text=text):
                self.assertTrue(conditional_text(text))

    def test_a_near_plain_clause_needs_the_zero_arm(self):
        near = 'Increases your critical strike chance by $s1% for $d.'
        self.assertEqual(self.evidence(near, self.arm(self.ABOVE, 10)), [DATA])
        self.assertEqual(self.evidence(near, self.arm(self.ABOVE, 10), self.arm(self.BELOW, 0)), [BEHAVIOUR])

    def test_a_condition_in_a_sibling_row_of_the_spell_needs_the_zero_arm(self):
        plain = 'Increases your critical strike chance by $s1%.'
        sibling = claim('While only 1 Abomination is active,', spell=1)
        self.assertEqual(self.evidence(plain, self.arm(self.ABOVE, 10)), [BEHAVIOUR])
        clauses = [sibling, claim(plain, self.ABOVE, spell=1)]
        self.assertEqual(evidence_of(clauses, [self.arm(self.ABOVE, 10)])[1].claim_evidence[1][0], DATA)
        both = [self.arm(self.ABOVE, 10), self.arm(self.BELOW, 0)]
        clauses = [sibling, claim(plain, self.ABOVE, self.BELOW, spell=1)]
        self.assertEqual(evidence_of(clauses, both)[1].claim_evidence[1][0], BEHAVIOUR)
        other_spell = [claim('While only 1 Abomination is active,', spell=2),
                       claim(plain, self.ABOVE, spell=1)]
        self.assertEqual(evidence_of(other_spell, [self.arm(self.ABOVE, 10)])[1].claim_evidence[1][0], BEHAVIOUR)

    def test_a_closed_zero_arm_does_not_count(self):
        self.assertEqual(self.evidence(self.GIFT, self.arm(self.ABOVE, 50), self.arm(self.BELOW, 0, status='closed')),
                         [DATA])

    def test_a_zero_arm_of_another_check_does_not_count(self):
        other = replace(self.arm(self.BELOW, 0), check=BEHAVIOUR_PARTY_STAT_RATIO)
        self.assertEqual(self.evidence(self.GIFT, self.arm(self.ABOVE, 50), other), [DATA])

    def test_a_zero_arm_of_the_condition_contrast_does_not_count(self):
        self.assertEqual(self.evidence(self.GIFT, self.arm(self.ABOVE, 50),
                                       self.arm(self.BELOW, 0, CONDITION_CONTRAST)), [DATA])


class CriticalBlockChancePartnerTest(unittest.TestCase):
    METRIC = 'critical_block_chance'
    ROW = 'Consuming the stacks increases your critical block chance and movement speed by $524859s1% for $524859d.'
    CLAIM = 'and critical block chance by $524859s1%'
    ARM = '680641 behaviour_metric_delta consume_block_crit'
    OFF = '680641 behaviour_metric_delta consume_block_crit_nostack'

    def arm(self, label, gain, contrast=LEARNED_CONTRAST, metric=METRIC, status='ok'):
        return replace(judged(label, BEHAVIOUR_METRIC_DELTA, metric, status=status, contrast=contrast),
                       expected=gain)

    def evidence(self, text, *verdicts):
        return evidence_of([claim(text, *(verdict.label for verdict in verdicts))], list(verdicts))[0]

    def test_the_read_is_a_readback_with_the_learned_contrast_and_the_partner_gate(self):
        self.assertEqual(METRIC_EVIDENCE[self.METRIC], READBACK)
        self.assertEqual(CONTRAST_PROOF[self.METRIC], LEARNED_CONTRAST)
        self.assertIn(self.METRIC, PARTNERED_CONTRASTS)
        self.assertEqual(STATE_PROMISES[self.METRIC], r'critical block')

    def test_a_consumption_clause_is_behaviour_with_the_non_zero_arm_and_the_condition_off_arm(self):
        self.assertEqual(self.evidence(self.CLAIM, self.arm(self.ARM, 10), self.arm(self.OFF, 0)), [BEHAVIOUR])

    def test_the_non_zero_arm_alone_stays_data(self):
        self.assertEqual(self.evidence(self.CLAIM, self.arm(self.ARM, 10)), [DATA])

    def test_the_zero_arm_alone_stays_data(self):
        self.assertEqual(self.evidence(self.CLAIM, self.arm(self.OFF, 0)), [DATA])

    def test_a_condition_contrast_stays_data(self):
        self.assertEqual(self.evidence(self.CLAIM, self.arm(self.ARM, 10, CONDITION_CONTRAST),
                                       self.arm(self.OFF, 0, CONDITION_CONTRAST)), [DATA])

    def test_a_clause_that_does_not_promise_critical_block_stays_data(self):
        speed = 'Consuming the stacks increases your movement speed by $524859s1% for $524859d.'
        self.assertEqual(self.evidence(speed, self.arm(self.ARM, 10), self.arm(self.OFF, 0)), [DATA])

    def test_a_partner_of_another_metric_does_not_count(self):
        other = self.arm(self.OFF, 0, metric='spell_critical_damage')
        self.assertEqual(self.evidence(self.CLAIM, self.arm(self.ARM, 10), other), [DATA])

    def test_mutant_without_the_partner_gate_passes_the_one_arm_claim(self):
        with mock.patch('coverage.partners_hold', lambda verdict, text, partners: True):
            self.assertEqual(self.evidence(self.CLAIM, self.arm(self.ARM, 10)), [BEHAVIOUR])

    def test_mutant_without_the_row_keeps_the_paired_arms_at_data(self):
        with mock.patch.dict(CONTRAST_PROOF):
            del CONTRAST_PROOF[self.METRIC]
            self.assertEqual(self.evidence(self.CLAIM, self.arm(self.ARM, 10), self.arm(self.OFF, 0)), [DATA])


class UseTimeContrastPartnerTest(unittest.TestCase):
    METRIC = 'spell_cast_time_ms'
    PLAIN = 'Reduces the cast time of Radiant Cascade by $s1%.'
    NEXT = 'Your next Illumination is instant cast'
    COST = 'and free of cost'
    ARM = '92137 behaviour_metric_delta instant'
    OFF = '92137 behaviour_metric_delta consumed'
    PLAIN_ARM = '807874 behaviour_metric_delta cast_time'

    def arm(self, label, gain, arms, contrast=LEARNED_CONTRAST, metric=METRIC, status='ok', measured=None,
            tolerance=1):
        stamped = judged(label, BEHAVIOUR_METRIC_DELTA, metric, status=status, contrast=contrast,
                         use_time_contrast={'arms': list(arms), 'gain': gain})
        return replace(stamped, measured=gain if measured is None else measured, expected=gain,
                       low=gain - tolerance, high=gain + tolerance)

    def plain(self, label, contrast=LEARNED_CONTRAST, metric=METRIC):
        return judged(label, BEHAVIOUR_METRIC_DELTA, metric, contrast=contrast)

    def evidence(self, text, *verdicts):
        return evidence_of([claim(text, *(verdict.label for verdict in verdicts))], list(verdicts))[0]

    def pair(self, metric=METRIC):
        arms = (self.ARM, self.OFF)
        return self.arm(self.ARM, -1500, arms, metric=metric), self.arm(self.OFF, 0, arms, metric=metric)

    def test_the_rows_stay_readbacks_without_a_base_contrast_proof(self):
        for metric in ('spell_cast_time_ms', 'spell_power_cost'):
            with self.subTest(metric=metric):
                self.assertEqual(METRIC_EVIDENCE[metric], READBACK)
                self.assertNotIn(metric, CONTRAST_PROOF)
                self.assertNotIn(metric, PARTNERED_CONTRASTS)
                self.assertNotIn(metric, STATE_PROMISES)
        self.assertTrue(conditional_text(self.PLAIN))

    def test_a_conditional_clause_is_behaviour_with_both_named_arms(self):
        self.assertEqual(self.evidence(self.NEXT, *self.pair()), [BEHAVIOUR])

    def test_a_cost_clause_is_behaviour_with_both_named_arms(self):
        self.assertEqual(self.evidence(self.COST, *self.pair('spell_power_cost')), [BEHAVIOUR])

    def test_a_plain_cast_time_sentence_needs_no_zero_arm(self):
        self.assertEqual(self.evidence(self.PLAIN, self.arm(self.PLAIN_ARM, -375, (self.PLAIN_ARM,))), [BEHAVIOUR])

    def test_the_non_zero_arm_alone_of_a_conditional_clause_stays_data(self):
        self.assertEqual(self.evidence(self.NEXT, self.arm(self.ARM, -1500, (self.ARM,))), [DATA])

    def test_the_zero_arm_alone_stays_data(self):
        self.assertEqual(self.evidence(self.NEXT, self.arm(self.OFF, 0, (self.OFF,))), [DATA])

    def test_a_named_arm_absent_among_the_partners_stays_data(self):
        effect, _ = self.pair()
        self.assertEqual(self.evidence(self.NEXT, effect), [DATA])

    def test_a_named_arm_that_did_not_opt_in_does_not_count(self):
        effect, _ = self.pair()
        self.assertEqual(self.evidence(self.NEXT, effect, self.plain(self.OFF)), [DATA])

    def test_a_condition_contrast_stays_data(self):
        arms = (self.ARM, self.OFF)
        self.assertEqual(self.evidence(self.NEXT, self.arm(self.ARM, -1500, arms, CONDITION_CONTRAST),
                                       self.arm(self.OFF, 0, arms, CONDITION_CONTRAST)), [DATA])

    def test_a_clause_that_does_not_promise_the_cast_time_stays_data(self):
        self.assertEqual(self.evidence('Your next Illumination heals more', *self.pair()), [DATA])

    def test_a_zero_gain_arm_under_an_unpromised_sentence_stays_data(self):
        self.assertEqual(self.evidence('Increases the healing of Radiant Cascade by $s1%.',
                                       self.arm(self.PLAIN_ARM, 0, (self.PLAIN_ARM,))), [DATA])

    def test_a_partner_of_another_metric_does_not_count(self):
        arms = (self.ARM, self.OFF)
        other = self.arm(self.OFF, 0, arms, metric='spell_power_cost')
        self.assertEqual(self.evidence(self.NEXT, self.arm(self.ARM, -1500, arms), other), [DATA])

    def test_an_entry_without_the_field_keeps_its_readback_data(self):
        self.assertEqual(self.evidence(self.PLAIN, self.plain(self.PLAIN_ARM)), [DATA])
        self.assertEqual(self.evidence(self.NEXT, self.plain(self.ARM), self.plain(self.OFF)), [DATA])

    def test_the_field_on_another_metric_changes_nothing(self):
        stamped = self.arm('1 behaviour_metric_delta cd', -1000, ('1 behaviour_metric_delta cd',), metric='cooldown_ms')
        self.assertEqual(self.evidence('Reduces the cooldown of Radiant Cascade by 1 sec.', stamped), [DATA])

    def test_a_no_effect_read_inside_a_wide_band_stays_data(self):
        self.assertEqual(self.evidence(self.PLAIN, self.arm(self.PLAIN_ARM, -375, (self.PLAIN_ARM,), measured=0,
                                                            tolerance=400)), [DATA])

    def test_a_band_of_half_the_gain_stays_data(self):
        self.assertEqual(self.evidence(self.PLAIN, self.arm(self.PLAIN_ARM, -375, (self.PLAIN_ARM,),
                                                            tolerance=187.5)), [DATA])

    def test_a_wide_zero_arm_does_not_fake_the_consumption(self):
        arms = (self.ARM, self.OFF)
        wide = self.arm(self.OFF, 0, arms, measured=-1500, tolerance=1500)
        self.assertEqual(self.evidence(self.NEXT, self.arm(self.ARM, -1500, arms), wide), [DATA])

    def test_a_declared_gain_the_verdict_did_not_judge_stays_data(self):
        absolute = replace(self.arm(self.PLAIN_ARM, -375, (self.PLAIN_ARM,)), measured=2500.0, expected=2125.0,
                           low=2124.0, high=2126.0)
        self.assertEqual(self.evidence(self.PLAIN, absolute), [DATA])

    def test_a_measured_gain_outside_its_band_stays_data(self):
        self.assertEqual(self.evidence(self.PLAIN, self.arm(self.PLAIN_ARM, -375, (self.PLAIN_ARM,), measured=0)),
                         [DATA])

    def test_mutant_trusting_the_declared_gain_passes_the_no_effect_read(self):
        def declared_only(verdict, text, partners):
            gains = [other.detail['use_time_contrast']['gain'] for other in partners]
            return any(gain != 0 for gain in gains)
        with mock.patch('coverage.use_time_partners_hold', declared_only):
            self.assertEqual(self.evidence(self.PLAIN, self.arm(self.PLAIN_ARM, -375, (self.PLAIN_ARM,), measured=0,
                                                                tolerance=400)), [BEHAVIOUR])

    def test_mutant_without_the_partner_gate_passes_the_one_arm_claim(self):
        with mock.patch('coverage.use_time_partners_hold', lambda verdict, text, partners: True):
            self.assertEqual(self.evidence(self.NEXT, self.arm(self.ARM, -1500, (self.ARM,))), [BEHAVIOUR])

    def test_mutant_without_the_opt_in_row_keeps_the_paired_arms_at_data(self):
        with mock.patch('coverage.USE_TIME_METRICS', frozenset()):
            self.assertEqual(self.evidence(self.NEXT, *self.pair()), [DATA])


class PlainCostClassKeyTest(unittest.TestCase):
    ALL = 'Reduces the cost of all spells and abilities by $s1%.'
    MANA = '706027 behaviour_metric_delta cost_mana'
    ENERGY = '706027 behaviour_metric_delta cost_energy'
    RAGE = '706027 behaviour_metric_delta cost_rage'
    ARMS = (MANA, ENERGY, RAGE)
    GAINS = {MANA: -16, ENERGY: -2, RAGE: -8}

    def arm(self, label, plain_cost=True, metric='spell_power_cost'):
        contrast = {'arms': list(self.ARMS), 'gain': self.GAINS[label], **({'plain_cost': True} if plain_cost else {})}
        stamped = judged(label, BEHAVIOUR_METRIC_DELTA, metric, contrast=LEARNED_CONTRAST,
                         use_time_contrast=contrast)
        gain = self.GAINS[label]
        return replace(stamped, measured=gain, expected=gain, low=gain, high=gain)

    def evidence(self, text, *verdicts):
        return evidence_of([claim(text, *(verdict.label for verdict in verdicts))], list(verdicts))[0]

    def test_the_all_spells_cost_sentence_counts_with_the_class_key_and_no_zero_arm(self):
        self.assertEqual(self.evidence(self.ALL, *(self.arm(label) for label in self.ARMS)), [BEHAVIOUR])

    def test_the_all_spells_cost_sentence_without_the_class_key_needs_a_zero_arm(self):
        self.assertEqual(self.evidence(self.ALL, *(self.arm(label, False) for label in self.ARMS)), [DATA])

    def test_the_class_key_does_not_exempt_another_cost_sentence(self):
        self.assertEqual(self.evidence('Reduces the mana cost of Serpent\'s Fang by $s1%.',
                                       *(self.arm(label) for label in self.ARMS)), [DATA])
        self.assertEqual(self.evidence('Your next spell costs $s1% less.',
                                       *(self.arm(label) for label in self.ARMS)), [DATA])

    def test_the_class_key_on_a_cast_time_read_exempts_nothing(self):
        self.assertEqual(self.evidence(self.ALL, *(self.arm(label, metric='spell_cast_time_ms')
                                                   for label in self.ARMS)), [DATA])

    def test_a_named_arm_absent_still_stays_data(self):
        self.assertEqual(self.evidence(self.ALL, self.arm(self.MANA), self.arm(self.ENERGY)), [DATA])

    def test_mutant_without_the_cost_sentence_keeps_the_arms_at_data(self):
        with mock.patch('coverage.PLAIN_COST_SENTENCE', re.compile(r'(?!)')):
            self.assertEqual(self.evidence(self.ALL, *(self.arm(label) for label in self.ARMS)), [DATA])


class ManaRegenPromiseTest(unittest.TestCase):
    LABEL = '560188 behaviour_metric_delta regen_interrupted'

    def evidence(self, text):
        verdict = judged(self.LABEL, BEHAVIOUR_METRIC_DELTA, 'mana_regen_interrupted', contrast=LEARNED_CONTRAST)
        return evidence_of([claim(text, self.LABEL)], [verdict])[0]

    def test_mana_to_regenerate_promises_the_interrupted_regeneration_read(self):
        self.assertEqual(self.evidence('Allows $s1% of your mana to regenerate while in combat.'), [BEHAVIOUR])

    def test_mana_regeneration_still_promises_it(self):
        self.assertEqual(self.evidence('Allows $s1% of your mana regeneration to continue while casting.'),
                         [BEHAVIOUR])

    def test_an_unpromised_clause_stays_data(self):
        self.assertEqual(self.evidence('Increases your Spirit by $s1%.'), [DATA])

    def test_mana_restored_every_period_promises_the_regeneration_read(self):
        label = '503323 behaviour_metric_delta regen_ally'
        own = judged(label, BEHAVIOUR_METRIC_DELTA, 'mana_regen', contrast=OWN_CAST_CONTRAST)
        for words in ('Call upon the power of the wind to empower an allied player, restoring $s1 mana every 5 '
                      'seconds for $d.', 'restores 33 mana every 5 sec.'):
            with self.subTest(words=words):
                self.assertEqual(evidence_of([claim(words, label)], [own])[0], [BEHAVIOUR])
        for words in ('Restores $s1 mana.', 'restoring $s1 health every 5 seconds for $d.',
                      'Your heals restore mana to the target.'):
            with self.subTest(words=words):
                self.assertEqual(evidence_of([claim(words, label)], [own])[0], [DATA])


class SummonPendingEvidenceTest(unittest.TestCase):
    def test_summon_pending_is_registered_as_event_evidence(self):
        label = '1200012 behaviour_metric_delta summon_ritual'
        self.assertEqual(METRIC_EVIDENCE['summon_pending'], EVENT)
        clauses = [claim('Once allies are inside, they may help summon party and raid members.', label)]
        self.assertEqual(evidence_of(clauses, [judged(label, BEHAVIOUR_METRIC_DELTA, 'summon_pending')])[0],
                         [BEHAVIOUR])
        self.assertEqual(evidence_of(clauses, [judged(label, BEHAVIOUR_METRIC_DELTA, 'summon_pending',
                                                      status='alert')])[0], [UNPROVEN])
        unclassed = {key: kind for key, kind in METRIC_EVIDENCE.items() if key != 'summon_pending'}
        with mock.patch.dict(METRIC_EVIDENCE, unclassed, clear=True), self.assertRaises(EvidenceError):
            evidence_of(clauses, [judged(label, BEHAVIOUR_METRIC_DELTA, 'summon_pending')])


class WitchHunterExtraMetricsEvidenceTest(unittest.TestCase):
    def test_new_state_metrics_prove_matching_clauses(self):
        cases = (
            ('stealth_detection', 'Increases your stealth detection significantly.'),
            ('reputation_gain', 'Increase reputation gains of your party by $s1% for $d.'),
            ('pet_entry', 'Dismiss your Shadow Hound.'),
            ('pet_health', 'Coalesces the shadows, bringing back your Shadow Hound from the dead.'),
            ('reaction_to', 'While active you will appear as neutral to all aggressive creatures.'),
            ('display_id', 'Take on the form of the target enemy Undead or Demon.'),
            ('display_of_creature', 'Take on the form of the target enemy Undead or Demon.'),
        )
        for metric, text in cases:
            with self.subTest(metric=metric):
                label = f'1 behaviour_metric_delta {metric}'
                self.assertEqual(METRIC_EVIDENCE[metric], STATE)
                read = judged(label, BEHAVIOUR_METRIC_DELTA, metric, contrast=LEARNED_CONTRAST)
                self.assertEqual(evidence_of([claim(text, label)], [read])[0], [BEHAVIOUR])
                self.assertEqual(evidence_of([claim('Deals 50 Fire damage.', label)], [read])[0], [DATA])
                unlearned = judged(label, BEHAVIOUR_METRIC_DELTA, metric)
                self.assertEqual(evidence_of([claim(text, label)], [unlearned])[0], [DATA])
        for metric in ('display_id', 'display_of_creature'):
            label = f'1 behaviour_metric_delta {metric}_form_guard'
            read = judged(label, BEHAVIOUR_METRIC_DELTA, metric, contrast=LEARNED_CONTRAST)
            self.assertEqual(evidence_of([claim('Deals 50 Fire damage while in this form.', label)], [read])[0], [DATA])


class CreatureTypeEvidenceTest(unittest.TestCase):
    def test_a_learned_creature_type_read_proves_a_demon_clause(self):
        label = '804345 behaviour_metric_delta demon_type'
        self.assertEqual(METRIC_EVIDENCE['creature_type'], STATE)
        learned = judged(label, BEHAVIOUR_METRIC_DELTA, 'creature_type', contrast=LEARNED_CONTRAST)
        for words in ('You are a demon.', 'Your creature type becomes Demon.', 'You count as one of the demons.'):
            with self.subTest(words=words):
                self.assertEqual(evidence_of([claim(words, label)], [learned])[0], [BEHAVIOUR])
        for words in ('Your Demonfire now deals $s1% more damage.', 'Increases your Demonic Rage by 1.',
                      'Embrace your inner demonic power.'):
            with self.subTest(words=words):
                self.assertEqual(evidence_of([claim(words, label)], [learned])[0], [DATA])
        unlearned = judged(label, BEHAVIOUR_METRIC_DELTA, 'creature_type')
        self.assertEqual(evidence_of([claim('You are a demon.', label)], [unlearned])[0], [DATA])
        unclassed = {key: kind for key, kind in METRIC_EVIDENCE.items() if key != 'creature_type'}
        with mock.patch.dict(METRIC_EVIDENCE, unclassed, clear=True), self.assertRaises(EvidenceError):
            evidence_of([claim('You are a demon.', label)], [learned])


class GeneratedMetricEvidenceTests(unittest.TestCase):
    def expectation(self, check: str, **model) -> Expectation:
        return Expectation(f'1 {check}', check, 1, 1, None, '1', 'rule', model)

    def test_spell_charges_reads_back_like_cooldown_ms(self):
        self.assertEqual(METRIC_EVIDENCE['spell_charges'], READBACK)
        self.assertEqual(METRIC_EVIDENCE['spell_charges'], METRIC_EVIDENCE['cooldown_ms'])

    def test_a_pet_aura_amplitude_reads_back_like_an_aura_amplitude(self):
        self.assertEqual(METRIC_EVIDENCE['pet_aura_amplitude_ms'], READBACK)
        self.assertEqual(METRIC_EVIDENCE['pet_aura_amplitude_ms'], METRIC_EVIDENCE['aura_amplitude_ms'])
        coverage_module.require_generated_metric_evidence(
            [self.expectation(BEHAVIOUR_METRIC_DELTA, metric='pet_aura_amplitude_ms')])
        label = '300398 behaviour_metric_delta lesser_interval'
        learned = judged(label, BEHAVIOUR_METRIC_DELTA, 'pet_aura_amplitude_ms', contrast=LEARNED_CONTRAST)
        clause = claim('and regenerates ${$m2+$ppl2} of its mana every $t2 sec.', label)
        self.assertEqual(evidence_of([clause], [learned])[0], [DATA])
        unclassed = {key: kind for key, kind in METRIC_EVIDENCE.items() if key != 'pet_aura_amplitude_ms'}
        with mock.patch.dict(METRIC_EVIDENCE, unclassed, clear=True), \
                self.assertRaisesRegex(EvidenceError, "metric 'pet_aura_amplitude_ms' has no evidence class"):
            coverage_module.require_generated_metric_evidence(
                [self.expectation(BEHAVIOUR_METRIC_DELTA, metric='pet_aura_amplitude_ms')])

    def test_a_judged_metric_without_an_evidence_class_is_refused_at_generation(self):
        with self.assertRaisesRegex(EvidenceError, "metric 'no_such_metric' has no evidence class"):
            coverage_module.require_generated_metric_evidence(
                [self.expectation(BEHAVIOUR_METRIC_DELTA, metric='no_such_metric')])

    def test_known_metrics_and_checks_judged_without_a_metric_pass(self):
        coverage_module.require_generated_metric_evidence([
            self.expectation(BEHAVIOUR_METRIC_DELTA, metric='spell_charges'),
            self.expectation(BEHAVIOUR_METRIC_DELTA, metric='no_such_metric', evidence_metric='aura'),
            self.expectation(BEHAVIOUR_CHARGE_RECHARGE, metric='no_such_metric')])


if __name__ == '__main__':
    unittest.main()
