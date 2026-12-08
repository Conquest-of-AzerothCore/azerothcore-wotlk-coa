import unittest

from behaviours import behaviour_scenario
from compare import Verdict, judge_behaviour
from profile import DBC_DIR, load_fixture_class_file
import run
from test_behaviours import FakeRun

ENTRY = {'spell': 804435, 'name': 'Flux Emitter (extra target below the primary)', 'kind': 'extra_target_direction',
         'label_suffix': 'extra_target_less', 'quote': 'Affected attacks deal less damage per additional enemy hit.',
         'hit_spell': 520707, 'empower_spell': 804435, 'casts': 12, 'extra_distance': 3.0,
         'caster_auras': [[823764, 1]]}
PRIMARY = (190.0, 172.0, 211.0, 198.0, 181.0, 205.0, 169.0, 219.0, 193.0, 187.0, 176.0, 208.0)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ExtraTargetDirectionTests(unittest.TestCase):
    def expectation(self, **changes):
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), {**ENTRY, **changes})
        return expectation

    def judged(self, extra=lambda damage: int(damage * 0.7), critical=(), absent=(), drop=None) -> Verdict:
        expectation = self.expectation()
        reads = expectation.model['reads']
        values = {}
        for unit, damage_of in (('dummy', lambda damage: damage), ('extra', extra)):
            total = count = 0.0
            values[reads[unit]['totals'][0]] = total
            values[reads[unit]['counts'][0]] = count
            for cast, damage in enumerate(PRIMARY, start=1):
                if cast not in critical:
                    total += damage_of(damage)
                    count += 1
                values[reads[unit]['totals'][cast]] = total
                values[reads[unit]['counts'][cast]] = count
        for cast, label in enumerate(reads['empower aura'], start=1):
            values[label] = 0.0 if cast in absent else 1.0
        if drop is not None:
            del values[drop(reads)]
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'fake', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        return judge_behaviour(base, FakeRun(values), expectation)

    def test_each_hit_cast_follows_an_empower_cast_and_reads_both_dummies(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), ENTRY)
        run.validate(scenario)
        casts = [step['spell'] for step in scenario['steps'] if step['action'] == 'cast']
        self.assertEqual(casts, [804435, 520707] * 12)
        self.assertEqual([(creature['id'], creature['distance']) for creature in scenario['creatures']],
                         [('dummy', 3), ('extra', 6.0)])
        reads = [step for step in scenario['steps'] if step.get('metric') == 'spell_damage_total']
        self.assertEqual(len(reads), 2 * 13)
        self.assertTrue(all(step['critical'] is False and step['spell'] == 520707 for step in reads))
        self.assertEqual(expectation.label, '804435 behaviour_metric_delta extra_target_less')
        self.assertEqual(expectation.model['metric'], 'spell_damage_total')

    def test_an_extra_target_below_the_primary_passes_as_a_direction(self):
        verdict = self.judged()
        self.assertEqual(verdict.status, 'ok')
        self.assertIn('direction only', verdict.explanation)

    def test_mutant_with_the_extra_target_as_strong_as_the_primary_alerts(self):
        self.assertEqual(self.judged(extra=lambda damage: damage).status, 'alert')

    def test_mutant_with_the_extra_target_above_the_primary_alerts(self):
        self.assertEqual(self.judged(extra=lambda damage: damage + 20).status, 'alert')

    def test_an_empower_aura_absent_before_a_hit_cast_is_unmeasured(self):
        verdict = self.judged(absent=(5,))
        self.assertEqual(verdict.status, 'unmeasured')
        self.assertIn('[5]', verdict.explanation)

    def test_critical_casts_are_no_sample_and_too_few_samples_are_insufficient(self):
        self.assertEqual(self.judged(critical=(1, 2)).status, 'ok')
        self.assertEqual(self.judged(critical=(1, 2, 3)).status, 'insufficient_trials')

    def test_a_missing_read_is_unmeasured(self):
        self.assertEqual(self.judged(drop=lambda reads: reads['extra']['totals'][4]).status, 'unmeasured')

    def test_a_figure_a_short_series_or_a_far_extra_dummy_is_refused(self):
        for changes in ({'expected': 0.7}, {'ratio': 0.7}, {'tolerance': 1}, {'casts': 9}, {'casts': 41},
                        {'extra_distance': 0}, {'extra_distance': 7.5}, {'empower_spell': 520707},
                        {'caster_auras': [[823764]]}, {'cast_wait_ms': -1}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.expectation(**changes)

    def test_without_an_empower_spell_no_empower_cast_or_read_is_made(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23),
                                                     {**ENTRY, 'empower_spell': None})
        self.assertEqual([step['spell'] for step in scenario['steps'] if step['action'] == 'cast'], [520707] * 12)
        self.assertNotIn('empower aura', expectation.model['reads'])


if __name__ == '__main__':
    unittest.main()
