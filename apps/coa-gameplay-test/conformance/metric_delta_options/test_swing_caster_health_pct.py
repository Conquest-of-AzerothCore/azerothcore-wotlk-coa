import unittest

from behaviours import BEHAVIOUR_METRIC_DELTA, behaviour_scenario
from compare import Verdict
from metric_delta_options.swing_caster_health_pct import parse, verdict
from profile import CASTER, DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun
from values import FIXTURE_MAX_HEALTH

BARBARIAN = 12
SAVAGERY = 800943
BORN_IN_BLOOD = 560521


def savagery_entry(**changes) -> dict:
    return {'kind': 'metric_delta', 'spell': SAVAGERY, 'name': 'Savagery (an auto attack grants Born in Blood)',
            'label_suffix': 'auto_attack_low_health',
            'quote': 'While below 35% health, your auto attacks, Ancestral Strike, and Throw Weapon now grant Born in '
                     'Blood.',
            'trigger_spell': SAVAGERY, 'gate_spell': SAVAGERY, 'target': 'dummy', 'attack_swings': 1,
            'swing_caster_health_pct': 30, 'disable_regeneration': True, 'metric': 'aura',
            'fields': {'spell': BORN_IN_BLOOD}, 'before_expected': 0, 'expected': 1, 'tolerance': 0, 'wait_ms': 200,
            'expire_ms': 500, **changes}


def without(entry: dict, key: str) -> dict:
    return {name: value for name, value in entry.items() if name != key}


def base_verdict() -> Verdict:
    return Verdict(label='800943 behaviour_metric_delta auto_attack_low_health', status='ok', measured=1.0,
                   expected=1.0, low=1.0, high=1.0, explanation='base', scenario='s', spell_id=SAVAGERY,
                   rank_id=SAVAGERY, check=BEHAVIOUR_METRIC_DELTA, build='a' * 64)


READS = {'pct': 30, 'labels': {'before': 'b health', 'after': 'a health'},
         'swings': {'before': ['b start', 'b end'], 'after': ['a start', 'a end']}}
SWUNG = {'b start': 0, 'b end': 2, 'a start': 2, 'a end': 3}


class SwingCasterHealthUnitTests(unittest.TestCase):
    def test_parse_accepts_a_percent_strictly_between_0_and_100(self):
        self.assertEqual(parse(30), 30)
        self.assertEqual(parse(99), 99)

    def test_parse_refuses_other_values(self):
        for bad in (0, 100, -5, True, 30.0, '30'):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                parse(bad)

    def test_reads_at_or_below_the_fixture_keep_the_verdict(self):
        judged = verdict(base_verdict(), FakeRun({'b health': 30, 'a health': 29.5, **SWUNG}), READS)
        self.assertEqual(judged.status, 'ok')
        self.assertIn('read 30% and 29.5% health before the swings and landed 2 and 1 main-hand hits',
                      judged.explanation)

    def test_a_read_above_the_fixture_or_a_missing_read_voids_the_trial(self):
        for values in ({'b health': 30, 'a health': 31}, {'b health': 100, 'a health': 30}, {'b health': 30}):
            with self.subTest(values=values):
                self.assertEqual(verdict(base_verdict(), FakeRun({**values, **SWUNG}), READS).status, 'unmeasured')

    def test_a_phase_without_a_landed_hit_or_an_unread_count_voids_the_trial(self):
        health = {'b health': 30, 'a health': 30}
        for swings in ({'b start': 0, 'b end': 1, 'a start': 1, 'a end': 1}, {'b start': 0, 'b end': 0, 'a start': 0,
                       'a end': 1}, {'b start': 0, 'b end': 1, 'a start': 1}):
            with self.subTest(swings=swings):
                self.assertEqual(verdict(base_verdict(), FakeRun({**health, **swings}), READS).status, 'unmeasured')


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SwingCasterHealthScenarioTests(unittest.TestCase):
    def test_each_attack_phase_sets_and_reads_the_caster_health_before_it_attacks(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(BARBARIAN), savagery_entry())
        run.validate(scenario)
        steps = scenario['steps']
        attacks = [index for index, step in enumerate(steps) if step['action'] == 'attack']
        health = [index for index, step in enumerate(steps) if step['action'] == 'set_health']
        labels = expectation.model['swing_caster_health_pct']['labels']
        reads = [[step.get('label') for step in steps].index(labels[moment]) for moment in ('before', 'after')]
        self.assertEqual(len(attacks), 2)
        self.assertEqual(len(health), 2)
        for set_index, read_index, attack in zip(health, reads, attacks):
            self.assertTrue(set_index < read_index < attack)
            self.assertEqual(steps[set_index], {'action': 'set_health', 'actor': CASTER,
                                                'value': 30 * FIXTURE_MAX_HEALTH // 100,
                                                'maximum': FIXTURE_MAX_HEALTH})
            self.assertEqual(steps[read_index]['metric'], 'health_pct')
            hits = steps[read_index + 1]
            self.assertEqual((hits['metric'], hits['hand']), ('melee_damage_count', 0))
        self.assertTrue(attacks[0] < reads[1])
        swings = expectation.model['swing_caster_health_pct']['swings']
        for moment in ('before', 'after'):
            end = [step.get('label') for step in steps].index(swings[moment][1])
            self.assertEqual(steps[end + 1]['label'], expectation.model[f'{moment}_label'])
        self.assertIs(scenario['players'][0]['allow_regeneration'], False)
        self.assertIn('sets the caster to 30% health', scenario['contract'])

    def test_without_the_option_no_health_is_set(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(BARBARIAN),
                                                     without(savagery_entry(), 'swing_caster_health_pct'))
        self.assertFalse(any(step['action'] == 'set_health' for step in scenario['steps']))
        self.assertNotIn('swing_caster_health_pct', expectation.model)

    def test_refused_shapes(self):
        for entry in (savagery_entry(disable_regeneration=False), savagery_entry(caster_health=[3000, 10000]),
                      without(savagery_entry(trigger_spell=802450), 'attack_swings')):
            with self.subTest(entry=entry), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(BARBARIAN), entry)


if __name__ == '__main__':
    unittest.main()
