from pathlib import Path
import sys
import unittest

from behaviours import behaviour_scenario
from profile import CASTER, DBC_DIR, load_class_file
from values import ALLY, TARGET

sys.path.append(str(Path(__file__).resolve().parents[1]))
import run

GUARDIAN = 18
SPEAR_THROW = 572145
GUARD = 803895
BASTION = 802283
RANGE_95_MIDPOINT_YD = 16.5


def gate_entry(spell: int, quote: str) -> dict:
    return {'spell': spell, 'name': f'{spell} gate', 'kind': 'caster_aura_gate', 'quote': quote}


def attempt_casts(steps: list[dict], spell: int) -> list[dict]:
    return [step for step in steps if step['action'] == 'cast' and step['spell'] == spell]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CasterAuraGateRangeAndTargetTests(unittest.TestCase):
    def test_a_minimum_range_places_the_dummy_between_minimum_and_maximum(self):
        scenario, _ = behaviour_scenario(load_class_file(GUARDIAN),
                                         gate_entry(SPEAR_THROW, 'Requires Assault Formation'))
        run.validate(scenario, run.SIMULATED_CLOCK)
        self.assertEqual(scenario['creatures'][0]['distance'], RANGE_95_MIDPOINT_YD)
        self.assertTrue(all(cast['target'] == TARGET for cast in attempt_casts(scenario['steps'], SPEAR_THROW)))
        self.assertEqual([player['id'] for player in scenario['players']], [CASTER])

    def test_an_ally_target_spell_is_attempted_at_a_friendly_player_at_its_range(self):
        scenario, expectations = behaviour_scenario(load_class_file(GUARDIAN),
                                                    gate_entry(GUARD, 'Requires Tower Formation'))
        run.validate(scenario, run.SIMULATED_CLOCK)
        casts = attempt_casts(scenario['steps'], GUARD)
        self.assertEqual(len(casts), 2)
        self.assertTrue(all(cast['target'] == ALLY for cast in casts))
        self.assertEqual([player['id'] for player in scenario['players']], [CASTER, ALLY])
        self.assertIn({'action': 'relocate', 'actor': ALLY, 'dx': RANGE_95_MIDPOINT_YD}, scenario['steps'])
        self.assertIn('a friendly player', scenario['contract'])
        self.assertEqual([item.displayed for item in expectations], ['22', '0'])

    def test_a_self_spell_without_minimum_range_keeps_the_default_placement(self):
        scenario, _ = behaviour_scenario(load_class_file(GUARDIAN), gate_entry(BASTION, 'Requires Tower Formation'))
        self.assertEqual(scenario['creatures'][0]['distance'], 3)
        self.assertFalse(any(step['action'] == 'relocate' for step in scenario['steps']))
        self.assertEqual([player['id'] for player in scenario['players']], [CASTER])


if __name__ == '__main__':
    unittest.main()
