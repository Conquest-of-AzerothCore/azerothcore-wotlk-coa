import unittest

from behaviours import behaviour_scenario, metric_delta_spec
from profile import CASTER, DBC_DIR, load_class_file
import run

STORMBRINGER_CLASS_ID = 16
OVERLOAD_MECHANICAL = 707365
SCRAP = 801816
MECHSUIT = 801384
ENEMY = 'enemy'


def player_entry(**changes) -> dict:
    entry = {'kind': 'metric_delta', 'spell': OVERLOAD_MECHANICAL, 'trigger_spell': OVERLOAD_MECHANICAL,
             'name': 'Overload Mechanical (a Mechanical player is disoriented), end bracket', 'variant': 'player_ends',
             'label_suffix': 'player_ends', 'quote': 'disorienting them for $d (8 sec vs players).', 'target': ENEMY,
             'enemy_player_race': 6, 'enemy_player_class': 28, 'measure_actor': ENEMY, 'enemy_casts_before': [MECHSUIT],
             'phase_auras': [[SCRAP, 100, ENEMY, ENEMY]], 'metric': 'aura',
             'fields': {'spell': OVERLOAD_MECHANICAL, 'caster': CASTER}, 'before_expected': 0, 'expected': 1,
             'after_expiry_expected': 0, 'wait_ms': 7500, 'expiry_wait_ms': 1000, 'gate_timing': 'start',
             'trigger_only_after': True, 'tolerance': 0, 'expire_ms': 500, 'cast_in_before': False, **changes}
    return {key: value for key, value in entry.items() if value is not None}


def scrap_steps(scenario: dict) -> list[dict]:
    return [step for step in scenario['steps'] if step['action'] == 'set_aura' and step['spell'] == SCRAP]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class PhaseAuraEnemyPlayerTests(unittest.TestCase):
    def test_a_phase_aura_is_set_on_the_enemy_player_in_both_phases(self):
        scenario, _ = behaviour_scenario(load_class_file(STORMBRINGER_CLASS_ID), player_entry())
        run.validate(scenario)
        self.assertEqual(scrap_steps(scenario), [{'action': 'set_aura', 'actor': CASTER, 'spell': SCRAP,
                                                  'stacks': 100, 'target': ENEMY}] * 2)
        self.assertIn(ENEMY, {player['id'] for player in scenario['players'] if 'id' in player})

    def test_the_enemy_holds_the_aura_before_it_casts_its_own_spell(self):
        scenario, _ = behaviour_scenario(load_class_file(STORMBRINGER_CLASS_ID), player_entry())
        steps = scenario['steps']
        first_scrap = steps.index(scrap_steps(scenario)[0])
        enemy_cast = next(index for index, step in enumerate(steps)
                          if step['action'] == 'cast' and step['actor'] == ENEMY and step['spell'] == MECHSUIT)
        self.assertLess(first_scrap, enemy_cast)

    def test_the_enemy_unit_needs_an_enemy_player(self):
        with self.assertRaisesRegex(ValueError, 'enemy'):
            metric_delta_spec(player_entry(enemy_player_race=None))

    def test_an_aura_held_by_the_enemy_can_come_from_the_caster(self):
        spec = metric_delta_spec(player_entry(phase_auras=[[SCRAP, 1, ENEMY, CASTER]]))
        self.assertEqual(spec.phase_auras, ((SCRAP, 1, ENEMY, CASTER),))

    def test_an_entry_without_an_enemy_player_keeps_the_caster_dummy_and_striker_units(self):
        spec = metric_delta_spec(player_entry(enemy_player_race=None, enemy_player_class=None, target='dummy',
                                              measure_actor='dummy', enemy_casts_before=None,
                                              phase_auras=[[SCRAP, 1, 'dummy', CASTER]]))
        self.assertEqual(spec.phase_auras, ((SCRAP, 1, 'dummy', CASTER),))

    def test_the_stormbringer_overload_entry_sets_scrap_on_the_enemy_player(self):
        entry = next(entry for entry in load_class_file(STORMBRINGER_CLASS_ID)['behaviours']
                     if entry['spell'] == OVERLOAD_MECHANICAL and entry.get('variant') == 'player_ends')
        self.assertIn([SCRAP, 100, ENEMY, ENEMY], entry['phase_auras'])


if __name__ == '__main__':
    unittest.main()
