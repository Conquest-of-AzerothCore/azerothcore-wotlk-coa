import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, for_entry, load_class_file
import run

DEATHSTALKER, UNDERWALK, APPARITION, STEALTH = 804054, 800797, 705389, 1784


def deathstalker_entry(**changes) -> dict:
    entry = {'spell': DEATHSTALKER, 'kind': 'metric_delta',
             'quote': 'While stalking an enemy, you are able to see all nearby stealthed enemies.',
             'name': 'Deathstalker (stealth detection)', 'variant': 'stealth_detection',
             'label_suffix': 'stealth_detection', 'trigger_spell': DEATHSTALKER, 'target': 'dummy',
             'setup_casts': [UNDERWALK], 'setup_target': 'caster', 'setup_wait_ms': 1600, 'cast_in_before': False,
             'measure_actor': 'caster', 'metric': 'can_detect', 'fields': {'target': 'lurker'},
             'before_expected': 0, 'expected': 1, 'wait_ms': 500, 'expire_ms': 500,
             'lurker': {'distance': 20, 'observer': 'caster', 'auras': [[STEALTH, 1]]}, **changes}
    return {key: value for key, value in entry.items() if value is not None}


def apparition_entry(**changes) -> dict:
    entry = {'spell': APPARITION, 'kind': 'metric_delta',
             'quote': 'reduces the chance for enemies to see you while stealthed',
             'name': 'Apparition (stealth level)', 'variant': 'stealth_level', 'label_suffix': 'stealth_level',
             'trigger_spell': UNDERWALK, 'target': 'caster', 'measure_actor': 'lurker', 'metric': 'can_detect',
             'fields': {'target': 'caster'}, 'before_expected': 1, 'expected': 0,
             'lurker': {'distance': 20, 'observer': 'lurker'}, **changes}
    return {key: value for key, value in entry.items() if value is not None}


def scenario_of(entry: dict) -> dict:
    scenario, _ = behaviour_scenario(for_entry(load_class_file(30), entry['spell'], 'Soul'), entry)
    return scenario


STEALTH_STEP = {'action': 'set_aura', 'actor': 'caster', 'target': 'lurker', 'spell': STEALTH, 'stacks': 1}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class LurkerTests(unittest.TestCase):
    def test_the_caster_reads_whether_it_detects_a_stealthed_lurker(self):
        scenario = scenario_of(deathstalker_entry())
        run.validate(scenario)
        lurker = scenario['creatures'][-1]
        self.assertEqual((lurker['id'], lurker['distance'], lurker['stationary']), ('lurker', 20.0, True))
        self.assertNotIn('face_caster', lurker)
        self.assertEqual(scenario['creatures'][0]['id'], 'dummy')
        steps = scenario['steps']
        reads = [step for step in steps if step.get('metric') == 'can_detect']
        self.assertEqual([(step['actor'], step['target']) for step in reads], [('caster', 'lurker')] * 2)
        labels = [step.get('label') for step in steps]
        self.assertEqual(sum(step == STEALTH_STEP for step in steps), 2)
        self.assertLess(steps.index(STEALTH_STEP), labels.index(f'{DEATHSTALKER} can_detect before'))
        self.assertIn('the caster detects the lurker', scenario['contract'])

    def test_a_facing_lurker_reads_whether_it_detects_the_caster(self):
        scenario = scenario_of(apparition_entry())
        run.validate(scenario)
        self.assertEqual([creature['id'] for creature in scenario['creatures']], ['lurker'])
        self.assertTrue(scenario['creatures'][0]['face_caster'])
        reads = [step for step in scenario['steps'] if step.get('metric') == 'can_detect']
        self.assertEqual([(step['actor'], step['target']) for step in reads], [('lurker', 'caster')] * 2)

    def test_without_the_option_there_is_no_lurker(self):
        scenario = scenario_of(deathstalker_entry(lurker=None, fields={'target': 'dummy'}))
        self.assertEqual([creature['id'] for creature in scenario['creatures']], ['dummy'])

    def test_the_reading_must_match_the_observer(self):
        for change in ({'fields': {'target': 'dummy'}}, {'metric': 'aura', 'fields': {'spell': DEATHSTALKER}},
                       {'lurker': {'distance': 20, 'observer': 'lurker'}},
                       {'lurker': {'distance': 0, 'observer': 'caster'}},
                       {'lurker': {'distance': 20, 'observer': 'caster', 'auras': [[STEALTH]]}},
                       {'lurker': {'distance': 20, 'observer': 'dummy'}}):
            with self.subTest(change=change), self.assertRaises(ValueError):
                scenario_of(deathstalker_entry(**change))
