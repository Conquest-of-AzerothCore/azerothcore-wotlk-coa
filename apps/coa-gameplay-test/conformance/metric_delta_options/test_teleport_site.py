import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, base_steps, load_fixture_class_file
import run

SITE = {'map': 530, 'x': -211.237, 'y': 4278.54, 'z': 86.5678, 'o': 4.59776,
        'source': 'game_tele 475 HellfirePeninsula'}


def haste_entry(**changes) -> dict:
    return {'spell': 300235, 'name': 'Death Commander (caster haste after a landed proc)', 'kind': 'metric_delta',
            'label_suffix': 'caster_proc_haste',
            'quote': "to increase your and your Undead minion's haste by $301334s1% for $301334d.",
            'expected': 0.83333, 'before_expected': 1, 'tolerance': 0.0001, 'trigger_spell': 500237,
            'target': 'dummy', 'setup_casts': [500971], 'setup_target': 'caster', 'setup_wait_ms': 3000,
            'wait_ms': 1000, 'expire_ms': 500, 'metric': 'cast_speed_multiplier', 'fields': {}, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class TeleportSiteTests(unittest.TestCase):
    def test_the_caster_is_teleported_right_after_the_base_steps(self):
        class_file = load_fixture_class_file(23)
        scenario, [expectation] = behaviour_scenario(class_file, haste_entry(teleport_site=SITE))
        run.validate(scenario)
        prefix = len(base_steps(class_file))
        self.assertEqual(scenario['steps'][prefix], {'action': 'teleport', 'actor': 'caster', 'map': 530,
                                                     'x': -211.237, 'y': 4278.54, 'z': 86.5678, 'o': 4.59776})
        self.assertEqual(scenario['steps'][prefix + 1],
                         {'action': 'wait', 'label': 'teleport site settle', 'ms': 2000})
        self.assertEqual(sum(step['action'] == 'teleport' for step in scenario['steps']), 1)
        self.assertEqual(expectation.model['teleport_site']['map'], 530)
        self.assertIn('game_tele 475 HellfirePeninsula', scenario['contract'])

    def test_without_the_option_the_scenario_is_unchanged(self):
        plain, [expectation] = behaviour_scenario(load_fixture_class_file(23), haste_entry())
        sited, _ = behaviour_scenario(load_fixture_class_file(23), haste_entry(teleport_site=SITE))
        self.assertFalse(any(step['action'] == 'teleport' for step in plain['steps']))
        self.assertNotIn('teleport_site', expectation.model)
        self.assertEqual([step for step in sited['steps'] if step['action'] != 'teleport'
                          and step.get('label') != 'teleport site settle'], plain['steps'])

    def test_a_site_names_every_coordinate_and_its_source(self):
        for raw in ({**SITE, 'source': ' '}, {key: value for key, value in SITE.items() if key != 'source'},
                    {**SITE, 'map': 1.5}, {**SITE, 'map': True}, {**SITE, 'x': '1'}, {**SITE, 'extra': 1},
                    {**SITE, 'map': -1}, [SITE]):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), haste_entry(teleport_site=raw))


if __name__ == '__main__':
    unittest.main()
