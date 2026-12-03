from pathlib import Path
import sys
import unittest

from behaviours import behaviour_scenario
from compare import Verdict, judge_behaviour
from profile import CASTER, DBC_DIR, load_class_file

sys.path.append(str(Path(__file__).resolve().parents[1]))
import run
from values import Expectation

GUARDIAN = 18
HEROISM_TALENT = 705323
HEROISM_AURA = 707822
PULVERIZE = 800311


class SeededRun:
    def __init__(self, values):
        self.values = values
        self.key = 'seeded'
        self.status = 'completed'
        self.message = ''
        self.steps = []
        self.max_step_ms = None
        self.cast_failures = {}


def base_verdict(expectation: Expectation) -> Verdict:
    return Verdict(expectation.label, 'alert', None, None, None, None, '', 'seeded-key', expectation.spell_id,
                   expectation.rank_id, expectation.check)


def heroism_entry(**changes) -> dict:
    return {'spell': HEROISM_TALENT, 'name': 'Heroism (Pulverize is free of cost)', 'kind': 'cost_gate',
            'variant': 'pulverize', 'quote': 'your next 2 Pulverizes or Broad Sweeps within $707822d are free of cost.',
            'gated_spell': PULVERIZE, 'resource': 'power', 'reduction': 45, 'target': 'dummy',
            'talent_aura': HEROISM_AURA, 'talent_aura_each_arm': True, **changes}


def label(arm: str) -> str:
    return f'{HEROISM_TALENT} cost_gate {PULVERIZE} {arm}'


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CostGatePowerChargesTests(unittest.TestCase):
    def setUp(self):
        self.scenario, self.expectations = behaviour_scenario(load_class_file(GUARDIAN), heroism_entry(charges=2))
        self.steps = run.validate(self.scenario)['steps']
        self.by_label = {expectation.label: expectation for expectation in self.expectations}

    def test_the_chain_spends_two_charges_then_refuses_for_power(self):
        self.assertEqual([self.by_label[label(arm)].displayed for arm in ('with', 'cast_2', 'cast_2 aura', 'cast_3')],
                         ['0', '0', '0', '85'])
        self.assertNotIn(label('cast_4'), self.by_label)

    def test_the_chain_sets_no_fresh_aura_and_holds_the_reduced_power(self):
        labels = [step.get('label') for step in self.steps]
        between = self.steps[labels.index(label('with')):labels.index(label('cast_3'))]
        self.assertFalse([step for step in between if step['action'] == 'set_aura'])
        self.assertEqual(sum(step['action'] == 'cast' for step in between), 2)
        powers = [step['value'] for step in between if step['action'] == 'set_power' and step['actor'] == CASTER]
        self.assertEqual(powers, [0, 0])
        self.assertLess(labels.index(label('cast_2')), labels.index(label('cast_2 aura')))
        self.assertIn('cast 3 is refused', self.scenario['contract'])

    def test_a_third_free_cast_or_a_kept_aura_alerts(self):
        for arm, value in (('cast_3', 0.0), ('cast_2', 85.0), ('cast_2 aura', 1.0)):
            expectation = self.by_label[label(arm)]
            with self.subTest(arm=arm):
                verdict = judge_behaviour(base_verdict(expectation), SeededRun({expectation.label: value}),
                                          expectation)
                self.assertEqual(verdict.status, 'alert')

    def test_a_three_charge_mutant_expects_a_third_free_cast(self):
        _, expectations = behaviour_scenario(load_class_file(GUARDIAN), heroism_entry(charges=3))
        by_label = {expectation.label: expectation.displayed for expectation in expectations}
        self.assertEqual((by_label[label('cast_3')], by_label[label('cast_4')]), ('0', '85'))

    def test_without_charges_the_scenario_is_unchanged_by_the_chain(self):
        scenario, expectations = behaviour_scenario(load_class_file(GUARDIAN), heroism_entry())
        self.assertFalse([item for item in expectations if ' cast_' in item.label])
        self.assertNotIn('cast 3 is refused', scenario['contract'])

    def test_power_charges_refuse_arms_the_chain_would_spend(self):
        for changes in ({'talent_aura_each_arm': False}, {'next_arm': True}, {'charges': 0}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(GUARDIAN), heroism_entry(**{'charges': 2, **changes}))


if __name__ == '__main__':
    unittest.main()
