import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, for_entry, load_class_file
import run

GRAVESITE, ENDBRINGER, UNDERWALK = 572213, 803839, 800797


def gravesite_entry(**changes) -> dict:
    entry = {'spell': GRAVESITE, 'kind': 'metric_delta',
             'quote': "This effect is still active while in another Reaper's Gravesite.",
             'name': 'Gravesite (another Reaper\'s)', 'variant': 'ally_gravesite', 'label_suffix': 'ally_gravesite',
             'trigger_spell': UNDERWALK, 'target': 'caster', 'gate_timing': 'start', 'trigger_only_after': True,
             'measure_actor': 'caster', 'metric': 'aura', 'fields': {'spell': UNDERWALK}, 'before_expected': 0,
             'expected': 1, 'ally_setup_casts': {'spells': [ENDBRINGER], 'learn': [GRAVESITE]}, **changes}
    return {key: value for key, value in entry.items() if value is not None}


def scenario_of(entry: dict) -> dict:
    scenario, _ = behaviour_scenario(for_entry(load_class_file(30), entry['spell'], 'Soul'), entry)
    return scenario


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AllySetupCastsTests(unittest.TestCase):
    def test_the_ally_casts_at_itself_in_the_after_phase_only(self):
        scenario = scenario_of(gravesite_entry())
        run.validate(scenario)
        steps = scenario['steps']
        self.assertEqual([player['id'] for player in scenario['players']], ['caster', 'ally'])
        self.assertEqual(scenario['players'][1]['class'], scenario['players'][0]['class'])
        self.assertIn({'action': 'group', 'actor': 'caster', 'target': 'ally'}, steps)
        self.assertIn({'action': 'learn', 'actor': 'ally', 'spell': ENDBRINGER}, steps)
        self.assertIn({'action': 'learn', 'actor': 'ally', 'spell': GRAVESITE}, steps)
        labels = [step.get('label') for step in steps]
        before = labels.index(f'{GRAVESITE} aura before')
        ally_casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['actor'] == 'ally']
        trigger, = [index for index, step in enumerate(steps)
                    if step['action'] == 'cast' and step['spell'] == UNDERWALK]
        self.assertEqual(len(ally_casts), 1)
        self.assertEqual(steps[ally_casts[0]], {'action': 'cast', 'actor': 'ally', 'spell': ENDBRINGER,
                                                'target': 'ally'})
        self.assertLess(before, ally_casts[0])
        self.assertLess(ally_casts[0], trigger)
        go = labels.index(f'{GRAVESITE} aura after ally_setup_cast 0 {ENDBRINGER} go')
        self.assertEqual(steps[go]['equals'], 1)
        self.assertIn('in the after phase only', scenario['contract'])

    def test_the_ally_casts_at_the_casters_bound_creature(self):
        entry = gravesite_entry(ally_setup_casts={'spells': [ENDBRINGER], 'target': 'owned_phoenix'},
                                bind_owned={'entry': 50258, 'as': 'owned_phoenix', 'summon': 800796})
        scenario = scenario_of(entry)
        run.validate(scenario)
        steps = scenario['steps']
        cast, = [index for index, step in enumerate(steps)
                 if step['action'] == 'cast' and step['actor'] == 'ally']
        self.assertEqual(steps[cast], {'action': 'cast', 'actor': 'ally', 'spell': ENDBRINGER,
                                       'target_owner': 'caster', 'target_owned_entry': 50258})
        bind, = [index for index, step in enumerate(steps) if step['action'] == 'bind_nearby']
        self.assertLess(bind, cast)
        self.assertIn('target_owner', scenario['contract'])

    def test_the_ally_is_given_its_auras_before_its_casts(self):
        scenario = scenario_of(gravesite_entry(ally_setup_casts={'spells': [ENDBRINGER], 'auras': [[807533, 3]]}))
        run.validate(scenario)
        steps = scenario['steps']
        given = steps.index({'action': 'set_aura', 'actor': 'caster', 'spell': 807533, 'stacks': 3, 'target': 'ally'})
        cast, = [index for index, step in enumerate(steps)
                 if step['action'] == 'cast' and step['actor'] == 'ally']
        self.assertLess(given, cast)
        for auras in ([807533], [[807533]], [[807533, 0]], 807533):
            with self.subTest(auras=auras), self.assertRaises(ValueError):
                scenario_of(gravesite_entry(ally_setup_casts={'spells': [ENDBRINGER], 'auras': auras}))

    def test_a_target_without_its_bound_creature_is_refused(self):
        casts = {'spells': [ENDBRINGER], 'target': 'owned_phoenix'}
        for bound in (None, {'entry': 50258, 'as': 'owned_other'}):
            with self.subTest(bound=bound), self.assertRaises(ValueError):
                scenario_of(gravesite_entry(ally_setup_casts=casts, bind_owned=bound))

    def test_without_the_option_there_is_no_ally(self):
        scenario = scenario_of(gravesite_entry(ally_setup_casts=None))
        self.assertEqual([player['id'] for player in scenario['players']], ['caster'])
        self.assertNotIn('ally', [step.get('actor') for step in scenario['steps']])

    def test_malformed_casts_are_refused(self):
        for casts in ({'spells': []}, {'spells': [str(ENDBRINGER)]}, {'spells': [ENDBRINGER], 'settle_ms': -1},
                      {'spells': [ENDBRINGER], 'target': 'dummy'}, {'spells': [ENDBRINGER], 'learn': GRAVESITE},
                      [ENDBRINGER]):
            with self.subTest(casts=casts), self.assertRaises(ValueError):
                scenario_of(gravesite_entry(ally_setup_casts=casts))
