from dataclasses import replace
from pathlib import Path
import shutil
import tempfile
import unittest

from behaviours import behaviour_scenario
from compare import compare, judge_behaviour
from conformance import SCENARIO_DIR, ManifestWriter, add_behaviour
from metric_delta_options.same_arm_ratio import parse
from profile import DBC_DIR, load_fixture_class_file
import run
from test_behaviours import FakeRun, base_verdict
from test_compare import Workspace, assert_step

DANCE = 804912
STACKS = 560651
RATIO = {'metric': 'melee_damage_count', 'fields': {}, 'ratio': 1, 'tolerance': 0.05, 'least': 5,
         'main_below': 20, 'source': 'example tooltip "1 stack per auto attack"'}


def ratio_entry(**changes) -> dict:
    return {'spell': DANCE, 'name': 'Parry Dance (stacks per swing)', 'kind': 'metric_delta',
            'label_suffix': 'per_swing', 'quote': 'stacking', 'expected': 1, 'before_expected': 0,
            'trigger_spell': STACKS, 'metric': 'aura_stacks', 'fields': {'spell': STACKS}, 'target': 'dummy',
            'attack_swings': 10, 'expire_ms': 6000, 'same_arm_ratio': dict(RATIO), **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SameArmRatioTests(unittest.TestCase):
    def built(self, **changes):
        return behaviour_scenario(load_fixture_class_file(19), ratio_entry(**changes))

    def test_the_second_metric_is_read_right_after_each_reading(self):
        scenario, [expectation] = self.built()
        run.validate(scenario)
        labels = [step.get('label') for step in scenario['steps']]
        recorded = expectation.model['same_arm_ratio']
        for moment in ('before', 'after'):
            read = labels.index(expectation.model[f'{moment}_label'])
            self.assertEqual(labels[read + 1], recorded['parts'][moment])
            part = scenario['steps'][read + 1]
            self.assertEqual((part['metric'], part['actor']), ('melee_damage_count', 'caster'))
        self.assertIn('Same-arm ratio', scenario['contract'])

    def test_an_entry_without_the_option_is_unchanged(self):
        scenario, [expectation] = self.built(same_arm_ratio=None)
        self.assertNotIn('same_arm_ratio', expectation.model)
        self.assertFalse(any('same_arm_ratio' in str(step.get('label')) for step in scenario['steps']))

    def judged(self, main=(0.0, 6.0), part=(10.0, 16.0), drop=None):
        _, [expectation] = self.built()
        recorded = expectation.model['same_arm_ratio']
        found = {expectation.model['before_label']: main[0], expectation.model['after_label']: main[1],
                 recorded['parts']['before']: part[0], recorded['parts']['after']: part[1]}
        if drop:
            found.pop(recorded['parts'][drop])
        return judge_behaviour(base_verdict(expectation), FakeRun(found), expectation)

    def test_one_stack_per_landed_swing_is_ok(self):
        verdict = self.judged()
        self.assertEqual(verdict.status, 'ok')
        self.assertAlmostEqual(verdict.measured, 1.0)
        self.assertEqual((verdict.low, verdict.high), (0.95, 1.05))
        self.assertEqual(verdict.detail['same_arm_gains'], [6.0, 6.0])

    def test_two_stacks_per_swing_alerts(self):
        verdict = self.judged(main=(0.0, 12.0), part=(10.0, 16.0))
        self.assertEqual(verdict.status, 'alert')
        self.assertAlmostEqual(verdict.measured, 2.0)

    def test_a_count_off_by_one_alerts(self):
        self.assertEqual(self.judged(main=(0.0, 6.0), part=(5.0, 12.0)).status, 'alert')
        self.assertEqual(self.judged(main=(1.0, 8.0), part=(5.0, 11.0)).status, 'alert')

    def test_an_arm_that_cannot_judge_the_ratio_is_unmeasured(self):
        for reads in ({'part': (10.0, 14.0), 'main': (0.0, 4.0)}, {'main': (0.0, 20.0), 'part': (0.0, 20.0)},
                      {'drop': 'after'}, {'drop': 'before'}):
            with self.subTest(reads=reads):
                self.assertEqual(self.judged(**reads).status, 'unmeasured')

    def test_refused_inputs(self):
        for raw in ({**RATIO, 'source': ''}, {**RATIO, 'ratio': 0}, {**RATIO, 'least': True},
                    {**RATIO, 'extra': 1}, {key: RATIO[key] for key in RATIO if key != 'least'},
                    {**RATIO, 'tolerance': -0.1}, {**RATIO, 'fields': []}, 'melee_damage_count'):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                parse(raw)
        for changes in ({'same_arm_ratio': {**RATIO, 'metric': 'aura_stacks', 'fields': {'spell': STACKS}}},
                        {'expected_ratio': 2.0, 'tolerance': 0.2}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.built(**changes)


POOLED = {'metric': 'melee_damage_count', 'fields': {}, 'ratio': 0.2, 'least': 5, 'parts': 3,
          'source': 'example tooltip "20% chance per auto attack"'}


def pooled_entry(**changes) -> dict:
    return ratio_entry(**{'after_at_least': 1, 'same_arm_ratio': dict(POOLED), **changes})


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SameArmRatioPartsTests(unittest.TestCase):
    def written(self, **changes) -> list[dict]:
        out = Path(tempfile.mkdtemp(prefix='same-arm-parts-'))
        self.addCleanup(shutil.rmtree, out, True)
        (out / SCENARIO_DIR).mkdir(parents=True)
        writer = ManifestWriter(load_fixture_class_file(19), out)
        add_behaviour(writer, pooled_entry(**changes))
        return writer.entries

    def test_generate_writes_identical_parts_under_one_label(self):
        entries = self.written()
        self.assertEqual(len(entries), 3)
        self.assertEqual([entry['key'][-7:] for entry in entries], ['-part-1', '-part-2', '-part-3'])
        labels = {expectation['label'] for entry in entries for expectation in entry['expectations']}
        self.assertEqual(len(labels), 1)
        model = entries[0]['expectations'][0]['model']
        self.assertEqual((model['parts'], model['same_arm_ratio']['pooled_parts']), (3, 3))
        self.assertEqual(len({entry['sha256'] for entry in entries}), 3)
        scenario, _ = behaviour_scenario(load_fixture_class_file(19), pooled_entry())
        self.assertIn('summed over 3 identical parts', scenario['contract'])
        self.assertIn('2 points', scenario['contract'])

    def test_an_entry_without_parts_is_one_scenario_and_keeps_its_model(self):
        entries = self.written(same_arm_ratio=dict(RATIO), after_at_least=None)
        self.assertEqual(len(entries), 1)
        recorded = entries[0]['expectations'][0]['model']['same_arm_ratio']
        self.assertNotIn('pooled_parts', recorded)
        self.assertNotIn('parts', entries[0]['expectations'][0]['model'])

    def test_refused_parts(self):
        for raw in ({**POOLED, 'parts': 1}, {**POOLED, 'parts': True}, {**POOLED, 'parts': 2.0},
                    {**POOLED, 'tolerance': 0.05}, {**POOLED, 'ratio': 1}, {**POOLED, 'ratio': 1.5}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                parse(raw)
        with self.assertRaises(ValueError):
            self.written(parts=2)

    def judged(self, gains: list[tuple[float, float]], before: float = 0.0, ran: int | None = None):
        _, [expectation] = behaviour_scenario(load_fixture_class_file(19), pooled_entry())
        expectation = replace(expectation, model={**expectation.model, 'parts': len(gains)})
        recorded = expectation.model['same_arm_ratio']
        workspace = Workspace()
        self.addCleanup(workspace.close)
        for part, (events, trials) in enumerate(gains, start=1):
            steps = [assert_step(expectation.model['before_label'], str(before)),
                     assert_step(recorded['parts']['before'], '10'),
                     assert_step(expectation.model['after_label'], str(before + events)),
                     assert_step(recorded['parts']['after'], str(10 + trials))]
            workspace.scenario(f'same-arm-part-{part}', 'behaviour', [expectation],
                               steps=steps if ran is None or part <= ran else None, spell=DANCE, rank=DANCE)
        manifest, results = workspace.manifest()
        verdicts = [verdict for verdict in compare(manifest, results) if verdict.label == expectation.label]
        self.assertEqual(len(verdicts), 1)
        return verdicts[0]

    def test_seeded_parts_pool_to_a_rate_inside_the_band(self):
        verdict = self.judged([(200.0, 1000.0), (210.0, 1000.0), (190.0, 1000.0)])
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        self.assertAlmostEqual(verdict.measured, 0.2)
        self.assertEqual(verdict.detail['same_arm_gains'], [600.0, 3000.0])
        self.assertGreaterEqual(verdict.low, 0.18)
        self.assertLessEqual(verdict.high, 0.22)

    def test_mutant_rate_of_thirty_percent_alerts(self):
        verdict = self.judged([(300.0, 1000.0)] * 3)
        self.assertEqual(verdict.status, 'alert')
        self.assertAlmostEqual(verdict.measured, 0.3)

    def test_too_few_pooled_trials_state_the_interval_without_a_verdict(self):
        verdict = self.judged([(20.0, 100.0)] * 3)
        self.assertEqual(verdict.status, 'measured')
        self.assertIn('effect present, interval stated, not final', verdict.explanation)

    def test_a_missing_part_a_faulty_part_or_a_part_below_least_is_not_ok(self):
        self.assertEqual(self.judged([(200.0, 1000.0)] * 3, ran=2).status, 'unmeasured')
        self.assertEqual(self.judged([(200.0, 1000.0), (2.0, 4.0), (200.0, 1000.0)]).status, 'unmeasured')
        self.assertEqual(self.judged([(200.0, 1000.0), (1200.0, 1000.0), (200.0, 1000.0)]).status, 'unmeasured')
        self.assertEqual(self.judged([(200.0, 1000.0)] * 3, before=5.0).status, 'alert')


if __name__ == '__main__':
    unittest.main()
