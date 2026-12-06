import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import CASTER, DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict
from values import TARGET

RUNEMASTER_CLASS_ID = 32
MAGIC_FEEDER = 705546
LEYFEED = 520269
BUFFS = [1459, 21562, 1126]
FEEDER = {'kind': 'dispel_count', 'spell': MAGIC_FEEDER, 'name': 'Magic Feeder', 'label_suffix': 'steal',
          'quote': 'Your Leyfeed now steals 1 additional magic effect from the target.', 'cast_spell': LEYFEED,
          'target': TARGET, 'debuffs': [[1, BUFFS]], 'trials': 2,
          'arms': [{'name': 'without', 'expected': [[1, 2]]},
                   {'name': 'with', 'learns': [MAGIC_FEEDER], 'expected': [[1, 3]]}]}


def stolen(expectation, count: int) -> dict[str, float]:
    values = {}
    for trial in expectation.model['reads']:
        for index, (before, after) in enumerate(trial):
            values[before] = 1.0
            values[after] = 0.0 if index < count else 1.0
    return values


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class DispelCountEnemyTargetTests(unittest.TestCase):
    def setUp(self):
        self.runemaster = load_class_file(RUNEMASTER_CLASS_ID)

    def built(self, **changes):
        return behaviour_scenario(self.runemaster, {**FEEDER, **changes})

    def test_the_buffs_are_set_read_and_stolen_on_the_dummy(self):
        scenario, expectations = self.built()
        steps = run.validate(scenario, run.SIMULATED_CLOCK)['steps']
        self.assertEqual([player['id'] for player in scenario['players']], [CASTER])
        self.assertEqual(len(scenario['creatures']), 1)
        self.assertFalse(any(step['action'] == 'group' for step in steps))
        auras = [step for step in steps if step['action'] == 'set_aura' and step.get('spell') in BUFFS]
        self.assertEqual({(step['actor'], step['target']) for step in auras}, {(CASTER, TARGET)})
        reads = [step for step in steps if step['action'] == 'assert' and step.get('spell') in BUFFS]
        self.assertEqual({step['actor'] for step in reads}, {TARGET})
        casts = [step for step in steps if step['action'] == 'cast' and step['spell'] == LEYFEED]
        self.assertEqual({step['target'] for step in casts}, {TARGET})
        self.assertEqual({expectation.model['holder'] for expectation in expectations}, {TARGET})
        self.assertIn('the auras it lost are counted', scenario['contract'])

    def test_the_default_target_is_unchanged(self):
        ally = {key: value for key, value in FEEDER.items() if key != 'target'}
        self.assertEqual(behaviour_scenario(self.runemaster, ally),
                         behaviour_scenario(self.runemaster, {**ally, 'target': 'ally'}))
        _, expectations = behaviour_scenario(self.runemaster, ally)
        self.assertFalse(any('holder' in expectation.model for expectation in expectations))

    def test_the_count_of_stolen_buffs_is_judged_exactly(self):
        _, (without, with_feeder) = self.built()
        for expectation, ok, other in ((without, 2, 3), (with_feeder, 3, 2)):
            with self.subTest(arm=expectation.model['arm']):
                verdict = judge_behaviour(base_verdict(expectation), FakeRun(stolen(expectation, ok)), expectation)
                self.assertEqual(verdict.status, 'ok')
                self.assertIn('buffs removed', verdict.explanation)
                verdict = judge_behaviour(base_verdict(expectation), FakeRun(stolen(expectation, other)), expectation)
                self.assertEqual(verdict.status, 'alert')

    def test_another_target_or_a_grouped_dummy_is_refused(self):
        with self.assertRaises(ValueError):
            self.built(target=CASTER)
        with self.assertRaises(ValueError):
            self.built(group=True)


if __name__ == '__main__':
    unittest.main()
