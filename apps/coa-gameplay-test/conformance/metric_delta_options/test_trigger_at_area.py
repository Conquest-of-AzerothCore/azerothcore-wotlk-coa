import unittest

from behaviours import behaviour_scenario
from profile import CASTER, DBC_DIR, load_class_file
import run

STORMBRINGER_CLASS_ID = 16
SHOCK = 504634


def area_entry(**changes) -> dict:
    entry = {'kind': 'metric_delta', 'spell': 706434, 'name': 'Spheres of Power (a cast at an area dummy)',
             'variant': 'area_cast', 'label_suffix': 'area_cast', 'quote': 'Sphere up at a time.',
             'trigger_spell': SHOCK, 'gate_spell': 706434, 'gate_timing': 'start', 'cast_in_before': False,
             'trigger_only_after': True, 'target': 'dummy', 'measure_actor': 'caster', 'metric': 'spell_damage_count',
             'fields': {'spell': SHOCK, 'target': 'area1'}, 'before_expected': 0, 'expected': 1, 'tolerance': 0,
             'void_on_cast_failure': True, 'expire_ms': 500, 'wait_ms': 2500, 'cast_power': 1535,
             'phase_auras': [[823764, 1, 'caster', 'caster']], 'area_dummies': [12.0],
             'setup_casts': [SHOCK, SHOCK], 'setup_wait_ms': 1700, **changes}
    return {key: value for key, value in entry.items() if value is not None}


def casts_of(scenario: dict) -> list[dict]:
    return [step for step in scenario['steps'] if step['action'] == 'cast' and step['actor'] == CASTER
            and step['spell'] == SHOCK]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AreaDummyCastTests(unittest.TestCase):
    def built(self, entry):
        scenario, _ = behaviour_scenario(load_class_file(STORMBRINGER_CLASS_ID), entry)
        run.validate(scenario)
        return scenario

    def test_a_setup_cast_can_target_an_area_dummy(self):
        scenario = self.built(area_entry(setup_cast_targets=['dummy', 'area1']))
        self.assertEqual([step['target'] for step in casts_of(scenario)], ['dummy', 'area1', 'dummy'])
        self.assertIn('only the setup casts named by setup_cast_targets target them', scenario['contract'])

    def test_the_trigger_cast_can_target_an_area_dummy(self):
        scenario = self.built(area_entry(trigger_at_area='area1'))
        self.assertEqual([step['target'] for step in casts_of(scenario)], ['dummy', 'dummy', 'area1'])
        self.assertIn('is made at area1, not at the dummy', scenario['contract'])

    def test_without_the_options_every_cast_targets_the_dummy_and_the_contract_is_unchanged(self):
        scenario = self.built(area_entry())
        self.assertEqual([step['target'] for step in casts_of(scenario)], ['dummy'] * 3)
        self.assertIn('setup casts never target them', scenario['contract'])
        self.assertNotIn('trigger cast of', scenario['contract'])

    def test_an_area_unit_the_entry_does_not_create_is_refused(self):
        for changes in ({'setup_cast_targets': ['dummy', 'area2']}, {'trigger_at_area': 'area2'},
                        {'setup_cast_targets': ['dummy', 'area1'], 'area_dummies': None},
                        {'trigger_at_area': 'area1', 'area_dummies': None}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(STORMBRINGER_CLASS_ID), area_entry(**changes))

    def test_a_malformed_area_unit_is_refused(self):
        for bad in ('Area1', 'area0', 'area', 'area01', 'area1x', 5, None):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(STORMBRINGER_CLASS_ID),
                                   area_entry(setup_cast_targets=['dummy', bad]))
        for bad in ('Area1', 'area0', 'dummy', 5, ''):
            with self.subTest(trigger=bad), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(STORMBRINGER_CLASS_ID), area_entry(trigger_at_area=bad))


if __name__ == '__main__':
    unittest.main()
