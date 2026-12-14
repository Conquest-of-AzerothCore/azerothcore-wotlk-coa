import unittest

from behaviours import behaviour_scenario
from coverage import metric_evidence, state_promises
from profile import DBC_DIR, load_fixture_class_file
import run


def cauldron_entry(**changes) -> dict:
    return {'spell': 807908, 'name': 'Mojo Cauldron (charges)', 'kind': 'metric_delta', 'label_suffix': 'charges',
            'quote': 'The cauldron lasts for $d or 25 charges.', 'expected': 1, 'before_expected': 0,
            'trigger_spell': 807908, 'target': 'caster', 'measure_actor': 'caster',
            'metric': 'owned_gameobject_count', 'fields': {'entry': 129364}, 'gate_timing': 'start',
            'trigger_only_after': True, 'cast_power': 1400, 'wait_ms': 1000, 'expire_ms': 500,
            'use_gameobject_after': {'entry': 129364, 'uses': 3, 'gap_ms': 300, 'destroy_item': 576135,
                                     'lead_ms': 2000},
            **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class UseGameObjectAfterTests(unittest.TestCase):
    def test_the_treatment_phase_uses_the_object_and_destroys_each_item(self):
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), cauldron_entry())
        run.validate(scenario)
        actions = [step['action'] for step in scenario['steps']]
        self.assertEqual(actions.count('use_gameobject'), 3)
        self.assertEqual(actions.count('destroy_item'), 3)
        cast = next(index for index, step in enumerate(scenario['steps'])
                    if step['action'] == 'cast' and step['spell'] == 807908)
        self.assertLess(cast, actions.index('use_gameobject'))
        self.assertEqual(scenario['steps'][actions.index('use_gameobject') - 1]['ms'], 2000)

    def test_without_destroy_item_nothing_is_destroyed(self):
        entry = cauldron_entry(use_gameobject_after={'entry': 129364, 'uses': 1, 'gap_ms': 300})
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), entry)
        self.assertNotIn('destroy_item', [step['action'] for step in scenario['steps']])

    def test_an_ally_uses_the_object_of_the_caster(self):
        entry = cauldron_entry(grouped_ally={'dy': -1, 'grouped': True},
                               use_gameobject_after={'entry': 129364, 'uses': 1, 'gap_ms': 300,
                                                     'destroy_item': 576135, 'user': 'ally'})
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), entry)
        run.validate(scenario)
        used = [step for step in scenario['steps'] if step['action'] in ('use_gameobject', 'destroy_item')]
        self.assertEqual([(step['action'], step['actor'], step.get('owner')) for step in used],
                         [('use_gameobject', 'ally', 'caster'), ('destroy_item', 'ally', None)])

    def test_the_user_then_uses_an_item_the_object_gave_it(self):
        for user in ('caster', 'ally'):
            ally = {'grouped_ally': {'dy': -1, 'grouped': True}} if user == 'ally' else {}
            entry = cauldron_entry(use_gameobject_after={'entry': 129364, 'uses': 1, 'gap_ms': 300, 'user': user,
                                                         'use_item': {'item': 2000405, 'spell': 808081}}, **ally)
            scenario, _ = behaviour_scenario(load_fixture_class_file(23), entry)
            run.validate(scenario)
            steps = scenario['steps']
            drink = next(index for index, step in enumerate(steps) if step['action'] == 'use_item')
            self.assertEqual((steps[drink]['actor'], steps[drink]['item'], steps[drink]['spell']),
                             (user, 2000405, 808081))
            self.assertEqual(steps[drink - 1]['ms'], 300)
            self.assertEqual(steps[drink - 2]['action'], 'use_gameobject')
            self.assertIn('then uses item 2000405', scenario['contract'])

    def test_use_item_needs_its_pair_and_cannot_be_the_destroyed_item(self):
        for raw in ({'item': 2000405}, {'item': 0, 'spell': 808081}, {'item': 2000405, 'spell': 808081, 'x': 1},
                    {'item': 2000405, 'spell': True}, 2000405):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), cauldron_entry(use_gameobject_after={
                    'entry': 129364, 'uses': 1, 'gap_ms': 300, 'use_item': raw}))
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), cauldron_entry(use_gameobject_after={
                'entry': 129364, 'uses': 1, 'gap_ms': 300, 'destroy_item': 2000405,
                'use_item': {'item': 2000405, 'spell': 808081}}))

    def test_an_ally_user_needs_the_ally(self):
        entry = cauldron_entry(use_gameobject_after={'entry': 129364, 'uses': 1, 'gap_ms': 300, 'user': 'ally'})
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), entry)
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), cauldron_entry(
                use_gameobject_after={'entry': 129364, 'uses': 1, 'gap_ms': 300, 'user': 'dummy'}))

    def test_an_ally_player_of_another_class_uses_the_object_of_the_caster(self):
        entry = cauldron_entry(target='ally', measure_actor='ally', ally_player={'class': 8, 'power': 0},
                               use_gameobject_after={'entry': 129364, 'uses': 1, 'gap_ms': 300, 'user': 'ally'})
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), entry)
        run.validate(scenario)
        self.assertEqual([player.get('class') for player in scenario['players'] if player['id'] == 'ally'], [8])
        used = [step for step in scenario['steps'] if step['action'] == 'use_gameobject']
        self.assertEqual([(step['actor'], step.get('owner')) for step in used], [('ally', 'caster')])
        cast = next(index for index, step in enumerate(scenario['steps'])
                    if step['action'] == 'cast' and step['spell'] == 807908)
        self.assertLess(cast, scenario['steps'].index(used[0]))

    def test_nearest_is_passed_to_each_use_only_when_set(self):
        for nearest, expected in ((True, [True, True]), (False, [None, None]), (None, [None, None])):
            raw = {'entry': 129364, 'uses': 2, 'gap_ms': 300}
            if nearest is not None:
                raw['nearest'] = nearest
            scenario, _ = behaviour_scenario(load_fixture_class_file(23), cauldron_entry(use_gameobject_after=raw))
            run.validate(scenario)
            used = [step for step in scenario['steps'] if step['action'] == 'use_gameobject']
            with self.subTest(nearest=nearest):
                self.assertEqual([step.get('nearest') for step in used], expected)
                self.assertEqual('use_gameobject nearest' in scenario['contract'], nearest is True)

    def test_first_runs_the_uses_ahead_of_the_after_trigger_casts(self):
        for first in (True, False):
            entry = cauldron_entry(after_trigger_casts=[{'spell': 60235, 'delay_ms': 100}],
                                   use_gameobject_after={'entry': 129364, 'uses': 1, 'gap_ms': 300, 'first': first})
            scenario, _ = behaviour_scenario(load_fixture_class_file(23), entry)
            run.validate(scenario)
            actions = [(step['action'], step.get('spell')) for step in scenario['steps']]
            use = actions.index(('use_gameobject', None))
            cast = len(actions) - 1 - actions[::-1].index(('cast', 60235))
            with self.subTest(first=first):
                self.assertEqual(use < cast, first)

    def test_an_ally_arm_ally_uses_the_object_of_the_caster(self):
        entry = cauldron_entry(ally_arm={'allies': 1},
                               use_gameobject_after={'entry': 129364, 'uses': 1, 'gap_ms': 300, 'user': 'ally',
                                                     'nearest': True})
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), entry)
        run.validate(scenario)
        used = [step for step in scenario['steps'] if step['action'] == 'use_gameobject']
        self.assertEqual([(step['actor'], step.get('owner'), step.get('nearest')) for step in used],
                         [('ally', 'caster', True)])
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), cauldron_entry(
                ally_arm={'allies': 0, 'arms': [{'actors': ['caster'], 'metric': 'aura', 'fields': {'spell': 1},
                                                 'before_expected': 0, 'expected': 0, 'tolerance': 0,
                                                 'source': 'test'}]},
                use_gameobject_after={'entry': 129364, 'uses': 1, 'gap_ms': 300, 'user': 'ally'}))

    def test_nearest_and_first_are_booleans(self):
        for key in ('nearest', 'first'):
            for value in (1, 'yes', None):
                with self.subTest(key=key, value=value), self.assertRaises(ValueError):
                    behaviour_scenario(load_fixture_class_file(23), cauldron_entry(use_gameobject_after={
                        'entry': 129364, 'uses': 1, 'gap_ms': 300, key: value}))

    def test_the_gameobject_reads_have_evidence_rows(self):
        self.assertEqual(metric_evidence()['owned_gameobject_count'], 'event')
        self.assertEqual(metric_evidence()['gameobject_remaining_ms'], 'state')
        self.assertIn('lasts', state_promises()['gameobject_remaining_ms'])

    def test_refused_inputs(self):
        for changes in ({'use_gameobject_after': {'entry': 129364, 'uses': 0, 'gap_ms': 300}},
                        {'use_gameobject_after': {'entry': 129364, 'uses': 1}},
                        {'trigger_only_after': False, 'gate_timing': 'between'}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), cauldron_entry(**changes))


if __name__ == '__main__':
    unittest.main()
