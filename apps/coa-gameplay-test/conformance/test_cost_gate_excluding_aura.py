import unittest

from behaviours import behaviour_scenario
from compare import Verdict, judge_behaviour
from profile import CASTER, DBC_DIR, load_class_file
import run
from test_cost_gate_cast_end import MOONMANCER

WARDEN_ASPECT = 801128
STAR_CHARGED = {'kind': 'cost_gate', 'spell': 500608, 'name': 'Star-Charged (Aspect of the Warden cooldown -5 sec)',
                'label_suffix': 'warden', 'quote': 'Reduces the cooldown of your Aspects by $/1000;s1 sec.',
                'gated_spell': WARDEN_ASPECT, 'resource': 'cooldown', 'reduction': 5000, 'target': 'caster'}
CLEAR = {'action': 'set_aura', 'actor': CASTER, 'spell': WARDEN_ASPECT, 'stacks': 0}
CASTER_AURASTATE = 22.0


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CostGateExcludingAuraTests(unittest.TestCase):
    def built(self, **changes):
        return behaviour_scenario(load_class_file(26), {**STAR_CHARGED, **changes})

    def test_the_excluding_aura_is_cleared_right_before_every_cast_of_the_gated_spell(self):
        scenario, _ = self.built(clear_excluding_aura=True)
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps)
                 if step['action'] == 'cast' and step['spell'] == WARDEN_ASPECT]
        clears = [index for index, step in enumerate(steps) if step == CLEAR]
        self.assertEqual(len(casts), 6)
        self.assertEqual(clears, [index - 1 for index in casts])
        self.assertIn(f'while the caster has {WARDEN_ASPECT} (ExcludeCasterAuraSpell)', scenario['contract'])

    def test_the_readings_and_the_other_steps_are_unchanged(self):
        plain, plain_expectations = self.built()
        cleared, cleared_expectations = self.built(clear_excluding_aura=True)
        self.assertEqual(plain_expectations, cleared_expectations)
        self.assertEqual(plain['steps'], [step for step in cleared['steps'] if step != CLEAR])
        self.assertNotIn(CLEAR, plain['steps'])
        self.assertNotIn('ExcludeCasterAuraSpell', plain['contract'])

    def test_an_explicit_false_is_the_plain_gate(self):
        self.assertEqual(self.built(clear_excluding_aura=False), self.built())

    def test_a_spell_without_an_excluding_aura_or_a_non_boolean_is_refused(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(26), {**MOONMANCER, 'clear_excluding_aura': True})
        for raw in (1, 'yes', None):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                self.built(clear_excluding_aura=raw)

    def judged(self, blocked_arm: str | None = None) -> list[str]:
        from test_behaviours import FakeRun
        _, expectations = self.built(clear_excluding_aura=True)
        statuses = []
        for expectation in expectations:
            value = float(expectation.displayed)
            if blocked_arm is not None and expectation.model.get('arm') == blocked_arm:
                value = CASTER_AURASTATE
            base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'fake', expectation.spell_id,
                           expectation.rank_id, expectation.check)
            statuses.append(judge_behaviour(base, FakeRun({expectation.label: value}), expectation).status)
        return statuses

    def test_the_stated_cooldown_reads_ok_and_a_with_arm_still_blocked_by_the_aura_alerts(self):
        self.assertEqual(set(self.judged()), {'ok'})
        self.assertIn('alert', self.judged('with'))


if __name__ == '__main__':
    unittest.main()
