import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, for_entry, load_class_file
import run

UNDERWALK, DEATHSTALKER, MURDER = 800797, 804054, 504622


def deathstalker_break_entry(**changes) -> dict:
    return {'spell': DEATHSTALKER, 'kind': 'metric_delta', 'quote': 'Dealing damage will break the effect.',
            'weapon_set': 'Soul', 'setup_casts': [UNDERWALK, DEATHSTALKER], 'setup_cast_targets': ['caster', 'dummy'],
            'setup_wait_ms': 1600, 'setup_in_before': True, 'cast_in_before': False,
            'phase_auras': [[823764, 1, 'caster', 'caster']], 'measure_actor': 'caster', 'metric': 'aura',
            'fields': {'spell': 807775}, 'before_expected': 1, 'wait_ms': 500, 'expire_ms': 500,
            'void_on_cast_failure': True, 'name': 'Deathstalker (damage dealt breaks the speed)',
            'variant': 'damage_breaks', 'label_suffix': 'damage_breaks', 'trigger_spell': MURDER, 'target': 'dummy',
            'expected': 0, 'setup_only_before': True, **changes}


def scenario_of(entry: dict) -> dict:
    scenario, _ = behaviour_scenario(for_entry(load_class_file(30), entry['spell'], 'Soul'), entry)
    return scenario


def cast_spells(scenario: dict) -> list[int]:
    return [step['spell'] for step in scenario['steps'] if step['action'] == 'cast']


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class SetupOnlyBeforeTests(unittest.TestCase):
    def test_the_setup_casts_run_in_the_before_phase_only(self):
        scenario = scenario_of(deathstalker_break_entry())
        run.validate(scenario)
        self.assertEqual(cast_spells(scenario), [UNDERWALK, DEATHSTALKER, MURDER])
        labels = [step.get('label') for step in scenario['steps']]
        before = labels.index(f'{DEATHSTALKER} aura before')
        casts = [index for index, step in enumerate(scenario['steps']) if step['action'] == 'cast']
        self.assertLess(casts[1], before)
        self.assertLess(before, casts[2])
        self.assertIn('made in the before phase only', scenario['contract'])

    def test_without_the_option_the_after_phase_repeats_the_setup_casts(self):
        scenario = scenario_of(deathstalker_break_entry(setup_only_before=None))
        self.assertEqual(cast_spells(scenario), [UNDERWALK, DEATHSTALKER, UNDERWALK, DEATHSTALKER, MURDER])
        self.assertNotIn('made in the before phase only', scenario['contract'])

    def test_the_option_needs_setup_in_before_and_no_after_phase_setup_read(self):
        for change in ({'setup_only_before': 1}, {'setup_in_before': False, 'cast_in_before': True},
                       {'after_setup_reads': [{'spell': UNDERWALK, 'expected': 1}]}):
            with self.subTest(change=change), self.assertRaises(ValueError):
                scenario_of(deathstalker_break_entry(**change))
