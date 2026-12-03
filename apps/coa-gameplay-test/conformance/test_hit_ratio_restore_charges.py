import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_class_file
from test_behaviours import FakeRun, base_verdict
from test_hit_ratio_caster_health import ANNIHILATION, annihilation_entry
import run

KNIGHT_CLASS_ID = 17
CONSUMING_BLADE = 707388
GORE = 680944
TRIALS = 6


def gore_entry(**changes) -> dict:
    return {'spell': CONSUMING_BLADE, 'name': 'Consuming Blade (Gore critical strike chance +30 points)',
            'kind': 'crit_rate', 'label_suffix': 'gore_crit_rate', 'quote': 'Increases the critical strike chance of',
            'expected': 30, 'observe_spell': GORE, 'learn': [GORE], 'control': {},
            'treatment': {'learn': [CONSUMING_BLADE]}, 'cast_power': 1000, 'trials': TRIALS, 'restore_charges': True, **changes}


def casts_with_restores(steps: list[dict], spell: int) -> list[tuple[int, int | None]]:
    found = []
    for index, step in enumerate(steps):
        if step['action'] == 'cast' and step.get('spell') == spell:
            restore = next((back for back in range(index - 1, -1, -1)
                            if steps[back]['action'] in ('restore_charges', 'cast')), None)
            kept = restore if restore is not None and steps[restore]['action'] == 'restore_charges' else None
            found.append((index, kept))
    return found


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class HitRatioRestoreChargesGenerationTests(unittest.TestCase):
    def setUp(self):
        self.knight = load_class_file(KNIGHT_CLASS_ID)

    def test_every_crit_rate_trial_cast_restores_its_charges_first(self):
        scenario, _ = behaviour_scenario(self.knight, gore_entry())
        run.validate(scenario, run.SIMULATED_CLOCK)
        steps = scenario['steps']
        casts = casts_with_restores(steps, GORE)
        self.assertEqual(len(casts), 2 * TRIALS)
        for cast, restore in casts:
            self.assertIsNotNone(restore)
            self.assertEqual(steps[restore], {'action': 'restore_charges', 'actor': 'caster', 'spell': GORE})
            self.assertIn({'action': 'reset_cooldown', 'actor': 'caster', 'spell': GORE}, steps[restore + 1:cast])
        self.assertIn(f'native charges of {GORE} are restored before every trial cast', scenario['contract'])

    def test_every_hit_ratio_trial_cast_restores_its_charges_first(self):
        scenario, _ = behaviour_scenario(self.knight, annihilation_entry(restore_charges=True))
        casts = casts_with_restores(scenario['steps'], ANNIHILATION)
        self.assertEqual(len(casts), 8)
        self.assertTrue(all(restore is not None for _, restore in casts))
        self.assertIn('restore_charges', scenario['contract'])

    def test_without_the_key_the_scenarios_are_unchanged(self):
        for entry in (gore_entry(restore_charges=False), annihilation_entry()):
            with self.subTest(kind=entry['kind']):
                scenario, _ = behaviour_scenario(self.knight, entry)
                self.assertFalse([step for step in scenario['steps'] if step['action'] == 'restore_charges'])
                self.assertNotIn('restore_charges', scenario['contract'])
        plain, _ = behaviour_scenario(self.knight, {key: value for key, value in gore_entry().items()
                                                    if key != 'restore_charges'})
        unset, _ = behaviour_scenario(self.knight, gore_entry(restore_charges=False))
        self.assertEqual(plain, unset)

    def test_the_key_is_refused_outside_its_shape(self):
        refused = (gore_entry(restore_charges='yes'), gore_entry(restore_charges=1),
                   annihilation_entry(restore_charges=True, caster='ally'))
        for entry in refused:
            with self.subTest(restore=entry['restore_charges'], kind=entry['kind']), self.assertRaises(ValueError):
                behaviour_scenario(self.knight, entry)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class HitRatioRestoreChargesJudgeTests(unittest.TestCase):
    def judged(self, treatment_crits: float, hits: float = 6000.0):
        _, [expectation] = behaviour_scenario(load_class_file(KNIGHT_CLASS_ID), gore_entry())
        values = {}
        for arm, crits in (('control', 0.0), ('treatment', treatment_crits)):
            marks = expectation.model['reads'][arm]
            values.update({marks['start']['hits']: 0.0, marks['start']['crits']: 0.0,
                           marks['end']['hits']: hits, marks['end']['crits']: crits})
            values[expectation.model['knows'][arm][str(CONSUMING_BLADE)]] = float(arm == 'treatment')
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation)

    def test_seeded_thirty_points_more_with_restored_charges_is_ok(self):
        verdict = self.judged(1800.0)
        self.assertEqual(verdict.status, 'ok', verdict.explanation)

    def test_mutant_server_without_the_crit_bonus_alerts(self):
        self.assertEqual(self.judged(0.0).status, 'alert')


if __name__ == '__main__':
    unittest.main()
