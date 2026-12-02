import unittest

from behaviours import behaviour_scenario
from kinds.flat_chance_rate import POOLED_JUDGE, flat_chance_verdict
from kinds.stack_chance_rate import STREAM_LOCATION, arm_trials_needed
from profile import DBC_DIR
import run
from test_behaviours import FakeRun, base_verdict

HEX = 801693
SPIRIT = 561136
BREW = 801670
WARD = 500960
WARD_ENTRY = 50105
ATTACK = 573055
VOODOO = 500473
CLASS_FILE = {'class_id': 13, 'name': 'Witch Doctor', 'race': 1, 'level': 60, 'skill_lines': [],
              'reference_stats': {}}
RESIST = {'spell': 823764, 'stacks': 1, 'source': 'no tick fully resisted'}
TICK = {'spell': 503707, 'name': 'Darkspear Traditionalist (tick rate)', 'kind': 'flat_chance_rate',
        'variant': 'hex_spirit_rate', 'label_suffix': 'hex_spirit_rate',
        'quote': 'Periodic damage dealt by Hex of Malice now has a $h% chance to collect a Spirit.',
        'chance_pct': 20, 'trigger_spell': HEX, 'cast_power': 1400, 'attempt_auras': [RESIST],
        'stop_trigger_aura': True, 'cast_wait_ms': 3500,
        'trial': {'metric': 'spell_damage_count', 'spell': HEX, 'target': 'dummy', 'periodic': True},
        'event': {'metric': 'spell_cast_count', 'spell': SPIRIT},
        'cycles': 900, 'unlearned_cycles': 10, 'trials_per_cycle': 1, 'parts': 21}
HEAL = {'spell': 804620, 'name': 'Loa Spirits rank one (heal rate)', 'kind': 'flat_chance_rate',
        'variant': 'heal_rate', 'label_suffix': 'heal_rate',
        'quote': 'Damage dealt and healing done now has a $h% chance to collect a Spirit.', 'chance_pct': 8,
        'trigger_spell': BREW, 'trigger_target': 'caster', 'cast_power': 1400, 'caster_health_pct': 30,
        'cast_wait_ms': 2400, 'trial': {'metric': 'spell_heal_count', 'spell': BREW, 'target': 'caster'},
        'event': {'metric': 'spell_cast_count', 'spell': SPIRIT},
        'cycles': 1000, 'unlearned_cycles': 10, 'trials_per_cycle': 1, 'parts': 10}
CREATURE = {'spell': 802262, 'name': 'Voodoo Fire (ward rate)', 'kind': 'flat_chance_rate', 'variant': 'voodoo_rate',
            'label_suffix': 'voodoo_rate',
            'quote': "Your Serpent Ward's attacks now have a $h% chance to shoot Voodoo Fire,", 'chance_pct': 20,
            'learn': [WARD], 'trigger_spell': HEX, 'cast_power': 1400,
            'setup': {'spell': WARD, 'target': 'caster', 'power': 1400, 'every': 1},
            'layout': [{'do': 'trigger', 'wait_ms': 1600}, {'do': 'setup', 'wait_ms': 100}, {'do': 'start'},
                       {'do': 'wait', 'ms': 18300}, {'do': 'trigger', 'wait_ms': 19000},
                       {'do': 'trigger', 'wait_ms': 18700}, {'do': 'end'}, {'do': 'wait', 'ms': 4000}],
            'trial': {'metric': 'owned_creature_spell_cast_count', 'spell': ATTACK, 'entry': WARD_ENTRY},
            'event': {'metric': 'owned_creature_spell_cast_count', 'spell': VOODOO, 'entry': WARD_ENTRY},
            'cycles': 52, 'unlearned_cycles': 1, 'trials_per_cycle': 27, 'parts': 14}
SINGLE_TARGET = {'reach_yd': 0, 'source': 'single-target trigger at the own dummy, caster auras only'}
SERPENT = {'entries': [WARD_ENTRY], 'within_yd': 3.5, 'reach_yd': 30, 'combat_reach_yd': 4,
           'spells': [ATTACK, VOODOO]}
TICK_STREAMS = {**TICK, 'streams': 8, 'cycles': 113, 'unlearned_cycles': 2, 'isolation': SINGLE_TARGET}
HEAL_STREAMS = {**HEAL, 'streams': 8, 'cycles': 125, 'unlearned_cycles': 2, 'isolation': SINGLE_TARGET}
CREATURE_STREAMS = {**CREATURE, 'streams': 4, 'cycles': 13, 'dummy_distance': 25,
                    'isolation': {'reach_yd': 10, 'source': 'Voodoo Fire 10 yd from the own dummy; ward 30 yd',
                                  'wards': [SERPENT]}}


def counted_run(expectation, counts: dict) -> FakeRun:
    values, trials_total, events_total = {}, 0.0, 0.0
    for arm in expectation.model['arms']:
        trials, events = counts[arm['name']]
        segments = arm['segments']
        for index, segment in enumerate(segments):
            share_trials = trials / len(segments)
            share_events = events / len(segments)
            values[segment['start trials']], values[segment['start events']] = trials_total, events_total
            trials_total += share_trials
            events_total += share_events
            values[segment['end trials']], values[segment['end events']] = trials_total, events_total
    for item in expectation.model.get('isolation', []):
        values[item['label']] = (item['min'] + item['max']) / 2
    return FakeRun(values)


def own_dummy(actor: str) -> str:
    return actor.replace('caster', 'dummy')


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class FlatChanceRateTests(unittest.TestCase):
    def built(self, entry, **changes):
        return behaviour_scenario(CLASS_FILE, {**entry, **changes})

    def pooled(self, entry, counts: dict, spread: int = 0):
        _, [expectation] = self.built(entry)
        runs = []
        for index in range(entry['parts']):
            sign = 1 if index % 2 else -1
            runs.append(counted_run(expectation, {name: (trials, events + (sign * spread if name == 'treatment' else 0))
                                                  for name, (trials, events) in counts.items()}))
        return POOLED_JUDGE(base_verdict(expectation), runs, expectation.model)

    def test_a_tick_cycle_casts_waits_and_removes_the_hex_and_the_talent_follows_the_unlearned_arm(self):
        scenario, [expectation] = self.built(TICK)
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast']
        self.assertEqual(len(casts), 910)
        removals = [step for step in steps if step['action'] == 'set_aura' and step['spell'] == HEX]
        self.assertEqual({(step['stacks'], step['target']) for step in removals}, {(0, 'dummy')})
        self.assertEqual(len(removals), 910)
        learns = [index for index, step in enumerate(steps) if step['action'] == 'learn' and step['spell'] == 503707]
        self.assertEqual(len(learns), 1)
        self.assertEqual(sum(1 for index in casts if index < learns[0]), 10)
        reads = [step for step in steps if step.get('metric') == 'spell_damage_count']
        self.assertTrue(all(step['periodic'] is True and step['target'] == 'dummy' for step in reads))
        self.assertEqual(expectation.model['metric'], 'flat_chance_rate')

    def test_an_event_can_count_the_cooldown_modify_packets_of_a_spell(self):
        entry = {**TICK, 'event': {'metric': 'spell_cooldown_modify_count', 'spell': HEX}}
        scenario, [expectation] = self.built(entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        reads = [step for step in scenario['steps'] if step.get('metric') == 'spell_cooldown_modify_count']
        self.assertEqual(len(reads), 4)
        self.assertTrue(all(step['spell'] == HEX and step['actor'] == 'caster' for step in reads))
        self.assertEqual(expectation.model['event'], 'spell_cooldown_modify_count')
        with self.assertRaises(ValueError):
            self.built({**TICK, 'event': {'metric': 'spell_cooldown_modify_count'}})

    def test_a_heal_cycle_holds_the_caster_health_before_every_self_cast(self):
        scenario, _ = self.built(HEAL)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast']
        self.assertTrue(all(steps[index]['target'] == 'caster' for index in casts))
        self.assertTrue(all(steps[index - 2]['action'] == 'set_health' for index in casts))
        self.assertEqual(steps[casts[0] - 2]['value'], 3000)

    def test_a_creature_cycle_reads_each_ward_once_at_its_start_and_end(self):
        scenario, [expectation] = self.built(CREATURE)
        run.validate(scenario, run.SIMULATED_CLOCK)
        treatment = expectation.model['arms'][1]
        self.assertEqual(len(treatment['segments']), 52)
        self.assertEqual(len(expectation.model['arms'][0]['segments']), 1)
        reads = [step for step in scenario['steps'] if step.get('metric') == 'owned_creature_spell_cast_count']
        self.assertEqual(len(reads), 4 * 53)
        self.assertTrue(all(step['entry'] == WARD_ENTRY for step in reads))

    def test_an_unlearned_override_reads_its_own_creature(self):
        viper = {**CREATURE, 'spell': 707329, 'talents': [707329], 'learn': [712373, WARD], 'chance_pct': 50,
                 'quote': 'Transforms Call of Sseratus into Viper Ward.@s:712373:0@',
                 'setup': {'spell': 712373, 'target': 'dummy', 'power': 1400, 'every': 1},
                 'unlearned': {'setup': {'spell': WARD, 'target': 'caster', 'power': 1400, 'every': 1},
                               'entry': WARD_ENTRY},
                 'trial': {'metric': 'owned_creature_spell_cast_count', 'spell': ATTACK, 'entry': 51105},
                 'event': {'metric': 'owned_creature_spell_cast_count', 'spell': 712415, 'entry': 51105},
                 'cycles': 100, 'trials_per_cycle': 17, 'parts': 12,
                 'layout': [{'do': 'trigger', 'wait_ms': 1600}, {'do': 'setup', 'wait_ms': 100}, {'do': 'start'},
                            {'do': 'wait', 'ms': 18900}, {'do': 'end'}, {'do': 'wait', 'ms': 1500}]}
        scenario, _ = self.built(viper)
        reads = [step for step in scenario['steps'] if step.get('metric') == 'owned_creature_spell_cast_count']
        self.assertEqual({step['entry'] for step in reads[:4]}, {WARD_ENTRY})
        self.assertEqual({step['entry'] for step in reads[4:]}, {51105})
        setups = [step['spell'] for step in scenario['steps'] if step['action'] == 'cast' and step['spell'] != HEX]
        self.assertEqual(setups[0], WARD)
        self.assertEqual(set(setups[1:]), {712373})

    def test_fewer_trials_than_the_flip_proof_size_are_refused(self):
        needed = arm_trials_needed(0.2, 1, 21)
        with self.assertRaisesRegex(ValueError, f'{needed} flip-proof trials'):
            self.built(TICK, cycles=needed // 21 - 1)

    def test_a_cast_inside_the_global_cooldown_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'cast and global cooldown'):
            self.built(TICK, cast_wait_ms=1000)

    def test_the_talent_cannot_be_learned_up_front(self):
        with self.assertRaisesRegex(ValueError, 'between the unlearned and treatment arms'):
            self.built(TICK, learn=[503707])

    def test_the_stated_rate_passes_inside_the_band(self):
        verdict = self.pooled(TICK, {'unlearned': (10, 0), 'treatment': (900, 180)}, spread=6)
        self.assertEqual(verdict.status, 'ok')
        self.assertEqual(verdict.detail['contrast'], 'learned')

    def test_a_rate_three_points_off_alerts(self):
        verdict = self.pooled(TICK, {'unlearned': (10, 0), 'treatment': (900, 207)}, spread=6)
        self.assertEqual(verdict.status, 'alert')

    def test_an_event_without_the_talent_alerts(self):
        verdict = self.pooled(TICK, {'unlearned': (10, 1), 'treatment': (900, 180)}, spread=6)
        self.assertEqual(verdict.status, 'alert')
        self.assertNotIn('contrast', verdict.detail)

    def test_a_missing_read_is_unmeasured(self):
        _, [expectation] = self.built(TICK)
        verdict = flat_chance_verdict(base_verdict(expectation), FakeRun({}), expectation.model)
        self.assertEqual(verdict.status, 'unmeasured')

    def test_fewer_measured_trials_than_the_size_are_insufficient(self):
        verdict = self.pooled(TICK, {'unlearned': (10, 0), 'treatment': (500, 100)}, spread=4)
        self.assertEqual(verdict.status, 'insufficient_trials')

    def test_streams_cast_each_caster_at_its_own_dummy_on_flat_ground(self):
        scenario, [expectation] = self.built(TICK_STREAMS)
        run.validate(scenario, run.SIMULATED_CLOCK)
        self.assertEqual(scenario['location'], STREAM_LOCATION)
        self.assertEqual([player['id'] for player in scenario['players']],
                         ['caster'] + [f'caster{index}' for index in range(1, 8)])
        self.assertEqual([(creature['id'], creature['owner'], creature['distance'])
                          for creature in scenario['creatures']][:2],
                         [('dummy', 'caster', 0.0), ('dummy1', 'caster1', 14.286)])
        casts = [step for step in scenario['steps'] if step['action'] == 'cast']
        self.assertEqual(len(casts), 8 * 115)
        self.assertTrue(all(step['target'] == own_dummy(step['actor']) for step in casts))
        reads = [step for step in scenario['steps']
                 if step.get('metric') == 'spell_damage_count' and step.get('periodic')]
        self.assertTrue(all(step['target'] == own_dummy(step['actor']) for step in reads))
        self.assertEqual([len(arm['segments']) for arm in expectation.model['arms']], [8, 8])

    def test_streams_place_every_caster_and_assert_ground_and_distances(self):
        scenario, _ = self.built(TICK_STREAMS)
        steps = scenario['steps']
        moves = [step for step in steps if step['action'] == 'relocate' and step['actor'] == 'caster7']
        self.assertEqual(round(sum(step.get('dx', 0) for step in moves), 3), 100.0)
        self.assertEqual(sum(step.get('dy', 0) for step in moves), -3)
        self.assertTrue(all(abs(step.get('dx', step.get('dy'))) <= 20 for step in moves))
        grounds = [step for step in steps if step.get('metric') == 'ground_height']
        self.assertEqual(len(grounds), 16)
        self.assertTrue(all(step['min'] == STREAM_LOCATION['z'] - 0.5 for step in grounds))
        distances = {step['label'].split(' isolation ')[1]: step for step in steps
                     if step.get('metric') == 'distance'}
        self.assertEqual(len(distances), 64)
        self.assertEqual((distances['s0 to s0 distance']['min'], distances['s0 to s0 distance']['max']), (2.5, 3.5))
        self.assertEqual(distances['s7 to s0 distance']['min'], 99.545)

    def test_streams_assert_no_damage_or_healing_across_streams(self):
        scenario, [expectation] = self.built(TICK_STREAMS)
        crossing = [step for step in scenario['steps'] if ' dummy 801693 from ' in step.get('label', '')]
        self.assertEqual(len(crossing), 56)
        self.assertTrue(all(step['min'] == step['max'] == 0 and step['caster'] != step['actor']
                            for step in crossing))
        self.assertTrue(all(step['target'] == own_dummy(step['actor']) for step in crossing))
        self.assertIn({'label': crossing[0]['label'], 'min': 0, 'max': 0, 'status': 'alert'},
                      expectation.model['isolation'])
        heal, _ = self.built(HEAL_STREAMS)
        healing = [step for step in heal['steps'] if step.get('metric') == 'spell_heal_count'
                   and step.get('max') == 0]
        self.assertEqual(len(healing), 56)
        self.assertTrue(all(step['target'] != step['actor'] for step in healing))

    def test_stream_wards_read_their_hits_and_placement_while_they_live(self):
        scenario, _ = self.built(CREATURE_STREAMS)
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        hits = [step for step in steps if ' ward 50105 573055 on ' in step.get('label', '')]
        self.assertEqual(len(hits), 12 * 14)
        self.assertTrue(all(step['entry'] == WARD_ENTRY and step['max'] == 0 for step in hits))
        placements = [index for index, step in enumerate(steps) if step.get('label', '').endswith(' placement')]
        self.assertEqual(len(placements), 4 * 14)
        self.assertTrue(all(steps[index]['min_distance'] == 3.5 for index in placements))
        for index in placements:
            previous = next(step for step in reversed(steps[:index]) if step['action'] != 'assert')
            self.assertNotEqual(previous.get('label'), 'cycle')

    def test_streams_keep_the_flip_proof_size(self):
        needed = arm_trials_needed(0.2, 1, 21)
        with self.assertRaisesRegex(ValueError, f'{needed} flip-proof trials'):
            self.built(TICK_STREAMS, cycles=needed // (21 * 8) - 1)

    def test_streams_need_a_settled_isolation(self):
        with self.assertRaisesRegex(ValueError, 'settle their isolation'):
            self.built({key: value for key, value in TICK_STREAMS.items() if key != 'isolation'})

    def test_streams_closer_than_a_reach_are_refused(self):
        with self.assertRaisesRegex(ValueError, 'not beyond the 12 yd reach'):
            self.built(TICK_STREAMS, isolation={**SINGLE_TARGET, 'reach_yd': 12})

    def test_a_ward_within_its_reach_of_another_dummy_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'from another dummy'):
            self.built(CREATURE_STREAMS, streams=5, cycles=11)

    def test_stream_reads_are_summed_per_part(self):
        verdict = self.pooled(TICK_STREAMS, {'unlearned': (16, 0), 'treatment': (904, 181)}, spread=6)
        self.assertEqual(verdict.status, 'ok')
        self.assertEqual(verdict.detail['arms'][1]['trials'], 904 * 21)

    def test_a_hit_across_streams_alerts(self):
        _, [expectation] = self.built(CREATURE_STREAMS)
        part = counted_run(expectation, {'unlearned': (27 * 4, 0), 'treatment': (27 * 52, 281)})
        label = next(item['label'] for item in expectation.model['isolation'] if ' 500473 on s2 ' in item['label'])
        part.values[label] = 1
        verdict = POOLED_JUDGE(base_verdict(expectation), [part], expectation.model)
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('stream isolation', verdict.explanation)

    def test_a_stream_off_its_ground_or_place_is_unmeasured(self):
        _, [expectation] = self.built(TICK_STREAMS)
        part = counted_run(expectation, {'unlearned': (16, 0), 'treatment': (904, 181)})
        label = next(item['label'] for item in expectation.model['isolation']
                     if item['label'].endswith('s5 to s5 distance'))
        part.values[label] = 9
        verdict = flat_chance_verdict(base_verdict(expectation), part, expectation.model)
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn('stream isolation', verdict.explanation)

    def test_a_missing_isolation_read_is_unmeasured(self):
        _, [expectation] = self.built(TICK_STREAMS)
        part = counted_run(expectation, {'unlearned': (16, 0), 'treatment': (904, 181)})
        del part.values[expectation.model['isolation'][-1]['label']]
        verdict = flat_chance_verdict(base_verdict(expectation), part, expectation.model)
        self.assertEqual(verdict.status, 'unmeasured')
    def test_a_rating_fixture_sets_the_caster_and_reads_its_bonus_once(self):
        rated = {**TICK, 'player_ratings': {'ranged_crit_rating': 280},
                 'rating_bonus': {'rating': 9, 'expected_pct': 20.0, 'tolerance': 0.01}}
        scenario, [expectation] = self.built(rated)
        run.validate(scenario, run.SIMULATED_CLOCK)
        self.assertEqual(scenario['players'][0]['ranged_crit_rating'], 280)
        reads = [step for step in scenario['steps'] if step.get('metric') == 'combat_rating_bonus']
        self.assertEqual([(read['rating'], read['label']) for read in reads],
                         [(9, expectation.model['rating_bonus']['label'])])
        _, [plain] = self.built(TICK)
        self.assertNotIn('rating_bonus', plain.model)

    def test_a_rating_bonus_off_its_statement_is_unmeasured(self):
        rated = {**TICK, 'player_ratings': {'ranged_crit_rating': 280},
                 'rating_bonus': {'rating': 9, 'expected_pct': 20.0, 'tolerance': 0.01}}
        _, [expectation] = self.built(rated)
        label = expectation.model['rating_bonus']['label']

        def judged(bonus):
            runs = []
            for index in range(rated['parts']):
                fake = counted_run(expectation, {'unlearned': (10, 0), 'treatment': (900, 180 + (6 if index % 2
                                                                                                else -6))})
                fake.values[label] = bonus
                runs.append(fake)
            return POOLED_JUDGE(base_verdict(expectation), runs, expectation.model).status

        self.assertEqual(judged(20.000002), 'ok')
        self.assertEqual(judged(10.0), 'unmeasured')

    def test_refused_rating_inputs(self):
        for changes in ({'player_ratings': {'haste_rating': 10}}, {'player_ratings': {'ranged_crit_rating': -1}},
                        {'rating_bonus': {'rating': 9, 'expected_pct': 20.0, 'tolerance': 0.01}},
                        {'player_ratings': {'ranged_crit_rating': 280},
                         'rating_bonus': {'rating': 25, 'expected_pct': 20.0, 'tolerance': 0.01}},
                        {'player_ratings': {'ranged_crit_rating': 280},
                         'rating_bonus': {'rating': 9, 'expected_pct': 20.0}}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.built(TICK, **changes)

    def test_events_per_proc_divide_the_events(self):
        verdict = self.pooled({**HEAL, 'events_per_proc': 2}, {'unlearned': (10, 0), 'treatment': (1000, 160)},
                              spread=4)
        self.assertEqual(verdict.status, 'ok')


HASTE = {'spell': 3045, 'stacks': 1, 'source': 'Rapid Fire ranged haste set per attempt', 'effect': 0, 'amount': 15}
TIMED = {'hand': 2, 'expected_ms': 950.0, 'tolerance_ms': 10.0}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class FlatChanceAttemptHasteTests(unittest.TestCase):
    def built(self, entry, **changes):
        return behaviour_scenario(CLASS_FILE, {**entry, **changes})

    def test_an_attempt_aura_amount_is_set_with_its_effect_before_every_trigger(self):
        scenario, [expectation] = self.built(TICK, attempt_auras=[RESIST, HASTE])
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        hastes = [index for index, step in enumerate(steps) if step['action'] == 'set_aura' and step['spell'] == 3045]
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == HEX]
        self.assertEqual(len(hastes), len(casts))
        self.assertEqual({(steps[index]['effect'], steps[index]['amount']) for index in hastes}, {(0, 15)})
        self.assertTrue(all(haste < cast for haste, cast in zip(hastes, casts)))
        self.assertIn('3045 (1 stack) with effect 0 amount 15 set by harness set_aura', expectation.model['fixtures'])
        resists = [step for step in steps if step['action'] == 'set_aura' and step['spell'] == RESIST['spell']]
        self.assertTrue(resists and all('effect' not in step and 'amount' not in step for step in resists))

    def test_an_entry_without_amounts_or_attack_time_is_unchanged(self):
        scenario, [expectation] = self.built(TICK)
        self.assertNotIn('attack_time', expectation.model)
        self.assertFalse([step for step in scenario['steps'] if step.get('metric') == 'attack_time_ms'])
        self.assertNotIn('amount', expectation.model['fixtures'])

    def test_the_attack_time_is_read_on_every_stream_after_the_treatment_arm(self):
        scenario, [expectation] = self.built(TICK_STREAMS, attempt_auras=[RESIST, HASTE], attack_time=TIMED)
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        reads = [index for index, step in enumerate(steps) if step.get('metric') == 'attack_time_ms']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == HEX]
        self.assertEqual(len(reads), TICK_STREAMS['streams'])
        self.assertLess(casts[-1], reads[0])
        self.assertEqual({steps[index]['hand'] for index in reads}, {2})
        self.assertEqual(len(set(steps[index]['actor'] for index in reads)), TICK_STREAMS['streams'])
        self.assertEqual([steps[index]['label'] for index in reads], expectation.model['attack_time']['labels'])
        self.assertIn('attack time of hand 2 is read at the end of the treatment arm', scenario['contract'])

    def test_an_attack_time_off_its_statement_or_missing_is_unmeasured(self):
        timed = {**TICK, 'attempt_auras': [RESIST, HASTE], 'attack_time': TIMED}
        _, [expectation] = self.built(timed)
        labels = expectation.model['attack_time']['labels']

        def judged(read):
            runs = []
            for index in range(timed['parts']):
                fake = counted_run(expectation, {'unlearned': (10, 0), 'treatment': (900, 180 + (6 if index % 2
                                                                                                else -6))})
                if read is not None:
                    fake.values.update({label: read for label in labels})
                runs.append(fake)
            return POOLED_JUDGE(base_verdict(expectation), runs, expectation.model)

        held = judged(955.0)
        self.assertEqual(held.status, 'ok')
        self.assertIn('attack time of hand 2 held at 950 ms within 10 in every part', held.explanation)
        for read in (1200.0, None):
            with self.subTest(read=read):
                self.assertEqual(judged(read).status, 'unmeasured')

    def test_mutant_an_unhasted_period_reads_as_another_arm(self):
        timed = {**TICK, 'attempt_auras': [RESIST, HASTE], 'attack_time': {**TIMED, 'expected_ms': 1050.0}}
        _, [expectation] = self.built(timed)
        fake = counted_run(expectation, {'unlearned': (10, 0), 'treatment': (900, 180)})
        fake.values.update({label: 950.0 for label in expectation.model['attack_time']['labels']})
        verdict = POOLED_JUDGE(base_verdict(expectation), [fake], expectation.model)
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn('reads 950 ms', verdict.explanation)

    def test_refused_haste_inputs(self):
        for changes in ({'attempt_auras': [{**HASTE, 'amount': None}]},
                        {'attempt_auras': [{key: value for key, value in HASTE.items() if key != 'amount'}]},
                        {'attempt_auras': [{**HASTE, 'effect': 3}]}, {'attempt_auras': [{**HASTE, 'extra': 1}]},
                        {'attack_time': {**TIMED, 'hand': 3}}, {'attack_time': {'hand': 2, 'expected_ms': 950.0}},
                        {'attack_time': {**TIMED, 'tolerance_ms': 0}}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.built(TICK, **changes)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class FlatChanceOutOfCombatControlTests(unittest.TestCase):
    def built(self, entry, **changes):
        return behaviour_scenario(CLASS_FILE, {**entry, **changes})

    def pooled(self, entry, counts: dict):
        _, [expectation] = self.built(entry)
        runs = [counted_run(expectation, counts) for _ in range(entry['parts'])]
        return POOLED_JUDGE(base_verdict(expectation), runs, expectation.model)

    def test_the_talent_comes_first_and_every_control_cast_follows_a_combat_stop(self):
        scenario, [expectation] = self.built(TICK, out_of_combat_control=True)
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast']
        learn = next(index for index, step in enumerate(steps) if step['action'] == 'learn' and step['spell'] == 503707)
        self.assertLess(learn, casts[0])
        stops = [index for index, step in enumerate(steps) if step['action'] == 'command']
        self.assertEqual(len(stops), 10)
        self.assertEqual({steps[index]['command'] for index in stops}, {'.combatstop'})
        self.assertTrue(all(stop < cast for stop, cast in zip(stops, casts[:10])))
        self.assertTrue(all(stops[index] > casts[index - 1] for index in range(1, 10)))
        self.assertLess(stops[-1], casts[10])
        guards = [steps[index + 1] for index in stops]
        self.assertEqual({(step['action'], step['metric'], step['equals']) for step in guards},
                         {('assert', 'combat', 0)})
        self.assertEqual({player['security'] for player in scenario['players']}, {2})
        self.assertEqual(expectation.model['control'], 'out_of_combat')
        self.assertEqual(expectation.model['arms'][0]['name'], 'out_of_combat')
        self.assertIn('out_of_combat_control', scenario['contract'])

    def test_without_the_option_the_scenario_has_no_combat_stop_or_security(self):
        scenario, [expectation] = self.built(TICK)
        self.assertFalse(any(step['action'] == 'command' for step in scenario['steps']))
        self.assertFalse(any('security' in player for player in scenario['players']))
        self.assertNotIn('control', expectation.model)
        self.assertNotIn('out_of_combat_control', scenario['contract'])

    def test_every_stream_caster_leaves_combat_and_holds_the_command_security(self):
        scenario, _ = self.built(TICK_STREAMS, out_of_combat_control=True)
        run.validate(scenario, run.SIMULATED_CLOCK)
        stops = [step['actor'] for step in scenario['steps'] if step['action'] == 'command']
        casters = [player['id'] for player in scenario['players']]
        self.assertEqual(sorted(stops), sorted(casters * 2))
        self.assertTrue(all(player['security'] == 2 for player in scenario['players']))

    def test_a_held_out_of_combat_control_is_a_condition_contrast(self):
        verdict = self.pooled({**TICK, 'out_of_combat_control': True},
                              {'out_of_combat': (10, 0), 'treatment': (900, 180)})
        self.assertEqual(verdict.status, 'ok')
        self.assertEqual(verdict.detail['contrast'], 'condition')

    def test_mutant_a_proc_out_of_combat_alerts(self):
        verdict = self.pooled({**TICK, 'out_of_combat_control': True},
                              {'out_of_combat': (10, 2), 'treatment': (900, 180)})
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('out_of_combat: 42 events', verdict.explanation)
        self.assertNotIn('contrast', verdict.detail)

    def test_a_non_boolean_option_is_refused(self):
        for value in ('yes', 1, None):
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, 'out_of_combat_control is a boolean'):
                self.built(TICK, out_of_combat_control=value)


MELEE_TRIAL = {'metric': 'pet_melee_hits', 'entry': WARD_ENTRY}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class FlatChanceCreatureMeleeTrialTests(unittest.TestCase):
    def built(self, entry, **changes):
        return behaviour_scenario(CLASS_FILE, {**entry, **changes})

    def pooled(self, counts: dict):
        _, [expectation] = self.built(CREATURE, trial=MELEE_TRIAL)
        runs = [counted_run(expectation, counts) for _ in range(CREATURE['parts'])]
        return POOLED_JUDGE(base_verdict(expectation), runs, expectation.model)

    def test_a_creature_melee_count_is_read_by_entry_without_a_spell(self):
        for metric in ('pet_melee_hits', 'pet_melee_swings'):
            with self.subTest(metric=metric):
                scenario, [expectation] = self.built(CREATURE, trial={'metric': metric, 'entry': WARD_ENTRY})
                run.validate(scenario, run.SIMULATED_CLOCK)
                reads = [step for step in scenario['steps'] if step.get('metric') == metric]
                self.assertEqual(len(reads), 2 * 53)
                self.assertTrue(all(step['entry'] == WARD_ENTRY and 'spell' not in step for step in reads))
                self.assertEqual(expectation.model['trial'], metric)

    def test_a_creature_melee_count_with_a_spell_or_without_its_entry_is_refused(self):
        for trial in ({**MELEE_TRIAL, 'spell': ATTACK}, {'metric': 'pet_melee_hits'},
                      {'metric': 'pet_melee_crits', 'entry': WARD_ENTRY}):
            with self.subTest(trial=trial), self.assertRaises(ValueError):
                self.built(CREATURE, trial=trial)

    def test_the_stated_rate_per_creature_hit_passes(self):
        self.assertEqual(self.pooled({'unlearned': (27, 0), 'treatment': (1404, 281)}).status, 'ok')

    def test_mutant_a_proc_rolled_twice_per_creature_hit_alerts(self):
        self.assertEqual(self.pooled({'unlearned': (27, 0), 'treatment': (1404, 505)}).status, 'alert')


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class FlatChanceAdditiveMetricsTests(unittest.TestCase):
    def built(self, entry, **changes):
        return behaviour_scenario(CLASS_FILE, {**entry, **changes})

    def test_an_event_can_count_energize_and_spell_charges_per_cycle(self):
        energize, [exp_e] = self.built(TICK, event={'metric': 'spell_energize_count', 'spell': SPIRIT})
        run.validate(energize, run.SIMULATED_CLOCK)
        reads = [step for step in energize['steps'] if step.get('metric') == 'spell_energize_count']
        self.assertEqual(len(reads), 4)
        self.assertTrue(all(step['spell'] == SPIRIT for step in reads))
        self.assertEqual(exp_e.model['event'], 'spell_energize_count')

        charge_entry = {**TICK_STREAMS, 'streams': 4, 'cycles': 60, 'unlearned_cycles': 2, 'parts': 80,
                        'learn': [504342],
                        'setup': {'spell': 504342, 'target': 'caster', 'power': 1500, 'every': 1,
                                  'restore_charges': True},
                        'layout': [{'do': 'setup', 'wait_ms': 1900}, {'do': 'start'},
                                   {'do': 'trigger', 'wait_ms': 1600}, {'do': 'end'}],
                        'stop_trigger_aura': False,
                        'trial': {'metric': 'spell_cast_count', 'spell': HEX},
                        'event': {'metric': 'spell_charges', 'spell': 504342}}
        scenario, [exp_c] = self.built(charge_entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        pool_reads = [step for step in scenario['steps']
                      if step.get('metric') == 'spell_charges' and 'charge pool' in step.get('label', '')]
        self.assertEqual(len(pool_reads), 4)
        cycle_reads = [step for step in scenario['steps']
                       if step.get('metric') == 'spell_charges' and 'charge pool' not in step.get('label', '')]
        self.assertEqual(len(cycle_reads), 4 * 62 * 2)
        restores = [step for step in scenario['steps'] if step['action'] == 'restore_charges']
        self.assertEqual(len(restores), 4 * (1 + 62))
        self.assertEqual(exp_c.model['event'], 'spell_charges')
        self.assertIn('charge_pool', exp_c.model)
        with self.assertRaisesRegex(ValueError, 'spell_charges events are read per cycle'):
            self.built(TICK, event={'metric': 'spell_charges', 'spell': 504342})
        for bad in ({'metric': 'server_packets', 'opcode': 2501},
                    {'metric': 'spell_charges', 'spell': 504342, 'target': 'dummy'},
                    {'metric': 'spell_charges', 'spell': 504342, 'entry': WARD_ENTRY},
                    {'metric': 'spell_charges', 'spell': 504342, 'extra': 1}):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                self.built(charge_entry, event=bad)

    def test_spell_charges_judge_rejects_unspent_pool_consume_and_noop(self):
        charge_entry = {**TICK_STREAMS, 'streams': 2, 'cycles': 60, 'unlearned_cycles': 1, 'parts': 160,
                        'learn': [504342],
                        'setup': {'spell': 504342, 'target': 'caster', 'power': 1500, 'every': 1,
                                  'restore_charges': True},
                        'layout': [{'do': 'setup', 'wait_ms': 1900}, {'do': 'start'},
                                   {'do': 'trigger', 'wait_ms': 1600}, {'do': 'end'}],
                        'stop_trigger_aura': False,
                        'trial': {'metric': 'spell_cast_count', 'spell': HEX},
                        'event': {'metric': 'spell_charges', 'spell': 504342}}
        _, [exp] = self.built(charge_entry)

        def make_run(proc_count: int, start_charge: float = 1.0, consume_first: bool = False):
            values = {label: 2.0 for label in exp.model['charge_pool']['labels']}
            for item in exp.model.get('isolation', []):
                values[item['label']] = (item['min'] + item['max']) / 2
            trials = 0.0
            for arm in exp.model['arms']:
                procs_left = proc_count if arm['role'] == 'treatment' else 0
                for idx, seg in enumerate(arm['segments']):
                    values[seg['start trials']] = trials
                    trials += 1.0
                    values[seg['end trials']] = trials
                    values[seg['start events']] = start_charge
                    if consume_first and arm['role'] == 'treatment' and idx == 0:
                        values[seg['end events']] = start_charge - 1.0
                    elif procs_left > 0:
                        values[seg['end events']] = start_charge + 1.0
                        procs_left -= 1
                    else:
                        values[seg['end events']] = start_charge
            return FakeRun(values)

        ok_runs = [make_run(24 + (1 if i % 2 else -1)) for i in range(160)]
        self.assertEqual(POOLED_JUDGE(base_verdict(exp), ok_runs, exp.model).status, 'ok')
        noop_runs = [make_run(0) for _ in range(160)]
        self.assertEqual(POOLED_JUDGE(base_verdict(exp), noop_runs, exp.model).status, 'alert')
        full_pool = [make_run(0, start_charge=2.0)]
        self.assertEqual(POOLED_JUDGE(base_verdict(exp), full_pool, exp.model).status, 'unmeasured')
        consumed = [make_run(24, consume_first=True)]
        self.assertEqual(POOLED_JUDGE(base_verdict(exp), consumed, exp.model).status, 'alert')

    def test_per_cycle_aura_event_setup_auras_verify_stop_critical_and_validation(self):
        entry = {**TICK_STREAMS, 'streams': 4, 'cycles': 60, 'unlearned_cycles': 2, 'parts': 80,
                 'attempt_auras': [],
                 'setup': {'spell': HEX, 'target': 'dummy', 'power': 1400, 'every': 1,
                           'auras': [RESIST], 'stop_aura': True, 'verify_aura': True},
                 'layout': [{'do': 'start'}, {'do': 'setup', 'wait_ms': 1600},
                            {'do': 'trigger', 'wait_ms': 1600}, {'do': 'end'}],
                 'stop_trigger_aura': False,
                 'player_ratings': {'spell_crit_rating': 2800, 'spell_hit_rating': 1600},
                 'trial': {'metric': 'spell_damage_count', 'spell': HEX, 'target': 'dummy', 'critical': True},
                 'event': {'metric': 'aura', 'spell': HEX, 'target': 'dummy'}}
        scenario, [expectation] = self.built(entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        self.assertTrue(all(p.get('spell_crit_rating') == 2800 and p.get('spell_hit_rating') == 1600
                            for p in scenario['players']))
        self.assertIn('before every setup cast', scenario['contract'])
        self.assertNotIn('823764 (1 stack) set by harness set_aura before every trigger cast', scenario['contract'])
        aura_reads = [step for step in scenario['steps'] if step.get('metric') == 'aura']
        self.assertEqual(len(aura_reads), 4 * 62 * 3)
        self.assertTrue(all(step['actor'] == own_dummy(step['caster']) and step['spell'] == HEX
                            for step in aura_reads))
        trial_reads = [step for step in scenario['steps']
                       if step.get('metric') == 'spell_damage_count' and step.get('critical') is True]
        self.assertEqual(len(trial_reads), 4 * 62 * 2)
        clears = [step for step in scenario['steps']
                  if step['action'] == 'set_aura' and step['spell'] == HEX and step['stacks'] == 0]
        self.assertEqual(len(clears), 4 * 62)
        self.assertEqual(expectation.model['event'], 'aura')
        self.assertEqual(len(expectation.model['arms'][0]['setup_auras']), 8)
        self.assertEqual(len(expectation.model['arms'][1]['setup_auras']), 240)
        with self.assertRaisesRegex(ValueError, 'aura events are read per cycle'):
            self.built(TICK, event={'metric': 'aura', 'spell': HEX, 'target': 'dummy'})
        with self.assertRaisesRegex(ValueError, 'critical events of spell_damage_count only'):
            self.built(TICK, trial={'metric': 'spell_cast_count', 'spell': HEX, 'critical': True})
        for bad_setup in (
            {'spell': HEX, 'target': 'dummy', 'power': 1400, 'every': 2, 'stop_aura': True},
            {'spell': HEX, 'target': 'dummy', 'power': 1400, 'every': 2, 'restore_charges': True},
            {'spell': HEX, 'target': 'dummy', 'power': 1400, 'every': 2, 'verify_aura': True},
            {'spell': HEX, 'target': 'dummy', 'power': 1400, 'every': 1, 'attempt_auras': [RESIST]},
        ):
            with self.subTest(bad_setup=bad_setup), self.assertRaises(ValueError):
                self.built(entry, setup=bad_setup)
        for bad_event in (
            {'metric': 'aura', 'spell': HEX, 'target': 'dummy', 'entry': WARD_ENTRY},
            {'metric': 'aura', 'spell': HEX, 'target': 'dummy', 'typo': 1},
            {'metric': 'spell_cast_count', 'spell': SPIRIT, 'entry': WARD_ENTRY},
        ):
            with self.subTest(bad_event=bad_event), self.assertRaises(ValueError):
                self.built(entry, event=bad_event)

    def test_aura_event_judge_requires_start_zero_nonnegative_segment_and_setup_aura(self):
        entry = {**TICK_STREAMS, 'streams': 2, 'cycles': 60, 'unlearned_cycles': 1, 'parts': 160,
                 'setup': {'spell': HEX, 'target': 'dummy', 'power': 1400, 'every': 1,
                           'auras': [RESIST], 'stop_aura': True, 'verify_aura': True},
                 'layout': [{'do': 'start'}, {'do': 'setup', 'wait_ms': 1600},
                            {'do': 'trigger', 'wait_ms': 1600}, {'do': 'end'}],
                 'stop_trigger_aura': False,
                 'trial': {'metric': 'spell_damage_count', 'spell': HEX, 'target': 'dummy', 'critical': True},
                 'event': {'metric': 'aura', 'spell': HEX, 'target': 'dummy'}}
        _, [exp] = self.built(entry)

        def base_values():
            values = {item['label']: (item['min'] + item['max']) / 2 for item in exp.model.get('isolation', [])}
            trials = 0.0
            for arm in exp.model['arms']:
                for label in arm['setup_auras']:
                    values[label] = 1.0
                for seg in arm['segments']:
                    values[seg['start trials']] = trials
                    trials += 1.0
                    values[seg['end trials']] = trials
                    values[seg['start events']] = 0.0
                    values[seg['end events']] = 0.0
            return values

        leaked = base_values()
        seg0 = exp.model['arms'][1]['segments'][0]
        seg1 = exp.model['arms'][1]['segments'][1]
        leaked[seg0['start events']] = 1.0
        leaked[seg0['end events']] = 1.0
        self.assertEqual(flat_chance_verdict(base_verdict(exp), FakeRun(leaked), exp.model).status, 'unmeasured')

        cancelled = base_values()
        cancelled[seg0['start events']] = 1.0
        cancelled[seg0['end events']] = 0.0
        cancelled[seg1['start events']] = 0.0
        cancelled[seg1['end events']] = 1.0
        self.assertEqual(flat_chance_verdict(base_verdict(exp), FakeRun(cancelled), exp.model).status, 'unmeasured')

        negative_end = base_values()
        negative_end[seg0['end events']] = -1.0
        self.assertEqual(flat_chance_verdict(base_verdict(exp), FakeRun(negative_end), exp.model).status, 'unmeasured')

        bad_setup = base_values()
        bad_setup[exp.model['arms'][0]['setup_auras'][0]] = 0.0
        self.assertEqual(flat_chance_verdict(base_verdict(exp), FakeRun(bad_setup), exp.model).status, 'unmeasured')


if __name__ == '__main__':
    unittest.main()
