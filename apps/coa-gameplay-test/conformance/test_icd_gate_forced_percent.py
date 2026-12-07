import unittest

from behaviours import behaviour_scenario, icd_gate_spec
from compare import judge_behaviour
from profile import DBC_DIR, load_class_file
from test_behaviours import FakeRun, base_verdict

RUNEMASTER_CLASS_ID = 32
STEAM_CONJURER = 805743
EARTH_ENGRAVING_STRIKE = 653272
WILD_STEAM = 803737


def conjurer_entry(**changes) -> dict:
    entry = {'spell': STEAM_CONJURER, 'name': 'Steam Conjurer', 'kind': 'internal_cooldown_gate',
             'quote': 'Can only occur once every 3 sec.', 'trigger_spell': EARTH_ENGRAVING_STRIKE,
             'observe_spell': WILD_STEAM, 'internal_cooldown_ms': 3000,
             'forced_roll': {'talent': STEAM_CONJURER, 'forced_percent': 2000}, **changes}
    return {key: value for key, value in entry.items() if value is not None}


def mutants(scenario: dict) -> list[dict]:
    return [step for step in scenario['steps'] if step['action'] == 'spell_mod_mutant']


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class IcdGateForcedPercentTests(unittest.TestCase):
    def test_the_stated_percent_forces_the_roll_past_certainty(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(RUNEMASTER_CLASS_ID), conjurer_entry())
        [mutant] = mutants(scenario)
        self.assertEqual((mutant['spell'], mutant['percent']), (STEAM_CONJURER, 2000))
        self.assertIn('by 2000%', scenario['contract'])
        self.assertEqual(expectation.model['forced_roll']['forced_percent'], 2000)

    def test_a_plain_talent_id_keeps_the_default_mutant(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(RUNEMASTER_CLASS_ID),
                                                     conjurer_entry(forced_roll=STEAM_CONJURER))
        [mutant] = mutants(scenario)
        self.assertEqual(mutant['percent'], 1000)
        self.assertNotIn('forced_percent', expectation.model['forced_roll'])

    def test_the_judge_names_the_stated_percent_when_the_first_cast_misses(self):
        _, [expectation] = behaviour_scenario(load_class_file(RUNEMASTER_CLASS_ID), conjurer_entry())
        model = expectation.model
        values = {model['after1_label']: 0.0, model['after2_label']: 0.0, model['after3_label']: 1.0,
                  model['forced_roll']['released_label']: 0.0}
        verdict = judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('+2000%', verdict.explanation)
        gated = {**values, model['after1_label']: 1.0, model['after2_label']: 1.0, model['after3_label']: 2.0}
        self.assertEqual(judge_behaviour(base_verdict(expectation), FakeRun(gated), expectation).status, 'ok')

    def test_refused_forms(self):
        for roll in ({'talent': STEAM_CONJURER, 'forced_percent': 0},
                     {'talent': STEAM_CONJURER, 'forced_percent': 20000},
                     {'talent': STEAM_CONJURER, 'release_after_setup': 0},
                     {'forced_percent': 2000}):
            with self.subTest(roll=roll), self.assertRaises(ValueError):
                icd_gate_spec(conjurer_entry(forced_roll=roll))


if __name__ == '__main__':
    unittest.main()
