import unittest
from dataclasses import replace
from unittest import mock

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_fixture_class_file
import run
from test_behaviours import FakeRun, base_verdict
from test_coverage import BUILD, claim, evidence_of

PLAIN = 'Reduces the cast time of Radiant Cascade by $s1%.'


def cast_time_entry(**changes) -> dict:
    entry = next(entry for entry in load_fixture_class_file(19)['behaviours']
                 if entry.get('spell') == 712678 and entry.get('variant') == 'cooldown')
    return {**entry, 'metric': 'spell_cast_time_ms', 'before_expected': 2500, 'expected': 2125, 'expected_gain': -375,
            'tolerance': 1, 'use_time_contrast': ['cooldown'], **changes}


def judged_read(entry: dict, before: float, after: float):
    _, [expectation] = behaviour_scenario(load_fixture_class_file(19), entry)
    values = {expectation.model['before_label']: before, expectation.model['after_label']: after}
    verdict = judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)
    evidence = evidence_of([claim(PLAIN, verdict.label, spell=entry['spell'])],
                           [replace(verdict, spell_id=entry['spell'], build=BUILD)])[0]
    return verdict, evidence


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class UseTimeContrastTests(unittest.TestCase):
    def test_the_model_names_the_arm_labels_and_the_declared_gain(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(19), cast_time_entry())
        run.validate(scenario)
        self.assertEqual(expectation.model['use_time_contrast'],
                         {'arms': ['712678 behaviour_metric_delta cooldown'], 'gain': -375.0})
        self.assertIn('learned contrast with the arms cooldown', scenario['contract'])

    def test_a_zero_gain_arm_declares_a_zero_gain(self):
        _, [expectation] = behaviour_scenario(load_fixture_class_file(19),
                                              cast_time_entry(expected=2500, expected_gain=0))
        self.assertEqual(expectation.model['use_time_contrast']['gain'], 0.0)

    def test_without_the_option_the_scenario_is_unchanged(self):
        plain = {key: value for key, value in cast_time_entry().items() if key != 'use_time_contrast'}
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(19), plain)
        opted, _ = behaviour_scenario(load_fixture_class_file(19), cast_time_entry())
        self.assertNotIn('use_time_contrast', expectation.model)
        self.assertEqual(scenario['steps'], opted['steps'])
        self.assertNotIn('learned contrast with the arms', scenario['contract'])

    def test_the_option_is_a_list_of_distinct_suffixes(self):
        for raw in (True, [], 'cooldown', ['cooldown', 'cooldown'], [''], [1]):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(19), cast_time_entry(use_time_contrast=raw))

    def test_the_option_refuses_a_read_it_cannot_judge_as_a_measured_gain(self):
        for changes in ({'expected_gain': None}, {'after_at_least': 0}, {'after_at_most': 2125},
                        {'expected_ratio': 0.85}, {'tolerance': 187.5}, {'tolerance': 200}, {'tolerance': 400}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(19), cast_time_entry(**changes))

    def test_a_real_reduction_is_behaviour_and_a_no_effect_read_stays_data(self):
        verdict, evidence = judged_read(cast_time_entry(), 2500, 2125)
        self.assertEqual((verdict.status, verdict.measured, verdict.expected, evidence),
                         ('ok', -375, -375, ['behaviour']))
        verdict, evidence = judged_read(cast_time_entry(), 2500, 2500)
        self.assertEqual((verdict.status, evidence), ('alert', ['unproven']))

    def test_mutant_without_the_refusals_still_keeps_a_wide_no_effect_read_out_of_behaviour(self):
        with mock.patch('metric_delta_options.use_time_contrast.check', lambda spec, arms: None):
            verdict, evidence = judged_read(cast_time_entry(tolerance=400), 2500, 2500)
            self.assertEqual((verdict.status, evidence), ('ok', ['data']))
            verdict, evidence = judged_read(cast_time_entry(tolerance=200), 2312, 2312)
            self.assertEqual((verdict.status, evidence), ('alert', ['unproven']))

    def test_the_option_judges_the_use_time_metrics_with_its_own_arm(self):
        for changes in ({'metric': 'cooldown_ms'}, {'use_time_contrast': ['other']}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(19), cast_time_entry(**changes))

    def test_the_verdict_detail_carries_the_contrast(self):
        _, [expectation] = behaviour_scenario(load_fixture_class_file(19), cast_time_entry())
        values = {expectation.model['before_label']: 2500, expectation.model['after_label']: 2125}
        verdict = judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)
        self.assertEqual(verdict.status, 'ok')
        self.assertEqual(verdict.detail['use_time_contrast'], expectation.model['use_time_contrast'])
        self.assertEqual(verdict.detail['metric'], 'spell_cast_time_ms')
        self.assertEqual(verdict.detail['contrast'], 'learned')

    def test_spell_power_cost_promise_matches_plural_costs_and_rejects_unrelated_text(self):
        from coverage import BEHAVIOUR, DATA, clause_coverage, state_promises
        words = state_promises()['spell_power_cost']
        for text in ('costs 75% less', 'cost 50% less', 'reduced mana cost', 'is free'):
            with self.subTest(text=text):
                self.assertRegex(text, rf'(?i)\b(?:{words})\b')
        for text in ('Increases damage by 10%.', 'Stuns the target for 2 sec.'):
            with self.subTest(text=text):
                self.assertNotRegex(text, rf'(?i)\b(?:{words})\b')
        arms = ['cooldown', 'consumed']
        cost_entry = cast_time_entry(metric='spell_power_cost', before_expected=200, expected=50,
                                     expected_gain=-150, tolerance=1, use_time_contrast=arms)
        zero_entry = cast_time_entry(label_suffix='consumed', metric='spell_power_cost', before_expected=200,
                                     expected=200, expected_gain=0, tolerance=1, use_time_contrast=arms)
        _, [exp_cost] = behaviour_scenario(load_fixture_class_file(19), cost_entry)
        _, [exp_zero] = behaviour_scenario(load_fixture_class_file(19), zero_entry)
        v_cost = replace(judge_behaviour(base_verdict(exp_cost), FakeRun({exp_cost.model['before_label']: 200.0,
                                                                          exp_cost.model['after_label']: 50.0}),
                                         exp_cost), spell_id=cost_entry['spell'], build=BUILD)
        v_zero = replace(judge_behaviour(base_verdict(exp_zero), FakeRun({exp_zero.model['before_label']: 200.0,
                                                                          exp_zero.model['after_label']: 200.0}),
                                         exp_zero), spell_id=cost_entry['spell'], build=BUILD)
        labels = [v_cost.label, v_zero.label]
        self.assertEqual(clause_coverage([{'spell': cost_entry['spell'], 'clause': 'Your next spell costs $s3% less.',
                                           'kind': 'claim', 'labels': labels}],
                                         [v_cost, v_zero], BUILD).evidence[0][1], BEHAVIOUR)
        self.assertEqual(clause_coverage([{'spell': cost_entry['spell'], 'clause': 'Increases damage by 10%.',
                                           'kind': 'claim', 'labels': labels}],
                                         [v_cost, v_zero], BUILD).evidence[0][1], DATA)

    def cost_model(self, class_changes: dict, **changes):
        class_file = {**load_fixture_class_file(19), **class_changes}
        entry = cast_time_entry(metric='spell_power_cost', before_expected=200, expected=190, expected_gain=-10,
                                tolerance=0, **changes)
        return behaviour_scenario(class_file, entry)

    def test_the_plain_cost_class_key_marks_a_cost_read(self):
        scenario, [expectation] = self.cost_model({'use_time_plain_cost': True})
        plain, [unmarked] = self.cost_model({})
        self.assertEqual(expectation.model['use_time_contrast'],
                         {'arms': ['712678 behaviour_metric_delta cooldown'], 'gain': -10.0, 'plain_cost': True})
        self.assertNotIn('plain_cost', unmarked.model['use_time_contrast'])
        self.assertEqual(scenario, plain)

    def test_the_plain_cost_class_key_leaves_other_reads_unmarked(self):
        _, [cast_time] = behaviour_scenario({**load_fixture_class_file(19), 'use_time_plain_cost': True},
                                            cast_time_entry())
        self.assertNotIn('plain_cost', cast_time.model['use_time_contrast'])
        unopted = {key: value for key, value in cast_time_entry(metric='spell_power_cost', before_expected=200,
                                                                 expected=190, expected_gain=-10, tolerance=0).items()
                   if key != 'use_time_contrast'}
        _, [plain] = behaviour_scenario({**load_fixture_class_file(19), 'use_time_plain_cost': True}, unopted)
        self.assertNotIn('use_time_contrast', plain.model)

    def test_the_plain_cost_class_key_is_a_boolean(self):
        for value in ('yes', 1, ['cost']):
            with self.subTest(value=value), self.assertRaises(ValueError):
                self.cost_model({'use_time_plain_cost': value})


if __name__ == '__main__':
    unittest.main()
