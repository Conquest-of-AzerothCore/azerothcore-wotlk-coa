import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, load_class_file
import run

FIXTURE = {'index': 0, 'entry': 50600, 'auras': [[43689, 1]]}
SET_STEP = {'action': 'set_aura', 'actor': 'caster', 'spell': 43689, 'stacks': 1, 'owned_entry': 50600}


def cap_entry(**changes) -> dict:
    return {'spell': 557325, 'name': 'Outmaneuver (the mark stops at 20 stacks)', 'kind': 'metric_delta',
            'label_suffix': 'stack_cap',
            'quote': 'Dealing melee damage to them adds a stack to this effect, up to $u stacks.',
            'trigger_spell': 501732, 'target': 'dummy', 'dummy_distance': 10, 'measure_actor': 'dummy',
            'cast_in_before': False, 'setup_in_before': True, 'setup_casts': [557325, 501732], 'setup_wait_ms': 1100,
            'cast_power': 100, 'metric': 'aura_stacks', 'fields': {'spell': 557325, 'caster': 'caster'},
            'before_expected': 20, 'expected': 20, 'wait_ms': 500, 'expire_ms': 9000,
            'after_setup_owned_auras': FIXTURE, **changes}


def mine_entry(class_file: dict) -> dict:
    return next(entry for entry in class_file['behaviours']
                if entry['spell'] == 803074 and entry.get('label_suffix') == 'mine_targets')


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AfterSetupOwnedAurasTests(unittest.TestCase):
    def built(self, entry, class_id=21):
        scenario, [expectation] = behaviour_scenario(load_class_file(class_id), entry)
        run.validate(scenario)
        return scenario, expectation

    def test_each_phase_sets_the_aura_on_the_owned_creature_right_after_the_named_setup_cast(self):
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
        self.assertIn('aura 43689 to 1 stacks on the caster\'s own creature 50600', scenario['contract'])
        self.assertEqual(expectation.model['after_setup_owned_auras'],
                         {'index': 0, 'entry': 50600, 'auras': [[43689, 1]]})

    def test_a_later_index_follows_its_own_setup_cast(self):
        scenario, _ = self.built(cap_entry(after_setup_owned_auras={**FIXTURE, 'index': 1}))
        steps = scenario['steps']
        sets = [index for index, step in enumerate(steps) if step == SET_STEP]
        self.assertEqual([steps[index - 2]['spell'] for index in sets], [501732, 501732])

    def test_without_the_option_the_scenario_is_unchanged(self):
        plain = {key: value for key, value in cap_entry().items() if key != 'after_setup_owned_auras'}
        scenario, expectation = self.built(plain)
        self.assertNotIn('after_setup_owned_auras', expectation.model)
        self.assertNotIn(SET_STEP, scenario['steps'])
        self.assertNotIn('own creature', scenario['contract'])

    def test_the_mine_hit_fixture_is_set_once_in_the_after_phase_only(self):
        class_file = load_class_file(28)
        scenario, _ = self.built(mine_entry(class_file), 28)
        steps = scenario['steps']
        sets = [index for index, step in enumerate(steps) if step == SET_STEP]
        mines = [index for index, step in enumerate(steps) if step.get('action') == 'cast' and step['spell'] == 706647]
        detonations = [index for index, step in enumerate(steps)
                       if step.get('action') == 'cast' and step['spell'] == 801798]
        self.assertEqual((len(sets), len(mines), len(detonations)), (1, 1, 2))
        self.assertEqual(steps[mines[0] + 1], {'action': 'wait', 'ms': 2500})
        self.assertEqual(sets, [mines[0] + 2])
        self.assertTrue(detonations[0] < mines[0] < sets[0] < detonations[1])

    def test_the_mine_fixture_only_adds_its_step_and_contract(self):
        class_file = load_class_file(28)
        entry = mine_entry(class_file)
        plain = {key: value for key, value in entry.items() if key != 'after_setup_owned_auras'}
        with_fixture, _ = self.built(entry, 28)
        without, _ = self.built(plain, 28)
        self.assertEqual([step for step in with_fixture['steps'] if step != SET_STEP], without['steps'])

    def test_refused_inputs(self):
        auras = FIXTURE['auras']
        for raw in (True, [], {'index': 0, 'entry': 50600}, {'entry': 50600, 'auras': auras},
                    {'index': 0, 'auras': auras}, {**FIXTURE, 'extra': 1}, {**FIXTURE, 'index': -1},
                    {**FIXTURE, 'index': True}, {**FIXTURE, 'index': 2}, {**FIXTURE, 'entry': 0},
                    {**FIXTURE, 'entry': True}, {**FIXTURE, 'auras': []}, {**FIXTURE, 'auras': [[43689, 0]]},
                    {**FIXTURE, 'auras': [[43689, 256]]}, {**FIXTURE, 'auras': [[0, 1]]},
                    {**FIXTURE, 'auras': [[43689]]}, {**FIXTURE, 'auras': [[43689, 1, 'caster']]},
                    {**FIXTURE, 'auras': [[43689, 1], [43689, 2]]}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(21), cap_entry(after_setup_owned_auras=raw))
        no_setup = {key: value for key, value in cap_entry().items()
                    if key not in ('setup_casts', 'setup_in_before', 'setup_wait_ms')}
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(21), no_setup)
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(21), cap_entry(setup_only_before=True))


if __name__ == '__main__':
    unittest.main()
