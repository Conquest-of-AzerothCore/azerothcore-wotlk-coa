from dataclasses import replace
import sys
from pathlib import Path
import unittest

from behaviours import behaviour_scenario
from compare import Run, Verdict, judge_hit
from hits import DUMMY_ENTRY, measured_hit_model
from profile import DBC_DIR, known_aura_label, load_class_file
from test_hits import measured_reference

sys.path.append(str(Path(__file__).resolve().parents[1]))
import run  # noqa: E402

KNIGHT_CLASS_ID = 17
SPIKED_CHAINS = 704987
KOBOLD_VERMIN = 6
HUMANOID_FACTOR = 2.0


def spiked_chains_entry(**changes) -> dict:
    entry = next(entry for entry in load_class_file(KNIGHT_CLASS_ID)['behaviours']
                 if entry['spell'] == SPIKED_CHAINS and entry['kind'] == 'script_hit')
    return {**entry, 'label_suffix': 'humanoid', 'target_entry': KOBOLD_VERMIN, 'multiplier': HUMANOID_FACTOR,
            **changes}


def without(entry: dict, *keys: str) -> dict:
    return {key: value for key, value in entry.items() if key not in keys}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ScriptHitTargetEntryTests(unittest.TestCase):
    def setUp(self):
        self.knight = load_class_file(KNIGHT_CLASS_ID)

    def test_the_dummy_receiver_is_the_named_creature_entry(self):
        scenario, [expectation] = behaviour_scenario(self.knight, spiked_chains_entry())
        run.validate(scenario)
        [dummy] = [creature for creature in scenario['creatures'] if creature['id'] == 'dummy']
        self.assertEqual(dummy['entry'], KOBOLD_VERMIN)
        self.assertEqual(expectation.model['target_entry'], KOBOLD_VERMIN)
        self.assertIn(f'The dummy is creature entry {KOBOLD_VERMIN}.', scenario['contract'])
        hits = [step for step in scenario['steps'] if step.get('label') == expectation.model['measurements']['total']]
        self.assertEqual(hits[0]['target'], 'dummy')

    def test_without_the_key_the_dummy_keeps_its_entry(self):
        scenario, [expectation] = behaviour_scenario(self.knight, without(spiked_chains_entry(), 'target_entry'))
        [dummy] = [creature for creature in scenario['creatures'] if creature['id'] == 'dummy']
        self.assertEqual(dummy['entry'], DUMMY_ENTRY)
        self.assertNotIn('target_entry', expectation.model)
        self.assertNotIn('The dummy is creature entry', scenario['contract'])

    def test_a_bad_entry_or_another_receiver_is_refused(self):
        for changes in ({'target_entry': 0}, {'target_entry': True}, {'target_entry': '6'},
                        {'receiver': 'caster'}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(self.knight, spiked_chains_entry(**changes))

    def judged(self, factor: float) -> Verdict:
        scenario, [hit] = behaviour_scenario(self.knight, spiked_chains_entry())
        measured = {**measured_reference(self.knight, hit),
                    **{known_aura_label(aura): 0 for aura in self.knight.get('known_auras', [])}}
        model = measured_hit_model(self.knight, replace(hit, model={**hit.model, 'gate_multiplier': factor}),
                                   measured)
        labels, minimum = hit.model['measurements'], hit.model['minimum_hits']
        values = {**measured, labels['total']: model.mean * minimum, labels['count']: minimum,
                  hit.model['control_label']: 0}
        base = Verdict(label=hit.label, status='unmeasured', measured=None, expected=None, low=None, high=None,
                       explanation='')
        return judge_hit(base, self.knight, [(scenario, Run(key=f'x{factor}', status='ok', message='', values=values,
                                                            steps=[], max_step_ms=None), hit)], measured_hit_model)

    def test_hits_with_the_humanoid_bonus_are_ok(self):
        verdict = self.judged(HUMANOID_FACTOR)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)

    def test_mutant_server_that_ignores_the_creature_type_alerts(self):
        self.assertEqual(self.judged(1.0).status, 'alert')


if __name__ == '__main__':
    unittest.main()
