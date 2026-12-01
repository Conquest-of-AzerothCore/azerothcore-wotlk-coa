import unittest

from behaviours import behaviour_scenario
from compare import Verdict, judge_behaviour
from profile import DBC_DIR, load_fixture_class_file
import run
from test_behaviours import FakeRun


def bounce_entry(**changes) -> dict:
    return {'spell': 560596, 'name': 'Crypt Keeper (reduced value per enemy struck)', 'kind': 'bounce_amounts',
            'label_suffix': 'reduced_value', 'quote': 'at ${-($800343f1-1)*100}% reduced value per enemy struck.',
            'cast_spell': 501886, 'hit_spell': 800343, 'distances': [5, 8, 11], 'cast_wait_ms': 3600,
            'cast_power': 1373, 'caster_auras': [984954, 823764], **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class BounceAmountsTests(unittest.TestCase):
    def judged(self, control: list[tuple[float, float]], treatment: list[tuple[float, float]]) -> Verdict:
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), bounce_entry())
        values = {}
        for arm, rows in (('control', control), ('treatment', treatment)):
            for labels, (total, count) in zip(expectation.model['reads'][arm], rows):
                values[labels[0]], values[labels[1]] = total, count
        for labels, (total, count), (before_total, before_count) in zip(expectation.model['reads']['treatment'],
                                                                          treatment, control):
            values[labels[0]], values[labels[1]] = before_total + total, before_count + count
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'fake', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        return judge_behaviour(base, FakeRun(values), expectation)

    def test_the_dummies_and_both_arms_are_placed(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), bounce_entry())
        run.validate(scenario)
        self.assertEqual([creature['distance'] for creature in scenario['creatures']], [5.0, 8.0, 11.0, 27.0])
        self.assertEqual([round(ratio, 4) for ratio in expectation.model['ratios']], [0.7, 0.49])
        learned = [step['spell'] for step in scenario['steps'] if step['action'] == 'learn']
        self.assertEqual(learned[-1], 560596)

    def test_the_stated_bounces_pass_and_mutants_alert(self):
        control = [(2088.0, 6.0), (0.0, 0.0), (0.0, 0.0), (0.0, 0.0)]
        stated = [(2088.0, 6.0), (1458.0, 6.0), (1020.0, 6.0), (0.0, 0.0)]
        self.assertEqual(self.judged(control, stated).status, 'ok')
        unreduced = [(2088.0, 6.0), (2088.0, 6.0), (2088.0, 6.0), (0.0, 0.0)]
        self.assertEqual(self.judged(control, unreduced).status, 'alert')
        unbounced = [(2088.0, 6.0), (0.0, 0.0), (0.0, 0.0), (0.0, 0.0)]
        self.assertEqual(self.judged(control, unbounced).status, 'alert')
        far = [(2088.0, 6.0), (1458.0, 6.0), (1020.0, 6.0), (348.0, 1.0)]
        self.assertEqual(self.judged(control, far).status, 'alert')
        bounced_control = [(2088.0, 6.0), (1458.0, 6.0), (0.0, 0.0), (0.0, 0.0)]
        self.assertEqual(self.judged(bounced_control, stated).status, 'alert')

    def test_dummies_out_of_order_are_refused(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), bounce_entry(distances=[8, 5, 11]))


def precision_entry(**changes) -> dict:
    return {'spell': 524867, 'name': 'Hunting with Precision', 'kind': 'bounce_amounts',
            'label_suffix': 'ricochet_damage',
            'quote': 'Your Hunting Shot now deals $s1% increased damage for each subsequent target it ricochets to.',
            'cast_spell': 547205, 'hit_spell': 547205, 'distances': [10, 14, 18], 'cast_wait_ms': 3500,
            'cast_power': 100, 'caster_auras': [10031], 'modifier': 'damage_multiplier', 'casts': 8, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class BounceAmountsModifierTests(unittest.TestCase):
    def judged(self, control: list[tuple[float, float]], treatment: list[tuple[float, float]]) -> Verdict:
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), precision_entry())
        values = {}
        for labels, (total, count) in zip(expectation.model['reads']['control'], control):
            values[labels[0]], values[labels[1]] = total, count
        for labels, (total, count), (before_total, before_count) in zip(expectation.model['reads']['treatment'],
                                                                          treatment, control):
            values[labels[0]], values[labels[1]] = before_total + total, before_count + count
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'fake', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        return judge_behaviour(base, FakeRun(values), expectation)

    def test_both_arms_cast_eight_times_and_read_non_critical_hits(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), precision_entry())
        steps = run.validate(scenario)['steps']
        model = expectation.model
        self.assertEqual([round(ratio, 4) for ratio in model['ratios']], [1.25, 1.5625])
        self.assertEqual(model['control_ratios'], [1.0, 1.0])
        self.assertEqual(model['modifier'], 'damage_multiplier')
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == 547205]
        learn = next(index for index, step in enumerate(steps) if step['action'] == 'learn' and step['spell'] == 524867)
        self.assertEqual((len(casts), sum(index < learn for index in casts)), (16, 8))
        reads = [step for step in steps if step.get('metric') in ('spell_damage_total', 'spell_damage_count')]
        self.assertTrue(reads and all(step['critical'] is False for step in reads))
        self.assertIn('SPELLMOD_DAMAGE_MULTIPLIER of +25%', scenario['contract'])

    def test_the_stated_multiplier_passes_and_mutants_alert(self):
        control = [(2400.0, 8.0), (2400.0, 8.0), (2400.0, 8.0), (0.0, 0.0)]
        stated = [(2400.0, 8.0), (3000.0, 8.0), (3750.0, 8.0), (0.0, 0.0)]
        self.assertEqual(self.judged(control, stated).status, 'ok')
        swapped = [(2400.0, 8.0), (3750.0, 8.0), (3000.0, 8.0), (0.0, 0.0)]
        self.assertEqual(self.judged(control, swapped).status, 'ok')
        self.assertEqual(self.judged(control, control).status, 'alert')
        additive = [(2400.0, 8.0), (3000.0, 8.0), (3600.0, 8.0), (0.0, 0.0)]
        self.assertEqual(self.judged(control, additive).status, 'ok')
        halved = [(2400.0, 8.0), (2700.0, 8.0), (3037.5, 8.0), (0.0, 0.0)]
        self.assertEqual(self.judged(control, halved).status, 'alert')
        unbounced = [(2400.0, 8.0), (0.0, 0.0), (0.0, 0.0), (0.0, 0.0)]
        self.assertEqual(self.judged(unbounced, stated).status, 'alert')
        far = [(2400.0, 8.0), (3000.0, 8.0), (3750.0, 8.0), (300.0, 1.0)]
        self.assertEqual(self.judged(control, far).status, 'alert')
        boosted_control = [(2400.0, 8.0), (3000.0, 8.0), (3750.0, 8.0), (0.0, 0.0)]
        self.assertEqual(self.judged(boosted_control, [(2400.0, 8.0), (3000.0, 8.0), (3750.0, 8.0), (0.0, 0.0)]).status,
                         'alert')

    def test_a_modifier_entry_is_checked(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), precision_entry(modifier='other'))
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), bounce_entry(casts=2))
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), bounce_entry(modifier='damage_multiplier'))

    def test_the_plain_entry_keeps_its_model(self):
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), bounce_entry())
        self.assertNotIn('modifier', expectation.model)
        self.assertNotIn('control_ratios', expectation.model)
