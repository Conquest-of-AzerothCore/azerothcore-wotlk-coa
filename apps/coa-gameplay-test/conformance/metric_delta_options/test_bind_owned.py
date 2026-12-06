from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from behaviours import behaviour_scenario
from metric_delta_options import bind_owned
from profile import DBC_DIR, load_class_file
import run

TINKER = 28
UPGRADE = 800349
TURRET_SUMMON = 500239
TURRET = 50046
JUNKER = 705786
SCRAPMAW = 50048


def turret_entry(**changes) -> dict:
    return {'spell': UPGRADE, 'kind': 'metric_delta', 'name': 'Upgrade! (Molten Grenade Turret for 60 sec)',
            'label_suffix': 'grenade_lasts', 'quote': 'Upgrade nearby Sentry Turrets to a Molten Grenade Turret',
            'trigger_spell': UPGRADE, 'target': 'caster', 'gate_timing': 'start', 'trigger_only_after': True,
            'measure_actor': 'owned_turret', 'metric': 'aura', 'fields': {'spell': 706692}, 'before_expected': 0,
            'expected': 1, 'tolerance': 0, 'wait_ms': 55000, 'expiry_wait_ms': 11000, 'after_expiry_expected': 0,
            'expire_ms': 500,
            bind_owned.NAME: {'entry': TURRET, 'as': 'owned_turret', 'summon': TURRET_SUMMON, 'summon_wait_ms': 2500},
            **changes}


def junker_entry(**changes) -> dict:
    return {'spell': JUNKER, 'kind': 'metric_delta', 'name': 'Junker (stacks on the pet)', 'label_suffix': 'junker_one',
            'quote': 'stacking $705787u times.', 'trigger_spell': 500549, 'gate_spell': JUNKER, 'target': 'dummy',
            'dummy_distance': 20, 'cast_power': 1740, 'measure_actor': 'owned_scrapmaw', 'cast_in_before': False,
            'metric': 'aura_stacks', 'fields': {'spell': 705787}, 'before_expected': 0, 'expected': 1,
            'tolerance': 0, 'wait_ms': 3000, 'expire_ms': 500,
            'summoned_pet': {'spell': 500242, 'entry': SCRAPMAW, 'pet_stance': 2, 'pet_attack_ms': 100,
                             'pet_attack_in_before': False, 'summon_wait_ms': 20000},
            bind_owned.NAME: {'entry': SCRAPMAW, 'as': 'owned_scrapmaw'}, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class BindOwnedTests(unittest.TestCase):
    def test_the_summon_and_the_bind_come_right_before_the_first_read_of_the_bound_unit(self):
        scenario, [expectation] = behaviour_scenario(load_class_file(TINKER), turret_entry())
        run.validate(scenario)
        steps = scenario['steps']
        reads = [index for index, step in enumerate(steps) if step.get('actor') == 'owned_turret']
        self.assertEqual(len(reads), 3)
        self.assertEqual(steps[reads[0] - 5:reads[0]], [
            {'action': 'learn', 'actor': 'caster', 'spell': TURRET_SUMMON},
            {'action': 'reset_cooldown', 'actor': 'caster', 'spell': TURRET_SUMMON},
            {'action': 'cast', 'actor': 'caster', 'spell': TURRET_SUMMON, 'target': 'caster'},
            {'action': 'wait', 'label': f'let {TURRET_SUMMON} summon {TURRET}', 'ms': 2500},
            {'action': 'bind_nearby', 'actor': 'caster', 'as': 'owned_turret', 'entry': TURRET}])
        self.assertEqual(sum(step['action'] == 'bind_nearby' for step in steps), 1)
        self.assertEqual(expectation.model['metric'], 'aura')
        self.assertIn('named owned_turret', scenario['contract'])
        self.assertIn(f'casts {TURRET_SUMMON} once', scenario['contract'])

    def test_a_summoned_pet_is_bound_after_its_summon_without_a_second_summon(self):
        scenario, _ = behaviour_scenario(load_class_file(TINKER), junker_entry())
        run.validate(scenario)
        steps = scenario['steps']
        bind = next(index for index, step in enumerate(steps) if step['action'] == 'bind_nearby')
        ready = next(index for index, step in enumerate(steps) if step.get('metric') == 'pet_entry'
                     and step['action'] == 'assert')
        self.assertLess(ready, bind)
        self.assertEqual(steps[bind + 1]['actor'], 'owned_scrapmaw')
        self.assertNotIn('casts', scenario['contract'].split('named owned_scrapmaw')[1])

    def test_a_radius_other_than_the_default_is_sent(self):
        entry = junker_entry(**{bind_owned.NAME: {'entry': SCRAPMAW, 'as': 'owned_scrapmaw', 'radius': 30}})
        scenario, _ = behaviour_scenario(load_class_file(TINKER), entry)
        bind = next(step for step in scenario['steps'] if step['action'] == 'bind_nearby')
        self.assertEqual(bind['radius'], 30.0)

    def test_refused_inputs(self):
        for raw in ({'entry': SCRAPMAW}, {'entry': 0, 'as': 'owned_x'}, {'entry': SCRAPMAW, 'as': 'pet'},
                    {'entry': SCRAPMAW, 'as': 'owned_x', 'radius': 0}, {'entry': SCRAPMAW, 'as': 'owned_x', 'other': 1},
                    {'entry': SCRAPMAW, 'as': 'owned_x', 'summon_wait_ms': 500},
                    {'entry': SCRAPMAW, 'as': 'owned_x', 'summon': TURRET_SUMMON, 'summon_wait_ms': 0}):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                bind_owned.parse(raw)

    def test_a_phase_aura_on_the_bound_creature_is_set_on_it_and_binds_it_before_the_before_reading(self):
        entry = turret_entry(measure_actor='caster', metric='owned_creature_crit_chance',
                             fields={'entry': TURRET, 'target': 'dummy'}, expiry_wait_ms=None,
                             after_expiry_expected=None, wait_ms=500,
                             after_auras=[[573269, 5, 'owned_turret', 'caster']])
        scenario, _ = behaviour_scenario(load_class_file(TINKER), entry)
        run.validate(scenario)
        steps = scenario['steps']
        bind = next(index for index, step in enumerate(steps) if step['action'] == 'bind_nearby')
        before = next(index for index, step in enumerate(steps)
                      if step.get('label') == f'{UPGRADE} owned_creature_crit_chance before')
        aura = next(index for index, step in enumerate(steps) if step.get('spell') == 573269)
        self.assertLess(bind, before)
        self.assertLess(before, aura)
        self.assertEqual(steps[aura], {'action': 'set_aura', 'actor': 'caster', 'spell': 573269, 'stacks': 5,
                                       'target': 'owned_turret', 'caster': 'caster'})
        self.assertIn('phase auras listed on owned_turret', scenario['contract'])

    def test_a_phase_aura_cast_by_the_bound_creature_itself_names_no_caster(self):
        entry = junker_entry(phase_auras=[[705787, 0, 'owned_scrapmaw', 'owned_scrapmaw']])
        scenario, _ = behaviour_scenario(load_class_file(TINKER), entry)
        cleared = [step for step in scenario['steps'] if step.get('spell') == 705787 and step['action'] == 'set_aura']
        self.assertEqual(cleared[0], {'action': 'set_aura', 'actor': 'caster', 'spell': 705787, 'stacks': 0,
                                      'target': 'owned_scrapmaw'})
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(TINKER),
                               junker_entry(phase_auras=[[705787, 0, 'caster', 'owned_scrapmaw']]))

    def test_a_phase_aura_on_an_owned_creature_needs_that_bound_creature(self):
        aura = [[573269, 5, 'owned_turret', 'caster']]
        for entry in (junker_entry(after_auras=aura), turret_entry(after_auras=[[573269, 5, 'owned_other', 'caster']])):
            with self.subTest(entry=entry.get('after_auras')), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(TINKER), entry)

    def test_the_bound_unit_must_be_read(self):
        entry = junker_entry(**{bind_owned.NAME: {'entry': SCRAPMAW, 'as': 'owned_other'}})
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(TINKER), entry)


if __name__ == '__main__':
    unittest.main()
