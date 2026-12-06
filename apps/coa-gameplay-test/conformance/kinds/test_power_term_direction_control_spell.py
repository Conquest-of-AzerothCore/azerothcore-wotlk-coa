from pathlib import Path
import random
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
sys.path.insert(0, str(Path(__file__).resolve().parents[2]))

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict

RAM = 573211
PULVERIZE = 573292
RAM_ENTRY = {'spell': RAM, 'name': 'Ram (block value term direction)', 'kind': 'power_term_direction',
             'label_suffix': 'block_value_control', 'quote': 'scaling with your block value',
             'control_spell': PULVERIZE, 'cast_spell': RAM, 'power_aura': 10037, 'power_metric': 'block_value',
             'power_stacks': 10, 'power_aura_source': 'QA Test +100 Block Value 10037, aura 158, seeded',
             'casts': 12, 'cast_wait_ms': 1600, 'cast_power': 100}
TALENT_ENTRY = {**RAM_ENTRY, 'talent': 705376, 'cast_spell': 800311, 'power_settle_ms': 1100,
                'quote': 'plus an additional amount scaling with your block value.', 'spell': 705376}
del TALENT_ENTRY['control_spell']
BLOCK = {'control low': 72.0, 'control high': 1072.0, 'learned high': 1072.0, 'learned low': 72.0}
RAM_TERM = {'control low': 550.0, 'control high': 550.0, 'learned high': 1650.0, 'learned low': 730.0}


def seeded_values(expectation, means, seed=20261204):
    rolls = random.Random(seed)
    values = {}
    for arm, reads in expectation.model['reads'].items():
        values[reads['power']] = values[reads['power after']] = BLOCK[arm]
        values[reads['attack power']] = values[reads['attack power after']] = 408.0
        total = 0.0
        for cast, (total_label, count_label) in enumerate(zip(reads['totals'], reads['counts'])):
            if cast:
                total += means[arm] + rolls.uniform(-6.0, 6.0)
            values[total_label], values[count_label] = total, float(cast)
    return values


def ram_judged(means, entry=RAM_ENTRY):
    _, [expectation] = behaviour_scenario(load_class_file(18), entry)
    return judge_behaviour(base_verdict(expectation), FakeRun(seeded_values(expectation, means)), expectation)


def casts(scenario: dict) -> list[int]:
    return [step['spell'] for step in scenario['steps'] if step['action'] == 'cast']


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class PowerTermDirectionControlSpellTests(unittest.TestCase):
    def test_the_control_arms_cast_the_control_spell_and_nothing_is_learned_between_the_arms(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(18), RAM_ENTRY)
        run.validate(scenario, run.SIMULATED_CLOCK)
        self.assertEqual(casts(scenario), [PULVERIZE] * 24 + [RAM] * 24)
        learned = [step['spell'] for step in scenario['steps'] if step['action'] == 'learn']
        self.assertEqual(learned[-2:], [RAM, PULVERIZE])
        reads = {step['label']: step for step in scenario['steps'] if step['action'] == 'assert'}
        model = expectation.model
        self.assertEqual(reads[model['reads']['control high']['totals'][1]]['spell'], PULVERIZE)
        self.assertEqual(reads[model['reads']['learned high']['totals'][1]]['spell'], RAM)
        self.assertEqual((model['control_spell'], model['cast_spell']), (PULVERIZE, RAM))
        self.assertIn(f'The control spell {PULVERIZE} is cast', scenario['contract'])

    def test_a_term_that_grows_with_block_value_only_in_the_cast_spell_passes(self):
        verdict = ram_judged(RAM_TERM)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)

    def test_mutant_control_that_grows_or_cast_spell_that_does_not_alerts(self):
        grown = ram_judged({**RAM_TERM, 'control high': 1650.0})
        self.assertEqual(grown.status, 'alert')
        self.assertIn(f'the control spell {PULVERIZE}', grown.explanation)
        flat = ram_judged({**RAM_TERM, 'learned high': 730.0})
        self.assertEqual(flat.status, 'alert')
        self.assertIn(f'{RAM} adds no damage beyond the control spell', flat.explanation)

    def test_a_talent_entry_keeps_its_model_and_learns_the_talent(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(18), TALENT_ENTRY)
        self.assertNotIn('control_spell', expectation.model)
        self.assertNotIn('cast_spell', expectation.model)
        self.assertIn({'action': 'learn', 'actor': 'caster', 'spell': 705376}, scenario['steps'])
        self.assertEqual(set(casts(scenario)), {800311})

    def test_refused_inputs(self):
        for entry in ({**RAM_ENTRY, 'talent': 705376}, {**RAM_ENTRY, 'control_spell': True},
                      {**RAM_ENTRY, 'hit_spell': RAM}, {**RAM_ENTRY, 'cast_power': None},
                      {key: value for key, value in RAM_ENTRY.items() if key != 'control_spell'}):
            with self.subTest(entry=entry), self.assertRaises((ValueError, KeyError)):
                behaviour_scenario(load_class_file(18), entry)
        for entry in ({**RAM_ENTRY, 'control_spell': None}, {**TALENT_ENTRY, 'talent': None}):
            with self.subTest(entry=entry), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(18), entry)


if __name__ == '__main__':
    unittest.main()
