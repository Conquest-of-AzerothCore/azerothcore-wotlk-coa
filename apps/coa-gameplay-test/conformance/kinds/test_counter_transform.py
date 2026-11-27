import unittest

from behaviours import behaviour_scenario
from compare import Verdict, judge_behaviour
from profile import DBC_DIR, load_fixture_class_file
import run
from test_behaviours import FakeRun

FALCONSTRIKE = {'spell': 573060, 'kind': 'counter_transform', 'name': 'Falconstrike counter',
                'quote': 'Every 5th Quick Shot within $573248d transforms into Falconstrike.',
                'counted_spell': 572732, 'replaced_spell': 572732, 'replacement': 806443, 'transforms': 'itself',
                'dummy_distance': 10}
DIRTY_FIGHTER = {'spell': 806978, 'kind': 'counter_transform', 'name': 'Dirty Fighter counter',
                 'quote': 'Every 2nd critical strike with Skullpiercer or Assault within $684329d now transforms your '
                          'next Assault within $681787d into Sucker Punch.',
                 'counted_spell': 802036, 'replaced_spell': 803108, 'replacement': 681235, 'transforms': 'next',
                 'force_crit': 'ranged'}

DIRTY_FIGHTER_ASSAULT = {**DIRTY_FIGHTER, 'counted_spell': 803108, 'force_crit': 'melee',
                         'label_suffix': 'counter_transform_assault'}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CounterTransformTests(unittest.TestCase):
    def built(self, entry: dict):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), entry)
        return scenario, expectation

    def judged(self, entry: dict, transform_at: int | None = None, control_at: int | None = None,
               consumed: float | None = None, missed_crit: int | None = None) -> str:
        _, expectation = self.built(entry)
        model = expectation.model
        at = model['transform_at'] if transform_at is None else transform_at
        none = float(entry['replaced_spell'])
        values = {label: (float(model['replacement']) if index + 1 == control_at else none)
                  for index, label in enumerate(model['reads']['control'])}
        values.update({label: (float(model['replacement']) if index + 1 >= at else none)
                       for index, label in enumerate(model['reads']['treatment'])})
        values[model['consumed']] = none if consumed is None else consumed
        values.update({label: float(index + 1 - (index + 1 == missed_crit))
                       for index, label in enumerate(model['crits'])})
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'fake', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        return judge_behaviour(base, FakeRun(values), expectation).status

    def test_the_count_comes_from_the_quote_and_sets_the_casts_per_arm(self):
        for entry, control, treatment in ((FALCONSTRIKE, 5, 4), (DIRTY_FIGHTER, 2, 2)):
            with self.subTest(spell=entry['spell']):
                scenario, expectation = self.built(entry)
                run.validate(scenario)
                casts = [step['spell'] for step in scenario['steps'] if step['action'] == 'cast']
                self.assertEqual(casts, [entry['counted_spell']] * (control + treatment) + [entry['replacement']])
                steps = scenario['steps']
                learn = next(index for index, step in enumerate(steps)
                             if step['action'] == 'learn' and step['spell'] == entry['spell'])
                cast_at = [index for index, step in enumerate(steps) if step['action'] == 'cast']
                self.assertLess(cast_at[control - 1], learn)
                self.assertLess(learn, cast_at[control])
                self.assertNotIn(entry['replacement'], [step['spell'] for step in steps if step['action'] == 'learn'])
                self.assertEqual((len(expectation.model['reads']['control']),
                                  len(expectation.model['reads']['treatment'])), (control, treatment))
        dirty, _ = self.built(DIRTY_FIGHTER)
        self.assertEqual((dirty['players'][0]['ranged_crit_rating'], dirty['players'][0]['ranged_hit_rating']),
                         (100000, 100000))
        crit_reads = [step for step in dirty['steps'] if step.get('metric') == 'spell_damage_count']
        self.assertEqual(len(crit_reads), 4)
        self.assertTrue(all(step['critical'] is True and step['spell'] == 802036 for step in crit_reads))
        advantage = [step for step in dirty['steps'] if step['action'] == 'set_aura' and step['spell'] == 804329]
        self.assertEqual(len(advantage), 4)
        falcon, _ = self.built(FALCONSTRIKE)
        self.assertEqual(falcon['creatures'][0]['distance'], 10.0)

    def test_the_contract_names_the_caster_aura_fixture_it_sets(self):
        dirty, _ = self.built(DIRTY_FIGHTER)
        self.assertIn('Precondition fixtures', dirty['contract'])
        self.assertIn('804329 before each 802036', dirty['contract'])
        self.assertIn('not the subject of any check', dirty['contract'])
        falcon, _ = self.built(FALCONSTRIKE)
        self.assertNotIn('Precondition fixtures', falcon['contract'])

    def test_a_counted_spell_with_a_target_health_state_brings_the_dummy_low_once_before_the_first_cast(self):
        scenario, expectation = self.built(DIRTY_FIGHTER_ASSAULT)
        run.validate(scenario)
        steps = scenario['steps']
        health = [index for index, step in enumerate(steps) if step['action'] == 'set_health_pct']
        self.assertEqual(len(health), 1)
        self.assertEqual((steps[health[0]]['target'], steps[health[0]]['pct']), ('dummy', 15))
        first_cast = next(index for index, step in enumerate(steps) if step['action'] == 'cast')
        self.assertLess(health[0], first_cast)
        self.assertIn('brought to 15% of its health before the first counted cast (803108 TargetAuraState 2)',
                      scenario['contract'])
        self.assertEqual(expectation.label, '806978 behaviour_metric_delta counter_transform_assault')
        self.assertEqual(scenario['players'][0]['melee_crit_rating'], 100000)
        for entry in (DIRTY_FIGHTER, FALCONSTRIKE):
            with self.subTest(spell=entry['counted_spell']):
                other, _ = self.built(entry)
                self.assertFalse([step for step in other['steps'] if step['action'] == 'set_health_pct'])
                self.assertNotIn('of its health', other['contract'])

    def test_the_assault_arm_reads_ok_and_its_refused_or_early_casts_do_not(self):
        self.assertEqual(self.judged(DIRTY_FIGHTER_ASSAULT), 'ok')
        self.assertEqual(self.judged(DIRTY_FIGHTER_ASSAULT, transform_at=1), 'alert')
        self.assertEqual(self.judged(DIRTY_FIGHTER_ASSAULT, missed_crit=1), 'unmeasured')

    def test_the_stated_transform_and_its_consumption_read_ok(self):
        self.assertEqual(self.judged(FALCONSTRIKE), 'ok')
        self.assertEqual(self.judged(DIRTY_FIGHTER), 'ok')

    def test_an_early_or_missing_transform_a_control_transform_or_no_consumption_alerts(self):
        self.assertEqual(self.judged(FALCONSTRIKE, transform_at=3), 'alert')
        self.assertEqual(self.judged(FALCONSTRIKE, transform_at=5), 'alert')
        self.assertEqual(self.judged(DIRTY_FIGHTER, transform_at=1), 'alert')
        self.assertEqual(self.judged(DIRTY_FIGHTER, control_at=2), 'alert')
        self.assertEqual(self.judged(FALCONSTRIKE, consumed=806443.0), 'alert')

    def test_a_cast_without_its_forced_critical_hit_is_unmeasured(self):
        self.assertEqual(self.judged(DIRTY_FIGHTER, missed_crit=2), 'unmeasured')
        self.assertEqual(self.judged(DIRTY_FIGHTER, missed_crit=4), 'unmeasured')

    def test_entries_outside_the_rules_are_refused(self):
        for changes in ({'transforms': 'next'}, {'transforms': 'later'}, {'quote': 'Transforms into Falconstrike.'},
                        {'force_crit': 'always'}):
            with self.subTest(changes=changes):
                with self.assertRaises(ValueError):
                    self.built({**FALCONSTRIKE, **changes})
        with self.assertRaises(ValueError):
            self.built({**DIRTY_FIGHTER, 'transforms': 'itself'})

    def test_the_kind_carries_its_own_event_evidence_row(self):
        from coverage import metric_evidence
        from kinds.counter_transform import METRIC
        _, expectation = self.built(FALCONSTRIKE)
        self.assertEqual(expectation.model['metric'], METRIC)
        self.assertEqual(metric_evidence()[METRIC], 'event')


if __name__ == '__main__':
    unittest.main()
