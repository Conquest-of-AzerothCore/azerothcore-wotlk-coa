import unittest

from behaviours import behaviour_scenario
from compare import Verdict, judge_behaviour
from profile import CASTER, DBC_DIR, load_fixture_class_file
import run
from test_cost_gate_relocate import libram_entry

ELUDE = {'spell': 804939, 'name': 'Excessive But Necessary (Elude cooldown -4 sec)', 'kind': 'cost_gate',
         'label_suffix': 'elude', 'quote': 'Reduces the cooldown of Elude and Knockout by $/1000;s1 sec.',
         'gated_spell': 801345, 'resource': 'cooldown', 'reduction': 4000, 'margin_ms': 400, 'target': 'caster'}
CANCEL = {'action': 'cancel_aura', 'actor': CASTER, 'spell': 801345}
NOT_READY = 67.0


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CostGateCooldownOnEventTests(unittest.TestCase):
    def built(self):
        return behaviour_scenario(load_fixture_class_file(23), ELUDE)

    def test_the_gated_aura_is_cancelled_right_after_each_priming_cast(self):
        scenario, _ = self.built()
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps)
                 if step['action'] == 'cast' and step['spell'] == 801345]
        cancels = [index for index, step in enumerate(steps) if step == CANCEL]
        self.assertTrue(cancels)
        self.assertTrue(all(steps[index - 1]['action'] == 'cast' and steps[index - 1]['spell'] == 801345
                            for index in cancels))
        self.assertLess(len(cancels), len(casts))
        self.assertIn('SPELL_ATTR0_COOLDOWN_ON_EVENT', scenario['contract'])

    def test_a_spell_without_the_attribute_gets_no_cancel(self):
        scenario, _ = behaviour_scenario(load_fixture_class_file(19), libram_entry())
        self.assertFalse([step for step in scenario['steps'] if step['action'] == 'cancel_aura'
                          and step['spell'] == libram_entry()['gated_spell']])
        self.assertNotIn('COOLDOWN_ON_EVENT', scenario['contract'])

    def judged(self, refused_arm: str | None = None) -> list[str]:
        from test_behaviours import FakeRun
        _, expectations = self.built()
        statuses = []
        for expectation in expectations:
            value = float(expectation.displayed)
            if refused_arm is not None and expectation.model.get('arm') == refused_arm:
                value = NOT_READY
            base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'fake', expectation.spell_id,
                           expectation.rank_id, expectation.check)
            statuses.append(judge_behaviour(base, FakeRun({expectation.label: value}), expectation).status)
        return statuses

    def test_the_stated_cooldown_reads_ok_and_a_with_arm_still_not_ready_alerts(self):
        self.assertEqual(set(self.judged()), {'ok'})
        self.assertIn('alert', self.judged('with'))


if __name__ == '__main__':
    unittest.main()
