import unittest

from behaviours import LEARNED_CONTRAST, behaviour_scenario
from compare import CONTRAST
from kinds.flat_chance_rate import POOLED_JUDGE, flat_chance_verdict
from kinds.stack_chance_rate import STREAM_LOCATION, arm_trials_needed
from profile import DBC_DIR, load_class_file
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
        self.assertIn(', no group,', scenario['contract'])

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

    def test_streams_keep_the_class_and_entry_ratings_on_every_caster(self):
        rated_class = {**CLASS_FILE, 'ratings': {'spell_hit_rating': 10000}}
        entry = {**TICK_STREAMS, 'player_ratings': {'ranged_crit_rating': 280}}
        scenario, _ = behaviour_scenario(rated_class, entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        self.assertEqual([(player['id'], player['spell_hit_rating'], player['ranged_crit_rating'])
                          for player in scenario['players']],
                         [(caster, 10000, 280) for caster in ['caster'] + [f'caster{index}' for index in range(1, 8)]])
        single, _ = behaviour_scenario(rated_class, {**TICK, 'player_ratings': {'ranged_crit_rating': 280}})
        self.assertEqual([{**player, 'id': 'caster'} for player in scenario['players']],
                         single['players'] * TICK_STREAMS['streams'])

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
        with self.assertRaisesRegex(ValueError, 'critical is a boolean filter'):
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


VOLT = 501409
FORKED_LIGHTNING = 582304
LIGHTNING_ROD = {
    'spell': 300609, 'name': 'Lightning Rod (Volt spread rate)', 'kind': 'flat_chance_rate', 'variant': 'spread_rate',
    'label_suffix': 'spread_rate',
    'quote': 'Damage dealt by Forked Lightning now has a $h% chance to spread an active Volt on your target to each '
             'affected enemy.', 'chance_pct': 15, 'learn': [VOLT], 'trigger_spell': FORKED_LIGHTNING,
    'cast_power': 1535, 'dummy_distance': 8, 'attempt_auras': [RESIST],
    'setup': {'spell': VOLT, 'target': 'dummy', 'power': 1535, 'every': 1, 'stop_aura': True, 'verify_aura': True},
    'layout': [{'do': 'start'}, {'do': 'setup', 'wait_ms': 1600}, {'do': 'trigger', 'wait_ms': 2300},
               {'do': 'end'}],
    'trial': {'metric': 'spell_damage_count', 'spell': FORKED_LIGHTNING, 'target': 'dummy'},
    'event': {'metric': 'aura', 'spell': VOLT, 'target': 'spare'},
    'spare': {'gap_yd': 3, 'radius_yd': 8, 'source': 'SpellRadius 14 of Lightning Rod 300928 effect 0'},
    'cycles': 84, 'unlearned_cycles': 2, 'trials_per_cycle': 1, 'parts': 27, 'streams': 6,
    'isolation': {'reach_yd': 10, 'source': 'Forked Lightning chain jump 10 yd (magic default)'}}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class FlatChanceSpareTests(unittest.TestCase):
    def test_every_stream_reads_and_clears_the_event_aura_on_its_own_spare(self):
        scenario, [expectation] = behaviour_scenario(CLASS_FILE, LIGHTNING_ROD)
        run.validate(scenario, run.SIMULATED_CLOCK)
        spares = [creature for creature in scenario['creatures'] if creature['id'].startswith('spare')]
        dummies = {creature['id']: creature for creature in scenario['creatures']
                   if creature['id'].startswith('dummy')}
        self.assertEqual([creature['id'] for creature in spares], ['spare'] + [f'spare{i}' for i in range(1, 6)])
        for index, spare in enumerate(spares):
            dummy = dummies['dummy' if index == 0 else f'dummy{index}']
            self.assertEqual(spare['owner'], dummy['owner'])
            self.assertEqual((spare['dx'], spare['dy']), (dummy['distance'] - 3, 0))
        cycles = 86
        reads = [step for step in scenario['steps'] if step.get('metric') == 'aura' and step['spell'] == VOLT
                 and step['actor'].startswith('spare')]
        self.assertEqual(len(reads), 6 * cycles * 2)
        self.assertTrue(all(step['caster'] == step['actor'].replace('spare', 'caster') for step in reads))
        clears = [step for step in scenario['steps'] if step['action'] == 'set_aura' and step['stacks'] == 0
                  and step.get('target', '').startswith('spare')]
        self.assertEqual(len(clears), 6 * cycles)
        placed = [step for step in scenario['steps'] if step['action'] == 'assert'
                  and step['label'].endswith('caster to spare distance')]
        self.assertEqual(len(placed), 6)
        self.assertTrue(all(step['min'] <= 8.544 <= step['max'] for step in placed))
        crossing = [step for step in scenario['steps'] if step['action'] == 'assert' and ' spare ' in step['label']
                    and step['metric'] == 'spell_damage_count']
        self.assertEqual(len(crossing), 6 * 5 * len({step['spell'] for step in crossing}))
        self.assertEqual(expectation.model['spare'], {'gap_yd': 3.0, 'radius_yd': 8.0})
        self.assertIn('spare', scenario['contract'])

    def test_a_single_stream_spare_stands_between_the_caster_and_its_dummy(self):
        entry = {key: value for key, value in LIGHTNING_ROD.items() if key not in ('streams', 'isolation')}
        scenario, _ = behaviour_scenario(CLASS_FILE, {**entry, 'cycles': 500})
        spare = next(creature for creature in scenario['creatures'] if creature['id'] == 'spare')
        self.assertEqual((spare['dx'], spare['dy']), (5, 0))
        placed = [step for step in scenario['steps'] if step.get('label', '').endswith('caster to spare distance')]
        self.assertEqual([(step['min'], step['max']) for step in placed], [(4.5, 5.5)])

    def test_a_leaked_spare_copy_at_a_cycle_start_is_unmeasured(self):
        _, [expectation] = behaviour_scenario(CLASS_FILE, LIGHTNING_ROD)
        values = {item['label']: (item['min'] + item['max']) / 2 for item in expectation.model['isolation']}
        trials = 0.0
        for arm in expectation.model['arms']:
            for label in arm['setup_auras']:
                values[label] = 1.0
            for segment in arm['segments']:
                values[segment['start trials']], values[segment['end trials']] = trials, trials + 1
                values[segment['start events']], values[segment['end events']] = 0.0, 0.0
                trials += 1
        leaked = dict(values)
        segment = expectation.model['arms'][1]['segments'][0]
        leaked[segment['start events']] = leaked[segment['end events']] = 1.0
        self.assertEqual(flat_chance_verdict(base_verdict(expectation), FakeRun(leaked), expectation.model).status,
                         'unmeasured')

    def test_refused_spare_inputs(self):
        for changes in ({'spare': {'gap_yd': 8, 'radius_yd': 8, 'source': 'x'}},
                        {'spare': {'gap_yd': 3, 'radius_yd': 8}},
                        {'spare': None},
                        {'event': {'metric': 'aura', 'spell': VOLT, 'target': 'dummy'}},
                        {'event': {'metric': 'spell_cast_count', 'spell': VOLT, 'target': 'spare'}},
                        {'streams': 7}):
            entry = {key: value for key, value in {**LIGHTNING_ROD, **changes}.items() if value is not None}
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(CLASS_FILE, entry)


TRUESHOT = 520590
STAR_GUIDED_ARROWS = {
    'spell': 524642, 'name': 'Star-Guided Arrows (Trueshot charge rate)', 'kind': 'flat_chance_rate',
    'label_suffix': 'trueshot_charge_rate', 'quote': 'chance to refresh a charge of Trueshot', 'chance_pct': 25,
    'trigger_spell': 804469, 'trigger_target': 'dummy', 'dummy_distance': 20, 'learn': [302569],
    'setup': {'spell': 302569, 'target': 'dummy', 'power': 2000, 'every': 1},
    'layout': [{'do': 'charges', 'wait_ms': 0}, {'do': 'start'}, {'do': 'setup', 'wait_ms': 2300},
               {'do': 'trigger', 'wait_ms': 4500}, {'do': 'end'}],
    'charge_slots': {'spell': TRUESHOT, 'spend': 1, 'power': 2000},
    'trial': {'metric': 'spell_damage_count', 'spell': 804995, 'target': 'dummy'},
    'event': {'metric': 'spell_charges', 'spell': TRUESHOT},
    'cycles': 300, 'unlearned_cycles': 50, 'trials_per_cycle': 1, 'parts': 1, 'pilot': True}


def charged_run(expectation, per_cycle: dict) -> FakeRun:
    values = {}
    for arm in expectation.model['arms']:
        for index, segment in enumerate(arm['segments']):
            start, trials, restored = per_cycle.get((arm['name'], index), (1, 1, 0))
            values.update({segment['start trials']: 10.0 * index, segment['end trials']: 10.0 * index + trials,
                           segment['start events']: start, segment['end events']: start + restored})
    return FakeRun(values)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class FlatChanceChargeSlotTests(unittest.TestCase):
    def built(self, **changes):
        return behaviour_scenario(load_class_file(26), {**STAR_GUIDED_ARROWS, **changes})

    def judged(self, per_cycle: dict):
        _, [expectation] = self.built()
        return flat_chance_verdict(base_verdict(expectation), charged_run(expectation, per_cycle), expectation.model)

    def test_each_cycle_restores_spends_and_reads_the_charges_around_its_trials(self):
        scenario, [expectation] = self.built()
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        restore = next(index for index, step in enumerate(steps) if step['action'] == 'restore_charges')
        self.assertEqual(steps[restore:restore + 7], [
            {'action': 'restore_charges', 'actor': 'caster', 'spell': TRUESHOT},
            {'action': 'set_power', 'actor': 'caster', 'power': 0, 'value': 2000},
            {'action': 'cast', 'actor': 'caster', 'spell': TRUESHOT, 'target': 'dummy'},
            {'action': 'wait', 'label': 'charge', 'ms': 2400},
            {'action': 'wait', 'label': 'charges', 'ms': 0},
            {**steps[restore + 5], 'label': '524642 behaviour_metric_delta trueshot_charge_rate unlearned c0 start '
                                            'trials'},
            {**steps[restore + 6], 'label': '524642 behaviour_metric_delta trueshot_charge_rate unlearned c0 start '
                                            'events', 'metric': 'spell_charges', 'spell': TRUESHOT}])
        self.assertEqual(sum(1 for step in steps if step['action'] == 'restore_charges'), 350)
        learned = [step['spell'] for step in steps if step['action'] == 'learn']
        self.assertLess(learned.index(TRUESHOT), learned.index(524642))
        self.assertEqual(expectation.model['charges'], {'spell': TRUESHOT, 'maximum': 2, 'spend': 1})
        self.assertIn('18000 ms recovery', scenario['contract'])

    def test_charge_target_auras_put_a_star_on_the_dummy_before_each_spending_cast(self):
        slots = {**STAR_GUIDED_ARROWS['charge_slots'], 'target_auras': [[804378, 1]]}
        scenario, [expectation] = self.built(charge_slots=slots)
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        star = {'action': 'set_aura', 'actor': 'caster', 'spell': 804378, 'stacks': 1, 'target': 'dummy',
                'caster': 'caster'}
        spends = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == TRUESHOT]
        self.assertEqual(len(spends), 350)
        self.assertTrue(all(steps[index - 1] == star for index in spends))
        self.assertEqual(sum(1 for step in steps if step == star), 350)
        self.assertIn('before each spending cast the caster sets [[804378, 1]] (spell, stacks) on the dummy',
                      scenario['contract'])
        plain, [plain_expectation] = self.built()
        self.assertEqual(plain['steps'], [step for step in steps if step != star])
        self.assertEqual(plain_expectation, expectation)

    def test_mutant_without_charge_target_auras_the_spend_finds_no_star_set(self):
        scenario, _ = self.built()
        self.assertFalse([step for step in scenario['steps']
                          if step['action'] == 'set_aura' and step.get('spell') == 804378])
        self.assertNotIn('before each spending cast', scenario['contract'])

    def test_malformed_charge_target_auras_are_refused(self):
        for raw in ([804378], [[804378, 0]], [[804378, True]], 'star', [[804378, 1, 2]]):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                self.built(charge_slots={**STAR_GUIDED_ARROWS['charge_slots'], 'target_auras': raw})

    def test_an_entry_without_charge_slots_has_no_charge_step(self):
        scenario, [expectation] = behaviour_scenario(CLASS_FILE, TICK)
        self.assertFalse([step for step in scenario['steps'] if step['action'] == 'restore_charges'])
        self.assertNotIn('charges', expectation.model)

    def test_refused_charge_inputs(self):
        layout = STAR_GUIDED_ARROWS['layout']
        refused = {
            'no charge step': {'layout': layout[1:]},
            'charge step without slots': {'charge_slots': None},
            'another event': {'event': {'metric': 'spell_cast_count', 'spell': TRUESHOT}},
            'another spell': {'event': {'metric': 'spell_charges', 'spell': 302569}},
            'after the start read': {'layout': [layout[1], layout[0], *layout[2:]]},
            'more trials than slots': {'trials_per_cycle': 2},
            'malformed': {'charge_slots': {'spell': TRUESHOT, 'spend': 0}},
            'over the maximum': {'charge_slots': {'spell': TRUESHOT, 'spend': 3}, 'trials_per_cycle': 3},
            'past the recovery': {'layout': [*layout[:3], {'do': 'trigger', 'wait_ms': 13300}, layout[4]]},
            'no native charges': {'charge_slots': {'spell': 302569, 'spend': 1},
                                  'event': {'metric': 'spell_charges', 'spell': 302569}},
        }
        for why, changes in refused.items():
            entry = {key: value for key, value in {**STAR_GUIDED_ARROWS, **changes}.items() if value is not None}
            with self.subTest(why), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(26), entry)

    def test_a_start_read_off_the_spent_charges_is_unmeasured(self):
        verdict = self.judged({('treatment', 3): (2, 1, 0)})
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn('not the 1 left after the spent charges', verdict.explanation)

    def test_more_trials_than_open_slots_is_unmeasured(self):
        verdict = self.judged({('treatment', 3): (1, 2, 1)})
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn('capping risk', verdict.explanation)

    def test_mutant_a_restore_without_a_trial_alerts(self):
        verdict = self.judged({('treatment', 3): (1, 0, 1)})
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('leaked into the window', verdict.explanation)

    def test_held_windows_reach_the_rate_judge(self):
        restored = {('treatment', index): (1, 1, 1) for index in range(0, 300, 4)}
        verdict = self.judged(restored)
        self.assertEqual([arm['procs'] for arm in verdict.detail['arms']], [0, 75])
        self.assertEqual([arm['trials'] for arm in verdict.detail['arms']], [50, 300])



OWN_TRIALS = {
    **{key: value for key, value in STAR_GUIDED_ARROWS.items() if key not in ('setup', 'learn')},
    'trigger_spell': TRUESHOT, 'cast_power': 2000,
    'layout': [{'do': 'start'}, {'do': 'charges', 'wait_ms': 1500}, {'do': 'end'}],
    'charge_slots': {'spell': TRUESHOT, 'spend': 2, 'power': 2000, 'target_auras': [[804378, 1]], 'own_trials': True},
    'trials_per_cycle': 2}


def own_trials_run(expectation, per_cycle: dict) -> FakeRun:
    values = {}
    for arm in expectation.model['arms']:
        for index, segment in enumerate(arm['segments']):
            start, trials, restored = per_cycle.get((arm['name'], index), (2, 2, 0))
            values.update({segment['start trials']: 10.0 * index, segment['end trials']: 10.0 * index + trials,
                           segment['start events']: start, segment['end events']: start - 2 + restored})
    return FakeRun(values)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class FlatChanceOwnTrialsTests(unittest.TestCase):
    def built(self, **changes):
        entry = {key: value for key, value in {**OWN_TRIALS, **changes}.items() if value is not None}
        return behaviour_scenario(load_class_file(26), entry)

    def judged(self, per_cycle: dict):
        _, [expectation] = self.built()
        return flat_chance_verdict(base_verdict(expectation), own_trials_run(expectation, per_cycle),
                                   expectation.model)

    def test_the_charges_are_restored_before_the_start_read_and_both_spends_fall_inside_the_window(self):
        scenario, [expectation] = self.built()
        steps = run.validate(scenario, run.SIMULATED_CLOCK)['steps']
        restore = next(index for index, step in enumerate(steps) if step['action'] == 'restore_charges')
        self.assertTrue(steps[restore + 1]['label'].endswith('unlearned c0 start trials'))
        self.assertTrue(steps[restore + 2]['label'].endswith('unlearned c0 start events'))
        end = next(index for index, step in enumerate(steps)
                   if step.get('label', '').endswith('unlearned c0 end trials'))
        spends = [step for step in steps[restore:end] if step['action'] == 'cast']
        self.assertEqual([step['spell'] for step in spends], [TRUESHOT, TRUESHOT])
        self.assertEqual(sum(1 for step in steps if step['action'] == 'restore_charges'), 350)
        self.assertEqual(expectation.model['charges'], {'spell': TRUESHOT, 'maximum': 2, 'spend': 2,
                                                         'own_trials': True})
        self.assertIn('their own hits are the trials', scenario['contract'])
        self.assertIn('a start read off 2, a refused spending cast', scenario['contract'])

    def test_seeded_restores_count_from_the_full_start_and_a_restore_without_a_trial_alerts(self):
        restored = {('treatment', index): (2, 2, 1) for index in range(0, 300, 2)}
        verdict = self.judged(restored)
        self.assertEqual([arm['procs'] for arm in verdict.detail['arms']], [0, 150])
        self.assertEqual([arm['trials'] for arm in verdict.detail['arms']], [100, 600])
        leaked = self.judged({('treatment', 3): (2, 2, 3)})
        self.assertEqual(leaked.status, 'alert')
        self.assertIn('leaked into the window', leaked.explanation)

    def test_a_start_read_below_the_maximum_is_unmeasured(self):
        verdict = self.judged({('treatment', 3): (1, 2, 0)})
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn('not the 2 restored before the spends', verdict.explanation)

    def test_a_refused_spend_is_unmeasured_where_its_kept_charge_read_as_a_restore(self):
        _, [expectation] = self.built()
        kept = {(arm, index): (2, 2, 1) for arm, cycles in (('unlearned', 50), ('treatment', 300))
                for index in range(cycles)}
        observed = own_trials_run(expectation, kept)
        self.assertEqual(flat_chance_verdict(base_verdict(expectation), observed, expectation.model).status, 'alert')
        observed.cast_failures = {TRUESHOT: [111] * 350}
        verdict = flat_chance_verdict(base_verdict(expectation), observed, expectation.model)
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn('350 spending cast(s) of 520590 refused (350 x SPELL_FAILED_TARGET_AURASTATE (111))',
                      verdict.explanation)
        clean = own_trials_run(expectation, {})
        clean.cast_failures = {TRUESHOT: [0, 0], 804469: [111]}
        self.assertNotEqual(flat_chance_verdict(base_verdict(expectation), clean, expectation.model).status,
                            'unmeasured')

    def test_mutant_without_own_trials_the_same_layout_is_refused_and_a_trigger_is_refused_with_it(self):
        slots = {key: value for key, value in OWN_TRIALS['charge_slots'].items() if key != 'own_trials'}
        with self.assertRaises(ValueError):
            self.built(charge_slots=slots)
        with self.assertRaises(ValueError):
            self.built(layout=[*OWN_TRIALS['layout'][:2], {'do': 'trigger', 'wait_ms': 2400},
                               OWN_TRIALS['layout'][2]])
        with self.assertRaises(ValueError):
            self.built(layout=[OWN_TRIALS['layout'][1], OWN_TRIALS['layout'][0], OWN_TRIALS['layout'][2]])
        with self.assertRaises(ValueError):
            self.built(charge_slots={**OWN_TRIALS['charge_slots'], 'own_trials': 1})


GLAIVE = 800506
BLADE = 805508
MANDATE = {
    'spell': 805439, 'name': "Shadowsong's Mandate (critical strikes trigger Warden's Blade 40% of the time)",
    'kind': 'flat_chance_rate', 'label_suffix': 'mandate_rate', 'pilot': True,
    'quote': 'your damaging critical strikes have a $h% chance to trigger', 'chance_pct': 40,
    'trigger_spell': GLAIVE, 'trigger_target': 'dummy', 'cast_wait_ms': 1400,
    'player_ratings': {'melee_crit_rating': 100000},
    'trial': {'metric': 'spell_damage_count', 'spell': GLAIVE, 'target': 'dummy', 'also_spells': [BLADE]},
    'event': {'metric': 'spell_cast_count', 'spell': BLADE},
    'cycles': 250, 'unlearned_cycles': 50, 'trials_per_cycle': 1, 'parts': 6,
    'setup': {'spell': 805439, 'target': 'caster', 'power': 2000, 'every': 1}, 'setup_wait_ms': 1500}


def summed_run(expectation, counts: dict, summed: bool = True) -> FakeRun:
    values = {}
    for arm in expectation.model['arms']:
        glaive, blade, events = counts[arm['name']]
        [segment] = arm['segments']
        values.update({segment['start trials']: 0.0, segment['end trials']: glaive,
                       segment['start events']: 0.0, segment['end events']: events})
        if summed:
            [start], [end] = segment['start also trials'], segment['end also trials']
            values.update({start: 0.0, end: blade})
    return FakeRun(values)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class FlatChanceSummedTrialTests(unittest.TestCase):
    def built(self, **changes):
        return behaviour_scenario(load_class_file(26), {**MANDATE, **changes})

    def pooled(self, counts: dict, summed: bool = True):
        _, [expectation] = self.built()
        runs = [summed_run(expectation, counts, summed) for _ in range(MANDATE['parts'])]
        return POOLED_JUDGE(base_verdict(expectation), runs, expectation.model)

    def test_each_edge_reads_the_trial_spell_then_each_summed_spell_then_the_events(self):
        scenario, [expectation] = self.built()
        run.validate(scenario, run.SIMULATED_CLOCK)
        reads = [step for step in scenario['steps'] if step.get('metric') in ('spell_damage_count', 'spell_cast_count')
                 and 'mandate_rate' in step.get('label', '')]
        self.assertEqual([(step['metric'], step['spell']) for step in reads], [
            ('spell_damage_count', GLAIVE), ('spell_damage_count', BLADE), ('spell_cast_count', BLADE)] * 4)
        self.assertTrue(all(step['target'] == 'dummy' for step in reads if step['metric'] == 'spell_damage_count'))
        segment = expectation.model['arms'][1]['segments'][0]
        self.assertEqual(segment['start also trials'], [f'{segment["start trials"]} {BLADE}'])
        self.assertEqual(segment['end also trials'], [f'{segment["end trials"]} {BLADE}'])
        self.assertEqual(expectation.model['trial_spells'], [GLAIVE, BLADE])
        self.assertIn(f'or of [{BLADE}] (summed trial read', scenario['contract'])

    def test_an_entry_without_also_spells_is_unchanged(self):
        scenario, [expectation] = self.built(trial={'metric': 'spell_damage_count', 'spell': GLAIVE,
                                                    'target': 'dummy'})
        self.assertNotIn('trial_spells', expectation.model)
        self.assertFalse([key for arm in expectation.model['arms'] for segment in arm['segments'] for key in segment
                          if 'also' in key])
        self.assertNotIn('summed trial read', scenario['contract'])
        self.assertFalse([step for step in scenario['steps'] if step.get('metric') == 'spell_damage_count'
                          and step.get('spell') == BLADE and 'isolation' not in step.get('label', '')])

    def test_refused_also_spells(self):
        trial = MANDATE['trial']
        refused = {
            'on the event': {'event': {**MANDATE['event'], 'also_spells': [GLAIVE]}},
            'another trial metric': {'trial': {'metric': 'spell_cast_count', 'spell': GLAIVE, 'also_spells': [BLADE]}},
            'empty': {'trial': {**trial, 'also_spells': []}},
            'the trial spell': {'trial': {**trial, 'also_spells': [GLAIVE]}},
            'twice': {'trial': {**trial, 'also_spells': [BLADE, BLADE]}},
            'not an id': {'trial': {**trial, 'also_spells': ['805508']}},
            'not a list': {'trial': {**trial, 'also_spells': BLADE}},
        }
        for why, changes in refused.items():
            with self.subTest(why), self.assertRaises(ValueError):
                self.built(**changes)
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(26), {**STAR_GUIDED_ARROWS, 'trial': {
                **STAR_GUIDED_ARROWS['trial'], 'also_spells': [BLADE]}})

    def test_the_stated_chance_over_every_landed_hit_passes(self):
        verdict = self.pooled({'unlearned': (50, 0, 0), 'treatment': (3000, 2000, 2000)})
        self.assertEqual(verdict.status, 'ok')
        self.assertEqual(verdict.detail['arms'][1]['trials'], 30000)

    def test_mutant_events_over_the_trigger_hits_alone_alert(self):
        verdict = self.pooled({'unlearned': (50, 0, 0), 'treatment': (3000, 0, 2000)})
        self.assertEqual(verdict.status, 'alert')

    def test_a_missing_summed_read_is_unmeasured(self):
        self.assertEqual(self.pooled({'unlearned': (50, 0, 0), 'treatment': (3000, 2000, 2000)}, summed=False).status,
                         'unmeasured')


HIGHEST_ORDER = {
    **{key: value for key, value in MANDATE.items() if key != 'player_ratings'},
    'spell': 680771, 'name': "Highest Order (Warden's Blade trigger chance +60%)", 'label_suffix': 'certain_rate',
    'quote': "and increases the chance to trigger Warden's Blade by $s2%.", 'chance_pct': 100, 'bonus_pct': 60,
    'talents': [805439, 680771], 'pilot': False, 'cycles': 400, 'unlearned_cycles': 90, 'trials_per_cycle': 0.6,
    'parts': 1,
    'trial': {**MANDATE['trial'], 'critical': True}}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class FlatChanceCertainTests(unittest.TestCase):
    def built(self, **changes):
        entry = {key: value for key, value in {**HIGHEST_ORDER, **changes}.items() if value is not None}
        return behaviour_scenario(load_class_file(26), entry)

    def judged(self, parts: list[tuple[float, float, float]]):
        _, [expectation] = self.built()
        runs = [summed_run(expectation, {'unlearned': (40, 10, 0), 'treatment': part}) for part in parts]
        return POOLED_JUDGE(base_verdict(expectation), runs, expectation.model)

    def test_every_trial_read_counts_critical_hits_and_the_arm_needs_215_trials(self):
        scenario, [expectation] = self.built()
        run.validate(scenario, run.SIMULATED_CLOCK)
        reads = [step for step in scenario['steps'] if 'certain_rate' in step.get('label', '')
                 and step.get('metric') in ('spell_damage_count', 'spell_cast_count')]
        self.assertEqual([(step['spell'], step.get('critical')) for step in reads],
                         [(GLAIVE, True), (BLADE, True), (BLADE, None)] * 4)
        treatment = expectation.model['arms'][1]
        self.assertEqual((treatment['expected'], treatment['certain_band'], treatment['minimum']), (1.0, 0.03, 215))
        self.assertNotIn('certain_band', expectation.model['arms'][0])
        self.assertIn('(critical hits only)', scenario['contract'])
        self.assertIn('a certain chance: every trial must produce its event', scenario['contract'])
        self.assertIn('must reach 0.9700, the G-19 band of the stated +60%', scenario['contract'])
        self.assertEqual([step['spell'] for step in scenario['steps'] if step['action'] == 'learn'][-2:],
                         [805439, 680771])

    def test_seeded_every_critical_trial_with_its_event_passes_and_the_fewest_trials_are_insufficient(self):
        verdict = self.judged([(150, 65, 215)])
        self.assertEqual(verdict.status, 'ok')
        self.assertGreaterEqual(verdict.low, 0.97)
        self.assertEqual(verdict.detail[CONTRAST], LEARNED_CONTRAST)
        self.assertEqual(self.judged([(150, 64, 214)]).status, 'insufficient_trials')

    def test_parts_pool_their_trials_into_one_wilson_interval(self):
        self.assertEqual(self.judged([(40, 20, 60)] * 4).status, 'ok')
        self.assertEqual(self.judged([(40, 20, 60)] * 3 + [(40, 20, 59)]).status, 'alert')

    def test_mutant_a_95_percent_chance_alerts_and_a_single_miss_alerts(self):
        mutant = self.judged([(800, 200, 950)])
        self.assertEqual(mutant.status, 'alert')
        self.assertIn('50 trial(s) without their event', mutant.explanation)
        self.assertEqual(self.judged([(150, 65, 214)]).status, 'alert')

    def test_an_event_without_the_talents_alerts(self):
        _, [expectation] = self.built()
        verdict = POOLED_JUDGE(base_verdict(expectation), [summed_run(
            expectation, {'unlearned': (40, 10, 3), 'treatment': (150, 65, 215)})], expectation.model)
        self.assertEqual(verdict.status, 'alert')

    def test_an_entry_below_certainty_is_unchanged(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(26), MANDATE)
        self.assertNotIn('certain_band', expectation.model['arms'][1])
        self.assertNotIn('a certain chance', scenario['contract'])
        self.assertNotIn('critical hits only', scenario['contract'])
        self.assertFalse([step for step in scenario['steps'] if 'critical' in step])

    def test_refused_certain_and_critical_inputs(self):
        trial = HIGHEST_ORDER['trial']
        refused = {
            'certain without its bonus': {'bonus_pct': None},
            'a bonus below certainty': {'chance_pct': 40, 'pilot': True, 'cycles': 600},
            'a zero bonus': {'bonus_pct': 0},
            'a bonus above 100': {'bonus_pct': 150},
            'a text bonus': {'bonus_pct': '60'},
            'above certainty': {'chance_pct': 101},
            'fewer planned trials than 215': {'cycles': 358},
            'critical on the event': {'event': {**MANDATE['event'], 'critical': True}},
            'critical on a cast count trial': {'trial': {'metric': 'spell_cast_count', 'spell': GLAIVE,
                                                         'critical': True}},
            'a non-boolean critical': {'trial': {**trial, 'critical': 1}},
        }
        for why, changes in refused.items():
            with self.subTest(why), self.assertRaises(ValueError):
                self.built(**changes)
        self.built(cycles=359)



SCRAP = 801816
SCRAP_CAP = 100
SCRAP_GAIN = {'spell': 504525, 'name': 'Cogmaster (each proc generates exactly 3 Scrap)', 'kind': 'flat_chance_rate',
              'variant': 'scrap_gain', 'label_suffix': 'scrap_gain',
              'quote': 'and gives ranged critical strikes a $h% chance to generate 3 Scrap.', 'chance_pct': 50,
              'amount_only': True, 'talents': [504525], 'learn': [500561], 'trigger_spell': 500561,
              'trigger_target': 'dummy', 'cast_power': 1740,
              'layout': [{'do': 'start'}, {'do': 'trigger', 'wait_ms': 3100}, {'do': 'end'}],
              'trial': {'metric': 'spell_damage_count', 'spell': 500561, 'target': 'dummy', 'critical': True},
              'event': {'metric': 'aura_stacks', 'spell': SCRAP, 'reset': 10}, 'events_per_proc': 3,
              'cycles': 16, 'unlearned_cycles': 12, 'trials_per_cycle': 1, 'parts': 1,
              'player_ratings': {'ranged_crit_rating': 100000}, 'dummy_distance': 7}


def gained_run(expectation, rises: dict, start: float = 10.0) -> FakeRun:
    values = {}
    for arm in expectation.model['arms']:
        for index, segment in enumerate(arm['segments']):
            trials, rise = rises.get((arm['name'], index), (1, 0))
            values.update({segment['start trials']: 10.0 * index, segment['end trials']: 10.0 * index + trials,
                           segment['start events']: start, segment['end events']: start + rise})
    return FakeRun(values)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class FlatChanceAuraStacksTests(unittest.TestCase):
    def built(self, **changes):
        return behaviour_scenario(load_class_file(28), {**SCRAP_GAIN, **changes})

    def judged(self, rises: dict, start: float = 10.0):
        _, [expectation] = self.built()
        return flat_chance_verdict(base_verdict(expectation), gained_run(expectation, rises, start),
                                   expectation.model)

    def treated(self, gains: int, rise: float = 3) -> dict:
        return {('treatment', index): (1, rise) for index in range(gains)}

    def test_each_cycle_resets_the_aura_before_its_start_read_and_reads_its_stacks_at_both_ends(self):
        scenario, [expectation] = self.built()
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        resets = [index for index, step in enumerate(steps) if step['action'] == 'set_aura'
                  and step['spell'] == SCRAP and step['stacks'] == 10]
        reads = [index for index, step in enumerate(steps) if step.get('metric') == 'aura_stacks']
        self.assertEqual(len(resets), 28)
        self.assertEqual(len(reads), 56)
        self.assertTrue(all(steps[index]['spell'] == SCRAP and steps[index]['actor'] == 'caster'
                            and 'caster' not in steps[index] for index in reads))
        self.assertTrue(all(reads[2 * cycle] > resets[cycle] for cycle in range(28)))
        self.assertEqual(expectation.model['gain'], {'aura': SCRAP, 'amount': 3, 'cap': SCRAP_CAP})
        self.assertTrue(expectation.model['amount_only'])
        self.assertEqual([arm['minimum'] for arm in expectation.model['arms']], [10, 10])
        self.assertIn('every gain is exactly 3 stacks', scenario['contract'])

    def test_whole_gains_of_the_stated_amount_pass_and_report_it(self):
        verdict = self.judged(self.treated(6))
        self.assertEqual(verdict.status, 'ok')
        self.assertEqual((verdict.measured, verdict.expected), (3.0, 3.0))
        self.assertIn('6 gains of exactly 3 stacks in 16 trials', verdict.explanation)

    def test_a_gain_of_another_amount_alerts(self):
        for rise in (2, 4, 6):
            with self.subTest(rise=rise):
                self.assertEqual(self.judged(self.treated(6, rise)).status, 'alert')

    def test_a_gain_without_a_trial_or_without_the_talent_alerts(self):
        self.assertEqual(self.judged({**self.treated(3), ('treatment', 9): (0, 3)}).status, 'alert')
        self.assertEqual(self.judged({**self.treated(3), ('unlearned', 0): (1, 3)}).status, 'alert')

    def test_no_gain_over_the_miss_proof_trials_alerts(self):
        verdict = self.judged({})
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('no 3-stack gain in 16 trials', verdict.explanation)

    def test_falling_stacks_or_stacks_at_the_cap_leave_it_unmeasured(self):
        self.assertEqual(self.judged({**self.treated(3), ('treatment', 5): (1, -1)}).status, 'unmeasured')
        self.assertEqual(self.judged(self.treated(3), start=SCRAP_CAP - 3).status, 'unmeasured')

    def test_the_rate_form_keeps_its_flip_proof_size_and_judges_gains_as_events(self):
        _, [expectation] = self.built(amount_only=False, pilot=True, cycles=300, unlearned_cycles=50)
        self.assertNotIn('amount_only', expectation.model)
        self.assertEqual([arm['minimum'] for arm in expectation.model['arms']], [50, 300])
        self.assertEqual(expectation.model['gain']['amount'], 3)

    def test_malformed_gain_reads_are_refused(self):
        refused = {
            'a reset on a presence event': {'event': {'metric': 'aura', 'spell': SCRAP, 'reset': 10}},
            'a negative reset': {'event': {'metric': 'aura_stacks', 'spell': SCRAP, 'reset': -1}},
            'a reset on the trial': {'trial': {**SCRAP_GAIN['trial'], 'reset': 10}},
            'a reset whose gain reaches the cap': {'event': {'metric': 'aura_stacks', 'spell': SCRAP, 'reset': 97}},
            'stacks read without per-cycle reads': {'layout': [{'do': 'trigger', 'wait_ms': 3100}]},
            'amount_only on a cast count': {'event': {'metric': 'spell_cast_count', 'spell': 706535}},
            'amount_only over two trials a cycle': {'trials_per_cycle': 2},
            'amount_only as a pilot': {'pilot': True},
            'amount_only as text': {'amount_only': 'yes'},
            'fewer treatment trials than the miss-proof ten': {'cycles': 9},
            'fewer control trials than the miss-proof ten': {'unlearned_cycles': 9},
        }
        for why, changes in refused.items():
            with self.subTest(why), self.assertRaises(ValueError):
                self.built(**changes)
        self.built(cycles=10, unlearned_cycles=10)


MARCH = 801774
SOUND_OF_WAR = 572612
GUARDIAN = {'class_id': 18, 'name': 'Guardian', 'race': 1, 'level': 60, 'skill_lines': [], 'reference_stats': {}}
ALLY_RATE = {'spell': MARCH, 'name': "Hero's March (allies' Sound of War chance)", 'kind': 'flat_chance_rate',
             'variant': 'ally_sow_rate', 'label_suffix': 'ally_sow_rate',
             'quote': 'In addition, allies within $803524a1 yds of you have a $803524h% chance to trigger a Sound of '
                      'War on any damage dealt.',
             'chance_pct': 5, 'talents': [], 'trigger_spell': MARCH, 'trigger_target': 'caster',
             'layout': [{'do': 'trigger', 'wait_ms': 1000}, {'do': 'ally_attack', 'wait_ms': 13500},
                        {'do': 'wait', 'wait_ms': 1000}],
             'trial': {'metric': 'melee_damage_count', 'actor': 'ally'},
             'event': {'metric': 'spell_cast_count', 'spell': SOUND_OF_WAR, 'actor': 'ally'},
             'ally': {'source': 'the raid aura rolls on the damage of a grouped ally other than its caster'},
             'cycles': 32, 'unlearned_cycles': 1, 'trials_per_cycle': 5, 'parts': 4, 'streams': 8,
             'isolation': {'reach_yd': 10, 'source': 'raid aura 10 yd, group per stream; Sound of War 8 yd'}}


def allies(count: int) -> list[str]:
    return ['ally'] + [f'ally{index}' for index in range(1, count)]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class FlatChanceAllyTests(unittest.TestCase):
    def built(self, **changes):
        return behaviour_scenario(GUARDIAN, {**ALLY_RATE, **changes})

    def test_every_stream_adds_an_ally_that_swings_at_its_own_dummy_between_the_casts(self):
        scenario, [expectation] = self.built()
        run.validate(scenario, run.SIMULATED_CLOCK)
        self.assertEqual(scenario['schema'], 2)
        self.assertEqual([player['id'] for player in scenario['players']][8:], allies(8))
        steps = scenario['steps']
        attacks = [step for step in steps if step['action'] == 'attack']
        self.assertEqual(len(attacks), 8 * 33)
        self.assertTrue(all(step['target'] == step['actor'].replace('ally', 'dummy') for step in attacks))
        self.assertEqual(sum(1 for step in steps if step['action'] == 'stop_attack'), 8 * 33)
        windows = [step['ms'] for step in steps if step.get('label') == 'ally attack']
        self.assertEqual(set(windows), {13500})
        casts = [step for step in steps if step['action'] == 'cast']
        self.assertTrue(all(step['spell'] == MARCH and step['target'] == step['actor'] for step in casts))
        reads = [step for step in steps if step.get('metric') in ('melee_damage_count', 'spell_cast_count')]
        self.assertEqual({step['actor'] for step in reads}, set(allies(8)))
        self.assertTrue(all(step.get('spell') == SOUND_OF_WAR for step in reads
                            if step['metric'] == 'spell_cast_count'))
        self.assertEqual(expectation.model['control'], 'ungrouped')
        self.assertEqual(expectation.model['arms'][0]['name'], 'ungrouped')
        self.assertIn(', no group initially,', scenario['contract'])
        self.assertNotIn(', no group,', scenario['contract'])
        self.assertIn('ungrouped against grouped', scenario['contract'])

    def test_each_ally_joins_its_own_casters_group_between_the_arms(self):
        scenario, _ = self.built()
        steps = scenario['steps']
        groups = [index for index, step in enumerate(steps) if step['action'] == 'group']
        self.assertEqual([(steps[index]['actor'], steps[index]['target']) for index in groups],
                         list(zip(['caster'] + [f'caster{index}' for index in range(1, 8)], allies(8))))
        self.assertEqual(groups, list(range(groups[0], groups[0] + 8)))
        labels = [step.get('label', '') for step in steps]
        last_control = max(index for index, label in enumerate(labels) if ' unlearned s7 end ' in label)
        first_treatment = min(index for index, label in enumerate(labels) if ' treatment s0 start ' in label)
        self.assertTrue(last_control < groups[0] and groups[-1] < first_treatment)
        self.assertFalse([step for step in steps if step['action'] == 'learn' and step['spell'] != MARCH])

    def test_each_ally_stands_at_its_caster_with_the_casters_weapons(self):
        scenario, [expectation] = self.built()
        steps = scenario['steps']
        for unit in ('caster7', 'ally7'):
            moves = [step for step in steps if step['action'] == 'relocate' and step['actor'] == unit]
            self.assertEqual(round(sum(step.get('dx', 0) for step in moves), 3), 100.0)
            self.assertEqual(sum(step.get('dy', 0) for step in moves), -3)
        distances = {step['label'].split(' isolation ')[1]: step for step in steps
                     if step.get('metric') == 'distance' and ' ally to ' in step['label']}
        self.assertEqual(len(distances), 16)
        self.assertEqual((distances['s3 ally to dummy distance']['min'], distances['s3 ally to dummy distance']['max'],
                          distances['s3 ally to dummy distance']['target']), (2.5, 3.5, 'dummy3'))
        self.assertEqual((distances['s3 ally to caster distance']['max'],
                          distances['s3 ally to caster distance']['target']), (0.5, 'caster3'))
        bounds = {item['label']: item['status'] for item in expectation.model['isolation']}
        self.assertEqual(bounds[distances['s3 ally to caster distance']['label']], 'unmeasured')

    def test_an_ally_hit_on_another_streams_dummy_alerts(self):
        scenario, [expectation] = self.built()
        crossing = [step for step in scenario['steps'] if step.get('label', '').endswith(' ally')
                    and step.get('metric') == 'spell_damage_count']
        self.assertEqual(len(crossing), 8 * 7 * 2)
        self.assertTrue(all(step['caster'].startswith('ally') and step['max'] == 0 for step in crossing))
        part = counted_run(expectation, {'ungrouped': (48, 0), 'treatment': (1536, 77)})
        label = next(step['label'] for step in crossing if f'dummy {SOUND_OF_WAR} from s1 ally' in step['label'])
        part.values[label] = 1
        verdict = flat_chance_verdict(base_verdict(expectation), part, expectation.model)
        self.assertEqual(verdict.status, 'alert')

    def test_the_rate_is_judged_with_the_group_as_its_condition(self):
        _, [expectation] = self.built()
        runs = [counted_run(expectation, {'ungrouped': (48, 0), 'treatment': (1536, 77)}) for _ in range(4)]
        verdict = POOLED_JUDGE(base_verdict(expectation), runs, expectation.model)
        self.assertEqual(verdict.status, 'ok')
        self.assertEqual(verdict.detail[CONTRAST], 'condition')
        runs[0] = counted_run(expectation, {'ungrouped': (48, 1), 'treatment': (1536, 77)})
        self.assertEqual(POOLED_JUDGE(base_verdict(expectation), runs, expectation.model).status, 'alert')

    def test_refused_ally_inputs(self):
        melee = ALLY_RATE['trial']
        refused = {
            'an ally without streams': {'streams': 1, 'isolation': None, 'cycles': 300},
            'a talent besides the group': {'talents': [MARCH]},
            'an out of combat control': {'out_of_combat_control': True},
            'no ally swing step': {'layout': [{'do': 'trigger', 'wait_ms': 15500}]},
            'a caster trial': {'trial': {'metric': 'spell_damage_count', 'spell': SOUND_OF_WAR}},
            'a melee trial of the caster': {'trial': {'metric': 'melee_damage_count'}},
            'a melee trial with a spell': {'trial': {**melee, 'spell': SOUND_OF_WAR}},
            'a melee event': {'event': {**melee}},
            'an ally aura event': {'event': {'metric': 'aura', 'spell': 803524, 'actor': 'ally'}},
            'an unknown actor': {'trial': {**melee, 'actor': 'dummy'}},
            'an empty source': {'ally': {'source': ' '}},
            'an extra ally key': {'ally': {**ALLY_RATE['ally'], 'raid': True}},
        }
        for why, changes in refused.items():
            with self.subTest(why), self.assertRaises(ValueError):
                self.built(**changes)
        without = {key: value for key, value in ALLY_RATE.items() if key != 'ally'}
        with self.assertRaisesRegex(ValueError, 'without the ally option'):
            behaviour_scenario(GUARDIAN, without)


if __name__ == '__main__':
    unittest.main()
