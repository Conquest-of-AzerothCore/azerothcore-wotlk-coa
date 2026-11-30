import unittest

from behaviours import behaviour_scenario
from profile import DBC_DIR, for_entry, load_class_file
import run

GHOST, UNDERWALK, SOULROT = 705426, 800797, 804660
DOT = [SOULROT, 1, 'dummy', 'caster']


def ghost_entry(**changes) -> dict:
    entry = {'spell': GHOST, 'kind': 'metric_delta', 'quote': 'casting it now grants you Ghost',
             'name': 'Ghost (damage dealt keeps the stealth)', 'variant': 'ghost_dealt', 'label_suffix': 'ghost_dealt',
             'trigger_spell': UNDERWALK, 'target': 'caster', 'measure_actor': 'caster', 'metric': 'aura',
             'fields': {'spell': UNDERWALK}, 'before_expected': 0, 'expected': 1, 'wait_ms': 3000,
             'after_trigger_auras': [DOT], **changes}
    return {key: value for key, value in entry.items() if value is not None}


def scenario_of(entry: dict) -> dict:
    scenario, _ = behaviour_scenario(for_entry(load_class_file(30), entry['spell'], 'Soul'), entry)
    return scenario


AURA_STEP = {'action': 'set_aura', 'actor': 'caster', 'spell': SOULROT, 'stacks': 1, 'target': 'dummy',
             'caster': 'caster'}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AfterTriggerAurasTests(unittest.TestCase):
    def test_the_aura_follows_every_trigger_cast_with_no_cast_step(self):
        scenario = scenario_of(ghost_entry())
        run.validate(scenario)
        steps = scenario['steps']
        triggers = [index for index, step in enumerate(steps)
                    if step['action'] == 'cast' and step['spell'] == UNDERWALK]
        self.assertEqual(len(triggers), 2)
        for trigger in triggers:
            self.assertEqual(steps[trigger + 1], AURA_STEP)
        self.assertEqual(sum(step == AURA_STEP for step in steps), 2)
        self.assertEqual([creature['id'] for creature in scenario['creatures']], ['dummy'])
        self.assertIn(f'aura {SOULROT} on the dummy by the caster to 1 stacks', scenario['contract'])

    def test_without_the_option_the_steps_match_and_no_dummy_is_added(self):
        plain = scenario_of(ghost_entry(after_trigger_auras=None))
        fixed = scenario_of(ghost_entry())
        self.assertNotIn('creatures', plain)
        self.assertEqual([step for step in fixed['steps'] if step != AURA_STEP], plain['steps'])

    def test_malformed_auras_are_refused(self):
        for auras in ([], [[SOULROT, 1, 'dummy']], [[SOULROT, 1, 'striker', 'caster']], [[SOULROT, -1, 'dummy',
                      'caster']], [DOT, DOT], DOT):
            with self.subTest(auras=auras), self.assertRaises(ValueError):
                scenario_of(ghost_entry(after_trigger_auras=auras))
