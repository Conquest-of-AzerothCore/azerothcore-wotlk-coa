import math
import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from metric_delta_options import ally_interact
from profile import DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict

ARM_SOURCE = 'the interaction makes the ally cast 802145 on itself once, which applies its aura'
BLINK = {
    'spell': 802161, 'name': 'Sun Gate (ally blink)', 'kind': 'metric_delta', 'variant': 'ally_blink',
    'label_suffix': 'ally_blink',
    'quote': 'This leaves behind a Sun Gate for $d that allies can interact with to blink themselves the same '
             'distance forward.',
    'trigger_spell': 802161, 'target': 'caster', 'cast_in_before': False, 'cast_power': 1363,
    'measure_actor': 'ally', 'metric': 'position_x', 'fields': {}, 'before_expected': 0, 'expected': 25,
    'tolerance': 1.0, 'wait_ms': 1500, 'expire_ms': 500,
    'ally_arm': {'allies': 1, 'arms': [{'actors': ['ally'], 'metric': 'aura_apply_count', 'fields': {'spell': 802145},
                                        'before_expected': 0, 'expected': 1, 'tolerance': 0, 'source': ARM_SOURCE}]},
    'ally_offsets': {'ally': 3}, 'ally_interact': {'entry': 50331, 'bearing': 0}}
LOCKOUT = {
    **BLINK, 'variant': 'ally_lockout', 'label_suffix': 'ally_lockout', 'name': 'Sun Gate (ally lockout)',
    'quote': 'Allies can only use Sun Gate every $802148d.', 'cast_in_before': True, 'metric': 'aura_apply_count',
    'fields': {'spell': 802148}, 'before_expected': 1, 'expected': 2, 'tolerance': 0, 'wait_ms': 500,
    'expire_ms': 14500,
    'ally_arm': {'allies': 1, 'arms': [{'actors': ['ally'], 'metric': 'aura_apply_count', 'fields': {'spell': 802145},
                                        'before_expected': 1, 'expected': 2, 'tolerance': 0, 'source': ARM_SOURCE}]},
    'ally_interact': {'entry': 50331, 'lockout_aura': 802148, 'return_yd': 25}}


def changed(entry: dict, **changes) -> dict:
    return {key: value for key, value in {**entry, **changes}.items() if value is not None}


def game_times(scenario: dict) -> dict:
    elapsed, times = 0, {}
    for step in scenario['steps']:
        elapsed += step['ms'] if step['action'] == 'wait' else 0
        if step['action'] == 'gossip_hello':
            times[step['label']] = elapsed
    return times


class ParseTests(unittest.TestCase):
    def test_the_blink_and_lockout_forms_parse(self):
        self.assertEqual(ally_interact.parse({'entry': 50331}), ally_interact.AllyInteract(50331))
        lockout = ally_interact.parse({'entry': 50331, 'lockout_aura': 802148, 'return_yd': 25})
        self.assertEqual((lockout.lockout_aura, lockout.return_yd), (802148, 25.0))
        self.assertEqual(ally_interact.parse({'entry': 1, 'bearing': 0}).bearing_tolerance, 15.0)

    def test_bad_forms_are_refused(self):
        for raw in ({}, {'entry': True}, {'entry': 0}, {'entry': 1, 'other': 1}, {'entry': 1, 'lockout_aura': 2},
                    {'entry': 1, 'return_yd': 5}, {'entry': 1, 'lockout_aura': 2, 'return_yd': 0},
                    {'entry': 1, 'lockout_aura': 2, 'return_yd': 41}, {'entry': 1, 'bearing_tolerance': 5},
                    {'entry': 1, 'bearing': 200}, {'entry': 1, 'lockout_aura': 2, 'return_yd': 5, 'bearing': 0}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                ally_interact.parse(raw)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class BlinkTests(unittest.TestCase):
    def test_the_ally_interacts_once_after_the_gate_and_its_position_frames_the_interaction(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(27), BLINK)
        run.validate(scenario)
        steps = scenario['steps']
        interact = next(index for index, step in enumerate(steps) if step['action'] == 'gossip_hello')
        self.assertEqual(len([step for step in steps if step['action'] == 'gossip_hello']), 1)
        names = expectation.model['ally_interact']['after']
        self.assertEqual([step.get('label') for step in steps[interact - 3:interact]],
                         [names['start x'], names['start y'], names['start o']])
        self.assertEqual(steps[interact]['entry'], 50331)
        self.assertEqual(expectation.model['evidence_metric'], 'displacement_2d')

    def judged(self, after_yd, angle_deg=0.0, arm_after=1.0):
        _, [expectation] = behaviour_scenario(load_class_file(27), BLINK)
        shift = expectation.model['ally_interact']
        values = {'802161 position_x before ally_arm 0 ally': 0.0, '802161 position_x after ally_arm 0 ally': arm_after}
        for moment, length in (('before', 0.0), ('after', after_yd)):
            names = shift[moment]
            heading = 0.5 + math.radians(angle_deg)
            values.update({names['start x']: 10.0, names['start y']: 20.0, names['start o']: 0.5,
                           names['end x']: 10.0 + length * math.cos(heading),
                           names['end y']: 20.0 + length * math.sin(heading)})
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_a_25_yd_forward_blink_passes_and_short_backward_or_missing_blinks_alert(self):
        self.assertEqual(self.judged(25.0).status, 'ok', self.judged(25.0).explanation)
        for after_yd, angle_deg, arm_after in ((20.0, 0.0, 1.0), (25.0, 180.0, 1.0), (0.0, 0.0, 0.0),
                                               (25.0, 0.0, 0.0)):
            with self.subTest(after_yd=after_yd, angle_deg=angle_deg, arm_after=arm_after):
                self.assertEqual(self.judged(after_yd, angle_deg, arm_after).status, 'alert')

    def test_the_blink_needs_an_uncast_before_phase_on_the_grouped_ally(self):
        for change in ({'cast_in_before': True}, {'ally_arm': None}, {'measure_actor': 'caster'},
                       {'metric': 'aura'}):
            with self.subTest(change=change), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(27), changed(BLINK, **change))


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class LockoutTests(unittest.TestCase):
    def test_the_tries_fall_at_nine_and_eleven_tenths_of_the_dbc_lockout(self):
        scenario, _ = behaviour_scenario(load_class_file(27), LOCKOUT)
        run.validate(scenario)
        times = game_times(scenario)
        first = times[ally_interact.FIRST_LABEL]
        self.assertEqual(times[ally_interact.REFUSED_LABEL] - first, 81000)
        self.assertEqual(times[ally_interact.ACCEPTED_LABEL] - first, 99000)
        casts = [step for step in scenario['steps'] if step['action'] == 'cast' and step['spell'] == 802161]
        self.assertEqual(len(casts), 3)

    def test_a_wrong_expire_wait_names_the_one_that_fits(self):
        with self.assertRaisesRegex(ValueError, 'set expire_ms 14500'):
            behaviour_scenario(load_class_file(27), changed(LOCKOUT, expire_ms=10000))

    def test_the_lockout_needs_both_phase_casts_cast_power_and_the_lockout_aura_count(self):
        for change in ({'cast_in_before': False}, {'cast_power': None}, {'fields': {'spell': 802145}},
                       {'metric': 'aura'}):
            with self.subTest(change=change), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(27), changed(LOCKOUT, **change))

    def test_a_ninety_second_lockout_passes_and_shorter_or_longer_mutants_alert(self):
        _, [expectation] = behaviour_scenario(load_class_file(27), LOCKOUT)
        before, after = expectation.model['before_label'], expectation.model['after_label']
        arms = {'802161 aura_apply_count before ally_arm 0 ally': 1.0,
                '802161 aura_apply_count after ally_arm 0 ally': 2.0}
        for counts, status in (((1.0, 2.0), 'ok'), ((2.0, 3.0), 'alert'), ((1.0, 1.0), 'alert')):
            values = {**arms, before: counts[0], after: counts[1]}
            verdict = judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)
            with self.subTest(counts=counts):
                self.assertEqual(verdict.status, status, verdict.explanation)


JUDGED = changed(LOCKOUT, fields={'spell': 802145},
                 ally_interact={'entry': 50331, 'lockout_aura': 802148, 'return_yd': 25, 'judged_spell': 802145})


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class JudgedSpellTests(unittest.TestCase):
    def test_judged_spell_needs_a_lockout_and_another_spell(self):
        for raw in ({'entry': 1, 'judged_spell': 2}, {'entry': 1, 'lockout_aura': 2, 'return_yd': 5, 'judged_spell': 2},
                    {'entry': 1, 'lockout_aura': 2, 'return_yd': 5, 'judged_spell': True}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                ally_interact.parse(raw)

    def test_the_judged_spell_keeps_the_lockout_timing_and_records_the_lockout_aura(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(27), JUDGED)
        run.validate(scenario)
        times = game_times(scenario)
        first = times[ally_interact.FIRST_LABEL]
        self.assertEqual((times[ally_interact.REFUSED_LABEL] - first, times[ally_interact.ACCEPTED_LABEL] - first),
                         (81000, 99000))
        recorded = expectation.model['ally_interact']['recorded']
        reads = [step for step in scenario['steps'] if step.get('label') in recorded.values()]
        self.assertEqual([(step['metric'], step['spell']) for step in reads], [('aura_apply_count', 802148)] * 2)
        self.assertEqual(expectation.model['ally_interact']['judged_spell'], 802145)

    def test_the_judged_spell_reading_must_match_its_fields(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(27), changed(JUDGED, fields={'spell': 802148}))

    def test_a_doubled_lockout_record_does_not_alert_but_a_wrong_judged_count_does(self):
        _, [expectation] = behaviour_scenario(load_class_file(27), JUDGED)
        before, after = expectation.model['before_label'], expectation.model['after_label']
        recorded = expectation.model['ally_interact']['recorded']
        arms = {'802161 aura_apply_count before ally_arm 0 ally': 1.0,
                '802161 aura_apply_count after ally_arm 0 ally': 2.0}
        for counts, status in (((1.0, 2.0), 'ok'), ((1.0, 1.0), 'alert'), ((2.0, 3.0), 'alert')):
            values = {**arms, before: counts[0], after: counts[1], recorded['before']: 2.0, recorded['after']: 4.0}
            verdict = judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)
            with self.subTest(counts=counts):
                self.assertEqual(verdict.status, status, verdict.explanation)

    def test_without_judged_spell_the_lockout_model_is_unchanged(self):
        _, [expectation] = behaviour_scenario(load_class_file(27), LOCKOUT)
        self.assertEqual(expectation.model['ally_interact'], {'lockout_aura': 802148})


MOUNT = {
    'spell': 804774, 'name': 'Dreadsteed Portal (a grouped ally mounts a Dreadsteed at the portal)',
    'kind': 'metric_delta', 'variant': 'ally_mount', 'label_suffix': 'ally_mount',
    'quote': 'Allies can interact with the portal to mount a Dreadsteed.', 'trigger_spell': 804774,
    'target': 'caster', 'cast_in_before': True, 'measure_actor': 'ally', 'metric': 'aura', 'fields': {'spell': 23161},
    'before_expected': 0, 'expected': 1, 'tolerance': 0, 'wait_ms': 1500, 'expire_ms': 500,
    'ally_arm': {'allies': 1}, 'ally_offsets': {'ally': 3}, 'ally_interact': {'entry': 50268, 'aura': 23161}}
PORTAL_CAST_MS = 10000


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AuraReadTests(unittest.TestCase):
    def test_the_aura_form_parses_alone_with_the_entry(self):
        self.assertEqual(ally_interact.parse({'entry': 50268, 'aura': 23161}),
                         ally_interact.AllyInteract(50268, aura=23161))
        for raw in ({'entry': 1, 'aura': 0}, {'entry': 1, 'aura': True}, {'entry': 1, 'aura': 2, 'bearing': 0},
                    {'entry': 1, 'aura': 2, 'lockout_aura': 3, 'return_yd': 5}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                ally_interact.parse(raw)

    def test_the_ally_interacts_ungrouped_before_and_grouped_after_the_cast_time(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(17), MOUNT)
        run.validate(scenario)
        steps = scenario['steps']
        actions = [(step['action'], step.get('label')) for step in steps
                   if step['action'] in ('leave_group', 'group', 'cast', 'gossip_hello')]
        self.assertEqual(actions[1:], [('leave_group', None), ('cast', None),
                                       ('gossip_hello', ally_interact.UNGROUPED_LABEL), ('group', None),
                                       ('cast', None), ('gossip_hello', ally_interact.GROUPED_LABEL)])
        gates = [step['ms'] for step in steps if step.get('label') == ally_interact.GATE_LABEL]
        self.assertEqual(gates, [PORTAL_CAST_MS + ally_interact.SETTLE_MS] * 2)
        self.assertEqual(expectation.model['ally_interact'], {'aura': 23161, 'control': 'ungrouped'})
        self.assertIn('ungrouped control', scenario['contract'])

    def test_the_aura_form_needs_both_phase_casts_and_the_aura_reading(self):
        for change in ({'cast_in_before': False}, {'metric': 'position_x', 'fields': {}},
                       {'fields': {'spell': 23162}}):
            with self.subTest(change=change), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(17), changed(MOUNT, **change))

    def test_a_mount_only_when_grouped_passes_and_a_mount_without_the_group_or_none_alerts(self):
        _, [expectation] = behaviour_scenario(load_class_file(17), MOUNT)
        before, after = expectation.model['before_label'], expectation.model['after_label']
        for counts, status in (((0.0, 1.0), 'ok'), ((1.0, 1.0), 'alert'), ((0.0, 0.0), 'alert')):
            verdict = judge_behaviour(base_verdict(expectation), FakeRun({before: counts[0], after: counts[1]}),
                                      expectation)
            with self.subTest(counts=counts):
                self.assertEqual(verdict.status, status, verdict.explanation)


BATTERY = {
    'spell': 805308, 'name': 'Battery Recharge Station (a grouped ally is charged by one interaction only)',
    'kind': 'metric_delta', 'variant': 'interact_once', 'label_suffix': 'interact_once',
    'quote': 'that allies can interact with once', 'trigger_spell': 805308, 'target': 'caster',
    'cast_in_before': True, 'measure_actor': 'ally', 'metric': 'aura_apply_count', 'fields': {'spell': 570716},
    'before_expected': 0, 'expected': 1, 'tolerance': 0, 'wait_ms': 3000, 'expire_ms': 30500,
    'ally_arm': {'allies': 1}, 'ally_offsets': {'ally': 3},
    'ally_interact': {'entry': 506051, 'aura': 570716, 'interactions': 2}}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class RepeatedInteractionTests(unittest.TestCase):
    def test_interactions_parse_only_with_the_aura_form(self):
        self.assertEqual(ally_interact.parse({'entry': 506051, 'aura': 570716, 'interactions': 2}),
                         ally_interact.AllyInteract(506051, aura=570716, interactions=2))
        for raw in ({'entry': 1, 'aura': 2, 'interactions': 1}, {'entry': 1, 'aura': 2, 'interactions': 6},
                    {'entry': 1, 'aura': 2, 'interactions': True}, {'entry': 1, 'aura': 2, 'interactions': '2'},
                    {'entry': 1, 'interactions': 2},
                    {'entry': 1, 'lockout_aura': 2, 'return_yd': 5, 'interactions': 2}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                ally_interact.parse(raw)

    def test_each_phase_repeats_the_interaction_after_removing_the_aura(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(28), BATTERY)
        run.validate(scenario)
        steps = scenario['steps']
        labels = [step['label'] for step in steps if step['action'] == 'gossip_hello']
        self.assertEqual(labels, [ally_interact.UNGROUPED_LABEL, f'{ally_interact.UNGROUPED_LABEL} 2',
                                  ally_interact.GROUPED_LABEL, f'{ally_interact.GROUPED_LABEL} 2'])
        for label in (f'{ally_interact.UNGROUPED_LABEL} 2', f'{ally_interact.GROUPED_LABEL} 2'):
            index = next(index for index, step in enumerate(steps) if step.get('label') == label)
            self.assertEqual(steps[index - 2], {'action': 'wait', 'label': ally_interact.REPEAT_LABEL,
                                                'ms': ally_interact.SETTLE_MS})
            self.assertEqual(steps[index - 1], {'action': 'set_aura', 'actor': 'caster', 'spell': 570716,
                                                'stacks': 0, 'target': 'ally'})
        self.assertEqual(expectation.model['ally_interact'],
                         {'aura': 570716, 'control': 'ungrouped', 'interactions': 2})
        self.assertIn('interacts 2 times', scenario['contract'])

    def test_phases_closer_than_the_trigger_duration_are_refused(self):
        with self.assertRaisesRegex(ValueError, '30000 ms'):
            behaviour_scenario(load_class_file(28), changed(BATTERY, expire_ms=29999))

    def test_one_charge_passes_and_a_second_charge_or_none_alerts(self):
        _, [expectation] = behaviour_scenario(load_class_file(28), BATTERY)
        before, after = expectation.model['before_label'], expectation.model['after_label']
        for counts, status in (((0.0, 1.0), 'ok'), ((0.0, 2.0), 'alert'), ((0.0, 0.0), 'alert'),
                               ((1.0, 1.0), 'alert')):
            verdict = judge_behaviour(base_verdict(expectation), FakeRun({before: counts[0], after: counts[1]}),
                                      expectation)
            with self.subTest(counts=counts):
                self.assertEqual(verdict.status, status, verdict.explanation)

    def test_one_interaction_keeps_the_aura_form_unchanged(self):
        scenario, _ = behaviour_scenario(load_class_file(17), MOUNT)
        self.assertFalse(any(step.get('label') == ally_interact.REPEAT_LABEL for step in scenario['steps']))



def vehicle_entry() -> dict:
    return next(entry for entry in load_class_file(28)['behaviours']
                if entry['spell'] == 504680 and entry.get('variant') == 'ally_enters')


class VehicleTests(unittest.TestCase):
    def test_the_vehicle_form_parses_alone_with_the_entry(self):
        self.assertTrue(ally_interact.parse({'entry': 457772, 'vehicle': True}).vehicle)
        for raw in ({'entry': 457772, 'vehicle': False}, {'entry': 457772, 'vehicle': 1},
                    {'entry': 457772, 'vehicle': True, 'aura': 5}, {'entry': 457772, 'vehicle': True,
                                                                     'interactions': 2}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                ally_interact.parse(raw)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
    def test_the_ally_interacts_ungrouped_before_and_grouped_after_and_reads_the_vehicle(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(28), vehicle_entry())
        steps = run.validate(scenario)['steps']
        actions = [step['action'] for step in steps]
        self.assertLess(actions.index('leave_group'), steps.index(next(
            step for step in steps if step.get('label') == ally_interact.UNGROUPED_LABEL)))
        self.assertIn(ally_interact.GROUPED_LABEL, [step.get('label') for step in steps])
        self.assertEqual(expectation.model[ally_interact.NAME], {'vehicle': 457772, 'control': 'ungrouped'})
        self.assertIn('vehicle_base_entry (the entry of the vehicle it rides, 0 on foot)', scenario['contract'])

    @unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
    def test_the_vehicle_form_needs_both_phase_casts_and_the_vehicle_reading(self):
        for changes in ({'cast_in_before': False}, {'metric': 'aura', 'fields': {'spell': 1}},
                        {'fields': {'spell': 1}}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(28), changed(vehicle_entry(), **changes))

    @unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
    def test_the_vehicle_form_reads_a_packet_the_ally_received(self):
        for changes, words in (({'metric': 'server_packets', 'fields': {'opcode': 377}}, 'cumulative count'),
                               ({'metric': 'server_packet_u32', 'fields': {'opcode': 377, 'offset': 18}},
                                'a field of the last one')):
            with self.subTest(changes=changes):
                scenario, [expectation] = behaviour_scenario(load_class_file(28), changed(vehicle_entry(), **changes))
                read = next(step for step in run.validate(scenario)['steps']
                            if step.get('label') == expectation.model['after_label'])
                self.assertEqual((read['actor'], read['metric'], read['opcode']), ('ally', changes['metric'], 377))
                self.assertIn(words, scenario['contract'])

    @unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
    def test_a_packet_read_needs_an_opcode_and_only_its_own_fields(self):
        for changes in ({'metric': 'server_packets', 'fields': {}},
                        {'metric': 'server_packets', 'fields': {'opcode': 377, 'offset': 18}},
                        {'metric': 'server_packet_u16', 'fields': {'opcode': 377}},
                        {'metric': 'server_packet_u32', 'fields': {'opcode': 377, 'row': 1}}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(28), changed(vehicle_entry(), **changes))

    @unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
    def test_riding_only_when_grouped_passes_and_riding_ungrouped_alerts(self):
        _, [expectation] = behaviour_scenario(load_class_file(28), vehicle_entry())
        before, after = expectation.model['before_label'], expectation.model['after_label']
        for values, status in (({before: 0.0, after: 457772.0}, 'ok'), ({before: 457772.0, after: 457772.0}, 'alert'),
                               ({before: 0.0, after: 0.0}, 'alert')):
            with self.subTest(values=values):
                verdict = judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)
                self.assertEqual(verdict.status, status, verdict.explanation)


def battery_speed_entry() -> dict:
    return next(entry for entry in load_class_file(28)['behaviours']
                if entry['spell'] == 570716 and entry.get('variant') == 'battery_speed')


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class StateReadTests(unittest.TestCase):
    def test_the_aura_form_reads_the_allys_run_speed_after_the_interaction(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(28), battery_speed_entry())
        steps = run.validate(scenario)['steps']
        labels = [step.get('label') for step in steps if step['action'] == 'gossip_hello']
        self.assertEqual(labels, [ally_interact.UNGROUPED_LABEL, ally_interact.GROUPED_LABEL])
        self.assertEqual(expectation.model[ally_interact.NAME], {'aura': 570716, 'control': 'ungrouped'})
        self.assertIn('run_speed_rate, the state 570716 changes when the interaction applies it', scenario['contract'])

    def test_a_state_reading_takes_no_fields_and_other_metrics_are_refused(self):
        for changes in ({'fields': {'spell': 570716}}, {'metric': 'position_x'}, {'cast_in_before': False}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(28), changed(battery_speed_entry(), **changes))

    def test_thirty_percent_only_when_grouped_passes_and_no_charge_or_a_charge_ungrouped_alerts(self):
        _, [expectation] = behaviour_scenario(load_class_file(28), battery_speed_entry())
        before, after = expectation.model['before_label'], expectation.model['after_label']
        for values, status in (({before: 1.0, after: 1.3}, 'ok'), ({before: 1.0, after: 1.1}, 'alert'),
                               ({before: 1.3, after: 1.3}, 'alert')):
            with self.subTest(values=values):
                verdict = judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)
                self.assertEqual(verdict.status, status, verdict.explanation)


BATTERY_MANA = {
    'spell': 805308, 'name': 'Battery Recharge Station (the charge restores 15% of the ally\'s maximum mana)',
    'kind': 'metric_delta', 'variant': 'battery_mana', 'label_suffix': 'battery_mana',
    'quote': 'and mana, and $570715s2% maximum Rage, Energy, Focus, and Runic Power.', 'trigger_spell': 805308,
    'target': 'caster', 'cast_in_before': True, 'measure_actor': 'ally', 'metric': 'power', 'fields': {'power': 0},
    'ratio_to_metric': {'metric': 'max_power', 'fields': {'power': 0}}, 'before_expected': 0, 'expected': 0.15,
    'tolerance': 0.001, 'wait_ms': 1000, 'expire_ms': 500, 'disable_regeneration': True,
    'ally_arm': {'allies': 1, 'ally_class': 13, 'ally_power': [[0, 0]]}, 'ally_offsets': {'ally': 3},
    'ally_interact': {'entry': 506051, 'aura': 570716}, 'observe_source': 'Recharge 570715 Effect[0] 15% of mana'}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class PowerReadTests(unittest.TestCase):
    def test_the_allys_power_is_emptied_before_each_trigger_and_read_after_the_interaction(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(28), BATTERY_MANA)
        steps = run.validate(scenario)['steps']
        emptied = [index for index, step in enumerate(steps) if step == {
            'action': 'set_power', 'actor': 'ally', 'power': 0, 'value': 0}]
        triggers = [index for index, step in enumerate(steps) if step['action'] == 'cast'
                    and step.get('spell') == 805308]
        gossips = [index for index, step in enumerate(steps) if step['action'] == 'gossip_hello']
        self.assertEqual(len(emptied), 2)
        self.assertTrue(emptied[0] < triggers[0] < gossips[0] < emptied[1] < triggers[1] < gossips[1])
        read = next(step for step in steps if step.get('label') == expectation.model['after_label'])
        self.assertEqual((read['actor'], read['metric'], read['power']), ('ally', 'power', 0))
        ally = next(player for player in scenario['players'] if player['id'] == 'ally')
        self.assertEqual((ally['class'], ally['allow_regeneration']), (13, False))
        self.assertIn('set to 0 ahead of the trigger and not regenerated', scenario['contract'])

    def test_a_power_read_needs_the_emptied_power_and_no_regeneration(self):
        for changes in ({'disable_regeneration': False}, {'ally_arm': {'allies': 1, 'ally_class': 13}},
                        {'ally_arm': {'allies': 1, 'ally_class': 13, 'ally_power': [[1, 0]]}},
                        {'fields': {'power': 9}}, {'fields': {}}, {'fields': {'power': 0, 'spell': 1}}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(28), changed(BATTERY_MANA, **changes))

    def test_fifteen_percent_only_when_grouped_passes_and_its_mutants_alert(self):
        _, [expectation] = behaviour_scenario(load_class_file(28), BATTERY_MANA)
        before, after = expectation.model['before_label'], expectation.model['after_label']
        bases = expectation.model['ratio_to_metric']['bases']
        for restored, status in (((0, 385), 'ok'), ((0, 256), 'alert'), ((385, 385), 'alert'), ((0, 1283), 'alert')):
            values = {before: float(restored[0]), after: float(restored[1]), bases[before]: 2567.0,
                      bases[after]: 2567.0}
            with self.subTest(restored=restored):
                verdict = judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)
                self.assertEqual(verdict.status, status, verdict.explanation)


SEATED_STRIKE = {
    'spell': 504680, 'name': 'Battle Turret X-13 (a seated ally is struck)', 'kind': 'metric_delta',
    'variant': 'seated_strike', 'label_suffix': 'seated_strike', 'quote': "the turret's health pool for the duration",
    'trigger_spell': 504680, 'target': 'caster', 'cast_in_before': True, 'measure_actor': 'ally', 'metric': 'health',
    'fields': {}, 'before_expected': 9100, 'expected': 10000, 'tolerance': 200, 'wait_ms': 1000, 'expire_ms': 500,
    'strike': {'spell': 32247, 'health': 10000, 'max_health': 10000, 'count': 1, 'wait_ms': 500,
               'after_trigger_ms': 3000},
    'ally_arm': {'allies': 1, 'ally_strikes': True}, 'ally_offsets': {'ally': 3},
    'ally_interact': {'entry': 457772, 'vehicle': True, 'strike_seated': True}, 'observe_source': 'seated strike'}


class SeatedStrikeParseTests(unittest.TestCase):
    def test_strike_seated_is_true_with_the_vehicle_form_only(self):
        self.assertTrue(ally_interact.parse({'entry': 457772, 'vehicle': True, 'strike_seated': True}).strike_seated)
        self.assertFalse(ally_interact.parse({'entry': 457772, 'vehicle': True}).strike_seated)
        for raw in ({'entry': 457772, 'vehicle': True, 'strike_seated': 1},
                    {'entry': 457772, 'aura': 5, 'strike_seated': True}, {'entry': 457772, 'strike_seated': True}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                ally_interact.parse(raw)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SeatedStrikeTests(unittest.TestCase):
    def test_the_ally_strikes_land_after_each_interaction_once_per_phase(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(28), SEATED_STRIKE)
        steps = run.validate(scenario)['steps']
        gossips = [index for index, step in enumerate(steps) if step['action'] == 'gossip_hello']
        strikes = [index for index, step in enumerate(steps) if step['action'] == 'cast'
                   and step.get('actor') == 'striker' and step.get('target') == 'ally']
        self.assertEqual(len(strikes), 2)
        self.assertTrue(gossips[0] < strikes[0] < gossips[1] < strikes[1])
        self.assertEqual(steps[gossips[1] + 1], {'action': 'wait', 'label': ally_interact.SEAT_LABEL,
                                                 'ms': ally_interact.SETTLE_MS})
        self.assertEqual(expectation.model[ally_interact.NAME],
                         {'vehicle': 457772, 'control': 'ungrouped', 'strike_seated': True})
        self.assertEqual(steps[strikes[1] - 1]['action'], 'set_health')
        self.assertIn('they reach it seated in 457772', scenario['contract'])

    def test_a_seated_strike_needs_ally_strikes_and_reads_the_allys_health(self):
        for changes in ({'ally_arm': {'allies': 1}}, {'metric': 'vehicle_base_entry'},
                        {'metric': 'health', 'fields': {'spell': 1}}, {'cast_in_before': False}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(28), changed(SEATED_STRIKE, **changes))

    def test_the_seated_ally_keeping_its_health_passes_and_a_struck_seated_ally_alerts(self):
        _, [expectation] = behaviour_scenario(load_class_file(28), SEATED_STRIKE)
        before, after = expectation.model['before_label'], expectation.model['after_label']
        landed = {f'{before} ally_arm strike ally start': 0.0, f'{before} ally_arm strike ally end': 1.0,
                  f'{after} ally_arm strike ally start': 1.0, f'{after} ally_arm strike ally end': 2.0}
        for values, status in (({before: 9075.0, after: 10000.0}, 'ok'), ({before: 9075.0, after: 9047.0}, 'alert')):
            with self.subTest(values=values):
                verdict = judge_behaviour(base_verdict(expectation), FakeRun({**landed, **values}), expectation)
                self.assertEqual(verdict.status, status, verdict.explanation)


if __name__ == '__main__':
    unittest.main()
