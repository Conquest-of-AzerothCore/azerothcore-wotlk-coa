import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_class_file
from test_behaviours import FakeRun, base_verdict

RUNEMASTER_CLASS_ID = 32
LEYLINE_ADJUSTMENT = 561265


def adjustment_entry(**changes) -> dict:
    entry = {'spell': LEYLINE_ADJUSTMENT, 'name': 'Leyline Adjustment', 'kind': 'threat_redirect',
             'variant': 'redirect', 'quote': 'redirect the threat you generate for $d to the targeted party member.',
             **changes}
    return {key: value for key, value in entry.items() if value is not None}


def after_group(scenario: dict) -> list[dict]:
    steps = scenario['steps']
    return steps[next(index for index, step in enumerate(steps) if step['action'] == 'group'):]


def gained(expectation, gains: dict[tuple[str, str], float]) -> dict[str, float]:
    values = {}
    for phase, moments in expectation.model['reads'].items():
        for holder, label in moments['before'].items():
            values[label] = 100.0
            values[moments['after'][holder]] = 100.0 + gains[(phase, holder)]
    return values


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class ThreatRedirectDirectionTest(unittest.TestCase):
    def setUp(self):
        self.runemaster = load_class_file(RUNEMASTER_CLASS_ID)

    def built(self, **changes):
        return behaviour_scenario(self.runemaster, adjustment_entry(**changes))

    def judged(self, gains: dict[tuple[str, str], float]) -> str:
        _, (expectation,) = self.built(direction='to_target')
        return judge_behaviour(base_verdict(expectation), FakeRun(gained(expectation, gains)), expectation).status

    def test_the_default_direction_is_unchanged(self):
        self.assertEqual(self.built(direction='to_caster'), self.built())
        scenario, (expectation,) = self.built()
        self.assertNotIn('redirect', expectation.model)
        self.assertEqual({step['actor'] for step in after_group(scenario) if step['action'] in ('attack', 'relocate')},
                         {'ally'})

    def test_to_target_has_the_caster_attack_and_cast_at_the_party_member(self):
        scenario, (expectation,) = self.built(direction='to_target')
        steps = after_group(scenario)
        self.assertEqual({step['actor'] for step in steps if step['action'] in ('attack', 'relocate')}, {'caster'})
        cast = next(step for step in steps if step['action'] == 'cast' and step['spell'] == LEYLINE_ADJUSTMENT)
        self.assertEqual(cast['target'], 'ally')
        self.assertEqual(expectation.model['redirect'], {'attacker': 'caster', 'receiver': 'ally'})
        self.assertIn('none to the caster', scenario['contract'])

    def test_the_caster_threat_moving_to_the_member_is_ok_and_the_other_patterns_alert(self):
        moved = {('control', 'caster'): 500.0, ('control', 'ally'): 0.0,
                 ('treatment', 'caster'): 0.0, ('treatment', 'ally'): 500.0}
        self.assertEqual(self.judged(moved), 'ok')
        kept = {**moved, ('treatment', 'caster'): 500.0, ('treatment', 'ally'): 0.0}
        self.assertEqual(self.judged(kept), 'alert')
        split = {**moved, ('treatment', 'caster'): 250.0, ('treatment', 'ally'): 250.0}
        self.assertEqual(self.judged(split), 'alert')

    def test_an_unknown_direction_is_refused(self):
        for raw in ('ally', 1, None):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(self.runemaster, {**adjustment_entry(), 'direction': raw})


if __name__ == '__main__':
    unittest.main()
