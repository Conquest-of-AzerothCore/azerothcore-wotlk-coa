import unittest

from behaviours import behaviour_scenario
from compare import Verdict, judge_behaviour
from kinds.aura_tick_period import tick_period_spec
from profile import CASTER, DBC_DIR, load_fixture_class_file
import run
from test_behaviours import FakeRun

SOULFREEZE = {
    'spell': 801724, 'kind': 'aura_tick_period', 'variant': 'tick_period', 'name': 'Soulfreeze',
    'quote': 'Launch a chain of frost at an enemy, dealing', 'amplitude': [801724, 0], 'stream': 'spell_damage',
    'event_spell': 801728, 'on': 'dummy', 'trigger_spell': 801724, 'trigger_target': 'dummy', 'window_ms': 3600,
    'poll_ms': 1, 'fixtures': [[22856, 'dummy'], [984954, 'caster']]}


def generated(**changes):
    return behaviour_scenario(load_fixture_class_file(23), {**SOULFREEZE, **changes})


def judged(entry: dict, ticks: list[float], failure: float = 0.0, start: float = 0.0, spacing: float = 10.0,
           doubled: bool = False) -> Verdict:
    _, [expectation] = generated(**entry)
    model = expectation.model
    values = {model['control_label']: 0.0, model['start_label']: start}
    if 'failure_label' in model:
        values[model['failure_label']] = failure
    for index, (time_label, events_label) in enumerate(model['reads']):
        now = start + index * spacing
        values[time_label] = now
        values[events_label] = float(sum((2 if doubled else 1) for tick in ticks if tick <= now))
    base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'fake', expectation.spell_id,
                   expectation.rank_id, expectation.check)
    return judge_behaviour(base, FakeRun(values), expectation)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AuraTickPeriodScenarioTests(unittest.TestCase):
    def test_the_period_comes_from_the_dbc_amplitude(self):
        _, [expectation] = generated()
        self.assertEqual(expectation.model['expected_ms'], 1000)
        self.assertEqual(expectation.displayed, '1000')
        self.assertEqual(expectation.model['metric'], 'spell_damage_count')
        self.assertEqual(expectation.label, '801724 behaviour_metric_delta tick_period')

    def test_an_effect_without_amplitude_is_refused(self):
        with self.assertRaises(ValueError):
            generated(amplitude=[801728, 0])

    def test_learns_and_fixtures_precede_the_control_read_and_the_power_follows_the_fixtures(self):
        scenario, [expectation] = generated(learn=[572023])
        steps = run.validate(scenario)['steps']
        index = {name: next(position for position, step in enumerate(steps) if test(step)) for name, test in (
            ('learn', lambda step: step['action'] == 'learn' and step['spell'] == 572023),
            ('fixture', lambda step: step['action'] == 'set_aura' and step['spell'] == 22856),
            ('control', lambda step: step.get('label') == expectation.model['control_label']),
            ('cast', lambda step: step['action'] == 'cast'),
            ('failure', lambda step: step.get('label') == expectation.model['failure_label']))}
        self.assertLess(index['learn'], index['fixture'])
        self.assertLess(index['fixture'], index['control'])
        self.assertLess(index['control'], index['cast'])
        self.assertEqual(index['failure'], len(steps) - 1)
        self.assertGreater(len(expectation.model['reads']), 300)

    def test_the_stream_selects_the_counted_metric_and_its_fields(self):
        scenario, [expectation] = generated(stream='spell_energize', on='caster', power=0, trigger_target='caster')
        control = next(step for step in scenario['steps'] if step.get('label') == expectation.model['control_label'])
        self.assertEqual((control['metric'], control['target'], control['power']), ('spell_energize_count', CASTER, 0))
        scenario, [expectation] = generated(stream='cooldown_modify', on=None)
        control = next(step for step in scenario['steps'] if step.get('label') == expectation.model['control_label'])
        self.assertEqual(control['metric'], 'spell_cooldown_modify_count')
        self.assertNotIn('target', control)

    def test_the_aura_apply_stream_counts_the_applications_on_the_named_unit(self):
        scenario, [expectation] = generated(stream='aura_apply', on='caster', event_spell=22856,
                                            trigger_target='caster')
        control = next(step for step in scenario['steps'] if step.get('label') == expectation.model['control_label'])
        self.assertEqual((control['actor'], control['metric'], control['spell']), (CASTER, 'aura_apply_count', 22856))
        self.assertNotIn('target', control)
        self.assertEqual(expectation.model['metric'], 'aura_apply_count')
        self.assertIn('new or refreshed applications of the aura', scenario['contract'])
        with self.assertRaises(ValueError):
            generated(stream='aura_apply', on=None)
        with self.assertRaises(ValueError):
            generated(stream='aura_apply', on='caster', power=0)
        self.assertEqual(judged({'stream': 'aura_apply', 'on': 'caster'}, [1000.0, 2000.0, 3000.0]).status, 'ok')

    def test_bad_layouts_are_refused(self):
        for changes in ({'stream': 'melee'}, {'stream': 'cooldown_modify'}, {'power': 0},
                        {'window_ms': 2900}, {'poll_ms': 50}, {'events': 1}, {'force_crit': 'magic'},
                        {'on': 'ally'}, {'control': 'yes'}, {'amplitude': [801724, 3]}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                generated(**changes)

    def test_force_crit_sets_the_rating_on_the_player(self):
        scenario, _ = generated(force_crit='spell')
        self.assertEqual(scenario['players'][0]['spell_crit_rating'], 100000)

    def test_a_pulled_tooltip_can_hold_the_quote(self):
        pulled = {'spell': 504402, 'quote': 'every $t1 sec', 'quote_spell': 705985, 'amplitude': [705985, 0],
                  'event_spell': 705985, 'trigger_spell': 803644, 'window_ms': 4800, 'poll_ms': 10, 'fixtures': []}
        _, [expectation] = generated(**pulled)
        self.assertEqual(expectation.model['expected_ms'], 1500)
        self.assertIn('705985', expectation.rule)
        with self.assertRaises(ValueError):
            generated(**{**pulled, 'quote_spell': 704347})
        with self.assertRaises(ValueError):
            generated(**{**pulled, 'quote_spell': None})

    def test_without_a_trigger_the_setup_casts_cause_the_ticks(self):
        strikes = [{'actor': 'dummy', 'spell': 41394, 'target': 'caster', 'wait_ms': 20}] * 3
        scenario, [expectation] = generated(trigger_spell=None, setup_casts=strikes, caster_health=100000)
        steps = run.validate(scenario)['steps']
        start = next(index for index, step in enumerate(steps) if step.get('label') == expectation.model['start_label'])
        health = next(index for index, step in enumerate(steps) if step['action'] == 'set_health')
        control = next(index for index, step in enumerate(steps)
                       if step.get('label') == expectation.model['control_label'])
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast']
        self.assertEqual(len(casts), 3)
        self.assertLess(health, control)
        self.assertLess(control, casts[0])
        self.assertLess(casts[-1], start)
        self.assertNotIn('failure_label', expectation.model)
        self.assertFalse(any(step.get('metric') == 'cast_failure' for step in steps))
        with self.assertRaises(ValueError):
            generated(trigger_spell=None)
        with self.assertRaises(ValueError):
            generated(caster_health=0)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AuraTickPeriodJudgeTests(unittest.TestCase):
    def test_a_stated_period_passes_and_ten_percent_off_alerts_both_ways(self):
        self.assertEqual(judged({}, [1000.0, 2000.0, 3000.0]).status, 'ok')
        self.assertEqual(judged({}, [1100.0, 2200.0, 3300.0]).status, 'alert')
        self.assertEqual(judged({}, [900.0, 1800.0, 2700.0]).status, 'alert')

    def test_a_doubled_application_alerts(self):
        self.assertEqual(judged({}, [1000.0, 2000.0, 3000.0], doubled=True).status, 'alert')

    def test_no_event_and_a_failed_trigger_are_unmeasured(self):
        self.assertEqual(judged({}, []).status, 'unmeasured')
        self.assertEqual(judged({}, [1000.0, 2000.0, 3000.0], failure=85.0).status, 'unmeasured')

    def test_a_first_event_inside_the_first_poll_is_anchored_at_the_start(self):
        self.assertEqual(judged({}, [0.0, 1000.0, 2000.0, 3000.0]).status, 'ok')

    def test_two_events_are_judged_as_one_gap(self):
        entry = {'events': 2, 'window_ms': 2200}
        self.assertEqual(judged(entry, [700.0, 1700.0]).status, 'ok')
        self.assertEqual(judged(entry, [700.0, 1800.0]).status, 'alert')
        self.assertEqual(judged(entry, [700.0]).status, 'unmeasured')

    def test_the_control_arm_reads_no_event(self):
        entry = {'control': True, 'label_suffix': 'tick_period_control'}
        self.assertEqual(judged(entry, []).status, 'ok')
        self.assertEqual(judged(entry, [1000.0]).status, 'alert')
        self.assertEqual(judged(entry, [], spacing=0.0).status, 'unmeasured')
        self.assertEqual(judged(entry, [], failure=85.0).status, 'unmeasured')


if __name__ == '__main__':
    unittest.main()


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AuraTickPeriodStacksTests(unittest.TestCase):
    def test_a_fixture_can_set_stacks_and_the_dummy_can_stand_farther(self):
        scenario, _ = generated(fixtures=[[22856, 'dummy'], [984954, 'caster', 100]], dummy_distance=20)
        run.validate(scenario)
        sets = {step['spell']: step['stacks'] for step in scenario['steps'] if step['action'] == 'set_aura'}
        self.assertEqual((sets[22856], sets[984954]), (1, 100))
        self.assertEqual(scenario['creatures'][0]['distance'], 20)
        self.assertIn("[984954, 'caster', 100]", scenario['contract'])
        self.assertIn('dummy 20 yd away', scenario['contract'])

    def test_without_stacks_or_distance_the_scenario_is_unchanged(self):
        scenario, _ = generated()
        self.assertEqual(scenario['creatures'][0]['distance'], 3)
        self.assertNotIn('yd away', scenario['contract'])

    def test_stacks_are_positive_and_the_distance_bounded(self):
        for changes in ({'fixtures': [[984954, 'caster', 0]]}, {'fixtures': [[984954, 'caster', 2, 3]]},
                        {'fixtures': [[984954]]}, {'dummy_distance': 0}, {'dummy_distance': 41},
                        {'dummy_distance': True}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                generated(**changes)
