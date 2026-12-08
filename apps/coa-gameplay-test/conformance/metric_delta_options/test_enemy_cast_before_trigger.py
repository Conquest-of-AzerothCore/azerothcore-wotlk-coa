import unittest

from behaviours import behaviour_scenario
from compare import judge_behaviour
from profile import DBC_DIR, load_class_file
import run
from test_behaviours import FakeRun, base_verdict

BARBARIAN_CLASS_ID = 12
FROSTBOLT = 116
ANCESTRAL_STRIKE = 802450
OPTION = {'spell': FROSTBOLT, 'lead_ms': 800}
ENTRY = {'spell': 712467, 'name': "Spirit of War (the enemy mage's spell pushback +20%)", 'kind': 'metric_delta',
         'variant': 'enemy_pushback', 'label_suffix': 'enemy_pushback',
         'quote': 'and increasing their spell pushback from casting by $s3%.', 'trigger_spell': ANCESTRAL_STRIKE,
         'target': 'enemy', 'enemy_player_race': 2, 'enemy_player_class': 8, 'measure_actor': 'enemy',
         'setup_only_after': True, 'setup_casts': [712467], 'setup_target': 'caster', 'setup_wait_ms': 1600,
         'cast_power': 100, 'enemy_cast_before_trigger': OPTION, 'metric': 'cast_pushback_ms', 'fields': {},
         'before_expected': 500, 'expected': 1100, 'expected_gain': 600, 'tolerance': 0, 'wait_ms': 100,
         'expire_ms': 3000, 'void_on_cast_failure': True}


def built(**changes):
    return behaviour_scenario(load_class_file(BARBARIAN_CLASS_ID), {**ENTRY, **changes})


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class EnemyCastBeforeTriggerTests(unittest.TestCase):
    def test_the_enemy_starts_its_cast_at_the_caster_right_before_every_trigger(self):
        scenario, [expectation] = built()
        run.validate(scenario)
        steps = scenario['steps']
        triggers = [index for index, step in enumerate(steps) if step.get('action') == 'cast'
                    and step['actor'] == 'caster' and step['spell'] == ANCESTRAL_STRIKE]
        self.assertEqual(len(triggers), 2)
        for index in triggers:
            self.assertEqual(steps[index - 3:index],
                             [{'action': 'reset_cooldown', 'actor': 'enemy', 'spell': FROSTBOLT},
                              {'action': 'cast', 'actor': 'enemy', 'spell': FROSTBOLT, 'target': 'caster'},
                              {'action': 'wait', 'label': f'{FROSTBOLT} cast lead', 'ms': 800}])
        learns = [index for index, step in enumerate(steps) if step == {'action': 'learn', 'actor': 'enemy',
                                                                         'spell': FROSTBOLT}]
        self.assertEqual(len(learns), 1)
        self.assertLess(learns[0], triggers[0])
        self.assertEqual(expectation.model['enemy_cast_before_trigger'], OPTION)
        self.assertIn('800 ms into that cast', scenario['contract'])

    def test_without_the_option_the_enemy_casts_nothing(self):
        plain = {key: value for key, value in ENTRY.items() if key != 'enemy_cast_before_trigger'}
        scenario, [expectation] = behaviour_scenario(load_class_file(BARBARIAN_CLASS_ID), plain)
        self.assertNotIn('enemy_cast_before_trigger', expectation.model)
        self.assertFalse(any(step.get('actor') == 'enemy' and step.get('action') == 'cast'
                             for step in scenario['steps']))

    def test_the_pushback_gain_is_judged_on_the_enemy_reads(self):
        _, [expectation] = built()

        def judged(before: float, after: float) -> str:
            values = {expectation.model['before_label']: before, expectation.model['after_label']: after}
            return judge_behaviour(base_verdict(expectation), FakeRun(values), expectation).status

        self.assertEqual(judged(500.0, 1100.0), 'ok')
        for after in (1000.0, 1050.0, 1200.0):
            with self.subTest(after=after):
                self.assertEqual(judged(500.0, after), 'alert')

    def test_a_malformed_option_a_non_enemy_target_or_a_cast_without_pushback_is_refused(self):
        refused = [{'enemy_cast_before_trigger': raw} for raw in
                   ({'spell': FROSTBOLT}, {'spell': FROSTBOLT, 'lead_ms': -1}, {'spell': True, 'lead_ms': 800},
                    {'spell': FROSTBOLT, 'lead_ms': 800, 'actor': 'enemy'}, [FROSTBOLT, 800])]
        refused += [{'enemy_cast_before_trigger': {'spell': FROSTBOLT, 'lead_ms': 1300}},
                    {'enemy_cast_before_trigger': {'spell': ANCESTRAL_STRIKE, 'lead_ms': 0}},
                    {'target': 'caster'}]
        for changes in refused:
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                built(**changes)
