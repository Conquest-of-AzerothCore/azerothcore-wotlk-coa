import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from metric_delta_options.rage_per_swing import parse, rage_conversion, stock_rage
from profile import DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict

KNIGHT_CLASS_ID = 17
JAGGED_EDGE = 707614
SPEED = 3600
LEVEL = 60
READS = ('damage', 'hits', 'crits', 'swings', 'taken', 'speed', 'level', 'cap')


def swing_entry(**changes) -> dict:
    return {'kind': 'metric_delta', 'spell': JAGGED_EDGE, 'name': 'Jagged Edge (Rage per swing)',
            'label_suffix': 'rage_per_swing', 'quote': 'Increases your Rage generated from damage dealt by $s1%.',
            'trigger_spell': JAGGED_EDGE, 'gate_spell': JAGGED_EDGE, 'target': 'dummy', 'measure_actor': 'caster',
            'attack_swings': 8, 'metric': 'power', 'fields': {'power': 1}, 'disable_regeneration': True,
            'before_expected': 1, 'expected': 1.2, 'wait_ms': 500, 'expire_ms': 500,
            'rage_per_swing': {'weapon_speed_ms': SPEED, 'energize_spells': [521226]}, **changes}


def swing_rage(damages: list[float], crits: int, factor: float) -> float:
    total = 0
    for index, damage in enumerate(damages):
        speed_factor = int(SPEED / 1000 * 3.5) * (2 if index < crits else 1)
        from_damage = damage / rage_conversion(LEVEL) * 7.5
        total += int(min((from_damage + speed_factor) / 2, from_damage * 2) * factor * 10)
    return float(total)


BEFORE_DAMAGES = [140.0, 151.0, 162.0, 133.0, 171.0, 145.0, 158.0, 149.0]
AFTER_DAMAGES = [150.0, 139.0, 166.0, 157.0, 143.0, 161.0, 135.0, 170.0]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class RagePerSwingTests(unittest.TestCase):
    def built(self, **changes):
        return behaviour_scenario(load_class_file(KNIGHT_CLASS_ID), swing_entry(**changes))

    def test_the_swing_reads_come_right_before_each_rage_reading_after_a_rage_reset(self):
        scenario, [expectation] = self.built()
        run.validate(scenario)
        labels = [step.get('label') for step in scenario['steps']]
        recorded = expectation.model['rage_per_swing']
        for moment in ('before', 'after'):
            read = labels.index(expectation.model[f'{moment}_label'])
            names = [recorded[moment][name] for name in (*READS, 'energize 521226')]
            self.assertEqual(labels[read - len(names):read], names)
        resets = [step for step in scenario['steps'] if step['action'] == 'set_power']
        self.assertEqual([(step['power'], step['value']) for step in resets], [(1, 0), (1, 0)])
        crits = scenario['steps'][labels.index(recorded['before']['crits'])]
        self.assertEqual((crits['metric'], crits['critical']), ('melee_damage_count', True))
        self.assertEqual(expectation.model['evidence_metric'], 'rage_per_swing')

    def test_an_entry_without_the_option_is_unchanged(self):
        scenario, [expectation] = self.built(rage_per_swing=None)
        self.assertNotIn('rage_per_swing', expectation.model)
        self.assertFalse(any(step['action'] == 'set_power' for step in scenario['steps']))

    def values(self, factor=(1.0, 1.2), crits=(0, 0), swings=(8, 8), taken=0, speed=SPEED, cap=1000.0,
               energized=0, rage=None):
        _, [expectation] = self.built()
        recorded = expectation.model['rage_per_swing']
        phases = {'before': (BEFORE_DAMAGES, crits[0], factor[0], swings[0]),
                  'after': (AFTER_DAMAGES, crits[1], factor[1], swings[1])}
        found, totals = {}, dict.fromkeys(('damage', 'hits', 'crits', 'swings', 'taken', 'energize 521226'), 0.0)
        for moment, (damages, crit_count, gain, swing_count) in phases.items():
            totals['damage'] += sum(damages)
            totals['hits'] += len(damages)
            totals['crits'] += crit_count
            totals['swings'] += swing_count
            totals['taken'] += taken
            totals['energize 521226'] += energized
            found.update({recorded[moment][read]: total for read, total in totals.items()})
            found.update({recorded[moment]['speed']: float(speed), recorded[moment]['level']: float(LEVEL),
                          recorded[moment]['cap']: cap})
            found[expectation.model[f'{moment}_label']] = swing_rage(damages, crit_count, gain)
        if rage is not None:
            found[expectation.model['after_label']] = rage
        return expectation, found

    def judged(self, **reads):
        expectation, found = self.values(**reads)
        return judge_behaviour(base_verdict(expectation), FakeRun(found), expectation)

    def test_the_stock_rage_reads_one_and_the_raised_rage_its_factor_within_the_truncation(self):
        verdict = self.judged()
        self.assertEqual(verdict.status, 'ok', verdict.explanation)
        formula = stock_rage(sum(AFTER_DAMAGES), 8, LEVEL, SPEED)
        self.assertAlmostEqual(verdict.measured, swing_rage(AFTER_DAMAGES, 0, 1.2) / formula)
        self.assertLess(verdict.low, 1.2 - 7 / formula)
        self.assertAlmostEqual(verdict.high, 1.2 * (1 + 1e-5))
        self.assertAlmostEqual(verdict.detail['before']['ratio'], swing_rage(BEFORE_DAMAGES, 0, 1.0)
                               / stock_rage(sum(BEFORE_DAMAGES), 8, LEVEL, SPEED))

    def test_mutant_server_without_the_raise_alerts(self):
        self.assertEqual(self.judged(factor=(1.0, 1.0)).status, 'alert')

    def test_mutant_server_with_a_wrong_raise_alerts(self):
        self.assertEqual(self.judged(factor=(1.0, 1.1)).status, 'alert')
        self.assertEqual(self.judged(factor=(1.0, 1.3)).status, 'alert')

    def test_a_control_off_the_stock_formula_alerts_and_says_so(self):
        verdict = self.judged(factor=(1.1, 1.2))
        self.assertEqual(verdict.status, 'alert')
        self.assertIn('the control phase does not read the stock formula', verdict.explanation)

    def test_a_phase_that_cannot_be_judged_is_unmeasured(self):
        for reads in ({'swings': (9, 8)}, {'swings': (8, 9)}, {'crits': (0, 1)}, {'taken': 1}, {'speed': 3240},
                      {'energized': 1}, {'cap': 600.0}):
            with self.subTest(reads=reads):
                self.assertEqual(self.judged(**reads).status, 'unmeasured')

    def test_the_rage_from_damage_words_make_the_ratio_behaviour(self):
        from coverage import BEHAVIOUR, DATA, STATE, metric_evidence, verdict_evidence
        verdict = self.judged()
        self.assertEqual(verdict.detail['metric'], 'rage_per_swing')
        self.assertEqual(metric_evidence()['rage_per_swing'], STATE)
        self.assertEqual(verdict_evidence(verdict, 'Increases your Rage generated from damage dealt by 20%.', {}),
                         BEHAVIOUR)
        self.assertEqual(verdict_evidence(verdict, 'Generates Rage', {}), DATA)

    def test_refused_inputs(self):
        for raw in ({'weapon_speed_ms': SPEED}, {'weapon_speed_ms': 0, 'energize_spells': []},
                    {'weapon_speed_ms': SPEED, 'energize_spells': [True]}, {'weapon_speed_ms': True,
                                                                             'energize_spells': []}, SPEED):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                parse(raw)
        for changes in ({'phase_power': [1, 0, 0]}, {'disable_regeneration': False}, {'fields': {'power': 3}},
                        {'rage_per_swing': {'weapon_speed_ms': 2600, 'energize_spells': []}}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.built(**changes)


if __name__ == '__main__':
    unittest.main()
