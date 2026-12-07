import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict

BARBARIAN_CLASS_ID = 12
ENTRY = {'spell': 805804, 'name': 'Ramhorn Rage (health regeneration x2 under 805843)', 'kind': 'regen_tick_ratio',
         'quote': 'increasing their health regeneration by $805843s3%', 'aura': 805843,
         'aura_source': 'seeded: the aura Ramhorn Rage adds to party members', 'expected_ratio': 2.0,
         'start_health': 500, 'reads': 24, 'read_ms': 500, 'label_suffix': 'regen_ratio'}


def built(entry=None):
    return behaviour_scenario(load_class_file(BARBARIAN_CLASS_ID), entry or ENTRY)


def series(tick: float, reads: int, start: float = 500.0) -> list[float]:
    return [start + tick * ((index + 2) // 4) for index in range(reads)]


def judged(ticks: dict, falls: str | None = None):
    _, [expectation] = built()
    values = {}
    for arm, labels in expectation.model['reads'].items():
        health = series(ticks[arm], len(labels))
        if arm == falls:
            health[-1] = health[-2] - 40.0
        values.update(zip(labels, health))
    return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)


TICKS = {'control': 13.0, 'treatment': 27.0, 'control after': 13.0}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class RegenTickRatioTests(unittest.TestCase):
    def test_three_arms_set_the_health_and_read_it_with_the_aura_only_in_the_treatment(self):
        scenario, [expectation] = built()
        run.validate(scenario, run.SIMULATED_CLOCK)
        auras = [step['stacks'] for step in scenario['steps']
                 if step['action'] == 'set_aura' and step['spell'] == 805843]
        self.assertEqual(auras, [0, 1, 0])
        self.assertEqual(sum(step['action'] == 'set_health' for step in scenario['steps']), 3)
        reads = [step for step in scenario['steps'] if step['action'] == 'assert' and step['metric'] == 'health']
        self.assertEqual(len(reads), 72)
        self.assertTrue(all(step['actor'] == 'caster' for step in reads))
        self.assertEqual(expectation.label, '805804 behaviour_metric_delta regen_ratio')
        self.assertIn('[floor(2 x C), ceil(2 x (C + 1)) - 1]', scenario['contract'])

    def test_a_truncated_doubled_tick_passes(self):
        for treatment in (26.0, 27.0):
            with self.subTest(treatment=treatment):
                verdict = judged({**TICKS, 'treatment': treatment})
                self.assertEqual(verdict.status, 'ok')
                self.assertIn('a treatment tick in [26, 27]', verdict.explanation)

    def test_mutant_unchanged_or_tripled_tick_alerts(self):
        for treatment in (13.0, 25.0, 28.0, 39.0):
            with self.subTest(treatment=treatment):
                self.assertEqual(judged({**TICKS, 'treatment': treatment}).status, 'alert')

    def test_a_falling_health_or_a_moving_control_is_unmeasured(self):
        self.assertEqual(judged(TICKS, falls='treatment').status, 'unmeasured')
        self.assertEqual(judged({**TICKS, 'control after': 14.0}).status, 'unmeasured')
        self.assertEqual(judged({**TICKS, 'control': 0.0}).status, 'unmeasured')

    def test_slow_reads_a_short_window_or_another_aura_are_refused(self):
        for change in ({'read_ms': 2000}, {'reads': 8}, {'aura': 805804}, {'expected_ratio': 1},
                       {'aura_source': ' '}, {'start_health': 0}):
            with self.subTest(change=change), self.assertRaises(ValueError):
                built({**ENTRY, **change})
