import unittest

from behaviours import BEHAVIOUR_METRIC_DELTA, behaviour_scenario
from compare import Verdict
from metric_delta_options.swing_cast import parse, verdict
from profile import CASTER, DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun

BARBARIAN = 12
RANCOR = 704876
BRUTAL_SWING = 501001
ANCESTRAL_STRIKE = 802450
SWING_MS = 3600


def rancor_entry(**changes) -> dict:
    return {'kind': 'metric_delta', 'spell': RANCOR, 'name': 'Rancor (two extra auto attacks)',
            'label_suffix': 'extra_attacks',
            'quote': 'Your Brutal Swing triggers $s1 extra auto attacks against your current target for each target '
                     'hit.',
            'trigger_spell': RANCOR, 'gate_spell': RANCOR, 'target': 'dummy', 'attack_swings': 1,
            'swing_cast': BRUTAL_SWING, 'learn': [BRUTAL_SWING], 'cast_power': 100, 'void_on_cast_failure': True,
            'metric': 'melee_attack_count', 'fields': {'hand': 0}, 'before_expected': 0, 'expected': 2,
            'expected_gain': 2, 'tolerance': 0, 'wait_ms': 500, 'expire_ms': 500, **changes}


def without(entry: dict, key: str) -> dict:
    return {name: value for name, value in entry.items() if name != key}


def base_verdict() -> Verdict:
    return Verdict(label='704876 behaviour_metric_delta extra_attacks', status='ok', measured=2.0, expected=2.0,
                   low=2.0, high=2.0, explanation='base', scenario='s', spell_id=RANCOR, rank_id=RANCOR,
                   check=BEHAVIOUR_METRIC_DELTA, build='a' * 64)


GUARD = {'spell': BRUTAL_SWING, 'hits': 1, 'labels': {'before': 'b hits', 'after': 'a hits'}}


class SwingCastUnitTests(unittest.TestCase):
    def test_parse_accepts_a_spell_id(self):
        self.assertEqual(parse(BRUTAL_SWING), BRUTAL_SWING)

    def test_parse_refuses_other_values(self):
        for bad in (0, -1, True, '501001', 501001.0, [BRUTAL_SWING]):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                parse(bad)

    def test_one_landed_hit_in_each_phase_keeps_the_verdict(self):
        judged = verdict(base_verdict(), FakeRun({'b hits': 1, 'a hits': 2}), GUARD)
        self.assertEqual(judged.status, 'ok')
        self.assertIn('501001 landed 1 hits in each phase', judged.explanation)

    def test_a_missed_or_extra_hit_or_a_missing_read_voids_the_trial(self):
        for values in ({'b hits': 0, 'a hits': 1}, {'b hits': 1, 'a hits': 1}, {'b hits': 1, 'a hits': 3},
                       {'b hits': 1}, {'a hits': 2}):
            with self.subTest(values=values):
                self.assertEqual(verdict(base_verdict(), FakeRun(values), GUARD).status, 'unmeasured')


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SwingCastScenarioTests(unittest.TestCase):
    def test_every_swing_of_both_phases_follows_a_cast_of_the_next_swing_spell(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(BARBARIAN), rancor_entry(attack_swings=2))
        run.validate(scenario)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps)
                 if step['action'] == 'cast' and step['spell'] == BRUTAL_SWING]
        attacks = [index for index, step in enumerate(steps) if step['action'] == 'attack']
        labels = [step.get('label') for step in steps]
        before, after = labels.index(expectation.model['before_label']), labels.index(expectation.model['after_label'])
        self.assertEqual(len(casts), 4)
        self.assertEqual(len(attacks), 4)
        self.assertTrue(casts[0] < attacks[0] < casts[1] < attacks[1] < before < casts[2] < attacks[2] < casts[3]
                        < attacks[3] < after)
        for cast, attack in zip(casts, attacks):
            self.assertEqual(steps[cast], {'action': 'cast', 'actor': CASTER, 'spell': BRUTAL_SWING,
                                           'target': 'dummy'})
            self.assertIn({'action': 'set_power', 'actor': CASTER, 'power': 3, 'value': 100}, steps[cast - 3:cast])
            self.assertEqual(steps[attack + 1]['ms'], SWING_MS // 2)
            self.assertEqual(steps[attack + 2], {'action': 'stop_attack', 'actor': CASTER})
            self.assertEqual(steps[attack + 3]['ms'], SWING_MS - SWING_MS // 2)
        self.assertFalse(any(step.get('label') == 'swings' for step in steps))
        guard = expectation.model['swing_cast']
        self.assertEqual((guard['spell'], guard['hits']), (BRUTAL_SWING, 2))
        self.assertEqual(steps[before - 1]['label'], guard['labels']['before'])
        self.assertEqual(steps[after - 1]['label'], guard['labels']['after'])
        self.assertEqual((steps[after - 1]['metric'], steps[after - 1]['spell']), ('spell_damage_count', BRUTAL_SWING))
        self.assertIn('half the 3600 ms swing interval', scenario['contract'])

    def test_without_the_option_the_phase_is_one_attack(self):
        entry = without(without(rancor_entry(), 'swing_cast'), 'void_on_cast_failure')
        scenario, [expectation] = behaviour_scenario(load_class_file(BARBARIAN), entry)
        self.assertFalse(any(step['action'] == 'cast' and step.get('spell') == BRUTAL_SWING
                             for step in scenario['steps']))
        self.assertEqual(sum(step.get('label') == 'swings' for step in scenario['steps']), 2)
        self.assertNotIn('swing_cast', expectation.model)

    def test_refused_shapes(self):
        for entry in (without(rancor_entry(), 'void_on_cast_failure'), rancor_entry(learn=[]),
                      rancor_entry(swing_cast=ANCESTRAL_STRIKE, learn=[ANCESTRAL_STRIKE]),
                      without(rancor_entry(trigger_spell=ANCESTRAL_STRIKE), 'attack_swings')):
            with self.subTest(entry=entry), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(BARBARIAN), entry)


if __name__ == '__main__':
    unittest.main()
