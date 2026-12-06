import unittest

from behaviours import behaviour_scenario, metric_delta_spec
from profile import CASTER, DBC_DIR, load_class_file
import run

RUNEMASTER_CLASS_ID = 32
SURGING_SLASH_TALENT = 705579
SURGING_SLASH = 803736
RUNEBLADE = 573447
STUN = 2880


def chain_entry(**changes) -> dict:
    entry = {'spell': SURGING_SLASH_TALENT, 'name': 'Surging Slash (no chain to a stunned enemy)',
             'kind': 'metric_delta', 'variant': 'stunned_area', 'label_suffix': 'stunned_area',
             'quote': '@s:803736:0@',
             'trigger_spell': SURGING_SLASH, 'target': 'dummy', 'gate_timing': 'start', 'learn': [RUNEBLADE],
             'setup_casts': [RUNEBLADE, RUNEBLADE, RUNEBLADE], 'setup_wait_ms': 1100, 'area_dummies': [4.0],
             'after_auras': [[STUN, 1, 'area1', CASTER]], 'metric': 'spell_damage_count',
             'fields': {'spell': SURGING_SLASH, 'target': 'area1'}, 'before_expected': 1, 'expected': 1,
             'tolerance': 0, 'wait_ms': 1500, 'expire_ms': 500, **changes}
    return {key: value for key, value in entry.items() if value is not None}


def stun_steps(scenario: dict) -> list[dict]:
    return [step for step in scenario['steps'] if step['action'] == 'set_aura' and step['spell'] == STUN]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class PhaseAuraAreaDummyTests(unittest.TestCase):
    def test_an_after_aura_on_an_area_dummy_is_set_on_it_in_the_after_phase_only(self):
        scenario, _ = behaviour_scenario(load_class_file(RUNEMASTER_CLASS_ID), chain_entry())
        run.validate(scenario)
        self.assertEqual(stun_steps(scenario), [{'action': 'set_aura', 'actor': CASTER, 'spell': STUN, 'stacks': 1,
                                                 'target': 'area1', 'caster': CASTER}])
        stun = scenario['steps'].index(stun_steps(scenario)[0])
        casts = [index for index, step in enumerate(scenario['steps'])
                 if step['action'] == 'cast' and step['spell'] == SURGING_SLASH]
        self.assertEqual(len(casts), 2)
        self.assertTrue(casts[0] < stun < casts[1])
        self.assertIn('area1', {creature['id'] for creature in scenario['creatures']})

    def test_a_phase_aura_on_an_area_dummy_is_set_on_it_in_both_phases(self):
        entry = chain_entry(after_auras=None, phase_auras=[[STUN, 1, 'area1', CASTER]])
        scenario, _ = behaviour_scenario(load_class_file(RUNEMASTER_CLASS_ID), entry)
        run.validate(scenario)
        self.assertEqual([step['target'] for step in stun_steps(scenario)], ['area1', 'area1'])

    def test_an_area_unit_needs_area_dummies(self):
        with self.assertRaisesRegex(ValueError, 'area1'):
            metric_delta_spec(chain_entry(area_dummies=None))

    def test_an_area_unit_needs_a_dummy_of_that_index(self):
        with self.assertRaisesRegex(ValueError, 'area2'):
            metric_delta_spec(chain_entry(after_auras=[[STUN, 1, 'area2', CASTER]]))
        metric_delta_spec(chain_entry(area_dummies=[4.0, 6.0], after_auras=[[STUN, 1, 'area2', CASTER]]))

    def test_an_entry_without_area_dummies_keeps_the_caster_dummy_and_striker_units(self):
        spec = metric_delta_spec(chain_entry(area_dummies=None, after_auras=[[STUN, 1, 'dummy', CASTER]]))
        self.assertEqual(spec.after_auras, ((STUN, 1, 'dummy', CASTER),))


if __name__ == '__main__':
    unittest.main()
