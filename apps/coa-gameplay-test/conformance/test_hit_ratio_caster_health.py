import unittest

from behaviours import behaviour_scenario, hit_arm
from compare import judge_behaviour
from profile import CASTER, DBC_DIR, load_class_file
from test_behaviours import FakeRun, base_verdict
from values import FIXTURE_MAX_HEALTH

KNIGHT_CLASS_ID = 17
ANNIHILATION = 504581
ANNIHILATION_AURA = 712294
TRIALS = 4
JUDGED_TRIALS = 150
QUOTE = 'Deals $712402s1% increased damage if you are above 75% health or below 35% health.'


def annihilation_entry(control_pct: int | None = 50, treatment_pct: int | None = 80, **changes) -> dict:
    control = {'auras': [[ANNIHILATION_AURA, 1]]}
    treatment = {'auras': [[ANNIHILATION_AURA, 1]]}
    if control_pct is not None:
        control['caster_health_pct'] = control_pct
    if treatment_pct is not None:
        treatment['caster_health_pct'] = treatment_pct
    return {'spell': ANNIHILATION, 'kind': 'hit_ratio', 'name': 'Annihilation (80% against 50% health)',
            'label_suffix': 'health_80', 'quote': QUOTE, 'expected': 1.2, 'observe_spell': ANNIHILATION,
            'control': control, 'treatment': treatment, 'critical': False, 'trials': TRIALS, **changes}


def health_steps(steps: list[dict]) -> list[tuple[int, dict]]:
    return [(index, step) for index, step in enumerate(steps)
            if step['action'] == 'set_health' and step.get('actor') == CASTER]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class HitRatioCasterHealthGenerationTests(unittest.TestCase):
    def setUp(self):
        self.knight = load_class_file(KNIGHT_CLASS_ID)

    def test_every_trial_starts_with_the_arm_caster_health_before_its_auras(self):
        scenario, _ = behaviour_scenario(self.knight, annihilation_entry())
        steps = scenario['steps']
        held = health_steps(steps)
        self.assertEqual([step['value'] for _, step in held],
                         [50 * FIXTURE_MAX_HEALTH // 100] * TRIALS + [80 * FIXTURE_MAX_HEALTH // 100] * TRIALS)
        self.assertTrue(all(step['maximum'] == FIXTURE_MAX_HEALTH for _, step in held))
        for index, _ in held:
            self.assertEqual((steps[index + 1]['action'], steps[index + 1]['spell']), ('set_aura', ANNIHILATION_AURA))
        casts = [index for index, step in enumerate(steps)
                 if step['action'] == 'cast' and step.get('spell') == ANNIHILATION]
        self.assertEqual(len(casts), 2 * TRIALS)
        self.assertTrue(all(held_index < cast for (held_index, _), cast in zip(held, casts)))
        self.assertIn('50% / 80%', scenario['contract'])

    def test_without_the_key_the_scenario_is_unchanged(self):
        plain = annihilation_entry(None, None, treatment={'auras': [[ANNIHILATION_AURA, 1]], 'learn': [706502]})
        scenario, _ = behaviour_scenario(self.knight, plain)
        self.assertEqual(health_steps(scenario['steps']), [])
        self.assertNotIn('health maximum', scenario['contract'])
        self.assertEqual(hit_arm({'auras': [[ANNIHILATION_AURA, 1]]}).caster_health_pct, None)

    def test_the_arm_key_is_refused_outside_its_shape(self):
        refused = (annihilation_entry(treatment_pct=None), annihilation_entry(control_pct=None),
                   annihilation_entry(treatment_pct=100), annihilation_entry(control_pct=0),
                   annihilation_entry(treatment_pct=80.5), annihilation_entry(caster_health=[5000, 10000]),
                   annihilation_entry(caster_health_pct=50), annihilation_entry(caster='ally'),
                   annihilation_entry(target=CASTER, target_health_pct=50))
        for entry in refused:
            with self.subTest(entry={key: entry.get(key) for key in ('control', 'treatment', 'caster', 'target')}), \
                    self.assertRaises(ValueError):
                behaviour_scenario(self.knight, entry)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class HitRatioCasterHealthJudgeTests(unittest.TestCase):
    def judged(self, factor: float):
        entry = annihilation_entry(trials=JUDGED_TRIALS)
        _, [expectation] = behaviour_scenario(load_class_file(KNIGHT_CLASS_ID), entry)
        reads = expectation.model['reads']
        control = [1000.0 + ((index * 7) % 11 - 5) for index in range(JUDGED_TRIALS)]
        values, total, count = {}, 0.0, 0.0
        for arm, hits in (('control', control), ('treatment', [hit * factor for hit in control])):
            marks = reads[arm]
            values[marks[0][0]], values[marks[0][1]] = total, count
            for (total_label, count_label), hit in zip(marks[1:], hits):
                total, count = total + hit, count + 1
                values[total_label], values[count_label] = total, count
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_seeded_twenty_percent_more_at_the_treatment_health_is_ok(self):
        verdict = self.judged(1.2)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)

    def test_mutant_server_that_ignores_the_caster_health_alerts(self):
        self.assertEqual(self.judged(1.0).status, 'alert')


if __name__ == '__main__':
    unittest.main()
