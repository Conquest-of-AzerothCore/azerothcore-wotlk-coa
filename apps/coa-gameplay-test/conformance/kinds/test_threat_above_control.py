import unittest

from behaviours import behaviour_scenario
from compare import Verdict, judge_behaviour
from profile import DBC_DIR, load_fixture_class_file
import run
from test_behaviours import FakeRun

ENTRY = {'spell': 500610, 'name': 'Fel Torpedo (threat per damage above a control hit)',
         'kind': 'threat_above_control', 'label_suffix': 'threat_above_control',
         'quote': 'Generates a large amount of threat.', 'hit_spell': 500761, 'control_spell': 803715, 'samples': 5}
DAMAGE = (303.0, 290.0, 315.0, 298.0, 307.0)


def fel_torpedo_threat(damage: float) -> float:
    return damage * 3.25 + 225.0


def carve_threat(damage: float) -> float:
    return damage + 11.0


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ThreatAboveControlTests(unittest.TestCase):
    def expectation(self, **changes):
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), {**ENTRY, **changes})
        return expectation

    def judged(self, treatment=fel_torpedo_threat, control=carve_threat, failure=None, lost=None) -> Verdict:
        expectation = self.expectation()
        values = {}
        for arm, threat in (('treatment', treatment), ('control', control)):
            for index, labels in enumerate(expectation.model['samples'][arm]):
                damage = DAMAGE[index]
                values[labels['health before']] = 1000000.0
                values[labels['health after']] = 1000000.0 - (damage if lost is None else lost)
                values[labels['threat before']] = 0.0
                values[labels['threat after']] = threat(damage) if callable(threat) else threat[index]
                values[labels['cast_failure after']] = failure if failure is not None and arm == 'control' else 0.0
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'fake', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        return judge_behaviour(base, FakeRun(values), expectation)

    def test_each_sample_is_one_cast_at_its_own_dummy_after_a_step_along_the_line(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), ENTRY)
        run.validate(scenario)
        casts = [step for step in scenario['steps'] if step['action'] == 'cast']
        self.assertEqual([step['spell'] for step in casts], [500761, 803715] * 5)
        self.assertEqual(len({step['target'] for step in casts}), 10)
        self.assertEqual(len([step for step in scenario['steps'] if step['action'] == 'relocate']), 9)
        self.assertEqual([creature['distance'] for creature in scenario['creatures']],
                         [3.0 + 10.0 * position for position in range(10)])
        self.assertEqual((expectation.model['metric'], expectation.model['contrast']), ('threat', 'own_cast'))

    def test_a_hit_whose_threat_per_damage_lies_above_every_control_sample_passes(self):
        verdict = self.judged()
        self.assertEqual(verdict.status, 'ok')
        self.assertIn('direction only', verdict.explanation)

    def test_a_seeded_server_with_equal_threat_per_damage_alerts(self):
        self.assertEqual(self.judged(treatment=carve_threat).status, 'alert')

    def test_one_overlapping_sample_alerts(self):
        threats = [fel_torpedo_threat(damage) for damage in DAMAGE]
        threats[2] = carve_threat(DAMAGE[0]) / DAMAGE[0] * DAMAGE[2]
        self.assertEqual(self.judged(treatment=threats).status, 'alert')

    def test_a_failed_cast_or_a_hit_without_damage_is_unmeasured(self):
        self.assertEqual(self.judged(failure=12.0).status, 'unmeasured')
        self.assertEqual(self.judged(lost=0.0).status, 'unmeasured')

    def test_a_missing_read_is_not_judged(self):
        expectation = self.expectation()
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'fake', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        self.assertNotEqual(judge_behaviour(base, FakeRun({}), expectation).status, 'ok')

    def test_an_entry_outside_the_sample_range_or_without_another_control_is_refused(self):
        for changes in ({'samples': 2}, {'samples': 6}, {'samples': 4.0}, {'control_spell': 500761},
                        {'settle_ms': -1}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.expectation(**changes)

    LEARNED = {'learned_contrast': [92105], 'contrast_aura': 807728, 'opening_auras': [[800317, 1]],
               'hit_spell': 573292}

    def learned_values(self, expectation, treatment=2.8, control=1.0, aura=(1.0, 0.0)) -> dict:
        values = {}
        for arm, ratio, held in (('treatment', treatment, aura[0]), ('control', control, aura[1])):
            for index, labels in enumerate(expectation.model['samples'][arm]):
                values[labels['health before']] = 1000000.0
                values[labels['health after']] = 1000000.0 - DAMAGE[index]
                values[labels['threat before']] = 0.0
                values[labels['threat after']] = DAMAGE[index] * ratio
                values[labels['cast_failure after']] = 0.0
                values[labels['contrast aura']] = held
        return values

    def learned_verdict(self, values, expectation) -> Verdict:
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'fake', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        return judge_behaviour(base, FakeRun(values), expectation)

    def test_a_learned_contrast_casts_the_same_spell_and_learns_or_unlearns_before_each_arm(self):
        entry = {key: value for key, value in ENTRY.items() if key != 'control_spell'}
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), {**entry, **self.LEARNED})
        run.validate(scenario)
        steps = scenario['steps']
        casts = [step for step in steps if step['action'] == 'cast']
        self.assertEqual([step['spell'] for step in casts], [573292] * 10)
        self.assertEqual(len({step['target'] for step in casts}), 10)
        switches = [step['action'] for step in steps if step['action'] in ('learn', 'unlearn')
                    and step['spell'] == 92105]
        self.assertEqual(switches, ['learn', 'unlearn'] * 5)
        self.assertEqual([step['spell'] for step in steps if step['action'] == 'learn'].count(573292), 1)
        self.assertIn({'action': 'set_aura', 'actor': 'caster', 'spell': 800317, 'stacks': 1}, steps)
        self.assertEqual((expectation.model['contrast'], expectation.model['learned_contrast'],
                          expectation.model['contrast_aura']), ('learned', [92105], 807728))
        self.assertIn('unlearns them', scenario['contract'])
        verdict = self.learned_verdict(self.learned_values(expectation), expectation)
        self.assertEqual(verdict.status, 'ok')
        self.assertIn('learning [92105]', verdict.explanation)
        same = self.learned_verdict(self.learned_values(expectation, treatment=1.0), expectation)
        self.assertEqual(same.status, 'alert')
        unheld = self.learned_verdict(self.learned_values(expectation, aura=(1.0, 1.0)), expectation)
        self.assertEqual(unheld.status, 'alert')
        self.assertIn('present against the contrast', unheld.explanation)

    def test_without_a_learned_contrast_the_scenario_is_unchanged_and_bad_options_are_refused(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), ENTRY)
        self.assertNotIn('learned_contrast', expectation.model)
        self.assertEqual(expectation.model['contrast'], 'own_cast')
        self.assertFalse(any(step['action'] in ('unlearn', 'set_aura') for step in scenario['steps']))
        for changes in ({'contrast_aura': 807728}, {'opening_auras': [[800317, 1]]},
                        {**self.LEARNED, 'control_spell': 803715}, {**self.LEARNED, 'learned_contrast': []},
                        {**self.LEARNED, 'learned_contrast': [92105, 92105]},
                        {**self.LEARNED, 'contrast_aura': 0}, {**self.LEARNED, 'opening_auras': [[800317]]}):
            entry = {key: value for key, value in ENTRY.items()
                     if key != 'control_spell' or 'learned_contrast' not in changes}
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), {**entry, **changes})


if __name__ == '__main__':
    unittest.main()
