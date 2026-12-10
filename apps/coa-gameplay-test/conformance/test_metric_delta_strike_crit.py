from pathlib import Path
import sys
import unittest

from behaviours import (STRIKER, STRIKER_CRIT_AMOUNT, STRIKER_CRIT_AURA, STRIKER_CRIT_EFFECT, behaviour_scenario,
                        metric_delta_strike)
from profile import DBC_DIR, load_class_file
from test_metric_delta_untriggered_strike import GUARDIAN, LIGHT_OF_THE_NAARU, shield_unit_entry

sys.path.append(str(Path(__file__).resolve().parents[1]))
import run

HEROIC_STRIKE = 78


def crit_entry(**strike: object) -> dict:
    entry = shield_unit_entry(**strike)
    return {**entry, 'strike': {**entry['strike'], 'spell': HEROIC_STRIKE, 'crit': True, **strike}}


class StrikeCritParseTests(unittest.TestCase):
    def test_a_strike_is_not_forced_to_crit_unless_it_says_so(self):
        base = {'spell': HEROIC_STRIKE, 'health': 1, 'max_health': 1}
        self.assertFalse(metric_delta_strike(base).crit)
        self.assertTrue(metric_delta_strike({**base, 'crit': True}).crit)

    def test_crit_is_a_boolean_on_strikes_at_the_caster(self):
        base = {'spell': HEROIC_STRIKE, 'health': 1, 'max_health': 1}
        for changes in ({'crit': 1}, {'crit': 'true'}, {'crit': True, 'owned_entry': 500484}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                metric_delta_strike({**base, **changes})


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class StrikeCritScenarioTests(unittest.TestCase):
    def scenario(self, entry: dict) -> dict:
        scenario, _ = behaviour_scenario(load_class_file(GUARDIAN), entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        return scenario

    def test_each_strike_block_holds_the_striker_crit_aura_and_asserts_no_plain_landed_strike(self):
        steps = self.scenario(crit_entry())['steps']
        strikes = [index for index, step in enumerate(steps)
                   if step['action'] == 'cast' and step['actor'] == STRIKER]
        auras = [index for index, step in enumerate(steps)
                 if step['action'] == 'set_aura' and step['spell'] == STRIKER_CRIT_AURA]
        guards = [index for index, step in enumerate(steps)
                  if step['action'] == 'assert' and step.get('metric') == 'spell_damage_count'
                  and step.get('caster') == STRIKER]
        self.assertEqual((len(strikes), len(auras), len(guards)), (2, 4, 2))
        for strike, guard in zip(strikes, guards):
            self.assertLess(max(index for index in auras if index < strike), strike)
            self.assertLess(strike, guard)
        amount = steps[auras[1]]
        self.assertEqual((amount['target'], amount['effect'], amount['amount']),
                         (STRIKER, STRIKER_CRIT_EFFECT, STRIKER_CRIT_AMOUNT))
        guard = steps[guards[0]]
        self.assertEqual((guard['spell'], guard['target'], guard['critical'], guard['max']),
                         (HEROIC_STRIKE, 'caster', False, 0))

    def test_the_contract_states_the_forced_crit(self):
        self.assertIn(f'aura {STRIKER_CRIT_AURA}', self.scenario(crit_entry())['contract'])

    def test_a_magic_strike_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'damage class'):
            behaviour_scenario(load_class_file(GUARDIAN), crit_entry(spell=LIGHT_OF_THE_NAARU))

    def test_without_crit_the_strike_steps_are_unchanged(self):
        plain = shield_unit_entry()
        steps = self.scenario(plain)['steps']
        self.assertFalse([step for step in steps if step.get('spell') == STRIKER_CRIT_AURA])
        self.assertNotIn(f'aura {STRIKER_CRIT_AURA}', self.scenario(plain)['contract'])


if __name__ == '__main__':
    unittest.main()
