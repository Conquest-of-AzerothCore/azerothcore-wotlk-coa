import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, load_class_file, load_fixture_class_file
import run


class CorpseFixtureTests(unittest.TestCase):
    def entry(self, spell: int, suffix: str) -> dict:
        return next(entry for entry in load_fixture_class_file(23)['behaviours']
                    if entry['spell'] == spell and entry.get('label_suffix') == suffix)

    @unittest.skipUnless(DBC_DIR.is_dir(), f'client DBC set not found at {DBC_DIR}')
    def test_a_corpse_is_killed_by_a_real_cast_in_the_treatment_phase_only(self):
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), self.entry(533239, 'mechanical_corpse'))
        run.validate(scenario)
        corpse = next(creature for creature in scenario['creatures'] if creature['id'] == 'corpse')
        self.assertEqual((corpse['entry'], corpse['health'], corpse['distance']), (480, 100, 5.0))
        kills = [step for step in scenario['steps'] if step['action'] == 'cast' and step.get('target') == 'corpse']
        self.assertEqual([step['spell'] for step in kills], [92559])
        explosions = [index for index, step in enumerate(scenario['steps'])
                      if step['action'] == 'cast' and step['spell'] == 533239]
        kill = scenario['steps'].index(kills[0])
        self.assertTrue(explosions[0] < kill < explosions[1])

    def test_a_corpse_needs_its_killing_cast_and_the_treatment_phase(self):
        entry = self.entry(533239, 'corpse_explodes')
        for change in ({'setup_only_after': False}, {'setup_target': 'dummy'}, {'corpse': {'entry': 6}}):
            with self.subTest(change=change), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), {**entry, **change})


def soul_capture_once_entry(**changes) -> dict:
    return {'kind': 'metric_delta', 'spell': 561289, 'trigger_spell': 561289, 'target': 'caster',
            'setup_casts': [92559, 561289], 'setup_cast_targets': ['corpse', 'caster'], 'setup_only_after': True,
            'setup_wait_ms': 1500, 'trigger_reset_after_setup': True,
            'corpse': {'entry': 6, 'health': 100, 'distance': 5}, 'wait_ms': 1000, 'expire_ms': 500,
            'name': 'Soul Capture (once per corpse)', 'variant': 'once_per_corpse', 'label_suffix': 'once_per_corpse',
            'quote': 'Can only be used once per corpse.', 'metric': 'aura_stacks', 'fields': {'spell': 500363},
            'before_expected': 0, 'expected': 1, 'tolerance': 0, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class CorpseKilledByANamedSetupCastTests(unittest.TestCase):
    def test_the_corpse_named_in_setup_cast_targets_is_killed_then_captured_twice_in_the_treatment_only(self):
        scenario, _ = behaviour_scenario(load_class_file(30), soul_capture_once_entry())
        steps = run.validate(scenario)['steps']
        corpse = next(creature for creature in scenario['creatures'] if creature['id'] == 'corpse')
        self.assertEqual((corpse['entry'], corpse['health'], corpse['distance']), (6, 100, 5.0))
        casts = [(index, step['spell'], step['target']) for index, step in enumerate(steps) if step['action'] == 'cast']
        self.assertEqual([(spell, target) for _, spell, target in casts],
                         [(561289, 'caster'), (92559, 'corpse'), (561289, 'caster'), (561289, 'caster')])
        before = next(index for index, step in enumerate(steps) if step.get('label') == '561289 aura_stacks before')
        self.assertLess(casts[0][0], before)
        self.assertLess(before, casts[1][0])
        resets = [index for index, step in enumerate(steps)
                  if step['action'] == 'reset_cooldown' and step['spell'] == 561289]
        self.assertTrue(any(casts[2][0] < index < casts[3][0] for index in resets))
        self.assertIn('92559 at the corpse, 561289 at the caster', scenario['contract'])

    def test_a_corpse_named_in_setup_cast_targets_needs_its_fixture_and_the_treatment_phase(self):
        for change in ({'corpse': None}, {'setup_only_after': False},
                       {'setup_cast_targets': ['caster', 'caster']}):
            with self.subTest(change=change), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(30), soul_capture_once_entry(**change))
