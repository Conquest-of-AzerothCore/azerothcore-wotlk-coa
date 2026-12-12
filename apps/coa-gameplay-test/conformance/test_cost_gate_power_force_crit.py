import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, load_class_file
import run
from values import FORCED_CRIT_RATING

RAM = 573211
PULVERIZE = 800311


def valiant_knight_entry(**changes) -> dict:
    return {'spell': 582937, 'name': 'Valiant Knight (a critical Ram makes the next Pulverize free)',
            'kind': 'cost_gate', 'label_suffix': 'crit_free',
            'quote': 'Melee ability critical strikes now cause your next Pulverize within $583027d to be free of cost',
            'gated_spell': PULVERIZE, 'resource': 'power', 'reduction': 45, 'target': 'dummy',
            'setup_casts': [[RAM, 'dummy']], 'aura_duration_ms': 6000, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CostGatePowerForceCritTests(unittest.TestCase):
    def test_a_power_gate_opened_by_setup_casts_holds_the_forced_crit_rating_and_nothing_else_moves(self):
        class_file = load_class_file(18)
        plain, plain_expectations = behaviour_scenario(class_file, valiant_knight_entry())
        forced, expectations = behaviour_scenario(class_file, valiant_knight_entry(force_crit='melee'))
        run.validate(forced)
        self.assertEqual(forced['players'][0]['melee_crit_rating'], FORCED_CRIT_RATING)
        self.assertNotIn('melee_crit_rating', plain['players'][0])
        self.assertEqual(forced['steps'], plain['steps'])
        self.assertEqual(expectations, plain_expectations)
        self.assertIn('every setup cast strikes critically', forced['contract'])
        self.assertNotIn('strikes critically', plain['contract'])
        self.assertEqual([expectation.model['arm'] for expectation in expectations],
                         ['without', 'with', 'held', 'expired'])

    def test_a_power_gate_refuses_the_forced_crit_without_setup_casts_or_with_a_later_arm(self):
        for changes in ({'setup_casts': []}, {'next_arm': True}, {'unset_arm': True}, {'force_crit': 'wand'}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(18), valiant_knight_entry(**{'force_crit': 'melee', **changes}))


if __name__ == '__main__':
    unittest.main()
