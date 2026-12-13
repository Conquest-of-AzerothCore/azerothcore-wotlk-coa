import unittest

from behaviours import ENEMY_HELPER, ENEMY_PLAYER, behaviour_scenario
from profile import DBC_DIR, load_class_file
import run


def honor_entry(**changes) -> dict:
    return {'spell': 804737, 'name': "Clanlord's Totem (honor from a player kill +50%)", 'kind': 'metric_delta',
            'variant': 'honor_gain', 'label_suffix': 'honor_gain', 'quote': 'and gain $s2% increased honor.',
            'trigger_spell': 804737, 'target': 'enemy', 'destination_unit': 'caster', 'enemy_player_race': 2,
            'cast_in_before': False, 'cast_power': 100, 'enemy_kill': 1000, 'metric': 'honor_points', 'fields': {},
            'before_expected': 93, 'expected': 232.5, 'tolerance': 1, 'wait_ms': 500, 'expire_ms': 500, **changes}


def step_index(scenario: dict, **match) -> list[int]:
    return [index for index, step in enumerate(scenario['steps'])
            if all(step.get(key) == value for key, value in match.items())]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class EnemyKillTests(unittest.TestCase):
    def test_the_second_enemy_dies_before_the_before_reading_and_the_enemy_after_the_trigger(self):
        scenario, _ = behaviour_scenario(load_class_file(12), honor_entry())
        run.validate(scenario)
        helper_kill = step_index(scenario, action='assert', actor=ENEMY_HELPER, metric='alive', equals=0)
        enemy_kill = step_index(scenario, action='assert', actor=ENEMY_PLAYER, metric='alive', equals=0)
        readings = step_index(scenario, action='assert', actor='caster', metric='honor_points')
        trigger = step_index(scenario, action='cast', actor='caster', spell=804737)
        self.assertEqual(len(helper_kill), 1)
        self.assertEqual(len(enemy_kill), 1)
        self.assertEqual(len(readings), 2)
        self.assertEqual(len(trigger), 1)
        self.assertTrue(helper_kill[0] < readings[0] < trigger[0] < enemy_kill[0] < readings[1])
        settle = scenario['steps'][trigger[0] + 1]
        self.assertEqual((settle['action'], settle['ms']), ('wait', 1000))
        for victim, kill in ((ENEMY_HELPER, helper_kill[0]), (ENEMY_PLAYER, enemy_kill[0])):
            self.assertEqual([step['action'] for step in scenario['steps'][kill - 4:kill + 2]],
                             ['set_aura', 'set_combat_avoidance', 'set_health', 'attack', 'assert', 'stop_attack'])
            self.assertEqual(scenario['steps'][kill - 4]['actor'], victim)
            self.assertEqual(scenario['steps'][kill - 4]['stacks'], 0)
            self.assertEqual(scenario['steps'][kill - 1]['target'], victim)

    def test_the_second_enemy_is_an_enemy_of_the_same_race_flagged_for_pvp_in_war_mode(self):
        scenario, _ = behaviour_scenario(load_class_file(12), honor_entry())
        helper = [player for player in scenario['players'] if player['id'] == ENEMY_HELPER]
        self.assertEqual(len(helper), 1)
        self.assertEqual(helper[0]['race'], 2)
        enemy_pvp = step_index(scenario, action='pvp', actor=ENEMY_PLAYER)
        helper_pvp = step_index(scenario, action='pvp', actor=ENEMY_HELPER, enabled=True)
        self.assertEqual(helper_pvp, [enemy_pvp[0] + 4])
        self.assertEqual([(step['action'], step['actor'], step['spell'], step['stacks'])
                          for step in scenario['steps'][helper_pvp[0] - 3:helper_pvp[0]]],
                         [('set_aura', ENEMY_HELPER, 9931032, 0), ('set_aura', ENEMY_HELPER, 1004019, 0),
                          ('set_aura', ENEMY_HELPER, 1004119, 1)])
        self.assertIn('Honorless Target 2479', scenario['contract'])

    def test_without_the_option_nobody_is_killed(self):
        entry = honor_entry()
        del entry['enemy_kill']
        scenario, _ = behaviour_scenario(load_class_file(12), entry)
        self.assertEqual(step_index(scenario, action='attack'), [])
        self.assertEqual([player['id'] for player in scenario['players'] if player['id'] == ENEMY_HELPER], [])

    def test_the_option_is_a_settle_wait_up_to_ten_seconds(self):
        for raw in (0, -1, 10001, 1.5, '1000', True, [1000]):
            with self.subTest(raw=raw), self.assertRaisesRegex(ValueError, 'enemy_kill is the settle wait'):
                behaviour_scenario(load_class_file(12), honor_entry(enemy_kill=raw))

    def test_the_option_needs_an_uncast_before_phase_and_no_other_enemy_actor(self):
        for changes in ({'cast_in_before': True}, {'enemy_casts': [10202]}, {'gate_timing': 'start'}):
            with self.subTest(changes=changes), self.assertRaisesRegex(ValueError, 'enemy_kill kills'):
                behaviour_scenario(load_class_file(12), honor_entry(**changes))


if __name__ == '__main__':
    unittest.main()
