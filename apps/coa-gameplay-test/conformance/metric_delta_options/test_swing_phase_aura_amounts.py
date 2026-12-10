import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict

THUNDERING_STRIKES = 16255
SUPPRESSOR = (THUNDERING_STRIKES, 0, -100)


def charge_entry(**changes) -> dict:
    entry = next(entry for entry in load_class_file(26)['behaviours']
                 if entry['spell'] == 680215 and entry.get('label_suffix') == 'charge_stacks_0')
    return {**entry, 'swing_phase_aura_amounts': True, **changes}


def without_option(entry: dict) -> dict:
    return {key: value for key, value in entry.items() if key != 'swing_phase_aura_amounts'}


def amount_steps(scenario: dict) -> list[int]:
    return [index for index, step in enumerate(scenario['steps'])
            if step['action'] == 'set_aura' and 'amount' in step]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SwingPhaseAuraAmountTests(unittest.TestCase):
    def test_each_attack_phase_sets_the_amount_after_its_aura_before_attacking(self):
        scenario, _ = behaviour_scenario(load_class_file(26), charge_entry())
        run.validate(scenario)
        steps = scenario['steps']
        amounts = amount_steps(scenario)
        self.assertEqual(len(amounts), 2)
        attacks = [index for index, step in enumerate(steps) if step['action'] == 'attack']
        self.assertEqual(len(attacks), 2)
        for amount, attack in zip(amounts, attacks):
            step = steps[amount]
            self.assertEqual((step['spell'], step['effect'], step['amount']), SUPPRESSOR)
            self.assertLess(amount, attack)
            aura = max(index for index in range(amount) if steps[index]['action'] == 'set_aura'
                       and steps[index]['spell'] == THUNDERING_STRIKES and 'amount' not in steps[index])
            self.assertTrue(all(steps[index]['action'] != 'attack' for index in range(aura, amount)))
        self.assertIn(str(list(SUPPRESSOR)), scenario['contract'])

    def test_without_the_option_a_swing_flow_keeps_its_scenario(self):
        scenario, _ = behaviour_scenario(load_class_file(26), without_option(charge_entry()))
        self.assertEqual(amount_steps(scenario), [])
        self.assertNotIn('phase aura amounts', scenario['contract'])

    def test_the_option_needs_swings_amounts_and_phase_auras(self):
        aspect = next(entry for entry in load_class_file(26)['behaviours'] if entry.get('attack_swings')
                      and 'phase_aura_amounts' not in entry)
        refused = (charge_entry(attack_swings=None),
                   {**aspect, 'swing_phase_aura_amounts': True},
                   charge_entry(after_auras=[[92123, 1, 'caster', 'caster']],
                                phase_aura_amounts=[[92123, 2, 4]]))
        for entry in refused:
            with self.subTest(entry=entry.get('label_suffix')), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(26), entry)
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(26), charge_entry(swing_phase_aura_amounts=1))

    def test_a_suppressed_plain_hit_passes_and_a_filtered_critical_hit_alerts(self):
        _, [expectation] = behaviour_scenario(load_class_file(26), charge_entry())
        before, after = expectation.model['before_label'], expectation.model['after_label']
        held = judge_behaviour(base_verdict(expectation), FakeRun({before: 0.0, after: 464.0}), expectation)
        self.assertEqual(held.status, 'ok', held.explanation)
        critical = judge_behaviour(base_verdict(expectation), FakeRun({before: 0.0, after: 0.0}), expectation)
        self.assertEqual(critical.status, 'alert', critical.explanation)
