import unittest

from behaviours import behaviour_scenario
from compare import Verdict, judge_behaviour
from profile import DBC_DIR, load_fixture_class_file
import run
from test_behaviours import FakeRun

HEAL_ENTRY = {'spell': 561005, 'kind': 'owned_spawn_pickup', 'name': 'Dream Flower pickup',
              'quote': 'When an ally runs over the flower, they consume it to heal for $561007s2% maximum health',
              'measure': 'heal', 'owner_aura': 92117, 'spawn_spell': 561005, 'entry': 454239,
              'periodic_spell': 561006, 'inside_yd': 1.0, 'beyond_yd': 3.0, 'caster_yd': 6.0, 'reach_sum': 3.5,
              'reach_source': 'creature_model_info 100003 CombatReach 2.0 plus DEFAULT_COMBAT_REACH 1.5'}
SPEED_ENTRY = {**HEAL_ENTRY, 'quote': 'and gain $561007s1% increased movement speed for $561007d.',
               'measure': 'speed'}
MAX_HEALTH = 4321.0
CENTRE = (-8900.0, -120.0)
PLACED_AT = 49950.0


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class OwnedSpawnPickupTests(unittest.TestCase):
    def built(self, entry: dict):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), entry)
        return scenario, expectation

    def judged(self, entry: dict, gone_at: int | None = 12, remaining: float = 4995.0, layout: tuple = (),
               **reads) -> Verdict:
        _, expectation = self.built(entry)
        model = expectation.model
        values = {model['reads']['spawn count']: 1.0, model['reads']['control owner aura']: 1.0,
                  model['reads']['control speed before']: 1.0, model['reads']['control count']: 1.0,
                  model['reads']['control aura']: 0.0, model['reads']['control heal']: 0.0,
                  model['reads']['treatment aura']: 1.0, model['reads']['treatment heal']: 216.0,
                  model['reads']['treatment max health']: MAX_HEALTH, model['reads']['treatment speed']: 1.4,
                  model['reads']['treatment owner aura']: 1.0, model['reads']['placed at']: PLACED_AT}
        for moment, units in model['distances'].items():
            for unit, label in units.items():
                values[label] = 3.0 + (unit != 'ally')
        for axes in model['creature'].values():
            values[axes['x']], values[axes['y']] = CENTRE
        values[model['inside']['x']], values[model['inside']['y']] = CENTRE[0] + 1.0, CENTRE[1]
        for index, (at, count, duration) in enumerate(model['polls']):
            consumed = gone_at is not None and index >= gone_at
            values[at] = 50000.0 + index * 25.0
            values[count] = 0.0 if consumed else 1.0
            values[duration] = remaining - (index - gone_at) * 25.0 if consumed else 0.0
        for name, value in reads.items():
            values[model['reads'][name.replace('_', ' ')]] = value
        if layout:
            _, group, key, value = layout
            if group == 'inside':
                values[model['inside'][key]] = CENTRE[0] + value
            elif group == 'creature':
                values[model['creature']['control end'][key]] += value
            else:
                values[model['distances'][group][key]] = value
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'fake', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        return judge_behaviour(base, FakeRun(values), expectation)

    def test_the_chain_comes_from_the_dbc_and_the_units_are_placed_around_the_flower(self):
        scenario, expectation = self.built(HEAL_ENTRY)
        run.validate(scenario)
        model = expectation.model
        self.assertEqual((model['radius'], model['heal_pct'], model['speed_pct'], model['duration_ms']),
                         (2.0, 5.0, 40.0, 5000.0))
        self.assertEqual(expectation.rank_id, 561007)
        self.assertEqual(expectation.label, '561005 behaviour_metric_delta pickup_heal')
        moves = [step for step in scenario['steps'] if step['action'] == 'relocate']
        self.assertEqual([(step['actor'], step['edge_offset']) for step in moves],
                         [('caster', 0.5), ('ally', -2.5), ('ally', -4.5)])
        self.assertTrue(all(step['around_entry'] == 454239 and step['radius'] == 2.0 for step in moves))
        self.assertIn({'action': 'group', 'actor': 'caster', 'target': 'ally'}, scenario['steps'])
        self.assertEqual(len(model['polls']), 21)
        self.assertIn('every 300 ms', scenario['contract'])

    def test_the_stated_heal_and_speed_read_ok(self):
        self.assertEqual(self.judged(HEAL_ENTRY).status, 'ok')
        verdict = self.judged(SPEED_ENTRY)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        self.assertEqual(verdict.detail['duration_ms'], [4995.0, 5020.0])

    def test_a_pickup_beyond_the_radius_or_none_inside_alerts(self):
        for entry in (HEAL_ENTRY, SPEED_ENTRY):
            with self.subTest(measure=entry['measure']):
                self.assertEqual(self.judged(entry, control_aura=1.0, control_count=0.0).status, 'alert')
                self.assertEqual(self.judged(entry, control_heal=216.0).status, 'alert')
                self.assertEqual(self.judged(entry, gone_at=None).status, 'alert')
                self.assertEqual(self.judged(entry, treatment_aura=0.0).status, 'alert')

    def test_the_game_time_is_read_just_before_the_inside_placement(self):
        scenario, expectation = self.built(HEAL_ENTRY)
        steps = scenario['steps']
        placements = [index for index, step in enumerate(steps) if step['action'] == 'relocate']
        mark = steps[placements[-1] - 1]
        self.assertEqual((mark['action'], mark.get('metric'), mark.get('label')),
                         ('assert', 'game_time_ms', expectation.model['reads']['placed at']))
        self.assertIn('bracketed from the placement', scenario['contract'])

    def test_a_pickup_before_the_first_poll_is_bracketed_from_the_placement(self):
        for entry in (HEAL_ENTRY, SPEED_ENTRY):
            with self.subTest(measure=entry['measure']):
                verdict = self.judged(entry, gone_at=0)
                self.assertEqual(verdict.status, 'ok', verdict.explanation)
                self.assertIn('in (0, 50] ms after the placement', verdict.explanation)
                self.assertEqual(self.judged(entry, gone_at=1).status, 'ok')
        self.assertEqual(self.judged(SPEED_ENTRY, gone_at=0).detail['duration_ms'], [4995.0, 5045.0])

    def test_a_wrong_pickup_before_the_first_poll_still_alerts(self):
        self.assertEqual(self.judged(HEAL_ENTRY, gone_at=0, treatment_heal=432.0).status, 'alert')
        self.assertEqual(self.judged(SPEED_ENTRY, gone_at=0, treatment_speed=1.3).status, 'alert')
        self.assertEqual(self.judged(HEAL_ENTRY, gone_at=0, treatment_aura=0.0).status, 'alert')

    def test_a_wrong_heal_speed_or_duration_alerts(self):
        self.assertEqual(self.judged(HEAL_ENTRY, treatment_heal=432.0).status, 'alert')
        self.assertEqual(self.judged(SPEED_ENTRY, treatment_speed=1.3).status, 'alert')
        self.assertEqual(self.judged(SPEED_ENTRY, remaining=2500.0).status, 'alert')
        self.assertEqual(self.judged(SPEED_ENTRY, remaining=4740.0).status, 'measured')

    def test_a_broken_fixture_or_layout_is_unmeasured(self):
        for reads in ({'spawn_count': 0.0}, {'control_owner_aura': 0.0}, {'treatment_owner_aura': 0.0},
                      {'control_count': 0.0}):
            with self.subTest(reads=reads):
                self.assertEqual(self.judged(HEAL_ENTRY, **reads).status, 'unmeasured')
        self.assertEqual(self.judged(SPEED_ENTRY, control_speed_before=1.1).status, 'unmeasured')

    def test_a_layout_off_the_radius_or_a_moving_creature_is_unmeasured(self):
        for changes, words in ((('control end', 'ally', 2.1), 'control end'), (('inside', 'x', 1.9), 'inside'),
                               (('creature', 'y', 0.5), 'moved')):
            with self.subTest(changes=changes):
                _, expectation = self.built(HEAL_ENTRY)
                model = expectation.model
                verdict = self.judged(HEAL_ENTRY, layout=(model, *changes))
                self.assertEqual(verdict.status, 'unmeasured')
                self.assertIn(words, verdict.explanation)

    def test_the_kind_carries_its_own_event_evidence_row(self):
        from coverage import metric_evidence
        from kinds.owned_spawn_pickup import METRIC
        _, expectation = self.built(SPEED_ENTRY)
        self.assertEqual(expectation.model['metric'], METRIC)
        self.assertEqual(metric_evidence()[METRIC], 'event')

    def test_entries_outside_the_rules_are_refused(self):
        for changes in ({'measure': 'damage'}, {'inside_yd': 1.9}, {'beyond_yd': 2.1}, {'caster_yd': 2.0},
                        {'entry': 454240}, {'reach_source': ''}, {'inside_yd': 0.2, 'reach_sum': 8.0}):
            with self.subTest(changes=changes):
                with self.assertRaises(ValueError):
                    self.built({**HEAL_ENTRY, **changes})


if __name__ == '__main__':
    unittest.main()
