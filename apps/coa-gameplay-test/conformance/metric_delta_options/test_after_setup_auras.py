import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, load_class_file
import run

FIXTURE = {'index': 0, 'auras': [[557325, 19, 'dummy', 'caster']]}
SET_STEP = {'action': 'set_aura', 'actor': 'caster', 'spell': 557325, 'stacks': 19, 'target': 'dummy',
            'caster': 'caster'}


def cap_entry(**changes) -> dict:
    return {'spell': 557325, 'name': 'Outmaneuver (the mark stops at 20 stacks)', 'kind': 'metric_delta',
            'label_suffix': 'stack_cap',
            'quote': 'Dealing melee damage to them adds a stack to this effect, up to $u stacks.',
            'trigger_spell': 501732, 'target': 'dummy', 'dummy_distance': 10, 'measure_actor': 'dummy',
            'cast_in_before': False, 'setup_in_before': True, 'setup_casts': [557325, 501732], 'setup_wait_ms': 1100,
            'cast_power': 100, 'metric': 'aura_stacks', 'fields': {'spell': 557325, 'caster': 'caster'},
            'before_expected': 20, 'expected': 20, 'wait_ms': 500, 'expire_ms': 9000,
            'after_setup_auras': FIXTURE, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AfterSetupAurasTests(unittest.TestCase):
    def built(self, entry):
        scenario, [expectation] = behaviour_scenario(load_class_file(21), entry)
        run.validate(scenario)
        return scenario, expectation

    def test_each_phase_sets_the_aura_right_after_the_named_setup_cast(self):
        scenario, expectation = self.built(cap_entry())
        steps = scenario['steps']
        outmaneuvers = [index for index, step in enumerate(steps)
                        if step.get('action') == 'cast' and step['spell'] == 557325]
        strikes = [index for index, step in enumerate(steps)
                   if step.get('action') == 'cast' and step['spell'] == 501732]
        sets = [index for index, step in enumerate(steps) if step == SET_STEP]
        self.assertEqual((len(outmaneuvers), len(strikes), len(sets)), (2, 3, 2))
        for cast, fixture in zip(outmaneuvers, sets):
            self.assertEqual(steps[cast + 1], {'action': 'wait', 'ms': 1100})
            self.assertEqual(fixture, cast + 2)
        self.assertTrue(sets[0] < strikes[0] < sets[1] < strikes[1] < strikes[2])
        self.assertIn('sets aura 557325 on the dummy by the caster to 19 stacks', scenario['contract'])
        self.assertEqual(expectation.model['after_setup_auras'], {'index': 0, 'auras': [[557325, 19, 'dummy',
                                                                                         'caster']]})

    def test_a_later_index_follows_its_own_setup_cast(self):
        scenario, _ = self.built(cap_entry(after_setup_auras={'index': 1, 'auras': [[557325, 19, 'dummy',
                                                                                       'caster']]}))
        steps = scenario['steps']
        sets = [index for index, step in enumerate(steps) if step == SET_STEP]
        strikes = [index for index, step in enumerate(steps)
                   if step.get('action') == 'cast' and step['spell'] == 501732]
        self.assertEqual([steps[index - 2]['spell'] for index in sets], [501732, 501732])
        self.assertEqual([index + 2 for index in strikes[:2]], sets)

    def test_without_the_option_the_scenario_is_unchanged(self):
        plain = {key: value for key, value in cap_entry().items() if key != 'after_setup_auras'}
        scenario, expectation = self.built(plain)
        self.assertNotIn('after_setup_auras', expectation.model)
        self.assertNotIn(SET_STEP, scenario['steps'])
        self.assertNotIn('a fixture sets', scenario['contract'])

    def test_refused_inputs(self):
        for raw in (True, [], {'index': 0}, {'auras': FIXTURE['auras']}, {**FIXTURE, 'extra': 1},
                    {'index': -1, 'auras': FIXTURE['auras']}, {'index': True, 'auras': FIXTURE['auras']},
                    {'index': 2, 'auras': FIXTURE['auras']}, {'index': 0, 'auras': []},
                    {'index': 0, 'auras': [[557325, 0, 'dummy', 'caster']]},
                    {'index': 0, 'auras': [[557325, 19, 'ally', 'caster']]},
                    {'index': 0, 'auras': [[557325, 19, 'dummy', 'striker']]},
                    {'index': 0, 'auras': [[557325, 19, 'dummy']]},
                    {'index': 0, 'auras': [[557325, 19, 'dummy', 'caster'], [557325, 18, 'dummy', 'caster']]}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(21), cap_entry(after_setup_auras=raw))
        no_setup = {key: value for key, value in cap_entry().items()
                    if key not in ('setup_casts', 'setup_in_before', 'setup_wait_ms')}
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(21), no_setup)


if __name__ == '__main__':
    unittest.main()
