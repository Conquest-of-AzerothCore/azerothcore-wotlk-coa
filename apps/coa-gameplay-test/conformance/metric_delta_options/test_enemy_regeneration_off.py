import unittest

from behaviours import ENEMY_PLAYER, behaviour_scenario
from profile import DBC_DIR, load_class_file
import run


def drain_entry(**changes) -> dict:
    return {'spell': 653273, 'name': 'Innate Brilliance (the next Scrap Shot drains the target\'s mana)',
            'kind': 'metric_delta', 'variant': 'mana_drain', 'label_suffix': 'mana_drain',
            'quote': "and drains ${$653244m1+$653244ppl1+$RAP*.1} of your target's mana.",
            'trigger_spell': 500549, 'learn': [500549], 'gate_spell': 572545,
            'after_auras': [[653273, 1, 'caster', 'caster']], 'target': 'enemy', 'measure_actor': 'enemy',
            'enemy_player_race': 2, 'cast_power': 1740, 'relocate_before_trigger': {'dx': -8}, 'metric': 'power',
            'fields': {'power': 0}, 'before_expected': 2435, 'expected': 2287, 'tolerance': 0, 'wait_ms': 3200,
            'expire_ms': 500, **changes}


def enemy_of(scenario: dict) -> dict:
    return next(player for player in scenario['players'] if player.get('id') == ENEMY_PLAYER)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class EnemyRegenerationOffTests(unittest.TestCase):
    def test_the_enemy_player_stops_regenerating_and_the_caster_keeps_its_own(self):
        scenario, _ = behaviour_scenario(load_class_file(28), drain_entry(enemy_regeneration_off=True))
        run.validate(scenario)
        self.assertIs(enemy_of(scenario)['allow_regeneration'], False)
        self.assertNotIn('allow_regeneration', scenario['players'][0])
        self.assertIn('enemy player does not regenerate', scenario['contract'])

    def test_without_the_option_the_enemy_player_regenerates(self):
        scenario, _ = behaviour_scenario(load_class_file(28), drain_entry())
        self.assertNotIn('allow_regeneration', enemy_of(scenario))
        self.assertNotIn('does not regenerate', scenario['contract'])

    def test_the_option_is_true_and_needs_an_enemy_player(self):
        for raw in (False, 1, 'yes', {}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(28), drain_entry(enemy_regeneration_off=raw))
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(28), drain_entry(enemy_regeneration_off=True, enemy_player_race=0,
                                                                target='dummy', measure_actor='dummy'))


if __name__ == '__main__':
    unittest.main()
