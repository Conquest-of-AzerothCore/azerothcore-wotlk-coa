import unittest

from behaviours import behaviour_scenario
from compare import Verdict, judge_behaviour
from profile import DBC_DIR, load_fixture_class_file
from test_crit_rate_refresh import ENTRY as REFRESH_ENTRY
import run
from values import TARGET

INSTINCT = 801434
ASSAULT = 503103
MORTAL_WOUNDS = 504291
TRIALS = 6
ENTRY = {'spell': 707319, 'kind': 'crit_rate', 'name': 'Instinctual Combatant (the first Assault after Instinct)',
         'variant': 'assault_first', 'label_suffix': 'assault_first',
         'quote': 'and guarantees your next 3 Skullpiercers or Assaults within $520572d to critically strike.',
         'expected': 100, 'treatment_share': 100, 'observe_spell': ASSAULT, 'control': {'casts': [INSTINCT]},
         'treatment': {'learn': [707319], 'casts': [INSTINCT]}, 'trials': TRIALS, 'cast_power': 100}
HEALTH = {'action': 'set_health_pct', 'actor': 'caster', 'target': TARGET, 'pct': 15}


def health_steps(steps: list[dict]) -> list[int]:
    return [index for index, step in enumerate(steps) if step == HEALTH]


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CritRateTargetStateTests(unittest.TestCase):
    def built(self, entry: dict):
        scenario, expectations = behaviour_scenario(load_fixture_class_file(23), entry)
        run.validate(scenario, run.SIMULATED_CLOCK)
        return scenario, expectations

    def test_each_arm_first_brings_the_dummy_below_the_observed_spell_health_state(self):
        scenario, _ = self.built(ENTRY)
        steps = scenario['steps']
        assaults = [index for index, step in enumerate(steps)
                    if step['action'] == 'cast' and step['spell'] == ASSAULT]
        healths = health_steps(steps)
        self.assertEqual(len(assaults), 2 * TRIALS)
        self.assertEqual(len(healths), 2)
        self.assertLess(healths[0], assaults[0])
        self.assertGreater(healths[1], assaults[TRIALS - 1])
        self.assertLess(healths[1], assaults[TRIALS])
        for index in healths:
            self.assertEqual(steps[index + 1], {'action': 'wait', 'ms': 1000})
        self.assertIn(f'the control arm first brings the dummy to the fixture of {ASSAULT}\'s own TargetAuraState 2 '
                      f'once', scenario['contract'])
        self.assertIn('the treatment arm first brings', scenario['contract'])

    def test_an_observed_spell_without_a_target_state_gets_no_health_step(self):
        scenario, _ = self.built(REFRESH_ENTRY)
        self.assertEqual(health_steps(scenario['steps']), [])
        self.assertFalse([step for step in scenario['steps'] if step['action'] == 'set_health_pct'])
        self.assertNotIn('TargetAuraState', scenario['contract'])

    def test_target_auras_are_refused(self):
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), {**ENTRY, 'target_auras': [[MORTAL_WOUNDS, 1]]})

    def judged(self, treatment_crits: int, treatment_hits: int = TRIALS * 40) -> str:
        from test_behaviours import FakeRun
        _, expectations = self.built(ENTRY)
        expectation = expectations[0]
        values = {}
        for arm, hits, crits in (('control', TRIALS * 40, 0), ('treatment', treatment_hits, treatment_crits)):
            marks = expectation.model['reads'][arm]
            values.update({marks['start']['hits']: 0.0, marks['start']['crits']: 0.0,
                           marks['end']['hits']: float(hits), marks['end']['crits']: float(crits)})
        for arm, labels in expectation.model.get('knows', {}).items():
            values.update({label: float(spell in expectation.model['learned'][arm]) for spell, label in labels.items()})
        base = Verdict(expectation.label, 'alert', None, None, None, None, '', 'fake', expectation.spell_id,
                       expectation.rank_id, expectation.check)
        return judge_behaviour(base, FakeRun(values), expectation).status

    def test_every_assault_critical_reads_ok_and_a_lost_guarantee_alerts(self):
        self.assertEqual(self.judged(TRIALS * 40), 'ok')
        self.assertEqual(self.judged(TRIALS * 30), 'alert')

    def test_refused_assaults_are_not_judged(self):
        self.assertEqual(self.judged(0, 0), 'insufficient_trials')


if __name__ == '__main__':
    unittest.main()
