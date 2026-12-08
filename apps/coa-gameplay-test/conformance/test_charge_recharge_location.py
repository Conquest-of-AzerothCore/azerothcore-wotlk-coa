import unittest

from behaviours import behaviour_scenario
from profile import CASTER, DBC_DIR, load_class_file
from test_behaviours import cast_indices
from test_dispel_count_enemy_target import FEEDER, RUNEMASTER_CLASS_ID
import run
from values import TARGET

STORMBRINGER_CLASS_ID = 16
STORMBREAKER = 705669
ATTUNEMENT = 823764
BUFFS = (1459, 21562)
ELWYNN = {'map': 0, 'x': -9617.06, 'y': -288.949, 'z': 57.3053, 'o': 0}
PHASE_AURAS = [[ATTUNEMENT, 1, CASTER, CASTER], [BUFFS[0], 1, TARGET, TARGET], [BUFFS[1], 1, TARGET, TARGET]]
STORMBREAKER_CHARGES = {'kind': 'charge_recharge', 'spell': STORMBREAKER, 'name': 'Stormbreaker (charges)',
                        'quote': '3 Charges,', 'max_charges': 3, 'recharge_ms': 15000, 'target': TARGET,
                        'dummy_distance': 8}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ChargeRechargeLocationTests(unittest.TestCase):
    def setUp(self):
        self.stormbringer = load_class_file(STORMBRINGER_CLASS_ID)

    def built(self, **changes):
        return behaviour_scenario(self.stormbringer, {**STORMBREAKER_CHARGES, **changes})

    def test_the_location_moves_the_scenario_and_is_named_in_the_contract(self):
        scenario, _ = self.built(location=ELWYNN)
        run.validate(scenario)
        self.assertEqual(scenario['location'], {key: float(value) if key != 'map' else value
                                                for key, value in ELWYNN.items()})
        self.assertIn('starts on map 0 at (-9617.06, -288.949, 57.3053)', scenario['contract'])

    def test_the_phase_auras_are_set_right_before_every_cast(self):
        scenario, _ = self.built(location=ELWYNN, phase_auras=PHASE_AURAS)
        steps = run.validate(scenario)['steps']
        casts = cast_indices(steps, STORMBREAKER)
        self.assertEqual(len(casts), 4)
        for cast in casts:
            auras = steps[cast - len(PHASE_AURAS):cast]
            self.assertEqual([[step['spell'], step['stacks'], step.get('target', CASTER),
                               step.get('caster', step.get('target', CASTER))] for step in auras], PHASE_AURAS)
            self.assertTrue(all(step['action'] == 'set_aura' for step in auras))
        self.assertIn(f'sets the auras {PHASE_AURAS}', scenario['contract'])

    def test_absent_keys_leave_the_scenario_and_model_unchanged(self):
        plain, [plain_expectation] = self.built()
        self.assertNotIn('location', plain)
        self.assertFalse(any(step['action'] == 'set_aura' and step['spell'] in BUFFS for step in plain['steps']))
        empty, [empty_expectation] = self.built(phase_auras=[])
        self.assertEqual(plain, empty)
        _, [located_expectation] = self.built(location=ELWYNN, phase_auras=PHASE_AURAS)
        self.assertEqual(located_expectation.model, plain_expectation.model)

    def test_a_malformed_location_or_phase_aura_is_refused(self):
        for changes in ({'location': {'map': 0, 'x': 1.0}}, {'phase_auras': [[1459, 1, 'nobody', TARGET]]}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.built(**changes)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class DispelCountLocationTests(unittest.TestCase):
    def setUp(self):
        self.runemaster = load_class_file(RUNEMASTER_CLASS_ID)

    def test_the_location_moves_a_dispel_count_scenario_and_absent_it_is_unchanged(self):
        plain, plain_expectations = behaviour_scenario(self.runemaster, FEEDER)
        located, located_expectations = behaviour_scenario(self.runemaster, {**FEEDER, 'location': ELWYNN})
        run.validate(located)
        self.assertNotIn('location', plain)
        self.assertEqual(located['location']['map'], 0)
        self.assertEqual(located['steps'], plain['steps'])
        self.assertEqual([expectation.model for expectation in located_expectations],
                         [expectation.model for expectation in plain_expectations])
        self.assertIn('starts on map 0', located['contract'])


if __name__ == '__main__':
    unittest.main()
