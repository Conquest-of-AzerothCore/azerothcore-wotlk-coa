from types import SimpleNamespace
import unittest

from behaviours import behaviour_scenario
import metric_delta_options.after_trigger_casts as option
from profile import DBC_DIR, load_class_file, load_fixture_class_file
import run

BEAM = 501117
SPLASH = 802710


def channel_entry(**changes) -> dict:
    return {'spell': BEAM, 'name': 'Mojo Beam (Splash Potion during the channel)', 'kind': 'metric_delta',
            'label_suffix': 'splash_in_channel', 'quote': 'you can instantly cast', 'trigger_spell': BEAM,
            'target': 'caster', 'measure_actor': 'caster', 'gate_timing': 'start', 'trigger_only_after': True,
            'learn': [92085, 801664, SPLASH], 'setup_casts': [801664], 'setup_target': 'caster',
            'setup_wait_ms': 1700, 'gate_spell': 92085, 'cast_power': 2000,
            'after_trigger_casts': [{'spell': SPLASH, 'target': 'caster', 'destination_unit': 'caster',
                                     'delay_ms': 1700}],
            'metric': 'spell_cast_count', 'fields': {'spell': SPLASH}, 'before_expected': 0, 'expected': 1,
            'wait_ms': 500, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AfterTriggerCastsTests(unittest.TestCase):
    def test_the_treatment_casts_at_a_unit_position_after_the_trigger(self):
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), channel_entry())
        run.validate(scenario)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == SPLASH]
        self.assertEqual(len(casts), 1)
        cast = steps[casts[0]]
        self.assertEqual((cast['target'], cast['destination_unit']), ('caster', 'caster'))
        beam = next(index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == BEAM)
        self.assertLess(beam, casts[0])
        between = steps[beam + 1:casts[0]]
        self.assertEqual(between[0], {'action': 'wait', 'label': f'before the cast of {SPLASH}', 'ms': 1700})
        self.assertIn({'action': 'reset_cooldown', 'actor': 'caster', 'spell': SPLASH}, between)
        self.assertIn({'action': 'set_aura', 'actor': 'caster', 'spell': 801702, 'stacks': 1}, between)

    def test_a_unit_target_cast_sends_no_destination(self):
        entry = channel_entry(after_trigger_casts=[{'spell': 801661, 'delay_ms': 1700}])
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), entry)
        cast = next(step for step in scenario['steps'] if step['action'] == 'cast' and step['spell'] == 801661)
        self.assertNotIn('destination_unit', cast)

    def test_without_the_option_nothing_is_cast_after_the_trigger(self):
        entry = {key: value for key, value in channel_entry().items() if key != 'after_trigger_casts'}
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), entry)
        self.assertFalse(any(step['action'] == 'cast' and step['spell'] == SPLASH for step in scenario['steps']))

    def test_refused_inputs(self):
        for raw in ([], [{'spell': SPLASH}], [{'spell': SPLASH, 'delay_ms': -1}],
                    [{'spell': SPLASH, 'delay_ms': 0, 'destination_unit': 'enemy'}],
                    [{'spell': SPLASH, 'delay_ms': 0, 'other': 1}],
                    [{'spell': SPLASH, 'delay_ms': 0, 'target': 'dummy'}],
                    [{'spell': SPLASH, 'delay_ms': 0, 'in_before': 1}],
                    [{'spell': SPLASH, 'delay_ms': 0, 'reset_cooldown': 'no'}]):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), channel_entry(after_trigger_casts=raw))

    def test_a_cast_at_the_ally_needs_an_ally_in_the_scenario(self):
        raw = [{'spell': 801661, 'delay_ms': 1700, 'target': 'ally', 'reset_cooldown': False}]
        scenario, _ = behaviour_scenario(load_fixture_class_file(23),
                                         channel_entry(after_trigger_casts=raw, ally_arm={'allies': 1}))
        run.validate(scenario)
        steps = scenario['steps']
        index = next(index for index, step in enumerate(steps) if step['action'] == 'cast'
                     and step['spell'] == 801661)
        self.assertEqual(steps[index]['target'], 'ally')
        self.assertNotIn({'action': 'reset_cooldown', 'actor': 'caster', 'spell': 801661}, steps[index - 3:index])
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), channel_entry(after_trigger_casts=raw))

    def test_a_cast_at_a_further_ally_needs_that_ally_in_the_ally_arm(self):
        raw = [{'spell': 801661, 'delay_ms': 1700, 'target': 'ally3', 'reset_cooldown': False}]
        scenario, _ = behaviour_scenario(load_fixture_class_file(23),
                                         channel_entry(after_trigger_casts=raw, ally_arm={'allies': 3}))
        run.validate(scenario)
        cast = next(step for step in scenario['steps'] if step['action'] == 'cast' and step['spell'] == 801661)
        self.assertEqual(cast['target'], 'ally3')
        for options in ({'ally_arm': {'allies': 2}}, {'grouped_ally': {}}, {}):
            with self.subTest(options=options), self.assertRaises(ValueError):
                behaviour_scenario(load_fixture_class_file(23), channel_entry(after_trigger_casts=raw, **options))

    def test_a_cast_at_an_owned_creature_names_its_entry_and_no_target(self):
        raw = [{'spell': 801661, 'delay_ms': 1700, 'target_owned_entry': 50037}]
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), channel_entry(after_trigger_casts=raw))
        run.validate(scenario)
        cast = next(step for step in scenario['steps'] if step['action'] == 'cast' and step['spell'] == 801661)
        self.assertEqual(cast['target_owned_entry'], 50037)
        self.assertNotIn('target', cast)
        self.assertIn('801661 at its own creature 50037', scenario['contract'])

    def test_an_owned_creature_target_is_refused_with_another_target_or_a_bad_entry(self):
        for raw in ([{'spell': 801661, 'delay_ms': 0, 'target_owned_entry': 0}],
                    [{'spell': 801661, 'delay_ms': 0, 'target_owned_entry': True}],
                    [{'spell': 801661, 'delay_ms': 0, 'target_owned_entry': '50037'}],
                    [{'spell': 801661, 'delay_ms': 0, 'target_owned_entry': 50037, 'target': 'caster'}],
                    [{'spell': 801661, 'delay_ms': 0, 'target_owned_entry': 50037, 'destination_unit': 'caster'}]):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                option.parse(raw)

    def test_a_cast_in_both_phases_needs_a_cast_control_phase(self):
        entry = channel_entry(after_trigger_casts=[{'spell': 801661, 'delay_ms': 1700, 'in_before': True}])
        with self.assertRaises(ValueError):
            behaviour_scenario(load_fixture_class_file(23), entry)

    def test_a_control_cast_and_a_running_cooldown(self):
        juju = 802087
        entry = {'spell': 705844, 'name': 'Overflowing Juju (the next Bad Juju cooldown)', 'kind': 'metric_delta',
                 'label_suffix': 'next_cut_late', 'quote': 'reduced cooldown', 'trigger_spell': 500015,
                 'target': 'dummy', 'measure_actor': 'caster', 'gate_spell': 705844, 'cast_power': 1400,
                 'after_trigger_casts': [{'spell': juju, 'target': 'dummy', 'delay_ms': 3200, 'in_before': True},
                                         {'spell': juju, 'target': 'dummy', 'delay_ms': 8000, 'in_before': True,
                                          'reset_cooldown': False}],
                 'metric': 'spell_cast_count', 'fields': {'spell': juju}, 'before_expected': 1, 'expected': 3,
                 'wait_ms': 2800}
        scenario, _ = behaviour_scenario(load_fixture_class_file(23), entry)
        run.validate(scenario)
        steps = scenario['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == juju]
        self.assertEqual(len(casts), 4)
        resets = [index for index, step in enumerate(steps)
                  if step['action'] == 'reset_cooldown' and step['spell'] == juju]
        for first, second in (casts[0:2], casts[2:4]):
            self.assertTrue(any(index < first for index in resets))
            self.assertFalse(any(first < index < second for index in resets))
        self.assertIn('its cooldown left running', scenario['contract'])

    def test_after_trigger_casts_works_after_attack_swings_with_post_swing_wait(self):
        templar = load_fixture_class_file(19)
        base = next(entry for entry in templar['behaviours'] if entry.get('spell') == 804912
                    and entry.get('attack_swings'))
        entry = {**base, 'label_suffix': 'post_swing_cast', 'learn': [527023], 'cast_power': 2000,
                 'post_swing_wait_ms': 400,
                 'after_trigger_casts': [{'spell': 527023, 'target': 'caster', 'delay_ms': 100}]}
        scenario, [expectation] = behaviour_scenario(templar, entry)
        run.validate(scenario)
        steps = scenario['steps']
        stops = [index for index, step in enumerate(steps) if step['action'] == 'stop_attack']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == 527023]
        after_read = next(index for index, step in enumerate(steps)
                          if step.get('label') == expectation.model['after_label'])
        self.assertEqual(len(stops), 2)
        self.assertEqual(len(casts), 1)
        self.assertLess(stops[1], casts[0])
        self.assertLess(casts[0], after_read)
        between = steps[stops[1] + 1:casts[0]]
        self.assertTrue(any(step['action'] == 'set_power' and step['value'] == 2000 for step in between))
        waits = [step for step in steps[casts[0] + 1:after_read] if step['action'] == 'wait']
        self.assertIn({'action': 'wait', 'label': 'after swings', 'ms': 400}, waits)
        self.assertIn('after 10 auto-attack swing interval(s) the caster casts 527023', scenario['contract'])


JUJU = 802087


def juju_entry(*items) -> dict:
    return {'spell': 705844, 'name': 'Overflowing Juju (the next Bad Juju cooldown)', 'kind': 'metric_delta',
            'label_suffix': 'next_cut_late', 'quote': 'reduced cooldown', 'trigger_spell': 500015,
            'target': 'dummy', 'measure_actor': 'caster', 'gate_spell': 705844, 'cast_power': 1400,
            'after_trigger_casts': list(items) or [moved_item()],
            'metric': 'spell_cast_count', 'fields': {'spell': JUJU}, 'before_expected': 1, 'expected': 3,
            'wait_ms': 2800}


def moved_item(**changes) -> dict:
    return {'spell': JUJU, 'target': 'dummy', 'delay_ms': 3200, 'in_before': True, 'relocate_dx': 3.5,
            'set_power': {'power': 0, 'value': 1400}, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AfterTriggerCastMoveAndPowerTests(unittest.TestCase):
    def built(self, *items):
        return behaviour_scenario(load_fixture_class_file(23), juju_entry(*items))[0]

    def test_both_phases_move_set_the_power_cast_and_move_back(self):
        plain = self.built(moved_item(relocate_dx=None, set_power=None))
        moved = self.built()
        run.validate(moved)
        steps = moved['steps']
        casts = [index for index, step in enumerate(steps) if step['action'] == 'cast' and step['spell'] == JUJU]
        self.assertEqual(len(casts), 2)
        inserted = []
        for cast in casts:
            wait = max(index for index in range(cast) if steps[index].get('label') == f'before the cast of {JUJU}')
            self.assertEqual(steps[wait + 1], {'action': 'relocate', 'actor': 'caster', 'dx': 3.5})
            self.assertEqual(steps[wait + 2], {'action': 'set_power', 'actor': 'caster', 'power': 0, 'value': 1400})
            self.assertEqual(steps[wait + 3], {'action': 'reset_cooldown', 'actor': 'caster', 'spell': JUJU})
            self.assertEqual(steps[cast + 1], {'action': 'relocate', 'label': 'back to the trigger position',
                                               'actor': 'caster', 'dx': -3.5})
            inserted += [wait + 1, wait + 2, cast + 1]
        self.assertEqual([step for index, step in enumerate(steps) if index not in inserted], plain['steps'])
        self.assertIn(f'{JUJU} at the dummy 3200 ms after the previous step (first a move of the caster +3.5 yd along '
                      f'x, the harness relocate step and its power 0 set to 1400, a precondition fixture)',
                      moved['contract'])
        self.assertIn('the caster is moved -3.5 yd along x, back to where it cast the trigger', moved['contract'])
        self.assertNotIn('(first ', plain['contract'])
        self.assertNotIn('back to where it cast the trigger', plain['contract'])

    def test_two_moves_are_undone_by_one_step_after_the_last_cast(self):
        steps = self.built(moved_item(), moved_item(relocate_dx=-1.5, set_power=None, reset_cooldown=False))['steps']
        backs = [step for step in steps if step.get('label') == 'back to the trigger position']
        self.assertEqual([step['dx'] for step in backs], [-2.0, -2.0])

    def test_the_move_bound_is_the_scenario_validator_bound(self):
        edge = self.built(moved_item(relocate_dx=float(option.MAX_RELOCATE_YD)))
        run.validate(edge)
        beyond = [dict(step) for step in edge['steps']]
        relocate = next(step for step in beyond if step['action'] == 'relocate')
        relocate['dx'] = option.MAX_RELOCATE_YD + 0.5
        with self.assertRaises(ValueError):
            run.validate({**edge, 'steps': beyond})
        with self.assertRaises(ValueError):
            self.built(moved_item(relocate_dx=option.MAX_RELOCATE_YD + 0.5))
        with self.assertRaises(ValueError):
            self.built(moved_item(relocate_dx=12.0), moved_item(relocate_dx=12.0, set_power=None))

    def test_refused_moves_and_powers(self):
        for changes in ({'relocate_dx': 0}, {'relocate_dx': 'x'}, {'relocate_dx': True},
                        {'relocate_dx': float('nan')}, {'set_power': {'power': 0}},
                        {'set_power': {'power': -1, 'value': 1}}, {'set_power': {'power': 0, 'value': True}},
                        {'set_power': [0, 1]}, {'in_before': False}, {'in_before': False, 'relocate_dx': None},
                        {'in_before': False, 'set_power': None}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                self.built(moved_item(**changes))

    def test_a_fixture_is_refused_for_a_claim_it_would_feed(self):
        casts = option.parse([moved_item()])
        spec = SimpleNamespace(spell=705844, target='dummy', measure_actor='caster', fields={}, attack_swings=0,
                               cast_in_before=True, trigger_only_after=False, metric='spell_cast_count',
                               quote='reduced cooldown')
        option.check(spec, casts)
        for changes in ({'quote': 'restores 20 mana'}, {'metric': 'power'}, {'quote': 'while behind your target'},
                        {'quote': 'teleports you 10 yards'}, {'metric': 'distance_2d'}, {'metric': 'moving'}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                option.check(SimpleNamespace(**{**vars(spec), **changes}), casts)
        powered = option.parse([moved_item(relocate_dx=None)])
        option.check(SimpleNamespace(**{**vars(spec), 'quote': 'while behind your target'}), powered)


TINKER = 28
ARCLIGHT_CORE = 704449
DYNAMITE = 572888
MISSILE_SWARM = 807386
SCRAPMAW = 50048


def pet_window_entry(casts: list[dict], **pet_changes) -> dict:
    return {'spell': ARCLIGHT_CORE, 'kind': 'metric_delta', 'name': 'Arclight Core (pet consumes the mark)',
            'label_suffix': 'mark_consumed', 'quote': 'The next damaging ability used on this target by your pet',
            'trigger_spell': DYNAMITE, 'target': 'dummy', 'dummy_distance': 20, 'measure_actor': 'caster',
            'cast_in_before': False, 'after_trigger_casts': casts, 'metric': 'spell_damage_count',
            'fields': {'spell': 524903, 'pet': True}, 'before_expected': 0, 'expected': 1, 'tolerance': 0,
            'wait_ms': 500, 'expire_ms': 500,
            'summoned_pet': {'spell': 500242, 'entry': SCRAPMAW, 'pet_stance': 2, 'pet_attack_ms': 8000,
                             'pet_attack_in_before': False, **pet_changes}}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class AfterTriggerPetCastTests(unittest.TestCase):
    def test_a_pet_cast_in_the_pet_window_follows_the_engage_and_keeps_the_window_length(self):
        casts = [{'spell': MISSILE_SWARM, 'delay_ms': 3000, 'target': 'dummy', 'pet': True, 'in_pet_window': True}]
        scenario, _ = behaviour_scenario(load_class_file(TINKER), pet_window_entry(casts))
        run.validate(scenario)
        steps = scenario['steps']
        engage = next(index for index, step in enumerate(steps) if step['action'] == 'attack' and step.get('pet'))
        self.assertGreater(engage, next(index for index, step in enumerate(steps)
                                        if step['action'] == 'cast' and step['spell'] == DYNAMITE))
        self.assertEqual(steps[engage + 2:engage + 5], [
            {'action': 'wait', 'label': f'before the cast of {MISSILE_SWARM}', 'ms': 3000},
            {'action': 'cast_charm', 'label': f'after the trigger, cast {MISSILE_SWARM}', 'actor': 'caster',
             'spell': MISSILE_SWARM, 'pet': True, 'target': 'dummy'},
            {'action': 'wait', 'label': 'summoned pet attacks target', 'ms': 5000}])
        self.assertFalse(any(step['action'] == 'reset_cooldown' and step.get('spell') == MISSILE_SWARM
                             for step in steps))
        self.assertIn('cast by the pet', scenario['contract'])
        self.assertIn('inside the pet attack window', scenario['contract'])

    def test_a_caster_cast_in_the_pet_window_keeps_its_cooldown_reset(self):
        casts = [{'spell': DYNAMITE, 'delay_ms': 1000, 'target': 'dummy', 'in_pet_window': True}]
        scenario, _ = behaviour_scenario(load_class_file(TINKER), pet_window_entry(casts))
        steps = scenario['steps']
        engage = next(index for index, step in enumerate(steps) if step['action'] == 'attack' and step.get('pet'))
        window = steps[engage + 2:]
        self.assertEqual(window[0], {'action': 'wait', 'label': f'before the cast of {DYNAMITE}', 'ms': 1000})
        self.assertIn({'action': 'reset_cooldown', 'actor': 'caster', 'spell': DYNAMITE}, window[:4])
        self.assertEqual(sum(step['ms'] for step in window[:8] if step['action'] == 'wait'
                             and step.get('label') in (f'before the cast of {DYNAMITE}',
                                                       'summoned pet attacks target')), 8000)

    def test_without_pet_keys_the_steps_and_contract_are_unchanged(self):
        plain = [{'spell': 801661, 'delay_ms': 1700}]
        flagged = [{'spell': 801661, 'delay_ms': 1700, 'pet': False, 'in_pet_window': False}]
        first, _ = behaviour_scenario(load_fixture_class_file(23), channel_entry(after_trigger_casts=plain))
        second, _ = behaviour_scenario(load_fixture_class_file(23), channel_entry(after_trigger_casts=flagged))
        self.assertEqual(first, second)

    def test_refused_pet_casts_and_windows(self):
        cast = {'spell': MISSILE_SWARM, 'delay_ms': 3000, 'target': 'dummy', 'pet': True, 'in_pet_window': True}
        for raw, changes in (([{**cast, 'target': 'caster'}], {}), ([{**cast, 'reset_cooldown': False}], {}),
                             ([{**cast, 'pet': 1}], {}), ([{**cast, 'delay_ms': 8000}], {}),
                             ([{**cast, 'in_before': True}], {}), ([{**cast, 'relocate_dx': 5.0}], {})):
            with self.subTest(raw=raw), self.assertRaises(ValueError):
                behaviour_scenario(load_class_file(TINKER), pet_window_entry(raw, **changes))
        no_pet = {key: value for key, value in pet_window_entry([cast]).items() if key != 'summoned_pet'}
        with self.assertRaises(ValueError):
            behaviour_scenario(load_class_file(TINKER), no_pet)



class AfterTriggerCharmCastTests(unittest.TestCase):
    def test_a_charm_cast_parses_only_with_its_spell_delay_and_phase(self):
        [cast] = option.parse([{'spell': 802176, 'delay_ms': 3500, 'charm': True}])
        self.assertTrue(cast.charm)
        self.assertFalse(cast.reset_cooldown)
        for extra in ({'target': 'dummy'}, {'pet': True}, {'reset_cooldown': True}, {'relocate_dx': 1.0},
                      {'charm': 1}):
            with self.subTest(extra=extra), self.assertRaises(ValueError):
                option.parse([{'spell': 802176, 'delay_ms': 3500, 'charm': True, **extra}])

    def test_a_charm_cast_is_a_cast_charm_step_at_the_charmed_unit(self):
        [cast] = option.parse([{'spell': 802176, 'delay_ms': 3500, 'charm': True}])
        steps = option.after_trigger_steps(SimpleNamespace(), (cast,), True)
        self.assertEqual(steps, [{'action': 'wait', 'label': 'before the cast of 802176', 'ms': 3500},
                                 {'action': 'cast_charm', 'label': option.cast_label(cast), 'actor': 'caster',
                                  'spell': 802176}])
        self.assertEqual(option.after_trigger_steps(SimpleNamespace(), (cast,), False), [])

    @unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
    def test_the_destructo_bot_entry_explodes_through_the_charmed_unit(self):
        entry = next(entry for entry in load_class_file(28)['behaviours']
                     if entry['spell'] == 804673 and entry.get('variant') == 'bot_disorient')
        scenario, _ = behaviour_scenario(load_class_file(28), entry)
        run.validate(scenario)
        charmed = [step for step in scenario['steps'] if step['action'] == 'cast_charm']
        self.assertEqual([(step['spell'], 'target' in step) for step in charmed], [(802176, False)])
        self.assertIn('cast by the unit the caster controls', scenario['contract'])

if __name__ == '__main__':
    unittest.main()
