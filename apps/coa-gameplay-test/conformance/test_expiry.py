from dataclasses import replace
import json
from pathlib import Path
import shutil
import sys
import tempfile
import unittest

from behaviours import NotModelled, behaviour_entries, behaviour_scenario
from compare import Run, Verdict, evaluate, judge_behaviour
from coverage import BEHAVIOUR, EVIDENCE
from expiry import (APPLY_WITHIN_MS, BEHAVIOUR_EXPIRIES, BEHAVIOUR_EXPIRY, CLOCK_STEP_MS, LOCKOUT_METRIC,
                    SCHOOL_LOCKOUT, TRAVEL_ANCHOR_ERROR_MS, TRAVEL_SHIFT_SHARE,
                    act_margins_of, arm_model, behaviour_expiry, expiry_arm, lands_within_its_cast_step, margins_of,
                    pair_steps, school_lockout_scenario, shift_of, trigger_expiry)
from hits import MAX_ACCELERATED_SCENARIO_MS, TIMEOUT_MARGIN_MS, timed
from profile import DBC_DIR, load_fixture_class_file
from tooltip import Records
from values import dataset

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
import run

CLASS_FILE = load_fixture_class_file(19)
TESTAMENT_OF_STRENGTH = 300514
BLESSING_OF_AGGRAMAR = 300502
FINESSE_RANK_2 = 707851
COURAGE_RANK_1 = 707754
SACRED_OATH = 712346
HOLY_COMBATANT = 500011
RIGHTEOUS_CUSTODIAN = 572808
OATH_FLOW = 705283
DEEP_SECRETS = 705263
SACRED_RESTRAINT = 102208
BECKON = 804914
FROSTBOLT = 116
TITANSTRIKE = 806521
CONDEMN = 804906
DIVINE_FORCE = 806153
EVOCATION = 12051
EXPIRY_ENTRIES = (TESTAMENT_OF_STRENGTH, BLESSING_OF_AGGRAMAR, 705271, FINESSE_RANK_2, COURAGE_RANK_1, 712466,
                  SACRED_OATH, BECKON)


def behaviour(spell: int) -> dict:
    return next(entry for entry in behaviour_entries(CLASS_FILE, [spell]) if entry['kind'] in BEHAVIOUR_EXPIRIES)


def trigger(aura: int) -> dict:
    return next(entry for entry in CLASS_FILE['triggers'] if entry['aura'] == aura)


def built(spell: int):
    found = trigger_expiry(CLASS_FILE, trigger(spell)) if spell == HOLY_COMBATANT \
        else behaviour_expiry(CLASS_FILE, behaviour(spell))
    scenario, expectations = found
    return scenario, expectations[0]


def simulated(scenario: dict, expectation, ends: dict[str, float], gap_ms: float = CLOCK_STEP_MS,
              overshoot_ms: float = 0.0, values: dict[str, float] | None = None, max_step: float | None = 25.0):
    arms = expectation.model['arms']
    by_applied = {arm['applied_label'] or arm['act_label']: arm for arm in arms}
    readings = {arm['before_label']: arm for arm in arms} | {arm['after_label']: arm for arm in arms}
    clock, applied, steps, found = 0.0, {}, [], dict(values or {})
    for index, step in enumerate(scenario['steps']):
        clock += gap_ms if index else 0.0
        elapsed = step['ms'] + overshoot_ms if step['action'] == 'wait' else 0.0
        clock += elapsed
        label = step.get('label', step['action'])
        steps.append({'index': str(index), 'action': step['action'], 'label': label, 'elapsed_ms': str(elapsed)})
        if label in by_applied:
            applied[by_applied[label]['name']] = clock
        if label in readings:
            arm = readings[label]
            start = applied[arm['name']]
            found[label] = 1.0 if clock - start < ends[arm['name']] else 0.0
    for requirement, value in (expectation.model['arms'][0]['requires'] + expectation.model['arms'][-1]['requires']):
        found.setdefault(requirement, value)
    return Run('expiry-run', 'passed', '', found, steps, max_step)


def judged(spell: int, ends: dict[str, float] | None = None, **options) -> Verdict:
    scenario, expectation = built(spell)
    stated = {arm['name']: arm['expected_ms'] for arm in expectation.model['arms']}
    base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'expiry-run', expectation.spell_id,
                   expectation.rank_id, expectation.check)
    return judge_behaviour(base, simulated(scenario, expectation, stated | (ends or {}), **options), expectation)


def stated_ends(spell: int) -> dict[str, float]:
    return {arm['name']: arm['expected_ms'] for arm in built(spell)[1].model['arms']}


class MarginTest(unittest.TestCase):
    def test_margins_leave_room_for_the_step_slack_on_both_sides(self):
        self.assertEqual(margins_of(4200, []), (105, 34))
        self.assertEqual(margins_of(60000, []), (1500, 1500))

    def test_steps_after_the_act_widen_the_before_margin(self):
        tail = [{'action': 'wait', 'ms': 500}, {'action': 'cast'}]
        before, after = margins_of(7000, tail)
        self.assertEqual(before, (3 + 4) * CLOCK_STEP_MS + 1)
        self.assertLess(after + (3 + 7) * CLOCK_STEP_MS, shift_of(7000))

    def test_a_short_end_has_no_judgeable_pair(self):
        with self.assertRaises(NotModelled):
            margins_of(3000, [])

    def test_a_short_end_timed_from_the_act_itself_has_a_pair(self):
        self.assertEqual(act_margins_of(3000), (124, 26))
        before, after = act_margins_of(2600)
        self.assertGreater(before, 2 * CLOCK_STEP_MS)
        self.assertLess(after, shift_of(2600) - 4 * CLOCK_STEP_MS)
        with self.assertRaises(NotModelled):
            act_margins_of(2500)

    def test_an_anchored_pair_clears_the_step_and_the_anchor_error_after_the_end(self):
        before, after = margins_of(2500, [], TRAVEL_SHIFT_SHARE, TRAVEL_ANCHOR_ERROR_MS)
        self.assertEqual((before, after), (126, 74))
        self.assertGreaterEqual(after, CLOCK_STEP_MS + TRAVEL_ANCHOR_ERROR_MS)
        self.assertLess(after + 5 * CLOCK_STEP_MS + TRAVEL_ANCHOR_ERROR_MS, shift_of(2500, TRAVEL_SHIFT_SHARE))

    def test_an_anchored_pair_that_already_clears_the_anchor_error_keeps_its_margins(self):
        self.assertEqual(margins_of(3000, [], TRAVEL_SHIFT_SHARE, TRAVEL_ANCHOR_ERROR_MS), (126, 99))

    def test_an_anchored_pair_without_room_for_the_anchor_error_is_refused(self):
        with self.assertRaises(NotModelled):
            margins_of(1000, [], TRAVEL_SHIFT_SHARE, TRAVEL_ANCHOR_ERROR_MS)

    def test_an_act_anchored_pair_at_ten_percent_fits_a_two_second_end_only_when_asked(self):
        with self.assertRaises(NotModelled):
            act_margins_of(2000)
        self.assertEqual(act_margins_of(2000, TRAVEL_SHIFT_SHARE), (174, 26))
        self.assertEqual(act_margins_of(3000), (124, 26))
        with self.assertRaises(NotModelled):
            act_margins_of(1000, TRAVEL_SHIFT_SHARE)

    def test_pair_reads_before_and_after_the_stated_end(self):
        arm = expiry_arm('1 2', 'with', 5100)
        steps = pair_steps(arm, 'caster', 2)
        self.assertEqual([step['action'] for step in steps], ['wait', 'assert', 'wait', 'assert'])
        self.assertEqual(steps[0]['ms'], 5100 - arm.before_margin_ms)
        self.assertEqual(steps[2]['ms'], arm.before_margin_ms + arm.after_margin_ms)
        self.assertEqual({steps[1]['metric'], steps[3]['metric']}, {'aura'})


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class TemplarExpiryScenarioTest(unittest.TestCase):
    def test_every_duration_entry_gets_a_valid_expiry_scenario(self):
        for spell in (*EXPIRY_ENTRIES, HOLY_COMBATANT):
            with self.subTest(spell=spell):
                scenario, expectation = built(spell)
                run.validate(scenario)
                self.assertEqual(expectation.check, BEHAVIOUR_EXPIRY)
                self.assertEqual(EVIDENCE[expectation.check], BEHAVIOUR)

    def test_a_half_hour_end_fits_only_an_accelerated_scenario(self):
        self.assertEqual(MAX_ACCELERATED_SCENARIO_MS, run.MAX_SIMULATED_TIMEOUT_MS[1])
        scenario, expectation = built(RIGHTEOUS_CUSTODIAN)
        self.assertEqual(stated_ends(RIGHTEOUS_CUSTODIAN), {'cast': 1800000.0})
        self.assertGreater(scenario['timeout_ms'], run.MAX_TIMEOUT_MS[1])
        self.assertIs(run.validate(scenario, run.SIMULATED_CLOCK), scenario)
        with self.assertRaisesRegex(ValueError, 'too large'):
            run.validate(scenario)
        arm = expectation.model['arms'][0]
        self.assertEqual((arm['before_margin_ms'], arm['after_margin_ms'], arm['requires']),
                         (45000, 45000, [['572808 572808 before cast', 0.0]]))

    def test_stated_ends_come_from_the_dbc_and_the_tooltip(self):
        self.assertEqual(stated_ends(TESTAMENT_OF_STRENGTH), {'cast': 60000.0})
        self.assertEqual(stated_ends(FINESSE_RANK_2), {'without': 6000.0, 'with': 4200.0})
        self.assertEqual(stated_ends(COURAGE_RANK_1), {'without': 15000.0, 'with': 13500.0})
        self.assertEqual(stated_ends(BLESSING_OF_AGGRAMAR), {'without': 30000.0, 'with': 30000.0})
        self.assertEqual(stated_ends(SACRED_OATH), {'without': 8000.0, 'with': 7000.0})
        self.assertEqual(stated_ends(HOLY_COMBATANT), {'without': 6000.0, 'with': 7000.0})

    def test_a_three_second_taunt_is_timed_from_its_cast_and_read_on_the_dummy(self):
        scenario, expectation = built(BECKON)
        self.assertEqual(stated_ends(BECKON), {'cast': 3000.0})
        arm = expectation.model['arms'][0]
        self.assertIsNone(arm['applied_label'])
        self.assertEqual((arm['before_margin_ms'], arm['after_margin_ms'], arm['requires']),
                         (124, 26, [[f'{BECKON} {BECKON} before cast', 0.0]]))
        act = next(index for index, step in enumerate(scenario['steps']) if step.get('label') == arm['act_label'])
        tail = scenario['steps'][act + 1:]
        self.assertEqual([step['action'] for step in tail], ['wait', 'assert', 'wait', 'assert'])
        self.assertEqual([tail[0]['ms'], tail[2]['ms']], [3000 - 124, 124 + 26])
        self.assertEqual({tail[1]['actor'], tail[3]['actor']}, {'dummy'})
        self.assertEqual([creature['id'] for creature in scenario['creatures']], ['dummy'])

    def test_only_an_instant_spell_without_travel_lands_its_own_aura_within_its_cast_step(self):
        records = Records(dataset(DBC_DIR))
        self.assertTrue(lands_within_its_cast_step(records, BECKON, BECKON))
        self.assertFalse(lands_within_its_cast_step(records, BECKON, SACRED_RESTRAINT))
        self.assertFalse(lands_within_its_cast_step(records, FROSTBOLT, FROSTBOLT))

    def test_a_control_arm_casts_before_the_passive_is_learned_and_ends_at_the_unmodified_duration(self):
        scenario, expectation = built(OATH_FLOW)
        self.assertEqual(stated_ends(OATH_FLOW), {'without': 15000.0, 'with': 18000.0})
        steps = run.validate(scenario)['steps']
        labels = [step.get('label') for step in steps]
        without, with_arm = expectation.model['arms']
        learned = next(index for index, step in enumerate(steps)
                       if step['action'] == 'learn' and step['spell'] == OATH_FLOW)
        reset = next(index for index, step in enumerate(steps) if step['action'] == 'reset_cooldown')
        self.assertLess(labels.index(without['after_label']), reset)
        self.assertLess(reset, learned)
        self.assertLess(learned, labels.index(with_arm['act_label']))
        self.assertEqual(without['requires'], with_arm['requires'])

    def test_a_control_arm_clears_the_auras_it_names_before_the_second_cast(self):
        entry = next(entry for entry in behaviour_entries(CLASS_FILE, [DEEP_SECRETS])
                     if entry.get('label_suffix') == 'testament')
        scenario, (expectation,) = behaviour_expiry(CLASS_FILE, entry)
        steps = scenario['steps']
        cleared = next(index for index, step in enumerate(steps)
                       if step['action'] == 'set_aura' and step['spell'] == SACRED_RESTRAINT)
        labels = [step.get('label') for step in steps]
        without, with_arm = expectation.model['arms']
        self.assertEqual(steps[cleared]['stacks'], 0)
        self.assertLess(labels.index(without['after_label']), cleared)
        self.assertLess(cleared, labels.index(with_arm['act_label']))
        self.assertEqual(expectation.label, f'{DEEP_SECRETS} {BEHAVIOUR_EXPIRY} testament')

    def test_seeded_passive_that_leaves_the_duration_unchanged_alerts(self):
        self.assertEqual(judged(OATH_FLOW).status, 'ok')
        self.assertEqual(judged(OATH_FLOW, {'with': 15000.0}).status, 'alert')
        self.assertEqual(judged(DEEP_SECRETS).status, 'ok')
        self.assertEqual(judged(DEEP_SECRETS, {'with': 20000.0}).status, 'alert')
        self.assertEqual(judged(DEEP_SECRETS, {'without': 30000.0}).status, 'alert')

    def test_an_extra_cast_arm_learns_the_spell_before_both_casts_and_casts_it_inside_the_with_arm(self):
        scenario, expectation = built(TITANSTRIKE)
        self.assertEqual(stated_ends(TITANSTRIKE), {'without': 15000.0, 'with': 18000.0})
        steps = run.validate(scenario)['steps']
        labels = [step.get('label') for step in steps]
        without, with_arm = expectation.model['arms']
        learned = next(index for index, step in enumerate(steps)
                       if step['action'] == 'learn' and step['spell'] == TITANSTRIKE)
        extra = next(index for index, step in enumerate(steps)
                     if step['action'] == 'cast' and step['spell'] == TITANSTRIKE)
        self.assertLess(learned, labels.index(without['act_label']))
        self.assertEqual(steps[labels.index(without['act_label'])]['spell'], CONDEMN)
        self.assertLess(labels.index(with_arm['applied_label']), extra)
        self.assertLess(extra, labels.index(with_arm['before_label']))
        self.assertEqual([step['spell'] for step in steps if step['action'] == 'cast'], [CONDEMN, CONDEMN, TITANSTRIKE])

    def test_seeded_extra_cast_that_leaves_the_duration_unchanged_alerts(self):
        self.assertEqual(judged(TITANSTRIKE).status, 'ok')
        self.assertEqual(judged(TITANSTRIKE, {'with': 15000.0}).status, 'alert')

    def test_seeded_extra_cast_that_refreshes_the_aura_to_its_maximum_alerts(self):
        extra = behaviour(TITANSTRIKE)['control']['extra_cast']
        self.assertNotEqual(extra['after_ms'], 3000)
        self.assertEqual(judged(TITANSTRIKE, {'with': extra['after_ms'] + 15000.0}).status, 'alert')
        learns = [step for step in built(TITANSTRIKE)[0]['steps']
                  if step['action'] == 'learn' and step['spell'] == TITANSTRIKE]
        self.assertEqual(len(learns), 1)

    def test_an_extra_cast_names_its_spell_target_and_delay(self):
        entry = behaviour(TITANSTRIKE)
        broken = {**entry, 'control': {**entry['control'], 'extra_cast': {'spell': TITANSTRIKE}}}
        with self.assertRaises(ValueError):
            behaviour_expiry(CLASS_FILE, broken)

    def test_a_control_arm_needs_a_separate_cast_spell(self):
        entry = {key: value for key, value in behaviour(OATH_FLOW).items() if key not in ('cast_spell', 'cast_target')}
        with self.assertRaises(ValueError):
            behaviour_expiry(CLASS_FILE, entry)

    def test_the_refresh_arm_times_its_end_from_the_breaker_cast(self):
        scenario, expectation = built(BLESSING_OF_AGGRAMAR)
        arm = expectation.model['arms'][1]
        act = next(step for step in scenario['steps'] if step.get('label') == arm['act_label'])
        self.assertEqual(act['spell'], behaviour(BLESSING_OF_AGGRAMAR)['breaker_spell'])
        self.assertIsNone(arm['applied_label'])

    def test_the_ratio_arms_are_one_landed_cast_each_past_the_diminishing_returns_window(self):
        scenario, _ = built(FINESSE_RANK_2)
        casts = [index for index, step in enumerate(scenario['steps']) if step['action'] == 'cast']
        self.assertEqual(len(casts), 2)
        between = scenario['steps'][casts[0]:casts[1]]
        self.assertGreaterEqual(sum(step.get('ms', 0) for step in between if step['action'] == 'wait'),
                                6000 + 15000)

    def test_a_conformant_server_is_ok_with_the_widest_step_slack_and_without_it(self):
        for spell in (*EXPIRY_ENTRIES, HOLY_COMBATANT):
            for gap in (0.0, CLOCK_STEP_MS):
                with self.subTest(spell=spell, gap=gap):
                    self.assertEqual(judged(spell, gap_ms=gap).status, 'ok')

    def test_a_server_off_by_the_shift_alerts(self):
        for spell in (*EXPIRY_ENTRIES, HOLY_COMBATANT):
            for sign in (1, -1):
                with self.subTest(spell=spell, sign=sign):
                    ends = {name: end + sign * shift_of(end) for name, end in stated_ends(spell).items()}
                    self.assertEqual(judged(spell, ends).status, 'alert')

    def test_seeded_wrong_ratio_alerts(self):
        self.assertEqual(judged(FINESSE_RANK_2, {'with': 0.75 * 6000}).status, 'alert')
        self.assertEqual(judged(COURAGE_RANK_1, {'with': 15000.0}).status, 'alert')

    def test_seeded_missing_delta_or_refresh_alerts(self):
        self.assertEqual(judged(SACRED_OATH, {'with': 8000.0}).status, 'alert')
        self.assertEqual(judged(HOLY_COMBATANT, {'with': 6000.0}).status, 'alert')
        self.assertEqual(judged(BLESSING_OF_AGGRAMAR, {'with': 26000.0}).status, 'alert')
        self.assertEqual(judged(BLESSING_OF_AGGRAMAR, {'without': 34000.0}).status, 'alert')

    def test_an_ok_verdict_states_the_end_interval_it_excludes(self):
        verdict = judged(FINESSE_RANK_2)
        low, high = verdict.detail['expiry'][1]['end_ms']
        self.assertGreater(low, 4200 - shift_of(4200))
        self.assertLess(high, 4200 + shift_of(4200))
        self.assertIn('is excluded', verdict.explanation)

    def test_late_readings_are_unmeasured_not_ok(self):
        self.assertEqual(judged(FINESSE_RANK_2, gap_ms=CLOCK_STEP_MS, overshoot_ms=150.0).status, 'unmeasured')

    def test_missing_step_timing_is_unmeasured(self):
        self.assertEqual(judged(TESTAMENT_OF_STRENGTH, max_step=None).status, 'unmeasured')

    def test_a_failed_precondition_is_unmeasured(self):
        scenario, expectation = built(SACRED_OATH)
        crit = expectation.model['arms'][1]['requires'][0][0]
        values = {crit: 1.0}
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'expiry-run', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        found = simulated(scenario, expectation, stated_ends(SACRED_OATH), values=values)
        self.assertEqual(judge_behaviour(base, found, expectation).status, 'unmeasured')

    def test_a_missing_reading_alerts(self):
        scenario, expectation = built(TESTAMENT_OF_STRENGTH)
        found = simulated(scenario, expectation, stated_ends(TESTAMENT_OF_STRENGTH))
        values = {label: value for label, value in found.values.items() if 'after_expiry' not in label}
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'expiry-run', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        missing = Run(found.key, found.status, found.message, values, found.steps, found.max_step_ms)
        self.assertEqual(judge_behaviour(base, missing, expectation).status, 'alert')


def lockout_entry() -> dict:
    entry = next((entry for entry in CLASS_FILE['behaviours']
                  if entry['spell'] == DIVINE_FORCE and entry['kind'] == SCHOOL_LOCKOUT), None)
    if entry is None:
        raise unittest.SkipTest("the other side's Divine Force school lockout entry is not in this branch's class file")
    return entry


def lockout_judged(ends: dict[str, float] | None = None, **options) -> Verdict:
    scenario, expectations = school_lockout_scenario(CLASS_FILE, lockout_entry())
    expectation = expectations[0]
    stated = {arm['name']: arm['expected_ms'] for arm in expectation.model['arms']}
    base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'expiry-run', expectation.spell_id,
                   expectation.rank_id, expectation.check)
    return judge_behaviour(base, simulated(scenario, expectation, stated | (ends or {}), **options), expectation)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SchoolLockoutTest(unittest.TestCase):
    def test_the_lockout_is_read_on_a_channelling_dummy_and_timed_from_the_interrupting_cast(self):
        scenario, expectations = school_lockout_scenario(CLASS_FILE, lockout_entry())
        run.validate(scenario)
        expectation = expectations[0]
        self.assertEqual((expectation.label, expectation.check, expectation.model['observe_metric']),
                         (f'{DIVINE_FORCE} {BEHAVIOUR_EXPIRY} lockout', BEHAVIOUR_EXPIRY, LOCKOUT_METRIC))
        arm = expectation.model['arms'][0]
        self.assertEqual((arm['expected_ms'], arm['applied_label'], arm['before_margin_ms'], arm['after_margin_ms']),
                         (3000.0, None, 124, 26))
        self.assertEqual([label.split()[-3:] for label, _ in arm['requires']],
                         [['lockout', 'before', 'cast'], ['channel', 'before', 'cast']])
        steps = scenario['steps']
        channel = next(index for index, step in enumerate(steps) if step.get('spell') == EVOCATION)
        act = next(index for index, step in enumerate(steps) if step.get('label') == arm['act_label'])
        self.assertLess(channel, act)
        self.assertEqual((steps[channel]['actor'], steps[act]['spell'], steps[act]['target']),
                         ('dummy', 807805, 'dummy'))
        reads = [step for step in steps[act + 1:] if step['action'] == 'assert']
        self.assertEqual({(step['actor'], step['metric'], step['school_mask']) for step in reads},
                         {('dummy', LOCKOUT_METRIC, 64)})
        self.assertEqual([step['ms'] for step in steps[act + 1:] if step['action'] == 'wait'], [2876, 150])

    def test_a_conformant_lockout_is_ok(self):
        for gap in (0.0, CLOCK_STEP_MS):
            with self.subTest(gap=gap):
                self.assertEqual(lockout_judged(gap_ms=gap).status, 'ok')

    def test_seeded_lockout_held_by_the_stun_or_shortened_alerts(self):
        self.assertEqual(lockout_judged({'cast': 6000.0}).status, 'alert')
        self.assertEqual(lockout_judged({'cast': 3000.0 - shift_of(3000.0)}).status, 'alert')
        self.assertEqual(lockout_judged({'cast': 0.0}).status, 'alert')

    def test_a_dummy_that_was_not_channelling_is_unmeasured(self):
        scenario, expectations = school_lockout_scenario(CLASS_FILE, lockout_entry())
        expectation = expectations[0]
        channel = expectation.model['arms'][0]['requires'][1][0]
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'expiry-run', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        found = simulated(scenario, expectation, {'cast': 3000.0}, values={channel: 0.0})
        self.assertEqual(judge_behaviour(base, found, expectation).status, 'unmeasured')

    def test_a_spell_an_interrupt_cannot_stop_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'not a channel an interrupt stops'):
            school_lockout_scenario(CLASS_FILE, {**lockout_entry(), 'channel_spell': FROSTBOLT})


SPELLBURN, CONSTANT_BURNING = 800808, 707126


def modified_lockout_entry(**changes) -> dict:
    return {'spell': CONSTANT_BURNING, 'name': "Constant Burning (Spellburn's school lockout lasts 6 s)",
            'kind': SCHOOL_LOCKOUT, 'variant': 'lockout', 'label_suffix': 'lockout',
            'quote': 'and increases its duration by $/1000;s2 sec.', 'interrupt_spell': SPELLBURN,
            'cast_spell': SPELLBURN, 'channel_spell': EVOCATION, 'duration_mod_effect': 1, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ModifiedLockoutTest(unittest.TestCase):
    def test_the_flat_duration_modifier_is_added_to_the_stated_end(self):
        scenario, (expectation,) = school_lockout_scenario(CLASS_FILE, modified_lockout_entry())
        run.validate(scenario)
        self.assertEqual(expectation.model['arms'][0]['expected_ms'], 6000.0)
        self.assertIn('plus the +1000 ms of effect 1 of 707126', scenario['contract'])
        self.assertIn({'action': 'learn', 'actor': 'caster', 'spell': CONSTANT_BURNING}, scenario['steps'])

    def test_an_effect_that_is_not_a_duration_modifier_of_the_interrupt_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'not a flat duration modifier'):
            school_lockout_scenario(CLASS_FILE, modified_lockout_entry(duration_mod_effect=0))
        with self.assertRaisesRegex(ValueError, 'not an effect index'):
            school_lockout_scenario(CLASS_FILE, modified_lockout_entry(duration_mod_effect=3))


THROATPUNCH = 500617


def throatpunch_entry() -> dict:
    return {'spell': THROATPUNCH, 'name': 'Throatpunch (2 sec school lockout)', 'kind': SCHOOL_LOCKOUT,
            'variant': 'lockout', 'label_suffix': 'lockout',
            'quote': "interrupting the enemy's spellcast, preventing any spell from that school of magic from being "
                     "cast for $d.", 'interrupt_spell': THROATPUNCH, 'cast_spell': THROATPUNCH,
            'channel_spell': EVOCATION, 'ten_percent_shift': True}


def throatpunch_judged(ends: dict[str, float] | None = None, **options) -> Verdict:
    scenario, expectations = school_lockout_scenario(CLASS_FILE, throatpunch_entry())
    expectation = expectations[0]
    stated = {arm['name']: arm['expected_ms'] for arm in expectation.model['arms']}
    base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'expiry-run', expectation.spell_id,
                   expectation.rank_id, expectation.check)
    return judge_behaviour(base, simulated(scenario, expectation, stated | (ends or {}), **options), expectation)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class TwoSecondLockoutTest(unittest.TestCase):
    def test_a_two_second_end_is_judged_at_ten_percent_where_five_percent_has_no_pair(self):
        scenario, (expectation,) = school_lockout_scenario(CLASS_FILE, throatpunch_entry())
        run.validate(scenario)
        arm = expectation.model['arms'][0]
        self.assertEqual((arm['expected_ms'], arm['before_margin_ms'], arm['after_margin_ms'], arm['shift_ms']),
                         (2000.0, 174, 26, 200.0))
        self.assertIn('judged at 10%: an end 200 ms off fails and one 5% off is not excluded', scenario['contract'])
        self.assertEqual([step['ms'] for step in scenario['steps'][-4:] if step['action'] == 'wait'], [1826, 200])

    def test_without_the_opt_in_a_two_second_end_stays_unmodelled(self):
        entry = {key: value for key, value in throatpunch_entry().items() if key != 'ten_percent_shift'}
        with self.assertRaises(NotModelled):
            school_lockout_scenario(CLASS_FILE, entry)
        for refused in ('yes', 1, None):
            with self.assertRaises(ValueError):
                school_lockout_scenario(CLASS_FILE, {**throatpunch_entry(), 'ten_percent_shift': refused})

    def test_the_opt_in_changes_nothing_for_an_end_that_five_percent_brackets(self):
        plain = school_lockout_scenario(CLASS_FILE, lockout_entry())
        opted = school_lockout_scenario(CLASS_FILE, {**lockout_entry(), 'ten_percent_shift': True})
        self.assertEqual(plain, opted)

    def test_a_three_second_end_keeps_its_five_percent_pair_and_contract(self):
        scenario, (expectation,) = school_lockout_scenario(CLASS_FILE, lockout_entry())
        self.assertEqual(expectation.model['arms'][0]['shift_ms'], shift_of(3000))
        self.assertNotIn('judged at', scenario['contract'])

    def test_a_conformant_lockout_is_ok(self):
        for gap in (0.0, CLOCK_STEP_MS):
            with self.subTest(gap=gap):
                self.assertEqual(throatpunch_judged(gap_ms=gap).status, 'ok')

    def test_ends_ten_percent_off_alert(self):
        for end in (1800.0, 2200.0, 0.0):
            with self.subTest(end=end):
                self.assertEqual(throatpunch_judged({'cast': end}).status, 'alert')

    def test_a_server_five_percent_off_is_not_excluded(self):
        for end in (1900.0, 2100.0):
            with self.subTest(end=end):
                self.assertEqual(throatpunch_judged({'cast': end}).status, 'ok')

    def test_a_one_second_end_stays_unmodelled_with_the_opt_in(self):
        entry = {**throatpunch_entry(), 'interrupt_spell': CUTTHROAT_STUN}
        with self.assertRaises(NotModelled):
            school_lockout_scenario(CLASS_FILE, entry)


STUN_IMMUNITY = 57290


def immune_lockout_entry() -> dict:
    return {**lockout_entry(), 'target_auras': [[STUN_IMMUNITY, 1]]}


def immune_lockout_judged(ends: dict[str, float] | None = None, values: dict[str, float] | None = None) -> Verdict:
    scenario, expectations = school_lockout_scenario(CLASS_FILE, immune_lockout_entry())
    expectation = expectations[0]
    stated = {arm['name']: arm['expected_ms'] for arm in expectation.model['arms']}
    base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'expiry-run', expectation.spell_id,
                   expectation.rank_id, expectation.check)
    return judge_behaviour(base, simulated(scenario, expectation, stated | (ends or {}), values=values), expectation)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SchoolLockoutTargetAurasTest(unittest.TestCase):
    def test_target_auras_are_set_on_the_dummy_before_its_channel_and_read_after_the_pair(self):
        scenario, expectations = school_lockout_scenario(CLASS_FILE, immune_lockout_entry())
        run.validate(scenario)
        arm = expectations[0].model['arms'][0]
        steps = scenario['steps']
        fixture = next(index for index, step in enumerate(steps) if step.get('spell') == STUN_IMMUNITY)
        channel = next(index for index, step in enumerate(steps) if step.get('spell') == EVOCATION)
        after = next(index for index, step in enumerate(steps) if step.get('label') == arm['after_label'])
        self.assertLess(fixture, channel)
        self.assertEqual((steps[fixture]['action'], steps[fixture]['target'], steps[fixture]['stacks']),
                         ('set_aura', 'dummy', 1))
        self.assertEqual([(step['actor'], step['metric']) for step in steps[after + 1:]],
                         [('dummy', 'stunned'), ('dummy', 'casting')])
        self.assertEqual([[label.split()[-3:], value] for label, value in arm['requires'][2:]],
                         [[['stun', 'after', 'cast'], 0.0], [['channel', 'after', 'cast'], 0.0]])
        self.assertEqual((arm['before_margin_ms'], arm['after_margin_ms']), (124, 26))

    def test_without_target_auras_the_scenario_is_unchanged(self):
        plain, plain_expectations = school_lockout_scenario(CLASS_FILE, lockout_entry())
        empty, empty_expectations = school_lockout_scenario(CLASS_FILE, {**lockout_entry(), 'target_auras': []})
        self.assertEqual(json.dumps(plain, sort_keys=True), json.dumps(empty, sort_keys=True))
        self.assertEqual(plain_expectations[0].model, empty_expectations[0].model)
        self.assertNotIn('fixtures', plain_expectations[0].model)
        self.assertNotIn('fixture: aura', lockout_judged().explanation)

    def test_the_verdict_names_its_target_aura_fixture(self):
        verdict = immune_lockout_judged()
        self.assertEqual(verdict.status, 'ok')
        self.assertTrue(verdict.explanation.endswith(
            "; fixture: aura 57290 (1 stack) set by harness set_aura on the dummy (a precondition, not the claim's "
            'subject)'))

    def test_mutant_a_model_without_its_fixtures_does_not_name_them(self):
        scenario, expectations = school_lockout_scenario(CLASS_FILE, immune_lockout_entry())
        expectation = expectations[0]
        stripped = replace(expectation, model={key: value for key, value in expectation.model.items()
                                               if key != 'fixtures'})
        stated = {arm['name']: arm['expected_ms'] for arm in expectation.model['arms']}
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'expiry-run', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        found = simulated(scenario, expectation, stated)
        named, mutant = judge_behaviour(base, found, expectation), judge_behaviour(base, found, stripped)
        self.assertNotIn('fixture: aura', mutant.explanation)
        self.assertEqual((mutant.status, mutant.measured, mutant.low, mutant.high),
                         (named.status, named.measured, named.low, named.high))

    def test_a_conformant_lockout_on_an_unstunned_dummy_is_ok(self):
        self.assertEqual(immune_lockout_judged().status, 'ok')

    def test_seeded_landed_stun_or_shortened_lockout_does_not_pass(self):
        scenario, expectations = school_lockout_scenario(CLASS_FILE, immune_lockout_entry())
        stun, channel = (label for label, _ in expectations[0].model['arms'][0]['requires'][2:])
        self.assertEqual(immune_lockout_judged({'cast': 0.0}, {stun: 1.0}).status, 'unmeasured')
        self.assertEqual(immune_lockout_judged({'cast': 0.0}).status, 'alert')
        self.assertEqual(immune_lockout_judged(values={stun: 1.0}).status, 'unmeasured')
        self.assertEqual(immune_lockout_judged(values={channel: 1.0}).status, 'unmeasured')
        self.assertEqual(immune_lockout_judged({'cast': 3000.0 - shift_of(3000.0)}).status, 'alert')
        self.assertEqual(immune_lockout_judged({'cast': 3000.0 + shift_of(3000.0)}).status, 'alert')


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class GenerateExpiryTest(unittest.TestCase):
    def setUp(self):
        self.out = Path(tempfile.mkdtemp(prefix='conformance-expiry-'))

    def tearDown(self):
        shutil.rmtree(self.out)

    def test_generate_adds_one_expiry_scenario_beside_the_readback(self):
        from test_compare import fixture_generate
        manifest = json.loads(fixture_generate(19, self.out, behaviours=[FINESSE_RANK_2],
                                       triggers=[HOLY_COMBATANT]).read_text(encoding='utf-8'))
        kinds = sorted(entry['kind'] for entry in manifest['scenarios'])
        self.assertEqual(kinds.count('expiry'), 2)
        self.assertIn('behaviour', kinds)
        self.assertIn('trigger', kinds)
        labels = {data['label'] for entry in manifest['scenarios'] if entry['kind'] == 'expiry'
                  for data in entry['expectations']}
        self.assertEqual(labels, {f'{FINESSE_RANK_2} {BEHAVIOUR_EXPIRY}', f'{HOLY_COMBATANT} {BEHAVIOUR_EXPIRY}'})

    def test_compare_judges_the_expiry_expectation(self):
        from test_compare import fixture_generate
        manifest_path = fixture_generate(19, self.out, behaviours=[TESTAMENT_OF_STRENGTH])
        manifest = json.loads(manifest_path.read_text(encoding='utf-8'))
        entry = next(entry for entry in manifest['scenarios'] if entry['kind'] == 'expiry')
        scenario = json.loads((self.out / entry['file']).read_text(encoding='utf-8'))
        _, expectation = built(TESTAMENT_OF_STRENGTH)
        found = simulated(scenario, expectation, stated_ends(TESTAMENT_OF_STRENGTH))
        results = self.out / 'results' / 'gameplay' / 'exploratory' / entry['key']
        results.mkdir(parents=True)
        (results / 'summary.json').write_text(json.dumps({'scenario_sha256': entry['sha256'],
                                                          'binary_sha256': 'f' * 64}), encoding='utf-8')
        (results / 'result.json').write_text(json.dumps(
            {'status': 'passed', 'message': 'All assertions passed', 'max_step_ms': '25',
             'server_version': 'AzerothCore rev. 0123456789ab 2026-11-11 03:00:00 +0100 (test branch)',
             'steps': [{**step, 'actual': str(found.values[step['label']])}
                       if step['label'] in found.values else step for step in found.steps]}), encoding='utf-8')
        verdicts = [verdict for verdict in evaluate(manifest_path, self.out / 'results').verdicts
                    if verdict.check == BEHAVIOUR_EXPIRY]
        self.assertEqual([verdict.status for verdict in verdicts], ['ok'])


CHAINS_OF_DARKNESS = 680521
CHAINS_TAUNT = 680522
TOXIC_DART = 807330
BARBED_TOXIN = 807821


def travelling_entry(**extra) -> dict:
    return {'spell': CHAINS_OF_DARKNESS, 'name': 'Chains of Darkness (taunt duration)', 'kind': 'cast_applies_aura',
            'label_suffix': 'taunt', 'quote': 'and taunting them for $680522d.', 'expected_ms': 3000,
            'applied_aura': CHAINS_TAUNT, 'target': 'dummy', **extra}


def travelling_run(scenario: dict, expectation, flight_ms: float, end_ms: float) -> Run:
    arm = expectation.model['arms'][0]
    clock, landing, steps, found = 0.0, None, [], {}
    for index, step in enumerate(scenario['steps']):
        clock += CLOCK_STEP_MS if index else 0.0
        label = step.get('label', step['action'])
        elapsed = float(step['ms']) if step['action'] == 'wait' else 0.0
        if label == arm['act_label']:
            landing = clock + flight_ms
        if label == arm['applied_label']:
            elapsed = max(0.0, landing - clock)
        clock += elapsed
        steps.append({'index': str(index), 'action': step['action'], 'label': label, 'elapsed_ms': str(elapsed)})
        if label in (arm['before_label'], arm['after_label']):
            found[label] = 1.0 if landing <= clock < landing + end_ms else 0.0
    for requirement, value in arm['requires']:
        found.setdefault(requirement, value)
    return Run('travel-run', 'passed', '', found, steps, float(CLOCK_STEP_MS))


def travelling_verdict(expectation, run: Run) -> Verdict:
    base = Verdict(expectation.label, 'alert', None, None, None, None, '', run.key, expectation.spell_id,
                   expectation.rank_id, expectation.check)
    return judge_behaviour(base, run, expectation)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class TravellingAuraExpiryTest(unittest.TestCase):
    def built(self, **extra):
        scenario, expectations = behaviour_expiry(CLASS_FILE, travelling_entry(read_after_ms=150, **extra))
        return scenario, expectations[0]

    def test_without_read_after_ms_the_travelling_end_stays_unmodelled(self):
        scenario, expectations = behaviour_expiry(CLASS_FILE, travelling_entry())
        self.assertIsNone(scenario)
        self.assertEqual(expectations[0].check, 'unmodelled')

    def test_the_arm_polls_the_landing_and_states_its_anchor_error_and_ten_percent_shift(self):
        scenario, expectation = self.built()
        run.validate(scenario)
        arm = expectation.model['arms'][0]
        self.assertEqual((arm['shift_ms'], arm['anchor_error_ms']), (300.0, CLOCK_STEP_MS))
        self.assertEqual((arm['before_margin_ms'], arm['after_margin_ms']), (126, 99))
        labels = [step.get('label') for step in scenario['steps']]
        poll = scenario['steps'][labels.index(arm['applied_label'])]
        self.assertEqual(labels.index(arm['applied_label']), labels.index(arm['act_label']) + 1)
        self.assertEqual((poll['actor'], poll['spell'], poll['min']), ('dummy', CHAINS_TAUNT, 1))

    def test_the_stated_end_after_any_flight_is_ok_and_its_interval_excludes_ten_percent_off(self):
        scenario, expectation = self.built()
        for flight in (0.0, 30.0, 80.0, 400.0):
            verdict = travelling_verdict(expectation, travelling_run(scenario, expectation, flight, 3000.0))
            self.assertEqual(verdict.status, 'ok', (flight, verdict.explanation))

    def test_ends_ten_percent_off_alert(self):
        scenario, expectation = self.built()
        for end in (2700.0, 3300.0):
            for flight in (0.0, 80.0):
                verdict = travelling_verdict(expectation, travelling_run(scenario, expectation, flight, end))
                self.assertEqual(verdict.status, 'alert', (end, flight, verdict.explanation))

    def test_the_anchor_error_widens_the_bracket_until_it_reads_unmeasured(self):
        scenario, expectation = self.built()
        expectation.model['arms'][0]['anchor_error_ms'] = 200
        verdict = travelling_verdict(expectation, travelling_run(scenario, expectation, 80.0, 3000.0))
        self.assertEqual(verdict.status, 'unmeasured', verdict.explanation)

    def test_an_arm_without_the_anchor_error_keeps_its_model_keys(self):
        arm = expiry_arm('1 2', 'with', 60000)
        self.assertNotIn('anchor_error_ms', arm_model(arm))
        self.assertEqual(arm_model(arm)['shift_ms'], shift_of(60000))



def toxic_dart_entry(**changes) -> dict:
    return {'spell': TOXIC_DART, 'name': 'Toxic Dart (the silence lasts 2.5 s)', 'kind': 'cast_applies_aura',
            'variant': 'silence', 'label_suffix': 'silence', 'quote': 'and silencing them for $807821d.',
            'expected_ms': 2500, 'applied_aura': BARBED_TOXIN, 'target': 'dummy', 'cast_spell': TOXIC_DART,
            'cast_target': 'dummy', 'caster_auras': [801345, 823764], 'dummy_distance': 10, 'read_after_ms': 400,
            **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class TwoAndAHalfSecondTravellingEndTest(unittest.TestCase):
    def built(self):
        scenario, (expectation,) = behaviour_expiry(CLASS_FILE, toxic_dart_entry())
        return scenario, expectation

    def test_the_after_read_clears_one_step_and_the_anchor_error(self):
        scenario, expectation = self.built()
        run.validate(scenario)
        arm = expectation.model['arms'][0]
        self.assertEqual((arm['before_margin_ms'], arm['after_margin_ms'], arm['anchor_error_ms'], arm['shift_ms']),
                         (126, 74, TRAVEL_ANCHOR_ERROR_MS, 250.0))
        self.assertGreaterEqual(arm['after_margin_ms'], CLOCK_STEP_MS + arm['anchor_error_ms'])

    def test_the_stated_end_after_any_flight_is_ok(self):
        scenario, expectation = self.built()
        for flight in (0.0, 30.0, 80.0, 400.0):
            verdict = travelling_verdict(expectation, travelling_run(scenario, expectation, flight, 2500.0))
            self.assertEqual(verdict.status, 'ok', (flight, verdict.explanation))

    def test_ends_ten_percent_off_alert(self):
        scenario, expectation = self.built()
        for end in (2250.0, 2750.0):
            for flight in (0.0, 80.0):
                verdict = travelling_verdict(expectation, travelling_run(scenario, expectation, flight, end))
                self.assertEqual(verdict.status, 'alert', (end, flight, verdict.explanation))

    def test_mutant_the_old_forty_nine_ms_after_read_is_unmeasured_by_one_millisecond(self):
        scenario, expectation = self.built()
        arm = expectation.model['arms'][0]
        old = json.loads(json.dumps(scenario))
        wait = next(step for step in old['steps'] if step.get('label') == f'{arm["after_label"]} wait')
        wait['ms'] = arm['before_margin_ms'] + 49
        verdict = travelling_verdict(expectation, travelling_run(old, expectation, 80.0, 2500.0))
        self.assertEqual(verdict.status, 'unmeasured', verdict.explanation)
        self.assertEqual(verdict.detail['expiry'][0]['after_ms'][0], 2500.0 + 49 - TRAVEL_ANCHOR_ERROR_MS)


def bolt_entry(**extra) -> dict:
    return {'spell': 807284, 'name': 'Heartseeking Bolt (healing debuff duration)', 'kind': 'cast_applies_aura',
            'label_suffix': 'debuff_duration', 'quote': 'for $807316d.', 'expected_ms': 10000,
            'applied_aura': 807316, 'target': 'dummy', 'cast_spell': 807284, 'cast_target': 'dummy', **extra}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CastTimeAuraExpiryTest(unittest.TestCase):
    def applied_poll(self, entry: dict) -> tuple[dict, dict, object]:
        scenario, expectations = behaviour_expiry(CLASS_FILE, entry)
        arm = expectations[0].model['arms'][0]
        labels = [step.get('label') for step in scenario['steps']]
        return scenario, scenario['steps'][labels.index(arm['applied_label'])], expectations[0]

    def test_the_applied_poll_waits_out_the_cast_time_with_read_after_ms(self):
        scenario, poll, _ = self.applied_poll(bolt_entry(read_after_ms=3200))
        run.validate(scenario)
        self.assertEqual(poll['within_ms'], APPLY_WITHIN_MS + 3000)

    def test_an_instant_travelling_aura_keeps_the_plain_applied_window(self):
        _, poll, _ = self.applied_poll(travelling_entry(read_after_ms=150))
        self.assertEqual(poll['within_ms'], APPLY_WITHIN_MS)

    def test_a_debuff_landing_at_the_cast_end_is_judged_and_ten_percent_off_alerts(self):
        scenario, _, expectation = self.applied_poll(bolt_entry(read_after_ms=3200))
        for flight in (2950.0, 3000.0, 3350.0):
            verdict = travelling_verdict(expectation, travelling_run(scenario, expectation, flight, 10000.0))
            self.assertEqual(verdict.status, 'ok', (flight, verdict.explanation))
        for end in (9000.0, 11000.0):
            verdict = travelling_verdict(expectation, travelling_run(scenario, expectation, 2950.0, end))
            self.assertEqual(verdict.status, 'alert', (end, verdict.explanation))


SNATCH = 803115
SNATCH_DISARM = 803123
CUTTHROAT = 800359
CUTTHROAT_STUN = 805958


def triggered_entry(spell: int, aura: int, expected_ms: int, quote: str) -> dict:
    return {'spell': spell, 'name': f'{spell} triggered aura', 'kind': 'cast_applies_aura', 'label_suffix': 'triggered',
            'quote': quote, 'expected_ms': expected_ms, 'applied_aura': aura, 'target': 'dummy',
            'cast_spell': spell, 'cast_target': 'dummy'}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class TriggeredAuraExpiryTest(unittest.TestCase):
    def test_an_aura_an_instant_cast_triggers_without_travel_lands_within_its_cast_step(self):
        records = Records(dataset(DBC_DIR))
        self.assertTrue(lands_within_its_cast_step(records, SNATCH, SNATCH_DISARM))
        self.assertTrue(lands_within_its_cast_step(records, CUTTHROAT, CUTTHROAT_STUN))
        self.assertFalse(lands_within_its_cast_step(records, SNATCH, CUTTHROAT_STUN))
        self.assertFalse(lands_within_its_cast_step(records, BECKON, SACRED_RESTRAINT))

    def test_a_triggered_four_second_disarm_is_timed_from_the_act(self):
        scenario, (expectation,) = behaviour_expiry(
            CLASS_FILE, triggered_entry(SNATCH, SNATCH_DISARM, 4000,
                                        "Snatch an enemy's melee weapons, disarming them for $d."))
        self.assertIsNotNone(scenario)
        run.validate(scenario)
        arm = expectation.model['arms'][0]
        self.assertIsNone(arm['applied_label'])
        self.assertEqual((arm['before_margin_ms'], arm['after_margin_ms']), act_margins_of(4000))
        stated = {'cast': 4000.0}
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'expiry-run', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        self.assertEqual(judge_behaviour(base, simulated(scenario, expectation, stated), expectation).status, 'ok')
        for shifted in (4000.0 - shift_of(4000), 4000.0 + shift_of(4000)):
            with self.subTest(shifted=shifted):
                verdict = judge_behaviour(base, simulated(scenario, expectation, {'cast': shifted}), expectation)
                self.assertEqual(verdict.status, 'alert')

    def test_a_one_second_triggered_stun_stays_unmodelled(self):
        scenario, (expectation,) = behaviour_expiry(
            CLASS_FILE, triggered_entry(CUTTHROAT, CUTTHROAT_STUN, 1000, 'and stuns the target for $805958d.'))
        self.assertIsNone(scenario)
        self.assertEqual(expectation.check, 'unmodelled')


SNATCH_ARMED_ENTRY = 38
SNATCH_QUOTE = "Snatch an enemy's melee weapons, disarming them for $d."


def snatch_entry(**changes) -> dict:
    return {**triggered_entry(SNATCH, SNATCH_DISARM, 4000, SNATCH_QUOTE), **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CastAppliesAuraDummyEntryTest(unittest.TestCase):
    def test_the_dummy_entry_changes_only_the_creature_entry_and_the_contract(self):
        for build in (behaviour_scenario, behaviour_expiry):
            with self.subTest(build=build.__name__):
                plain, plain_expectations = build(CLASS_FILE, snatch_entry())
                armed, armed_expectations = build(CLASS_FILE, snatch_entry(dummy_entry=SNATCH_ARMED_ENTRY))
                run.validate(armed)
                self.assertEqual([creature['entry'] for creature in plain['creatures']], [36])
                self.assertEqual([creature['entry'] for creature in armed['creatures']], [SNATCH_ARMED_ENTRY])
                self.assertEqual([{**creature, 'entry': 36} for creature in armed['creatures']], plain['creatures'])
                self.assertEqual(armed['steps'], plain['steps'])
                self.assertEqual(armed_expectations, plain_expectations)
                self.assertTrue(armed['contract'].startswith(plain['contract']))
                self.assertIn(f'creature entry {SNATCH_ARMED_ENTRY} instead of entry 36', armed['contract'])

    def test_a_dummy_entry_that_is_not_a_positive_entry_or_has_no_dummy_target_is_refused(self):
        for changes in ({'dummy_entry': 0}, {'dummy_entry': '38'}, {'dummy_entry': True},
                        {'dummy_entry': SNATCH_ARMED_ENTRY, 'target': 'caster', 'cast_target': 'caster'}):
            with self.subTest(changes=changes):
                with self.assertRaises(ValueError):
                    behaviour_scenario(CLASS_FILE, snatch_entry(**changes))

    def test_the_unarmed_dummy_read_alerts_and_the_armed_read_is_ok(self):
        _, (expectation,) = behaviour_scenario(CLASS_FILE, snatch_entry(dummy_entry=SNATCH_ARMED_ENTRY))
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'entry-run', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        model = expectation.model
        for after, status in ((0.0, 'alert'), (3988.0, 'ok')):
            with self.subTest(after=after):
                reads = Run('entry-run', 'passed', '', {model['before_label']: 0.0, model['after_label']: after},
                            [], None)
                self.assertEqual(judge_behaviour(base, reads, expectation).status, status)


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
THROAT_CLAMP = 500764


def throat_clamp_entry(**extra) -> dict:
    return {'spell': THROAT_CLAMP, 'name': 'Throat Clamp (school lockout)', 'kind': 'school_lockout',
            'label_suffix': 'lockout', 'quote': 'preventing any spell in that school from being cast for $d.',
            'interrupt_spell': 500811, 'cast_spell': THROAT_CLAMP, 'channel_spell': 12051,
            'cast_power': 2000, 'tamed_pet': {'entry': 1188, 'level': 19}, **extra}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SchoolLockoutTamedPetTests(unittest.TestCase):
    def test_tamed_pet_prepends_tame_steps_and_requires_ready_label(self):
        scenario, [expectation] = school_lockout_scenario(PRIMALIST_FIXTURE, throat_clamp_entry())
        run.validate(scenario)
        self.assertEqual([creature['id'] for creature in scenario['creatures']], ['dummy', 'spirit'])
        actions = [(step['action'], step.get('spell')) for step in scenario['steps']]
        tame_idx = actions.index(('cast', 574301))
        interrupt_idx = actions.index(('cast', THROAT_CLAMP))
        self.assertLess(tame_idx, interrupt_idx)
        arm = expectation.model['arms'][0]
        self.assertIn([f'{THROAT_CLAMP} tamed_pet ready', 1188.0], arm['requires'])
        self.assertIn('Tamed beast 1188', scenario['contract'])

    def test_school_lockout_with_tamed_pet_judges_ok_alert_and_unmeasured_on_bad_pet(self):
        scenario, [expectation] = school_lockout_scenario(PRIMALIST_FIXTURE, throat_clamp_entry())
        arm = expectation.model['arms'][0]

        def make_run(lockout_end_ms: float, ready_val: float = 1188.0) -> Run:
            clock, acted, steps, found = 0.0, None, [], {}
            for index, step in enumerate(scenario['steps']):
                clock += CLOCK_STEP_MS if index else 0.0
                label = step.get('label', step['action'])
                elapsed = float(step['ms']) if step['action'] == 'wait' else 0.0
                if label == arm['act_label']:
                    acted = clock
                clock += elapsed
                steps.append({'index': str(index), 'action': step['action'], 'label': label,
                              'elapsed_ms': str(elapsed)})
                if label in (arm['before_label'], arm['after_label']):
                    found[label] = 1.0 if acted is not None and clock < acted + lockout_end_ms else 0.0
            for req, val in arm['requires']:
                found[req] = ready_val if req.endswith('tamed_pet ready') else val
            return Run('lockout-pet', 'passed', '', found, steps, float(CLOCK_STEP_MS))

        self.assertEqual(travelling_verdict(expectation, make_run(3000.0)).status, 'ok')
        self.assertEqual(travelling_verdict(expectation, make_run(2700.0)).status, 'alert')
        self.assertEqual(travelling_verdict(expectation, make_run(3300.0)).status, 'alert')
        self.assertEqual(travelling_verdict(expectation, make_run(3000.0, ready_val=0.0)).status, 'unmeasured')

    def test_school_lockout_refuses_non_alive_or_metric_delta_pet_options(self):
        from expiry import school_lockout_spec
        for bad in (
            {'tamed_pet': {'initial_state': 'dead'}},
            {'tamed_pet': {'initial_state': 'dismissed'}},
            {'tamed_pet': {'target_pet': True}},
            {'tamed_pet': {'pet_attack_ms': 1000}},
            {'tamed_pet': {'pet_casts': [{'spell': 585, 'delay_ms': 0}]}},
            {'cast_power': -1},
        ):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                school_lockout_spec(throat_clamp_entry(**bad))


class HourEndAcceleratedCapTest(unittest.TestCase):
    def test_a_pair_around_an_hour_end_fits_only_the_two_hour_accelerated_cap(self):
        self.assertEqual({MAX_ACCELERATED_SCENARIO_MS}, set(run.MAX_SIMULATED_TIMEOUT_MS.values()))
        scenario = timed({'name': 'hour end', 'schema': 1, 'players': [{'id': 'caster'}], 'steps': []}, 3610000,
                         MAX_ACCELERATED_SCENARIO_MS)
        self.assertEqual(scenario['timeout_ms'], 3610000 + TIMEOUT_MARGIN_MS)
        self.assertGreater(scenario['timeout_ms'], 3600000)
        with self.assertRaisesRegex(ValueError, 'split its casts'):
            timed(dict(scenario), MAX_ACCELERATED_SCENARIO_MS - TIMEOUT_MARGIN_MS + 1, MAX_ACCELERATED_SCENARIO_MS)


def load_tests(loader, tests, pattern):
    from importlib import import_module
    for name in ('test_school_lockout_cast_end', 'test_school_lockout_talent_arm'):
        tests.addTests(loader.loadTestsFromModule(import_module(name)))
    return tests


if __name__ == '__main__':
    unittest.main()
