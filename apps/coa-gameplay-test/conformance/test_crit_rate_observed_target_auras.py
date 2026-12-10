import unittest

from behaviours import behaviour_scenario
from compare import Verdict, judge_behaviour
from profile import DBC_DIR, load_class_file
import run

LUNAR_LANCE = 801132
IMMOLATE = 348
SPELL_PENETRATION = 823764
CRUSHING_LANCE = 561062
TRIALS = 6
BURNING = {'action': 'set_aura', 'actor': 'caster', 'spell': IMMOLATE, 'stacks': 1, 'target': 'dummy',
           'caster': 'caster'}
ENTRY = {'spell': CRUSHING_LANCE, 'kind': 'crit_rate', 'name': 'Lunar Lance crits on Burning targets',
         'label_suffix': 'burning_crit', 'quote': 'Your Lunar Lance is now guaranteed to critically strike',
         'expected': 100, 'treatment_share': 100, 'observe_spell': LUNAR_LANCE, 'cast_power': 2000,
         'dummy_distance': 5, 'target_auras': [[IMMOLATE, 1]],
         'control': {'auras': [[SPELL_PENETRATION, 1]]},
         'treatment': {'auras': [[SPELL_PENETRATION, 1], [CRUSHING_LANCE, 1]]}, 'trials': TRIALS}


class FakeRun:
    def __init__(self, values: dict):
        self.values = values
        self.key = 'fake'
        self.status = 'completed'
        self.message = ''
        self.steps = []
        self.max_step_ms = None
        self.cast_failures = {}


def base_verdict(expectation) -> Verdict:
    return Verdict(expectation.label, 'alert', None, None, None, None, '', 'fake-key', expectation.spell_id,
                   expectation.rank_id, expectation.check)


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CritRateObservedTargetAurasTests(unittest.TestCase):
    def built(self, **changes):
        scenario, expectations = behaviour_scenario(load_class_file(26), {**ENTRY, **changes})
        run.validate(scenario, run.SIMULATED_CLOCK)
        return scenario, expectations

    def test_the_fixture_is_set_on_the_dummy_before_every_cast_of_the_observed_spell(self):
        scenario, [expectation] = self.built()
        steps = scenario['steps']
        lances = [index for index, step in enumerate(steps) if step['action'] == 'cast']
        self.assertEqual([steps[index]['spell'] for index in lances], [LUNAR_LANCE] * 2 * TRIALS)
        for cast in lances:
            previous = max(index for index in lances + [-1] if index < cast)
            self.assertIn(BURNING, steps[previous + 1:cast])
        self.assertNotIn('cast_spell', expectation.model)
        self.assertIn('the fixture auras [(348, 1)] are set on the dummy by the caster before every cast of the '
                      'observed spell', scenario['contract'])

    def test_mutant_without_the_key_the_scenario_has_no_fixture_and_is_otherwise_the_same(self):
        plain, plain_expectations = self.built(target_auras=[])
        burning, burning_expectations = self.built()
        self.assertNotIn(BURNING, plain['steps'])
        self.assertEqual(plain['steps'], [step for step in burning['steps'] if step != BURNING])
        self.assertEqual(plain_expectations, burning_expectations)

    def judged(self, treatment_crits: int, hits: int = 3000) -> str:
        _, [expectation] = self.built()
        values = {}
        for arm, crits in (('control', hits // 10), ('treatment', treatment_crits)):
            marks = expectation.model['reads'][arm]
            values.update({marks['start']['hits']: 0.0, marks['start']['crits']: 0.0,
                           marks['end']['hits']: float(hits), marks['end']['crits']: float(crits)})
        return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation).status

    def test_seeded_every_treatment_hit_critical_is_ok_and_a_natural_share_alerts(self):
        self.assertEqual(self.judged(3000), 'ok')
        self.assertEqual(self.judged(300), 'alert')


if __name__ == '__main__':
    unittest.main()
