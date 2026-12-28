import copy
from datetime import datetime, timedelta, timezone
import io
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile
import threading
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import run


class CopyServer:
    def __init__(self, tables, obstacles=(0, 0, 0, 0, 0), fail=None, barrier=None):
        self.tables = tables
        self.obstacles = obstacles
        self.fail = fail
        self.barrier = barrier
        self.queries = []
        self.scripts = []
        self.threads = set()
        self.active = self.peak = 0
        self.lock = threading.Lock()

    def sql(self, role, statement, timeout=60):
        if not statement.startswith(run.COPY_SESSION):
            self.queries.append(statement)
            if 'information_schema.VIEWS' in statement:
                return '\t'.join(map(str, self.obstacles))
            if 'information_schema.TABLES' in statement:
                return '\n'.join(f'{name}\tBASE TABLE\t{size}' for name, size in self.tables.items())
            if 'information_schema.COLUMNS' in statement:
                return '\n'.join(f'{name}\t{column}' for name in self.tables for column in ('id', 'value'))
            names = re.findall(r'SHOW CREATE TABLE `[^`]+`\.`([^`]+)`;', statement)
            return '\n'.join(f'{name}\tCREATE TABLE `{name}` (\\n  `id` int NOT NULL\\n) ENGINE=InnoDB'
                             for name in names)
        table = re.search(r'(?:CREATE TABLE|INSERT INTO `[^`]+`\.) ?`([^`]+)`', statement)[1]
        with self.lock:
            self.scripts.append((table, statement))
            self.threads.add(threading.get_ident())
            self.active += 1
            self.peak = max(self.peak, self.active)
        try:
            if self.barrier and len(self.scripts) <= self.barrier.parties:
                self.barrier.wait()
            if table == self.fail:
                raise ValueError(f'MySQL operation failed for {role}: ERROR 1062 (23000): Duplicate entry')
        finally:
            with self.lock:
                self.active -= 1
        return ''


class RunnerTests(unittest.TestCase):
    def with_players(self, schema, count):
        scenario = copy.deepcopy(self.scenario)
        scenario['schema'] = schema
        template = scenario['players'][0]
        scenario['players'] += [{**template, 'id': f'raider{index}'} for index in range(count - 1)]
        return scenario

    def test_schema_2_accepts_twenty_five_players(self):
        scenario = self.with_players(2, 25)
        self.assertIs(run.validate(scenario), scenario)

    def test_schema_2_rejects_twenty_six_players(self):
        with self.assertRaisesRegex(ValueError, r'1\.\.25 players'):
            run.validate(self.with_players(2, 26))

    def test_schema_1_still_rejects_nine_players(self):
        with self.assertRaisesRegex(ValueError, r'1\.\.8 players'):
            run.validate(self.with_players(1, 9))

    def test_schema_2_timeout_limit(self):
        scenario = self.with_players(2, 1)
        scenario['timeout_ms'] = 1200000
        self.assertIs(run.validate(scenario), scenario)
        scenario['timeout_ms'] = 1200001
        with self.assertRaisesRegex(ValueError, 'too large'):
            run.validate(scenario)
        legacy = self.with_players(1, 1)
        legacy['timeout_ms'] = 600001
        with self.assertRaisesRegex(ValueError, 'too large'):
            run.validate(legacy)

    def test_simulated_clock_allows_two_hours_of_game_time_and_the_real_clock_keeps_its_cap(self):
        for schema, real_cap in ((1, 600000), (2, 1200000)):
            scenario = self.with_players(schema, 1)
            scenario['timeout_ms'] = 7200000
            self.assertIs(run.validate(scenario, 'simulated'), scenario)
            for clock in ((), ('real',)):
                with self.assertRaisesRegex(ValueError, 'too large'):
                    run.validate(scenario, *clock)
            scenario['timeout_ms'] = real_cap
            self.assertIs(run.validate(scenario, 'real'), scenario)
            scenario['timeout_ms'] = 7200001
            with self.assertRaisesRegex(ValueError, 'too large'):
                run.validate(scenario, 'simulated')

    def test_unknown_schema_rejected(self):
        with self.assertRaisesRegex(ValueError, 'Unsupported scenario schema'):
            run.validate(self.with_players(3, 1))

    def test_player_account_sharing_requires_an_earlier_player(self):
        self.scenario['players'].append({'id': 'alt', 'race': 1, 'class': 1, 'account_of': 'caster'})
        self.assertIs(run.validate(self.scenario), self.scenario)
        for owner in ('alt', 'missing', 'target', '', 1, None):
            self.scenario['players'][-1]['account_of'] = owner
            with self.subTest(owner=owner), self.assertRaisesRegex(ValueError, 'earlier player'):
                run.validate(self.scenario)

    def test_trial_account_is_a_boolean_of_the_account_owner(self):
        self.scenario['players'][0]['trial_account'] = True
        self.assertIs(run.validate(self.scenario), self.scenario)
        for value in (1, 'yes', None):
            self.scenario['players'][0]['trial_account'] = value
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, 'trial_account must be boolean'):
                run.validate(self.scenario)
        self.scenario['players'][0]['trial_account'] = True
        self.scenario['players'].append({'id': 'alt', 'race': 1, 'class': 1, 'account_of': 'caster',
                                         'trial_account': False})
        with self.assertRaisesRegex(ValueError, 'account owner'):
            run.validate(self.scenario)

    def test_a_scenario_admits_sixteen_creatures(self):
        creature = self.scenario['creatures'][0]
        for count, valid in ((16, True), (17, False)):
            scenario = copy.deepcopy(self.scenario)
            scenario['creatures'] = [creature] + [{**creature, 'id': f'target{index}'} for index in range(1, count)]
            with self.subTest(count=count):
                if valid:
                    self.assertIs(run.validate(scenario), scenario)
                else:
                    with self.assertRaises(ValueError):
                        run.validate(scenario)

    def test_spell_cooldown_modify_count_reads_one_spell(self):
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'spell_cooldown_modify_count',
                                  'spell': 116, 'equals': 0})
        self.assertIs(run.validate(scenario), scenario)
        del scenario['steps'][-1]['spell']
        with self.assertRaises(ValueError):
            run.validate(scenario)

    def test_nearby_creature_count_filters_require_valid_scope_and_ranges(self):
        for filters in ({}, {'min_level': 16, 'max_level': 17}, {'min_home_distance': 1}, {'spell': 210866}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster',
                                     'metric': 'nearby_creature_count', 'entry': 2070, 'equals': 2, **filters})
            with self.subTest(filters=filters):
                self.assertIs(run.validate(scenario), scenario)
        for filters in ({'min_level': 0}, {'max_level': 256}, {'min_level': 17, 'max_level': 16},
                        {'min_level': '16'}, {'min_level': True}, {'max_level': 16.5},
                        {'min_home_distance': -1}, {'min_home_distance': float('nan')},
                        {'min_home_distance': float('inf')}, {'min_home_distance': True},
                        {'spell': 0}, {'spell': '210866'}, {'spell': True}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster',
                                     'metric': 'nearby_creature_count', 'entry': 2070, 'equals': 2, **filters})
            with self.subTest(filters=filters), self.assertRaises(ValueError):
                run.validate(scenario)
        for field in ('min_level', 'max_level', 'min_home_distance'):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster',
                                     'metric': 'health', 'min': 1, field: 1})
            with self.subTest(field=field), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_tank_stats_only_applies_to_carried_item_counts(self):
        for metric, extra in (('carried_item_count', {'item': 9426001}),
                              ('carried_pool_item_count', {'cache': 9426001, 'table': 'loot'})):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': metric, 'tank_stats': True,
                                      'equals': 0, **extra})
            with self.subTest(metric=metric):
                self.assertIs(run.validate(scenario), scenario)
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'loot_count', 'tank_stats': True,
                                  'equals': 2})
        with self.assertRaisesRegex(ValueError, 'tank_stats only applies'):
            run.validate(scenario)
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'carried_pool_item_count',
                                  'cache': 9426001, 'table': 'loot', 'tank_stats': 'yes', 'equals': 0})
        with self.assertRaisesRegex(ValueError, 'tank_stats must be a boolean'):
            run.validate(scenario)

    def test_in_container_only_applies_to_item_loot_rates(self):
        step = {'action': 'assert', 'actor': 'caster', 'metric': 'item_loot_item_rate', 'entry': 9426001,
                'item': 9426002, 'equals': 0}
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append({**step, 'in_container': True})
        self.assertIs(run.validate(scenario), scenario)
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append({**step, 'in_container': 'yes'})
        with self.assertRaisesRegex(ValueError, 'in_container must be a boolean'):
            run.validate(scenario)
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'health', 'min': 1,
                                  'in_container': True})
        with self.assertRaisesRegex(ValueError, 'in_container only applies'):
            run.validate(scenario)

    def test_item_loot_items_is_a_non_empty_list_of_entries(self):
        step = {'action': 'assert', 'actor': 'caster', 'metric': 'item_loot_item_rate', 'entry': 9426001, 'equals': 0}
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append({**step, 'items': [9426002, 173178]})
        self.assertIs(run.validate(scenario), scenario)
        for items, message in (([], 'items must be a non-empty list'), ('9426002', 'items must be a non-empty list'),
                               ([0], r'items\[0\]')):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({**step, 'items': items})
            with self.assertRaisesRegex(ValueError, message):
                run.validate(scenario)
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append({**step, 'item': 9426002, 'items': [173178]})
        with self.assertRaisesRegex(ValueError, 'item or items, not both'):
            run.validate(scenario)

    def test_collect_loot_all_is_a_boolean(self):
        for value in (True, False):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'collect_loot', 'actor': 'caster', 'all': value})
            with self.subTest(value=value):
                self.assertIs(run.validate(scenario), scenario)
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append({'action': 'collect_loot', 'actor': 'caster'})
        self.assertIs(run.validate(scenario), scenario)
        for value in ([], 1, 'true', None):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'collect_loot', 'actor': 'caster', 'all': value})
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, 'all must be a boolean'):
                run.validate(scenario)

    def test_collect_loot_requires_all_for_a_creature_target(self):
        step = {'action': 'collect_loot', 'actor': 'caster', 'all': True, 'target': 'target'}
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append(step)
        self.assertIs(run.validate(scenario), scenario)
        for override in ({'all': False}, {'target': 'caster'}):
            with self.subTest(override=override):
                scenario['steps'][-1] = {**step, **override}
                with self.assertRaisesRegex(ValueError, 'collecting corpse loot requires all and a creature target'):
                    run.validate(scenario)

    def test_pool_reference_narrows_loot_pools_only(self):
        step = {'action': 'assert', 'actor': 'caster', 'metric': 'carried_pool_item_count', 'cache': 9426001,
                'equals': 6}
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append({**step, 'table': 'loot', 'reference': 9426000})
        self.assertIs(run.validate(scenario), scenario)
        for bad in ({'table': 'loot', 'reference': 0}, {'table': 'loot', 'reference': '9426000'},
                    {'table': 'prestigious', 'reference': 9426000},
                    {'metric': 'carried_item_count', 'item': 9426001, 'reference': 9426000}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({**step, **bad})
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_nearest_creature_distance_radius_is_positive_and_scoped(self):
        step = {'action': 'assert', 'actor': 'caster', 'metric': 'nearest_creature_distance', 'entry': 15112,
                'min': 12}
        for radius in (1, 150, 200):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({**step, 'radius': radius})
            with self.subTest(radius=radius):
                self.assertIs(run.validate(scenario), scenario)
        for radius in (0, -1, 201, float('nan'), True, '150'):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({**step, 'radius': radius})
            with self.subTest(radius=radius), self.assertRaises(ValueError):
                run.validate(scenario)
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'health', 'min': 1, 'radius': 5})
        with self.assertRaisesRegex(ValueError, 'radius only applies'):
            run.validate(scenario)

    def test_nearby_creature_health_pct_needs_a_player_and_entry(self):
        step = {'action': 'assert', 'actor': 'caster', 'metric': 'nearby_creature_health_pct', 'entry': 12118,
                'equals': 100}
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append(step)
        self.assertIs(run.validate(scenario), scenario)
        for change in ({'actor': 'target'}, {'entry': 0}, {'entry': '12118'}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({**step, **change})
            with self.subTest(change=change), self.assertRaises(ValueError):
                run.validate(scenario)
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append({key: value for key, value in step.items() if key != 'entry'})
        with self.assertRaises(ValueError):
            run.validate(scenario)

    def test_lfg_dungeon_takes_an_optional_loot_method(self):
        step = {'action': 'lfg_dungeon', 'actor': 'caster', 'dungeon': 26}
        self.assert_step_validates(step)
        self.assert_step_validates({**step, 'loot_method': 0})
        for change in ({'loot_method': 5}, {'loot_method': '0'}, {'dungeon': 0}):
            self.assert_step_rejected({**step, **change})

    def test_nearby_creature_can_attack_needs_a_player_and_entry(self):
        step = {'action': 'assert', 'actor': 'caster', 'metric': 'nearby_creature_can_attack', 'entry': 24484,
                'equals': 0}
        self.assert_step_validates(step)
        for change in ({'actor': 'target'}, {'entry': 0}, {'entry': '24484'}):
            self.assert_step_rejected({**step, **change})
        self.assert_step_rejected({key: value for key, value in step.items() if key != 'entry'})

    def test_nearby_creature_at_client_needs_a_player_and_entry(self):
        step = {'action': 'assert', 'actor': 'caster', 'metric': 'nearby_creature_at_client', 'entry': 5720,
                'equals': 0}
        self.assert_step_validates(step)
        for change in ({'actor': 'target'}, {'entry': 0}, {'entry': '5720'}):
            self.assert_step_rejected({**step, **change})
        self.assert_step_rejected({key: value for key, value in step.items() if key != 'entry'})

    def test_nearby_creature_mount_display_needs_a_player_and_entry(self):
        step = {'action': 'assert', 'actor': 'caster', 'metric': 'nearby_creature_mount_display', 'entry': 23543,
                'min': 1}
        self.assert_step_validates(step)
        for change in ({'actor': 'target'}, {'entry': 0}, {'entry': '23543'}):
            self.assert_step_rejected({**step, **change})
        self.assert_step_rejected({key: value for key, value in step.items() if key != 'entry'})

    def test_nearby_creature_display_needs_a_player_and_entry(self):
        step = {'action': 'assert', 'actor': 'caster', 'metric': 'nearby_creature_display', 'entry': 24468,
                'equals': 2790}
        self.assert_step_validates(step)
        for change in ({'actor': 'target'}, {'entry': 0}, {'entry': '24468'}):
            self.assert_step_rejected({**step, **change})
        self.assert_step_rejected({key: value for key, value in step.items() if key != 'entry'})

    def test_nearby_creature_scale_needs_a_player_and_entry(self):
        step = {'action': 'assert', 'actor': 'caster', 'metric': 'nearby_creature_scale', 'entry': 92008,
                'equals': 3}
        self.assert_step_validates(step)
        for change in ({'actor': 'target'}, {'entry': 0}, {'entry': '92008'}):
            self.assert_step_rejected({**step, **change})
        self.assert_step_rejected({key: value for key, value in step.items() if key != 'entry'})

    def test_nearby_creature_aura_count_needs_a_player_entry_and_spell(self):
        step = {'action': 'assert', 'actor': 'caster', 'metric': 'nearby_creature_aura_count', 'entry': 23686,
                'spell': 42074, 'min': 1}
        self.assert_step_validates(step)
        for change in ({'actor': 'target'}, {'entry': 0}, {'spell': 0}, {'spell': '42074'}):
            self.assert_step_rejected({**step, **change})
        for field in ('entry', 'spell'):
            self.assert_step_rejected({key: value for key, value in step.items() if key != field})

    def test_spell_mod_mutant_action_fields(self):
        step = {'action': 'spell_mod_mutant', 'actor': 'caster', 'spell': 116, 'op': 12, 'percent': 100}
        self.assert_step_validates(step)
        self.assert_step_validates({**step, 'percent': -100})
        self.assert_step_validates({**step, 'percent': 10000})
        for change in ({'percent': 0}, {'percent': -101}, {'percent': 10001}, {'percent': 99.5}, {'op': 47},
                       {'op': -1}, {'spell': 0}, {'actor': 'target'}, {'factor': 2.0}):
            self.assert_step_rejected({**step, **change})
        self.assert_step_rejected({key: value for key, value in step.items() if key != 'percent'})

    def test_cast_until_aura_action_fields(self):
        step = {'action': 'cast_until_aura', 'actor': 'caster', 'spell': 806060, 'target': 'target',
                'aura': 807299, 'every_ms': 4300, 'max_casts': 10, 'cast_power': 2272, 'reset_cooldown': True}
        self.assert_step_validates(step)
        self.assert_step_validates({**step, 'power': 0})
        self.assert_step_validates({**step, 'stop_target': 'target'})
        self.assert_step_validates({**step, 'stop_target': 'caster'})
        for change in ({'max_casts': 0}, {'max_casts': 201}, {'every_ms': 0}, {'every_ms': 9001}, {'aura': 0},
                       {'reset_cooldown': 1}, {'cast_power': -1}, {'actor': 'target'}, {'within_ms': 100},
                       {'stop_target': 'ghost'}, {'stop_target': 1}):
            self.assert_step_rejected({**step, **change})
        self.assert_step_rejected({key: value for key, value in step.items() if key != 'cast_power'} | {'power': 0})
        for field in ('spell', 'aura', 'every_ms', 'max_casts'):
            self.assert_step_rejected({key: value for key, value in step.items() if key != field})

    def test_cast_until_owned_creature_action_fields(self):
        step = {'action': 'cast_until_owned_creature', 'actor': 'caster', 'spell': 500110, 'target': 'target',
                'entry': 533030, 'every_ms': 1700, 'max_casts': 10, 'cast_power': 2000, 'reset_cooldown': True}
        self.assert_step_validates(step)
        self.assert_step_validates({**step, 'power': 0})
        for change in ({'max_casts': 0}, {'max_casts': 201}, {'every_ms': 0}, {'every_ms': 9001}, {'entry': 0},
                       {'reset_cooldown': 1}, {'cast_power': -1}, {'actor': 'target'}, {'within_ms': 100}):
            self.assert_step_rejected({**step, **change})
        self.assert_step_rejected({key: value for key, value in step.items() if key != 'cast_power'} | {'power': 0})
        for field in ('spell', 'entry', 'every_ms', 'max_casts'):
            self.assert_step_rejected({key: value for key, value in step.items() if key != field})

    def test_owned_creature_total_cast_count_metric_fields(self):
        step = {'action': 'snapshot', 'actor': 'caster', 'metric': 'owned_creature_total_cast_count',
                'entry': 533030, 'save_as': 'total'}
        self.assert_step_validates(step)
        self.assert_step_validates({**step, 'triggered': False})
        self.assert_step_validates({**step, 'cumulative': True})
        self.assert_step_validates({**step, 'spell': 500110, 'triggered': False, 'cumulative': True})
        for change in ({'actor': 'target'}, {'entry': 0}, {'spell': 0}, {'triggered': 0}, {'triggered': 'false'},
                       {'cumulative': 1}, {'cumulative': 'true'}):
            self.assert_step_rejected({**step, **change})
        self.assert_step_rejected({key: value for key, value in step.items() if key != 'entry'})
        self.assert_step_rejected({'action': 'snapshot', 'actor': 'caster',
                                   'metric': 'owned_creature_spell_cast_count', 'entry': 533030, 'spell': 500110,
                                   'triggered': False, 'save_as': 'bad'})
        self.assert_step_rejected({'action': 'snapshot', 'actor': 'caster',
                                   'metric': 'owned_creature_spell_cast_count', 'entry': 533030, 'spell': 500110,
                                   'cumulative': True, 'save_as': 'bad'})

    def test_attack_until_swings_action_fields(self):
        step = {'action': 'attack_until_swings', 'actor': 'caster', 'target': 'target',
                'swings': 9, 'timeout_ms': 12000}
        self.assert_step_validates(step)
        self.assert_step_validates({**step, 'hand': 0})
        self.assert_step_validates({**step, 'hand': 1})
        for change in ({'actor': 'target'}, {'swings': 0}, {'swings': 51}, {'swings': True},
                       {'timeout_ms': 0}, {'timeout_ms': 90001}, {'hand': 2}, {'hand': True}):
            self.assert_step_rejected({**step, **change})
        for field in ('target', 'swings', 'timeout_ms'):
            self.assert_step_rejected({key: value for key, value in step.items() if key != field})

    def test_melee_blocks_taken_metric_fields(self):
        for metric in ('melee_blocks_taken_count', 'melee_blocks_taken_total'):
            step = {'action': 'snapshot', 'actor': 'caster', 'metric': metric, 'save_as': 'blocks'}
            self.assert_step_validates(step)
            for kind in ('all', 'normal', 'critical', 'other'):
                self.assert_step_validates({**step, 'block_kind': kind})
            self.assert_step_rejected({**step, 'block_kind': 'bogus'})
            self.assert_step_rejected({**step, 'actor': 'target'})
        self.assert_step_validates({'action': 'snapshot', 'actor': 'caster', 'metric': 'melee_blocks_taken_count',
                                    'block_kind': 'full', 'save_as': 'full'})
        self.assert_step_rejected({'action': 'snapshot', 'actor': 'caster', 'metric': 'melee_blocks_taken_total',
                                   'block_kind': 'full', 'save_as': 'bad'})
        self.assert_step_rejected({'action': 'snapshot', 'actor': 'caster', 'metric': 'melee_attacks_taken',
                                   'block_kind': 'normal', 'save_as': 'bad'})

    def test_owned_creature_copy_coordinate_metric_fields(self):
        for metric in ('owned_creature_copy_x', 'owned_creature_copy_y'):
            step = {'action': 'snapshot', 'actor': 'caster', 'metric': metric, 'entry': 840025,
                    'index': 0, 'save_as': 'coord'}
            self.assert_step_validates(step)
            self.assert_step_validates({**step, 'index': 2})
            for change in ({'actor': 'target'}, {'entry': 0}, {'index': -1}, {'index': 32}, {'index': True}):
                self.assert_step_rejected({**step, **change})
            self.assert_step_rejected({key: value for key, value in step.items() if key != 'entry'})
            self.assert_step_rejected({key: value for key, value in step.items() if key != 'index'})

    def test_combat_avoidance_block_is_a_percent_with_an_optional_refusal(self):
        step = {'action': 'set_combat_avoidance', 'actor': 'caster', 'block': 100}
        self.assert_step_validates(step)
        self.assert_step_validates({**step, 'block': 40, 'rejected': True})
        self.assert_step_validates({**step, 'block': 0, 'rejected': False})
        self.assert_step_rejected({**step, 'block': 0, 'rejected': True})
        self.assert_step_validates({'action': 'set_combat_avoidance', 'actor': 'caster', 'parry': 100})
        for change in ({'block': -1}, {'block': 101}, {'block': '100'}, {'rejected': 1}):
            self.assert_step_rejected({**step, **change})
        self.assert_step_rejected({'action': 'set_combat_avoidance', 'actor': 'caster', 'dodge': 10,
                                   'rejected': True})

    def test_clear_diminishing_takes_its_actor_and_an_optional_scenario_unit_target(self):
        self.assert_step_validates({'action': 'clear_diminishing', 'actor': 'caster'})
        self.assert_step_validates({'action': 'clear_diminishing', 'actor': 'caster', 'target': 'target'})
        self.assert_step_rejected({'action': 'clear_diminishing'})
        self.assert_step_rejected({'action': 'clear_diminishing', 'actor': 'caster', 'group': 5})
        self.assert_step_rejected({'action': 'clear_diminishing', 'actor': 'caster', 'target': 'nobody'})

    def test_ignore_gcd_is_a_boolean_on_a_player_cast(self):
        step = {'action': 'cast', 'actor': 'caster', 'spell': 116, 'target': 'target', 'ignore_gcd': True}
        self.assert_step_validates(step)
        self.assert_step_validates({**step, 'ignore_gcd': False})
        self.assert_step_rejected({**step, 'ignore_gcd': 1})
        self.assert_step_rejected({**step, 'actor': 'target', 'target': 'caster'})

    def test_area_id_metric_reads_a_player(self):
        self.assert_step_validates({'action': 'assert', 'actor': 'caster', 'metric': 'area_id', 'equals': 2897})
        self.assert_step_rejected({'action': 'assert', 'actor': 'target', 'metric': 'area_id', 'equals': 2897})

    def test_triggered_player_cast_takes_only_a_unit_target(self):
        step = {'action': 'cast', 'actor': 'caster', 'spell': 116, 'target': 'target', 'triggered': True}
        self.assert_step_validates(step)
        self.assert_step_validates({key: value for key, value in step.items() if key != 'target'})
        self.assert_step_validates({**step, 'triggered': False, 'ignore_gcd': True})
        self.assert_step_validates({**step, 'actor': 'target', 'target': 'caster', 'triggered': False})
        for change in ({'triggered': 1}, {'triggered': 'true'}, {'ignore_gcd': True}, {'target_pet': True},
                       {'destination_unit': 'target'}):
            self.assert_step_rejected({**step, **change})

    def test_spell_mod_mutants_metric_reads_a_player(self):
        self.assert_step_validates({'action': 'assert', 'actor': 'caster', 'metric': 'spell_mod_mutants',
                                    'equals': 1})

    def assert_step_validates(self, step):
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append(step)
        self.assertIs(run.validate(scenario), scenario)

    def assert_step_rejected(self, step):
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append(step)
        with self.subTest(step=step), self.assertRaises(ValueError):
            run.validate(scenario)

    def test_attack_nearby_needs_a_positive_radius_and_a_boolean_all(self):
        step = {'action': 'attack_nearby', 'actor': 'caster', 'entry': 14834, 'radius': 120, 'kill': True,
                'all': True}
        self.assert_step_validates(step)
        for change in ({'radius': 'wide'}, {'radius': 0}, {'radius': -5}, {'radius': float('inf')},
                       {'radius': True}, {'all': []}, {'all': 1}, {'all': 'yes'}):
            self.assert_step_rejected({**step, **change})

    def test_spawn_placement_metrics_need_a_player_guid_and_spawn_type(self):
        for metric in ('spawn_placement', 'spawn_ground_gap', 'spawn_submerged', 'spawn_display_state',
                       'spawn_stand_state', 'spawn_clearance', 'spawn_headroom', 'spawn_distance'):
            step = {'action': 'assert', 'actor': 'caster', 'metric': metric, 'guid': 6942106,
                    'spawn_type': 'gameobject', 'equals': 0}
            if metric == 'spawn_placement':
                step['tolerance'] = 1
            if metric == 'spawn_distance':
                step.update(x=-7531, y=-3599, z=12.459)
            self.assert_step_validates(step)
            for change in ({'actor': 'target'}, {'guid': 0}, {'guid': '1'}, {'guid': True}, {'spawn_type': 'unit'}):
                self.assert_step_rejected({**step, **change})
            for missing in ('guid', 'spawn_type'):
                self.assert_step_rejected({key: value for key, value in step.items() if key != missing})

    def test_spawn_distance_needs_a_point_without_a_map(self):
        step = {'action': 'assert', 'actor': 'caster', 'metric': 'spawn_distance', 'guid': 6941616,
                'spawn_type': 'gameobject', 'x': -7531, 'y': -3599, 'z': 12.459, 'max': 0.05}
        self.assert_step_validates(step)
        for missing in ('x', 'y', 'z'):
            self.assert_step_rejected({key: value for key, value in step.items() if key != missing})
        for change in ({'map': 1}, {'z': 17001}, {'actor': 'target'}):
            self.assert_step_rejected({**step, **change})

    def test_point_placement_metrics_need_map_and_coordinates(self):
        step = {'action': 'assert', 'actor': 'caster', 'metric': 'point_placement', 'map': 1, 'x': 10269.8,
                'y': 1472.1, 'z': 1340.21, 'tolerance': 1, 'equals': 2}
        self.assert_step_validates(step)
        gap = {key: value for key, value in step.items() if key not in {'tolerance', 'equals'}}
        self.assert_step_validates({**gap, 'metric': 'point_ground_gap', 'max': -1})
        self.assert_step_rejected({key: value for key, value in step.items() if key != 'z'})
        for change in ({'map': -1}, {'x': 17001}, {'actor': 'target'}):
            self.assert_step_rejected({**step, **change})

    def test_placement_tolerance_only_applies_to_placement_verdicts(self):
        spawn = {'action': 'assert', 'actor': 'caster', 'metric': 'spawn_placement', 'guid': 42919,
                 'spawn_type': 'creature', 'tolerance': 0.5, 'equals': 0}
        point = {'action': 'assert', 'actor': 'caster', 'metric': 'point_placement', 'map': 0, 'x': 1, 'y': 2,
                 'z': 3, 'tolerance': 0.5, 'equals': 0}
        self.assert_step_validates(spawn)
        self.assert_step_validates(point)
        for step in (spawn, point):
            self.assert_step_rejected({key: value for key, value in step.items() if key != 'tolerance'})
            for tolerance in (0, -1, 11, '1'):
                self.assert_step_rejected({**step, 'tolerance': tolerance})
        self.assert_step_rejected({**spawn, 'metric': 'spawn_ground_gap'})
        self.assert_step_rejected({'action': 'assert', 'actor': 'target', 'metric': 'health', 'tolerance': 0.5,
                                   'min': 1})

    def test_spawn_fields_only_apply_to_placement_metrics(self):
        for field, value in (('guid', 42919), ('spawn_type', 'creature'), ('map', 0), ('z', 1)):
            self.assert_step_rejected({'action': 'assert', 'actor': 'target', 'metric': 'health', field: value,
                                       'min': 1})

    def test_placement_audit_action_fields(self):
        step = {'action': 'placement_audit', 'map': 1, 'zone': 493}
        self.assert_step_validates(step)
        self.assert_step_validates({**step, 'tolerance': 0.5})
        self.assert_step_validates({**step, 'gameobject_types': [3, 10]})
        self.assert_step_validates({'action': 'placement_audit', 'map': 409})
        self.assert_step_rejected({'action': 'placement_audit', 'zone': 493})
        for change in ({'map': -1}, {'zone': 0}, {'tolerance': 0}, {'gameobject_types': []},
                       {'gameobject_types': [3, 3]}, {'gameobject_types': [36]}, {'gameobject_types': ['3']},
                       {'actor': 'caster'}):
            self.assert_step_rejected({**step, **change})

    def test_placement_audit_metrics_need_an_earlier_audit(self):
        audit = {'action': 'placement_audit', 'map': 1, 'zone': 493}
        for metric in ('placement_audit_spawns', 'placement_audit_anomalies', 'placement_audit_event_spawns'):
            measured = {'action': 'assert', 'actor': 'caster', 'metric': metric, 'min': 0}
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'] += [audit, measured]
            self.assertIs(run.validate(scenario), scenario)
            for steps in ([measured, audit], [measured]):
                scenario = copy.deepcopy(self.scenario)
                scenario['steps'] += steps
                with self.subTest(metric=metric, steps=steps), self.assertRaises(ValueError):
                    run.validate(scenario)

    def test_client_packet_process_queued_is_boolean(self):
        step = {'action': 'client_packet', 'actor': 'caster', 'opcode': 1374, 'fields': [{'u32': 3}]}
        self.scenario['steps'].append(step)
        step['process_queued'] = True
        self.assertIs(run.validate(self.scenario), self.scenario)
        for value in (1, 'true', None):
            step['process_queued'] = value
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, 'process_queued must be boolean'):
                run.validate(self.scenario)

    def test_bank_item_count_needs_a_player_and_an_item(self):
        step = {'action': 'assert', 'actor': 'caster', 'metric': 'bank_item_count', 'equals': 1}
        self.scenario['steps'].append(step)
        with self.assertRaisesRegex(ValueError, 'metric needs item'):
            run.validate(self.scenario)
        step['item'] = 2576
        self.assertIs(run.validate(self.scenario), self.scenario)
        step['actor'] = 'target'
        with self.assertRaisesRegex(ValueError, 'bank_item_count needs a player'):
            run.validate(self.scenario)

    def test_player_packet_fields_require_a_player(self):
        step = {'action': 'client_packet', 'actor': 'caster', 'opcode': 364, 'consumed': False}
        self.scenario['steps'].append(step)
        for kind in ('duel_arbiter', 'invited_battleground_type'):
            step['fields'] = [{kind: 'caster'}]
            self.assertIs(run.validate(self.scenario), self.scenario)
            for actor in ('target', 'missing', 1):
                step['fields'] = [{kind: actor}]
                with self.subTest(kind=kind, actor=actor), self.assertRaisesRegex(ValueError, 'expected a player id'):
                    run.validate(self.scenario)

    def test_nearby_gameobject_use_owner_requires_a_player(self):
        step = {'action': 'use_nearby_gameobject', 'actor': 'caster', 'entry': 80775, 'owner': 'caster'}
        self.scenario['steps'].append(step)
        self.assertIs(run.validate(self.scenario), self.scenario)
        for owner in ('target', 'missing', 1):
            step['owner'] = owner
            with self.subTest(owner=owner), self.assertRaisesRegex(ValueError, 'owner needs a player'):
                run.validate(self.scenario)

    def test_gameobject_uses_take_an_optional_boolean_nearest(self):
        for step in ({'action': 'use_gameobject', 'actor': 'caster', 'entry': 9000117, 'owner': 'caster'},
                     {'action': 'use_nearby_gameobject', 'actor': 'caster', 'entry': 9000117}):
            for nearest in (True, False):
                scenario = copy.deepcopy(self.scenario)
                scenario['steps'].append({**step, 'nearest': nearest})
                with self.subTest(action=step['action'], nearest=nearest):
                    self.assertIs(run.validate(scenario), scenario)
            for nearest in (1, 'yes', None):
                scenario = copy.deepcopy(self.scenario)
                scenario['steps'].append({**step, 'nearest': nearest})
                with self.subTest(action=step['action'], nearest=nearest), \
                        self.assertRaisesRegex(ValueError, 'nearest must be boolean'):
                    run.validate(scenario)

    def test_hook_fish_takes_a_player_and_an_optional_distance(self):
        step = {'action': 'hook_fish', 'actor': 'caster'}
        self.scenario['steps'].append(step)
        self.assertIs(run.validate(self.scenario), self.scenario)
        step['distance'] = 4
        self.assertIs(run.validate(self.scenario), self.scenario)
        for change in ({'entry': 35591}, {'distance': 21}, {'actor': 'target'}):
            invalid = copy.deepcopy(self.scenario)
            invalid['steps'][-1].update(change)
            with self.subTest(change=change), self.assertRaises(ValueError):
                run.validate(invalid)

    def test_nearby_gameobjects_take_one_entry_or_a_list(self):
        use = {'action': 'use_nearby_gameobject', 'actor': 'caster', 'entries': [710014, 710015, 710016]}
        count = {'action': 'assert', 'actor': 'caster', 'metric': 'nearby_gameobject_count',
                 'entries': [710014, 710015], 'equals': 1}
        self.scenario['steps'] += [use, count]
        self.assertIs(run.validate(self.scenario), self.scenario)
        for step in (use, count):
            for change, error in (({'entry': 710014}, 'entry or entries'),
                                  ({'entries': None}, 'entry or entries'),
                                  ({'entries': []}, 'entries must be a list'),
                                  ({'entries': [710014, 710014]}, 'duplicate'),
                                  ({'entries': [0]}, 'entries')):
                scenario = copy.deepcopy(self.scenario)
                changed = scenario['steps'][-2 if step is use else -1]
                for key, value in change.items():
                    if value is None:
                        changed.pop(key)
                    else:
                        changed[key] = value
                with self.subTest(action=step['action'], change=change), self.assertRaisesRegex(ValueError, error):
                    run.validate(scenario)

    def test_spell_cast_and_proc_counts_can_share_relative_snapshots(self):
        for measured, captured in (('spell_cast_count', 'spell_proc_count'),
                                   ('spell_proc_count', 'spell_cast_count')):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].extend([
                {'action': 'snapshot', 'actor': 'caster', 'metric': captured,
                 'spell': 653267, 'save_as': 'native_procs'},
                {'action': 'assert', 'actor': 'caster', 'metric': measured,
                 'spell': 653263, 'relative_to': 'native_procs', 'equals': 0},
            ])
            with self.subTest(measured=measured, captured=captured):
                self.assertIs(run.validate(scenario), scenario)

    def test_spell_event_relative_snapshots_reject_missing_or_incompatible_metrics(self):
        for captured, reference in (('health', 'baseline'), ('spell_proc_count', 'missing')):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].extend([
                {'action': 'snapshot', 'actor': 'caster', 'metric': captured,
                 **({'spell': 653267} if captured == 'spell_proc_count' else {}),
                 'save_as': 'baseline'},
                {'action': 'assert', 'actor': 'caster', 'metric': 'spell_cast_count',
                 'spell': 653263, 'relative_to': reference, 'equals': 0},
            ])
            with self.subTest(captured=captured, reference=reference), \
                    self.assertRaisesRegex(ValueError, 'missing or incompatible snapshot'):
                run.validate(scenario)

    def test_spell_family_flags_require_a_spell_and_valid_word(self):
        for word in (0, 1, 2):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster',
                                     'metric': 'spell_family_flags', 'spell': 116, 'index': word, 'equals': 0})
            self.assertIs(run.validate(scenario), scenario)
        for extra in ({}, {'spell': 116, 'index': -1}, {'spell': 116, 'index': 3},
                      {'spell': 116, 'index': True}, {'spell': 116, 'index': 0.5}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster',
                                     'metric': 'spell_family_flags', 'equals': 0, **extra})
            with self.subTest(extra=extra), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_creature_spell_hit_bonus_and_native_metric(self):
        for bonus in (0, 4, 100):
            scenario = copy.deepcopy(self.scenario)
            scenario['creatures'][0]['spell_hit_bonus'] = bonus
            scenario['steps'].append({'action': 'assert', 'actor': 'target',
                                     'metric': 'spell_hit_chance', 'equals': bonus})
            self.assertIs(run.validate(scenario), scenario)
        for bonus in (-1, 100.1, True, float('nan'), float('inf'), '100'):
            scenario = copy.deepcopy(self.scenario)
            scenario['creatures'][0]['spell_hit_bonus'] = bonus
            with self.subTest(bonus=bonus), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_creature_dx_dy_offset_validation(self):
        for offset in ({'dx': -5.0, 'dy': 0.0}, {'dx': 0.0, 'dy': 10.5}, {'dx': -60, 'dy': 80}, {'dy': -12.5},
                       {'dx': 0}):
            scenario = copy.deepcopy(self.scenario)
            scenario['creatures'][0].pop('distance', None)
            scenario['creatures'][0].update(offset)
            with self.subTest(offset=offset):
                self.assertIs(run.validate(scenario), scenario)
        for bad in ({'distance': 3, 'dx': 5}, {'distance': 3, 'dy': 5}, {'dx': 101}, {'dy': -101},
                    {'dx': 80, 'dy': 80}, {'dx': True}, {'dy': float('nan')}, {'dx': float('inf')}, {'dx': '5'}):
            scenario = copy.deepcopy(self.scenario)
            if 'distance' not in bad:
                scenario['creatures'][0].pop('distance', None)
            scenario['creatures'][0].update(bad)
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_creature_min_level_armor_validation(self):
        for value in (True, False):
            scenario = copy.deepcopy(self.scenario)
            scenario['creatures'][0]['min_level_armor'] = value
            self.assertIs(run.validate(scenario), scenario)
        for value in (1, 0, 'true', None):
            scenario = copy.deepcopy(self.scenario)
            scenario['creatures'][0]['min_level_armor'] = value
            with self.subTest(value=value), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_creature_face_caster_validation(self):
        for value in (True, False):
            scenario = copy.deepcopy(self.scenario)
            scenario['creatures'][0]['face_caster'] = value
            self.assertIs(run.validate(scenario), scenario)
        for value in (1, 0, 'true', None):
            scenario = copy.deepcopy(self.scenario)
            scenario['creatures'][0]['face_caster'] = value
            with self.subTest(value=value), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_melee_avoidance_dealt_validation(self):
        for metric in ('melee_misses_dealt', 'melee_dodges_dealt', 'melee_parries_dealt'):
            for extra in ({}, {'hand': 0}, {'hand': 1}):
                scenario = copy.deepcopy(self.scenario)
                scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': metric, 'min': 0, **extra})
                with self.subTest(metric=metric, extra=extra):
                    self.assertIs(run.validate(scenario), scenario)
            for bad in ({'actor': 'target'}, {'hand': 2}, {'hand': -1}, {'hand': True},
                        {'victim_state': 3}, {'glancing': False}, {'blocked': False}):
                scenario = copy.deepcopy(self.scenario)
                step = {'action': 'assert', 'actor': 'caster', 'metric': metric, 'min': 0, **bad}
                scenario['steps'].append(step)
                with self.subTest(metric=metric, bad=bad), self.assertRaises(ValueError):
                    run.validate(scenario)

    def test_creature_actor_spell_immunity_metrics(self):
        for step in ({'metric': 'spell_immune', 'spell': 853},
                     {'metric': 'spell_effect_immune', 'spell': 61391, 'effect': 0}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'target', 'target': 'caster', 'equals': 1, **step})
            with self.subTest(metric=step['metric']):
                self.assertIs(run.validate(scenario), scenario)

    def test_creature_reaction_and_victim_target_validation(self):
        for reaction in (0, 1, 2):
            scenario = copy.deepcopy(self.scenario)
            scenario['creatures'][0]['reaction'] = reaction
            scenario['steps'].append({'action': 'assert', 'actor': 'target', 'metric': 'victim',
                                     'target': 'caster', 'equals': 0})
            self.assertIs(run.validate(scenario), scenario)
        for reaction in (-1, 3, True, 1.5, '1'):
            scenario = copy.deepcopy(self.scenario)
            scenario['creatures'][0]['reaction'] = reaction
            with self.subTest(reaction=reaction), self.assertRaises(ValueError):
                run.validate(scenario)
        for target in (None, 'absent'):
            scenario = copy.deepcopy(self.scenario)
            step = {'action': 'assert', 'actor': 'target', 'metric': 'victim', 'equals': 0}
            if target is not None:
                step['target'] = target
            scenario['steps'].append(step)
            with self.subTest(target=target), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_unit_target_requires_a_scenario_unit(self):
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append({'action': 'assert', 'actor': 'target', 'metric': 'unit_target',
                                 'target': 'caster', 'equals': 1})
        self.assertIs(run.validate(scenario), scenario)
        for target in (None, 'absent'):
            scenario = copy.deepcopy(self.scenario)
            step = {'action': 'assert', 'actor': 'target', 'metric': 'unit_target', 'equals': 0}
            if target is not None:
                step['target'] = target
            scenario['steps'].append(step)
            with self.subTest(target=target), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_owned_creature_count_creator_filter(self):
        for value in (False, True, None, 0, 1, 'true'):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'owned_creature_count',
                                      'entry': 50301, 'creator_only': value, 'equals': 0})
            with self.subTest(value=value):
                if type(value) is bool:
                    self.assertIs(run.validate(scenario), scenario)
                else:
                    with self.assertRaises(ValueError):
                        run.validate(scenario)
        scenario['steps'][-1] = {'action': 'assert', 'actor': 'caster', 'metric': 'health',
                                 'creator_only': True, 'min': 1}
        with self.assertRaises(ValueError):
            run.validate(scenario)

    def test_owned_creature_remaining_ms_needs_a_player_and_an_entry(self):
        for actor, entry, valid in (('caster', 50519, True), ('caster', None, False), ('target', 50519, False)):
            scenario = copy.deepcopy(self.scenario)
            step = {'action': 'assert', 'actor': actor, 'metric': 'owned_creature_remaining_ms', 'min': 0}
            if entry is not None:
                step['entry'] = entry
            scenario['steps'].append(step)
            with self.subTest(actor=actor, entry=entry):
                if valid:
                    self.assertIs(run.validate(scenario), scenario)
                else:
                    with self.assertRaises(ValueError):
                        run.validate(scenario)

    def test_owned_creature_count_victim_filter(self):
        for target, valid in (('target', True), ('nobody', False)):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'owned_creature_count',
                                      'entry': 50301, 'target': target, 'equals': 0})
            with self.subTest(target=target):
                if valid:
                    self.assertIs(run.validate(scenario), scenario)
                else:
                    with self.assertRaises(ValueError):
                        run.validate(scenario)

    def test_profession_fixture_validation(self):
        scenario = run.read_json(Path(__file__).parent / 'scenarios' / 'profession-xp.json')
        self.assertIs(run.validate(scenario), scenario)
        for step in (
            {'action': 'set_skill', 'actor': 'gatherer', 'skill': 186, 'value': 76, 'maximum': 75},
            {'action': 'gather_skill', 'actor': 'gatherer', 'skill': 171, 'required': 1},
            {'action': 'gather_skill', 'actor': 'gatherer', 'skill': 186, 'required': -1},
            {'action': 'set_xp_enabled', 'actor': 'gatherer', 'enabled': 1},
            {'action': 'assert', 'actor': 'gatherer', 'metric': 'skill_value', 'equals': 0},
            {'action': 'assert', 'actor': 'gatherer', 'metric': 'health', 'ratio_to': 'level_xp', 'equals': 1},
        ):
            invalid = copy.deepcopy(scenario)
            invalid['steps'].append(step)
            with self.subTest(step=step), self.assertRaises(ValueError):
                run.validate(invalid)

    def test_store_criteria_progress_needs_a_player_a_criteria_and_a_count(self):
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append({'action': 'store_criteria_progress', 'actor': 'caster', 'criteria': 12658,
                                  'count': 1})
        self.assertIs(run.validate(scenario), scenario)
        for change in ({'actor': 'target'}, {'criteria': None}, {'criteria': 0}, {'count': None}, {'count': 0}):
            invalid = copy.deepcopy(scenario)
            for key, value in change.items():
                if value is None:
                    del invalid['steps'][-1][key]
                else:
                    invalid['steps'][-1][key] = value
            with self.subTest(change=change), self.assertRaises(ValueError):
                run.validate(invalid)

    def test_group_loot_money_is_a_copper_amount(self):
        scenario = run.read_json(Path(__file__).parent / 'scenarios' / 'group-roll-corpse-exhausted-6058.json')
        self.assertIs(run.validate(scenario), scenario)
        index = next(index for index, step in enumerate(scenario['steps']) if 'money' in step)
        for money in ('100', 1.5, -1, 2**32, True):
            invalid = copy.deepcopy(scenario)
            invalid['steps'][index]['money'] = money
            with self.subTest(money=money), self.assertRaises(ValueError):
                run.validate(invalid)

    def test_optional_character_names(self):
        scenario = run.read_json(Path(__file__).parent / 'scenarios' / 'optional-character-names.json')
        self.assertIs(run.validate(scenario), scenario)
        for invalid in ('x' * 26, '\u0410' * 24):
            candidate = copy.deepcopy(scenario)
            candidate['players'][0]['name'] = invalid
            with self.assertRaises(ValueError):
                run.validate(candidate)
        for field, value in [('name', None), ('actor', 'absent')]:
            candidate = copy.deepcopy(scenario)
            candidate['steps'][0][field] = value
            with self.assertRaises(ValueError):
                run.validate(candidate)

    def test_personal_bank_split_packets(self):
        for direction in ('deposit', 'withdraw'):
            scenario = copy.deepcopy(self.scenario)
            step = {'action': 'personal_bank_swap', 'actor': 'caster', 'entry': 475001,
                    'direction': direction, 'count': 5}
            if direction == 'deposit':
                step['item'] = 2589
            else:
                step['inventory_slot'] = 38
            scenario['steps'].append(step)
            self.assertIs(run.validate(scenario), scenario)
            for key, value in (('count', -1), ('count', 2**31), ('count', True), ('slot', 98),
                               ('inventory_slot', 39), ('direction', 'invalid')):
                invalid = copy.deepcopy(scenario)
                invalid['steps'][-1][key] = value
                with self.subTest(direction=direction, key=key, value=value):
                    with self.assertRaises(ValueError):
                        run.validate(invalid)

    def test_personal_bank_gold_steps(self):
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'] += [
            {'action': 'personal_bank_store_money', 'actor': 'caster', 'bank_kind': 'realm', 'copper': 500,
             'owner_id': 4000000000},
            {'action': 'personal_bank_deposit_money', 'actor': 'caster', 'entry': 475001, 'copper': 5000},
            {'action': 'assert', 'actor': 'caster', 'metric': 'personal_bank_money', 'bank_kind': 'personal',
             'equals': 0},
            {'action': 'personal_bank_refund', 'actor': 'caster'},
            {'action': 'assert', 'actor': 'caster', 'metric': 'mail_money', 'equals': 0},
            {'action': 'assert', 'actor': 'caster', 'metric': 'mail_min_expire_days', 'min': 364},
        ]
        self.assertIs(run.validate(scenario), scenario)
        tab = copy.deepcopy(scenario)
        tab['steps'] += [
            {'action': 'personal_bank_buy_tab', 'actor': 'caster', 'entry': 475001, 'tab': 1},
            {'action': 'assert', 'actor': 'caster', 'metric': 'personal_bank_tab_rows', 'bank_kind': 'realm',
             'equals': 0},
        ]
        self.assertIs(run.validate(tab), tab)
        for index, key, value in ((-2, 'tab', 6), (-2, 'tab', None), (-2, 'entry', None), (-1, 'bank_kind', 'guild')):
            invalid = copy.deepcopy(tab)
            if value is None:
                del invalid['steps'][index][key]
            else:
                invalid['steps'][index][key] = value
            with self.subTest(index=index, key=key, value=value):
                with self.assertRaises(ValueError):
                    run.validate(invalid)
        refund = copy.deepcopy(scenario)
        refund['steps'][-3]['actor'] = 'absent'
        with self.assertRaises(ValueError):
            run.validate(refund)
        for index, key, value in ((-6, 'bank_kind', 'guild'), (-6, 'copper', -1), (-6, 'owner_id', 0),
                                  (-5, 'copper', -1), (-5, 'copper', 2**32), (-5, 'entry', None),
                                  (-4, 'bank_kind', 'guild'), (-4, 'bank_kind', None)):
            invalid = copy.deepcopy(scenario)
            if value is None:
                del invalid['steps'][index][key]
            else:
                invalid['steps'][index][key] = value
            with self.subTest(index=index, key=key, value=value):
                with self.assertRaises(ValueError):
                    run.validate(invalid)

    def test_personal_bank_deposit_to_null_slot(self):
        deposit = {'action': 'personal_bank_swap', 'actor': 'caster', 'entry': 475001,
                   'direction': 'deposit', 'item': 2589, 'slot': 255}
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append(deposit)
        self.assertIs(run.validate(scenario), scenario)
        for direction, slot in (('withdraw', 255), ('deposit', 254)):
            invalid = copy.deepcopy(scenario)
            invalid['steps'][-1].update(direction=direction, slot=slot)
            with self.subTest(direction=direction, slot=slot), self.assertRaises(ValueError):
                run.validate(invalid)

    def setUp(self):
        self.scenario = run.read_json(Path(__file__).parent / 'scenarios' / 'frostbolt.json')

    def report(self):
        records = []
        for index, step in enumerate(self.scenario['steps']):
            record = {'index': str(index), 'action': step['action'], 'status': 'completed'}
            if step['action'] == 'assert':
                record.update(status='passed', actual=str(step.get('equals', step.get('max', step.get('min')))))
            records.append(record)
        return {
            'schema': '1', 'run_id': '012345abcdef', 'scenario': self.scenario['name'],
            'execution': 'socketless-session-handlers', 'status': 'passed',
            'assertions': str(sum(step['action'] == 'assert' for step in self.scenario['steps'])),
            'completed_steps': str(len(records)), 'steps': records,
        }

    def test_example_is_valid(self):
        for path in (Path(__file__).parent / 'scenarios').glob('*.json'):
            scenario = run.read_json(path)
            with self.subTest(path=path):
                self.assertIs(run.validate(scenario), scenario)

    def test_ground_effect_radius_and_size_are_caster_reads_of_a_spell(self):
        for metric in ('dynamic_object_radius', 'dynamic_object_size'):
            valid = copy.deepcopy(self.scenario)
            valid['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': metric, 'spell': 502329,
                                   'min': 0, 'max': 100})
            with self.subTest(metric=metric):
                self.assertIs(run.validate(valid), valid)
            for step in ({'action': 'assert', 'actor': 'target', 'metric': metric, 'spell': 502329, 'equals': 1},
                         {'action': 'assert', 'actor': 'caster', 'metric': metric, 'equals': 1}):
                invalid = copy.deepcopy(self.scenario)
                invalid['steps'].append(step)
                with self.subTest(metric=metric, step=step), self.assertRaises(ValueError):
                    run.validate(invalid)

    def test_hour_is_an_optional_realm_local_hour(self):
        for hour in (0, 12, 23):
            scenario = copy.deepcopy(self.scenario)
            scenario['hour'] = hour
            self.assertIs(run.validate(scenario), scenario)
        for hour in (-1, 24, 1.5, True, '12', None):
            scenario = copy.deepcopy(self.scenario)
            scenario['hour'] = hour
            with self.subTest(hour=hour), self.assertRaisesRegex(ValueError, '^hour: '):
                run.validate(scenario)

    def test_creature_scaling_is_an_optional_boolean(self):
        for value in (True, False):
            scenario = copy.deepcopy(self.scenario)
            scenario['creature_scaling'] = value
            self.assertIs(run.validate(scenario), scenario)
        for value in (1, 'true', None):
            scenario = copy.deepcopy(self.scenario)
            scenario['creature_scaling'] = value
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, 'creature_scaling must be boolean'):
                run.validate(scenario)

    def test_dungeon_difficulty_accepts_heroic_and_mythic_percentages_in_range(self):
        for value in ({'heroic': {}}, {'mythic': {}}, {'heroic': {'health': 150, 'boss_health': 200}},
                      {'mythic': {'health': 5, 'physical_damage': 1100, 'magic_damage': 50.5,
                                  'boss_health': 125, 'boss_physical_damage': 150, 'boss_magic_damage': 50}},
                      {'heroic': {'trash_spell_cap': 0}, 'mythic': {'trash_spell_cap': 600,
                                                                    'apply_to_mythic_plus': False}},
                      {'mythic': {'boss_spell_health_scaling': False}}):
            scenario = copy.deepcopy(self.scenario)
            scenario['dungeon_difficulty'] = value
            self.assertIs(run.validate(scenario), scenario)
        for value, error in (({}, 'dungeon_difficulty'), ({'heroic': 150}, 'dungeon_difficulty.heroic'),
                             ({'normal': {}}, 'dungeon_difficulty'),
                             ({'heroic': {'armor': 100}}, 'dungeon_difficulty.heroic'),
                             ({'heroic': {'apply_to_mythic_plus': True}}, 'dungeon_difficulty.heroic'),
                             ({'mythic': {'apply_to_mythic_plus': 1}}, 'apply_to_mythic_plus must be boolean'),
                             ({'heroic': {'boss_spell_health_scaling': True}}, 'dungeon_difficulty.heroic'),
                             ({'mythic': {'boss_spell_health_scaling': 0}},
                              'boss_spell_health_scaling must be boolean'),
                             ({'heroic': {'trash_spell_cap': -1}}, 'heroic.trash_spell_cap: value is too small'),
                             ({'mythic': {'trash_spell_cap': True}}, 'mythic.trash_spell_cap: expected a finite'),
                             ({'heroic': {'health': 4}}, 'dungeon_difficulty.heroic.health: value is too small'),
                             ({'heroic': {'boss_health': 4}}, 'heroic.boss_health: value is too small'),
                             ({'mythic': {'magic_damage': 1101}}, 'mythic.magic_damage: value is too large'),
                             ({'mythic': {'boss_physical_damage': 1101}}, 'boss_physical_damage: value is too large'),
                             ({'heroic': {'physical_damage': '200'}}, 'physical_damage: expected a finite number'),
                             ({'heroic': {'boss_magic_damage': True}}, 'boss_magic_damage: expected a finite number'),
                             ({'mythic': {'health': True}}, 'health: expected a finite number')):
            scenario = copy.deepcopy(self.scenario)
            scenario['dungeon_difficulty'] = value
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, error):
                run.validate(scenario)

    def test_dungeon_difficulty_accepts_per_map_overrides(self):
        for value in ({'heroic': {'maps': {}}}, {'mythic': {'maps': {'34': {}}}},
                      {'heroic': {'health': 120, 'maps': {'34': {'health': 150, 'physical_damage': 200,
                                                                  'magic_damage': 50.5, 'boss_health': 125,
                                                                  'boss_physical_damage': 300,
                                                                  'boss_magic_damage': 25},
                                                          '4294967295': {'health': 5}}},
                       'mythic': {'maps': {'36': {'physical_damage': 400, 'boss_physical_damage': 200}}}}):
            scenario = copy.deepcopy(self.scenario)
            scenario['dungeon_difficulty'] = value
            self.assertIs(run.validate(scenario), scenario)
        for value, error in (({'heroic': {'maps': []}}, 'heroic.maps: expected an object'),
                             ({'mythic': {'maps': {'Stockade': {}}}}, 'mythic.maps.Stockade: the key must be a map id'),
                             ({'heroic': {'maps': {'0': {}}}}, 'heroic.maps.0: the key must be a map id'),
                             ({'mythic': {'maps': {'-34': {}}}}, 'mythic.maps.-34: the key must be a map id'),
                             ({'heroic': {'maps': {'4294967296': {}}}}, 'the key must be a map id'),
                             ({'mythic': {'maps': {'34': 150}}}, 'mythic.maps.34: expected an object'),
                             ({'heroic': {'maps': {'34': {'armor': 100}}}}, 'heroic.maps.34: unknown fields'),
                             ({'mythic': {'maps': {'34': {'health': 4}}}}, 'maps.34.health: value is too small'),
                             ({'heroic': {'maps': {'34': {'boss_health': 4}}}},
                              'maps.34.boss_health: value is too small'),
                             ({'heroic': {'maps': {'34': {'magic_damage': 1101}}}}, 'maps.34.magic_damage: value is'),
                             ({'mythic': {'maps': {'34': {'boss_physical_damage': 1101}}}},
                              'maps.34.boss_physical_damage: value is too large'),
                             ({'heroic': {'maps': {'34': {'boss_magic_damage': '50'}}}},
                              'maps.34.boss_magic_damage: expected a finite'),
                             ({'mythic': {'maps': {'34': {'health': '150'}}}}, 'maps.34.health: expected a finite')):
            scenario = copy.deepcopy(self.scenario)
            scenario['dungeon_difficulty'] = value
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, error):
                run.validate(scenario)

    def test_bind_nearby_registers_actor_and_checks_radius(self):
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'] = [
            {'action': 'bind_nearby', 'actor': 'caster', 'entry': 1706, 'as': 'mob', 'radius': 30},
            {'action': 'assert', 'actor': 'mob', 'metric': 'max_health', 'equals': 63512},
        ]
        self.assertIs(run.validate(scenario), scenario)
        for step, error in (({'action': 'bind_nearby', 'actor': 'caster', 'entry': 1706, 'as': 'caster'},
                             'duplicate'),
                            ({'action': 'bind_nearby', 'actor': 'caster', 'entry': 1706, 'as': 'm', 'radius': 0},
                             'radius must be positive')):
            invalid = copy.deepcopy(self.scenario)
            invalid['steps'] = [step]
            with self.subTest(step=step), self.assertRaisesRegex(ValueError, error):
                run.validate(invalid)

    def test_vanity_ownership_needs_unlock_all_and_accepts_starter_item_ids(self):
        for value in ({'unlock_all': False}, {'unlock_all': True, 'starter_items': []},
                      {'unlock_all': False, 'starter_items': [98457, 134987]}):
            scenario = copy.deepcopy(self.scenario)
            scenario['vanity_ownership'] = value
            self.assertIs(run.validate(scenario), scenario)
        for value, error in (({}, 'vanity_ownership'), ({'unlock_all': 0}, 'unlock_all must be boolean'),
                             ({'unlock_all': False, 'starter_items': 98457}, 'starter_items must be a list'),
                             ({'unlock_all': False, 'starter_items': [0]}, 'vanity_ownership.starter_items'),
                             ({'unlock_all': False, 'starter_items': ['98457']}, 'vanity_ownership.starter_items'),
                             ({'unlock_all': False, 'extra': 1}, 'vanity_ownership')):
            scenario = copy.deepcopy(self.scenario)
            scenario['vanity_ownership'] = value
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, error):
                run.validate(scenario)

    def test_two_side_accepts_boolean_trade_mail_and_auction(self):
        for value in ({}, {'trade': True}, {'trade': False, 'mail': True}, {'auction': True}):
            scenario = copy.deepcopy(self.scenario)
            scenario['two_side'] = value
            self.assertIs(run.validate(scenario), scenario)
        for value, error in ((True, 'two_side: expected an object'), ({'trade': 1}, 'two_side.trade must be boolean'),
                             ({'mail': 'true'}, 'two_side.mail must be boolean'),
                             ({'auction': 1}, 'two_side.auction must be boolean'), ({'bank': True}, 'two_side')):
            scenario = copy.deepcopy(self.scenario)
            scenario['two_side'] = value
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, error):
                run.validate(scenario)

    def test_battleground_rank_catch_up_accepts_boolean_directions(self):
        for value in ({}, {'raise_below_top': True}, {'lower_above_top': True},
                      {'raise_below_top': True, 'lower_above_top': False}):
            scenario = copy.deepcopy(self.scenario)
            scenario['battleground_rank_catch_up'] = value
            self.assertIs(run.validate(scenario), scenario)
        for value, error in ((True, 'battleground_rank_catch_up: expected an object'),
                             ({'raise_below_top': 1}, 'battleground_rank_catch_up.raise_below_top must be boolean'),
                             ({'lower_above_top': 'true'},
                              'battleground_rank_catch_up.lower_above_top must be boolean'),
                             ({'enable': True}, 'battleground_rank_catch_up: unknown fields')):
            scenario = copy.deepcopy(self.scenario)
            scenario['battleground_rank_catch_up'] = value
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, error):
                run.validate(scenario)

    def test_battleground_class_tuning_follow_lift_accepts_booleans(self):
        for value in (True, False):
            scenario = copy.deepcopy(self.scenario)
            scenario['battleground_class_tuning_follow_lift'] = value
            self.assertIs(run.validate(scenario), scenario)
        for value in (1, 'true', {}):
            scenario = copy.deepcopy(self.scenario)
            scenario['battleground_class_tuning_follow_lift'] = value
            with self.subTest(value=value), self.assertRaisesRegex(
                    ValueError, 'battleground_class_tuning_follow_lift must be boolean'):
                run.validate(scenario)

    def test_class_tuning_overrides_accepts_string_maps(self):
        scenario = copy.deepcopy(self.scenario)
        scenario['class_tuning_overrides'] = {
            'ClassTuning.Tinker.Demolition.PvEDamage': '0:40',
            'ClassTuning.SunCleric.Class.HealingDone': '15',
        }
        self.assertIs(run.validate(scenario), scenario)
        for value, error in (({}, 'class_tuning_overrides must be a non-empty object'),
                             ([], 'class_tuning_overrides must be a non-empty object'),
                             ({'Wrong.Key': '10'}, 'class_tuning_overrides keys must start with ClassTuning.'),
                             ({'ClassTuning.Tinker.Class.PvEDamage': 10},
                              r'class_tuning_overrides\.ClassTuning\.Tinker\.Class\.PvEDamage must be string')):
            bad = copy.deepcopy(self.scenario)
            bad['class_tuning_overrides'] = value
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, error):
                run.validate(bad)

    def test_battleground_stat_term_parity_accepts_booleans(self):
        for value in (True, False):
            scenario = copy.deepcopy(self.scenario)
            scenario['battleground_stat_term_parity'] = value
            self.assertIs(run.validate(scenario), scenario)
        for value in (1, 'true', {}):
            scenario = copy.deepcopy(self.scenario)
            scenario['battleground_stat_term_parity'] = value
            with self.subTest(value=value), self.assertRaisesRegex(
                    ValueError, 'battleground_stat_term_parity must be boolean'):
                run.validate(scenario)

    def test_guild_fixture_and_raid_group_take_players(self):
        scenario = copy.deepcopy(self.scenario)
        scenario['players'].append({'id': 'mate', 'race': 1, 'class': 1, 'level': 20})
        scenario['steps'][:0] = [{'action': 'group', 'actor': 'caster', 'target': 'mate', 'raid': True},
                                 {'action': 'guild', 'actor': 'caster', 'members': ['mate'], 'name': 'Testguild'}]
        self.assertIs(run.validate(scenario), scenario)
        for index, change, error in ((0, {'raid': 'yes'}, 'raid must be boolean'),
                                     (1, {'actor': 'target'}, 'guild needs a player leader'),
                                     (1, {'members': []}, 'guild members must be other players'),
                                     (1, {'members': ['caster']}, 'guild members must be other players'),
                                     (1, {'members': ['target']}, 'guild members must be other players'),
                                     (1, {'name': 'Bad1'}, 'guild name must be 1 to 24 letters')):
            bad = copy.deepcopy(scenario)
            bad['steps'][index].update(change)
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, error):
                run.validate(bad)

    def test_group_keeps_its_loot_checks_and_ignore_takes_another_player(self):
        scenario = copy.deepcopy(self.scenario)
        scenario['players'].append({'id': 'mate', 'race': 1, 'class': 1, 'level': 20})
        group = {'action': 'group', 'actor': 'caster', 'target': 'mate', 'loot_method': 2, 'master_looter': 'caster'}
        ignore = {'action': 'ignore', 'actor': 'caster', 'target': 'mate'}
        scenario['steps'][:0] = [group, ignore]
        self.assertIs(run.validate(scenario), scenario)
        for index, change, error in ((0, {'loot_method': 99}, 'loot_method'),
                                     (0, {'master_looter': 'mate', 'loot_method': None}, 'master looter'),
                                     (1, {'target': 'caster'}, 'ignore needs another player'),
                                     (1, {'target': 'target'}, 'ignore needs another player')):
            bad = copy.deepcopy(scenario)
            bad['steps'][index].update(change)
            bad['steps'][index] = {key: value for key, value in bad['steps'][index].items() if value is not None}
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, error):
                run.validate(bad)

    def test_server_packet_u16_takes_a_row(self):
        step = {'action': 'assert', 'actor': 'caster', 'metric': 'server_packet_u16', 'opcode': 2297, 'offset': 4,
                'row': 1, 'equals': 3000}
        self.assert_step_validates(step)
        self.assert_step_rejected({**step, 'row': -1})
        self.assert_step_rejected({**step, 'metric': 'server_packet_guid_of', 'target': 'caster'})

    def test_chat_log_cleanup_takes_a_day_count(self):
        step = {'action': 'chat_log_cleanup', 'actor': 'caster', 'days_ahead': 3650}
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].insert(0, step)
        self.assertIs(run.validate(scenario), scenario)
        for change in ({'days_ahead': -1}, {'days_ahead': 3651}, {'days_ahead': '31'}, {'days_ahead': 1.5}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].insert(0, {**step, **change})
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, 'days_ahead'):
                run.validate(scenario)
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].insert(0, {'action': 'chat_log_cleanup', 'actor': 'caster'})
        with self.assertRaises(ValueError):
            run.validate(scenario)

    def test_chat_log_flood_fields(self):
        scenario = copy.deepcopy(self.scenario)
        scenario['chat_log'] = True
        scenario['chat_log_max_pending'] = 3
        scenario['steps'][:0] = [
            {'action': 'whisper', 'actor': 'caster', 'to': 'Caster', 'text': 'x', 'repeat': 5},
            {'action': 'chat_log_cleanup', 'actor': 'caster', 'days_ahead': 31, 'background': True},
            {'action': 'assert', 'actor': 'caster', 'metric': 'chat_log_dropped', 'equals': 2}]
        self.assertIs(run.validate(scenario), scenario)
        for change, error in ((lambda s: s.update(chat_log_max_pending=0), 'chat_log_max_pending'),
                              (lambda s: s.pop('chat_log'), 'chat_log_max_pending needs chat_log'),
                              (lambda s: s['steps'][0].update(repeat=101), 'repeat'),
                              (lambda s: s['steps'][1].update(background=1), 'background must be boolean'),
                              (lambda s: (s.pop('chat_log'), s.pop('chat_log_max_pending')),
                               'chat_log_dropped needs chat_log')):
            bad = copy.deepcopy(scenario)
            change(bad)
            with self.subTest(error=error), self.assertRaisesRegex(ValueError, error):
                run.validate(bad)

    def test_chat_log_rows_takes_a_type_and_filters(self):
        rows = {'action': 'assert', 'actor': 'caster', 'metric': 'chat_log_rows', 'chat_type': 'whisper',
                'chat_text': "it's me", 'chat_target': 'caster', 'chat_channel': 'World', 'chat_subject': 'Hello',
                'chat_has_position': True, 'chat_has_group': False, 'chat_has_guild': False, 'chat_has_mail_id': False,
                'chat_emote': 77, 'chat_name': 'Caster', 'chat_target_name': 'Abcdefghijkl Mnopqrstuvwx', 'equals': 1}
        scenario = copy.deepcopy(self.scenario)
        scenario['chat_log'] = True
        scenario['steps'].insert(0, rows)
        self.assertIs(run.validate(scenario), scenario)
        for change, error in (({'chat_type': 'gossip'}, 'unknown chat_type'),
                              ({'chat_type': None}, 'chat_type belongs to chat_log_rows'),
                              ({'metric': 'item_count'}, 'chat_type belongs to chat_log_rows'),
                              ({'actor': 'target'}, 'chat_log_rows needs a player'),
                              ({'chat_target': 'target'}, 'chat_target must name a player'),
                              ({'chat_text': 5}, 'chat_text must be a string'),
                              ({'chat_name': 5}, 'chat_name must be a string'),
                              ({'chat_target_name': ['x']}, 'chat_target_name must be a string'),
                              ({'chat_has_position': 1}, 'chat_has_position must be boolean'),
                              ({'chat_emote': -1}, 'chat_emote')):
            step = {key: value for key, value in {**rows, **change}.items() if value is not None}
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].insert(0, step)
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, error):
                run.validate(scenario)
        for value in ('yes', 1):
            scenario = copy.deepcopy(self.scenario)
            scenario['chat_log'] = value
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, 'chat_log must be boolean'):
                run.validate(scenario)

    def test_economy_log_rows_takes_an_event_and_typed_filters(self):
        rows = {'action': 'assert', 'actor': 'caster', 'metric': 'economy_log_rows', 'economy_event': 'vendor_buy',
                'item': 159, 'economy_count': 5, 'economy_gold': -25, 'economy_tokens': -300, 'economy_cost_item': 1297307,
                'economy_cost_count': 500, 'economy_source': 900008, 'economy_save': False, 'economy_other': 'caster',
                'economy_other_account': 'caster', 'economy_item_of': 159, 'equals': 1}
        scenario = copy.deepcopy(self.scenario)
        scenario['economy_log'] = True
        scenario['steps'].insert(0, rows)
        self.assertIs(run.validate(scenario), scenario)
        for change, error in (({'economy_event': 'gold_farm'}, 'unknown economy_event'),
                              ({'economy_event': None}, 'economy_event belongs to economy_log_rows'),
                              ({'metric': 'item_count'}, 'economy_event belongs to economy_log_rows'),
                              ({'economy_save': 1}, 'economy_save must be boolean'),
                              ({'economy_count': -1}, 'economy_count'),
                              ({'economy_source': 2**32}, 'economy_source'),
                              ({'economy_gold': 2**63}, 'economy_gold'),
                              ({'actor': 'target'}, 'economy_log_rows needs a player'),
                              ({'economy_other': 'target'}, 'economy_other must name a player'),
                              ({'economy_other_account': 'nobody'}, 'economy_other_account must name a player'),
                              ({'economy_item_of': 0}, 'economy_item_of')):
            step = {key: value for key, value in {**rows, **change}.items() if value is not None}
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].insert(0, step)
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, error):
                run.validate(scenario)
        for value in ('yes', 1):
            scenario = copy.deepcopy(self.scenario)
            scenario['economy_log'] = value
            with self.subTest(economy_log=value), self.assertRaisesRegex(ValueError, 'economy_log must be boolean'):
                run.validate(scenario)

    def test_economy_log_rows_takes_store_buy_and_a_token_minimum(self):
        rows = {'action': 'assert', 'actor': 'caster', 'metric': 'economy_log_rows', 'economy_event': 'store_buy',
                'economy_min_tokens': 300, 'equals': 1}
        scenario = copy.deepcopy(self.scenario)
        scenario['economy_log'] = True
        scenario['steps'].insert(0, rows)
        self.assertIs(run.validate(scenario), scenario)
        for change, error in (({'economy_min_tokens': 2**63}, 'economy_min_tokens'),
                              ({'economy_min_tokens': 1.5}, 'economy_min_tokens'),
                              ({'metric': 'item_count', 'economy_event': None}, 'economy fields belong to economy_log_rows')):
            step = {key: value for key, value in {**rows, **change}.items() if value is not None}
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].insert(0, step)
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, error):
                run.validate(scenario)

    def test_economy_log_queued_counts_a_players_waiting_rows(self):
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].insert(0, {'action': 'assert', 'actor': 'caster', 'metric': 'economy_log_queued', 'equals': 0})
        self.assertIs(run.validate(scenario), scenario)
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].insert(0, {'action': 'assert', 'actor': 'target', 'metric': 'economy_log_queued', 'equals': 0})
        with self.assertRaisesRegex(ValueError, 'economy_log_queued needs a player'):
            run.validate(scenario)

    def test_economy_log_cleanup_takes_a_day_count(self):
        step = {'action': 'economy_log_cleanup', 'actor': 'caster', 'days_ahead': 91}
        for days in (91, 3650):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].insert(0, {**step, 'days_ahead': days})
            self.assertIs(run.validate(scenario), scenario)
        for change, error in (({'days_ahead': -1}, 'days_ahead'), ({'days_ahead': 3651}, 'days_ahead'),
                              ({'days_ahead': '91'}, 'days_ahead')):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].insert(0, {**step, **change})
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, error):
                run.validate(scenario)
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].insert(0, {'action': 'economy_log_cleanup', 'actor': 'caster'})
        with self.assertRaises(ValueError):
            run.validate(scenario)

    def test_economy_log_keep_days_takes_a_day_count_in_an_economy_log_case(self):
        step = {'action': 'economy_log_keep_days', 'actor': 'caster', 'days': 180}
        for days in (0, 180, 3650):
            scenario = copy.deepcopy(self.scenario)
            scenario['economy_log'] = True
            scenario['steps'].insert(0, {**step, 'days': days})
            self.assertIs(run.validate(scenario), scenario)
        for change, error in (({'days': -1}, 'days'), ({'days': 3651}, 'days'), ({'days': '180'}, 'days')):
            scenario = copy.deepcopy(self.scenario)
            scenario['economy_log'] = True
            scenario['steps'].insert(0, {**step, **change})
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, error):
                run.validate(scenario)
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].insert(0, step)
        with self.assertRaisesRegex(ValueError, 'needs "economy_log": true'):
            run.validate(scenario)

    def test_auction_id_is_a_packet_field_naming_an_item_entry(self):
        packet = {'action': 'client_packet', 'actor': 'caster', 'opcode': 599,
                  'fields': [{'actor_guid': 'target'}, {'auction_id': 765}]}
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].insert(0, packet)
        self.assertIs(run.validate(scenario), scenario)
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].insert(0, {**packet, 'fields': [{'auction_id': 2**32}]})
        with self.assertRaises(ValueError):
            run.validate(scenario)

    def test_money_mail_id_is_a_packet_field_naming_a_copper_amount(self):
        packet = {'action': 'client_packet', 'actor': 'caster', 'opcode': 581,
                  'fields': [{'gameobject_guid': 142119}, {'money_mail_id': 50}]}
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].insert(0, packet)
        self.assertIs(run.validate(scenario), scenario)
        for value in (0, 2**32, '50'):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].insert(0, {**packet, 'fields': [{'money_mail_id': value}]})
            with self.subTest(value=value), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_quest_log_size_accepts_the_native_and_extended_range(self):
        for value in (25, 40, 64):
            scenario = copy.deepcopy(self.scenario)
            scenario['quest_log_size'] = value
            self.assertIs(run.validate(scenario), scenario)
        for value in (24, 65, '30', True):
            scenario = copy.deepcopy(self.scenario)
            scenario['quest_log_size'] = value
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, 'quest_log_size'):
                run.validate(scenario)

    def test_max_player_level_accepts_the_level_range(self):
        for value in (1, 60, 80, 255):
            scenario = copy.deepcopy(self.scenario)
            scenario['max_player_level'] = value
            self.assertIs(run.validate(scenario), scenario)
        for value in (0, 256, '60', True):
            scenario = copy.deepcopy(self.scenario)
            scenario['max_player_level'] = value
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, 'max_player_level'):
                run.validate(scenario)

    def test_lfg_mail_item_on_full_inventory_accepts_modes(self):
        for value in (0, 1, 2):
            scenario = copy.deepcopy(self.scenario)
            scenario['lfg_mail_item_on_full_inventory'] = value
            self.assertIs(run.validate(scenario), scenario)
        for value in (-1, 3, '2', True):
            scenario = copy.deepcopy(self.scenario)
            scenario['lfg_mail_item_on_full_inventory'] = value
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, 'lfg_mail_item_on_full_inventory'):
                run.validate(scenario)

    def test_quest_abandon_takes_a_quest_and_an_optional_log_slot(self):
        for step in ({'action': 'quest_abandon', 'actor': 'caster', 'quest': 7},
                     {'action': 'quest_abandon', 'actor': 'caster', 'quest': 7, 'slot': 63}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].insert(0, step)
            self.assertIs(run.validate(scenario), scenario)
        for step, error in (({'action': 'quest_abandon', 'actor': 'caster', 'quest': 7, 'slot': 64}, r'\.slot'),
                            ({'action': 'quest_abandon', 'actor': 'caster'}, 'step 0')):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].insert(0, step)
            with self.subTest(step=step), self.assertRaisesRegex(ValueError, error):
                run.validate(scenario)

    def test_quest_log_metrics_need_a_quest(self):
        for metric in ('quest_log_slot', 'quest_log_client_slot', 'quest_log_client_count'):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].insert(0, {'action': 'assert', 'actor': 'caster', 'metric': metric, 'quest': 7,
                                         'equals': 0})
            self.assertIs(run.validate(scenario), scenario)
            scenario['steps'][0].pop('quest')
            with self.subTest(metric=metric), self.assertRaisesRegex(ValueError, 'quest'):
                run.validate(scenario)
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].insert(0, {'action': 'assert', 'actor': 'caster', 'metric': 'quest_log_has_room',
                                     'equals': 1})
        self.assertIs(run.validate(scenario), scenario)

    def test_addon_message_needs_a_prefix_without_tabs(self):
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].insert(0, {'action': 'addon_message', 'actor': 'caster', 'prefix': 'COAQLOG',
                                     'text': 'LIST'})
        self.assertIs(run.validate(scenario), scenario)
        for prefix in ('', 'CO\tA', 7):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].insert(0, {'action': 'addon_message', 'actor': 'caster', 'prefix': prefix,
                                         'text': 'LIST'})
            with self.subTest(prefix=prefix), self.assertRaisesRegex(ValueError, 'addon_message'):
                run.validate(scenario)

    def test_whisper_contains_needs_text(self):
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].insert(0, {'action': 'assert', 'actor': 'caster', 'metric': 'whisper_contains',
                                     'text': 'COAQLOG', 'equals': 1})
        self.assertIs(run.validate(scenario), scenario)
        scenario['steps'][0]['text'] = ' '
        with self.assertRaisesRegex(ValueError, 'metric needs the text'):
            run.validate(scenario)

    def test_console_restore_is_one_command(self):
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].insert(0, {'action': 'console', 'command': 'raidphase set 2', 'restore': 'raidphase clear'})
        self.assertIs(run.validate(scenario), scenario)
        for restore in ('', ' ', 'raidphase clear\nserver shutdown 1', 7):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].insert(0, {'action': 'console', 'command': 'raidphase set 2', 'restore': restore})
            with self.subTest(restore=restore), self.assertRaisesRegex(ValueError, 'one restore command'):
                run.validate(scenario)
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].insert(0, {'action': 'command', 'actor': 'caster', 'command': '.gps', 'restore': '.gps'})
        with self.assertRaisesRegex(ValueError, 'step 0'):
            run.validate(scenario)

    def test_game_event_needs_an_event_id_and_a_boolean_state(self):
        for step in ({'action': 'game_event', 'event': 12, 'active': True},
                     {'action': 'game_event', 'event': 12, 'active': False}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].insert(0, step)
            self.assertIs(run.validate(scenario), scenario)
        for step, error in (({'action': 'game_event', 'event': 12, 'active': 1}, 'active must be boolean'),
                            ({'action': 'game_event', 'event': 0, 'active': True}, r'\.event'),
                            ({'action': 'game_event', 'event': 12}, 'step 0')):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].insert(0, step)
            with self.subTest(step=step), self.assertRaisesRegex(ValueError, error):
                run.validate(scenario)

    def test_system_mail_needs_a_known_kind_and_an_item(self):
        for kind in ('postmaster', 'reward', 'recovery', 'refund', 'server', 'self'):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].insert(0, {'action': 'system_mail', 'actor': 'caster', 'item': 6948, 'kind': kind})
            self.assertIs(run.validate(scenario), scenario)
        for step, error in (({'action': 'system_mail', 'actor': 'caster', 'item': 6948, 'kind': 'gm'}, 'kind'),
                            ({'action': 'system_mail', 'actor': 'caster', 'item': 0, 'kind': 'reward'}, r'\.item')):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].insert(0, step)
            with self.subTest(step=step), self.assertRaisesRegex(ValueError, error):
                run.validate(scenario)

    def test_hour_timezone_is_a_posix_offset_placing_local_time_at_the_start_of_that_hour(self):
        for utc_hour, hour, expected in ((10, 12, 'UTC-01:01'), (23, 0, 'UTC-00:01'), (1, 23, 'UTC+02:59'),
                                         (12, 0, 'UTC-11:01'), (12, 23, 'UTC-10:01'), (5, 5, 'UTC+00:59'),
                                         (0, 12, 'UTC-11:01'), (22, 12, 'UTC+10:59'), (18, 6, 'UTC-11:01')):
            now = datetime(2026, 9, 24, utc_hour, 59, 30, tzinfo=timezone.utc)
            with self.subTest(utc_hour=utc_hour, hour=hour):
                zone = run.hour_timezone(hour, now)
                self.assertEqual(zone, expected)
                west = (1 if zone[3] == '+' else -1) * (int(zone[4:6]) * 60 + int(zone[7:9]))
                self.assertEqual((utc_hour * 60 + 59 - west) % (24 * 60), hour * 60)
        moscow = datetime(2026, 9, 25, 1, 0, tzinfo=timezone(timedelta(hours=3)))
        self.assertEqual(run.hour_timezone(12, moscow), 'UTC+10:00')
        with patch.object(run, 'utc_now', return_value=datetime(2026, 9, 24, 3, 0, tzinfo=timezone.utc)):
            self.assertEqual(run.scenario_timezone({**self.scenario, 'hour': 0}), {'TZ': 'UTC+03:00'})
        self.assertEqual(run.scenario_timezone(self.scenario), {})

    @unittest.skipIf(os.name == 'nt', 'POSIX TZ strings are checked through the C library of a child process')
    def test_hour_timezone_starts_that_local_hour_in_a_child_process(self):
        for utc_hour, minute, hour in ((10, 30, 12), (22, 59, 12), (23, 59, 0), (1, 0, 23), (12, 1, 0), (6, 45, 18)):
            now = datetime(2026, 9, 24, utc_hour, minute, 30, tzinfo=timezone.utc)
            with self.subTest(utc_hour=utc_hour, minute=minute, hour=hour):
                local = subprocess.run(
                    [sys.executable, '-c', f'import time; print(time.localtime({int(now.timestamp())})[3:5])'],
                    env={**os.environ, 'TZ': run.hour_timezone(hour, now)}, capture_output=True, text=True,
                    check=True)
                self.assertEqual(local.stdout.strip(), f'({hour}, 0)')

    def test_spell_damage_observation_filters(self):
        step = {'action': 'assert', 'actor': 'caster', 'metric': 'spell_damage_count',
                'spell': 116, 'target': 'target', 'pet': True, 'critical': False, 'equals': 0}
        self.scenario['steps'].append(step)
        self.assertIs(run.validate(self.scenario), self.scenario)
        for change in ({'pet': 1}, {'critical': 'false'}, {'actor': 'target'}, {'spell': None},
                       {'metric': 'health'}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'][-1].update(change)
            with self.subTest(change=change), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_ratio_can_compare_different_numeric_metrics(self):
        self.scenario['steps'].extend([
            {'action': 'snapshot', 'actor': 'caster', 'metric': 'spell_damage_total', 'spell': 116,
             'target': 'target', 'save_as': 'damage'},
            {'action': 'assert', 'actor': 'caster', 'metric': 'spell_heal_total', 'spell': 116,
             'target': 'caster', 'ratio_to': 'damage', 'equals': 1},
        ])
        self.assertIs(run.validate(self.scenario), self.scenario)

    def test_completed_cast_and_packet_count_metrics(self):
        for metric, actor, extra in [('spell_cast_count', 'caster', {}),
                                     ('spell_cast_count', 'target', {}),
                                     ('spell_go_count', 'caster', {}),
                                     ('spell_go_count', 'caster', {'pet': True}),
                                     ('spell_go_count', 'caster', {'caster': 'caster'}),
                                     ('spell_go_count', 'caster', {'caster': 'target'}),
                                     ('spell_go_count', 'caster', {'entry': 50587}),
                                     ('spell_damage_count', 'caster', {'caster': 'target'}),
                                     ('spell_damage_total', 'caster', {'caster': 'target', 'critical': False})]:
            with self.subTest(metric=metric, actor=actor, extra=extra):
                scenario = copy.deepcopy(self.scenario)
                scenario['steps'].append({'action': 'assert', 'actor': actor, 'metric': metric,
                                          'spell': 116, 'equals': 0, **extra})
                self.assertIs(run.validate(scenario), scenario)
                del scenario['steps'][-1]['spell']
                with self.assertRaises(ValueError):
                    run.validate(scenario)
        for metric, actor, extra in [('spell_go_count', 'target', {}),
                                     ('spell_cast_count', 'caster', {'pet': True}),
                                     ('spell_go_count', 'caster', {'pet': 1}),
                                     ('spell_go_count', 'caster', {'entry': 0}),
                                     ('spell_go_count', 'caster', {'caster': 'missing'}),
                                     ('spell_go_count', 'caster', {'caster': 'target', 'pet': True}),
                                     ('spell_go_count', 'caster', {'caster': 'target', 'pet': False}),
                                     ('spell_go_count', 'caster', {'caster': 'target', 'entry': 50587}),
                                     ('spell_go_count', 'caster', {'entry': 50587, 'pet': True}),
                                     ('spell_damage_count', 'caster', {'caster': 'missing'}),
                                     ('spell_damage_count', 'caster', {'caster': 'target', 'pet': False}),
                                     ('spell_damage_total', 'caster', {'caster': 'target', 'entry': 50587})]:
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': actor, 'metric': metric,
                                      'spell': 116, 'equals': 0, **extra})
            with self.subTest(metric=metric, actor=actor, extra=extra), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_native_relog_and_slot_observations(self):
        for step in [
            {'action': 'relog', 'actor': 'caster'},
            {'action': 'relog', 'actor': 'caster', 'race': 11},
            {'action': 'assert', 'actor': 'caster', 'metric': 'race', 'equals': 11},
            {'action': 'assert', 'actor': 'caster', 'metric': 'pet_native_display', 'equals': 173031},
            {'action': 'assert', 'actor': 'caster', 'metric': 'action_button_packed', 'button': 143, 'equals': 0},
            {'action': 'assert', 'actor': 'caster', 'metric': 'server_packet_u32', 'opcode': 1829, 'index': 1,
             'equals': 20},
        ]:
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append(step)
            self.assertIs(run.validate(scenario), scenario)
        for step in [
            {'action': 'relog', 'actor': 'target'},
            {'action': 'assert', 'actor': 'caster', 'metric': 'action_button_packed', 'equals': 0},
            {'action': 'assert', 'actor': 'caster', 'metric': 'server_packet_u32', 'opcode': 1829, 'index': -1,
             'equals': 0},
        ]:
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append(step)
            with self.assertRaises(ValueError):
                run.validate(scenario)

    def test_packet_float_observation_fields(self):
        valid = {'action': 'assert', 'actor': 'caster', 'metric': 'server_packet_float',
                 'opcode': 239, 'from_end': True, 'index': 0, 'equals': -8.6}
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append(valid)
        self.assertIs(run.validate(scenario), scenario)
        for changes in [{'opcode': 0}, {'index': -1}, {'from_end': 1}, {'offset': 4}, {'skip_strings': 1}]:
            with self.subTest(changes=changes):
                scenario = copy.deepcopy(self.scenario)
                scenario['steps'].append({**valid, **changes})
                with self.assertRaises(ValueError):
                    run.validate(scenario)
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append({**valid, 'from_end': False, 'offset': 4})
        self.assertIs(run.validate(scenario), scenario)

    def test_pet_aura_fixture(self):
        self.scenario['steps'].append({'action': 'set_aura', 'actor': 'caster',
                                       'spell': 82888, 'stacks': 1, 'pet': True})
        self.assertIs(run.validate(self.scenario), self.scenario)
        self.scenario['steps'][-1]['pet'] = 'true'
        with self.assertRaises(ValueError):
            run.validate(self.scenario)

    def test_aura_effect_amount_fixture(self):
        valid = {'action': 'set_aura', 'actor': 'caster', 'spell': 707852, 'stacks': 1, 'amount': 80}
        for extra in ({}, {'effect': 0}, {'effect': 2, 'amount': -20}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({**valid, **extra})
            with self.subTest(extra=extra):
                self.assertIs(run.validate(scenario), scenario)
        without_amount = {key: value for key, value in valid.items() if key != 'amount'} | {'effect': 0}
        for step in ({**valid, 'stacks': 0}, {**valid, 'effect': 3}, {**valid, 'amount': 1.5},
                     {**valid, 'amount': 2**31}, without_amount):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append(step)
            with self.subTest(step=step), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_cancel_aura_requires_player_and_spell(self):
        self.scenario['steps'].append({'action': 'cancel_aura', 'actor': 'caster', 'spell': 802229})
        self.assertIs(run.validate(self.scenario), self.scenario)
        for change in ({'actor': 'target'}, {'actor': 'absent'}, {'spell': 0}, {'spell': -802229},
                       {'spell': True}, {'spell': 802229.5}, {'pet': True}, {'target': 'caster'}, {'stacks': 0}):
            invalid = copy.deepcopy(self.scenario)
            invalid['steps'][-1].update(change)
            with self.subTest(change=change), self.assertRaises(ValueError):
                run.validate(invalid)
        for field in ('actor', 'spell'):
            invalid = copy.deepcopy(self.scenario)
            del invalid['steps'][-1][field]
            with self.subTest(missing=field), self.assertRaises(ValueError):
                run.validate(invalid)

    def with_encounter(self, *steps):
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'] += [{'action': 'encounter_start', 'actor': 'caster', 'boss_entry': 36, 'radius': 30},
                              *steps]
        return scenario

    def timeline_step(self, **fields):
        return {'action': 'assert', 'actor': 'caster', 'metric': 'timeline_count', 'event': 'cast', 'min': 0,
                **fields}

    def test_encounter_start_requires_actor_and_boss_entry(self):
        scenario = self.with_encounter()
        self.assertIs(run.validate(scenario), scenario)
        del scenario['steps'][-1]['radius']
        self.assertIs(run.validate(scenario), scenario)
        for change in ({'actor': 'target'}, {'actor': 'absent'}, {'boss_entry': 0}, {'boss_entry': -36},
                       {'boss_entry': True}, {'boss_entry': 36.5}, {'radius': 0}, {'radius': 201},
                       {'radius': -5}, {'radius': True}, {'spell': 116}):
            invalid = self.with_encounter()
            invalid['steps'][-1].update(change)
            with self.subTest(change=change), self.assertRaises(ValueError):
                run.validate(invalid)
        for field in ('actor', 'boss_entry'):
            invalid = self.with_encounter()
            del invalid['steps'][-1][field]
            with self.subTest(missing=field), self.assertRaises(ValueError):
                run.validate(invalid)
        twice = self.with_encounter({'action': 'encounter_start', 'actor': 'caster', 'boss_entry': 36})
        with self.assertRaisesRegex(ValueError, 'one encounter_start'):
            run.validate(twice)

    def test_timeline_metrics_require_known_event(self):
        metrics = ('timeline_count', 'timeline_first_ms', 'timeline_interval_min_ms', 'timeline_interval_max_ms',
                   'timeline_interval_median_ms')
        for metric in metrics:
            for event in ('cast', 'aura_applied', 'aura_removed', 'death', 'enter_combat', 'evade', 'spawn',
                          'boss_state', 'aura_stack'):
                scenario = self.with_encounter(self.timeline_step(metric=metric, event=event))
                with self.subTest(metric=metric, event=event):
                    self.assertIs(run.validate(scenario), scenario)
        for change in ({'event': 'heal'}, {'event': ''}, {'event': 1}, {'spell': 0}, {'source_entry': 0},
                       {'source_entry': 'boss'}):
            invalid = self.with_encounter(self.timeline_step(**change))
            with self.subTest(change=change), self.assertRaises(ValueError):
                run.validate(invalid)
        missing = self.with_encounter(self.timeline_step())
        del missing['steps'][-1]['event']
        with self.assertRaisesRegex(ValueError, 'event'):
            run.validate(missing)
        before = copy.deepcopy(self.scenario)
        before['steps'].append(self.timeline_step())
        with self.assertRaisesRegex(ValueError, 'encounter_start'):
            run.validate(before)
        other = self.with_encounter({'action': 'assert', 'actor': 'caster', 'metric': 'health', 'event': 'cast',
                                     'min': 0})
        with self.assertRaisesRegex(ValueError, 'timeline'):
            run.validate(other)
        ordered = self.with_encounter(
            {'action': 'snapshot', 'actor': 'caster', 'metric': 'timeline_first_ms', 'event': 'spawn',
             'save_as': 'first_spawn'},
            self.timeline_step(metric='timeline_first_ms', event='cast', relative_to='first_spawn'))
        self.assertIs(run.validate(ordered), ordered)

    def test_timeline_state_only_with_boss_state(self):
        for state in ('NOT_STARTED', 'IN_PROGRESS', 'FAIL', 'DONE', 'SPECIAL'):
            scenario = self.with_encounter(self.timeline_step(event='boss_state', state=state))
            with self.subTest(state=state):
                self.assertIs(run.validate(scenario), scenario)
        for event, state in (('cast', 'DONE'), ('death', 'DONE'), ('boss_state', 'done'),
                             ('boss_state', 'TO_BE_DECIDED'), ('boss_state', 3)):
            invalid = self.with_encounter(self.timeline_step(event=event, state=state))
            with self.subTest(event=event, state=state), self.assertRaises(ValueError):
                run.validate(invalid)

    def test_timeline_target_actors_must_exist(self):
        for field in ('target_actors', 'exclude_target_actors'):
            for actors in (['caster'], ['target'], ['caster', 'target']):
                scenario = self.with_encounter(self.timeline_step(**{field: actors}))
                with self.subTest(field=field, actors=actors):
                    self.assertIs(run.validate(scenario), scenario)
            for actors in (['absent'], [], 'caster', ['caster', 'caster'], [1]):
                invalid = self.with_encounter(self.timeline_step(**{field: actors}))
                with self.subTest(field=field, actors=actors), self.assertRaises(ValueError):
                    run.validate(invalid)

    def event_time_step(self, **fields):
        scenario = copy.deepcopy(self.scenario)
        step = {'action': 'assert', 'actor': 'caster', 'metric': 'event_interval_median_ms',
                'stream': 'spell_damage', 'spell': 116, 'min': 0, **fields}
        scenario['steps'].append({key: value for key, value in step.items() if value is not None})
        return scenario

    def test_event_time_metrics_read_streams_without_an_encounter(self):
        for metric in sorted(run.EVENT_TIME_METRICS):
            for stream in sorted(run.EVENT_STREAMS):
                spell = None if stream == 'melee_hit' else 116
                scenario = self.event_time_step(metric=metric, stream=stream, spell=spell, since_spell=116)
                with self.subTest(metric=metric, stream=stream):
                    self.assertIs(run.validate(scenario), scenario)
        for fields in ({'target': 'target', 'critical': True}, {'caster': 'caster', 'since_spell': 116},
                       {'stream': 'melee_hit', 'spell': None, 'hand': 1, 'critical': False}):
            scenario = self.event_time_step(**fields)
            with self.subTest(fields=fields):
                self.assertIs(run.validate(scenario), scenario)

    def test_event_time_metrics_refuse_wrong_fields(self):
        for fields in ({'stream': 'spell_cast'}, {'stream': None}, {'spell': None}, {'spell': 0},
                       {'stream': 'melee_hit'}, {'stream': 'melee_hit', 'spell': None, 'target': 'target'},
                       {'stream': 'melee_hit', 'spell': None, 'hand': 2}, {'hand': 0},
                       {'stream': 'spell_energize', 'critical': True}, {'critical': 1}, {'target': 'absent'},
                       {'caster': 'absent'}, {'since_spell': 0}, {'metric': 'event_first_ms'},
                       {'actor': 'target'}, {'pet': True}, {'event': 'cast'}):
            invalid = self.event_time_step(**fields)
            with self.subTest(fields=fields), self.assertRaises(ValueError):
                run.validate(invalid)
        for field, value in (('stream', 'spell_damage'), ('since_spell', 116)):
            other = copy.deepcopy(self.scenario)
            other['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'spell_damage_count',
                                   'spell': 116, field: value, 'min': 0})
            with self.subTest(field=field), self.assertRaisesRegex(ValueError, 'event time metrics'):
                run.validate(other)

    def test_set_health_pct_requires_actor_and_one_target(self):
        base = {'action': 'set_health_pct', 'actor': 'caster', 'pct': 50}
        for extra in ({'target': 'target'}, {'entry': 36}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({**base, **extra})
            with self.subTest(extra=extra):
                self.assertIs(run.validate(scenario), scenario)
        for step in ({**base}, {**base, 'target': 'target', 'entry': 36}, {'action': 'set_health_pct', 'pct': 50,
                     'target': 'target'}, {**base, 'target': 'absent'}, {**base, 'actor': 'target', 'entry': 36}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append(step)
            with self.subTest(step=step), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_set_health_pct_range(self):
        for pct, valid in ((0, False), (100, False), (1, True), (99, True), (50.5, False), ('50', False)):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'set_health_pct', 'actor': 'caster', 'target': 'target', 'pct': pct})
            with self.subTest(pct=pct):
                if valid:
                    self.assertIs(run.validate(scenario), scenario)
                else:
                    with self.assertRaises(ValueError):
                        run.validate(scenario)

    def test_pet_autocast_via(self):
        for via, valid in ((None, True), ('autocast', True), ('set_action', True), ('opcode', False), (1, False)):
            step = {'action': 'pet_autocast', 'actor': 'caster', 'spell': 806016, 'enabled': False}
            if via is not None:
                step['via'] = via
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append(step)
            with self.subTest(via=via):
                if valid:
                    self.assertIs(run.validate(scenario), scenario)
                else:
                    with self.assertRaises(ValueError):
                        run.validate(scenario)

    def with_role(self, **fields):
        scenario = copy.deepcopy(self.scenario)
        scenario['players'][0].update(fields)
        return scenario

    def test_role_requires_known_value(self):
        for fields in ({'role': 'tank'}, {'role': 'tank', 'taunt_spell': 355, 'rotation': [801576]},
                       {'role': 'healer', 'heal_spell': 500143}, {'role': 'melee', 'rotation': [801576]},
                       {'role': 'ranged', 'rotation': [133, 116]}):
            scenario = self.with_role(**fields)
            with self.subTest(fields=fields):
                self.assertIs(run.validate(scenario), scenario)
        for role in ('Tank', 'dps', '', 1, None, ['tank']):
            with self.subTest(role=role), self.assertRaisesRegex(ValueError, 'role'):
                run.validate(self.with_role(role=role))
        for fields in ({'rotation': [801576]}, {'heal_spell': 500143}, {'taunt_spell': 355},
                       {'role': 'melee', 'taunt_spell': 355}, {'role': 'tank', 'heal_spell': 500143},
                       {'role': 'healer', 'heal_spell': 500143, 'rotation': [801576]}, {'role': 'ranged'}):
            with self.subTest(fields=fields), self.assertRaises(ValueError):
                run.validate(self.with_role(**fields))

    def test_rotation_assist_is_a_boolean_opt_in_for_a_role(self):
        for fields in ({'role': 'ranged', 'rotation': [133], 'rotation_assist': True},
                       {'role': 'healer', 'heal_spell': 500143, 'rotation_assist': False}):
            scenario = self.with_role(**fields)
            with self.subTest(fields=fields):
                self.assertIs(run.validate(scenario), scenario)
        for value in (1, 0, 'true', None, [True]):
            with self.subTest(value=value), self.assertRaisesRegex(ValueError, 'rotation_assist'):
                run.validate(self.with_role(role='tank', rotation_assist=value))
        with self.assertRaisesRegex(ValueError, 'need a player role'):
            run.validate(self.with_role(rotation_assist=True))

    def test_healer_requires_heal_spell(self):
        with self.assertRaisesRegex(ValueError, 'heal_spell'):
            run.validate(self.with_role(role='healer'))
        for spell in (0, -1, 2**32, '500143', 1.5, None):
            with self.subTest(spell=spell), self.assertRaisesRegex(ValueError, 'heal_spell'):
                run.validate(self.with_role(role='healer', heal_spell=spell))

    def test_rotation_spells_are_positive_ids(self):
        for rotation in ([0], [-5], [801576, 0], ['801576'], [1.5], [], 801576, [801576, 801576]):
            with self.subTest(rotation=rotation), self.assertRaisesRegex(ValueError, 'rotation'):
                run.validate(self.with_role(role='melee', rotation=rotation))
        for spell in (0, 2**32, '355'):
            with self.subTest(taunt=spell), self.assertRaisesRegex(ValueError, 'taunt_spell'):
                run.validate(self.with_role(role='tank', taunt_spell=spell))

    def test_melee_attacks_taken_needs_a_player(self):
        for extra in ({}, {'target': 'target'}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'melee_attacks_taken',
                                      'equals': 0, **extra})
            with self.subTest(extra=extra):
                self.assertIs(run.validate(scenario), scenario)
        for change in ({'actor': 'target'}, {'target': 'absent'}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'melee_attacks_taken',
                                      'equals': 0, **change})
            with self.subTest(change=change), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_melee_missed_taken_needs_a_player(self):
        for extra in ({}, {'target': 'target'}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'melee_missed_taken',
                                      'equals': 0, **extra})
            with self.subTest(extra=extra):
                self.assertIs(run.validate(scenario), scenario)
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append({'action': 'assert', 'actor': 'target', 'metric': 'melee_missed_taken', 'equals': 0})
        with self.assertRaises(ValueError):
            run.validate(scenario)

    def test_charmed_needs_a_player(self):
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'charmed', 'equals': 0})
        self.assertIs(run.validate(scenario), scenario)
        scenario['steps'][-1]['actor'] = 'target'
        with self.assertRaises(ValueError):
            run.validate(scenario)

    def test_melee_attacks_taken_keeps_one_victim_state(self):
        for extra in ({'victim_state': 3}, {'victim_state': 0, 'target': 'target'}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'melee_attacks_taken',
                                      'min': 0, **extra})
            with self.subTest(extra=extra):
                self.assertIs(run.validate(scenario), scenario)
        for step in ({'metric': 'melee_attacks_taken', 'victim_state': 9},
                     {'metric': 'melee_attacks_taken', 'victim_state': True},
                     {'metric': 'melee_attack_count', 'victim_state': 3}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'min': 0, **step})
            with self.subTest(step=step), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_melee_attack_taken_last_ms_needs_a_player_and_keeps_one_victim_state(self):
        for extra in ({}, {'victim_state': 2}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'melee_attack_taken_last_ms',
                                      'min': 0, **extra})
            with self.subTest(extra=extra):
                self.assertIs(run.validate(scenario), scenario)
        for change in ({'actor': 'target'}, {'victim_state': 9}, {'victim_state': True}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'melee_attack_taken_last_ms',
                                      'min': 0, **change})
            with self.subTest(change=change), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_cancel_mount_requires_player(self):
        self.scenario['steps'].append({'action': 'cancel_mount', 'actor': 'caster'})
        self.assertIs(run.validate(self.scenario), self.scenario)
        for change in ({'actor': 'target'}, {'actor': 'absent'}, {'spell': 801384}):
            invalid = copy.deepcopy(self.scenario)
            invalid['steps'][-1].update(change)
            with self.subTest(change=change), self.assertRaises(ValueError):
                run.validate(invalid)

    def test_stunned_observation_accepts_units(self):
        for actor in ('caster', 'target'):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': actor, 'metric': 'stunned', 'equals': 0})
            with self.subTest(actor=actor):
                self.assertIs(run.validate(scenario), scenario)

    def test_pet_spell_calculations(self):
        for metric in ('spell_effect_value', 'spell_damage_done'):
            with self.subTest(metric=metric):
                scenario = copy.deepcopy(self.scenario)
                scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': metric,
                                          'spell': 116, 'target': 'target', 'pet': True, 'min': 0})
                self.assertIs(run.validate(scenario), scenario)
                for change in ({'pet': 1}, {'actor': 'target'}, {'critical': True}):
                    invalid = copy.deepcopy(scenario)
                    invalid['steps'][-1].update(change)
                    with self.assertRaises(ValueError):
                        run.validate(invalid)

    def test_flat_coefficient_modifier_query(self):
        self.scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'spell_effect_value',
                                      'spell': 630874, 'flat_coefficient_modifier': 20, 'min': 0})
        self.assertIs(run.validate(self.scenario), self.scenario)
        for change in ({'metric': 'spell_modifier', 'op': 24, 'base': 100}, {'pet': True},
                       {'actor': 'target'}, {'flat_coefficient_modifier': True},
                       {'flat_coefficient_modifier': 0.5}, {'flat_coefficient_modifier': 2**31}):
            invalid = copy.deepcopy(self.scenario)
            invalid['steps'][-1].update(change)
            with self.subTest(change=change), self.assertRaises(ValueError):
                run.validate(invalid)

    def test_unlearn_all_specs_fixture(self):
        self.scenario['steps'].append({'action': 'unlearn', 'actor': 'caster',
                                       'spell': 116, 'all_specs': True})
        self.assertIs(run.validate(self.scenario), self.scenario)
        self.scenario['steps'][-1]['all_specs'] = 1
        with self.assertRaises(ValueError):
            run.validate(self.scenario)

    def test_healing_observation_targets(self):
        self.scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'spell_heal_total',
                                       'spell': 997800, 'target': 'caster', 'target_pet': True, 'equals': 0})
        self.assertIs(run.validate(self.scenario), self.scenario)
        for change in ({'target_pet': 1}, {'target': 'target'}, {'metric': 'health'}, {'actor': 'target'}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'][-1].update(change)
            with self.subTest(change=change), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_cast_at_current_pet(self):
        self.scenario['steps'].append({'action': 'cast', 'actor': 'caster', 'spell': 801707, 'target_pet': True})
        self.assertIs(run.validate(self.scenario), self.scenario)
        for change in ({'target_pet': 1}, {'target': 'target'}, {'actor': 'target'}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'][-1].update(change)
            with self.subTest(change=change), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_player_cast_at_another_players_owned_creature(self):
        self.scenario['players'].append({**self.scenario['players'][0], 'id': 'ally'})
        self.scenario['steps'].append({'action': 'cast', 'actor': 'ally', 'spell': 572894,
                                       'target_owner': 'caster', 'target_owned_entry': 50258})
        self.assertIs(run.validate(self.scenario), self.scenario)
        for change in ({'target_owner': 'target'}, {'target_owner': 'nobody'}, {'target': 'caster'},
                       {'target_pet': True}, {'target_owned_entry': 0}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'][-1].update(change)
            with self.subTest(change=change), self.assertRaises(ValueError):
                run.validate(scenario)
        del self.scenario['steps'][-1]['target_owned_entry']
        with self.assertRaises(ValueError):
            run.validate(self.scenario)

    def test_spell_duration_metric_requires_a_spell(self):
        self.scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'spell_duration_ms',
                                       'spell': 116, 'equals': 9000})
        self.assertIs(run.validate(self.scenario), self.scenario)
        del self.scenario['steps'][-1]['spell']
        with self.assertRaisesRegex(ValueError, 'metric needs spell'):
            run.validate(self.scenario)

    def test_owned_creature_school_spell_crit_needs_entry_and_probe_spell(self):
        self.scenario['steps'].append({'action': 'assert', 'actor': 'caster',
                                       'metric': 'owned_creature_school_spell_crit_chance', 'entry': 50073,
                                       'spell': 501978, 'school_mask': 16, 'min': 0, 'max': 100})
        self.assertIs(run.validate(self.scenario), self.scenario)
        for field, message in (('spell', 'metric needs a magic probe spell'), ('entry', 'metric needs creature entry')):
            scenario = copy.deepcopy(self.scenario)
            del scenario['steps'][-1][field]
            with self.subTest(field=field), self.assertRaisesRegex(ValueError, message):
                run.validate(scenario)

    def test_owned_creature_health_modifier_needs_entry_and_part(self):
        self.scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'owned_creature_health_modifier',
                                       'entry': 50073, 'part': 0, 'min': 0, 'max': 100000})
        self.assertIs(run.validate(self.scenario), self.scenario)
        self.scenario['steps'][-1]['part'] = 4
        with self.assertRaises(ValueError):
            run.validate(self.scenario)
        del self.scenario['steps'][-1]['part']
        with self.assertRaisesRegex(ValueError, 'metric needs the health modifier part'):
            run.validate(self.scenario)

    def test_active_power_needs_a_power(self):
        self.scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'active_power', 'power': 0,
                                       'min': 0, 'max': 1})
        self.assertIs(run.validate(self.scenario), self.scenario)
        del self.scenario['steps'][-1]['power']
        with self.assertRaisesRegex(ValueError, 'metric needs the power type'):
            run.validate(self.scenario)

    def test_pet_aura_amount_needs_spell(self):
        self.scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'pet_aura_amount',
                                       'spell': 500939, 'effect': 1, 'equals': 5})
        self.assertIs(run.validate(self.scenario), self.scenario)
        del self.scenario['steps'][-1]['spell']
        with self.assertRaises(ValueError):
            run.validate(self.scenario)

    def test_pet_health_and_native_pvp(self):
        self.scenario['steps'].extend([
            {'action': 'set_health', 'actor': 'caster', 'value': 100, 'pet': True},
            {'action': 'pvp', 'actor': 'caster', 'enabled': True},
        ])
        self.assertIs(run.validate(self.scenario), self.scenario)
        self.scenario['steps'][-1]['enabled'] = 1
        with self.assertRaises(ValueError):
            run.validate(self.scenario)

    def test_explicit_health_maximum_and_spell_cooldown_fixtures(self):
        self.scenario['steps'].extend([
            {'action': 'set_health', 'actor': 'caster', 'value': 3500, 'maximum': 10000},
            {'action': 'reset_cooldown', 'actor': 'caster', 'spell': 116},
        ])
        self.assertIs(run.validate(self.scenario), self.scenario)
        for change in ({'value': 10001}, {'maximum': 0}, {'maximum': True}, {'actor': 'target'}):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'][-2].update(change)
            with self.subTest(change=change), self.assertRaises(ValueError):
                run.validate(scenario)
        del self.scenario['steps'][-1]['spell']
        with self.assertRaises(ValueError):
            run.validate(self.scenario)

    def test_native_pet_attack(self):
        self.scenario['steps'].append({'action': 'attack', 'actor': 'caster',
                                       'target': 'target', 'pet': True})
        self.assertIs(run.validate(self.scenario), self.scenario)
        self.scenario['steps'][-1]['pet'] = 1
        with self.assertRaises(ValueError):
            run.validate(self.scenario)

    def test_pet_power_fixture_and_observation(self):
        self.scenario['steps'].extend([
            {'action': 'set_power', 'actor': 'caster', 'value': 0, 'power': 2, 'pet': True},
            {'action': 'assert', 'actor': 'caster', 'metric': 'pet_power', 'power': 2, 'equals': 0},
        ])
        self.assertIs(run.validate(self.scenario), self.scenario)
        for index, key, value in ((-2, 'pet', 1), (-1, 'actor', 'target'), (-1, 'power', 7)):
            invalid = copy.deepcopy(self.scenario)
            invalid['steps'][index][key] = value
            with self.assertRaises(ValueError):
                run.validate(invalid)

    def test_energize_observation_filters(self):
        self.scenario['steps'].append({
            'action': 'assert', 'actor': 'caster', 'metric': 'spell_energize_total',
            'spell': 803348, 'power': 2, 'target': 'caster', 'target_pet': True, 'equals': 10,
        })
        self.assertIs(run.validate(self.scenario), self.scenario)
        for change in ({'critical': True}, {'pet': 1}, {'target_pet': 1}, {'spell': None},
                       {'target': 'target'}, {'actor': 'target'}, {'power': 7}):
            invalid = copy.deepcopy(self.scenario)
            invalid['steps'][-1].update(change)
            with self.assertRaises(ValueError):
                run.validate(invalid)

    def test_periodic_calculation_queries(self):
        for metric in ('spell_damage_done', 'spell_healing_done'):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'snapshot', 'actor': 'caster', 'metric': metric,
                                      'spell': 116, 'target': 'target', 'periodic': True, 'save_as': 'tick'})
            self.assertIs(run.validate(scenario), scenario)
            for change in ({'periodic': 1}, {'metric': 'spell_heal_absorb_total'}):
                invalid = copy.deepcopy(scenario)
                invalid['steps'][-1].update(change)
                with self.assertRaises(ValueError):
                    run.validate(invalid)

    def test_periodic_spell_damage_event_filter(self):
        for metric in ('spell_damage_total', 'spell_damage_count'):
            for periodic in (True, False):
                scenario = copy.deepcopy(self.scenario)
                scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': metric, 'spell': 116,
                                          'target': 'target', 'periodic': periodic, 'min': 0})
                self.assertIs(run.validate(scenario), scenario)
            invalid = copy.deepcopy(scenario)
            invalid['steps'][-1]['periodic'] = 0
            with self.assertRaises(ValueError):
                run.validate(invalid)

    def test_spell_damage_taken_stacks(self):
        valid = {'action': 'snapshot', 'actor': 'caster', 'metric': 'spell_damage_taken', 'spell': 116,
                 'target': 'target', 'base': 1000, 'stacks': 5, 'save_as': 'taken'}
        self.scenario['steps'].append(valid)
        self.assertIs(run.validate(self.scenario), self.scenario)
        for change in ({'stacks': 0}, {'stacks': 256}, {'stacks': 2.5}, {'base': 2**31, 'stacks': 2},
                       {'metric': 'melee_damage_taken'}):
            invalid = copy.deepcopy(self.scenario)
            invalid['steps'][-1].update(change)
            with self.subTest(change=change), self.assertRaises(ValueError):
                run.validate(invalid)

    def test_movement_and_cast_observations(self):
        self.scenario['steps'].extend([
            {'action': 'set_moving', 'actor': 'caster', 'enabled': True},
            {'action': 'assert', 'actor': 'caster', 'metric': 'moving', 'equals': 1},
            {'action': 'assert', 'actor': 'target', 'metric': 'distance_2d', 'target': 'caster', 'min': 0},
            {'action': 'assert', 'actor': 'caster', 'metric': 'cast_remaining_ms', 'spell': 116, 'min': 0},
        ])
        self.assertIs(run.validate(self.scenario), self.scenario)
        for index, key, value in ((-4, 'enabled', 1), (-4, 'actor', 'target'),
                                   (-2, 'target', 'missing'), (-1, 'spell', None)):
            invalid = copy.deepcopy(self.scenario)
            invalid['steps'][index][key] = value
            with self.assertRaises(ValueError):
                run.validate(invalid)

    def test_native_client_upload_actions(self):
        self.scenario['steps'].extend([
            {'action': 'specialization', 'actor': 'caster', 'id': 60, 'entries': [31194]},
            {'action': 'advancement_rank', 'actor': 'caster', 'entry': 34422, 'rank': 1, 'refused': True},
            {'action': 'apply_appearances', 'actor': 'caster', 'selection': {'56': 1451, '57': 0}},
        ])
        self.assertIs(run.validate(self.scenario), self.scenario)
        for index, key, value in ((-3, 'actor', 'target'), (-3, 'id', 0), (-3, 'entries', []),
                                   (-3, 'entries', [0]), (-3, 'entries', 31194), (-2, 'rank', 4),
                                   (-2, 'actor', 'target'), (-2, 'refused', 1), (-1, 'selection', {'x': 1}), (-1, 'selection', {'0': 1}),
                                   (-1, 'selection', [1451]), (-1, 'actor', 'target')):
            invalid = copy.deepcopy(self.scenario)
            invalid['steps'][index][key] = value
            with self.assertRaises(ValueError):
                run.validate(invalid)

    def test_cast_pushback_observation_requires_player(self):
        self.scenario['steps'].append(
            {'action': 'assert', 'actor': 'caster', 'metric': 'cast_pushback_ms', 'equals': 0})
        self.assertIs(run.validate(self.scenario), self.scenario)
        self.scenario['steps'][-1]['actor'] = 'target'
        with self.assertRaises(ValueError):
            run.validate(self.scenario)

    def test_pet_armor_and_melee_hand_observations(self):
        self.scenario['steps'].extend([
            {'action': 'stop_attack', 'actor': 'caster'},
            {'action': 'assert', 'actor': 'caster', 'metric': 'armor_reduced_damage',
             'pet': True, 'spell': 116, 'target': 'target', 'min': 0},
            {'action': 'assert', 'actor': 'caster', 'metric': 'melee_attack_count', 'hand': 0, 'min': 0},
            {'action': 'assert', 'actor': 'caster', 'metric': 'melee_damage_count', 'hand': 1, 'min': 0},
            {'action': 'assert', 'actor': 'caster', 'metric': 'forced_forward', 'equals': 0},
        ])
        self.assertIs(run.validate(self.scenario), self.scenario)
        for index, key, value in ((-5, 'actor', 'target'), (-4, 'pet', 1), (-3, 'hand', 2),
                                   (-2, 'hand', 2), (-2, 'actor', 'target')):
            invalid = copy.deepcopy(self.scenario)
            invalid['steps'][index][key] = value
            with self.assertRaises(ValueError):
                run.validate(invalid)

    def test_melee_damage_outcome_filters(self):
        for metric in ('melee_damage_count', 'melee_damage_total'):
            step = {'action': 'assert', 'actor': 'caster', 'metric': metric, 'hand': 0, 'critical': False,
                    'glancing': False, 'blocked': False, 'min': 0}
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append(step)
            with self.subTest(metric=metric):
                self.assertIs(run.validate(scenario), scenario)
            for change in ({'critical': 'false'}, {'glancing': 0}, {'blocked': None}):
                invalid = copy.deepcopy(scenario)
                invalid['steps'][-1].update(change)
                with self.subTest(metric=metric, change=change), self.assertRaises(ValueError):
                    run.validate(invalid)
        for key in ('glancing', 'blocked'):
            invalid = copy.deepcopy(self.scenario)
            invalid['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'melee_attack_count',
                                     key: False, 'min': 0})
            with self.subTest(key=key), self.assertRaises(ValueError):
                run.validate(invalid)

    def test_spell_combat_extrema_require_spell_and_support_event_filters(self):
        for kind in ('damage', 'heal'):
            for bound in ('min', 'max'):
                with self.subTest(kind=kind, bound=bound):
                    scenario = copy.deepcopy(self.scenario)
                    assertion = {'action': 'assert', 'actor': 'caster', 'target': 'target',
                                 'metric': f'spell_{kind}_{bound}', 'spell': 116, 'critical': False, bound: 1}
                    scenario['steps'].append(assertion)
                    self.assertIs(run.validate(scenario), scenario)
                    assertion['resisted'] = False
                    if kind == 'damage':
                        self.assertIs(run.validate(scenario), scenario)
                    else:
                        with self.assertRaisesRegex(ValueError, 'resisted only filters spell damage events'):
                            run.validate(scenario)
                    assertion.pop('resisted')
                    for key in ('relative_to', 'ratio_to'):
                        snapshot = {'action': 'snapshot', 'actor': 'caster', 'target': 'target',
                                    'metric': f'spell_{kind}_{bound}', 'spell': 116, 'save_as': 'before'}
                        compared = copy.deepcopy(scenario)
                        compared['steps'].insert(len(compared['steps']) - 1, snapshot)
                        compared['steps'][-1][key] = 'before'
                        with self.assertRaisesRegex(ValueError, 'a spell extremum is not compared to a snapshot'):
                            run.validate(compared)
                    assertion.pop('spell')
                    with self.assertRaisesRegex(ValueError, 'metric needs spell'):
                        run.validate(scenario)

    def test_caster_entry_filters_spell_damage_and_healing(self):
        for metric in ('spell_damage_count', 'spell_damage_total', 'spell_heal_count', 'spell_heal_total'):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': metric, 'spell': 116,
                                      'caster_entry': 50073, 'min': 0})
            with self.subTest(metric=metric):
                self.assertIs(run.validate(scenario), scenario)
            for change in ({'caster_entry': 0}, {'caster_entry': '50073'}, {'entry': 50073}, {'pet': True}):
                invalid = copy.deepcopy(scenario)
                invalid['steps'][-1].update(change)
                with self.subTest(metric=metric, change=change), self.assertRaises(ValueError):
                    run.validate(invalid)
        invalid = copy.deepcopy(self.scenario)
        invalid['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'aura', 'spell': 116,
                                 'caster_entry': 50073, 'min': 0})
        with self.assertRaises(ValueError):
            run.validate(invalid)

    def test_target_entry_filters_spell_damage_by_the_struck_creature(self):
        for metric in ('spell_damage_count', 'spell_damage_total'):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': metric, 'spell': 116,
                                      'target_entry': 500483, 'min': 0})
            with self.subTest(metric=metric):
                self.assertIs(run.validate(scenario), scenario)
            for change in ({'target_entry': 0}, {'target_entry': '500483'}, {'target': 'caster'}):
                invalid = copy.deepcopy(scenario)
                invalid['steps'][-1].update(change)
                with self.subTest(metric=metric, change=change), self.assertRaises(ValueError):
                    run.validate(invalid)
        invalid = copy.deepcopy(self.scenario)
        invalid['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'spell_heal_count', 'spell': 116,
                                 'target_entry': 500483, 'min': 0})
        with self.assertRaises(ValueError):
            run.validate(invalid)

    def test_spell_damage_blocked_filter(self):
        for metric in ('spell_damage_count', 'spell_damage_total'):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': metric, 'spell': 116,
                                      'target': 'target', 'critical': False, 'blocked': False, 'min': 0})
            with self.subTest(metric=metric):
                self.assertIs(run.validate(scenario), scenario)
            invalid = copy.deepcopy(scenario)
            invalid['steps'][-1]['blocked'] = 'false'
            with self.subTest(metric=metric, blocked='false'), self.assertRaises(ValueError):
                run.validate(invalid)
        for metric, change in (('spell_heal_count', {'blocked': False}), ('spell_damage_count', {'glancing': False})):
            invalid = copy.deepcopy(self.scenario)
            invalid['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': metric, 'spell': 116,
                                     'target': 'target', 'min': 0, **change})
            with self.subTest(metric=metric, change=change), self.assertRaises(ValueError):
                run.validate(invalid)

    def test_a_fall_lands_a_player_from_a_bounded_height(self):
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append({'action': 'fall', 'actor': 'caster', 'height': 30})
        self.assertIs(run.validate(scenario), scenario)
        for change in ({'height': 0}, {'height': 61}, {'height': 'high'}, {'actor': 'target'}, {'height': None},
                       {'dz': 5}):
            invalid = copy.deepcopy(scenario)
            for key, value in change.items():
                if value is None:
                    del invalid['steps'][-1][key]
                else:
                    invalid['steps'][-1][key] = value
            with self.subTest(change=change), self.assertRaises(ValueError):
                run.validate(invalid)

    def test_spell_log_metrics_need_a_spell_and_take_the_caster_filters(self):
        for metric in ('spell_log_count', 'spell_absorb_total', 'spell_resist_total', 'spell_damage_with_resist_total'):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': metric, 'spell': 116,
                                      'caster': 'target', 'target': 'caster', 'critical': False, 'min': 0})
            with self.subTest(metric=metric):
                self.assertIs(run.validate(scenario), scenario)
            invalid = copy.deepcopy(scenario)
            del invalid['steps'][-1]['spell']
            with self.subTest(metric=metric, spell=None), self.assertRaises(ValueError):
                run.validate(invalid)

    def test_spell_log_metrics_take_a_boolean_periodic_filter(self):
        for metric in ('spell_log_count', 'spell_absorb_total', 'spell_resist_total', 'spell_damage_with_resist_total'):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': metric, 'spell': 116,
                                      'target': 'target', 'critical': False, 'periodic': True, 'min': 0})
            with self.subTest(metric=metric):
                self.assertIs(run.validate(scenario), scenario)
            invalid = copy.deepcopy(scenario)
            invalid['steps'][-1]['periodic'] = 'yes'
            with self.subTest(metric=metric, periodic='yes'), self.assertRaises(ValueError):
                run.validate(invalid)

    def test_weapon_damage_max_takes_a_hand_up_to_ranged(self):
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'weapon_damage_max', 'hand': 2,
                                  'min': 0})
        self.assertIs(run.validate(scenario), scenario)
        invalid = copy.deepcopy(scenario)
        invalid['steps'][-1]['hand'] = 3
        with self.assertRaises(ValueError):
            run.validate(invalid)

    def test_spell_heal_absorb_total_needs_a_spell_and_takes_the_caster_target_and_critical_filters(self):
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'spell_heal_absorb_total',
                                  'spell': 116, 'caster': 'target', 'target': 'target', 'critical': False, 'min': 0})
        self.assertIs(run.validate(scenario), scenario)
        invalid = copy.deepcopy(scenario)
        del invalid['steps'][-1]['spell']
        with self.subTest(spell=None), self.assertRaises(ValueError):
            run.validate(invalid)
        invalid = copy.deepcopy(scenario)
        invalid['steps'][-1]['critical'] = 'yes'
        with self.subTest(critical='yes'), self.assertRaises(ValueError):
            run.validate(invalid)

    def test_spell_heal_absorb_total_refuses_the_heal_event_filters_it_does_not_read(self):
        for key, value in (('pet', False), ('caster_entry', 36), ('target_pet', True), ('resisted', True),
                           ('blocked', False), ('target_entry', 36)):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'spell_heal_absorb_total',
                                      'spell': 116, key: value, 'min': 0})
            with self.subTest(key=key), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_spell_damage_with_resist_total_refuses_the_spell_damage_event_filters(self):
        for key, value in (('pet', False), ('resisted', True), ('blocked', False), ('target_entry', 36),
                           ('caster_entry', 36)):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'spell_damage_with_resist_total',
                                      'spell': 116, key: value, 'min': 0})
            with self.subTest(key=key), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_spell_resist_chance_needs_a_magic_school_and_a_target(self):
        scenario = copy.deepcopy(self.scenario)
        scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'spell_resist_chance',
                                  'school': 1, 'target': 'target', 'min': 0})
        self.assertIs(run.validate(scenario), scenario)
        for change in ({'school': 0}, {'school': 7}, {'school': None}, {'target': None}):
            invalid = copy.deepcopy(scenario)
            for key, value in change.items():
                if value is None:
                    del invalid['steps'][-1][key]
                else:
                    invalid['steps'][-1][key] = value
            with self.subTest(change=change), self.assertRaises(ValueError):
                run.validate(invalid)

    def test_owned_creature_metrics_need_an_entry(self):
        for metric in ('owned_creature_damage_total', 'owned_creature_damage_count', 'owned_creature_attack_count',
                       'owned_creature_heal_count', 'owned_creature_heal_total',
                       'owned_creature_effective_heal_total'):
            scenario = copy.deepcopy(self.scenario)
            scenario['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': metric,
                                       'entry': 50069, 'min': 0})
            with self.subTest(metric=metric):
                self.assertIs(run.validate(scenario), scenario)
            del scenario['steps'][-1]['entry']
            with self.subTest(metric=metric, missing_entry=True), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_malformed_scenarios_fail_before_starting_processes(self):
        for change in (
            lambda s: s['steps'].append({'action': 'level_scaling_packet', 'actor': 'caster', 'value': 2}),
            lambda s: s['steps'].append({'action': 'level_scaling_packet', 'actor': 'target', 'value': 1}),
            lambda s: s['steps'].append({'action': 'client_packet', 'actor': 'caster', 'opcode': 618, 'early': 0}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster',
                                         'metric': 'sent_level', 'equals': 57}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'target',
                                         'target': 'caster', 'metric': 'view_level', 'equals': 57}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster',
                                         'metric': 'quest_xp', 'equals': 1}),
            lambda s: s.update(schema=True),
            lambda s: s['steps'].append({'action': 'use_gameobject', 'actor': 'caster'}),
            lambda s: s['steps'].append({'action': 'use_gameobject', 'actor': 'target', 'entry': 1903510}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster',
                                         'metric': 'owned_gameobject_count', 'equals': 0}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster',
                                         'metric': 'gameobject_remaining_ms', 'equals': 0}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'target',
                                         'metric': 'owned_gameobject_count', 'entry': 1903510, 'equals': 0}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'target',
                                         'metric': 'at_homebind', 'equals': 0}),
            lambda s: s['steps'].append({'action': 'group', 'actor': 'caster', 'target': 'caster'}),
            lambda s: s['steps'].append({'action': 'group', 'actor': 'caster', 'target': 'target'}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster',
                                         'metric': 'spell_immune', 'spell': 116, 'equals': 0}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster',
                                         'metric': 'spell_effect_immune', 'target': 'target', 'equals': 0}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster',
                                         'metric': 'aoe_damage_taken', 'school': 7, 'equals': 1000}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster',
                                         'metric': 'reputation_gain', 'equals': 1000}),
            lambda s: s.update(timeout_ms=float('inf')),
            lambda s: s['players'][0].update(level=True),
            lambda s: s['steps'].append({'action': 'set_level', 'actor': 'caster', 'value': 0}),
            lambda s: s['steps'].append({'action': 'set_level', 'actor': 'caster', 'value': 81}),
            lambda s: s['steps'].append({'action': 'relog', 'actor': 'caster', 'race': 0}),
            lambda s: s['steps'].append({'action': 'relog', 'actor': 'caster', 'race': 256}),
            lambda s: s['steps'].append({'action': 'relog', 'actor': 'caster', 'race': True}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster',
                                         'metric': 'spell_damage_done', 'spell': 686, 'equals': 1000}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster',
                                         'metric': 'spell_damage_done', 'target': 'target', 'equals': 1000}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster',
                                         'metric': 'melee_damage_done', 'target': 'missing', 'equals': 1000}),
            lambda s: s['players'][0].update(race=0),
            lambda s: s['players'][0].update(gender=2),
            lambda s: s['players'][0].update(gender=True),
            lambda s: s['players'][0].update(ranged_hit_rating=-1),
            lambda s: s['players'][0].update(melee_hit_rating=-1),
            lambda s: s['players'][0].update(melee_crit_rating=-1),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster',
                                         'metric': 'spell_cast_count', 'equals': 1}),
            lambda s: s['players'][0].update(expertise_rating=True),
            lambda s: s['players'][0].update(allow_regeneration=0),
            lambda s: s['players'][0].update(spell_crit_rating=-1),
            lambda s: s['players'][0].update(ranged_crit_rating=-1),
            lambda s: s['steps'].append({'action': 'who', 'actor': 'caster', 'class_mask': 2**32}),
            lambda s: s['steps'].append({'action': 'who', 'actor': 'caster', 'target': 'target'}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'who_class', 'equals': 1}),
            lambda s: s['steps'].append({'action': 'open_item', 'actor': 'caster'}),
            lambda s: s['steps'].append({'action': 'prepare_quest', 'actor': 'caster', 'quest': 0}),
            lambda s: s['steps'].append({'action': 'reward_quest', 'actor': 'caster', 'quest': 1518, 'choice': 6}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'quest_rewarded', 'equals': 1}),
            lambda s: s['steps'].append({'action': 'login_hooks', 'actor': 'target'}),
            lambda s: s['steps'].append({'action': 'collect_loot', 'actor': 'target'}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'target', 'metric': 'loot_count', 'equals': 1}),
            lambda s: s['creatures'][0].update(id='caster'),
            lambda s: s['steps'].append({'action': 'cast', 'actor': 'caster', 'spell': 116, 'target': 'missing'}),
            lambda s: s.update(location={'map': 33, 'x': 0, 'y': 0, 'z': 0, 'ignore_access': 1}),
            lambda s: s['steps'].append({'action': 'cast', 'actor': 'caster', 'spell': 502329,
                                         'destination': {'x': 0, 'y': 0}}),
            lambda s: s['steps'].append({'action': 'cast', 'actor': 'caster', 'spell': 502329,
                                         'destination': {'x': float('nan'), 'y': 0, 'z': 0}}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'target', 'metric': 'dynamic_object',
                                         'spell': 502329, 'equals': 1}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'dynamic_object',
                                         'equals': 1}),
            lambda s: s['steps'].append({'action': 'cast', 'actor': 'target', 'spell': 10308, 'target': 'caster',
                                         'destination': {'x': 0, 'y': 0, 'z': 0}}),
            lambda s: s['steps'].append({'action': 'cast_charm', 'actor': 'target', 'spell': 802176}),
            lambda s: s['steps'].append({'action': 'gossip_hello', 'actor': 'caster', 'target': 'missing'}),
            lambda s: s['steps'].append({'action': 'attack', 'actor': 'caster'}),
            lambda s: s['steps'].append({'action': 'attack', 'actor': 'caster', 'target': 'missing'}),
            lambda s: s['steps'].append({'action': 'gossip_select', 'actor': 'caster', 'option': -1}),
            lambda s: s['steps'].append({'action': 'set_aura', 'actor': 'caster', 'spell': 803102, 'stacks': 256}),
            lambda s: s['steps'].append({'action': 'set_aura', 'actor': 'target', 'spell': 803102, 'stacks': 1}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'spell_power_cost',
                                         'equals': 0}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'health',
                                         'ratio_to': 'missing', 'equals': 1}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'target', 'metric': 'gossip_options',
                                         'equals': 1}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'target', 'metric': 'health', 'equlas': 0}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'target', 'metric': 'health',
                                         'equals': float('nan')}),
            lambda s: s['steps'].append({'action': 'set_power', 'actor': 'caster', 'value': 1, 'power': 7}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'target', 'metric': 'pet_entry', 'equals': 0}),
            lambda s: s['steps'].append({'action': 'command', 'actor': 'target', 'command': '.manastorm enter 1'}),
            lambda s: s['steps'].append({'action': 'command', 'actor': 'caster', 'command': 'manastorm enter 1'}),
            lambda s: s['steps'].append({'action': 'command', 'actor': 'caster', 'command': '.a\n.b'}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'target', 'metric': 'charm_entry', 'equals': 0}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'charm_aura_stacks',
                                         'equals': 0}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'pet_aura_stacks',
                                         'equals': 0}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'owned_creature_count',
                                         'equals': 0}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'target', 'metric': 'owned_creature_count',
                                         'entry': 36, 'equals': 0}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster', 'metric': 'owned_creature_count',
                                         'entry': 36, 'caster': 'caster', 'equals': 0}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster',
                                         'metric': 'owned_creature_weapon_damage_min', 'min': 1}),
            lambda s: s['steps'].append({'action': 'assert', 'actor': 'caster',
                                         'metric': 'owned_creature_spacing', 'min': 1}),
            lambda s: s.update(steps=[{'action': 'wait', 'ms': 1}]),
            lambda s: s['steps'].insert(0, {'action': 'assert', 'actor': 'target', 'metric': 'health',
                                           'relative_to': 'missing', 'equals': 0}),
        ):
            scenario = copy.deepcopy(self.scenario)
            change(scenario)
            with self.subTest(scenario=scenario), self.assertRaises(ValueError):
                run.validate(scenario)

    def test_duplicate_json_keys_are_rejected(self):
        with self.assertRaisesRegex(ValueError, 'Duplicate'):
            json.loads('{"schema": 1, "schema": 2}', object_pairs_hook=run.unique_object)

    def test_result_is_rechecked_against_expected_values(self):
        report = self.report()
        assertion = next(i for i, step in enumerate(self.scenario['steps']) if step['action'] == 'assert')
        run.check_report(report, report['run_id'], self.scenario, 0)
        mutations = [
            lambda r: r.update(schema='2'),
            lambda r: r.update(run_id='different'),
            lambda r: r.update(assertions='0'),
            lambda r: r.update(completed_steps='1'),
            lambda r: r['steps'].pop(),
            lambda r: r['steps'][assertion].update(actual='1'),
            lambda r: r['steps'][assertion].update(actual='nan'),
            lambda r: r['steps'][assertion].update(status='failed'),
            lambda r: r['steps'][assertion].update(index='99'),
            lambda r: r['steps'][0].update(status='failed'),
        ]
        for mutate in mutations:
            candidate = copy.deepcopy(report)
            mutate(candidate)
            with self.subTest(report=candidate), self.assertRaises(ValueError):
                run.check_report(candidate, report['run_id'], self.scenario, 0)
        with self.assertRaises(ValueError):
            run.check_report(report, report['run_id'], self.scenario, 1)

    def test_only_local_valid_database_names_are_accepted(self):
        connection = run.Connection.parse('127.0.0.1;3306;user;secret;acore_world')
        self.assertEqual(connection.database, 'acore_world')
        for text in ('external.example;3306;u;p;world', 'localhost;3306;u;p;world`; DROP DATABASE auth;',
                     'localhost;0;u;p;world', 'localhost;3306;u;p;world-name'):
            with self.subTest(text=text), self.assertRaises(ValueError):
                run.Connection.parse(text)

    def database(self, directory, copy_workers=1):
        connections = {role: run.Connection('127.0.0.1', 3306, 'user', 'secret', f'source_{role}')
                       for role in ('auth', 'characters', 'world')}
        return run.Databases('mysql', 'mysqldump', directory, connections, '012345abcdef', copy_workers=copy_workers)

    def copy_with(self, server, copy_workers=1, **arguments):
        with tempfile.TemporaryDirectory() as temporary:
            database = self.database(Path(temporary), copy_workers)
            with patch.object(database, 'sql', side_effect=server.sql), \
                    patch.object(database, 'dump_copy') as dump, patch('sys.stdout', new=io.StringIO()) as output:
                database.copy(arguments.pop('role', 'world'), **arguments)
            return dump, output.getvalue()

    def test_copy_uses_server_side_statements_for_plain_tables(self):
        server = CopyServer({'creature': 500, 'item_template': 900, 'version': 1})
        dump, _ = self.copy_with(server)
        dump.assert_not_called()
        self.assertEqual([table for table, _ in server.scripts], ['item_template', 'creature', 'version'])
        target = '`coa_test_012345abcdef_world`'
        for table, script in server.scripts:
            self.assertEqual(script, f"{run.COPY_SESSION}\nUSE {target};\n"
                                     f'CREATE TABLE `{table}` (\n  `id` int NOT NULL\n) ENGINE=InnoDB;\n'
                                     'USE `source_world`;\n'
                                     f'INSERT INTO {target}.`{table}` (`id`, `value`) SELECT `id`, `value` '
                                     f'FROM `{table}`;')
        self.assertNotIn('LIKE', '\n'.join(script for _, script in server.scripts))

    def test_copy_falls_back_to_dump_when_source_has_triggers(self):
        for index, reason in enumerate(('views', 'triggers', 'routines', 'events', 'statement-based binary logging')):
            server = CopyServer({'creature': 1}, obstacles=[int(position == index) for position in range(5)])
            with self.subTest(reason=reason):
                dump, output = self.copy_with(server, tables=('creature',), where='id > 0')
                dump.assert_called_once_with('world', False, ('creature',), 'id > 0')
                self.assertEqual(server.scripts, [])
                self.assertIn(f'Copying world with mysqldump: source_world has {reason}', output)

    def test_copy_schema_only_creates_tables_without_rows(self):
        server = CopyServer({'account': 10, 'realmlist': 20})
        self.copy_with(server, role='auth', schema_only=True)
        self.assertEqual([table for table, _ in server.scripts], ['realmlist', 'account'])
        for table, script in server.scripts:
            self.assertIn(f'CREATE TABLE `{table}`', script)
            self.assertNotIn('INSERT', script)
        self.assertFalse(any('information_schema.COLUMNS' in statement for statement in server.queries))

    def test_copy_respects_where_and_tables(self):
        server = CopyServer({'coa_build_creator': 5, 'coa_build_creator_spell': 50, 'characters': 500})
        where = 'entry IN (SELECT entry FROM coa_build_creator WHERE owner_account = 0)'
        self.copy_with(server, role='characters', tables=('coa_build_creator', 'coa_build_creator_spell'), where=where)
        self.assertEqual([table for table, _ in server.scripts], ['coa_build_creator_spell', 'coa_build_creator'])
        for table, script in server.scripts:
            self.assertNotIn('CREATE TABLE', script)
            self.assertIn('USE `source_characters`;\n', script)
            self.assertTrue(script.endswith(f'FROM `{table}` WHERE {where};'))
        with self.assertRaisesRegex(ValueError, 'Missing source table for characters: missing'):
            self.copy_with(CopyServer({'characters': 1}), role='characters', tables=('missing',))

    def test_copy_workers_one_runs_serially(self):
        tables = {f'table_{index}': index for index in range(6)}
        serial = CopyServer(tables)
        self.copy_with(serial)
        self.assertEqual((serial.peak, serial.threads), (1, {threading.get_ident()}))
        self.assertEqual([table for table, _ in serial.scripts], sorted(tables, key=tables.get, reverse=True))
        concurrent = CopyServer(tables, barrier=threading.Barrier(3, timeout=10))
        self.copy_with(concurrent, copy_workers=3)
        self.assertEqual(concurrent.peak, 3)
        self.assertEqual(sorted(table for table, _ in concurrent.scripts), sorted(tables))
        with self.assertRaisesRegex(ValueError, 'copy workers'):
            self.database(Path(tempfile.gettempdir()), copy_workers=0)

    def test_partial_copy_is_dropped_on_failure(self):
        server = CopyServer({'broken': 900, 'creature': 500, 'version': 1}, fail='broken')
        with tempfile.TemporaryDirectory() as temporary:
            database = self.database(Path(temporary))
            with patch.object(database, 'sql', side_effect=server.sql), patch('sys.stdout', new=io.StringIO()):
                with self.assertRaisesRegex(ValueError, 'Database copy failed for world: .*ERROR 1062'):
                    database.prepare(roles=('world',))
                self.assertEqual(database.cleanup(), [])
            database.remove_credentials()
        self.assertEqual([table for table, _ in server.scripts], ['broken'])
        self.assertEqual(server.queries[-1], 'DROP DATABASE `coa_test_012345abcdef_world`;')

    def test_drop_uses_long_timeout(self):
        self.assertEqual(run.DROP_TIMEOUT, 600)
        with tempfile.TemporaryDirectory() as temporary:
            database = self.database(Path(temporary))
            database.created.append('world')
            result = subprocess.CompletedProcess([], 0, stdout='', stderr='')
            with patch('run.subprocess.run', return_value=result) as runner:
                self.assertEqual(database.cleanup(), [])
            database.remove_credentials()
        self.assertEqual(runner.call_args.args[0][0], 'mysql')
        self.assertEqual(runner.call_args.kwargs['input'], 'DROP DATABASE `coa_test_012345abcdef_world`;')
        self.assertEqual(runner.call_args.kwargs['timeout'], 600)

    def test_cleanup_failed_keeps_error_text(self):
        errors = [subprocess.TimeoutExpired(['mysql', '--defaults-extra-file=/private/world.cnf'], 600),
                  ValueError('MySQL operation failed for characters: ERROR 1051 table is locked\n')]
        with tempfile.TemporaryDirectory() as temporary:
            database = self.database(Path(temporary))
            database.created.extend(['characters', 'world'])
            with patch.object(database, 'drop', side_effect=errors):
                failures = database.cleanup()
            database.remove_credentials()
        self.assertEqual(failures, [
            {'schema': 'coa_test_012345abcdef_world', 'error': 'timed out after 600 s'},
            {'schema': 'coa_test_012345abcdef_characters',
             'error': 'MySQL operation failed for characters: ERROR 1051 table is locked'}])
        self.assertNotIn('private', json.dumps(failures))

    def test_release_databases_records_schema_and_error(self):
        database = SimpleNamespace(names={'world': 'coa_test_world'}, cleanup=lambda: [])
        cache = SimpleNamespace(finish=lambda server_still_running: (_ for _ in ()).throw(ValueError('drop refused')))
        summary = {}
        failures = run.release_databases(database, cache, False, summary)
        expected = [{'schema': 'coa_test_world', 'error': 'drop refused'}]
        self.assertEqual(failures, expected)
        self.assertEqual(summary['cleanup_failed'], expected)

    def test_release_databases_keeps_the_defaults_file_out_of_the_cache_error(self):
        timeout = subprocess.TimeoutExpired(['mysql', '--defaults-extra-file=/private/world.cnf'], 600)
        database = SimpleNamespace(names={'world': 'coa_test_world'}, cleanup=lambda: [])
        cache = SimpleNamespace(finish=lambda server_still_running: (_ for _ in ()).throw(timeout))
        summary = {}
        run.release_databases(database, cache, False, summary)
        self.assertEqual(summary['cache_cleanup_error'], 'timed out after 600 s')
        self.assertNotIn('private', json.dumps(summary))

    def test_sql_decodes_mysql_text_as_utf8(self):
        with tempfile.TemporaryDirectory() as temporary:
            database = self.database(Path(temporary))
            result = subprocess.CompletedProcess([], 0, stdout="COMMENT 'caf\u00e9'\n", stderr='')
            with patch('run.subprocess.run', return_value=result) as runner:
                self.assertEqual(database.sql('world', 'SHOW CREATE TABLE `t`;'), "COMMENT 'caf\u00e9'")
            database.remove_credentials()
        self.assertEqual(runner.call_args.kwargs['encoding'], 'utf-8')

    def test_parallel_copy_failure_is_wrapped_and_the_partial_copy_dropped(self):
        server = CopyServer({f'table_{index}': 100 - index for index in range(20)}, fail='table_0')
        with tempfile.TemporaryDirectory() as temporary:
            database = self.database(Path(temporary), copy_workers=3)
            with patch.object(database, 'sql', side_effect=server.sql), patch('sys.stdout', new=io.StringIO()):
                with self.assertRaisesRegex(ValueError, 'Database copy failed for world: .*ERROR 1062'):
                    database.prepare(roles=('world',))
                self.assertEqual(database.cleanup(), [])
            database.remove_credentials()
        self.assertIn('table_0', [table for table, _ in server.scripts])
        self.assertEqual(server.queries[-1], 'DROP DATABASE `coa_test_012345abcdef_world`;')

    def test_admin_credentials_preserve_source_endpoint_and_schema(self):
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary) / 'admin.ini'
            original = '[client]\nhost=127.0.0.1\nport=3306\nuser=root\npassword="literal%secret\\svalue"\n'
            path.write_text(original)
            sources = {'world': run.Connection('127.0.0.1', 3306, 'user', 'old', 'acore_world')}
            result = run.database_credentials(sources, path)['world']
            self.assertEqual(result.database, 'acore_world')
            self.assertEqual(result.host, '127.0.0.1')
            self.assertEqual(result.user, 'root')
            self.assertEqual(result.password, 'literal%secret value')
            self.assertEqual(path.read_text(), original)
            self.assertEqual(sources['world'].user, 'user')
            path.write_text(original.replace('3306', '3307'))
            with self.assertRaisesRegex(ValueError, 'endpoint must match'):
                run.database_credentials(sources, path)
            path.write_text('[client]\npassword=secret\nnot-valid secret\n')
            with self.assertRaisesRegex(ValueError, '^Invalid database client config$'):
                run.database_credentials(sources, path)

    def test_partial_clone_only_drops_databases_created_by_this_run(self):
        with tempfile.TemporaryDirectory() as temporary:
            database = self.database(Path(temporary))
            statements = []
            with patch.object(database, 'sql', side_effect=lambda role, sql, timeout=60: statements.append(sql)), \
                    patch.object(database, 'copy', side_effect=ValueError('copy failed')):
                with self.assertRaisesRegex(ValueError, 'copy failed'):
                    database.prepare()
                self.assertEqual(database.cleanup(), [])
            self.assertEqual(database.created, ['auth'])
            self.assertEqual(len(statements), 2)
            self.assertEqual(statements[-1], 'DROP DATABASE `coa_test_012345abcdef_auth`;')
            self.assertNotIn('source_', '\n'.join(statements))
            database.remove_credentials()
            self.assertFalse(any(Path(temporary).glob('*.cnf')))

    def test_existing_database_is_never_adopted_or_dropped(self):
        with tempfile.TemporaryDirectory() as temporary:
            database = self.database(Path(temporary))
            with patch.object(database, 'sql', side_effect=ValueError('exists')) as execute:
                with self.assertRaises(ValueError):
                    database.prepare()
                self.assertEqual(database.cleanup(), [])
                self.assertEqual(execute.call_count, 1)
            self.assertEqual(database.created, [])

    def test_database_diagnostics_do_not_expose_credentials(self):
        with tempfile.TemporaryDirectory() as temporary:
            database = self.database(Path(temporary))
            result = SimpleNamespace(returncode=1, stderr='ERROR 1045 password=secret', stdout='')
            with patch.object(run.subprocess, 'run', return_value=result), self.assertRaises(ValueError) as raised:
                database.sql('auth', 'SELECT 1;')
            self.assertIn('1045', str(raised.exception))
            self.assertNotIn('secret', str(raised.exception))
            self.assertNotIn('secret', repr(database.connections['auth']))

    def test_configuration_override_removes_old_values_without_editing_source(self):
        with tempfile.TemporaryDirectory() as temporary:
            source = Path(temporary) / 'source.conf'
            output = Path(temporary) / 'test.conf'
            original = '[worldserver]\nBindIP = "0.0.0.0"\nBindIP = "::"\nDataDir = "C:/data"\n'
            source.write_text(original)
            run.write_config(source, output, {'BindIP': '127.0.0.1'})
            self.assertEqual(source.read_text(), original)
            self.assertEqual(output.read_text().count('BindIP'), 1)
            self.assertEqual(run.read_config(output)['BindIP'], '127.0.0.1')

    def test_module_settings_are_copied_and_cannot_override_isolation(self):
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            source = directory / 'modules'
            source.mkdir()
            config = source / 'module.conf'
            config.write_text('CoA.Enable = 1\n')
            staged = run.stage_modules(source, directory / 'run' / 'configs' / 'modules', {'BindIP'})
            self.assertEqual(staged[0].read_bytes(), config.read_bytes())
            config.write_text('BindIP = "0.0.0.0"\n')
            with self.assertRaisesRegex(ValueError, 'overrides harness'):
                run.stage_modules(source, directory / 'other-run' / 'configs' / 'modules', {'BindIP'})
            self.assertFalse((directory / 'other-run').exists())

    def test_stage_modules_resets_class_tuning_config_to_dbc_baseline(self):
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            source = directory / 'modules'
            source.mkdir()
            operator = source / 'coa_class_tuning.conf'
            operator_text = '[worldserver]\nClassTuning.Tinker.Class.PvEDamage = 25\n'
            operator.write_text(operator_text, encoding='utf-8')
            staged = run.stage_modules(source, directory / 'run' / 'configs' / 'modules', {'BindIP'})
            self.assertEqual([path.name for path in staged], ['coa_class_tuning.conf'])
            self.assertEqual(staged[0].read_bytes(), run.CLASS_TUNING_DBC_BASELINE)
            self.assertEqual(operator.read_text(encoding='utf-8'), operator_text)

    def fake_process(self, code, startup_timeout=3, environment=None):
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            script = directory / 'fake_server.py'
            script.write_text('from pathlib import Path\nimport json, sys, time\n' + code, encoding='utf-8')
            return run.run_process([sys.executable, str(script)], directory, directory / 'ready.json',
                                   directory / 'result.json', '012345abcdef', startup_timeout, 3,
                                   environment=environment)

    def test_zero_exit_without_result_is_a_failure(self):
        with self.assertRaisesRegex(ValueError, 'without a result'):
            self.fake_process('sys.exit(0)\n')

    def test_readiness_timeout_stops_owned_child(self):
        with self.assertRaisesRegex(ValueError, 'readiness timed out'):
            self.fake_process('sys.stdin.readline()\n', startup_timeout=0.15)

    def test_wrong_run_readiness_is_rejected(self):
        with self.assertRaisesRegex(ValueError, 'Invalid readiness'):
            self.fake_process('Path("ready.json").write_text(json.dumps({"status":"ready","run_id":"other"}))\n'
                              'sys.stdin.readline()\n')

    def test_matching_completed_process_returns_its_report(self):
        report = self.report()
        result, returncode = self.fake_process(
            'Path("ready.json").write_text(json.dumps({"status":"ready","run_id":"012345abcdef"}))\n'
            f'Path("result.json").write_text({json.dumps(json.dumps(report))})\n')
        run.check_report(result, '012345abcdef', self.scenario, returncode)

    def test_success_without_readiness_is_rejected(self):
        with self.assertRaisesRegex(ValueError, 'missing harness readiness'):
            self.fake_process(f'Path("result.json").write_text({json.dumps(json.dumps(self.report()))})\n')

    def test_environment_names_follow_server_conversion(self):
        for key, name in {
                'SomeConfig': 'AC_SOME_CONFIG', 'myNestedConfig.opt1': 'AC_MY_NESTED_CONFIG_OPT_1',
                'LogDB.Opt.ClearTime': 'AC_LOG_DB_OPT_CLEAR_TIME', 'DataDir': 'AC_DATA_DIR',
                'LoginDatabaseInfo': 'AC_LOGIN_DATABASE_INFO',
                'Updates.EnableDatabases': 'AC_UPDATES_ENABLE_DATABASES'}.items():
            self.assertEqual(run.env_var_name(key), name)

    def test_generated_values_are_not_replaced_by_inherited_environment(self):
        inherited = {'AC_UPDATES_ENABLE_DATABASES': '0', 'AC_LOGS_DIR': '/live/logs',
                     'AC_ASCENSION_MANASTORM_ENABLE': '1', 'PATH': '/usr/bin'}
        environment = run.server_environment({'Updates.EnableDatabases': 7, 'LogsDir': '/run'}, inherited)
        self.assertEqual(environment, {'AC_ASCENSION_MANASTORM_ENABLE': '1', 'PATH': '/usr/bin'})

    def test_source_settings_follow_server_environment_precedence(self):
        config = {'DataDir': '.'}
        self.assertEqual(run.source_setting(config, 'DataDir', '.', {'AC_DATA_DIR': '/data'}), '/data')
        self.assertEqual(run.source_setting(config, 'DataDir', None, {}), '.')
        self.assertEqual(run.source_setting({}, 'DataDir', '.', {}), '.')
        with self.assertRaisesRegex(ValueError, 'Missing source setting'):
            run.source_setting({}, 'LoginDatabaseInfo', None, {})

    def test_server_process_uses_supplied_environment(self):
        report = self.report()
        with patch.dict(run.os.environ, {'AC_UPDATES_ENABLE_DATABASES': '0'}):
            result, returncode = self.fake_process(
                'import os\n'
                'if "AC_UPDATES_ENABLE_DATABASES" not in os.environ:\n'
                '    Path("ready.json").write_text(json.dumps({"status":"ready","run_id":"012345abcdef"}))\n'
                f'    Path("result.json").write_text({json.dumps(json.dumps(report))})\n',
                environment=run.server_environment({'Updates.EnableDatabases': 7}))
        run.check_report(result, '012345abcdef', self.scenario, returncode)

    def test_module_configs_never_replace_server_files(self):
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            source = directory / 'source'
            target = directory / 'server-modules'
            source.mkdir()
            target.mkdir()
            (source / 'a.conf').write_text('A.Enable = 1\n')
            (source / 'b.conf').write_text('B.Enable = 1\n')
            (target / 'b.conf').write_text('B.Enable = 0\n')
            with self.assertRaises(FileExistsError):
                run.stage_modules(source, target, {'BindIP'})
            self.assertFalse((target / 'a.conf').exists())
            self.assertEqual((target / 'b.conf').read_text(), 'B.Enable = 0\n')

    def test_existing_destination_configs_cannot_override_isolation(self):
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            source = directory / 'modules'
            source.mkdir()
            (source / 'module.conf').write_text('CoA.Enable = 1\n')
            destination = directory / 'server-modules'
            destination.mkdir()
            (destination / 'other.conf').write_text('WorldDatabaseInfo = "0;0;u;p;d"\n')
            with self.assertRaisesRegex(ValueError, 'overrides harness controls: other.conf'):
                run.stage_modules(source, destination, {'WorldDatabaseInfo'})
            self.assertFalse((destination / 'module.conf').exists())

    def test_untracked_destination_configs_cannot_change_gameplay(self):
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            source = directory / 'modules'
            source.mkdir()
            destination = directory / 'server-modules'
            destination.mkdir()
            existing = destination / 'extra.conf'
            existing.write_text('Rate.XP.Kill = 5\n')
            with self.assertRaisesRegex(ValueError, 'Unexpected server module config: extra.conf'):
                run.stage_modules(source, destination, {'WorldDatabaseInfo'})
            self.assertEqual(existing.read_text(), 'Rate.XP.Kill = 5\n')

    @unittest.skipIf(run.os.name == 'nt', 'Windows reads module configs relative to the working directory')
    def test_server_module_directory_is_required_outside_windows(self):
        scenario = str(Path(__file__).parent / 'scenarios' / 'frostbolt.json')
        arguments = ['run', scenario, '--worldserver', 'w', '--config', 'c', '--mysql', 'm', '--mysqldump', 'd']
        with patch('sys.stderr', new_callable=io.StringIO) as errors, patch.object(run, 'execute') as execute:
            code = run.main(arguments)
        self.assertEqual(code, 1)
        self.assertIn('--server-modules-dir', errors.getvalue())
        execute.assert_not_called()

    def test_execute_keeps_credentials_out_of_the_result_directory(self):
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            worldserver = directory / 'worldserver'
            worldserver.write_bytes(b'binary')
            config = directory / 'worldserver.conf'
            config.write_text(
                'LoginDatabaseInfo = "127.0.0.1;3306;user;secret-password;source_auth"\n'
                'CharacterDatabaseInfo = "127.0.0.1;3306;user;secret-password;source_characters"\n'
                'WorldDatabaseInfo = "127.0.0.1;3306;user;secret-password;source_world"\n'
                'CharacterDatabase.WorkerThreads = 4\nCharacterDatabase.TransactionIsolation = "READ-COMMITTED"\n'
                'LoginDatabase.TransactionIsolation = "SERIALIZABLE"\n'
                'WorldDatabase.TransactionIsolation = "READ-UNCOMMITTED"\n')
            mysql = directory / 'mysql'
            mysql.write_bytes(b'')
            mysqldump = directory / 'mysqldump'
            mysqldump.write_bytes(b'')
            (directory / 'modules').mkdir()
            output = directory / 'output'
            args = SimpleNamespace(
                worldserver=worldserver, config=config, mysql=mysql, mysqldump=mysqldump,
                database_client_config=None, modules_config_dir=None,
                server_modules_dir=directory / 'server-modules', output=output, startup_timeout=3,
                fresh_databases=True, refresh_world=False, world_cache_dir=directory / 'cache', copy_workers=1)
            report = self.report()
            credential_dirs = []
            server_settings = []
            real_mkdtemp = tempfile.mkdtemp

            def recording_mkdtemp(*a, **kw):
                path = real_mkdtemp(*a, **kw)
                credential_dirs.append(Path(path))
                return path

            def recording_process(command, *a, **kw):
                server_settings.append(run.read_config(Path(command[-1])))
                return report, 0

            with patch.object(run.tempfile, 'mkdtemp', side_effect=recording_mkdtemp), \
                    patch.object(run.secrets, 'token_hex', return_value='012345abcdef'), \
                    patch.object(run.Databases, 'prepare', lambda self, **kw: None), \
                    patch.object(run.Databases, 'cleanup', lambda self: []), \
                    patch.object(run, 'run_process', side_effect=recording_process):
                code = run.execute(args, self.scenario)
            self.assertEqual(code, 0)
            self.assertEqual(len(credential_dirs), 1)
            self.assertEqual(server_settings[0]['TempDir'], credential_dirs[0].as_posix())
            self.assertEqual({name: server_settings[0][f'CoAGameplayTest.{name}'] for name in run.CLOCK_SETTINGS},
                             {'Clock': 'real', 'Lanes': '1', 'StepMs': '3', 'ActiveWaitCapMs': '25',
                              'PollCapMs': '10', 'StartHour': '10'})
            self.assertEqual(server_settings[0]['CoAGameplayTest.CaseDirectory'], '')
            self.assertEqual({key: server_settings[0][key] for key in (
                'LoginDatabase.WorkerThreads', 'CharacterDatabase.WorkerThreads', 'LoginDatabase.TransactionIsolation',
                'CharacterDatabase.TransactionIsolation', 'WorldDatabase.TransactionIsolation')}, {
                'LoginDatabase.WorkerThreads': '1', 'CharacterDatabase.WorkerThreads': '1',
                'LoginDatabase.TransactionIsolation': '', 'CharacterDatabase.TransactionIsolation': '',
                'WorldDatabase.TransactionIsolation': ''})
            self.assertFalse(credential_dirs[0].exists())
            self.assertFalse((output / 'worldserver.conf').exists())
            self.assertFalse(any(output.glob('*-client.cnf')))
            for path in output.rglob('*'):
                if path.is_file():
                    self.assertNotIn('secret-password', path.read_text(encoding='utf-8', errors='replace'))

    def test_execute_gives_only_an_hour_scenario_a_fixed_offset(self):
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            (directory / 'worldserver').write_bytes(b'binary')
            config = directory / 'worldserver.conf'
            config.write_text(''.join(f'{key} = "127.0.0.1;3306;user;secret;source_{role}"\n'
                                      for role, key in run.DATABASE_SETTINGS.items()))
            for tool in ('mysql', 'mysqldump'):
                (directory / tool).write_bytes(b'')
            (directory / 'modules').mkdir()
            observed = []

            def recording_process(command, *a, **kw):
                observed.append(kw['environment'])
                return {**self.report(), 'realm_local_start': '2026-09-25 12:34:56'}, 0

            with patch.object(run.Databases, 'prepare', lambda self, **kw: None), \
                    patch.object(run.Databases, 'cleanup', lambda self: []), \
                    patch.object(run, 'run_process', side_effect=recording_process), \
                    patch.object(run.secrets, 'token_hex', return_value='012345abcdef'), \
                    patch.object(run, 'utc_now', return_value=datetime(2026, 9, 24, 22, 40, tzinfo=timezone.utc)), \
                    patch.dict(run.os.environ, {'TZ': 'Europe/Moscow'}):
                for name, scenario in (('noon', {**self.scenario, 'hour': 12}), ('plain', self.scenario)):
                    args = SimpleNamespace(
                        worldserver=directory / 'worldserver', config=config, mysql=directory / 'mysql',
                        mysqldump=directory / 'mysqldump', database_client_config=None, modules_config_dir=None,
                        server_modules_dir=directory / name / 'modules', output=directory / name,
                        startup_timeout=3, fresh_databases=True, refresh_world=False,
                        world_cache_dir=directory / 'cache', copy_workers=1)
                    self.assertEqual(run.execute(args, scenario), 0)
            self.assertEqual([environment['TZ'] for environment in observed], ['UTC+10:40', 'Europe/Moscow'])
            summaries = [run.read_json(directory / name / 'summary.json') for name in ('noon', 'plain')]
            self.assertEqual([summary.get('timezone') for summary in summaries], ['UTC+10:40', None])
            self.assertEqual({summary['realm_local_start'] for summary in summaries}, {'2026-09-25 12:34:56'})

    @unittest.skipUnless(hasattr(run.signal, 'SIGTERM'), 'SIGTERM is not available on this platform')
    def test_sigterm_handler_raises_and_previous_handler_is_restored(self):
        scenario = str(Path(__file__).parent / 'scenarios' / 'frostbolt.json')
        arguments = ['run', scenario, '--worldserver', 'w', '--config', 'c', '--mysql', 'm', '--mysqldump', 'd',
                     '--server-modules-dir', 'sm']
        previous_handler = run.signal.getsignal(run.signal.SIGTERM)
        installed_handlers = []

        def fake_execute(args, scenario):
            installed_handlers.append(run.signal.getsignal(run.signal.SIGTERM))
            return 0

        with patch.object(run, 'execute', side_effect=fake_execute), \
                patch('workflow.run_registered', side_effect=lambda args, scenario, execute: execute(args, scenario)):
            code = run.main(arguments)
        self.assertEqual(code, 0)
        self.assertEqual(len(installed_handlers), 1)
        self.assertIsNot(installed_handlers[0], previous_handler)
        with self.assertRaises(KeyboardInterrupt):
            installed_handlers[0](run.signal.SIGTERM, None)
        self.assertEqual(run.signal.getsignal(run.signal.SIGTERM), previous_handler)

    def test_ready_callback_releases_waiting_child_before_scenario(self):
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            script = directory / 'fake_server.py'
            script.write_text(
                'from pathlib import Path\nimport os, time\n'
                'assert "AC_UPDATES_ENABLE_DATABASES" not in os.environ\n'
                'Path("ready.json").write_text(\'{"status":"ready","run_id":"012345abcdef"}\')\n'
                'while not Path("start.json").exists():\n    time.sleep(0.01)\n'
                f'Path("result.json").write_text({json.dumps(json.dumps(self.report()))})\n', encoding='utf-8')
            observed = []

            def release(record):
                self.assertFalse((directory / 'result.json').exists())
                observed.append(record['run_id'])
                (directory / 'start.json').write_text('{}')

            with patch.dict(run.os.environ, {'AC_UPDATES_ENABLE_DATABASES': '0'}):
                report, returncode = run.run_process(
                    [sys.executable, str(script)], directory, directory / 'ready.json', directory / 'result.json',
                    '012345abcdef', 3, 3, on_ready=release,
                    environment=run.server_environment({'Updates.EnableDatabases': 7}))
            run.check_report(report, '012345abcdef', self.scenario, returncode)
            self.assertEqual(observed, ['012345abcdef'])


if __name__ == '__main__':
    unittest.main()
