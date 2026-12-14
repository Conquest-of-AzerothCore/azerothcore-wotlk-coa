import copy
from dataclasses import asdict, replace
import hashlib
import json
import math
from pathlib import Path
import re
import shutil
import sys
import tempfile
import unittest

from compare import STATUSES, class_entry
from hits import EXCLUDED_OUTCOME_MARGIN, MAX_SCENARIO_MS, Unmodelled
from proc_critical import KEY, SUPPRESSOR, control_hits, critical_rating
from procs import (PART_BUDGET_MS, PER_TRIGGER, PER_TRIGGER_SOURCE, PROC_CHECK, proc_label, proc_plan, proc_scenario,
                   proc_status_expectation, shares_aura, shares_proc_spell, trials_needed, trigger_boundaries,
                   trigger_key, wilson_interval)
from profile import DBC_DIR
from test_compare import CLASS_FILE, Workspace, assert_step, constant_reader
from tooltip import Displayed, Records
from values import Expectation, dataset

sys.path.append(str(Path(__file__).resolve().parents[1]))
import batch
import run

Z_99 = 2.576
HALF_WIDTH = 0.025
SCOURGEBANE = 92111
WARRIOR_OF_DAWN = 560648
OATH_OF_VINDICATION = 805332
VINDICATION = 573324
RETRIBUTION = 707391
ARGENT_BLADE_MAX_RANK = 807268
SCOURGEBANE_STRIKE = 801832
UPPER_HAND = 802295
CHANCE_TOKEN = '$520007h'
PROC_LABEL = '92111 proc_rate'
PROC_KEY = 'conformance-templar-proc-92111-part-1'
SECOND_KEY = 'conformance-templar-proc-92111-part-2'
LABELS = {'trials': '92111 proc trials', 'events': '92111 proc events', 'attempts': '92111 proc attempts',
          'aura': '92111 proc aura'}
STRIKE_TRIALS = '92111 proc trials spell_damage_count 801832'
READINGS = [{'name': 'auto attacks only', 'labels': [LABELS['trials']]},
            {'name': 'every direct damage event', 'labels': [LABELS['trials'], STRIKE_TRIALS]}]
LIGHTS_ECHO = (520017, 520883)
ARGENT_BLADE_FIRST_RANK = 804929
SCRIPTED_IN_CODE = {504808, 520017, 520883, 572548, 572554, 706325, 804571, 805332}
CONDEMNATION = 706325
BLADE_OF_FAITH = 803880
BLADE_OF_FAITH_TICK_MS = 3000
OATH_CHAIN = 704576
ZEALOTRY_STRIKE = 801450
TRANSCENDENT_GUARDIAN = 804571
TEMPLE_GUARDIAN = 803792
GUARDIAN_LABEL = '804571 proc_rate'
GUARDIAN_KEY = 'conformance-templar-proc-804571-part-1'
GUARDIAN_LABELS = {'trials': '804571 proc trials', 'events': '804571 proc events', 'attempts': '804571 proc attempts',
                   'aura': '804571 proc aura'}
CHARGE_POOL = '804571 proc charge pool'
HANDLER = re.compile(r'^Ascension\w+\.cpp:\d+-\d+ ')
TOKEN_SPELL = re.compile(r'\$(\d*)[hH]$')
LIGHTKEEPER = 560835
LIGHTKEEPER_PARRY = 561016
LIGHTKEEPER_BURST = 561277
CONDEMN = 804906
PULVERIZING = 524620
PULVERIZING_STRIKE = 524619
MIGHT_OF_AGGRAMAR = 803163
MIGHT_OF_AGGRAMAR_STACK = 803164
RIGHTEOUS_UPHEAVAL = 501562


def templar_proc(aura):
    return next(entry for entry in CLASS_FILE['procs'] if entry['aura'] == aura)


def proc_model(minimum=1699, parts=1, trigger=None, events_per_proc=1, readings=None):
    model = {'part': 0, 'parts': parts, 'chance_pct': 20.0, 'minimum_trials': minimum, 'scheduled_attempts': 2549,
            'part_attempts': 2549, 'attempt_ms': 2500, 'trigger': trigger or {'action': 'attack', 'spell': 0},
            'proc_spell': SCOURGEBANE_STRIKE, 'event_metric': 'spell_cast_count',
            'events_per_proc': events_per_proc, 'measurements': LABELS}
    if readings:
        model['readings'] = readings
    return model


def proc_expectation(**model):
    return Expectation(PROC_LABEL, PROC_CHECK, SCOURGEBANE, SCOURGEBANE, None, CHANCE_TOKEN,
                       'Wilson 99% interval of the proc rate', proc_model(**model))


def proc_steps(trials, events, aura=1, strikes=None):
    steps = [assert_step(LABELS['aura'], str(aura)), assert_step(LABELS['trials'], str(trials)),
             assert_step(LABELS['events'], str(events)), assert_step(LABELS['attempts'], str(trials))]
    if strikes is not None:
        steps.append(assert_step(STRIKE_TRIALS, str(strikes)))
    return steps


def charge_label(attempt):
    return f'804571 proc charges {attempt}'


def guardian_expectation(attempts):
    model = {'part': 0, 'parts': 1, 'chance_pct': 40.0, 'minimum_trials': attempts - 1, 'scheduled_attempts': attempts,
             'part_attempts': attempts, 'attempt_ms': 1500,
             'trigger': {'action': 'cast', 'spell': TEMPLE_GUARDIAN, 'target': 'ally'},
             'proc_spell': TEMPLE_GUARDIAN, 'event_metric': 'spell_charges', 'events_per_proc': 1,
             'measurements': GUARDIAN_LABELS, 'charge_pool': CHARGE_POOL,
             'event_labels': [charge_label(attempt) for attempt in range(1, attempts + 1)],
             'readings': [{'name': 'casts at the ally', 'labels': [GUARDIAN_LABELS['attempts']],
                           'minus_events': False}]}
    return Expectation(GUARDIAN_LABEL, PROC_CHECK, TRANSCENDENT_GUARDIAN, TRANSCENDENT_GUARDIAN, None, '$h', 'rule',
                       model)


def guardian_steps(charges, completed, pool=3):
    steps = [assert_step(GUARDIAN_LABELS['aura'], '1'), assert_step(CHARGE_POOL, str(pool)),
             assert_step(GUARDIAN_LABELS['trials'], str(completed)),
             assert_step(GUARDIAN_LABELS['attempts'], str(completed))]
    return steps + [assert_step(charge_label(attempt), str(left)) for attempt, left in enumerate(charges, 1)]


def casts_of(scenario):
    return [step for step in scenario['steps'] if step['action'] == 'cast']


def chance_reader(value=20.0, text=CHANCE_TOKEN):
    return constant_reader(Displayed(text, value, None, 'chance_pct'))


class TrialsTest(unittest.TestCase):
    def test_trials_put_the_99_percent_half_width_at_two_and_a_half_points(self):
        self.assertEqual(trials_needed(0.20), math.ceil(Z_99 ** 2 * 0.16 / HALF_WIDTH ** 2))
        self.assertEqual(trials_needed(0.20), 1699)

    def test_a_certain_or_impossible_proc_has_no_rate_to_measure(self):
        for chance in (0.0, 1.0, -0.1, 1.5):
            with self.assertRaises(ValueError):
                trials_needed(chance)

    def test_wilson_interval_of_the_expected_count_holds_the_chance(self):
        low, high = wilson_interval(340, 1699)
        self.assertLess(low, 0.20)
        self.assertGreater(high, 0.20)

    def test_wilson_interval_of_a_low_count_excludes_the_chance(self):
        low, high = wilson_interval(250, 1699)
        self.assertLess(high, 0.20)
        self.assertGreater(low, 0.0)

    def test_attempt_trials_count_strikers_of_an_avoided_proc_and_trials_per_attempt_otherwise(self):
        from proc_avoided import AVOIDED
        from procs import attempt_trials
        self.assertEqual(attempt_trials({'aura': 1, 'trigger': {'action': 'cast', 'spell': 2}}), 1)
        self.assertEqual(
            attempt_trials({'aura': 1, 'trigger': {'action': 'cast', 'spell': 2}, 'trials_per_attempt': 2}), 2)
        self.assertEqual(attempt_trials({'aura': 1, 'trigger': {'action': AVOIDED, 'strikers': 3}}), 3)
        for invalid in (0, True, False, 2.0):
            with self.subTest(invalid=invalid), self.assertRaises(ValueError):
                attempt_trials({'aura': 1, 'trigger': {'action': 'cast', 'spell': 2}, 'trials_per_attempt': invalid})


def first_step(steps, action):
    return next(index for index, step in enumerate(steps) if step['action'] == action)


class ProcCompareTest(unittest.TestCase):
    def setUp(self):
        self.workspace = Workspace()

    def tearDown(self):
        self.workspace.close()

    def verdict(self, reader=None):
        manifest, results = self.workspace.manifest()
        from compare import compare
        verdicts = [verdict for verdict in compare(manifest, results, tooltips=reader or chance_reader())
                    if verdict.check == PROC_CHECK]
        self.assertEqual(len(verdicts), 1)
        return verdicts[0]

    def test_rate_whose_interval_holds_the_tooltip_chance_is_ok(self):
        self.workspace.scenario(PROC_KEY, 'proc', [proc_expectation()], steps=proc_steps(1699, 340))
        verdict = self.verdict()
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.expected, 0.20)
        self.assertAlmostEqual(verdict.measured, 340 / 1699)
        self.assertEqual((verdict.low, verdict.high), wilson_interval(340, 1699))
        self.assertIn('1699 trials', verdict.explanation)

    def test_rate_whose_interval_excludes_the_tooltip_chance_is_an_alert(self):
        self.workspace.scenario(PROC_KEY, 'proc', [proc_expectation()], steps=proc_steps(1699, 250))
        self.assertEqual(self.verdict().status, 'alert')

    def test_parts_are_summed_into_one_verdict(self):
        self.workspace.scenario(PROC_KEY, 'proc', [proc_expectation(parts=2)], steps=proc_steps(850, 170))
        self.workspace.scenario(SECOND_KEY, 'proc', [proc_expectation(parts=2)], steps=proc_steps(849, 170))
        verdict = self.verdict()
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.measured, 340 / 1699)
        self.assertIn('2 of 2 parts', verdict.explanation)

    def test_too_few_trials_are_insufficient_even_on_the_exact_rate(self):
        self.workspace.scenario(PROC_KEY, 'proc', [proc_expectation(parts=2)], steps=proc_steps(850, 170))
        verdict = self.verdict()
        self.assertEqual(verdict.status, 'insufficient_trials')
        self.assertIn('1 of 2 parts', verdict.explanation)

    def test_a_short_manifest_judges_its_kept_parts_against_the_scaled_minimum(self):
        from compare import compare
        from short import SHORT_KEY
        self.workspace.scenario(PROC_KEY, 'proc', [proc_expectation(parts=2)], steps=proc_steps(850, 170))
        manifest, results = self.workspace.manifest()
        document = json.loads(manifest.read_text(encoding='utf-8'))
        document[SHORT_KEY] = {'budget': 850, 'families': {PROC_LABEL: {'check': PROC_CHECK, 'parts': 2, 'kept': 1,
                                                                        'part_trials': 850, 'keys': [PROC_KEY]}},
                               'unchanged': {}}
        manifest.write_text(json.dumps(document), encoding='utf-8')
        verdict = next(verdict for verdict in compare(manifest, results, tooltips=chance_reader())
                       if verdict.check == PROC_CHECK)
        self.assertEqual(verdict.status, 'ok')
        self.assertIn('1 of 1 parts', verdict.explanation)

    def test_several_events_per_proc_count_one_proc(self):
        self.workspace.scenario(PROC_KEY, 'proc', [proc_expectation(events_per_proc=2)],
                                steps=proc_steps(1699, 680))
        verdict = self.verdict()
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.measured, 340 / 1699)

    def test_failed_trigger_casts_lower_the_trials_and_are_named(self):
        trigger = {'action': 'cast', 'spell': ARGENT_BLADE_MAX_RANK}
        self.workspace.scenario(PROC_KEY, 'proc', [proc_expectation(trigger=trigger)], steps=proc_steps(1600, 320))
        self.workspace.cast_failures[PROC_KEY] = [{'spell': str(ARGENT_BLADE_MAX_RANK), 'reason': '22'}] * 3
        verdict = self.verdict()
        self.assertEqual(verdict.status, 'insufficient_trials')
        self.assertIn('3 x SPELL_FAILED_CASTER_AURASTATE (22)', verdict.explanation)

    def test_no_usable_trial_after_failed_casts_is_unmeasured(self):
        trigger = {'action': 'cast', 'spell': ARGENT_BLADE_MAX_RANK}
        self.workspace.scenario(PROC_KEY, 'proc', [proc_expectation(trigger=trigger)], steps=proc_steps(0, 0))
        self.workspace.cast_failures[PROC_KEY] = [{'spell': str(ARGENT_BLADE_MAX_RANK), 'reason': '22'}]
        self.assertEqual(self.verdict().status, 'unmeasured')

    def test_part_without_the_proc_aura_is_not_counted(self):
        self.workspace.scenario(PROC_KEY, 'proc', [proc_expectation()], steps=proc_steps(1699, 0, aura=0))
        verdict = self.verdict()
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn(PROC_KEY, verdict.explanation)

    def test_chance_token_missing_from_the_tooltip_is_an_alert(self):
        self.workspace.scenario(PROC_KEY, 'proc', [proc_expectation()], steps=proc_steps(1699, 340))
        verdict = self.verdict(chance_reader(text='$h'))
        self.assertEqual(verdict.status, 'alert')
        self.assertIn(CHANCE_TOKEN, verdict.explanation)

    def test_chance_changed_since_generation_is_an_alert(self):
        self.workspace.scenario(PROC_KEY, 'proc', [proc_expectation()], steps=proc_steps(1699, 170))
        verdict = self.verdict(chance_reader(value=10.0))
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('generated as 20%', verdict.explanation)

    def test_more_procs_than_trials_is_an_alert(self):
        self.workspace.scenario(PROC_KEY, 'proc', [proc_expectation(minimum=10)], steps=proc_steps(10, 11))
        self.assertEqual(self.verdict().status, 'alert')

    def test_more_procs_than_trials_is_an_alert_even_below_the_minimum(self):
        self.workspace.scenario(PROC_KEY, 'proc', [proc_expectation()], steps=proc_steps(10, 11))
        self.assertEqual(self.verdict().status, 'alert')

    def test_readings_that_disagree_are_an_ambiguous_tooltip_showing_each(self):
        self.workspace.scenario(PROC_KEY, 'proc', [proc_expectation(readings=READINGS)],
                                steps=proc_steps(1699, 340, strikes=340))
        verdict = self.verdict()
        self.assertEqual(verdict.status, 'ambiguous_tooltip')
        low, high = wilson_interval(340, 2039)
        self.assertLess(high, 0.20)
        self.assertIn('auto attacks only: 340 procs in 1699 trials', verdict.explanation)
        self.assertIn(f'every direct damage event: 340 procs in 2039 trials, rate {340 / 2039:.4f}, '
                      f'Wilson 99% interval [{low:.4f}, {high:.4f}]: alert', verdict.explanation)
        self.assertIn(': ok', verdict.explanation)

    def test_readings_that_agree_give_their_common_verdict(self):
        self.workspace.scenario(PROC_KEY, 'proc', [proc_expectation(readings=READINGS)],
                                steps=proc_steps(1699, 380, strikes=20))
        verdict = self.verdict()
        self.assertEqual(verdict.status, 'ok')
        self.assertEqual((verdict.low, verdict.high), wilson_interval(380, 1699))
        self.assertIn('every direct damage event: 380 procs in 1719 trials', verdict.explanation)

    def test_events_beyond_the_completed_player_casts_are_the_procs(self):
        trigger = {'action': 'cast', 'spell': ARGENT_BLADE_MAX_RANK}
        extra = f'92111 proc events spell_cast_count {ARGENT_BLADE_MAX_RANK}'
        model = proc_model(trigger=trigger, readings=[
            {'name': 'player casts only', 'labels': [LABELS['trials']], 'minus_events': True},
            {'name': 'every strike', 'labels': [LABELS['trials']], 'minus_events': False}])
        model.update({'part_attempts': 1700, 'exclude_trigger_casts': True,
                      'event_labels': [LABELS['events'], extra]})
        expectation = Expectation(PROC_LABEL, PROC_CHECK, SCOURGEBANE, SCOURGEBANE, None, CHANCE_TOKEN, 'rule', model)
        steps = proc_steps(2039, 0) + [assert_step(extra, '2039')]
        self.workspace.scenario(PROC_KEY, 'proc', [expectation], steps=steps)
        self.workspace.cast_failures[PROC_KEY] = [{'spell': str(ARGENT_BLADE_MAX_RANK), 'reason': '22'}]
        verdict = self.verdict()
        self.assertEqual(verdict.status, 'ambiguous_tooltip')
        self.assertIn('player casts only: 340 procs in 1699 trials', verdict.explanation)
        self.assertIn('every strike: 340 procs in 2039 trials', verdict.explanation)
        self.assertIn(f'minus the completed player casts of {ARGENT_BLADE_MAX_RANK}', verdict.explanation)

    def test_extra_attacks_subtracted_per_event_leave_the_primary_swings(self):
        primary = [{'name': 'primary swings', 'labels': [LABELS['trials']], 'minus_events': True,
                    'minus_events_factor': 2}]
        self.workspace.scenario(PROC_KEY, 'proc', [proc_expectation(readings=primary)], steps=proc_steps(2400, 340))
        verdict = self.verdict()
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.measured, 340 / 1720)
        self.assertIn('primary swings: 340 procs in 1720 trials', verdict.explanation)

    def test_one_swing_subtracted_per_extra_attack_proc_alerts(self):
        one = [{'name': 'primary swings', 'labels': [LABELS['trials']], 'minus_events': True}]
        self.workspace.scenario(PROC_KEY, 'proc', [proc_expectation(readings=one)], steps=proc_steps(2400, 340))
        verdict = self.verdict()
        self.assertEqual(verdict.status, 'alert')
        self.assertAlmostEqual(verdict.measured, 340 / 2060)

    def test_readings_that_agree_on_an_alert_stay_an_alert(self):
        self.workspace.scenario(PROC_KEY, 'proc', [proc_expectation(readings=READINGS)],
                                steps=proc_steps(1699, 0, strikes=0))
        self.assertEqual(self.verdict().status, 'alert')

    def single_reading_verdict(self, entry, aura, procs, trials, chance):
        self.workspace.close()
        self.workspace = Workspace()
        scenario, [expectation] = proc_scenario(CLASS_FILE, entry)
        labels = expectation.model['measurements']
        [reading] = expectation.model['readings']
        extra_labels = [label for label in reading['labels'] if label != labels['trials']]
        steps = [assert_step(labels['aura'], '1'), assert_step(labels['events'], str(procs)),
                 assert_step(labels['trials'], str(trials))] + [assert_step(label, '0') for label in extra_labels]
        self.workspace.scenario(f'conformance-templar-proc-{entry["aura"]}-{entry["proc_spell"]}', 'proc',
                                [expectation], steps=steps, spell=aura, rank=aura)
        return self.verdict(chance_reader(chance, entry['chance_token']))

    def test_scourgebane_counts_at_most_one_strike_per_landed_swing(self):
        entry = templar_proc(SCOURGEBANE)
        self.assertNotIn('trial_readings', entry)
        self.assertEqual(entry[PER_TRIGGER], 1)
        self.assertIn('owner ruling 2026-11-11', entry[PER_TRIGGER_SOURCE])
        self.assertIn('Scourgebane does not proc off itself.', entry[PER_TRIGGER_SOURCE])

    def test_lightkeeper_and_condemnation_keep_only_the_tick_reading(self):
        for aura, proc_spell in ((LIGHTKEEPER, LIGHTKEEPER_PARRY), (LIGHTKEEPER, LIGHTKEEPER_BURST),
                                 (CONDEMNATION, ZEALOTRY_STRIKE)):
            with self.subTest(proc_spell=proc_spell):
                entry = next(entry for entry in CLASS_FILE['procs']
                            if entry['aura'] == aura and entry['proc_spell'] == proc_spell)
                self.assertEqual([reading['name'] for reading in entry['trial_readings']], ['each damage tick'])
                self.assertNotIn('readings_question', entry)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_lightkeeper_parry_single_reading_holds_the_tooltip_chance(self):
        entry = next(entry for entry in CLASS_FILE['procs']
                    if entry['aura'] == LIGHTKEEPER and entry['proc_spell'] == LIGHTKEEPER_PARRY)
        verdict = self.single_reading_verdict(entry, LIGHTKEEPER, 695, 4472, 15.0)
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.measured, 695 / 4472)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_lightkeeper_burst_single_reading_holds_the_tooltip_chance(self):
        entry = next(entry for entry in CLASS_FILE['procs']
                    if entry['aura'] == LIGHTKEEPER and entry['proc_spell'] == LIGHTKEEPER_BURST)
        verdict = self.single_reading_verdict(entry, LIGHTKEEPER, 668, 4472, 15.0)
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.measured, 668 / 4472)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_condemnation_single_reading_holds_the_tooltip_chance(self):
        entry = templar_proc(CONDEMNATION)
        verdict = self.single_reading_verdict(entry, CONDEMNATION, 622, 4134, 15.0)
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.measured, 622 / 4134)

    def test_ambiguous_and_unmodelled_entries_are_never_ok(self):
        for status in ('ambiguous_tooltip', 'unmodelled'):
            entry = {'aura': 572548, 'name': 'Blade Sermon', 'chance_token': '$h', 'status': status,
                     'reason': 'the tooltip does not say what triggers Zealotry'}
            expectation = proc_status_expectation(entry)
            self.assertEqual(expectation.check, PROC_CHECK)
            self.fresh_scenario(expectation)
            manifest, results = self.workspace.manifest()
            from compare import compare
            verdicts = compare(manifest, results, tooltips=chance_reader())
            self.assertEqual([verdict.status for verdict in verdicts], [status])
            self.assertIn('Zealotry', verdicts[0].explanation)

    def fresh_scenario(self, expectation):
        self.workspace.close()
        self.workspace = Workspace()
        (self.workspace.root / 'out').mkdir(parents=True)
        self.workspace.scenarios.append({'key': 'conformance-templar-proc-572548', 'file': None, 'sha256': None,
                                         'kind': 'proc', 'spell_id': 572548, 'spell_name': 'Blade Sermon',
                                         'rank_id': 572548, 'tokens': [],
                                         'expectations': [asdict(expectation)]})

    def test_charges_left_after_each_cast_give_the_refunded_charges(self):
        charges = [3] * 4 + [2] * 6
        self.workspace.scenario(GUARDIAN_KEY, 'proc', [guardian_expectation(10)], steps=guardian_steps(charges, 10),
                                spell=TRANSCENDENT_GUARDIAN, rank=TRANSCENDENT_GUARDIAN)
        verdict = self.verdict(chance_reader(40.0, '$h'))
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.measured, 4 / 10)
        self.assertIn('casts at the ally: 4 procs in 10 trials', verdict.explanation)
        self.assertIn(f'charges of {TEMPLE_GUARDIAN} left after each cast', verdict.explanation)
        self.assertNotIn(charge_label(2), verdict.explanation)

    def test_a_failed_cast_keeps_its_restored_charges_without_a_proc(self):
        charges = [3] * 4 + [2] * 5 + [3]
        self.workspace.scenario(GUARDIAN_KEY, 'proc', [guardian_expectation(10)], steps=guardian_steps(charges, 9),
                                spell=TRANSCENDENT_GUARDIAN, rank=TRANSCENDENT_GUARDIAN)
        self.workspace.cast_failures[GUARDIAN_KEY] = [{'spell': str(TEMPLE_GUARDIAN), 'reason': '67'}]
        verdict = self.verdict(chance_reader(40.0, '$h'))
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.measured, 4 / 9)
        self.assertIn('SPELL_FAILED_NOT_READY (67)', verdict.explanation)

    def test_no_refunded_charge_in_many_casts_is_an_alert(self):
        self.workspace.scenario(GUARDIAN_KEY, 'proc', [guardian_expectation(40)], steps=guardian_steps([2] * 40, 40),
                                spell=TRANSCENDENT_GUARDIAN, rank=TRANSCENDENT_GUARDIAN)
        verdict = self.verdict(chance_reader(40.0, '$h'))
        self.assertEqual(verdict.status, 'alert')
        self.assertAlmostEqual(verdict.measured, 0.0)

    def test_statuses_include_every_proc_verdict(self):
        for status in ('ok', 'alert', 'ambiguous_tooltip', 'unmodelled', 'insufficient_trials', 'unmeasured'):
            self.assertIn(status, STATUSES)


def per_trigger_expectation(triggers, minimum=1699, aura=SCOURGEBANE):
    entry = templar_proc(aura)
    _, [expectation] = proc_scenario(CLASS_FILE, entry)
    model = {**expectation.model, 'part': 0, 'parts': 1, 'part_attempts': triggers, 'minimum_trials': minimum,
             'trigger_boundaries': trigger_boundaries(entry, triggers)}
    return replace(expectation, model=model)


def per_trigger_steps(outcomes, aura=1, proc=SCOURGEBANE):
    boundaries = trigger_boundaries(templar_proc(proc), len(outcomes))
    steps, hits, events = [assert_step(f'{proc} proc aura', str(aura))], 0, 0
    for index, boundary in enumerate(boundaries):
        if index:
            hits, events = hits + outcomes[index - 1][0], events + outcomes[index - 1][1]
        steps += [assert_step(boundary['hits'], str(hits))] + [assert_step(label, str(events))
                                                               for label in boundary['events']]
    return steps


def swings(*counts):
    return [outcome for procs, count in enumerate(counts) for outcome in [(1, procs)] * count]


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class PerTriggerCompareTest(unittest.TestCase):
    def setUp(self):
        self.workspace = Workspace()

    def tearDown(self):
        self.workspace.close()

    def verdict(self, outcomes, reader=None, minimum=1699, steps=None):
        expectation = per_trigger_expectation(len(outcomes), minimum)
        self.workspace.scenario(PROC_KEY, 'proc', [expectation], steps=steps or per_trigger_steps(outcomes),
                                spell=SCOURGEBANE, name='Scourgebane', rank=SCOURGEBANE)
        manifest, results = self.workspace.manifest()
        from compare import compare
        [verdict] = [verdict for verdict in compare(manifest, results, tooltips=reader or chance_reader())
                     if verdict.check == PROC_CHECK]
        return verdict

    def test_one_strike_in_a_fifth_of_the_swings_is_ok(self):
        verdict = self.verdict(swings(1360, 340))
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.measured, 0.2)
        self.assertIn('no one-hit trigger gave more than 1 proc', verdict.explanation)
        self.assertIn('340 of 1700 one-hit triggers gave a proc', verdict.explanation)

    def test_a_chaining_server_is_an_alert_even_at_a_fifth_of_the_swings(self):
        verdict = self.verdict(swings(1225, 238, 66, 9, 2), minimum=1540)
        self.assertEqual(verdict.status, 'alert')
        self.assertAlmostEqual(verdict.measured, 315 / 1540)
        self.assertIn('77 of 1540 one-hit triggers gave more than 1 proc (at most 4)', verdict.explanation)
        self.assertIn('procs per one-hit trigger 0: 1225, 1: 238, 2: 66, 3: 9, 4: 2', verdict.explanation)

    def test_one_extra_strike_is_enough_for_an_alert(self):
        verdict = self.verdict(swings(1360, 339, 1))
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('1 of 1700 one-hit triggers gave more than 1 proc (at most 2)', verdict.explanation)

    def test_a_quarter_of_the_swings_without_a_chain_is_an_alert(self):
        verdict = self.verdict(swings(1275, 425))
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('no one-hit trigger gave more than 1 proc', verdict.explanation)

    def test_a_seeded_tooltip_chance_other_than_the_generated_one_is_an_alert(self):
        verdict = self.verdict(swings(1360, 340), chance_reader(25.0))
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('shows 25%, generated as 20%', verdict.explanation)

    def test_triggers_without_exactly_one_hit_are_left_out(self):
        verdict = self.verdict(swings(1360, 340) + [(2, 2)] * 30 + [(0, 0)] * 5)
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.measured, 0.2)
        self.assertIn('35 triggers without exactly one landed hit left out', verdict.explanation)

    def test_fewer_one_hit_triggers_than_the_rate_needs_are_insufficient(self):
        self.assertEqual(self.verdict(swings(1000, 250)).status, 'insufficient_trials')

    def test_a_missing_boundary_reading_leaves_the_part_unmeasured(self):
        outcomes = swings(1360, 340)
        steps = [step for step in per_trigger_steps(outcomes) if step['label'] != '92111 proc trigger 7 hits']
        verdict = self.verdict(outcomes, steps=steps)
        self.assertNotEqual(verdict.status, 'ok')
        self.assertIn('no usable trial', verdict.explanation)

    def test_absent_aura_is_never_ok(self):
        outcomes = swings(1360, 340)
        verdict = self.verdict(outcomes, steps=per_trigger_steps(outcomes, aura=0))
        self.assertEqual(verdict.status, 'unmeasured')


def strikes(*counts):
    return [outcome for events, count in counts for outcome in [(1, events)] * count]


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class WholeProcsPerTriggerCompareTest(unittest.TestCase):
    def setUp(self):
        self.workspace = Workspace()

    def tearDown(self):
        self.workspace.close()

    def verdict(self, outcomes):
        expectation = per_trigger_expectation(len(outcomes), aura=RETRIBUTION)
        self.workspace.scenario(f'conformance-templar-proc-{RETRIBUTION}-part-1', 'proc', [expectation],
                                steps=per_trigger_steps(outcomes, proc=RETRIBUTION), spell=RETRIBUTION,
                                name='Retribution', rank=RETRIBUTION)
        manifest, results = self.workspace.manifest()
        from compare import compare
        [verdict] = [verdict for verdict in compare(manifest, results, tooltips=chance_reader(text='$h'))
                     if verdict.check == PROC_CHECK]
        return verdict

    def test_retribution_counts_one_proc_of_two_strikes_per_landed_swing(self):
        entry = templar_proc(RETRIBUTION)
        self.assertEqual((entry['events_per_proc'], entry[PER_TRIGGER]), (2, 1))
        self.assertIn("'strike 2 additional times'", entry[PER_TRIGGER_SOURCE])

    def test_two_strikes_in_a_fifth_of_the_swings_are_ok(self):
        verdict = self.verdict(strikes((0, 1360), (2, 340)))
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.measured, 0.2)
        self.assertIn('procs per one-hit trigger 0: 1360, 1: 340', verdict.explanation)
        self.assertNotIn('part of a proc', verdict.explanation)

    def test_one_swing_with_a_single_strike_is_an_alert(self):
        verdict = self.verdict(strikes((0, 1360), (2, 339), (1, 1)))
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('1 of 1700 one-hit triggers gave a part of a proc (events not a whole multiple of 2)',
                      verdict.explanation)

    def test_a_server_striking_once_per_proc_is_an_alert(self):
        verdict = self.verdict(strikes((0, 1360), (1, 340)))
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('340 of 1700 one-hit triggers gave a part of a proc', verdict.explanation)

    def test_three_strikes_in_one_swing_are_an_alert(self):
        verdict = self.verdict(strikes((0, 1360), (2, 339), (3, 1)))
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('1 of 1700 one-hit triggers gave more than 1 proc (at most 1.5)', verdict.explanation)
        self.assertIn('1 of 1700 one-hit triggers gave a part of a proc', verdict.explanation)


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class ProcScenarioTest(unittest.TestCase):
    def test_an_extra_attacks_reading_takes_its_factor_from_the_proc_spell(self):
        from profile import load_class_file
        guardian = load_class_file(18)
        entry = next(proc for proc in guardian['procs'] if proc['aura'] == UPPER_HAND)
        self.assertEqual(entry['trial_readings'][0]['minus_events'], 'extra_attacks')
        _, expectations = proc_scenario(guardian, entry)
        [rate] = [expectation for expectation in expectations if expectation.check == PROC_CHECK]
        self.assertEqual(rate.model['readings'], [{'name': 'primary swings', 'labels': ['802295 proc trials'],
                                                   'minus_events': True, 'minus_events_factor': 2}])
        plain = {key: value for key, value in entry.items() if key != 'trial_readings'}
        _, expectations = proc_scenario(guardian, plain)
        [rate] = [expectation for expectation in expectations if expectation.check == PROC_CHECK]
        self.assertEqual(rate.model['readings'], [{'name': 'triggering hits only', 'labels': ['802295 proc trials'],
                                                   'minus_events': False}])
        with self.assertRaisesRegex(ValueError, 'one event per proc'):
            proc_scenario(guardian, {**entry, 'events_per_proc': 2})
        with self.assertRaisesRegex(ValueError, 'not true, false'):
            proc_scenario(guardian, {**entry, 'trial_readings': [{'name': 'swings', 'minus_events': 'swings'}]})
        with self.assertRaisesRegex(ValueError, 'SPELL_EFFECT_ADD_EXTRA_ATTACKS'):
            proc_scenario(guardian, {**entry, 'proc_spell': UPPER_HAND})

    def test_min_parts_adds_parts_of_the_same_size(self):
        entry = templar_proc(SCOURGEBANE)
        base = proc_plan(CLASS_FILE, entry)
        wider = proc_plan(CLASS_FILE, {**entry, 'min_parts': base.parts + 5})
        self.assertEqual((wider.parts, wider.per_part), (base.parts + 5, base.per_part))
        self.assertEqual(wider.scheduled, base.per_part * (base.parts + 5))
        self.assertEqual(wider.needed, base.needed)
        self.assertEqual(proc_plan(CLASS_FILE, {**entry, 'min_parts': 1}), base)
        with self.assertRaises(ValueError):
            proc_plan(CLASS_FILE, {**entry, 'min_parts': 0})

    def test_scourgebane_reads_every_swing_in_parts_that_fit_the_timeout(self):
        entry = templar_proc(SCOURGEBANE)
        plan = proc_plan(CLASS_FILE, entry)
        swing = CLASS_FILE['weapon']['speed_ms']
        self.assertEqual(plan.chance_pct, 20.0)
        self.assertEqual(plan.needed, 1699)
        self.assertEqual(plan.scheduled, math.ceil(1699 * EXCLUDED_OUTCOME_MARGIN))
        self.assertGreater(plan.attempt_ms, swing)
        self.assertGreaterEqual(plan.parts * plan.per_part, plan.scheduled)
        for part in range(plan.parts):
            scenario, [expectation] = proc_scenario(CLASS_FILE, entry, part)
            run.validate(scenario)
            self.assertLessEqual(scenario['timeout_ms'], MAX_SCENARIO_MS)
            steps = scenario['steps']
            attacks = [index for index, step in enumerate(steps) if step['action'] == 'attack']
            self.assertEqual(len(attacks), plan.per_part)
            for index in attacks:
                self.assertEqual([step['action'] for step in steps[index:index + 3]], ['attack', 'wait', 'stop_attack'])
                self.assertEqual(steps[index + 1]['ms'], swing)
            boundaries = expectation.model['trigger_boundaries']
            self.assertEqual(len(boundaries), plan.per_part + 1)
            measured = {step['label']: step for step in steps if step['action'] == 'assert'}
            for boundary in boundaries:
                self.assertEqual((measured[boundary['hits']]['metric'], measured[boundary['hits']]['hand']),
                                 ('melee_damage_count', 0))
                [events] = boundary['events']
                self.assertEqual((measured[events]['metric'], measured[events]['spell']),
                                 ('spell_cast_count', SCOURGEBANE_STRIKE))
            self.assertNotIn(LABELS['trials'], measured)
            self.assertNotIn(LABELS['events'], measured)
            self.assertEqual(measured['92111 proc aura']['metric'], 'aura')
            self.assertIn({'action': 'learn', 'actor': 'caster', 'spell': SCOURGEBANE}, steps)
            self.assertEqual((expectation.label, expectation.check, expectation.displayed),
                             (PROC_LABEL, PROC_CHECK, CHANCE_TOKEN))
            self.assertEqual((expectation.model['part'], expectation.model['parts']), (part, plan.parts))
            self.assertEqual((expectation.model['minimum_trials'], expectation.model[PER_TRIGGER]), (1699, 1))

    def test_per_trigger_limits_need_an_attack_trigger_one_reading_and_a_source(self):
        entry = templar_proc(SCOURGEBANE)
        cast = {**entry, 'trigger': {'action': 'cast', 'spell': ARGENT_BLADE_MAX_RANK}}
        readings = {**entry, 'trial_readings': [{'name': 'every strike', 'adds': []}]}
        unsourced = {key: value for key, value in entry.items() if key != PER_TRIGGER_SOURCE}
        for bad in (cast, readings, unsourced, {**entry, PER_TRIGGER: 0}, {**entry, PER_TRIGGER: True},
                    {**entry, PER_TRIGGER: 1.5}):
            with self.subTest(entry={key: bad[key] for key in ('trigger', PER_TRIGGER) if key in bad}):
                with self.assertRaises(ValueError):
                    proc_scenario(CLASS_FILE, bad)

    def test_lights_echo_casts_argent_blade_and_counts_the_strikes_of_its_first_rank(self):
        for aura, chance in zip(LIGHTS_ECHO, (10.0, 20.0)):
            with self.subTest(aura=aura):
                entry = templar_proc(aura)
                plan = proc_plan(CLASS_FILE, entry)
                self.assertEqual((plan.chance_pct, plan.needed), (chance, trials_needed(chance / 100)))
                scenario, [expectation] = proc_scenario(CLASS_FILE, entry)
                run.validate(scenario)
                casts = {step['spell'] for step in casts_of(scenario)}
                self.assertEqual(casts, {ARGENT_BLADE_MAX_RANK})
                measured = {step['label']: step for step in scenario['steps'] if step['action'] == 'assert'}
                self.assertEqual((measured[f'{aura} proc events']['metric'], measured[f'{aura} proc events']['spell']),
                                 ('spell_cast_count', ARGENT_BLADE_FIRST_RANK))
                cast_rank_events = measured[f'{aura} proc events spell_cast_count {ARGENT_BLADE_MAX_RANK}']
                self.assertEqual(cast_rank_events['spell'], ARGENT_BLADE_MAX_RANK)
                self.assertEqual(measured[f'{aura} proc trials']['spell'], ARGENT_BLADE_MAX_RANK)
                self.assertTrue(expectation.model['exclude_trigger_casts'])
                self.assertEqual(expectation.model['part_attempts'], len(casts_of(scenario)))
                if aura == LIGHTS_ECHO[1]:
                    self.assertEqual([reading['minus_events'] for reading in expectation.model['readings']], [True])
                    self.assertNotIn('readings_question', entry)
                else:
                    self.assertEqual([reading['minus_events'] for reading in expectation.model['readings']],
                                     [True, False])
                self.assertIn('handler: AscensionTemplarAbilities.cpp:296-300', expectation.rule)

    def test_condemnation_entry(self):
        entry = templar_proc(CONDEMNATION)
        self.assertEqual(entry['trigger'], {'action': 'cast', 'spell': BLADE_OF_FAITH})
        self.assertEqual((entry['proc_spell'], entry['event_metric']), (ZEALOTRY_STRIKE, 'spell_cast_count'))
        self.assertEqual([(reading['name'], reading.get('trials_metric')) for reading in entry['trial_readings']],
                         [('each damage tick', None)])
        self.assertNotIn('readings_question', entry)
        self.assertEqual(trials_needed(0.15), 1354)
        plan = proc_plan(CLASS_FILE, entry)
        self.assertEqual((plan.chance_pct, plan.needed), (15.0, 1354))
        self.assertGreater(plan.attempt_ms, 2 * BLADE_OF_FAITH_TICK_MS)
        self.assertGreaterEqual(plan.parts * plan.per_part, plan.scheduled)
        for part in range(plan.parts):
            scenario, [expectation] = proc_scenario(CLASS_FILE, entry, part)
            run.validate(scenario)
            self.assertLessEqual(scenario['timeout_ms'], MAX_SCENARIO_MS)
            steps = scenario['steps']
            casts = [index for index, step in enumerate(steps) if step['action'] == 'cast']
            self.assertEqual(len(casts), plan.per_part)
            for index in casts:
                self.assertEqual(steps[index], {'action': 'cast', 'actor': 'caster', 'spell': BLADE_OF_FAITH,
                                                'target': 'dummy'})
                self.assertIn({'action': 'set_aura', 'actor': 'caster', 'spell': OATH_CHAIN, 'stacks': 1},
                              steps[index - 3:index])
            measured = {step['label']: step for step in steps if step['action'] == 'assert'}
            self.assertEqual((measured['706325 proc events']['metric'], measured['706325 proc events']['spell']),
                             ('spell_cast_count', ZEALOTRY_STRIKE))
            trials = measured['706325 proc trials']
            self.assertEqual((trials['metric'], trials['spell'], trials['target']),
                             ('spell_damage_count', BLADE_OF_FAITH, 'dummy'))
            self.assertEqual((measured['706325 proc attempts']['metric'], measured['706325 proc attempts']['spell']),
                             ('spell_cast_count', BLADE_OF_FAITH))
            self.assertEqual([reading['labels'] for reading in expectation.model['readings']],
                             [['706325 proc trials']])

    def test_ally_trigger_scenario(self):
        entry = templar_proc(TRANSCENDENT_GUARDIAN)
        self.assertNotIn('status', entry)
        self.assertEqual(entry['trigger'], {'action': 'cast', 'spell': TEMPLE_GUARDIAN, 'target': 'ally'})
        self.assertEqual(trials_needed(0.40), 2549)
        plan = proc_plan(CLASS_FILE, entry)
        self.assertEqual((plan.chance_pct, plan.needed), (40.0, 2549))
        self.assertGreater(plan.parts, 1)
        self.assertGreaterEqual(plan.parts * plan.per_part, plan.scheduled)
        self.assertLessEqual(plan.per_part * plan.attempt_ms, PART_BUDGET_MS)
        for part in range(plan.parts):
            scenario, [expectation] = proc_scenario(CLASS_FILE, entry, part)
            run.validate(scenario)
            self.assertLessEqual(scenario['timeout_ms'], MAX_SCENARIO_MS)
            self.assertEqual([player['id'] for player in scenario['players']], ['caster', 'ally'])
            self.assertNotIn('creatures', scenario)
            steps = scenario['steps']
            casts = [index for index, step in enumerate(steps) if step['action'] == 'cast']
            self.assertEqual(len(casts), plan.per_part)
            for index in casts:
                self.assertEqual(steps[index], {'action': 'cast', 'actor': 'caster', 'spell': TEMPLE_GUARDIAN,
                                                'target': 'ally'})
                before = [step['action'] for step in steps[index - 5:index]]
                self.assertIn('restore_charges', before)
                self.assertIn('relocate', before)
                self.assertEqual(steps[index + 2]['metric'], 'spell_charges')
            measured = {step['label']: step for step in steps if step['action'] == 'assert'}
            self.assertEqual(measured['804571 proc charge pool']['metric'], 'spell_charges')
            self.assertEqual((measured['804571 proc trials']['metric'], measured['804571 proc trials']['spell']),
                             ('spell_cast_count', TEMPLE_GUARDIAN))
            self.assertEqual(expectation.model['event_labels'],
                             [charge_label(attempt) for attempt in range(1, plan.per_part + 1)])
            self.assertEqual(expectation.model['charge_pool'], '804571 proc charge pool')

    def test_fewer_attempts_than_the_trials_are_refused(self):
        entry = templar_proc(SCOURGEBANE)
        with self.assertRaises(ValueError):
            proc_scenario(CLASS_FILE, entry, attempts=1698)
        proc_scenario(CLASS_FILE, entry, attempts=1699)

    def test_cast_trigger_casts_its_rank_at_the_dummy_spaced_beyond_the_internal_cooldown(self):
        entry = {'aura': SCOURGEBANE, 'name': 'Scourgebane', 'chance_token': CHANCE_TOKEN,
                 'trigger': {'action': 'cast', 'spell': ARGENT_BLADE_MAX_RANK}, 'event_metric': 'spell_cast_count',
                 'proc_spell': SCOURGEBANE_STRIKE, 'internal_cooldown_ms': 4000}
        plan = proc_plan(CLASS_FILE, entry)
        self.assertGreater(plan.attempt_ms, 4000)
        scenario, [expectation] = proc_scenario(CLASS_FILE, entry)
        casts = [step for step in scenario['steps'] if step['action'] == 'cast']
        self.assertEqual(len(casts), plan.per_part)
        self.assertTrue(all(cast == {'action': 'cast', 'actor': 'caster', 'spell': ARGENT_BLADE_MAX_RANK,
                                     'target': 'dummy'} for cast in casts))
        waits = [step['ms'] for step in scenario['steps'] if step['action'] == 'wait' and 'label' not in step]
        self.assertTrue(waits and all(wait == plan.attempt_ms for wait in waits))
        measured = {step['label']: step for step in scenario['steps'] if step['action'] == 'assert'}
        self.assertEqual(measured['92111 proc trials']['metric'], 'spell_damage_count')
        self.assertEqual(measured['92111 proc trials']['spell'], ARGENT_BLADE_MAX_RANK)
        self.assertEqual(expectation.model['trigger'], entry['trigger'])

    def test_auto_attack_cannot_be_spaced_beyond_an_internal_cooldown(self):
        entry = copy.deepcopy(templar_proc(SCOURGEBANE))
        entry['internal_cooldown_ms'] = 1000
        with self.assertRaises(Unmodelled):
            proc_plan(CLASS_FILE, entry)

    def test_status_entry_has_no_scenario(self):
        entry = {**templar_proc(SCOURGEBANE), 'status': 'unmodelled', 'reason': 'seeded'}
        with self.assertRaises(ValueError):
            proc_scenario(CLASS_FILE, entry)

    def test_an_applied_aura_must_show_its_chance_as_its_own_percent(self):
        entry = {**templar_proc(WARRIOR_OF_DAWN), 'applied_by': {'spell': WARRIOR_OF_DAWN, 'source': 'seeded'}}
        with self.assertRaises(ValueError):
            proc_plan(CLASS_FILE, entry)

    def test_the_oath_of_vindication_is_set_and_its_chance_read_from_vindication(self):
        entry = templar_proc(OATH_OF_VINDICATION)
        scenario, [expectation] = proc_scenario(CLASS_FILE, entry)
        steps = run.validate(scenario)['steps']
        self.assertFalse([step for step in steps if step['action'] == 'learn' and step['spell'] == OATH_OF_VINDICATION])
        self.assertEqual(steps[first_step(steps, 'set_aura')]['spell'], OATH_OF_VINDICATION)
        self.assertEqual(proc_plan(CLASS_FILE, entry).chance_pct, 20.0)
        model = expectation.model
        self.assertEqual((model['chance_spell'], model['chance_kind']), (VINDICATION, 'percent'))

    def test_attempt_auras_are_set_before_every_cast(self):
        entry = {**templar_proc(CONDEMNATION),
                 'attempt_auras': [{'spell': 704576, 'stacks': 0, 'source': 'seeded'}]}
        steps = run.validate(proc_scenario(CLASS_FILE, entry)[0])['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast']
        for earlier, cast in zip([0] + casts, casts):
            fixtures = [step for step in steps[earlier:cast]
                        if step['action'] == 'set_aura' and step['stacks'] == 0]
            self.assertEqual(len(fixtures), 1)

    def test_auto_attacks_count_as_events_only_for_a_cast_trigger(self):
        entry = {**templar_proc(SCOURGEBANE), 'event_metric': 'melee_attack_count'}
        with self.assertRaises(ValueError):
            proc_plan(CLASS_FILE, entry)

    def test_auto_attack_events_are_read_on_the_main_hand(self):
        entry = {**templar_proc(CONDEMNATION), 'event_metric': 'melee_attack_count'}
        steps = run.validate(proc_scenario(CLASS_FILE, entry)[0])['steps']
        reads = [step for step in steps if step.get('metric') == 'melee_attack_count']
        self.assertTrue(reads)
        self.assertTrue(all(step['hand'] == 0 and 'spell' not in step for step in reads))

    def test_an_attempt_aura_without_its_source_is_refused(self):
        entry = {**templar_proc(CONDEMNATION),
                 'attempt_auras': [{'spell': 704576, 'stacks': 0}]}
        with self.assertRaises(ValueError):
            proc_scenario(CLASS_FILE, entry)

    def test_an_attempt_aura_can_hold_a_dummy_state_before_every_cast(self):
        entry = {**templar_proc(CONDEMNATION),
                 'attempt_auras': [{'spell': 22856, 'stacks': 1, 'source': 'seeded', 'target': 'dummy'}]}
        steps = run.validate(proc_scenario(CLASS_FILE, entry)[0])['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast']
        for earlier, cast in zip([0] + casts, casts):
            fixtures = [step for step in steps[earlier:cast] if step['action'] == 'set_aura' and step['spell'] == 22856]
            self.assertEqual([step.get('target') for step in fixtures], ['dummy'])

    def test_an_attempt_aura_on_another_unit_is_refused(self):
        entry = {**templar_proc(CONDEMNATION),
                 'attempt_auras': [{'spell': 22856, 'stacks': 1, 'source': 'seeded', 'target': 'ally'}]}
        with self.assertRaises(ValueError):
            proc_scenario(CLASS_FILE, entry)

    def test_an_energize_count_is_a_proc_event(self):
        entry = {**templar_proc(CONDEMNATION), 'event_metric': 'spell_energize_count'}
        steps = run.validate(proc_scenario(CLASS_FILE, entry)[0])['steps']
        reads = [step for step in steps if step.get('metric') == 'spell_energize_count']
        self.assertTrue(reads)
        self.assertTrue(all(step['spell'] == entry['proc_spell'] and 'target' not in step for step in reads))

    def test_an_applied_by_without_its_source_is_refused(self):
        entry = {**templar_proc(WARRIOR_OF_DAWN), 'applied_by': {'spell': WARRIOR_OF_DAWN}}
        with self.assertRaises(ValueError):
            proc_plan(CLASS_FILE, entry)


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class TemplarProcEntriesTest(unittest.TestCase):
    def setUp(self):
        self.records = Records(dataset(DBC_DIR))

    def spell(self, spell_id, field):
        return self.records.field('Spell', spell_id, field)

    def test_entries_handled_in_code_cite_the_handler_in_their_rule(self):
        for entry in CLASS_FILE['procs']:
            with self.subTest(aura=entry['aura']):
                self.assertEqual(bool(entry.get('handler')), entry['aura'] in SCRIPTED_IN_CODE)
                if entry.get('status'):
                    self.assertRegex(entry['handler'], HANDLER)
                    self.assertIn('handler: ' + entry['handler'], proc_status_expectation(entry).rule)

    def test_source_list_is_covered(self):
        auras = {entry['aura'] for entry in CLASS_FILE['procs']}
        self.assertTrue({92111, 560648, 520017, 520883, 707391, 504808, 572548, 572554, 706325, 804571} <= auras)

    def test_every_entry_cites_its_dbc_tooltip_and_proc_fields(self):
        for entry in CLASS_FILE['procs']:
            with self.subTest(aura=entry['aura']):
                shown = entry.get('applied_by', {}).get('spell', entry['aura'])
                self.assertEqual(entry['tooltip'], self.spell(shown, 'Description[enUS]'))
                self.assertEqual(entry['name'], self.spell(entry['aura'], 'SpellName[enUS]'))
                self.assertIn(str(entry['aura']), entry['dbc'])
                for spell_id, fields in entry['dbc'].items():
                    for name in ('ProcChance', 'ProcFlags', 'ProcCharges'):
                        self.assertEqual(fields[name], self.spell(int(spell_id), name))
                token = TOKEN_SPELL.match(entry['chance_token'])
                token_spell = (token.group(1) if token else '') or str(entry['aura'])
                self.assertIn(entry['chance_token'], entry['tooltip'])
                self.assertIn(token_spell, entry['dbc'])

    def test_modelled_entries_name_a_trigger_and_a_measured_proc_spell(self):
        for entry in CLASS_FILE['procs']:
            with self.subTest(aura=entry['aura']):
                if entry.get('status'):
                    self.assertIn(entry['status'], ('ambiguous_tooltip', 'unmodelled'))
                    self.assertTrue(entry['reason'])
                    continue
                self.assertIn(entry['trigger']['action'], ('cast', 'attack'))
                self.assertIn(entry['trigger_text'], entry['tooltip'])
                self.assertIn(entry['event_metric'], ('spell_cast_count', 'spell_damage_count', 'melee_attack_count',
                                                      'spell_charges'))
                self.assertTrue(self.spell(entry['proc_spell'], 'SpellName[enUS]'))
                self.assertEqual(entry['internal_cooldown_ms'], 0)

    def test_lightkeeper_entries_share_the_aura_and_the_periodic_condemn_trigger(self):
        entries = [entry for entry in CLASS_FILE['procs'] if entry['aura'] == LIGHTKEEPER]
        self.assertEqual(len(entries), 2)
        self.assertEqual({entry['proc_spell'] for entry in entries}, {LIGHTKEEPER_PARRY, LIGHTKEEPER_BURST})
        for entry in entries:
            with self.subTest(proc_spell=entry['proc_spell']):
                self.assertEqual(entry['trigger'], {'action': 'cast', 'spell': CONDEMN})
                self.assertTrue(shares_aura(CLASS_FILE, entry))

    def test_proc_label_disambiguates_lightkeeper_by_proc_spell(self):
        parry, burst = (next(entry for entry in CLASS_FILE['procs']
                             if entry['aura'] == LIGHTKEEPER and entry['proc_spell'] == proc_spell)
                       for proc_spell in (LIGHTKEEPER_PARRY, LIGHTKEEPER_BURST))
        [parry_expectation] = proc_scenario(CLASS_FILE, parry)[1]
        [burst_expectation] = proc_scenario(CLASS_FILE, burst)[1]
        self.assertNotEqual(parry_expectation.label, burst_expectation.label)
        self.assertEqual(parry_expectation.label, proc_label(LIGHTKEEPER, LIGHTKEEPER_PARRY))
        self.assertEqual(burst_expectation.label, proc_label(LIGHTKEEPER, LIGHTKEEPER_BURST))

    def test_proc_label_is_unchanged_for_a_single_proc_spell_aura(self):
        entry = templar_proc(SCOURGEBANE)
        self.assertFalse(shares_aura(CLASS_FILE, entry))
        [expectation] = proc_scenario(CLASS_FILE, entry)[1]
        self.assertEqual(expectation.label, PROC_LABEL)

    def test_class_entry_resolves_the_lightkeeper_entry_by_proc_spell(self):
        burst = next(entry for entry in CLASS_FILE['procs']
                    if entry['aura'] == LIGHTKEEPER and entry['proc_spell'] == LIGHTKEEPER_BURST)
        [expectation] = proc_scenario(CLASS_FILE, burst)[1]
        manifest = {'class_file': CLASS_FILE}
        self.assertEqual(class_entry(manifest, expectation)['proc_spell'], LIGHTKEEPER_BURST)

    def test_pulverizing_rolls_on_condemn_damage_ticks_not_casts(self):
        entry = templar_proc(PULVERIZING)
        self.assertEqual(entry['trigger'], {'action': 'cast', 'spell': CONDEMN, 'target': 'dummy'})
        self.assertEqual(entry['event_metric'], 'spell_damage_count')
        self.assertEqual(entry['proc_spell'], PULVERIZING_STRIKE)
        self.assertEqual(entry['dbc'][str(PULVERIZING)]['ProcChance'], 15)

    def test_might_of_aggramar_rolls_on_auto_attacks_only(self):
        entry = templar_proc(MIGHT_OF_AGGRAMAR)
        self.assertEqual(entry['trigger'], {'action': 'attack', 'spell': 0})
        self.assertEqual(entry['proc_spell'], MIGHT_OF_AGGRAMAR_STACK)
        self.assertEqual(entry['dbc'][str(MIGHT_OF_AGGRAMAR)]['ProcFlags'], 4)
        self.assertNotIn('trial_readings', entry)
        self.assertNotIn('readings_question', entry)
        [expectation] = proc_scenario(CLASS_FILE, entry)[1]
        trials_label = expectation.model['measurements']['trials']
        self.assertEqual(expectation.model['readings'], [{'name': 'triggering hits only', 'labels': [trials_label],
                         'minus_events': False}])

    def test_might_of_aggramar_entries_share_the_aura_and_the_proc_spell_but_differ_by_trigger(self):
        entries = [entry for entry in CLASS_FILE['procs'] if entry['aura'] == MIGHT_OF_AGGRAMAR]
        self.assertEqual(len(entries), 2)
        self.assertEqual({entry['proc_spell'] for entry in entries}, {MIGHT_OF_AGGRAMAR_STACK})
        triggers = {entry['trigger']['action'] for entry in entries}
        self.assertEqual(triggers, {'attack', 'cast'})
        spell_entry = next(entry for entry in entries if entry['trigger']['action'] == 'cast')
        self.assertEqual(spell_entry['trigger']['spell'], RIGHTEOUS_UPHEAVAL)
        for entry in entries:
            with self.subTest(trigger=entry['trigger']):
                self.assertTrue(shares_aura(CLASS_FILE, entry))
                self.assertTrue(shares_proc_spell(CLASS_FILE, entry))

    def test_proc_label_disambiguates_might_of_aggramar_by_trigger(self):
        attack, cast = (next(entry for entry in CLASS_FILE['procs']
                             if entry['aura'] == MIGHT_OF_AGGRAMAR and entry['trigger']['action'] == action)
                        for action in ('attack', 'cast'))
        [attack_expectation] = proc_scenario(CLASS_FILE, attack)[1]
        [cast_expectation] = proc_scenario(CLASS_FILE, cast)[1]
        self.assertNotEqual(attack_expectation.label, cast_expectation.label)
        self.assertEqual(attack_expectation.label,
                         proc_label(MIGHT_OF_AGGRAMAR, MIGHT_OF_AGGRAMAR_STACK, trigger_key(attack)))
        self.assertEqual(cast_expectation.label,
                         proc_label(MIGHT_OF_AGGRAMAR, MIGHT_OF_AGGRAMAR_STACK, RIGHTEOUS_UPHEAVAL))

    def test_might_of_aggramar_cast_trigger_arms_the_weapon_the_spell_needs(self):
        cast = next(entry for entry in CLASS_FILE['procs']
                   if entry['aura'] == MIGHT_OF_AGGRAMAR and entry['trigger']['action'] == 'cast')
        scenario, _ = proc_scenario(CLASS_FILE, cast)
        equips = [step for step in scenario['steps'] if step['action'] == 'equip']
        self.assertEqual(equips[0]['item'], CLASS_FILE['alternate_weapons'][0]['item'])

    def test_might_of_aggramar_scenario_keys_do_not_collide(self):
        from test_compare import fixture_generate
        out = Path(tempfile.mkdtemp(prefix='conformance-might-of-aggramar-'))
        try:
            manifest_path = fixture_generate(CLASS_FILE['class_id'], out, procs=[MIGHT_OF_AGGRAMAR])
            manifest = json.loads(manifest_path.read_text(encoding='utf-8'))
            keys = [entry['key'] for entry in manifest['scenarios']]
            self.assertEqual(len(keys), len(set(keys)))
            self.assertTrue(any('attack' in key for key in keys))
            self.assertTrue(any(str(RIGHTEOUS_UPHEAVAL) in key for key in keys))
        finally:
            shutil.rmtree(out)

    def test_lightkeeper_scenario_keys_do_not_collide(self):
        from test_compare import fixture_generate
        out = Path(tempfile.mkdtemp(prefix='conformance-lightkeeper-'))
        try:
            manifest_path = fixture_generate(CLASS_FILE['class_id'], out, procs=[LIGHTKEEPER])
            manifest = json.loads(manifest_path.read_text(encoding='utf-8'))
            keys = [entry['key'] for entry in manifest['scenarios']]
            self.assertEqual(len(keys), len(set(keys)))
            self.assertTrue(any(str(LIGHTKEEPER_PARRY) in key for key in keys))
            self.assertTrue(any(str(LIGHTKEEPER_BURST) in key for key in keys))
        finally:
            shutil.rmtree(out)

    def test_condemnation_has_one_entry_per_named_trigger_spell(self):
        entries = [entry for entry in CLASS_FILE['procs'] if entry['aura'] == CONDEMNATION]
        self.assertEqual(len(entries), 3)
        self.assertEqual({entry['trigger']['spell'] for entry in entries}, {CONDEMN, 801445, BLADE_OF_FAITH})
        self.assertEqual({entry['proc_spell'] for entry in entries}, {ZEALOTRY_STRIKE})
        for entry in entries:
            with self.subTest(trigger=entry['trigger']):
                self.assertTrue(shares_aura(CLASS_FILE, entry))
                self.assertTrue(shares_proc_spell(CLASS_FILE, entry))
                self.assertTrue(entry['handler'])

    def test_proc_label_disambiguates_condemnation_by_trigger_spell(self):
        condemn, cleave, blade = (next(entry for entry in CLASS_FILE['procs']
                                       if entry['aura'] == CONDEMNATION and entry['trigger']['spell'] == spell)
                                  for spell in (CONDEMN, 801445, BLADE_OF_FAITH))
        labels = [proc_scenario(CLASS_FILE, entry)[1][0].label for entry in (condemn, cleave, blade)]
        self.assertEqual(len(labels), len(set(labels)))
        self.assertEqual(labels, [proc_label(CONDEMNATION, ZEALOTRY_STRIKE, CONDEMN),
                                  proc_label(CONDEMNATION, ZEALOTRY_STRIKE, 801445),
                                  proc_label(CONDEMNATION, ZEALOTRY_STRIKE, BLADE_OF_FAITH)])

    def test_condemnation_scenario_keys_do_not_collide(self):
        from test_compare import fixture_generate
        out = Path(tempfile.mkdtemp(prefix='conformance-condemnation-'))
        try:
            manifest_path = fixture_generate(CLASS_FILE['class_id'], out, procs=[CONDEMNATION])
            manifest = json.loads(manifest_path.read_text(encoding='utf-8'))
            keys = [entry['key'] for entry in manifest['scenarios']]
            self.assertEqual(len(keys), len(set(keys)))
            self.assertTrue(any(str(CONDEMN) in key for key in keys))
            self.assertTrue(any('801445' in key for key in keys))
            self.assertTrue(any(str(BLADE_OF_FAITH) in key for key in keys))
        finally:
            shutil.rmtree(out)


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class GenerateProcTest(unittest.TestCase):
    def test_generate_writes_every_part(self):
        from test_compare import fixture_generate
        out = Path(tempfile.mkdtemp(prefix='conformance-procs-'))
        try:
            manifest_path = fixture_generate(CLASS_FILE['class_id'], out, procs=[SCOURGEBANE])
            manifest = json.loads(manifest_path.read_text(encoding='utf-8'))
            self.assertEqual({entry['kind'] for entry in manifest['scenarios']}, {'proc'})
            parts = [entry for entry in manifest['scenarios'] if entry['file']]
            plan = proc_plan(CLASS_FILE, templar_proc(SCOURGEBANE))
            self.assertEqual(len(parts), plan.parts)
            for entry in parts:
                path = out / entry['file']
                text = path.read_text(encoding='utf-8')
                self.assertEqual(entry['sha256'], hashlib.sha256(text.encode('utf-8')).hexdigest())
                self.assertEqual(batch.exploratory_key(path, set()), entry['key'])
                self.assertEqual((entry['spell_id'], entry['spell_name']), (SCOURGEBANE, 'Scourgebane'))
            self.assertFalse([entry for entry in manifest['scenarios'] if not entry['file']])
        finally:
            shutil.rmtree(out)

    def test_unknown_proc_aura_is_refused(self):
        from test_compare import fixture_generate
        out = Path(tempfile.mkdtemp(prefix='conformance-procs-'))
        try:
            with self.assertRaises(ValueError):
                fixture_generate(CLASS_FILE['class_id'], out, procs=[1])
        finally:
            shutil.rmtree(out)



class CastProcBaselineTests(unittest.TestCase):
    TUNDRA_WARRIORS = 92122

    def entry(self) -> dict:
        from profile import load_fixture_class_file
        return next(entry for entry in load_fixture_class_file(23)['procs'] if entry['aura'] == self.TUNDRA_WARRIORS)

    @unittest.skipUnless(Path('/srv/coa/server-data/dbc').is_dir(), 'client DBC set not found')
    def test_the_baseline_casts_come_before_the_passive_and_count_casts(self):
        from procs import proc_scenario
        from profile import load_fixture_class_file
        scenario, expectations = proc_scenario(load_fixture_class_file(23), self.entry())
        steps = scenario['steps']
        learn = next(index for index, step in enumerate(steps)
                     if step.get('action') == 'learn' and step.get('spell') == self.TUNDRA_WARRIORS)
        baseline = next(index for index, step in enumerate(steps)
                        if step.get('label') == f'{self.TUNDRA_WARRIORS} proc baseline trials')
        self.assertLess(baseline, learn)
        self.assertEqual(steps[baseline]['metric'], 'spell_cast_count')
        self.assertIn('baseline', expectations[0].model)

    @unittest.skipUnless(Path('/srv/coa/server-data/dbc').is_dir(), 'client DBC set not found')
    def test_without_the_fields_the_trials_are_hits_and_no_baseline_runs(self):
        from procs import proc_scenario
        from profile import load_fixture_class_file
        entry = {key: value for key, value in self.entry().items() if key not in ('baseline', 'trial_casts')}
        scenario, expectations = proc_scenario(load_fixture_class_file(23), entry)
        trials = next(step for step in scenario['steps'] if step.get('label') == f'{self.TUNDRA_WARRIORS} proc trials')
        self.assertEqual(trials['metric'], 'spell_damage_count')
        self.assertNotIn('baseline', expectations[0].model)



class MinionNativeProcTests(unittest.TestCase):
    GHOUL_MASTERY = 503740

    def entry(self) -> dict:
        from profile import load_fixture_class_file
        return next(entry for entry in load_fixture_class_file(23)['procs'] if entry['aura'] == self.GHOUL_MASTERY)

    def test_native_procs_are_read_on_the_minion_without_a_target(self):
        from procs import event_steps
        steps = event_steps(self.entry())
        self.assertEqual(len(steps), 1)
        self.assertEqual((steps[0]['metric'], steps[0]['entry'], steps[0]['spell']),
                         ('owned_creature_spell_proc_count', 50073, self.GHOUL_MASTERY))
        self.assertNotIn('target', steps[0])

    @unittest.skipUnless(Path('/srv/coa/server-data/dbc').is_dir(), 'client DBC set not found')
    def test_native_procs_need_the_minion_event_actor(self):
        from procs import proc_plan
        from profile import load_fixture_class_file
        entry = {key: value for key, value in self.entry().items() if key != 'event_actor'}
        with self.assertRaises(ValueError):
            proc_plan(load_fixture_class_file(23), entry)



BASELINE_LABELS = {'trials': '92111 proc baseline trials', 'events': '92111 proc baseline events'}


class ProcBaselineCompareTest(unittest.TestCase):
    def setUp(self):
        self.workspace = Workspace()

    def tearDown(self):
        self.workspace.close()

    def verdict(self, baseline_events: int):
        expectation = proc_expectation()
        expectation = replace(expectation, model={**expectation.model,
                                                  'baseline': {**BASELINE_LABELS, 'attempts': 20}})
        steps = proc_steps(1699 + 20, 340 + baseline_events) + [
            assert_step(BASELINE_LABELS['trials'], '20'), assert_step(BASELINE_LABELS['events'], str(baseline_events))]
        self.workspace.scenario(PROC_KEY, 'proc', [expectation], steps=steps)
        manifest, results = self.workspace.manifest()
        from compare import compare
        [verdict] = [verdict for verdict in compare(manifest, results, tooltips=chance_reader())
                     if verdict.check == PROC_CHECK]
        return verdict

    def test_the_baseline_is_taken_out_of_the_judged_trials(self):
        verdict = self.verdict(0)
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.measured, 340 / 1699)
        self.assertIn('no event in 20 baseline trials without the passive', verdict.explanation)

    def test_a_proc_without_the_passive_is_an_alert(self):
        verdict = self.verdict(2)
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('2 events in 20 baseline trials without the passive', verdict.explanation)



class ExcludedTriggerCastBaselineTest(unittest.TestCase):
    def setUp(self):
        self.workspace = Workspace()

    def tearDown(self):
        self.workspace.close()

    def verdict(self, baseline_events: int, excluded: bool = True, failures: int = 0):
        model = proc_model(trigger={'action': 'cast', 'spell': ARGENT_BLADE_MAX_RANK})
        model.update({'part_attempts': 1699, 'exclude_trigger_casts': excluded,
                      'baseline': {**BASELINE_LABELS, 'attempts': 20}})
        expectation = Expectation(PROC_LABEL, PROC_CHECK, SCOURGEBANE, SCOURGEBANE, None, CHANCE_TOKEN, 'rule', model)
        casts = 1699 - failures
        steps = proc_steps(1699 + 20, casts + 340 + baseline_events) + [
            assert_step(BASELINE_LABELS['trials'], '20'), assert_step(BASELINE_LABELS['events'], str(baseline_events))]
        self.workspace.scenario(PROC_KEY, 'proc', [expectation], steps=steps)
        self.workspace.cast_failures[PROC_KEY] = [{'spell': str(ARGENT_BLADE_MAX_RANK), 'reason': '22'}] * failures
        manifest, results = self.workspace.manifest()
        from compare import compare
        [verdict] = [verdict for verdict in compare(manifest, results, tooltips=chance_reader())
                     if verdict.check == PROC_CHECK]
        return verdict

    def test_the_baseline_casts_of_the_trigger_are_not_events(self):
        verdict = self.verdict(20)
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.measured, 340 / 1699)
        self.assertIn('no event in 20 baseline trials without the passive', verdict.explanation)

    def test_a_recast_beyond_the_baseline_casts_is_an_alert(self):
        verdict = self.verdict(22)
        self.assertEqual(verdict.status, 'alert')
        self.assertEqual(verdict.measured, 2)
        self.assertIn('2 events beyond its 20 completed player casts in 20 baseline trials', verdict.explanation)

    def test_without_the_exclusion_every_baseline_cast_is_an_event(self):
        verdict = self.verdict(20, excluded=False)
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('20 events in 20 baseline trials without the passive', verdict.explanation)

    def test_a_failed_cast_never_lowers_the_baseline_events_below_a_recast(self):
        verdict = self.verdict(20, failures=1)
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('1 events beyond its 19 completed player casts', verdict.explanation)

RELIQUARY_OF_THE_LOST, RELIQUARY_FIRST_BOLT = 500631, 500618


class ExcludedTriggerCastOtherEventSpellTest(unittest.TestCase):
    PROCS = 340
    TRIALS = 1699

    def setUp(self):
        self.workspace = Workspace()

    def tearDown(self):
        self.workspace.close()

    def verdict(self, excluded: bool = True, trigger_failures: int = 0, event_failures: int = 0):
        self.workspace.close()
        self.workspace = Workspace()
        model = proc_model(trigger={'action': 'cast', 'spell': RELIQUARY_OF_THE_LOST})
        model.update({'proc_spell': RELIQUARY_FIRST_BOLT, 'part_attempts': self.TRIALS,
                      'exclude_trigger_casts': excluded})
        expectation = Expectation(PROC_LABEL, PROC_CHECK, SCOURGEBANE, SCOURGEBANE, None, CHANCE_TOKEN, 'rule', model)
        completed = self.TRIALS - trigger_failures
        self.workspace.scenario(PROC_KEY, 'proc', [expectation],
                                steps=proc_steps(self.TRIALS, completed + self.PROCS))
        self.workspace.cast_failures[PROC_KEY] = (
            [{'spell': str(RELIQUARY_OF_THE_LOST), 'reason': '22'}] * trigger_failures
            + [{'spell': str(RELIQUARY_FIRST_BOLT), 'reason': '22'}] * event_failures)
        manifest, results = self.workspace.manifest()
        from compare import compare
        [verdict] = [verdict for verdict in compare(manifest, results, tooltips=chance_reader())
                     if verdict.check == PROC_CHECK]
        return verdict

    def test_the_completed_trigger_casts_are_taken_from_the_events_of_another_spell(self):
        verdict = self.verdict()
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        self.assertAlmostEqual(verdict.measured, self.PROCS / self.TRIALS)
        self.assertIn(f'minus the completed player casts of {RELIQUARY_OF_THE_LOST}', verdict.explanation)

    def test_only_refused_trigger_casts_lower_the_subtraction(self):
        for trigger_failures, event_failures in ((7, 0), (0, 5), (7, 5)):
            with self.subTest(trigger=trigger_failures, event=event_failures):
                verdict = self.verdict(trigger_failures=trigger_failures, event_failures=event_failures)
                self.assertEqual(verdict.status, 'ok', verdict.explanation)
                self.assertAlmostEqual(verdict.measured, self.PROCS / self.TRIALS)

    def test_without_the_exclusion_every_trigger_cast_counts_as_a_proc(self):
        verdict = self.verdict(excluded=False)
        self.assertEqual(verdict.status, 'alert', verdict.explanation)
        self.assertNotIn('minus the completed player casts', verdict.explanation)



BEYOND_DEATH, REAPED_SOUL = 301193, 500363


def self_trigger_entry(**changes) -> dict:
    entry = {'aura': BEYOND_DEATH, 'name': 'Beyond Death', 'chance_token': '$h', 'band': True, 'baseline': True,
             'trigger': {'action': 'cast', 'spell': RELIQUARY_OF_THE_LOST, 'target': 'self'},
             'trigger_text': 'Reliquary of the Lost', 'event_metric': 'spell_cast_count',
             'proc_spell': RELIQUARY_FIRST_BOLT, 'events_per_proc': 1, 'events_exclude_trigger_casts': True,
             'trial_casts': True,
             'attempt_auras': [{'spell': REAPED_SOUL, 'stacks': 1, 'source': 'one bolt per cast'}],
             'dbc': {str(BEYOND_DEATH): {'ProcChance': 8, 'ProcFlags': 0, 'ProcCharges': 0}},
             'internal_cooldown_ms': 0}
    entry.update(changes)
    return entry


@unittest.skipUnless(Path('/srv/coa/server-data/dbc').is_dir(), 'client DBC set not found')
class SelfCastTriggerTest(unittest.TestCase):
    def scenario(self, entry: dict) -> tuple[dict, list]:
        from profile import load_class_file
        return proc_scenario(load_class_file(30), entry)

    def trigger_casts(self, scenario: dict) -> list[dict]:
        return [step for step in scenario['steps']
                if step.get('action') == 'cast' and step.get('spell') == RELIQUARY_OF_THE_LOST]

    def test_without_the_option_a_self_cast_trigger_is_refused(self):
        entry = self_trigger_entry(trigger={'action': 'cast', 'spell': RELIQUARY_OF_THE_LOST})
        with self.assertRaisesRegex(Unmodelled, 'is not cast at an enemy'):
            self.scenario(entry)

    def test_a_self_trigger_is_cast_with_no_explicit_target_and_counts_completed_casts(self):
        scenario, expectations = self.scenario(self_trigger_entry())
        casts = self.trigger_casts(scenario)
        self.assertTrue(casts)
        self.assertTrue(all('target' not in step for step in casts))
        trials = next(step for step in scenario['steps'] if step.get('label') == f'{BEYOND_DEATH} proc trials')
        self.assertEqual(trials['metric'], 'spell_cast_count')
        self.assertIn('baseline', expectations[0].model)
        self.assertIn(f'completed casts of {RELIQUARY_OF_THE_LOST} on the caster', expectations[0].rule)

    def test_a_self_trigger_needs_completed_casts_or_added_landed_hits_as_trials(self):
        with self.assertRaisesRegex(ValueError, 'whose trials are its completed casts'):
            self.scenario(self_trigger_entry(trial_casts=False))

    def test_a_hostile_spell_is_not_a_self_trigger(self):
        entry = self_trigger_entry(trigger={'action': 'cast', 'spell': 500627, 'target': 'self'})
        with self.assertRaisesRegex(Unmodelled, 'is not a self cast'):
            self.scenario(entry)


DUSK_BLADE, DUSK_BLADE_OFF_HAND = 802258, 803502
OFF_HAND_TRIALS = '92111 proc trials spell_damage_count 803502'
OFF_HAND_BASELINE = '92111 proc baseline trials 803502'
LANDED_HITS = 'triggering hits only'


class TriggerSpellsCompareTest(unittest.TestCase):
    def setUp(self):
        self.workspace = Workspace()

    def tearDown(self):
        self.workspace.close()

    def verdict(self, readings):
        expectation = proc_expectation(minimum=1000, trigger={'action': 'cast', 'spell': DUSK_BLADE},
                                       readings=readings)
        expectation = replace(expectation, model={**expectation.model, 'chance_pct': 5.0, 'baseline': {
            **BASELINE_LABELS, 'attempts': 90, 'added_trials': {OFF_HAND_TRIALS: OFF_HAND_BASELINE}}})
        steps = proc_steps(1050, 100) + [assert_step(OFF_HAND_TRIALS, '1060'),
                                         assert_step(BASELINE_LABELS['trials'], '50'),
                                         assert_step(BASELINE_LABELS['events'], '0'),
                                         assert_step(OFF_HAND_BASELINE, '60')]
        self.workspace.scenario(PROC_KEY, 'proc', [expectation], steps=steps)
        manifest, results = self.workspace.manifest()
        from compare import compare
        [verdict] = [verdict for verdict in compare(manifest, results, tooltips=chance_reader(5.0))
                     if verdict.check == PROC_CHECK]
        return verdict

    def test_every_landed_hit_of_a_listed_spell_is_a_trial_without_the_baseline(self):
        verdict = self.verdict([{'name': LANDED_HITS, 'labels': [LABELS['trials'], OFF_HAND_TRIALS],
                                 'minus_events': False}])
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.measured, 100 / 2000)
        self.assertIn('100 procs in 2000 trials', verdict.explanation)

    def test_seeded_trials_of_the_first_spell_only_alert(self):
        verdict = self.verdict([{'name': LANDED_HITS, 'labels': [LABELS['trials']], 'minus_events': False}])
        self.assertEqual(verdict.status, 'alert')
        self.assertAlmostEqual(verdict.measured, 100 / 1000)


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class TriggerSpellsScenarioTest(unittest.TestCase):
    ANGUISH, LIGHTBRINGER = 504742, 680538

    def setUp(self):
        from profile import load_class_file
        self.class_file = load_class_file(15)

    def entry(self, aura):
        return next(entry for entry in self.class_file['procs'] if entry['aura'] == aura)

    def test_the_dusk_blade_procs_count_both_strikes_and_say_so_in_the_contract(self):
        for aura in (self.ANGUISH, self.LIGHTBRINGER):
            with self.subTest(aura=aura):
                scenario, [expectation, *_] = proc_scenario(self.class_file, self.entry(aura))
                run.validate(scenario)
                measured = {step['label']: step for step in scenario['steps'] if step['action'] == 'assert'}
                added = f'{aura} proc trials spell_damage_count {DUSK_BLADE_OFF_HAND}'
                baseline = f'{aura} proc baseline trials {DUSK_BLADE_OFF_HAND}'
                self.assertEqual((measured[added]['metric'], measured[added]['spell'], measured[added]['target']),
                                 ('spell_damage_count', DUSK_BLADE_OFF_HAND, 'dummy'))
                self.assertEqual(measured[baseline]['spell'], DUSK_BLADE_OFF_HAND)
                self.assertEqual(measured[f'{aura} proc trials']['spell'], DUSK_BLADE)
                self.assertEqual(expectation.model['readings'][0]['labels'], [f'{aura} proc trials', added])
                self.assertEqual(expectation.model['baseline']['added_trials'], {added: baseline})
                self.assertIn(f'Each landed hit of {DUSK_BLADE} or {DUSK_BLADE_OFF_HAND} rolls the proc',
                              scenario['contract'])
                self.assertIn('Residual failure probability', scenario['contract'])
                self.assertIn('one trial per landed hit of any listed spell', expectation.rule)

    def test_trigger_spells_need_the_trigger_first_a_second_spell_a_source_and_no_readings(self):
        entry = self.entry(self.ANGUISH)
        unsourced = {key: value for key, value in entry.items() if key != 'trigger_spells_source'}
        for bad in ({**entry, 'trigger_spells': [DUSK_BLADE_OFF_HAND, DUSK_BLADE]},
                    {**entry, 'trigger_spells': [DUSK_BLADE]}, {**entry, 'trigger_spells': [DUSK_BLADE] * 2},
                    {**entry, 'trial_readings': [{'name': 'every strike', 'adds': []}]}, unsourced,
                    {**entry, 'trigger': {**entry['trigger'], 'target': 'ally'}}):
            with self.subTest(entry={key: bad.get(key) for key in ('trigger', 'trigger_spells')}):
                with self.assertRaises(ValueError):
                    proc_scenario(self.class_file, bad)

    def test_without_trigger_spells_the_trials_stay_the_first_spell(self):
        entry = {key: value for key, value in self.entry(self.ANGUISH).items()
                 if key not in ('trigger_spells', 'trigger_spells_source')}
        scenario, [expectation, *_] = proc_scenario(self.class_file, entry)
        self.assertEqual(expectation.model['readings'][0]['labels'], [f'{self.ANGUISH} proc trials'])
        self.assertNotIn('added_trials', expectation.model['baseline'])
        self.assertNotIn('Each landed hit', scenario['contract'])


    def test_trigger_lands_no_hit_needs_trigger_spells_and_a_code_line(self):
        entry = self.entry(self.ANGUISH)
        plain = {key: value for key, value in entry.items() if key not in ('trigger_spells', 'trigger_spells_source')}
        for bad in ({**plain, 'trigger_lands_no_hit': 'AscensionWitchHunter.cpp:10 rolls per hit'},
                    {**entry, 'trigger_lands_no_hit': 'the handler rolls per landed hit'},
                    {**entry, 'trigger_lands_no_hit': True}):
            with self.subTest(source=bad['trigger_lands_no_hit']):
                with self.assertRaises(ValueError):
                    proc_scenario(self.class_file, bad)

    def test_trigger_lands_no_hit_names_the_added_hits_as_the_trials(self):
        source = 'AscensionWitchHunter.cpp:10 rolls once per landed hit of 803502'
        entry = {**self.entry(self.ANGUISH), 'trigger_lands_no_hit': source}
        scenario, [expectation, *_] = proc_scenario(self.class_file, entry)
        self.assertIs(expectation.model['trigger_lands_no_hit'], True)
        self.assertIn(f'The trigger {DUSK_BLADE} lands no hit of its own: {source}', scenario['contract'])
        self.assertIn(f'trials: damage events of {DUSK_BLADE_OFF_HAND} on the target', expectation.rule)
        self.assertIn('any landed hit of it alerts', expectation.rule)
        plain, [unflagged, *_] = proc_scenario(self.class_file, self.entry(self.ANGUISH))
        self.assertNotIn('trigger_lands_no_hit', unflagged.model)
        self.assertEqual(plain['steps'], scenario['steps'])


SPEARS_OF_GLORY, RADIANT_FLAME, RADIANT_FLAME_TICK = 804629, 806060, 807058


class TriggerLandsNoHitCompareTest(unittest.TestCase):
    def setUp(self):
        self.workspace = Workspace()

    def tearDown(self):
        self.workspace.close()

    def verdict(self, events, *, flagged=True, trigger_hits=0, added=2060, held=60, held_events=0):
        expectation = proc_expectation(minimum=1000, trigger={'action': 'cast', 'spell': DUSK_BLADE},
                                       readings=[{'name': LANDED_HITS, 'labels': [LABELS['trials'], OFF_HAND_TRIALS],
                                                  'minus_events': False}])
        model = {**expectation.model, 'chance_pct': 15.0, 'baseline': {
            **BASELINE_LABELS, 'attempts': 90, 'added_trials': {OFF_HAND_TRIALS: OFF_HAND_BASELINE}}}
        if flagged:
            model['trigger_lands_no_hit'] = True
        steps = [assert_step(LABELS['aura'], '1'), assert_step(LABELS['trials'], str(trigger_hits)),
                 assert_step(LABELS['events'], str(events + held_events)), assert_step(LABELS['attempts'], '600'),
                 assert_step(OFF_HAND_TRIALS, str(added)), assert_step(BASELINE_LABELS['trials'], '0'),
                 assert_step(BASELINE_LABELS['events'], str(held_events)), assert_step(OFF_HAND_BASELINE, str(held))]
        self.workspace.scenario(PROC_KEY, 'proc', [replace(expectation, model=model)], steps=steps)
        manifest, results = self.workspace.manifest()
        from compare import compare
        [verdict] = [verdict for verdict in compare(manifest, results, tooltips=chance_reader(15.0))
                     if verdict.check == PROC_CHECK]
        return verdict

    def test_the_added_hits_alone_are_the_trials_without_the_baseline(self):
        verdict = self.verdict(300)
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.measured, 300 / 2000)
        self.assertIn('300 procs in 2000 trials', verdict.explanation)
        self.assertIn('no event in 60 baseline trials without the passive', verdict.explanation)

    def test_seeded_mutant_at_twenty_percent_alerts(self):
        verdict = self.verdict(400)
        self.assertEqual(verdict.status, 'alert')
        self.assertAlmostEqual(verdict.measured, 400 / 2000)

    def test_without_the_flag_a_trigger_without_hits_stays_unmeasured(self):
        verdict = self.verdict(300, flagged=False)
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn('no usable trial', verdict.explanation)

    def test_a_landed_hit_of_the_trigger_itself_alerts(self):
        verdict = self.verdict(300, trigger_hits=5)
        self.assertEqual(verdict.status, 'alert')
        self.assertIn(f'the trigger {DUSK_BLADE} landed hits of its own in {PROC_KEY} (5)', verdict.explanation)

    def test_a_baseline_arm_without_a_landed_hit_is_not_judged(self):
        verdict = self.verdict(300, added=2000, held=0)
        self.assertEqual(verdict.status, 'insufficient_trials')
        self.assertIn('no landed hit of the added spells in the baseline arm', verdict.explanation)

    def test_a_proc_in_the_baseline_arm_alerts_and_never_reads_ok(self):
        verdict = self.verdict(300, held_events=3)
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('3 events in 60 baseline trials without the passive', verdict.explanation)


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class SpearsOfGloryScenarioTest(unittest.TestCase):
    def test_a_radiant_flame_proc_reads_its_ticks_as_the_trials(self):
        from profile import load_class_file
        class_file = load_class_file(27)
        entry = {'aura': SPEARS_OF_GLORY, 'name': 'Spears of Glory', 'chance_token': '$h', 'band': True,
                 'baseline': True, 'trigger': {'action': 'cast', 'spell': RADIANT_FLAME},
                 'trigger_spells': [RADIANT_FLAME, RADIANT_FLAME_TICK],
                 'trigger_spells_source': 'Radiant Flame 806060 aura 227 triggers the tick 807058',
                 'trigger_lands_no_hit': 'AscensionSunClericEvents.cpp:115 rolls Chance(player, 804629) on each '
                                         '807058 damage event',
                 'event_metric': 'spell_cast_count', 'proc_spell': 807299, 'events_per_proc': 1,
                 'dbc': {str(SPEARS_OF_GLORY): {'ProcChance': 15, 'ProcFlags': 0, 'ProcCharges': 0}},
                 'spell_proc': {}, 'internal_cooldown_ms': 0, 'base_mana_per_attempt': True}
        scenario, [expectation, *_] = proc_scenario(class_file, entry)
        run.validate(scenario)
        added = f'{SPEARS_OF_GLORY} proc trials spell_damage_count {RADIANT_FLAME_TICK}'
        self.assertEqual(expectation.model['readings'][0]['labels'], [f'{SPEARS_OF_GLORY} proc trials', added])
        self.assertEqual(expectation.model['baseline']['added_trials'],
                         {added: f'{SPEARS_OF_GLORY} proc baseline trials {RADIANT_FLAME_TICK}'})
        self.assertIs(expectation.model['trigger_lands_no_hit'], True)

from test_proc_avoided import (AvoidedProcBlocksTest, AvoidedProcJudgeTest, AvoidedProcLabelTest,  # noqa: E402,F401
                               AvoidedProcMissesTest, AvoidedProcPreconditionTest, AvoidedProcScenarioTest,
                               AvoidedProcStackEventsTest)
from test_proc_target_state import ProcTargetStateJudgeTests, ProcTargetStateScenarioTests  # noqa: E402,F401
from test_proc_pet_energize import PetEnergizeJudgeTests, PetEnergizeStepTests  # noqa: E402,F401


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ChanceModifierTests(unittest.TestCase):
    REFRESHING_CHILL = 300940
    FRIGID_WINDS = 504357

    def entry(self, **changes) -> dict:
        from profile import load_fixture_class_file
        entry = next(entry for entry in load_fixture_class_file(23)['procs'] if entry['aura'] == self.REFRESHING_CHILL)
        return {**entry, 'band': True, 'chance_modifiers': [[self.FRIGID_WINDS, '$s1']], **changes}

    def class_file(self) -> dict:
        from profile import load_fixture_class_file
        class_file = load_fixture_class_file(23)
        return {**class_file, 'procs': [*class_file['procs'], self.entry()]}

    def test_the_modifier_adds_its_stated_points_and_is_learned_with_the_aura(self):
        class_file = self.class_file()
        plan = proc_plan(class_file, self.entry())
        self.assertEqual((plan.chance_pct, plan.needed), (25.0, 12443))
        scenario, [expectation, *_] = proc_scenario(class_file, self.entry())
        learned = [step['spell'] for step in scenario['steps'] if step['action'] == 'learn']
        self.assertLess(learned.index(self.REFRESHING_CHILL), learned.index(self.FRIGID_WINDS))
        baseline = next(index for index, step in enumerate(scenario['steps'])
                        if step.get('label') == f'{self.REFRESHING_CHILL} proc baseline trials')
        aura = next(index for index, step in enumerate(scenario['steps'])
                    if step['action'] == 'learn' and step['spell'] == self.REFRESHING_CHILL)
        self.assertLess(baseline, aura)
        self.assertEqual(expectation.label, f'{self.REFRESHING_CHILL} proc_rate with {self.FRIGID_WINDS}')
        self.assertEqual(expectation.model['chance_modifiers'], [[self.FRIGID_WINDS, '$s1']])

    def test_the_entry_without_a_modifier_keeps_its_label_and_chance(self):
        from profile import load_fixture_class_file
        plain = next(entry for entry in load_fixture_class_file(23)['procs'] if entry['aura'] == self.REFRESHING_CHILL)
        class_file = self.class_file()
        _, [expectation, *_] = proc_scenario(class_file, plain)
        self.assertEqual(expectation.label, f'{self.REFRESHING_CHILL} proc_rate')
        self.assertEqual(proc_plan(class_file, plain).chance_pct, 20.0)
        self.assertNotIn('chance_modifiers', expectation.model)

    def test_a_modifier_without_its_chance_token_is_refused(self):
        for modifiers in ([[self.FRIGID_WINDS, '$s2']], [[self.FRIGID_WINDS]], [['504357', '$s1']]):
            with self.subTest(modifiers=modifiers), self.assertRaises(ValueError):
                proc_plan(self.class_file(), self.entry(chance_modifiers=modifiers))

    def test_the_stated_rate_passes_and_a_mutant_at_the_unmodified_chance_alerts(self):
        from compare import banded_rate, rate_judgement
        plan = proc_plan(self.class_file(), self.entry())
        expected = plan.chance_pct / 100
        for procs, status in ((4666.0, 'ok'), (3733.0, 'alert')):
            with self.subTest(procs=procs):
                judged, low, high, why = rate_judgement(procs, 18665.0, plan.needed, expected)
                judged, *_ = banded_rate(judged, low, high, expected, why)
                self.assertEqual(judged, status)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AppliedChanceTokenTests(unittest.TestCase):
    JAGGED_AURA = 653281
    JAGGED_ENCHANT = 653279

    def entry(self, **changes) -> dict:
        from profile import load_class_file
        entry = next(entry for entry in load_class_file(18)['procs'] if entry['aura'] == self.JAGGED_AURA)
        return {**entry, **changes}

    def class_file(self, entry: dict) -> dict:
        from profile import load_class_file
        class_file = load_class_file(18)
        return {**class_file, 'procs': [*(other for other in class_file['procs'] if other['aura'] != entry['aura']),
                                        entry]}

    def test_an_applied_aura_may_show_its_chance_as_its_own_h_token(self):
        entry = self.entry()
        self.assertEqual(proc_plan(self.class_file(entry), entry).chance_pct, 30.0)
        scenario, [expectation, *_] = proc_scenario(self.class_file(entry), entry)
        self.assertEqual((expectation.model['chance_spell'], expectation.model['chance_kind']),
                         (self.JAGGED_ENCHANT, 'chance_pct'))
        steps = run.validate(scenario)['steps']
        self.assertFalse([step for step in steps if step['action'] == 'learn' and step['spell'] == self.JAGGED_AURA])
        self.assertEqual([step['spell'] for step in steps if step['action'] == 'set_aura'], [self.JAGGED_AURA])

    def test_an_applied_aura_with_another_token_is_refused(self):
        entry = self.entry(chance_token='$653281s2')
        with self.assertRaises(ValueError):
            proc_plan(self.class_file(entry), entry)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class BorrowedModifierTokenTests(unittest.TestCase):
    FLAMES_OF_THE_SINNED = 560207
    FLAMES_OF_SIN = 803422

    def entry(self, **changes) -> dict:
        return {'aura': self.FLAMES_OF_THE_SINNED, 'name': 'Flames of the Sinned', 'chance_token': '$h', 'band': True,
                'trigger': {'action': 'cast', 'spell': 803364}, 'trigger_text': 'Your Smite Evil',
                'event_metric': 'spell_cast_count', 'events_exclude_trigger_casts': True, 'proc_spell': 803364,
                'events_per_proc': 1, 'chance_modifiers': [[self.FLAMES_OF_SIN, '$803422s3']], **changes}

    def class_file(self, entry: dict) -> dict:
        from profile import load_fixture_class_file
        class_file = load_fixture_class_file(23)
        return {**class_file, 'procs': [*class_file['procs'], entry]}

    def test_a_modifier_without_a_tooltip_borrows_the_auras_reference_token(self):
        entry = self.entry()
        self.assertEqual(proc_plan(self.class_file(entry), entry).chance_pct, 35.0)
        _, [expectation, *_] = proc_scenario(self.class_file(entry), entry)
        self.assertEqual(expectation.model['chance_modifier_tooltips'], {'803422': self.FLAMES_OF_THE_SINNED})

    def test_a_modifier_with_its_own_token_borrows_nothing(self):
        from profile import load_fixture_class_file
        entry = next(entry for entry in load_fixture_class_file(23)['procs'] if entry['aura'] == 300940)
        entry = {**entry, 'band': True, 'chance_modifiers': [[504357, '$s1']]}
        _, [expectation, *_] = proc_scenario(self.class_file(entry), entry)
        self.assertNotIn('chance_modifier_tooltips', expectation.model)

    def test_only_a_reference_to_the_modifier_itself_is_borrowed(self):
        for token in ('$803422s2', '$803423s3', '$s3'):
            entry = self.entry(chance_modifiers=[[self.FLAMES_OF_SIN, token]])
            with self.subTest(token=token), self.assertRaises(ValueError):
                proc_plan(self.class_file(entry), entry)

    def test_compare_reads_the_borrowed_token_again_and_a_changed_one_alerts(self):
        from compare import Verdict, stated_chance
        from profile import base_steps
        from test_behaviours import FakeRun
        entry = self.entry()
        class_file = self.class_file(entry)
        _, [expectation, *_] = proc_scenario(class_file, entry)
        values = {step['label']: 0.0 for step in base_steps(class_file) if step.get('action') == 'assert'}

        class Shown:
            def __init__(self, text, kind, value):
                self.text, self.kind, self.value = text, kind, value

        class Tooltips:
            def __init__(self, points):
                self.points = points

            def read(self, spell, caster, forced=None, unscaled=False):
                shown = {self.FLAMES: [Shown('$h', 'chance_pct', 25.0), Shown('$803422s3', 'percent', self.points)]}
                return type('Readout', (), {'values': shown.get(spell, [])})()

        Tooltips.FLAMES = self.FLAMES_OF_THE_SINNED
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'key', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        manifest = {'class_file': class_file}
        self.assertEqual(stated_chance(manifest, FakeRun(values), expectation, Tooltips(10.0), base, 0.35), 35.0)
        changed = stated_chance(manifest, FakeRun(values), expectation, Tooltips(5.0), base, 0.35)
        self.assertEqual(changed.status, 'alert')


class OffHandTrialTests(unittest.TestCase):
    OFF_HAND = {'item': 2027, 'slot': 16, 'subclass': 7, 'min_damage': 17.25, 'max_damage': 28.75, 'speed_ms': 1800,
                'inventory_type': 13, 'normalized_speed': 2.4, 'skill_line': 43}

    def dual_wielding(self) -> dict:
        main = {**CLASS_FILE['weapon'], 'skill_line': 44}
        return {**CLASS_FILE, 'weapon_sets': {'Pair': {'main_hand': main, 'off_hand': self.OFF_HAND, 'ranged': None}},
                'default_weapon_set': 'Pair'}

    def entry(self, **changes) -> dict:
        entry = next(entry for entry in CLASS_FILE['procs'] if entry['aura'] == 560648)
        return {**entry, 'trial_hand': 1, **changes}

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_off_hand_trials_read_hand_one_at_the_off_hand_speed(self):
        class_file = self.dual_wielding()
        plan = proc_plan(class_file, self.entry())
        self.assertEqual(plan.attempt_ms, 1800)
        scenario, [expectation, *_] = proc_scenario(class_file, self.entry())
        run.validate(scenario)
        reads = {step['label']: step for step in scenario['steps'] if step['action'] == 'assert'}
        labels = expectation.model['measurements']
        self.assertEqual((reads[labels['trials']]['metric'], reads[labels['trials']]['hand']), ('melee_damage_count', 1))
        self.assertEqual(reads[labels['attempts']]['hand'], 1)
        self.assertIn('off-hand melee hits', expectation.rule)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_main_hand_trials_stay_the_default(self):
        _, [expectation, *_] = proc_scenario(CLASS_FILE, next(entry for entry in CLASS_FILE['procs']
                                                              if entry['aura'] == 560648))
        self.assertIn('main-hand melee hits', expectation.rule)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_off_hand_trials_need_an_off_hand_weapon_and_a_plain_attack_trigger(self):
        with self.assertRaises(ValueError):
            proc_plan(CLASS_FILE, self.entry())
        for changes in ({'trial_hand': 2}, {'trial_hand': True},
                        {'trigger': {'action': 'cast', 'spell': 504561, 'target': 'dummy'}}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                proc_plan(self.dual_wielding(), self.entry(**changes))


class ProcStreamTests(unittest.TestCase):
    TUNDRA_WARRIORS = 92122
    ISOLATION = {'reach_yd': 0, 'source': 'seeded: a single-target trigger cast at the own dummy'}

    def entry(self, **changes) -> dict:
        from profile import load_fixture_class_file
        entry = next(entry for entry in load_fixture_class_file(23)['procs'] if entry['aura'] == self.TUNDRA_WARRIORS)
        return {**entry, **changes}

    def scenario(self, entry: dict, part: int = 0):
        from procs import proc_scenario
        from profile import load_fixture_class_file
        return proc_scenario(load_fixture_class_file(23), entry, part)

    @unittest.skipUnless(Path('/srv/coa/server-data/dbc').is_dir(), 'client DBC set not found')
    def test_a_single_stream_keeps_one_caster_and_no_stream_model(self):
        scenario, (expectation, *_) = self.scenario(self.entry())
        self.assertEqual([player['id'] for player in scenario['players']], ['caster'])
        self.assertNotIn('stream_suffixes', expectation.model)
        self.assertNotIn('location', scenario)

    @unittest.skipUnless(Path('/srv/coa/server-data/dbc').is_dir(), 'client DBC set not found')
    def test_streams_split_the_attempts_and_suffix_every_read(self):
        from procs import proc_plan
        from profile import load_fixture_class_file
        single = self.entry()
        streamed = self.entry(streams=4, isolation=self.ISOLATION)
        scenario, (expectation, *_) = self.scenario(streamed)
        run.validate(scenario, run.SIMULATED_CLOCK)
        plan = proc_plan(load_fixture_class_file(23), single)
        model = expectation.model
        self.assertEqual([player['id'] for player in scenario['players']], ['caster', 'caster1', 'caster2', 'caster3'])
        self.assertEqual([creature['id'] for creature in scenario['creatures']],
                         ['dummy', 'dummy1', 'dummy2', 'dummy3'])
        self.assertEqual(model['stream_suffixes'], [' s0', ' s1', ' s2', ' s3'])
        self.assertEqual(model['part_attempts'], math.ceil(plan.per_part / 4) * 4)
        self.assertGreaterEqual(model['part_attempts'], plan.per_part)
        self.assertEqual(model['scheduled_attempts'], plan.scheduled)
        labels = {step['label'] for step in scenario['steps'] if step['action'] == 'assert'}
        for label in model['summed_labels']:
            self.assertTrue(all(f'{label}{suffix}' in labels for suffix in model['stream_suffixes']), label)
            self.assertNotIn(label, labels)
        trigger = streamed['trigger']['spell']
        casters = [step['actor'] for step in scenario['steps'] if step['action'] == 'cast' and step['spell'] == trigger]
        self.assertEqual({actor: casters.count(actor) for actor in set(casters)},
                         dict.fromkeys(('caster', 'caster1', 'caster2', 'caster3'), casters.count('caster')))
        crossing = [item for item in model['isolation'] if item['status'] == 'alert']
        self.assertTrue(crossing)
        self.assertTrue(all(item['min'] == item['max'] == 0 for item in crossing))

    @unittest.skipUnless(Path('/srv/coa/server-data/dbc').is_dir(), 'client DBC set not found')
    def test_streams_need_an_isolation_and_a_cast_at_the_dummy(self):
        for entry in (self.entry(streams=4), self.entry(streams=4, isolation=self.ISOLATION,
                                                         trigger={'action': 'attack'})):
            with self.subTest(entry=entry.get('trigger')), self.assertRaises(ValueError):
                self.scenario(entry)

    def test_stream_reads_are_summed_before_the_judge(self):
        from compare import stream_summed
        model = {'stream_suffixes': [' s0', ' s1'], 'summed_labels': ['t', 'e']}
        run_values = FakeRunValues({'t s0': 3.0, 't s1': 4.0, 'e s0': 1.0, 'other': 9.0})
        summed = stream_summed(run_values, model)
        self.assertEqual(summed.values, {'t': 7.0, 't s0': 3.0, 't s1': 4.0, 'e s0': 1.0, 'other': 9.0})
        self.assertNotIn('t', run_values.values)
        self.assertIs(stream_summed(run_values, {}), run_values)

    def test_a_crossing_read_alerts_and_a_placement_breach_is_unmeasured(self):
        from compare import Verdict, stream_isolation
        base = Verdict('l', 'alert', None, None, None, None, '', 'k', 1, 1, PROC_CHECK)
        bounds = [{'label': 'x isolation s0 dummy 1 from s1', 'min': 0, 'max': 0, 'status': 'alert'},
                  {'label': 'x isolation s0 caster position_z', 'min': -59.25, 'max': -58.25, 'status': 'unmeasured'}]
        model = Expectation('l', PROC_CHECK, 1, 1, None, '', '', {'isolation': bounds})
        held = FakeRunValues({'x isolation s0 dummy 1 from s1': 0.0, 'x isolation s0 caster position_z': -58.75})
        crossed = FakeRunValues({'x isolation s0 dummy 1 from s1': 2.0, 'x isolation s0 caster position_z': -58.75})
        moved = FakeRunValues({'x isolation s0 dummy 1 from s1': 0.0, 'x isolation s0 caster position_z': -40.0})
        self.assertIsNone(stream_isolation([({}, held, model)], base))
        self.assertEqual(stream_isolation([({}, crossed, model)], base).status, 'alert')
        self.assertEqual(stream_isolation([({}, moved, model)], base).status, 'unmeasured')


class FakeRunValues:
    def __init__(self, values):
        self.values = values
        self.key = 'fake'
        self.status = 'completed'
        self.message = ''
        self.steps = []


class BaseManaPerAttemptTests(unittest.TestCase):
    TUNDRA_WARRIORS = 92122
    PERCENT_COST_TRIGGER = 707402
    BASE_MANA = {'power': 0, 'value': 1720, 'source': 'seeded'}

    def class_file(self) -> dict:
        from profile import load_fixture_class_file
        return {**load_fixture_class_file(23), 'base_mana': self.BASE_MANA}

    def entry(self, **changes) -> dict:
        entry = next(entry for entry in self.class_file()['procs'] if entry['aura'] == self.TUNDRA_WARRIORS)
        return {**entry, 'trigger': {'action': 'cast', 'spell': self.PERCENT_COST_TRIGGER}, **changes}

    def casts_and_refills(self, steps: list[dict]) -> tuple[int, int]:
        casts = [index for index, step in enumerate(steps)
                 if step.get('action') == 'cast' and step.get('spell') == self.PERCENT_COST_TRIGGER]
        refilled = [index for index in casts
                    if any(step.get('action') == 'set_power' and step.get('value') == 1720
                           for step in steps[max(0, index - 4):index])]
        return len(casts), len(refilled)

    @unittest.skipUnless(Path('/srv/coa/server-data/dbc').is_dir(), 'client DBC set not found')
    def test_every_attempt_of_a_percent_cost_trigger_refills_base_mana_when_asked(self):
        from procs import proc_scenario
        scenario, _ = proc_scenario(self.class_file(), self.entry(base_mana_per_attempt=True))
        casts, refilled = self.casts_and_refills(scenario['steps'])
        self.assertGreater(casts, 0)
        self.assertEqual(refilled, casts)

    @unittest.skipUnless(Path('/srv/coa/server-data/dbc').is_dir(), 'client DBC set not found')
    def test_without_the_field_no_attempt_refills_mana(self):
        from procs import proc_scenario
        scenario, _ = proc_scenario(self.class_file(), self.entry())
        self.assertEqual(self.casts_and_refills(scenario['steps'])[1], 0)

    @unittest.skipUnless(Path('/srv/coa/server-data/dbc').is_dir(), 'client DBC set not found')
    def test_a_stated_dummy_distance_places_the_dummy_and_absent_keeps_the_default(self):
        from procs import proc_scenario
        from values import DUMMY_DISTANCE
        placed, _ = proc_scenario(self.class_file(), self.entry(dummy_distance=17.5))
        self.assertEqual(placed['creatures'][0]['distance'], 17.5)
        self.assertIn('The dummy stands 17.5 yd from the caster.', placed['contract'])
        plain, _ = proc_scenario(self.class_file(), self.entry())
        self.assertEqual(plain['creatures'][0]['distance'], DUMMY_DISTANCE)
        with self.assertRaises(ValueError):
            proc_scenario(self.class_file(), self.entry(dummy_distance=0))

    @unittest.skipUnless(Path('/srv/coa/server-data/dbc').is_dir(), 'client DBC set not found')
    def test_the_field_on_a_trigger_without_a_percent_cost_is_refused(self):
        from procs import proc_scenario
        entry = {**self.entry(base_mana_per_attempt=True), 'trigger': {'action': 'cast', 'spell': 504868}}
        with self.assertRaises(ValueError):
            proc_scenario(self.class_file(), entry)


class TakenHitProcTests(unittest.TestCase):
    TUNDRA_WARRIORS = 92122
    STRIKER_SPELL = 41394

    def entry(self, **changes) -> dict:
        from profile import load_fixture_class_file
        entry = next(entry for entry in load_fixture_class_file(23)['procs'] if entry['aura'] == self.TUNDRA_WARRIORS)
        return {**entry, 'trigger': {'action': 'taken_hit', 'spell': self.STRIKER_SPELL, 'striker_entry': 36},
                **changes}

    @unittest.skipUnless(Path('/srv/coa/server-data/dbc').is_dir(), 'client DBC set not found')
    def test_a_taken_hit_proc_counts_the_strikers_hits_on_the_caster_after_a_baseline(self):
        from procs import proc_scenario
        from profile import load_fixture_class_file
        scenario, [expectation] = proc_scenario(load_fixture_class_file(23), self.entry(baseline=True))
        run.validate(scenario)
        self.assertEqual([(creature['id'], creature['entry']) for creature in scenario['creatures']], [('striker', 36)])
        casts = [step for step in scenario['steps'] if step['action'] == 'cast']
        self.assertTrue(casts and all((step['actor'], step['target'], step['spell'])
                                      == ('striker', 'caster', self.STRIKER_SPELL) for step in casts))
        trials = next(step for step in scenario['steps'] if step.get('label') == f'{self.TUNDRA_WARRIORS} proc trials')
        self.assertEqual((trials['caster'], trials['target'], trials['metric']),
                         ('striker', 'caster', 'spell_damage_count'))
        steps = scenario['steps']
        baseline = next(index for index, step in enumerate(steps)
                        if step.get('label') == f'{self.TUNDRA_WARRIORS} proc baseline trials')
        learn = next(index for index, step in enumerate(steps)
                     if step['action'] == 'learn' and step.get('spell') == self.TUNDRA_WARRIORS)
        self.assertLess(baseline, learn)
        self.assertIn('baseline', expectation.model)

    @unittest.skipUnless(Path('/srv/coa/server-data/dbc').is_dir(), 'client DBC set not found')
    def test_a_taken_hit_proc_needs_a_spell_and_a_striker(self):
        from procs import proc_scenario
        from profile import load_fixture_class_file
        for trigger in ({'action': 'taken_hit', 'spell': self.STRIKER_SPELL},
                        {'action': 'taken_hit', 'striker_entry': 36}):
            with self.subTest(trigger=trigger), self.assertRaises(ValueError):
                proc_scenario(load_fixture_class_file(23), {**self.entry(), 'trigger': trigger})


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class ControlWeaponScenarioTest(unittest.TestCase):
    GRASP, TWO_HANDER, ONE_HANDER = 707064, 2529, 2027

    def setUp(self):
        from profile import for_entry, load_class_file
        self.class_file = for_entry(load_class_file(15), self.GRASP)

    def entry(self, **changes):
        entry = next(entry for entry in self.class_file['procs'] if entry['aura'] == self.GRASP)
        return {**entry, **changes}

    def test_the_first_part_swings_the_one_hander_with_the_passive_before_the_two_hander(self):
        scenario, [expectation, *_] = proc_scenario(self.class_file, self.entry())
        run.validate(scenario)
        steps = scenario['steps']
        index = {(step['action'], step.get('item'), step.get('label')): position for position, step in enumerate(steps)}
        learn = next(position for position, step in enumerate(steps)
                     if step == {'action': 'learn', 'actor': 'caster', 'spell': self.GRASP})
        control = index[('equip', self.ONE_HANDER, None)]
        trials = index[('assert', None, f'{self.GRASP} proc baseline trials')]
        events = index[('assert', None, f'{self.GRASP} proc baseline events')]
        back = max(position for position, step in enumerate(steps)
                   if step['action'] == 'equip' and step['item'] == self.TWO_HANDER)
        self.assertLess(learn, control)
        self.assertLess(control, trials)
        self.assertLess(events, back)
        self.assertLess(back, index[('wait', None, 'swings')])
        self.assertEqual(steps[index[('wait', None, 'control swings')]]['ms'],
                         math.ceil(20 * EXCLUDED_OUTCOME_MARGIN) * 2300)
        self.assertEqual((steps[trials]['metric'], steps[trials]['hand']), ('melee_damage_count', 0))
        self.assertEqual((steps[events]['metric'], steps[events]['spell']), ('spell_cast_count', 680483))
        self.assertEqual(expectation.model['baseline'],
                         {'trials': f'{self.GRASP} proc baseline trials',
                          'events': f'{self.GRASP} proc baseline events', 'attempts': 20,
                          'control_weapon': 'Inquisition', 'control_item': self.ONE_HANDER, 'minimum_trials': 20})
        self.assertIn('control arm in part 1: the Inquisition one-handed main hand 2027', expectation.rule)
        self.assertLessEqual(scenario['timeout_ms'], MAX_SCENARIO_MS)

    def test_the_later_parts_hold_no_control_arm(self):
        scenario, [expectation, *_] = proc_scenario(self.class_file, self.entry(), 1)
        self.assertNotIn(self.ONE_HANDER, [step.get('item') for step in scenario['steps']])
        self.assertNotIn('baseline', expectation.model)

    def test_without_the_option_no_one_hander_is_swung_and_no_control_is_judged(self):
        entry = {key: value for key, value in self.entry().items() if key != 'control_weapon'}
        scenario, [expectation, *_] = proc_scenario(self.class_file, entry)
        self.assertNotIn(self.ONE_HANDER, [step.get('item') for step in scenario['steps']])
        self.assertNotIn('baseline', expectation.model)
        self.assertNotIn('control arm', expectation.rule)
        self.assertLess(proc_plan(self.class_file, entry).parts, proc_plan(self.class_file, self.entry()).parts)

    def test_the_control_needs_a_one_hander_a_two_handed_own_set_and_a_main_hand_attack_trigger(self):
        from profile import with_weapon_set
        one_handed_own = with_weapon_set(self.class_file, 'Inquisition', {})
        for name, class_file, entry in (
                ('two-handed control', self.class_file, self.entry(control_weapon='Black Knight')),
                ('unknown set', self.class_file, self.entry(control_weapon='Nope')),
                ('one-handed own set', one_handed_own, self.entry()),
                ('cast trigger', self.class_file, self.entry(trigger={'action': 'cast', 'spell': 680483})),
                ('off hand', self.class_file, self.entry(trial_hand=1)),
                ('extra events', self.class_file, self.entry(extra_event_terms=[{'metric': 'spell_cast_count',
                                                                                  'spell': 680483}]))):
            with self.subTest(case=name), self.assertRaises(ValueError):
                proc_scenario(class_file, entry)

    def test_a_control_set_needing_spells_its_own_set_does_not_learn_is_refused(self):
        seeded = {**self.class_file, 'weapon_set_spells': {'Inquisition': [707072]}}
        with self.assertRaisesRegex(ValueError, r'needs the weapon set spells \[707072\]'):
            proc_scenario(seeded, self.entry())
        shared = {**self.class_file, 'weapon_set_spells': {'Inquisition': [707072], 'Black Knight': [707072]}}
        scenario, _ = proc_scenario(shared, self.entry())
        steps = scenario['steps']
        learns = [position for position, step in enumerate(steps)
                  if step == {'action': 'learn', 'actor': 'caster', 'spell': 707072}]
        first_equip = next(position for position, step in enumerate(steps) if step['action'] == 'equip')
        self.assertEqual(len(learns), 1)
        self.assertLess(learns[0], first_equip)

    def test_the_finished_class_files_hold_no_control_weapon(self):
        from profile import load_class_file
        for class_id in (19, 23):
            with self.subTest(class_id=class_id):
                self.assertEqual([entry['aura'] for entry in load_class_file(class_id).get('procs', [])
                                  if 'control_weapon' in entry], [])


CONTROL_LABELS = {**BASELINE_LABELS, 'attempts': 20, 'control_weapon': 'Inquisition', 'control_item': 2027,
                  'minimum_trials': 20}


class ControlWeaponCompareTest(unittest.TestCase):
    def setUp(self):
        self.workspace = Workspace()

    def tearDown(self):
        self.workspace.close()

    def verdict(self, control_trials: int, control_events: int, aura: int = 1):
        expectation = proc_expectation()
        expectation = replace(expectation, model={**expectation.model, 'baseline': CONTROL_LABELS})
        steps = proc_steps(1699 + control_trials, 340 + control_events, aura=aura) + [
            assert_step(BASELINE_LABELS['trials'], str(control_trials)),
            assert_step(BASELINE_LABELS['events'], str(control_events))]
        self.workspace.scenario(PROC_KEY, 'proc', [expectation], steps=steps)
        manifest, results = self.workspace.manifest()
        from compare import compare
        [verdict] = [verdict for verdict in compare(manifest, results, tooltips=chance_reader())
                     if verdict.check == PROC_CHECK]
        return verdict

    def test_a_silent_control_arm_is_taken_out_of_the_judged_trials(self):
        verdict = self.verdict(27, 0)
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.measured, 340 / 1699)
        self.assertIn('no event in 27 control hits with the Inquisition one-handed main hand 2027',
                      verdict.explanation)

    def test_seeded_procs_on_the_one_hander_alert(self):
        verdict = self.verdict(27, 6)
        self.assertEqual(verdict.status, 'alert')
        self.assertEqual(verdict.measured, 6)
        self.assertIn('6 events in 27 control hits with the Inquisition one-handed main hand 2027', verdict.explanation)

    def test_too_few_control_hits_are_not_judged(self):
        verdict = self.verdict(12, 0)
        self.assertEqual(verdict.status, 'insufficient_trials')
        self.assertIn('fewer than the 20 the control arm needs', verdict.explanation)

    def test_an_uncounted_control_part_is_not_judged(self):
        verdict = self.verdict(27, 0, aura=0)
        self.assertEqual(verdict.status, 'insufficient_trials')
        self.assertIn('control weapon was not judged', verdict.explanation)


HEAL_GUARDS = {'ally total': '92111 proc heal ally total', 'ally effective': '92111 proc heal ally effective',
               'caster effective': '92111 proc heal caster effective'}


def effective_heal_entry(**changes):
    entry = {**{key: value for key, value in templar_proc(TRANSCENDENT_GUARDIAN).items() if key != 'trial_readings'},
             'trial': 'effective_heal', 'event_metric': 'spell_cast_count', 'proc_spell': SCOURGEBANE_STRIKE}
    return {**entry, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class EffectiveHealTrialTest(unittest.TestCase):
    def test_the_ally_heals_are_the_trials_and_the_ally_is_low_before_each_cast(self):
        entry = effective_heal_entry()
        plan = proc_plan(CLASS_FILE, entry)
        scenario, [expectation] = proc_scenario(CLASS_FILE, entry, 0)
        run.validate(scenario)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['target'] == 'ally']
        self.assertEqual(len(casts), plan.per_part)
        for index in casts:
            self.assertIn({'action': 'set_health', 'actor': 'ally', 'value': 1, 'maximum': 2000000000},
                          steps[index - 4:index])
            self.assertNotIn('relocate', [step['action'] for step in steps[index - 4:index]])
        measured = {step['label']: step for step in steps if step['action'] == 'assert'}
        trials = measured['804571 proc trials']
        self.assertEqual((trials['metric'], trials['spell'], trials['target']),
                         ('spell_heal_count', TEMPLE_GUARDIAN, 'ally'))
        guards = expectation.model['heal_guards']
        self.assertEqual([(measured[guards[key]]['metric'], measured[guards[key]]['target']) for key in guards],
                         [('spell_heal_total', 'ally'), ('spell_effective_heal_total', 'ally'),
                          ('spell_effective_heal_total', 'caster')])
        self.assertIn('the caster stays at full health', expectation.rule)

    def test_without_the_trial_field_the_ally_casts_stay_the_trials(self):
        scenario, [expectation] = proc_scenario(CLASS_FILE, templar_proc(TRANSCENDENT_GUARDIAN), 0)
        self.assertNotIn('heal_guards', expectation.model)
        self.assertFalse(any(step['action'] == 'set_health' for step in scenario['steps']))

    def test_the_trial_is_refused_off_an_ally_cast_or_with_another_value(self):
        for entry in (effective_heal_entry(trial='heal'),
                      effective_heal_entry(trigger={'action': 'cast', 'spell': TEMPLE_GUARDIAN}),
                      effective_heal_entry(trial_casts=True)):
            with self.subTest(entry=entry['trial']), self.assertRaises(ValueError):
                proc_plan(CLASS_FILE, entry)


class EffectiveHealCompareTest(unittest.TestCase):
    def verdict(self, events=340, ally_total=5000, ally_effective=5000, caster_effective=0):
        workspace = Workspace()
        self.addCleanup(workspace.close)
        expectation = proc_expectation()
        expectation = replace(expectation, model={**expectation.model, 'heal_guards': HEAL_GUARDS})
        steps = proc_steps(1699, events) + [assert_step(HEAL_GUARDS['ally total'], str(ally_total)),
                                            assert_step(HEAL_GUARDS['ally effective'], str(ally_effective)),
                                            assert_step(HEAL_GUARDS['caster effective'], str(caster_effective))]
        workspace.scenario(PROC_KEY, 'proc', [expectation], steps=steps)
        manifest, results = workspace.manifest()
        from compare import compare
        [verdict] = [verdict for verdict in compare(manifest, results, tooltips=chance_reader())
                     if verdict.check == PROC_CHECK]
        return verdict

    def test_effective_heals_on_the_ally_only_are_judged(self):
        self.assertEqual(self.verdict().status, 'ok')

    def test_an_overheal_on_the_ally_or_an_effective_heal_on_the_caster_is_unmeasured(self):
        for changes, text in (({'ally_effective': 4900}, 'overheal 100 on the ally'),
                              ({'caster_effective': 50}, 'effective healing 50 on the caster')):
            with self.subTest(changes=changes):
                verdict = self.verdict(**changes)
                self.assertEqual(verdict.status, 'unmeasured')
                self.assertIn(text, verdict.explanation)

    def test_mutant_counting_events_that_never_roll_alerts(self):
        self.assertEqual(self.verdict(events=680).status, 'alert')


VINDICATION_OATH = 805332
CRITICAL = {'rating': 'melee', 'source': 'test: only a critical hit rolls'}


def control_reads(moment: str) -> dict:
    return {'events': [f'92111 proc critical control {moment} events 0'],
            'crits': [f'92111 proc critical control {moment} crits 801832'],
            'hits': [f'92111 proc critical control {moment} hits 801832']}


CONTROL = {'start': control_reads('start'), 'end': control_reads('end'), 'minimum_hits': 9,
           'source': CRITICAL['source']}


def critical_entry(**changes) -> dict:
    return {**templar_proc(VINDICATION_OATH), KEY: CRITICAL, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CriticalTrialsScenarioTest(unittest.TestCase):
    def test_trials_count_critical_hits_and_part_one_holds_the_control_arm(self):
        scenario, [expectation] = proc_scenario(CLASS_FILE, critical_entry(), 0)
        reads = {step['label']: step for step in scenario['steps'] if step['action'] == 'assert'}
        self.assertTrue(reads[f'{VINDICATION_OATH} proc trials']['critical'])
        self.assertEqual(scenario['players'][0]['melee_crit_rating'], 100000)
        control = expectation.model[KEY]
        for moment in ('start', 'end'):
            self.assertFalse(any(reads[label]['critical'] for label in control[moment]['hits']))
            self.assertTrue(all(reads[label]['critical'] for label in control[moment]['crits']))
        suppressed = [step for step in scenario['steps'] if step['action'] == 'set_aura' and step['spell'] == SUPPRESSOR
                      and step.get('amount') is not None]
        self.assertEqual(len(suppressed), 2 * control_hits(expectation.model['chance_pct']))
        labels = [step.get('label') for step in scenario['steps']]
        first_cast = next(index for index, step in enumerate(scenario['steps']) if step.get('spell') == SUPPRESSOR)
        self.assertLess(labels.index(control['start']['events'][0]), first_cast)
        self.assertLess(labels.index(control['end']['events'][0]), labels.index(f'{VINDICATION_OATH} proc trials'))
        self.assertIn(KEY, expectation.rule)

    def test_later_parts_have_no_control_arm(self):
        plan_parts = proc_scenario(CLASS_FILE, critical_entry(), 0)[1][0].model['parts']
        if plan_parts < 2:
            self.skipTest('a single part')
        scenario, [expectation] = proc_scenario(CLASS_FILE, critical_entry(), 1)
        self.assertNotIn(KEY, expectation.model)
        self.assertFalse(any(step.get('spell') == SUPPRESSOR for step in scenario['steps']))

    def test_an_entry_without_the_key_is_unchanged(self):
        plain = templar_proc(VINDICATION_OATH)
        scenario, [expectation] = proc_scenario(CLASS_FILE, plain, 0)
        self.assertNotIn(KEY, expectation.model)
        self.assertFalse(any('critical' in step for step in scenario['steps']))
        self.assertEqual(proc_scenario(CLASS_FILE, {**plain, KEY: None}, 0)[0], scenario)

    def test_refused_inputs(self):
        for raw in ({'rating': 'ranged', 'source': 'x'}, {'rating': 'spell', 'source': ' '}, {'rating': 'spell'},
                    'spell'):
            with self.subTest(raw=raw), self.assertRaisesRegex(ValueError, KEY):
                critical_rating(critical_entry(**{KEY: raw}))
        for changes in ({'trigger': {'action': 'attack', 'spell': 0}}, {'trial_casts': True}):
            with self.subTest(changes=changes), self.assertRaisesRegex(ValueError, KEY):
                critical_rating(critical_entry(**changes))


class CriticalControlVerdictTest(unittest.TestCase):
    def verdict(self, events=0, crits=0, hits=9, drop=None):
        expectation = proc_expectation()
        expectation.model[KEY] = CONTROL
        start, end = CONTROL['start'], CONTROL['end']
        reads = {start['events'][0]: 2, start['crits'][0]: 20, start['hits'][0]: 0, end['events'][0]: 2 + events,
                 end['crits'][0]: 20 + crits, end['hits'][0]: hits}
        if drop:
            reads.pop(drop)
        steps = proc_steps(1699, 340) + [assert_step(label, str(value)) for label, value in reads.items()]
        workspace = Workspace()
        self.addCleanup(workspace.close)
        workspace.scenario(PROC_KEY, 'proc', [expectation], steps=steps)
        manifest, results = workspace.manifest()
        from compare import compare
        [verdict] = [verdict for verdict in compare(manifest, results, tooltips=chance_reader())
                     if verdict.check == PROC_CHECK]
        return verdict

    def test_a_met_control_keeps_the_rate_verdict(self):
        verdict = self.verdict()
        self.assertEqual(verdict.status, 'ok')
        self.assertIn('critical control: 9 non-critical hits', verdict.explanation)

    def test_a_non_critical_proc_alerts(self):
        self.assertEqual(self.verdict(events=1).status, 'alert')

    def test_a_control_that_crits_or_lacks_hits_is_unmeasured(self):
        for reads in ({'crits': 1}, {'hits': 8}, {'drop': CONTROL['end']['hits'][0]}):
            with self.subTest(reads=reads):
                self.assertEqual(self.verdict(**reads).status, 'unmeasured')


STACK_READS = [f'92111 proc stacks {attempt}' for attempt in range(1, 2001)] + ['92111 proc stacks after the drain']
STACK_BASELINE = {**BASELINE_LABELS, 'attempts': 20, 'stack_events': {
    'aura': 800058, 'set': 2, 'per_cast': -2, 'completed': '92111 proc baseline completed casts',
    'reads': [f'92111 proc baseline stacks {attempt}' for attempt in range(1, 21)]
    + ['92111 proc baseline stacks after the drain']}}


class SizedAttemptsTest(unittest.TestCase):
    def entry(self, **changes) -> dict:
        return {**templar_proc(SCOURGEBANE), 'band': True, 'residual_target': 0.001, 'min_detectable': 4, **changes}

    @unittest.skipUnless(Path(DBC_DIR).is_dir(), 'client DBC set not found')
    def test_a_residual_beyond_the_band_sizing_is_refused_without_the_written_count(self):
        with self.assertRaisesRegex(ValueError, 'needs 29079 attempts'):
            proc_plan(CLASS_FILE, self.entry())

    @unittest.skipUnless(Path(DBC_DIR).is_dir(), 'client DBC set not found')
    def test_the_written_count_is_scheduled_in_parts_that_fit_the_budget(self):
        plan = proc_plan(CLASS_FILE, self.entry(sized_attempts=29079))
        self.assertEqual(plan.scheduled, 29079)
        self.assertGreaterEqual(plan.parts * plan.per_part, 29079)
        self.assertLessEqual(plan.per_part * plan.attempt_ms, PART_BUDGET_MS)

    @unittest.skipUnless(Path(DBC_DIR).is_dir(), 'client DBC set not found')
    def test_a_count_below_the_band_sizing_or_without_a_residual_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'sized_attempts'):
            proc_plan(CLASS_FILE, self.entry(min_detectable=6, sized_attempts=100))
        entry = {key: value for key, value in self.entry(sized_attempts=29079).items()
                 if key not in ('residual_target', 'min_detectable')}
        with self.assertRaisesRegex(ValueError, 'without the residual_target'):
            proc_plan(CLASS_FILE, entry)

    @unittest.skipUnless(Path(DBC_DIR).is_dir(), 'client DBC set not found')
    def test_without_the_field_the_plan_is_unchanged(self):
        self.assertEqual(proc_plan(CLASS_FILE, self.entry(min_detectable=6)).scheduled, 15927)


class AuraStackEntryTest(unittest.TestCase):
    def entry(self, **changes) -> dict:
        entry = {'aura': 705137, 'trigger': {'action': 'cast', 'spell': 801904}, 'baseline': True,
                 'trial_casts': True, 'event_metric': 'aura_stacks', 'stack_aura': 800058, 'stack_set': 2,
                 'stack_per_cast': -2, 'events_per_proc': 2, 'proc_spell': 800058,
                 'attempt_auras': [{'spell': 800058, 'stacks': 2, 'source': 'precondition fixture, not the subject'}]}
        return {key: value for key, value in {**entry, **changes}.items() if value is not None}

    def test_a_complete_entry_counts_stacks(self):
        from proc_stacks import counts_stacks
        self.assertTrue(counts_stacks(self.entry()))
        self.assertFalse(counts_stacks(self.entry(event_metric='spell_cast_count')))

    def test_an_entry_without_its_baseline_arm_fixture_or_cast_trigger_is_refused(self):
        from proc_stacks import counts_stacks
        for changes in ({'baseline': None}, {'attempt_auras': None}, {'stack_set': 1},
                        {'trigger': {'action': 'attack', 'spell': 0}}, {'stack_per_cast': -3}, {'streams': 2},
                        {'events_per_proc': 0}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                counts_stacks(self.entry(**changes))


class AuraStackCompareTest(unittest.TestCase):
    def setUp(self):
        self.workspace = Workspace()

    def tearDown(self):
        self.workspace.close()

    def verdict(self, preserved: int, baseline_preserved: int = 0, baseline: bool = True):
        expectation = proc_expectation(events_per_proc=2)
        model = {**expectation.model, 'part_attempts': 2000, 'event_labels': STACK_READS,
                 'stack_events': {'aura': 800058, 'set': 2, 'per_cast': -2, 'completed': LABELS['attempts']}}
        if baseline:
            model['baseline'] = STACK_BASELINE
        expectation = replace(expectation, model=model)
        casts = 2020 if baseline else 2000
        steps = [assert_step(LABELS['aura'], '1'), assert_step(LABELS['trials'], str(casts)),
                 assert_step(LABELS['attempts'], str(casts))]
        steps += [assert_step(label, '2' if index < preserved else '0') for index, label in enumerate(STACK_READS[:-1])]
        steps.append(assert_step(STACK_READS[-1], '2'))
        if baseline:
            stack = STACK_BASELINE['stack_events']
            steps += [assert_step(STACK_BASELINE['trials'], '20'), assert_step(stack['completed'], '20')]
            steps += [assert_step(label, '2' if index < baseline_preserved else '0')
                      for index, label in enumerate(stack['reads'][:-1])]
            steps.append(assert_step(stack['reads'][-1], '2'))
        self.workspace.scenario(PROC_KEY, 'proc', [expectation], steps=steps)
        manifest, results = self.workspace.manifest()
        from compare import compare
        [verdict] = [verdict for verdict in compare(manifest, results, tooltips=chance_reader())
                     if verdict.check == PROC_CHECK]
        return verdict

    def test_kept_stacks_after_a_completed_cast_are_the_events(self):
        verdict = self.verdict(400)
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.measured, 400 / 2000)

    def test_a_kept_stack_in_the_baseline_arm_is_an_alert(self):
        verdict = self.verdict(400, baseline_preserved=1)
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('2 events in 20 baseline trials without the passive', verdict.explanation)

    def test_without_the_baseline_arm_the_rate_is_not_judged(self):
        verdict = self.verdict(400, baseline=False)
        self.assertEqual(verdict.status, 'insufficient_trials')
        self.assertIn('baseline arm of the aura stack events', verdict.explanation)



TAKEN_STACK_BASELINE = {**BASELINE_LABELS, 'attempts': 20, 'stack_events': {
    'aura': 800058, 'set': 0, 'per_cast': 0, 'cap': 6, 'completed': BASELINE_LABELS['trials'],
    'reads': [f'92111 proc baseline stacks {attempt}' for attempt in range(1, 21)]
    + ['92111 proc baseline stacks after the drain']}}


class TakenHitStackEventsTest(unittest.TestCase):
    TUNDRA_WARRIORS = 92122
    STRIKER_SPELL = 41394
    STACK = 800058
    CONDITION = 800209

    def entry(self, **changes) -> dict:
        from profile import load_fixture_class_file
        entry = next(entry for entry in load_fixture_class_file(23)['procs'] if entry['aura'] == self.TUNDRA_WARRIORS)
        entry = {**entry, 'trigger': {'action': 'taken_hit', 'spell': self.STRIKER_SPELL, 'striker_entry': 36},
                 'baseline': True, 'event_metric': 'aura_stacks', 'stack_aura': self.STACK, 'stack_set': 0,
                 'stack_per_cast': 0, 'stack_cap': 6, 'events_per_proc': 1, 'proc_spell': self.STACK,
                 'attempt_auras': [{'spell': self.STACK, 'stacks': 0, 'source': 'seeded'},
                                   {'spell': self.CONDITION, 'stacks': 1, 'source': 'seeded'}], **changes}
        return {key: value for key, value in entry.items() if value is not None}

    @unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
    def test_the_stacks_are_reset_before_and_read_after_every_strike_in_both_arms(self):
        from profile import load_fixture_class_file
        scenario, [expectation] = proc_scenario(load_fixture_class_file(23), self.entry())
        steps = run.validate(scenario)['steps']
        strikes = [index for index, step in enumerate(steps)
                   if step['action'] == 'cast' and step['actor'] == 'striker']
        reads = {index for index, step in enumerate(steps)
                 if step.get('metric') == 'aura_stacks' and step.get('spell') == self.STACK}
        self.assertTrue(strikes)
        for strike in strikes:
            self.assertEqual([(steps[strike - offset]['spell'], steps[strike - offset]['stacks'])
                              for offset in (2, 1)], [(self.STACK, 0), (self.CONDITION, 1)])
            self.assertEqual(steps[strike + 1]['action'], 'wait')
            self.assertIn(strike + 2, reads)
        learn = next(index for index, step in enumerate(steps)
                     if step['action'] == 'learn' and step.get('spell') == self.TUNDRA_WARRIORS)
        self.assertEqual(len([strike for strike in strikes if strike < learn]), expectation.model['baseline']['attempts'])
        model = expectation.model
        self.assertEqual((model['stack_events']['cap'], model['stack_events']['per_cast']), (6, 0))
        self.assertEqual(len(model['event_labels']), model['part_attempts'] + 1)
        self.assertEqual(model['baseline']['stack_events']['completed'], model['baseline']['trials'])
        self.assertIn('after each strike interval', expectation.rule)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
    def test_a_taken_hit_stack_entry_needs_no_per_strike_change_and_a_cap(self):
        from profile import load_fixture_class_file
        for change in ({'stack_per_cast': 1}, {'stack_cap': None}, {'stack_cap': 0}):
            with self.subTest(change=change), self.assertRaises(ValueError):
                proc_plan(load_fixture_class_file(23), self.entry(**change))

    def test_attempt_auras_on_a_taken_hit_trigger_take_any_event_metric(self):
        from procs import attempt_auras
        self.assertEqual([step['spell'] for step in attempt_auras(self.entry())], [self.STACK, self.CONDITION])
        self.assertEqual([step['spell'] for step in attempt_auras(self.entry(event_metric='spell_cast_count'))],
                         [self.STACK, self.CONDITION])
        with self.assertRaises(ValueError):
            attempt_auras({**self.entry(), 'trigger': {'action': 'attack', 'spell': 0}})

    @unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
    def test_an_attack_trigger_can_count_summon_events(self):
        entry = {**templar_proc(WARRIOR_OF_DAWN), 'event_metric': 'owned_creature_summon_count', 'event_entry': 999299}
        scenario, [expectation] = proc_scenario(CLASS_FILE, entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        reads = [step for step in scenario['steps'] if step.get('metric') == 'owned_creature_summon_count']
        self.assertEqual(len(reads), 1)
        self.assertEqual(reads[0]['entry'], 999299)
        self.assertEqual(expectation.model['event_metric'], 'owned_creature_summon_count')


class TakenHitCastEventsTest(unittest.TestCase):
    BLOODRIDER = 92122
    STRIKER_SPELL = 41394
    PATH = 804787
    LOSS = 805746
    FIXTURES = [{'spell': PATH, 'stacks': 1, 'source': 'one stack to lose'},
                {'spell': LOSS, 'stacks': 0, 'source': 'no loss carried from the previous strike'}]

    def entry(self, **changes) -> dict:
        from profile import load_fixture_class_file
        entry = next(entry for entry in load_fixture_class_file(23)['procs'] if entry['aura'] == self.BLOODRIDER)
        entry = {**entry, 'trigger': {'action': 'taken_hit', 'spell': self.STRIKER_SPELL, 'striker_entry': 36},
                 'baseline': True, 'event_metric': 'spell_cast_count', 'proc_spell': self.LOSS,
                 'attempt_auras': self.FIXTURES, **changes}
        return {key: value for key, value in entry.items() if value is not None}

    @unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
    def test_the_fixtures_precede_every_strike_in_both_arms_and_the_cast_count_is_the_event(self):
        from profile import load_fixture_class_file
        scenario, [expectation] = proc_scenario(load_fixture_class_file(23), self.entry())
        steps = run.validate(scenario)['steps']
        strikes = [index for index, step in enumerate(steps)
                   if step['action'] == 'cast' and step['actor'] == 'striker']
        learn = next(index for index, step in enumerate(steps)
                     if step['action'] == 'learn' and step.get('spell') == self.BLOODRIDER)
        self.assertTrue([strike for strike in strikes if strike < learn])
        self.assertTrue([strike for strike in strikes if strike > learn])
        for strike in strikes:
            self.assertEqual([(steps[strike - offset]['spell'], steps[strike - offset]['stacks'])
                              for offset in (2, 1)], [(self.PATH, 1), (self.LOSS, 0)])
        events = [step for step in steps if step.get('metric') == 'spell_cast_count' and step.get('spell') == self.LOSS]
        self.assertEqual(len(events), 2)
        self.assertFalse([step for step in steps if step.get('metric') == 'aura_stacks'])
        self.assertEqual(expectation.model['event_metric'], 'spell_cast_count')

    @unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
    def test_without_attempt_auras_the_taken_hit_scenario_sets_no_aura_before_a_strike(self):
        from profile import load_fixture_class_file
        scenario, _ = proc_scenario(load_fixture_class_file(23), self.entry(attempt_auras=None))
        steps = scenario['steps']
        strikes = [index for index, step in enumerate(steps)
                   if step['action'] == 'cast' and step['actor'] == 'striker']
        self.assertTrue(strikes)
        self.assertFalse([strike for strike in strikes if steps[strike - 1]['action'] == 'set_aura'])


class TakenHitStackCompareTest(unittest.TestCase):
    def setUp(self):
        self.workspace = Workspace()

    def tearDown(self):
        self.workspace.close()

    def verdict(self, gained: int, baseline_gained: int = 0, peak: str = '1'):
        expectation = proc_expectation()
        model = {**expectation.model, 'trigger': {'action': 'taken_hit', 'spell': 41394, 'striker_entry': 36},
                 'part_attempts': 2000, 'event_labels': STACK_READS, 'baseline': TAKEN_STACK_BASELINE,
                 'stack_events': {'aura': 800058, 'set': 0, 'per_cast': 0, 'cap': 6,
                                  'completed': LABELS['attempts']}}
        expectation = replace(expectation, model=model)
        steps = [assert_step(LABELS['aura'], '1'), assert_step(LABELS['trials'], '2020'),
                 assert_step(LABELS['attempts'], '2020')]
        steps += [assert_step(label, peak if index == 0 else '1' if index < gained else '0')
                  for index, label in enumerate(STACK_READS[:-1])]
        steps.append(assert_step(STACK_READS[-1], '0'))
        stack = TAKEN_STACK_BASELINE['stack_events']
        steps.append(assert_step(TAKEN_STACK_BASELINE['trials'], '20'))
        steps += [assert_step(label, '1' if index < baseline_gained else '0')
                  for index, label in enumerate(stack['reads'])]
        self.workspace.scenario(PROC_KEY, 'proc', [expectation], steps=steps)
        manifest, results = self.workspace.manifest()
        from compare import compare
        [verdict] = [verdict for verdict in compare(manifest, results, tooltips=chance_reader())
                     if verdict.check == PROC_CHECK]
        return verdict

    def test_stacks_gained_after_the_strikes_are_the_events(self):
        verdict = self.verdict(400)
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.measured, 400 / 2000)

    def test_a_seeded_server_that_procs_more_often_alerts(self):
        self.assertEqual(self.verdict(600).status, 'alert')

    def test_a_seeded_server_that_procs_less_often_alerts(self):
        self.assertEqual(self.verdict(200).status, 'alert')

    def test_a_stack_gained_in_the_baseline_arm_alerts(self):
        verdict = self.verdict(400, baseline_gained=1)
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('baseline trials without the passive', verdict.explanation)

    def test_a_read_at_the_cap_leaves_the_part_uncounted(self):
        from proc_stacks import capped
        model = {'event_labels': STACK_READS, 'baseline': TAKEN_STACK_BASELINE,
                 'stack_events': {'aura': 800058, 'set': 0, 'per_cast': 0, 'cap': 6, 'completed': LABELS['attempts']}}
        self.assertEqual(capped(model, {STACK_READS[0]: 6.0}), [STACK_READS[0]])
        self.assertEqual(capped(model, {STACK_READS[0]: 5.0}), [])
        self.assertNotIn(self.verdict(400, peak='6').status, ('ok', 'alert'))


PRIMALIST_FIXTURE = {
    'class_id': 31, 'name': 'Primalist', 'race': 1, 'level': 60,
    'weapon': {'item': 2533, 'slot': 15, 'subclass': 5, 'min_damage': 84.53, 'max_damage': 119.41,
               'speed_ms': 3300, 'inventory_type': 17, 'normalized_speed': 3.3, 'skill_line': 160},
    'skill_lines': [110, 112, 114, 160, 496],
    'ratings': {'spell_hit_rating': 10000, 'melee_hit_rating': 10000, 'expertise_rating': 10000},
    'reference_stats': {'attack_power': 126.0, 'ranged_attack_power': 47.0,
                        'spell_power 1': 0.0, 'spell_power 2': 0.0, 'spell_power 3': 0.0,
                        'spell_power 4': 0.0, 'spell_power 5': 0.0, 'spell_power 6': 0.0,
                        'stat 0': 73.0, 'stat 1': 57.0, 'stat 2': 75.0, 'stat 3': 100.0, 'stat 4': 108.0,
                        'skill 110': 300.0, 'skill 112': 300.0, 'skill 114': 300.0, 'skill 160': 300.0,
                        'skill 496': 300.0},
}
BASH = 680964
BASH_PROC = 680949
TILLING_R1 = 680409


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class ActiveSelfBuffAttackProcTests(unittest.TestCase):
    def entry(self, **extra) -> dict:
        return {'aura': BASH, 'name': 'Bash', 'proc_spell': BASH_PROC, 'chance_token': '$h',
                'trigger': {'action': 'attack'}, 'cast_self_buff': True, 'cast_self_buff_power': 1000,
                'event_metric': 'spell_cast_count', 'event_actor': 'caster', **extra}

    def test_cast_self_buff_casts_active_aura_before_attack_trials_and_supports_chance_modifiers(self):
        entry = self.entry(chance_modifiers=[[TILLING_R1, '$s1']])
        plan = proc_plan(PRIMALIST_FIXTURE, entry)
        self.assertAlmostEqual(plan.chance_pct, 33.0, places=4)
        scenario, [expectation] = proc_scenario(PRIMALIST_FIXTURE, entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        learns = [step['spell'] for step in steps if step['action'] == 'learn']
        self.assertIn(BASH, learns)
        self.assertIn(TILLING_R1, learns)
        buff_cast = next(i for i, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == BASH)
        aura_check = next(i for i, step in enumerate(steps)
                          if step.get('metric') == 'aura' and step.get('spell') == BASH)
        attack = next(i for i, step in enumerate(steps) if step['action'] == 'attack')
        self.assertTrue(buff_cast < attack < aura_check)
        self.assertEqual(expectation.model['chance_modifiers'], [[TILLING_R1, '$s1']])

    def test_cast_self_buff_supports_baseline_and_attempt_auras_on_attack(self):
        entry = self.entry(baseline=20, attempt_auras=[{'spell': 800180, 'stacks': 1,
                                                        'source': 'precondition stance'}])
        scenario, [expectation] = proc_scenario(PRIMALIST_FIXTURE, entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        attacks = [i for i, step in enumerate(steps) if step['action'] == 'attack']
        buff_cast = next(i for i, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == BASH)
        self.assertEqual(len(attacks), 2)
        self.assertTrue(attacks[0] < buff_cast < attacks[1])
        self.assertEqual(steps[attacks[1] - 1], {'action': 'set_aura', 'actor': 'caster', 'spell': 800180, 'stacks': 1})
        self.assertIn('baseline', expectation.model)

    def test_cast_self_buff_refusals(self):
        for bad in (
            {'cast_self_buff': 'yes'},
            {'cast_self_buff_power': -1},
            {'cast_self_buff': False, 'cast_self_buff_power': 100},
            {'aura': 680395, 'proc_spell': 301086, 'cast_self_buff': True},
            {'cast_self_buff': False, 'attempt_auras': [{'spell': 800180, 'stacks': 1,
                                                         'source': 'precondition stance'}]},
            {'baseline': 20, 'extra_event_terms': [{'metric': 'spell_cast_count', 'actor': 'caster',
                                                    'spell': BASH_PROC}]},
        ):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                proc_scenario(PRIMALIST_FIXTURE, {**self.entry(), **bad})


def load_tests(loader, tests, pattern):
    from importlib import import_module
    for name in ('test_striker_spell_trials', 'test_taken_hit_block', 'test_per_stack_chance',
                 'test_taken_hit_volley', 'test_proc_restore_charges', 'test_proc_critical_exclude_spells',
                 'test_proc_suppressed_rolls', 'test_chance_modifier_points', 'test_chance_modifier_cap',
                 'test_chance_modifier_dummy_points', 'test_literal_chance'):
        tests.addTests(loader.loadTestsFromModule(import_module(name)))
    return tests


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class EventMinionTest(unittest.TestCase):
    RAISED = {'spell': TEMPLE_GUARDIAN, 'entry': 50999, 'source': 'pet raised once'}

    def entry(self, **changes):
        return {**effective_heal_entry(event_metric='spell_go_count', event_actor='minion', baseline=True,
                                       event_minion=dict(self.RAISED)), **changes}

    def test_the_minion_is_raised_before_the_baseline_and_its_casts_are_the_events(self):
        entry = self.entry()
        scenario, [expectation] = proc_scenario(CLASS_FILE, entry, 0)
        run.validate(scenario)
        steps = scenario['steps']
        raised = next(index for index, step in enumerate(steps) if step.get('metric') == 'owned_creature_count')
        self.assertEqual((steps[raised]['entry'], steps[raised]['equals']), (50999, 1))
        first_ally_cast = next(index for index, step in enumerate(steps)
                               if step['action'] == 'cast' and step.get('target') == 'ally')
        learn = next(index for index, step in enumerate(steps)
                     if step['action'] == 'learn' and step['spell'] == TRANSCENDENT_GUARDIAN)
        self.assertLess(raised, first_ally_cast)
        self.assertLess(raised, learn)
        events = [step for step in steps if step.get('label') in (GUARDIAN_LABELS['events'],
                                                                  '804571 proc baseline events')]
        self.assertEqual(len(events), 2)
        self.assertEqual({(step['metric'], step['spell'], step['entry']) for step in events},
                         {('spell_go_count', SCOURGEBANE_STRIKE, 50999)})
        self.assertIn(f'casts of {SCOURGEBANE_STRIKE} by the owned creature 50999, raised once by {TEMPLE_GUARDIAN}',
                      expectation.rule)

    def test_without_event_minion_a_cast_trigger_reads_no_minion_events(self):
        entry = {key: value for key, value in self.entry().items() if key != 'event_minion'}
        with self.assertRaises(ValueError):
            proc_scenario(CLASS_FILE, entry, 0)

    def test_event_minion_is_refused_off_its_shape_or_its_trigger(self):
        for entry in (self.entry(event_actor=None), self.entry(event_minion={'spell': TEMPLE_GUARDIAN, 'entry': 1}),
                      self.entry(event_minion={**self.RAISED, 'entry': 0}),
                      self.entry(event_minion={**self.RAISED, 'learn': ['x']})):
            with self.subTest(entry=entry['event_minion']), self.assertRaises(ValueError):
                proc_plan(CLASS_FILE, {key: value for key, value in entry.items() if value is not None})


if __name__ == '__main__':
    unittest.main()


@unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
class ChargeSpendTest(unittest.TestCase):
    def entry(self, **changes):
        return {**effective_heal_entry(event_metric='spell_charges', proc_spell=SCOURGEBANE_STRIKE,
                                       charge_spend={'spell': SCOURGEBANE_STRIKE}), **changes}

    def test_each_attempt_spends_one_charge_of_the_other_pool_before_the_trigger_and_reads_that_pool(self):
        entry = self.entry()
        plan = proc_plan(CLASS_FILE, entry)
        scenario, [expectation] = proc_scenario(CLASS_FILE, entry, 0)
        run.validate(scenario)
        steps = scenario['steps']
        self.assertTrue(any(step['action'] == 'learn' and step['spell'] == SCOURGEBANE_STRIKE for step in steps))
        triggers = [index for index, step in enumerate(steps)
                    if step['action'] == 'cast' and step['spell'] == TEMPLE_GUARDIAN]
        self.assertEqual(len(triggers), plan.per_part)
        for index in triggers:
            self.assertEqual(steps[index]['target'], 'ally')
            before = steps[index - 6:index]
            restore = next(step for step in before if step['action'] == 'restore_charges')
            spend = next(step for step in before if step['action'] == 'cast')
            self.assertEqual((restore['spell'], spend['spell']), (SCOURGEBANE_STRIKE, SCOURGEBANE_STRIKE))
            self.assertNotIn('target', spend)
            self.assertEqual(steps[index + 2]['metric'], 'spell_charges')
            self.assertEqual(steps[index + 2]['spell'], SCOURGEBANE_STRIKE)
        spends = next(step for step in steps if step.get('label') == '804571 proc charge spends')
        self.assertEqual((spends['metric'], spends['spell']), ('spell_cast_count', SCOURGEBANE_STRIKE))
        self.assertEqual(expectation.model['charge_spends'], '804571 proc charge spends')

    def test_the_spends_replace_the_trigger_casts_in_the_refund(self):
        from types import SimpleNamespace
        from compare import refund_offset
        model = {'charge_pool': 'pool', 'charge_spends': 'spends', 'measurements': {'attempts': 'casts'},
                 'part_attempts': 10}
        values = SimpleNamespace(values={'pool': 3.0, 'spends': 9.0, 'casts': 10.0})
        self.assertEqual(refund_offset(model, values), -21.0)
        self.assertEqual(refund_offset({key: value for key, value in model.items() if key != 'charge_spends'},
                                       values), -20.0)

    def test_a_charge_spend_is_another_spell_named_as_the_proc_spell_of_a_charges_event(self):
        for changes in ({'charge_spend': {'spell': TEMPLE_GUARDIAN}, 'proc_spell': TEMPLE_GUARDIAN},
                        {'proc_spell': TEMPLE_GUARDIAN}, {'charge_spend': SCOURGEBANE_STRIKE},
                        {'charge_spend': {'spell': SCOURGEBANE_STRIKE, 'target': 'ally'}},
                        {'event_metric': 'spell_cast_count'}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                proc_scenario(CLASS_FILE, self.entry(**changes), 0)
