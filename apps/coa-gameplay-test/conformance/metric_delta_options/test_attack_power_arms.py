from functools import cache
from types import SimpleNamespace
import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from hits import TIMEOUT_MARGIN_MS
from metric_delta_options.attack_power_arms import parse, recast_block
from profile import DBC_DIR, load_fixture_class_file
import run
from test_behaviours import FakeRun, base_verdict

SPELL = 300235
AURA = 35785
ARMS = {'aura': AURA, 'wait_ms': 3600, 'source': 'Attack Power 980 35785, its gain read'}


def armor_entry(**changes) -> dict:
    return {'spell': SPELL, 'name': 'Death Commander (armor at two attack powers)', 'kind': 'metric_delta',
            'label_suffix': 'armor_arms', 'quote': "to increase your and your Undead minion's haste",
            'expected': 1, 'before_expected': 0, 'tolerance': 0.01, 'trigger_spell': 500237, 'target': 'caster',
            'metric': 'armor', 'fields': {}, 'wait_ms': 3600, 'attack_power_arms': ARMS, **changes}


def recast_entry(**changes) -> dict:
    return armor_entry(**{'label_suffix': 'max_arms', 'metric': 'spell_damage_max',
                          'fields': {'spell': 500237, 'target': 'dummy'}, 'cast_in_before': False,
                          'select_dummy': True, 'attack_power_arms': {**ARMS, 'recast': True}, **changes})


@cache
def armed():
    _, [expectation] = behaviour_scenario(load_fixture_class_file(23), armor_entry())
    return expectation


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AttackPowerArmsTests(unittest.TestCase):
    def test_each_arm_reads_attack_power_around_the_fixture_aura_and_the_metric_at_the_high_power(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), armor_entry())
        run.validate(scenario)
        steps = scenario['steps']
        labels = [step.get('label') for step in steps]
        recorded = expectation.model['attack_power_arms']
        before = labels.index(expectation.model['before_label'])
        after = labels.index(expectation.model['after_label'])
        learn = max(index for index, step in enumerate(steps) if step['action'] == 'learn' and step['spell'] == SPELL)
        control = steps[before + 1:before + 7]
        self.assertEqual([step['action'] for step in control], ['assert', 'set_aura', 'wait', 'assert', 'assert',
                                                                'set_aura'])
        self.assertEqual([control[1]['stacks'], control[5]['stacks']], [1, 0])
        self.assertEqual({control[1]['spell'], control[5]['spell']}, {AURA})
        self.assertEqual(control[2]['ms'], 3600)
        self.assertEqual([control[0]['label'], control[3]['label']],
                         [recorded['power']['control low'], recorded['power']['control high']])
        self.assertEqual(control[4]['label'], recorded['reads']['control high'])
        self.assertEqual(control[4]['metric'], 'armor')
        self.assertLess(before + 6, learn)
        learned = steps[after + 1:after + 6]
        self.assertEqual([step.get('label') for step in learned],
                         [recorded['power']['learned low'], None, None, recorded['power']['learned high'],
                          recorded['reads']['learned high']])
        self.assertEqual(learned[1]['stacks'], 1)
        self.assertIn('Attack power arms', scenario['contract'])

    def test_an_entry_without_the_option_is_unchanged(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23),
                                                     armor_entry(attack_power_arms=None))
        self.assertNotIn('attack_power_arms', expectation.model)
        self.assertFalse(any(step.get('spell') == AURA for step in scenario['steps']))

    def test_a_false_recast_is_the_entry_without_the_key(self):
        plain, [plain_expectation] = behaviour_scenario(load_fixture_class_file(23), armor_entry())
        unset, [unset_expectation] = behaviour_scenario(load_fixture_class_file(23),
                                                        armor_entry(attack_power_arms={**ARMS, 'recast': False}))
        self.assertEqual(unset, plain)
        self.assertEqual(unset_expectation.model, plain_expectation.model)

    def test_recast_repeats_the_treatment_cast_block_between_the_high_attack_power_and_its_reading(self):
        scenario, [expectation] = behaviour_scenario(load_fixture_class_file(23), recast_entry())
        run.validate(scenario)
        steps = scenario['steps']
        labels = [step.get('label') for step in steps]
        recorded = expectation.model['attack_power_arms']
        self.assertTrue(recorded['recast'])
        after = labels.index(expectation.model['after_label'])
        expired = max(index for index, label in enumerate(labels[:after])
                      if label == 'let the first effect fully expire')
        block = steps[expired + 1:after]
        self.assertIn({'action': 'cast', 'actor': 'caster', 'spell': 500237, 'target': 'caster'}, block)
        before = labels.index(expectation.model['before_label'])
        self.assertEqual([step['action'] for step in steps[before + 1:before + 7]],
                         ['assert', 'set_aura', 'wait', 'assert', 'assert', 'set_aura'])
        high = labels.index(recorded['power']['learned high'])
        self.assertEqual(labels.index(recorded['power']['learned low']), after + 1)
        self.assertEqual(steps[high + 1:high + 1 + len(block)], block)
        self.assertEqual(labels[high + 1 + len(block)], recorded['reads']['learned high'])
        self.assertEqual(high + 2 + len(block), len(steps))
        self.assertIn('Recast:', scenario['contract'])
        self.assertNotIn('timeout_ms', scenario)

    def test_recast_relabels_a_read_of_the_repeated_block(self):
        steps = [{'action': 'wait', 'label': 'let the first effect fully expire', 'ms': 500},
                 {'action': 'cast', 'actor': 'caster', 'spell': 500237, 'target': 'caster'},
                 {'action': 'assert', 'label': 'pet engaged', 'actor': 'caster', 'metric': 'pet_entry'},
                 {'action': 'wait', 'label': 'pet attacks', 'ms': 6000},
                 {'action': 'assert', 'label': 'after', 'actor': 'caster', 'metric': 'spell_damage_max'}]
        entry = parse({**ARMS, 'recast': True})
        self.assertTrue(entry['recast'])
        self.assertEqual([step.get('label') for step in recast_block(SimpleNamespace(spell=SPELL), steps, 'after')],
                         [None, 'pet engaged attack_power_arms recast', 'pet attacks'])
        with self.assertRaisesRegex(ValueError, 'no treatment cast block'):
            recast_block(SimpleNamespace(spell=SPELL), [steps[0], *steps[2:]], 'after')

    def test_recast_times_a_scenario_whose_waits_pass_the_untimed_limit(self):
        scenario, _ = behaviour_scenario(load_fixture_class_file(23),
                                         recast_entry(attack_power_arms={**ARMS, 'wait_ms': 40000, 'recast': True}))
        waited = sum(step['ms'] for step in scenario['steps'] if step['action'] == 'wait')
        self.assertEqual(scenario['timeout_ms'], waited + TIMEOUT_MARGIN_MS)

    def recast_judged(self, repeated=51265.0, **reads):
        _, [expectation] = behaviour_scenario(load_fixture_class_file(23), recast_entry())
        recorded = expectation.model['attack_power_arms']
        found = {expectation.model['before_label']: 0.0, expectation.model['after_label']: 101.0,
                 recorded['reads']['control high']: 0.0, recorded['reads']['learned high']: 301.0,
                 'pet engaged': 51265.0, 'pet engaged attack_power_arms recast': repeated, **reads}
        found.update(zip((recorded['power'][arm] for arm in ('control low', 'control high', 'learned low',
                                                             'learned high')), (379.0, 1379.0, 379.0, 1379.0)))
        return judge_behaviour(base_verdict(expectation), FakeRun(found), expectation)

    def test_a_recast_judges_the_running_maximum_and_voids_a_repeated_read_that_differs(self):
        self.assertEqual(self.recast_judged().status, 'ok')
        self.assertEqual(self.recast_judged(**{'300235 spell_damage_max learned high': 101.0}).status, 'alert')
        self.assertEqual(self.recast_judged(repeated=0.0).status, 'unmeasured')

    def judged(self, before=270.0, after=300.0, control=270.0, learned=340.0, powers=(3100.0, 4080.0, 3100.0, 4080.0),
               drop=None):
        expectation = armed()
        recorded = expectation.model['attack_power_arms']
        found = {expectation.model['before_label']: before, expectation.model['after_label']: after,
                 recorded['reads']['control high']: control, recorded['reads']['learned high']: learned}
        found.update(zip((recorded['power'][arm] for arm in ('control low', 'control high', 'learned low',
                                                             'learned high')), powers))
        if drop:
            found.pop(drop(recorded))
        return judge_behaviour(base_verdict(expectation), FakeRun(found), expectation)

    def test_a_positive_gain_rising_with_attack_power_is_ok_without_asserting_the_before_value(self):
        verdict = self.judged()
        self.assertEqual(verdict.status, 'ok')
        self.assertEqual(verdict.detail['arm_gains'], [30.0, 70.0])
        self.assertEqual(verdict.detail['attack_power'], [3100.0, 4080.0, 3100.0, 4080.0])

    def test_a_flat_bonus_alerts(self):
        self.assertEqual(self.judged(learned=300.0).status, 'alert')

    def test_no_bonus_alerts(self):
        self.assertEqual(self.judged(after=270.0, learned=270.0).status, 'alert')
        self.assertEqual(self.judged(after=270.0, learned=320.0).status, 'alert')

    def test_a_falling_gain_alerts(self):
        self.assertEqual(self.judged(learned=290.0).status, 'alert')

    def test_attack_powers_that_do_not_compare_the_same_two_levels_void_the_trial(self):
        for powers in ((3100.0, 3100.0, 3100.0, 3100.0), (3100.0, 4080.0, 3200.0, 4080.0),
                       (3100.0, 4080.0, 3100.0, 4180.0), (3100.0, 3000.0, 3100.0, 3000.0)):
            with self.subTest(powers=powers):
                self.assertEqual(self.judged(powers=powers).status, 'unmeasured')

    def test_a_missing_read_voids_the_trial(self):
        for drop in (lambda recorded: recorded['reads']['control high'],
                     lambda recorded: recorded['power']['learned high']):
            with self.subTest(drop=drop):
                self.assertEqual(self.judged(drop=drop).status, 'unmeasured')

    def test_refused_inputs(self):
        for raw in ({**ARMS, 'wait_ms': 0}, {**ARMS, 'aura': True}, {**ARMS, 'source': ' '}, {**ARMS, 'extra': 1},
                    {key: ARMS[key] for key in ARMS if key != 'wait_ms'}, AURA):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                parse(raw)
        for changes in ({'expected_gain': 1}, {'after_at_least': 1}, {'metric': 'attack_power'}):
            with self.subTest(changes=changes), self.assertRaisesRegex(ValueError, 'attack_power_arms'):
                behaviour_scenario(load_fixture_class_file(23), armor_entry(**changes))
        with self.assertRaisesRegex(ValueError, 'recast is true or false'):
            parse({**ARMS, 'recast': 1})

    def test_an_event_log_is_refused_without_recast_and_a_total_or_a_cast_in_before_with_it(self):
        refused = (
            ('an event log', recast_entry(metric='spell_damage_total', attack_power_arms=ARMS)),
            ('an event log', recast_entry(attack_power_arms=ARMS)),
            ('an event log', armor_entry(metric='melee_damage_total', fields={'target': 'dummy'})),
            ('running maximum', recast_entry(metric='spell_damage_total')),
            ('running maximum', recast_entry(metric='armor', fields={})),
            ('cast_in_before false', recast_entry(cast_in_before=True)),
        )
        for message, entry in refused:
            with self.subTest(metric=entry['metric'], message=message), self.assertRaisesRegex(ValueError, message):
                behaviour_scenario(load_fixture_class_file(23), entry)


if __name__ == '__main__':
    unittest.main()
