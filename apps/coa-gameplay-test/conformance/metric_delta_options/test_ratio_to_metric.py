import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_class_file, load_fixture_class_file
import run
from test_behaviours import FakeRun, base_verdict


def ratio_entry(**changes) -> dict:
    return {'spell': 705911, 'name': 'Spiritual Traditions (regeneration while casting)', 'kind': 'metric_delta',
            'label_suffix': 'regen_casting', 'quote': 'Allows $s2% of your mana regeneration to continue while casting',
            'expected': 0.4, 'before_expected': 0, 'tolerance': 0.001, 'trigger_spell': 801663, 'target': 'caster',
            'metric': 'mana_regen_interrupted', 'fields': {}, 'ratio_to_metric': {'metric': 'mana_regen'},
            **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class RatioToMetricTests(unittest.TestCase):
    def test_each_judged_reading_is_followed_by_its_base_read(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), ratio_entry())
        run.validate(scenario)
        labels = [step.get('label') for step in scenario['steps']]
        for moment in ('before', 'after'):
            label = expectation.model[f'{moment}_label']
            base = scenario['steps'][labels.index(label) + 1]
            self.assertEqual((base['label'], base['actor'], base['metric']),
                             (f'{label} ratio base', 'caster', 'mana_regen'))
        self.assertIn('divided by mana_regen', scenario['contract'])

    def test_without_the_option_no_base_read_is_made(self):
        entry = {key: value for key, value in ratio_entry().items() if key != 'ratio_to_metric'}
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), entry)
        self.assertNotIn('ratio_to_metric', expectation.model)
        self.assertFalse(any(str(step.get('label', '')).endswith('ratio base') for step in scenario['steps']))

    def test_refused_inputs(self):
        for raw in ({}, [1], {'metric': 'mana_regen', 'other': 1}, {'metric': 'mana_regen_interrupted'},
                    {'metric': 'mana_regen', 'fields': [1]}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), ratio_entry(ratio_to_metric=raw))
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), ratio_entry(fields_sum={'power': 0}))

    def test_the_judge_reads_the_share(self):
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), ratio_entry())
        before, after = expectation.model['before_label'], expectation.model['after_label']

        def judged(before_value, before_base, after_value, after_base) -> str:
            reads = {before: before_value, f'{before} ratio base': before_base, after: after_value,
                     f'{after} ratio base': after_base}
            reads = {label: value for label, value in reads.items() if value is not None}
            return judge_behaviour(base_verdict(expectation), FakeRun(reads), expectation).status

        self.assertEqual(judged(0, 5.5, 2.2, 5.5), 'ok')
        self.assertEqual(judged(0, 5.5, 5.5, 5.5), 'alert')
        self.assertEqual(judged(0.5, 5.5, 2.2, 5.5), 'alert')
        self.assertEqual(judged(0, 5.5, 2.2, 0), 'alert')
        self.assertEqual(judged(0, 5.5, 2.2, None), 'alert')

    def test_increments_divide_the_after_phase_growth(self):
        entry = ratio_entry(ratio_to_metric={'metric': 'mana_regen', 'increments': True})
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), entry)
        before, after = expectation.model['before_label'], expectation.model['after_label']

        def judged(after_value, after_base) -> str:
            reads = {before: 0, f'{before} ratio base': 500, after: after_value, f'{after} ratio base': after_base}
            return judge_behaviour(base_verdict(expectation), FakeRun(reads), expectation).status

        self.assertEqual(judged(200, 1000), 'ok')
        self.assertEqual(judged(200, 500), 'alert')
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23),
                               ratio_entry(ratio_to_metric={'metric': 'mana_regen', 'increments': 1}))


SPLIT, KEPT = 804168, 28601


def event_ratio_entry(**ratio) -> dict:
    return ratio_entry(metric='spell_damage_total', fields={'spell': SPLIT}, expected=0.25,
                       ratio_to_metric={'metric': 'spell_damage_total', 'fields': {'spell': KEPT}, **ratio})


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ZeroBaseBeforeTests(unittest.TestCase):
    def judged(self, before_value, after_value, after_base, **ratio) -> str:
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), event_ratio_entry(increments=True, **ratio))
        before, after = expectation.model['before_label'], expectation.model['after_label']
        reads = {before: before_value, f'{before} ratio base': 0, after: after_value, f'{after} ratio base': after_base}
        return judge_behaviour(base_verdict(expectation), FakeRun(reads), expectation).status

    def test_a_zero_base_before_reading_is_judged_as_its_event_total(self):
        self.assertEqual(self.judged(0, 140, 560, zero_base_before=True), 'ok')

    def test_the_after_reading_stays_the_ratio_of_the_increments(self):
        self.assertEqual(self.judged(0, 140, 700, zero_base_before=True), 'alert')

    def test_mutant_events_without_the_spell_alert(self):
        self.assertEqual(self.judged(50, 190, 560, zero_base_before=True), 'alert')

    def test_without_the_key_the_zero_base_before_reading_is_not_judged_ok(self):
        self.assertNotEqual(self.judged(0, 140, 560), 'ok')

    def test_the_key_and_its_contract_reach_the_scenario(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23),
                                                     event_ratio_entry(increments=True, zero_base_before=True))
        self.assertEqual(expectation.model['ratio_to_metric']['zero_base_before'], expectation.model['before_label'])
        self.assertIn('base reads 0 is judged as its spell_damage_total total', scenario['contract'])

    def test_the_key_needs_increments_and_an_event_total(self):
        for entry in (event_ratio_entry(zero_base_before=True),
                      event_ratio_entry(increments=True, zero_base_before=1),
                      ratio_entry(ratio_to_metric={'metric': 'mana_regen', 'increments': True,
                                                   'zero_base_before': True})):
            with self.subTest(entry=entry['ratio_to_metric']), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), entry)


KNIGHT, CIRCLE, IMP_ENTRY = 17, 805677, 50301


def knight_entry(spell: int, suffix: str) -> dict:
    return next(item for item in load_class_file(KNIGHT)['behaviours']
                if item.get('spell') == spell and item.get('label_suffix') == suffix)


def trigger_casts(steps: list[dict]) -> list[int]:
    return [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == CIRCLE]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class BeforeTriggerBaseTests(unittest.TestCase):
    def test_the_base_of_a_phase_with_the_trigger_cast_is_read_right_before_it(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(KNIGHT), knight_entry(706758, 'shield_imp'))
        run.validate(scenario)
        steps = scenario['steps']
        labels = [step.get('label') for step in steps]
        casts = trigger_casts(steps)
        self.assertEqual(len(casts), 2)
        for moment, cast in zip(('before', 'after'), casts):
            label = expectation.model[f'{moment}_label']
            base = labels.index(f'{label} ratio base')
            self.assertEqual(base, cast - 1)
            self.assertLess(base, labels.index(label))
            self.assertEqual((steps[base]['metric'], steps[base]['entry']), ('owned_creature_max_health', IMP_ENTRY))
        self.assertIn('read right before the cast of 805677', scenario['contract'])

    def test_a_phase_without_the_trigger_cast_keeps_the_base_after_its_reading(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(KNIGHT), knight_entry(CIRCLE, 'heal_imp'))
        steps = scenario['steps']
        labels = [step.get('label') for step in steps]
        before, after = expectation.model['before_label'], expectation.model['after_label']
        self.assertEqual(labels.index(f'{before} ratio base'), labels.index(before) + 1)
        [cast] = trigger_casts(steps)
        self.assertEqual(labels.index(f'{after} ratio base'), cast - 1)
        self.assertEqual(steps[labels.index(after)]['caster_entry'], IMP_ENTRY)

    def test_mutant_without_the_key_the_base_follows_the_reading_after_the_imp_died(self):
        entry = knight_entry(CIRCLE, 'heal_imp')
        plain = {**entry, 'ratio_to_metric': {key: value for key, value in entry['ratio_to_metric'].items()
                                              if key != 'before_trigger'}}
        scenario, [expectation] = behaviour_scenario(load_class_file(KNIGHT), plain)
        labels = [step.get('label') for step in scenario['steps']]
        after = expectation.model['after_label']
        self.assertEqual(labels.index(f'{after} ratio base'), labels.index(after) + 1)
        self.assertNotIn('read right before the cast', scenario['contract'])

    def test_the_judge_divides_by_the_pre_cast_base(self):
        _, [expectation] = behaviour_scenario(load_class_file(KNIGHT), knight_entry(CIRCLE, 'heal_imp'))
        before, after = expectation.model['before_label'], expectation.model['after_label']

        def judged(after_value, after_base) -> str:
            reads = {before: 0, f'{before} ratio base': 678, after: after_value, f'{after} ratio base': after_base}
            reads = {label: value for label, value in reads.items() if value is not None}
            return judge_behaviour(base_verdict(expectation), FakeRun(reads), expectation).status

        self.assertEqual(judged(169, 678), 'ok')
        self.assertEqual(judged(101, 678), 'alert')
        self.assertEqual(judged(169, None), 'alert')

    def test_refused_inputs(self):
        entry = knight_entry(CIRCLE, 'heal_imp')
        for raw in ({**entry['ratio_to_metric'], 'before_trigger': 1},
                    {**entry['ratio_to_metric'], 'increments': True}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(KNIGHT), {**entry, 'ratio_to_metric': raw})


def stats_entry(**changes) -> dict:
    return {'spell': 705911, 'name': 'Spiritual Traditions (maximum health over two stats)', 'kind': 'metric_delta',
            'label_suffix': 'health_stats', 'quote': 'Allows $s2% of your mana regeneration to continue while casting',
            'expected': 5, 'before_expected': 0, 'expected_gain': 5, 'tolerance': 0.01, 'trigger_spell': 801663,
            'target': 'caster', 'metric': 'max_health', 'fields': {},
            'ratio_to_metric': {'metric': 'stat', 'fields': {'stat': 3}, 'sum_fields': {'stat': 1}}, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class RatioToSumTests(unittest.TestCase):
    def test_each_judged_reading_is_followed_by_both_base_reads(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), stats_entry())
        run.validate(scenario)
        steps = scenario['steps']
        labels = [step.get('label') for step in steps]
        for moment in ('before', 'after'):
            label = expectation.model[f'{moment}_label']
            index = labels.index(label)
            self.assertEqual([(step['label'], step['metric'], step['stat']) for step in steps[index + 1:index + 3]],
                             [(f'{label} ratio base', 'stat', 3), (f'{label} ratio base part', 'stat', 1)])
        self.assertIn('divided by the sum of stat', scenario['contract'])

    def test_the_gain_is_judged_over_the_summed_divisor(self):
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), stats_entry())
        before, after = expectation.model['before_label'], expectation.model['after_label']

        def judged(after_value, after_part=53.0) -> str:
            reads = {before: 4380.0, f'{before} ratio base': 93.0, f'{before} ratio base part': 53.0,
                     after: after_value, f'{after} ratio base': 93.0, f'{after} ratio base part': after_part}
            reads = {label: value for label, value in reads.items() if value is not None}
            return judge_behaviour(base_verdict(expectation), FakeRun(reads), expectation).status

        self.assertEqual(judged(4380.0 + 730), 'ok')
        self.assertEqual(judged(4380.0), 'alert')
        self.assertEqual(judged(4380.0 + 1460), 'alert')
        self.assertEqual(judged(4380.0 + 530), 'alert')
        self.assertEqual(judged(4380.0 + 730, None), 'alert')

    def test_a_sum_with_increments_or_of_the_base_itself_is_refused(self):
        for raw in ({'metric': 'stat', 'fields': {'stat': 3}, 'sum_fields': {'stat': 3}},
                    {'metric': 'stat', 'fields': {'stat': 3}, 'sum_fields': {}},
                    {'metric': 'stat', 'fields': {'stat': 3}, 'sum_fields': {'stat': 1}, 'increments': True}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), stats_entry(ratio_to_metric=raw))


def short_circuit_entry(**changes) -> dict:
    entry = next(entry for entry in load_class_file(28)['behaviours']
                 if entry['spell'] == 807846 and entry.get('label_suffix') == 'short_circuit_share')
    return {**entry, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class BaseActorTests(unittest.TestCase):
    def test_the_base_is_read_on_the_named_actor_right_after_each_judged_reading(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(28), short_circuit_entry())
        run.validate(scenario)
        labels = [step.get('label') for step in scenario['steps']]
        for moment in ('before', 'after'):
            label = expectation.model[f'{moment}_label']
            self.assertEqual(scenario['steps'][labels.index(label)]['actor'], 'caster')
            base = scenario['steps'][labels.index(label) + 1]
            self.assertEqual((base['label'], base['actor'], base['metric']),
                             (f'{label} ratio base', 'dummy', 'max_health'))
        self.assertIn('divided by max_health {} of dummy', scenario['contract'])

    def test_the_actor_is_another_unit_without_a_summed_or_early_base(self):
        ratio = {'metric': 'max_health', 'fields': {}}
        for raw in ({**ratio, 'actor': 'caster'}, {**ratio, 'actor': ''}, {**ratio, 'actor': 3},
                    {**ratio, 'actor': 'dummy', 'before_trigger': True},
                    {**ratio, 'actor': 'dummy', 'sum_fields': {'x': 1}}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(28), short_circuit_entry(ratio_to_metric=raw))

    def test_two_percent_of_the_maximum_health_passes_and_two_ticks_alert(self):
        _, [expectation] = behaviour_scenario(load_class_file(28), short_circuit_entry())
        before, after = expectation.model['before_label'], expectation.model['after_label']
        for damage, status in ((2000.0, 'ok'), (4000.0, 'alert'), (0.0, 'alert')):
            reads = {before: 0.0, f'{before} ratio base': 100000.0, after: damage, f'{after} ratio base': 100000.0}
            with self.subTest(damage=damage):
                self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(reads), expectation).status,
                                 status)


if __name__ == '__main__':
    unittest.main()
