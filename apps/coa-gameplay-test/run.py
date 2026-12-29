#!/usr/bin/env python3
CLI_DESCRIPTION = """Run gameplay scenarios in a dedicated worldserver with disposable local databases."""

import argparse
import configparser
from dataclasses import dataclass, field
from datetime import datetime, timezone
import hashlib
import io
import ipaddress
import json
import math
import os
from pathlib import Path
import re
import secrets
import shutil
import signal
import socket
import subprocess
import sys
import tempfile
import time

from world_cache import WorldCache, input_fingerprint, run_parallel

PUBLISHED_READ_SECONDS = 2
PUBLISHED_READ_RETRY_SECONDS = 0.01
ROOT = Path(__file__).resolve().parents[2]
CREATE_FLAGS = subprocess.CREATE_NO_WINDOW if os.name == 'nt' else 0
IDENTIFIER = re.compile(r'[A-Za-z_][A-Za-z0-9_]*\Z')
ACTOR_ID = re.compile(r'[a-z][a-z0-9_]{0,31}\Z')
LOCAL_HOSTS = {'127.0.0.1', 'localhost', '::1'}
HOURS_PER_DAY = 24
NATIVE_QUEST_LOG_SIZE = 25
MAX_QUEST_LOG_SIZE = 64
DUNGEON_DIFFICULTY_PERCENT = (5, 1100)
DUNGEON_DIFFICULTY_FIELDS = {
    'health', 'physical_damage', 'magic_damage',
    'boss_health', 'boss_physical_damage', 'boss_magic_damage',
}
MINUTES_PER_HOUR = 60
MINUTES_PER_DAY = HOURS_PER_DAY * MINUTES_PER_HOUR
TIMELINE_METRICS = {'timeline_count', 'timeline_first_ms', 'timeline_interval_min_ms', 'timeline_interval_max_ms',
                    'timeline_interval_median_ms'}
TIMELINE_EVENTS = {'cast', 'aura_applied', 'aura_removed', 'death', 'enter_combat', 'evade', 'spawn', 'boss_state',
                   'aura_stack'}
TIMELINE_FIELDS = {'event', 'source_entry', 'state', 'target_actors', 'exclude_target_actors'}
EVENT_TIME_METRICS = {'event_first_ms', 'event_interval_min_ms', 'event_interval_max_ms', 'event_interval_median_ms'}
EVENT_STREAMS = {'spell_damage', 'spell_heal', 'spell_energize', 'melee_hit'}
EVENT_TIME_FIELDS = {'stream', 'since_spell'}
ENCOUNTER_STATES = {'NOT_STARTED', 'IN_PROGRESS', 'FAIL', 'DONE', 'SPECIAL'}
MAX_ENCOUNTER_RADIUS = 200
MAX_NEAREST_CREATURE_RADIUS = 200
RAID_ROLES = {'tank', 'healer', 'melee', 'ranged'}
SYSTEM_MAIL_KINDS = {'postmaster', 'reward', 'recovery', 'refund', 'server', 'self'}
RAID_ROLE_FIELDS = {'rotation', 'heal_spell', 'taunt_spell', 'rotation_assist'}
SPAWN_PLACEMENT_METRICS = {'spawn_placement', 'spawn_ground_gap', 'spawn_submerged', 'spawn_display_state',
                            'spawn_stand_state', 'spawn_clearance', 'spawn_headroom', 'spawn_distance'}
POINT_PLACEMENT_METRICS = {'point_placement', 'point_ground_gap'}
PLACEMENT_VERDICT_METRICS = {'spawn_placement', 'point_placement'}
SPAWN_TYPES = {'creature', 'gameobject'}
MAX_PLACEMENT_TOLERANCE = 10
PLACEMENT_AUDIT_METRICS = {'placement_audit_spawns', 'placement_audit_anomalies', 'placement_audit_event_spawns'}
MAX_GAMEOBJECT_TYPE = 35
CHAT_TYPES = {
    'say', 'yell', 'emote', 'text_emote', 'whisper', 'party', 'party_leader', 'raid', 'raid_leader', 'raid_warning',
    'battleground', 'battleground_leader', 'guild', 'officer', 'channel', 'mail',
}
CHAT_LOG_FLAGS = ('chat_has_position', 'chat_has_group', 'chat_has_guild', 'chat_has_mail_id')
MAX_SPELL_MOD_OP = 46
MIN_MUTANT_PERCENT = -100
MAX_MUTANT_PERCENT = 10000
ECONOMY_EVENTS = {
    'vanity_store_buy', 'vanity_collect', 'vendor_buy', 'vendor_sell', 'vendor_buyback', 'bazaar_rotation_buy',
    'heirloom_token_buy', 'cache_open', 'ah_list', 'ah_cancel', 'ah_bid', 'ah_buyout', 'ah_sold', 'ah_expired', 'trade',
    'mail_send', 'mail_take', 'system_mail', 'tokens_earned', 'tokens_spent', 'item_destroy', 'highrisk_drop',
    'highrisk_claim', 'reward', 'store_buy',
}
SPELL_DAMAGE_METRICS = {'spell_damage_count', 'spell_damage_total', 'spell_damage_min', 'spell_damage_max'}
SPELL_HEAL_METRICS = {'spell_heal_count', 'spell_heal_total', 'spell_heal_min', 'spell_heal_max',
                      'spell_effective_heal_total'}
SPELL_EXTREMUM_METRICS = {'spell_damage_min', 'spell_damage_max', 'spell_heal_min', 'spell_heal_max'}
METRICS = TIMELINE_METRICS | EVENT_TIME_METRICS | SPELL_DAMAGE_METRICS | SPELL_HEAL_METRICS | {
    'spell_power_cost', 'position_o', 'avoidance_samples', 'spell_effect_kind', 'spell_effect_misc', 'movie_exists',
    'item_random_property', 'item_suffix_factor', 'item_enchantment', 'item_enchantment_duration', 'item_guid',
    'item_soulbound', 'item_duration', 'vanity_owned',
    'mana_regen', 'mana_regen_interrupted', 'resting', 'track_creature_type', 'free_for_all_pvp', 'pvp_flagged',
    'sent_mana_regen', 'sent_mana_regen_interrupted',
    'moving', 'spline_remaining_ms', 'spline_speed', 'water_walk', 'in_water', 'terrain_in_water', 'ground_height',
    'forced_forward', 'distance_2d',
    'point_distance_2d', 'point_line_of_sight', 'cast_remaining_ms', 'cast_pushback_ms',
    'melee_damage_count', 'melee_damage_total',
    'pet_power', 'pet_max_power', 'spell_energize_count', 'spell_energize_total',
    'xp', 'next_level_xp', 'skill_value', 'skill_maximum', 'lfg_dungeon_disabled', 'lfg_lock_status', 'lfg_state',
    'lfg_selected_dungeon_count', 'lfg_selected_dungeon', 'lfg_need_allowed', 'item_usable',
    'map_id', 'area_id', 'instance_id', 'battleground_queued', 'battleground_invited_max_level',
    'in_arena', 'arena_points', 'arena_team_members', 'arena_team_season_games', 'arena_team_season_wins',
    'battleground_team', 'battleground_status', 'team', 'name_query_race',
    'map_difficulty', 'nearby_creature_template', 'nearby_creature_max_health', 'nearby_creature_health_pct',
    'nearby_creature_sent_spellclick', 'nearby_creature_sent_gossip', 'nearby_creature_can_attack', 'nearby_creature_mount_display',
    'nearby_creature_selectable', 'nearby_creature_display', 'nearby_creature_scale', 'nearby_creature_aura_count', 'nearby_creature_at_client',
    'spawn_respawn_remaining',
    'spawn_placement', 'spawn_ground_gap', 'spawn_submerged', 'spawn_display_state', 'spawn_stand_state',
    'spawn_clearance', 'spawn_headroom', 'spawn_distance', 'point_placement', 'point_ground_gap',
    'placement_audit_spawns', 'placement_audit_anomalies',
    'placement_audit_event_spawns',
    'loot_gear_item_level',
    'position_x', 'position_y', 'position_z', 'object_scale',
    'view_level', 'sent_level', 'sent_max_health', 'sent_faction', 'sent_free_for_all_pvp', 'sent_visible_item',
    'level_for_target', 'reward_level_for_target', 'weapon_skill_for_target', 'defense_skill_for_target',
    'honor_points', 'battleground_output_ratio', 'scaled_output',
    'level_scaling_choice',
    'spell_mod_mutants',
    'sent_average_item_level', 'sent_average_item_level_count',
    'sent_loot_preview_flag', 'sent_loot_preview_flag_count',
    'creature_query_rank', 'creature_query_quest_item', 'quest_level', 'quest_xp',
    'quest_log_sent_level', 'quest_log_sent_level_count', 'quest_log_sent_xp', 'quest_offer_sent_xp', 'quest_query_scaled', 'quest_query_reward_choice',
    'quest_query_text_contains', 'quest_query_type', 'quest_query_sort',
    'health', 'health_pct', 'max_health', 'creature_type', 'respawn_remaining', 'power', 'max_power', 'alive', 'lootable', 'combat', 'can_attack', 'reaction_to', 'victim', 'unit_target', 'has_redirects', 'casting', 'level',
    'aura', 'aura_stacks', 'aura_charges', 'aura_duration_ms', 'aura_amount', 'aura_positive', 'aura_visible',
    'aura_seen_icons', 'aura_seen_count', 'aura_seen_group_icons',
    'carried_aura_count', 'applied_aura_count',
    'knows_spell', 'spell_rank', 'first_rank_spell', 'spell_active', 'has_talent', 'talent_points', 'active_talent_spec', 'cooldown_ms', 'vehicle_spell_cooldown_ms', 'spell_cooldown_packet_ms', 'spell_cooldown_modify_count', 'sent_aura_amount',
    'item_loot_releases',
    'global_cooldown_ms', 'spell_charges',
    'action_button', 'action_button_packed', 'persisted_action_button', 'item_count', 'carried_item_count',
    'carried_pool_item_count', 'carried_variant_item_count', 'carried_statless_armor_count',
    'client_knows_spell', 'client_spellbook_copies', 'client_cooldown_ready', 'client_cooldown_clears',
    'client_cooldown_blocked_casts', 'initial_spells_at', 'learned_spell_at',
    'skill_line_ability', 'skill_line_ability_at', 'skill_line_ability_race_mask', 'skill_line_after_initial',
    'skill_line_after_learned',
    'pool_variant_count', 'pool_retired_item_count', 'pool_row_count', 'pool_item_present',
    'pool_wieldable_item_count', 'cache_token_count', 'cache_token_stage', 'cache_token_present',
    'free_inventory_slots', 'mail_count', 'mail_item_count', 'mail_has_item', 'chat_log_rows', 'chat_log_dropped',
    'economy_log_rows', 'economy_log_queued', 'mail_money', 'mail_min_expire_days',
    'account_character_count', 'account_other_item_count', 'account_other_bank_item_count',
    'personal_bank_money', 'personal_bank_money_row', 'personal_bank_tab_rows',
    'account_other_mail_count', 'account_other_foreign_mail_count', 'account_other_at_login_flag',
    'mail_pool_item_count', 'notifications', 'notification_contains', 'area_message_contains',
    'bank_bag_slots', 'bank_shows', 'bank_item_count', 'guild_bank_tabs',
    'system_messages',
    'system_message_contains', 'whispers_received', 'whisper_contains', 'challenge_start_responses',
    'challenge_start_code',
    'owned_creature_scale', 'owned_creature_visible', 'owned_creature_display', 'owned_creature_virtual_item',
    'owned_creature_armor', 'owned_creature_stat', 'owned_creature_aura_max_duration_ms',
    'owned_creature_aura_type_count',
    'owned_creature_applied_aura_count', 'owned_creature_max_health',
    'owned_creature_health', 'owned_creature_health_modifier', 'power_type', 'active_power', 'unit_flag_set',
    'owned_creature_attack_time_ms', 'owned_creature_crit_chance',
    'owned_creature_run_speed_rate', 'owned_creature_attack_power', 'owned_creature_spell_power',
    'owned_creature_resistance', 'owned_creature_melee_hit_chance', 'owned_creature_cast_speed',
    'owned_creature_threat', 'owned_creature_power', 'owned_creature_threat_multiplier',
    'owned_creature_spell_crit_chance', 'owned_creature_school_spell_crit_chance', 'owned_creature_react_state',
    'melee_crit_chance_against', 'threat_multiplier', 'owned_aura',
    'unit_scale', 'combat_reach',
    'token_count', 'item_sell_price', 'item_quality', 'item_spell_ppm', 'monster_chat_count', 'creature_model_scale', 'creature_model_display',
    'taxi_node', 'in_flight', 'taxi_destination', 'stabled_pet_count', 'stable_result', 'pet_rows', 'permanent_instance_bind', 'instance_binds_listed', 'pet_entry', 'pet_aura_stacks', 'pet_aura_duration_ms', 'pet_is_banker', 'pet_display', 'pet_flags', 'pet_mirror_image', 'pet_name_is',
    'pet_native_display', 'race', 'faction', 'pet_scale', 'pet_knows_spell', 'pet_distance', 'pet_bearing',
    'pet_casting', 'pet_loading', 'pet_spell_bar_count',
    'controlled_aura_count', 'controlled_aura_min_damage', 'controlled_aura_max_damage',
    'owned_creature_count', 'owned_creature_remaining_ms', 'owned_creature_summon_count', 'owned_creature_spacing',
    'owned_creature_weapon_damage_min',
    'owned_creature_spell_hit_chance', 'owned_creature_attackable', 'owned_creature_sent_faction', 'owned_creature_victim',
    'owned_creature_distance_2d', 'owned_creature_combat_reach', 'owned_creature_position_x',
    'owned_creature_position_y', 'owned_creature_position_z',
    'owned_creature_copy_x', 'owned_creature_copy_y',
    'charm_entry', 'charm_distance', 'charm_aura_stacks', 'controls_self', 'charmed', 'viewpoint_entry', 'seer_entry', 'private_instance',
    'dynamic_object', 'dynamic_object_count', 'dynamic_object_duration_ms', 'dynamic_object_height',
    'dynamic_object_radius', 'dynamic_object_size', 'gossip_options', 'gossip_option_text',
    'owned_gameobject_count', 'gameobject_remaining_ms', 'gameobject_display', 'gameobject_scale', 'at_homebind', 'summon_pending',
    'spellbook_rows', 'spellbook_offers_spell', 'spellbook_covers_spell', 'spellbook_learned_alerts',
    'spellbook_buy_succeeded', 'spellbook_buy_failed',
    'spellbook_buys_granted', 'spellbook_unannounced_buys', 'spellbook_misannounced_buys',
    'spellbook_notify_rows', 'spellbook_notified_spells', 'spellbook_unnotified_buys',
    'trainer_list_packets', 'trainer_window_rows', 'trainer_window_state', 'trainer_window_ability',
    'vendor_list_packets', 'vendor_items', 'vendor_price', 'vendor_price_sum', 'vendor_extended_cost', 'vendor_stock',
    'spellbook_superseded_packets', 'spellbook_superseded_for', 'spellbook_loud_supersedes_for',
    'client_chat_lines_for', 'client_removals_keeping_buttons_for', 'client_placing_learns_for',
    'client_placing_supersedes_for', 'client_spell_rank_for', 'client_spell_caster_aura_for', 'client_spell_field',
    'client_spell_row_restored',
    'spellbook_client_notable', 'spellbook_notify_id_mismatches',
    'spellbook_cues_in_last_buy', 'spellbook_last_buy_cued',
    'spellbook_silent_buys', 'spellbook_multi_announced_buys',
    'cast_speed_multiplier', 'spell_crit_chance', 'spell_power_cost', 'skill_line_for_spell', 'spell_damage_done', 'melee_damage_done',
    'who_count', 'who_class', 'friend_status', 'friend_area', 'friend_notices',
    'player_name', 'name_lookup', 'loot_count', 'loot_entry', 'loot_received',
    'loot_offered_item_count', 'loot_unlooted_count', 'loot_source_entry', 'skinning_loot_chance', 'fishing_event_armed',
    'fishing_event_misses', 'corpse_loot_template', 'corpse_loot_min_gold', 'corpse_loot_max_gold',
    'loot_gold', 'loot_bloodforged', 'loot_required_level', 'loot_item_level', 'loot_base_entry', 'loot_item_armor',
    'carried_item_level', 'carried_item_required_level', 'carried_item_armor', 'carried_item_scaling_level',
    'carried_item_stat',
    'nearby_gameobject_count', 'nearby_gameobject_quest_active', 'nearby_gameobject_state', 'nearby_gameobject_scale',
    'nearby_gameobject_flags', 'nearby_gameobject_quest',
    'nearby_gameobject_display', 'nearby_gameobject_ground_offset', 'nearby_gameobject_orientation',
    'nearby_creature_count', 'nearest_creature_distance', 'nearby_creature_orientation', 'nearby_creature_facing_offset', 'nearby_creature_height',
    'map_creature_count',
    'map_creatures_below_floor',
    'nearby_gameobject_at_client', 'nearby_gameobject_client_activate',
    'voidportal_group',
    'carried_money', 'equipped_durability',
    'channel_object_entry',
    'quest_rewarded', 'has_achievement', 'achievement_criteria_progress', 'has_title', 'spell_damage_taken', 'melee_damage_taken', 'spell_healing_taken',
    'spell_hit_bonus_taken', 'rooted', 'stunned', 'distracted', 'school_prohibited', 'spell_cast_count',
    'spell_go_count',
    'cast_failure', 'guid_counter', 'game_time_ms',
    'stealth_detection', 'can_detect',
    'quest_status', 'quest_takeable', 'quest_objective_count', 'dialog_status',
    'quest_log_slot', 'quest_log_client_slot', 'quest_log_client_count', 'quest_log_has_room', 'quest_poi_count',
    'quest_log_sent_slot_at_extended_state',
    'ball_offer_count', 'ball_offers_quest',
    'ball_carried_count', 'ball_carried_quest', 'ball_turn_in_count', 'ball_turn_in_quest',
    'gossip_text',
    'stat', 'stat_exact', 'attack_power', 'ranged_attack_power', 'armor', 'item_armor_by_subclass',
    'has_aura_state', 'weapon_damage_min', 'weapon_damage_max',
    'resistance',
    'attack_timer_ms',
    'attack_time_ms', 'pet_attack_time_ms', 'run_speed_rate', 'flight_speed_rate', 'display_id', 'target_entry', 'mount_display_id',
    'display_of_creature',
    'vehicle_base_entry', 'vehicle_passengers', 'can_fly',
    'aura_amplitude_ms', 'melee_crit_chance', 'melee_crit_chance_refreshed', 'dodge_chance', 'parry_chance',
    'expertise', 'combat_rating',
    'spell_modifier', 'spell_cast_time_ms', 'client_cast_time_ms', 'client_attributes', 'client_spell_targets', 'spell_start_unit_target', 'spell_start_mechanic_immune', 'spell_max_range', 'spell_ignores_los', 'spell_max_stacks', 'spell_healing_done',
    'spell_duration_ms',
    'aura_crit_chance', 'aura_script_value', 'melee_hit_chance', 'spell_hit_chance', 'spell_power',
    'spell_done_crit_chance', 'spell_taken_crit_chance', 'spell_done_crit_chance_scripted', 'ranged_taken_crit_chance',
    'melee_crit_taken_chance', 'daze_taken_chance',
    'melee_spell_damage_done', 'melee_spell_damage_done_scripted', 'script_melee_damage_taken',
    'script_melee_hit_taken', 'script_melee_damage_dealt', 'script_spell_damage_dealt', 'script_periodic_damage_dealt',
    'script_damage_dealt',
    'script_spell_damage_taken', 'spell_id_for_difficulty', 'script_periodic_damage_taken', 'script_heal_received', 'spell_effect_value',
    'spell_effect_radius', 'spell_calc_amount_hooks',
    'block_chance', 'block_value', 'critical_block_chance', 'spell_critical_damage', 'armor_reduced_damage',
    'aoe_damage_taken', 'reputation', 'reputation_gain', 'spell_immune', 'spell_effect_immune', 'melee_attack_count',
    'melee_attacks_taken', 'melee_missed_taken', 'melee_attack_taken_last_ms',
    'melee_blocks_taken_count', 'melee_blocks_taken_total',
    'spell_log_count', 'spell_absorb_total', 'spell_resist_total',
    'spell_damage_with_resist_total',
    'spell_resist_chance', 'spell_uses_armor',
    'spell_heal_absorb_total',
    'equipped_item', 'visible_item', 'equip_result',
    'pet_aura_amount', 'pet_aura_amplitude_ms', 'pet_max_health', 'pet_stat', 'pet_health', 'pet_attack_power',
    'pet_melee_swings', 'pet_melee_crits', 'pet_melee_glancing', 'pet_melee_plain_count', 'pet_melee_plain_damage',
    'pet_melee_damage', 'pet_melee_hits', 'pet_melee_blocked', 'pet_melee_crit_damage',
    'owned_creature_damage_total', 'owned_creature_damage_count', 'owned_creature_attack_count',
    'owned_creature_avoided_count',
    'owned_creature_heal_count', 'owned_creature_heal_total', 'owned_creature_effective_heal_total',
    'pet_run_speed_rate',
    'distance', 'target_facing_offset', 'spawn_active', 'spawn_display', 'threat', 'threat_per_damage',
    'spell_proc_count', 'spell_proc_chance', 'spell_proc_cooldown_ms', 'aura_proc_rate', 'aura_proc_pair_rate',
    'temporary_spell_replacement',
    'aura_apply_count',
    'spell_family_flags',
    'creature_loot_quality_rate', 'creature_loot_item_rate', 'fishing_loot_item_rate', 'item_loot_item_rate', 'gameobject_loot_item_rate',
    'gameobject_loot_visible_item_rate', 'equipped_gear_loot_rate', 'forced_loot_count',
    'quest_menu_items', 'quest_menu_has', 'player_setting', 'world_state', 'server_packets', 'server_packet_u8', 'server_packet_u32',
    'server_packet_float', 'server_packet_contains', 'server_packet_u16', 'server_packet_guid_of',
    'server_packet_position_of',
    'known_entry_rank',
    'pet_autocast_enabled', 'pet_react_state', 'pet_free_talent_points', 'pet_player_react_state', 'combo_points', 'game_mode_mask', 'owned_creature_spell_proc_count',
    'owned_creature_spell_cast_count', 'owned_creature_total_cast_count',
    'player_class', 'cached_class', 'at_login_flag', 'wildcard_starter_spells_known', 'action_bar_unknown_spells',
    'wildcard_spells_known', 'wildcard_cards_pending', 'wildcard_cards_collected', 'wildcard_roll_cards_set',
    'wildcard_roll_cards_used', 'wildcard_bonus_pack_progress',
    'healing_power', 'swim_speed_rate', 'skill_bonus',
    'combat_rating_bonus',
    'creature_cast_result',
    'melee_misses_dealt', 'melee_dodges_dealt', 'melee_parries_dealt',
}
MELEE_OUTCOME_METRICS = {'melee_damage_count', 'melee_damage_total'}
MAX_VICTIM_STATE = 8
PLAYER_STAT_METRICS = SPELL_DAMAGE_METRICS | SPELL_HEAL_METRICS | {
    'mana_regen', 'mana_regen_interrupted', 'resting', 'track_creature_type', 'free_for_all_pvp',
    'sent_mana_regen', 'sent_mana_regen_interrupted',
    'spell_go_count',
    'global_cooldown_ms',
    'melee_damage_count',
    'melee_damage_total',
    'melee_misses_dealt', 'melee_dodges_dealt', 'melee_parries_dealt',
    'pet_power', 'pet_max_power', 'spell_energize_count', 'spell_energize_total',
    'melee_crit_chance', 'melee_crit_chance_refreshed', 'dodge_chance', 'parry_chance', 'expertise',
    'combat_rating', 'combat_rating_bonus',
    'spell_modifier', 'spell_cast_time_ms', 'client_cast_time_ms', 'client_attributes', 'client_spell_targets', 'spell_start_unit_target', 'spell_start_mechanic_immune', 'spell_max_range', 'spell_ignores_los', 'spell_max_stacks', 'spell_healing_done',
    'spell_duration_ms',
    'spell_family_flags',
    'melee_hit_chance', 'spell_power', 'healing_power', 'spell_done_crit_chance',
    'spell_taken_crit_chance', 'spell_done_crit_chance_scripted', 'melee_spell_damage_done',
    'melee_spell_damage_done_scripted',
    'script_melee_damage_taken', 'script_melee_hit_taken', 'script_melee_damage_dealt',
    'script_spell_damage_dealt', 'script_periodic_damage_dealt', 'script_damage_dealt',
    'script_spell_damage_taken', 'spell_id_for_difficulty',
    'script_periodic_damage_taken', 'script_heal_received', 'spell_effect_value', 'spell_effect_radius',
    'spell_calc_amount_hooks',
    'block_chance', 'block_value', 'critical_block_chance', 'spell_critical_damage', 'armor_reduced_damage',
    'aoe_damage_taken', 'reputation', 'reputation_gain', 'melee_attack_count',
    'melee_attacks_taken', 'melee_missed_taken', 'melee_attack_taken_last_ms',
    'melee_blocks_taken_count', 'melee_blocks_taken_total',
    'spell_log_count', 'spell_absorb_total', 'spell_resist_total',
    'spell_damage_with_resist_total',
    'spell_resist_chance', 'spell_uses_armor',
    'spell_heal_absorb_total',
    'equipped_item', 'visible_item', 'equip_result',
    'pet_aura_amount', 'pet_aura_amplitude_ms', 'pet_aura_duration_ms', 'pet_max_health', 'pet_stat', 'pet_health',
    'pet_attack_power',
    'pet_melee_swings', 'pet_melee_crits', 'pet_melee_glancing', 'pet_melee_plain_count', 'pet_melee_plain_damage',
    'pet_melee_damage', 'pet_melee_hits', 'pet_melee_blocked', 'pet_melee_crit_damage',
    'owned_creature_damage_total', 'owned_creature_damage_count', 'owned_creature_attack_count',
    'owned_creature_avoided_count',
    'owned_creature_heal_count', 'owned_creature_heal_total', 'owned_creature_effective_heal_total',
    'pet_run_speed_rate',
}
METRIC_FIELDS = {'actor', 'metric', 'notice', 'spell', 'power', 'field', 'mask', 'caster', 'effect', 'item', 'entry',
                 'button', 'relative_to', 'ratio_to', 'target', 'quest', 'id', 'stat', 'aura_state', 'school', 'hand',
                 'rating', 'op', 'subclass', 'part', 'variable', 'aura_type',
                 'base', 'key', 'index', 'pet', 'critical', 'target_pet', 'periodic', 'name', 'text',
                 'min_distance', 'owner_display', 'creator_only', 'caster_entry', 'ranged_weapon_subclass',
                 'sheath_state', 'skill', 'amount', 'healing', 'absorb',
                 'cache', 'table', 'exclude', 'dungeon', 'source', 'opcode', 'from', 'slot', 'achievement', 'criteria', 'title',
                 'type_mask', 'hit_mask', 'spell_type_mask', 'items',
                 'phase_mask', 'trigger_spell', 'trials', 'incoming', 'heal', 'quality', 'heroic', 'attack_type',
                 'other_spell', 'other_item', 'outcome', 'difficulty',
                 'row', 'offset', 'skip_strings', 'from_end', 'x', 'y', 'min_required_level', 'max_required_level',
                 'flat_coefficient_modifier', 'dominant_stat', 'off_stat', 'below_armor_class', 'unwearable', 'tank_stats', 'reference', 'in_container', 'spells',
                 'inventory_type', 'min_level', 'max_level', 'min_home_distance', 'spawn', 'entries', 'dead', 'radius',
                 'chat_type', 'chat_text', 'chat_target', 'chat_channel', 'chat_subject', 'chat_emote', 'chat_name',
                 'chat_target_name', *CHAT_LOG_FLAGS,
                 'economy_event',
                 'economy_save', 'economy_count', 'economy_gold', 'economy_tokens', 'economy_cost_item',
                 'economy_cost_count', 'economy_source', 'economy_min_tokens', 'economy_other', 'economy_other_account',
                 'economy_item_of',
                  'guid', 'spawn_type', 'tolerance', 'map', 'z', 'glancing', 'blocked', 'resisted', 'victim_state',
                  'school_mask', 'rolls', 'stacks', 'target_entry', 'owned_entry', 'triggered', 'cumulative',
                  'quest_loot', 'block_kind', 'bank_kind', 'owner_id'} \
    | TIMELINE_FIELDS | EVENT_TIME_FIELDS
ACTIONS = {
    'stop_attack': ({'actor'}, {'actor'}),
    'set_moving': ({'actor', 'enabled'}, {'actor', 'enabled', 'flag', 'unit_state'}),
    'relocate': ({'actor'}, {'actor', 'dx', 'dy', 'dz', 'around_owner', 'around_entry', 'radius', 'edge_offset',
                             'bearing'}),
    'relocate_to_creature': ({'actor', 'entry'}, {'actor', 'entry', 'radius'}),
    'fall': ({'actor', 'height'}, {'actor', 'height'}),
    'level_scaling_packet': ({'actor', 'value'}, {'actor', 'value'}),
    'client_packet': ({'actor', 'opcode'},
                      {'actor', 'opcode', 'fields', 'consumed', 'early', 'cast_before', 'pet_loading_before',
                       'process_queued'}),
    'discover_taxi_node': ({'actor', 'entry'}, {'actor', 'entry'}),
    'specialization': ({'actor', 'id'}, {'actor', 'id', 'entries', 'refused'}),
    'advancement_rank': ({'actor', 'entry', 'rank'}, {'actor', 'entry', 'rank', 'refused'}),
    'apply_appearances': ({'actor', 'selection'}, {'actor', 'selection'}),
    'sell_item': ({'actor', 'entry', 'item'}, {'actor', 'entry', 'item', 'count'}),
    'dungeon_difficulty_packet': ({'actor', 'value'}, {'actor', 'value'}),
    'ascension_dungeon_difficulty_packet': ({'actor', 'value'}, {'actor', 'value'}),
    'raid_difficulty_packet': ({'actor', 'value'}, {'actor', 'value'}),
    'instance_lock_response': ({'actor', 'accept'}, {'actor', 'accept'}),
    'console': ({'command'}, {'command', 'restore'}),
    'arena_season': ({'active'}, {'active'}),
    'game_event': ({'event', 'active'}, {'event', 'active'}),
    'ping_enabled': ({'enabled'}, {'enabled'}),
    'boss_spell_health_scaling': ({'enabled'}, {'enabled'}),
    'placement_audit': ({'map'}, {'map', 'zone', 'tolerance', 'gameobject_types'}),
    'command': ({'actor', 'command'}, {'actor', 'command', 'rejected'}),
    'whisper': ({'actor', 'to', 'text'}, {'actor', 'to', 'text', 'language', 'repeat'}),
    'addon_message': ({'actor', 'prefix', 'text'}, {'actor', 'prefix', 'text'}),
    'chat_log_cleanup': ({'actor', 'days_ahead'}, {'actor', 'days_ahead', 'background'}),
    'wait': ({'ms'}, {'ms'}),
    'snapshot': ({'actor', 'metric', 'save_as'}, METRIC_FIELDS | {'save_as'}),
    'assert': ({'actor', 'metric'}, METRIC_FIELDS | {'equals', 'min', 'max', 'within_ms'}),
    'learn': ({'actor', 'spell'}, {'actor', 'spell'}),
    'set_action_button': ({'actor', 'button'}, {'actor', 'spell', 'button', 'wildcard_slot'}),
    'grant_resource': ({'actor', 'spell'}, {'actor', 'spell', 'amount'}),
    'unlearn': ({'actor', 'spell'}, {'actor', 'spell', 'all_specs'}),
    'spell_mod_mutant': ({'actor', 'spell', 'op', 'percent'}, {'actor', 'spell', 'op', 'percent'}),
    'money': ({'actor', 'copper'}, {'actor', 'copper'}),
    'repair_at': ({'actor', 'owner', 'entry'}, {'actor', 'owner', 'entry'}),
    'durability_loss': ({'actor', 'percent'}, {'actor', 'percent'}),
    'set_aura': ({'actor', 'spell', 'stacks'}, {'actor', 'spell', 'stacks', 'pet', 'owned_entry', 'caster', 'target',
                                              'effect', 'amount', 'refusable'}),
    'cancel_aura': ({'actor', 'spell'}, {'actor', 'spell'}),
    'cancel_mount': ({'actor'}, {'actor'}),
    'cast': ({'actor', 'spell'}, {'actor', 'spell', 'target', 'destination', 'target_pet', 'target_item',
                                  'target_gameobject', 'target_owned_entry', 'target_owner', 'ignore_gcd',
                                  'allowed_refusal', 'destination_unit', 'triggered'}),
    'cast_until_aura': ({'actor', 'spell', 'aura', 'every_ms', 'max_casts'},
                        {'actor', 'spell', 'target', 'aura', 'every_ms', 'max_casts', 'cast_power', 'power',
                         'reset_cooldown', 'stop_target'}),
    'cast_until_owned_creature': ({'actor', 'spell', 'entry', 'every_ms', 'max_casts'},
                                  {'actor', 'spell', 'target', 'entry', 'every_ms', 'max_casts', 'cast_power', 'power',
                                   'reset_cooldown'}),
    'attack_until_swings': ({'actor', 'target', 'swings', 'timeout_ms'},
                            {'actor', 'target', 'swings', 'timeout_ms', 'hand'}),
    'creature_attack': ({'actor'}, {'actor', 'target', 'stop'}),
    'cast_no_target': ({'actor', 'spell'}, {'actor', 'spell'}),
    'attack': ({'actor', 'target'}, {'actor', 'target', 'pet'}),
    'pvp': ({'actor', 'enabled'}, {'actor', 'enabled', 'expect_flag'}),
    'group': ({'actor', 'target'}, {'actor', 'target', 'loot_method', 'master_looter', 'raid'}),
    'guild': ({'actor', 'members'}, {'actor', 'members', 'name'}),
    'lfg_dungeon': ({'actor', 'dungeon'}, {'actor', 'dungeon', 'loot_method'}),
    'lfg_teleport': ({'actor'}, {'actor', 'out'}),
    'lfg_join': ({'actor', 'dungeons', 'roles'}, {'actor', 'dungeons', 'roles'}),
    'lfg_set_roles': ({'actor', 'roles'}, {'actor', 'roles'}),
    'lfg_accept': ({'actor'}, {'actor'}),
    'lfg_final_credit': ({'actor'}, {'actor'}),
    'end_battleground': ({'actor', 'winner'}, {'actor', 'winner'}),
    'encounter_credit': ({'actor', 'entry'}, {'actor', 'entry'}),
    'encounter_start': ({'actor', 'boss_entry'}, {'actor', 'boss_entry', 'radius'}),
    'leave_group': ({'actor'}, {'actor'}),
    'ignore': ({'actor', 'target'}, {'actor', 'target'}),
    'befriend': ({'actor', 'target'}, {'actor', 'target'}),
    'add_friend': ({'actor', 'target'}, {'actor', 'target'}),
    'remove_friend': ({'actor', 'target'}, {'actor', 'target'}),
    'die': ({'actor'}, {'actor', 'revived', 'pet'}),
    'release_spirit': ({'actor'}, {'actor', 'refused'}),
    'cast_charm': ({'actor', 'spell'}, {'actor', 'spell', 'target', 'pet', 'destination', 'destination_unit',
                                        'trajectory'}),
    'gossip_hello': ({'actor'}, {'actor', 'target', 'entry'}),
    'banker_activate': ({'actor'}, {'actor', 'target', 'owner', 'entry'}),
    'personal_bank_open': ({'actor', 'entry'}, {'actor', 'entry'}),
    'personal_bank_deposit_money': ({'actor', 'entry', 'copper'}, {'actor', 'entry', 'copper'}),
    'personal_bank_buy_tab': ({'actor', 'entry', 'tab'}, {'actor', 'entry', 'tab'}),
    'personal_bank_store_money': ({'actor', 'bank_kind', 'copper'}, {'actor', 'bank_kind', 'copper', 'owner_id'}),
    'personal_bank_refund': ({'actor'}, {'actor'}),
    'personal_bank_swap': ({'actor', 'entry', 'direction'},
                           {'actor', 'entry', 'direction', 'item', 'slot', 'count', 'inventory_slot'}),
    'binder_activate': ({'actor'}, {'actor', 'target', 'owner', 'entry'}),
    'destroy_item': ({'actor', 'item'}, {'actor', 'item'}),
    'forget_vanity': ({'actor', 'item'}, {'actor', 'item'}),
    'economy_log_cleanup': ({'actor', 'days_ahead'}, {'actor', 'days_ahead', 'background'}),
    'economy_log_keep_days': ({'actor', 'days'}, {'actor', 'days'}),
    'system_mail': ({'actor', 'item', 'kind'}, {'actor', 'item', 'kind'}),
    'start_challenge': ({'actor', 'challenge', 'level'}, {'actor', 'challenge', 'level'}),
    'stop_challenge': ({'actor', 'challenge'}, {'actor', 'challenge'}),
    'area_trigger': ({'actor', 'id'}, {'actor', 'id'}),
    'trainer_buy': ({'actor', 'spell'}, {'actor', 'spell', 'target'}),
    'pet_autocast': ({'actor', 'spell', 'enabled'}, {'actor', 'spell', 'enabled', 'via'}),
    'pet_stance': ({'actor', 'stance'}, {'actor', 'stance'}),
    'gossip_select': ({'actor', 'option'}, {'actor', 'option', 'code', 'code_actor'}),
    'who': ({'actor'}, {'actor', 'target', 'race_mask', 'class_mask'}),
    'open_item': ({'actor', 'item'}, {'actor', 'item'}),
    'collect_loot': ({'actor'}, {'actor', 'all', 'target'}),
    'close_loot': ({'actor'}, {'actor'}),
    'set_money': ({'actor', 'value'}, {'actor', 'value'}),
    'set_honor': ({'actor', 'value'}, {'actor', 'value'}),
    'add_at_login_flag': ({'actor', 'id'}, {'actor', 'id'}),
    'set_player_setting': ({'actor', 'source', 'index', 'value'}, {'actor', 'source', 'index', 'value'}),
    'set_phase': ({'actor'}, {'actor', 'value'}),
    'use_nearby_gameobject': ({'actor'}, {'actor', 'entry', 'entries', 'owner', 'nearest'}),
    'voidportal': ({'actor', 'op'}, {'actor', 'op', 'group', 'spawn', 'success'}),
    'spell_click_nearby': ({'actor', 'entry'}, {'actor', 'entry'}),
    'attack_owned_creature': ({'actor', 'target', 'entry'}, {'actor', 'target', 'entry'}),
    'move_point': ({'actor', 'dx'}, {'actor', 'dx', 'dy'}),
    'attack_nearby': ({'actor', 'entry'}, {'actor', 'entry', 'kill', 'all', 'radius', 'damage_pct'}),
    'select': ({'actor', 'target'}, {'actor', 'target'}),
    'select_nearby': ({'actor', 'entry'}, {'actor', 'entry', 'radius'}),
    'minion_kill': ({'actor', 'minion', 'target'}, {'actor', 'minion', 'target'}),
    'summon': ({'actor', 'as', 'entry'}, {'actor', 'as', 'entry', 'distance', 'ai_action', 'unowned'}),
    'bind_nearby': ({'actor', 'as', 'entry'}, {'actor', 'as', 'entry', 'radius'}),
    'loot_nearby': ({'actor', 'entry'}, {'actor', 'entry'}),
    'loot_creature': ({'actor', 'target'}, {'actor', 'target'}),
    'loot_slot': ({'actor'}, {'actor', 'slot', 'item'}),
    'loot_money': ({'actor'}, {'actor'}),
    'loot_roll': ({'actor', 'item', 'vote'}, {'actor', 'item', 'vote'}),
    'start_group_loot': ({'actor', 'target', 'item'}, {'actor', 'target', 'item', 'money'}),
    'master_loot_give': ({'actor', 'item', 'target'}, {'actor', 'item', 'target'}),
    'send_mail': ({'actor', 'target'}, {'actor', 'target'}),
    'prepare_quest': ({'actor', 'quest'}, {'actor', 'quest', 'complete'}),
    'reward_quest': ({'actor', 'quest'}, {'actor', 'quest', 'choice'}),
    'restore_quest_spells': ({'actor'}, {'actor'}),
    'login_hooks': ({'actor'}, {'actor'}),
    'relog': ({'actor'}, {'actor', 'race', 'offline_seconds', 'logout_repop'}),
    'reconnect': ({'actor'}, {'actor'}),
    'talent': ({'actor', 'talent', 'rank'}, {'actor', 'talent', 'rank', 'command'}),
    'reset_talents': ({'actor'}, {'actor'}),
    'add_item': ({'actor', 'item'}, {'actor', 'item', 'count'}),
    'add_bank_item': ({'actor', 'item'}, {'actor', 'item', 'count'}),
    'set_item_random_property': ({'actor', 'item', 'property'}, {'actor', 'item', 'property'}),
    'fill_bags': ({'actor'}, {'actor', 'slots'}),
    'equip': ({'actor', 'item', 'slot'}, {'actor', 'item', 'slot', 'rejected'}),
    'auto_equip': ({'actor', 'item'}, {'actor', 'item'}),
    'use_item': ({'actor', 'item', 'spell'}, {'actor', 'item', 'spell', 'target', 'target_item',
                                              'target_gameobject', 'destination', 'destination_unit'}),
    'use_gameobject': ({'actor', 'entry'}, {'actor', 'entry', 'owner', 'nearest'}),
    'summon_gameobject': ({'actor', 'entry'}, {'actor', 'entry', 'distance', 'duration_s'}),
    'hook_fish': ({'actor'}, {'actor', 'distance'}),
    'loot_gameobject': ({'actor', 'entry'}, {'actor', 'entry'}),
    'mapless_loot_hook': ({'actor', 'store'}, {'actor', 'store'}),
    'set_skill': ({'actor', 'skill', 'value', 'maximum'}, {'actor', 'skill', 'value', 'maximum', 'refresh_stats'}),
    'gather_skill': ({'actor', 'skill', 'required'}, {'actor', 'skill', 'required'}),
    'give_xp': ({'actor', 'amount'}, {'actor', 'amount'}),
    'set_xp_enabled': ({'actor', 'enabled'}, {'actor', 'enabled'}),
    'set_level': ({'actor', 'value'}, {'actor', 'value'}),
    'complete_achievement': ({'actor', 'achievement'}, {'actor', 'achievement', 'stored'}),
    'store_criteria_progress': ({'actor', 'criteria', 'count'}, {'actor', 'criteria', 'count'}),
    'set_reputation': ({'actor', 'id', 'value'}, {'actor', 'id', 'value'}),
    'set_health': ({'actor', 'value'}, {'actor', 'value', 'pet', 'maximum'}),
    'set_health_pct': ({'actor', 'pct'}, {'actor', 'pct', 'entry', 'target'}),
    'set_combat_avoidance': ({'actor'}, {'actor', 'target', 'dodge', 'parry', 'block', 'rejected'}),
    'reset_cooldown': ({'actor', 'spell'}, {'actor', 'spell'}),
    'restore_charges': ({'actor', 'spell'}, {'actor', 'spell'}),
    'clear_diminishing': ({'actor'}, {'actor', 'target'}),
    'set_power': ({'actor', 'value'}, {'actor', 'value', 'power', 'pet', 'target'}),
    'teleport': ({'actor', 'map', 'x', 'y', 'z'}, {'actor', 'map', 'x', 'y', 'z', 'o', 'ignore_access', 'keep_combat'}),
    'teleport_to_spawn': ({'actor', 'guid'}, {'actor', 'guid'}),
    'quest_accept': ({'actor', 'quest'}, {'actor', 'quest', 'entry', 'gameobject', 'item'}),
    'quest_open': ({'actor', 'quest', 'entry'}, {'actor', 'quest', 'entry'}),
    'quest_click': ({'actor', 'quest', 'entry'}, {'actor', 'quest', 'entry'}),
    'quest_complete': ({'actor', 'quest'}, {'actor', 'quest'}),
    'quest_abandon': ({'actor', 'quest'}, {'actor', 'quest', 'slot'}),
    'quest_turn_in': ({'actor', 'quest'}, {'actor', 'quest', 'entry', 'gameobject', 'reward'}),
}


def require(condition, message):
    if not condition:
        raise ValueError(message)


def keys(value, required, allowed, where):
    require(isinstance(value, dict), f'{where}: expected an object')
    require(required <= value.keys(), f'{where}: missing {sorted(required - value.keys())}')
    require(value.keys() <= allowed, f'{where}: unknown fields {sorted(value.keys() - allowed)}')


def valid_address(text):
    try:
        ipaddress.ip_address(text)
    except ValueError:
        return False
    return True


def number(value, where, minimum=None, maximum=None, integer=False):
    require(type(value) in (int, float) and math.isfinite(value), f'{where}: expected a finite number')
    require(not integer or type(value) is int, f'{where}: expected an integer')
    require(minimum is None or value >= minimum, f'{where}: value is too small')
    require(maximum is None or value <= maximum, f'{where}: value is too large')


def unique_object(pairs):
    result = {}
    for key, value in pairs:
        require(key not in result, f'Duplicate JSON key: {key}')
        result[key] = value
    return result


def decode_json(data):
    text = io.TextIOWrapper(io.BytesIO(data), encoding='utf-8-sig').read()
    return json.loads(text, object_pairs_hook=unique_object)


def read_json(path):
    return decode_json(Path(path).read_bytes())


def read_published_json(path):
    deadline = time.monotonic() + PUBLISHED_READ_SECONDS
    while True:
        try:
            return read_json(path)
        except PermissionError:
            if time.monotonic() >= deadline:
                raise
            time.sleep(PUBLISHED_READ_RETRY_SECONDS)


def validate_timeline_step(step, where, encounter_started, actor_ids):
    require(encounter_started, f'{where}: timeline metrics need an earlier encounter_start')
    event = step.get('event')
    require(isinstance(event, str) and event in TIMELINE_EVENTS, f'{where}: timeline metric needs a known event')
    for field in ('spell', 'source_entry'):
        if field in step:
            number(step[field], f'{where}.{field}', 1, 2**32 - 1, True)
    if 'state' in step:
        state = step['state']
        require(event == 'boss_state' and isinstance(state, str) and state in ENCOUNTER_STATES,
                f'{where}: state needs the boss_state event and a known encounter state')
    for field in ('target_actors', 'exclude_target_actors'):
        if field in step:
            actors = step[field]
            require(isinstance(actors, list) and actors
                    and all(isinstance(actor, str) and actor in actor_ids for actor in actors)
                    and len(set(actors)) == len(actors), f'{where}: {field} must list distinct known actors')


def validate_event_time_step(step, where, actor_ids, player_ids):
    require(step['actor'] in player_ids, f'{where}: event time metrics read a player actor\'s recorded events')
    stream = step.get('stream')
    require(isinstance(stream, str) and stream in EVENT_STREAMS, f'{where}: event time metric needs a known stream')
    melee = stream == 'melee_hit'
    if melee:
        for field in ('spell', 'caster', 'target'):
            require(field not in step, f'{where}: melee_hit records the actor\'s own swings without {field}')
    else:
        number(step.get('spell'), f'{where}.spell', 1, 2**32 - 1, True)
        require('hand' not in step, f'{where}: hand only filters melee_hit')
    for field in ('caster', 'target'):
        if field in step:
            require(step[field] in actor_ids, f'{where}: {field} must be a scenario unit')
    if 'critical' in step:
        require(stream != 'spell_energize', f'{where}: energize events carry no critical flag')
    if 'hand' in step:
        number(step['hand'], f'{where}.hand', 0, 1, True)
    if 'since_spell' in step:
        number(step['since_spell'], f'{where}.since_spell', 1, 2**32 - 1, True)
    require(step['metric'] != 'event_first_ms' or 'since_spell' in step,
            f'{where}: event_first_ms needs since_spell')


MAX_PLAYERS = {1: 8, 2: 25}
MAX_TIMEOUT_MS = {1: 600000, 2: 1200000}
MAX_SIMULATED_TIMEOUT_MS = {1: 7200000, 2: 7200000}
REAL_CLOCK = 'real'
SIMULATED_CLOCK = 'simulated'


def timeout_cap(schema, clock):
    return (MAX_SIMULATED_TIMEOUT_MS if clock == SIMULATED_CLOCK else MAX_TIMEOUT_MS)[schema]


def placement_tolerance(value, where):
    number(value, where, 0, MAX_PLACEMENT_TOLERANCE)
    require(value > 0, f'{where}: value is too small')


def validate_placement_metric(step, where, player_ids):
    metric = step['metric']
    if metric in SPAWN_PLACEMENT_METRICS:
        require(step['actor'] in player_ids, f'{where}: spawn placement metric needs a player')
        number(step.get('guid'), f'{where}.guid', 1, 2**32 - 1, True)
        require(step.get('spawn_type') in SPAWN_TYPES, f'{where}: spawn_type must be creature or gameobject')
    elif metric == 'spawn_respawn_remaining':
        require('guid' not in step, f'{where}: guid only applies to spawn placement metrics')
        require(step.get('spawn_type', 'creature') in SPAWN_TYPES,
                f'{where}: spawn_type must be creature or gameobject')
    else:
        require(not {'guid', 'spawn_type'} & step.keys(), f'{where}: guid and spawn_type only apply to spawn metrics')
    if metric in POINT_PLACEMENT_METRICS:
        require(step['actor'] in player_ids, f'{where}: point placement metric needs a player')
        number(step.get('map'), f'{where}.map', 0, 2**31 - 1, True)
        number(step.get('z'), f'{where}.z', -17000, 17000)
    elif metric in {'spawn_distance', 'point_line_of_sight'}:
        require('map' not in step, f'{where}: map only applies to point placement metrics')
        number(step.get('z'), f'{where}.z', -17000, 17000)
    else:
        require(not {'map', 'z'} & step.keys(), f'{where}: map and z only apply to point placement metrics')
    if metric in PLACEMENT_VERDICT_METRICS:
        placement_tolerance(step.get('tolerance'), f'{where}.tolerance')
    else:
        require('tolerance' not in step, f'{where}: tolerance only applies to placement verdicts')


def validate_placement_audit(step, where):
    number(step['map'], f'{where}.map', 0, 2**31 - 1, True)
    if 'zone' in step:
        number(step['zone'], f'{where}.zone', 1, 2**31 - 1, True)
    if 'tolerance' in step:
        placement_tolerance(step['tolerance'], f'{where}.tolerance')
    if 'gameobject_types' in step:
        types = step['gameobject_types']
        require(type(types) is list and types and len(set(map(repr, types))) == len(types),
                f'{where}: gameobject_types must list distinct types')
        for index, value in enumerate(types):
            number(value, f'{where}.gameobject_types[{index}]', 0, MAX_GAMEOBJECT_TYPE, True)


def validate_spell_mod_mutant(step, where, player_ids):
    require(step['actor'] in player_ids, f'{where}: a spell modifier mutant needs a player')
    number(step['spell'], f'{where}.spell', 1, 2**31 - 1, True)
    number(step['op'], f'{where}.op', 0, MAX_SPELL_MOD_OP, True)
    number(step['percent'], f'{where}.percent', MIN_MUTANT_PERCENT, MAX_MUTANT_PERCENT, True)
    require(step['percent'] != 0, f'{where}: a mutant percent of 0 changes nothing')


def validate_raid_role(player):
    if 'role' not in player:
        require(not RAID_ROLE_FIELDS & player.keys(), f'{sorted(RAID_ROLE_FIELDS)} need a player role')
        return
    role = player['role']
    require(isinstance(role, str) and role in RAID_ROLES, f'role must be one of {sorted(RAID_ROLES)}')
    require(type(player.get('rotation_assist', False)) is bool, 'rotation_assist must be boolean')
    for field in ('heal_spell', 'taunt_spell'):
        if field in player:
            number(player[field], field, 1, 2**32 - 1, True)
    require(('heal_spell' in player) == (role == 'healer'), 'heal_spell is required for a healer and only for one')
    require(role == 'tank' or 'taunt_spell' not in player, 'taunt_spell is only for a tank')
    require(role != 'healer' or 'rotation' not in player, 'A healer casts heal_spell, not a rotation')
    require(role != 'ranged' or 'rotation' in player, 'A ranged role needs a rotation')
    if 'rotation' not in player:
        return
    rotation = player['rotation']
    require(isinstance(rotation, list) and rotation, 'rotation must be a non-empty list of spell ids')
    for spell in rotation:
        number(spell, 'rotation', 1, 2**32 - 1, True)
    require(len(set(rotation)) == len(rotation), 'rotation must not repeat a spell')


def validate(scenario, clock=REAL_CLOCK):
    keys(scenario, {'schema', 'name', 'players', 'steps'},
         {'schema', 'name', 'players', 'creatures', 'steps', 'timeout_ms', 'location', 'contract', 'hour',
          'creature_scaling', 'ptr_character_copy', 'ptr_character_copy_interruption', 'vanity_ownership',
          'two_side', 'class_model', 'creature_loot_rows',
          'quest_log_size', 'max_player_level', 'lfg_mail_item_on_full_inventory',
          'chat_log', 'chat_log_max_pending',
          'battleground_kill_xp', 'battleground_rank_catch_up', 'battleground_class_tuning_follow_lift',
          'battleground_stat_term_parity', 'class_tuning_overrides', 'economy_log', 'dungeon_difficulty',
          'ping_enabled', 'toggle_xp_disabled', 'high_risk_materials_guaranteed', 'fishing_events'},
         'scenario')
    schema = scenario['schema']
    require(type(schema) is int and schema in MAX_PLAYERS, 'Unsupported scenario schema')
    require(isinstance(scenario['name'], str) and scenario['name'].strip(), 'Scenario needs a name')
    number(scenario.get('timeout_ms', 90000), 'timeout_ms', 1, timeout_cap(schema, clock), True)
    if 'hour' in scenario:
        number(scenario['hour'], 'hour', 0, HOURS_PER_DAY - 1, True)
    require(type(scenario.get('creature_scaling', False)) is bool, 'creature_scaling must be boolean')
    require(type(scenario.get('chat_log', False)) is bool, 'chat_log must be boolean')
    require(type(scenario.get('ping_enabled', False)) is bool, 'ping_enabled must be boolean')
    if 'chat_log_max_pending' in scenario:
        require(scenario.get('chat_log') is True, 'chat_log_max_pending needs chat_log')
        number(scenario['chat_log_max_pending'], 'chat_log_max_pending', 1, 1000000, True)
    require(type(scenario.get('battleground_kill_xp', False)) is bool, 'battleground_kill_xp must be boolean')
    require(type(scenario.get('high_risk_materials_guaranteed', False)) is bool,
            'high_risk_materials_guaranteed must be boolean')
    require(type(scenario.get('toggle_xp_disabled', False)) is bool, 'toggle_xp_disabled must be boolean')
    if 'fishing_events' in scenario:
        fishing = scenario['fishing_events']
        keys(fishing, set(), {'enable', 'chance', 'contest_chance', 'cooldown_seconds', 'pity_catches'},
             'fishing_events')
        require(type(fishing.get('enable', False)) is bool, 'fishing_events.enable must be boolean')
        for name in ('chance', 'contest_chance'):
            number(fishing.get(name, 0), f'fishing_events.{name}', 0, 100)
        for name in ('cooldown_seconds', 'pity_catches'):
            number(fishing.get(name, 0), f'fishing_events.{name}', 0, 2**32 - 1, True)
    if 'battleground_rank_catch_up' in scenario:
        rank_catch_up = scenario['battleground_rank_catch_up']
        keys(rank_catch_up, set(), {'raise_below_top', 'lower_above_top'}, 'battleground_rank_catch_up')
        for name, value in rank_catch_up.items():
            require(type(value) is bool, f'battleground_rank_catch_up.{name} must be boolean')
    require(type(scenario.get('battleground_class_tuning_follow_lift', False)) is bool,
            'battleground_class_tuning_follow_lift must be boolean')
    if 'class_tuning_overrides' in scenario:
        tuning_overrides = scenario['class_tuning_overrides']
        require(isinstance(tuning_overrides, dict) and bool(tuning_overrides),
                'class_tuning_overrides must be a non-empty object')
        for key, value in tuning_overrides.items():
            require(isinstance(key, str) and key.startswith('ClassTuning.'),
                    'class_tuning_overrides keys must start with ClassTuning.')
            require(isinstance(value, str), f'class_tuning_overrides.{key} must be string')
    rows = scenario.get('creature_loot_rows', [])
    require(isinstance(rows, list), 'creature_loot_rows must be a list')
    for row in rows:
        keys(row, {'entry', 'item'}, {'entry', 'item'}, 'creature_loot_rows')
        number(row['entry'], 'creature_loot_rows.entry', 1, 2**32 - 1, True)
        number(row['item'], 'creature_loot_rows.item', 1, 2**32 - 1, True)
    require(scenario.get('class_model', 'coa') in {'coa', 'wcr', 'hero'}, 'class_model must be coa, wcr or hero')
    require(type(scenario.get('battleground_stat_term_parity', False)) is bool,
            'battleground_stat_term_parity must be boolean')
    require(type(scenario.get('economy_log', False)) is bool, 'economy_log must be boolean')
    require(type(scenario.get('ptr_character_copy', False)) is bool, 'ptr_character_copy must be boolean')
    if 'ptr_character_copy_interruption' in scenario:
        require(scenario.get('ptr_character_copy') is True,
                'ptr_character_copy_interruption needs ptr_character_copy')
        require(scenario['ptr_character_copy_interruption'] in ('before_load', 'after_load'),
                'ptr_character_copy_interruption must be before_load or after_load')
    if 'vanity_ownership' in scenario:
        ownership = scenario['vanity_ownership']
        keys(ownership, {'unlock_all'}, {'unlock_all', 'starter_items'}, 'vanity_ownership')
        require(type(ownership['unlock_all']) is bool, 'vanity_ownership.unlock_all must be boolean')
        starter_items = ownership.get('starter_items', [])
        require(isinstance(starter_items, list), 'vanity_ownership.starter_items must be a list')
        for item in starter_items:
            number(item, 'vanity_ownership.starter_items', 1, 2**32 - 1, True)
    if 'dungeon_difficulty' in scenario:
        difficulty = scenario['dungeon_difficulty']
        keys(difficulty, set(), {'heroic', 'mythic'}, 'dungeon_difficulty')
        require(bool(difficulty), 'dungeon_difficulty: expected heroic and/or mythic')
        for tier_name, tier in difficulty.items():
            tier_where = f'dungeon_difficulty.{tier_name}'
            allowed = DUNGEON_DIFFICULTY_FIELDS | {'maps', 'trash_spell_cap'}
            if tier_name == 'mythic':
                allowed = allowed | {'apply_to_mythic_plus', 'boss_spell_health_scaling'}
            keys(tier, set(), allowed, tier_where)
            for name, value in tier.items():
                if name in DUNGEON_DIFFICULTY_FIELDS:
                    number(value, f'{tier_where}.{name}', *DUNGEON_DIFFICULTY_PERCENT)
                elif name == 'trash_spell_cap':
                    number(value, f'{tier_where}.trash_spell_cap', 0, 2**31 - 1, True)
                elif name in {'apply_to_mythic_plus', 'boss_spell_health_scaling'}:
                    require(type(value) is bool, f'{tier_where}.{name} must be boolean')
            maps = tier.get('maps', {})
            require(isinstance(maps, dict), f'{tier_where}.maps: expected an object')
            for map_id, overrides in maps.items():
                where = f'{tier_where}.maps.{map_id}'
                require(map_id.isascii() and map_id.isdigit() and 0 < int(map_id) < 2**32,
                        f'{where}: the key must be a map id')
                keys(overrides, set(), DUNGEON_DIFFICULTY_FIELDS, where)
                for name, value in overrides.items():
                    number(value, f'{where}.{name}', *DUNGEON_DIFFICULTY_PERCENT)
    if 'two_side' in scenario:
        two_side = scenario['two_side']
        keys(two_side, set(), {'trade', 'mail', 'group', 'auction'}, 'two_side')
        for name, value in two_side.items():
            require(type(value) is bool, f'two_side.{name} must be boolean')
    if 'quest_log_size' in scenario:
        number(scenario['quest_log_size'], 'quest_log_size', NATIVE_QUEST_LOG_SIZE, MAX_QUEST_LOG_SIZE, True)
    if 'max_player_level' in scenario:
        number(scenario['max_player_level'], 'max_player_level', 1, 255, True)
    if 'lfg_mail_item_on_full_inventory' in scenario:
        number(scenario['lfg_mail_item_on_full_inventory'], 'lfg_mail_item_on_full_inventory', 0, 2, True)
    players = scenario['players']
    creatures = scenario.get('creatures', [])
    require(isinstance(players, list) and 1 <= len(players) <= MAX_PLAYERS[schema],
            f'Expected 1..{MAX_PLAYERS[schema]} players')
    require(isinstance(creatures, list) and len(creatures) <= 16, 'Expected at most sixteen creatures')
    player_ids = set()
    actor_ids = set()
    for player in players:
        keys(player, {'id', 'race', 'class'},
             {'id', 'race', 'class', 'gender', 'level', 'bot', 'spell_hit_rating', 'spell_crit_rating',
              'melee_crit_rating', 'ranged_crit_rating', 'ranged_hit_rating', 'melee_hit_rating',
              'expertise_rating', 'attack_power', 'ranged_attack_power', 'spell_power',
              'allow_regeneration', 'name', 'expansion', 'ascension_client', 'address', 'account_of',
              'role', 'rotation', 'heal_spell', 'taunt_spell', 'rotation_assist', 'security',
              'trial_account'}, 'player')
        identity = player['id']
        require(isinstance(identity, str) and ACTOR_ID.fullmatch(identity), 'Invalid player id')
        require(identity not in actor_ids, 'Duplicate actor id')
        if 'account_of' in player:
            require(isinstance(player['account_of'], str) and player['account_of'] in player_ids,
                    'account_of must reference an earlier player')
        require(type(player.get('trial_account', False)) is bool, 'trial_account must be boolean')
        require(not ('trial_account' in player and 'account_of' in player),
                'trial_account belongs to the account owner, not to an account_of player')
        actor_ids.add(identity)
        player_ids.add(identity)
        if 'name' in player:
            require(isinstance(player['name'], str) and 1 <= len(player['name']) <= 25
                    and len(player['name'].encode('utf-8')) <= 47, 'Invalid fixture character name')
        for key in ('race', 'class'):
            number(player[key], key, 1, 255, True)
        number(player.get('gender', 0), 'gender', 0, 1, True)
        number(player.get('level', 80), 'level', 1, 255, True)
        number(player.get('expansion', 2), 'expansion', 0, 2, True)
        require(type(player.get('bot', False)) is bool, 'bot must be boolean')
        require(type(player.get('ascension_client', False)) is bool, 'ascension_client must be boolean')
        if 'address' in player:
            require(isinstance(player['address'], str) and valid_address(player['address']),
                    'address must be an IPv4 or IPv6 address')
        number(player.get('spell_hit_rating', 0), 'spell_hit_rating', 0, 100000, True)
        number(player.get('spell_crit_rating', 0), 'spell_crit_rating', 0, 100000, True)
        number(player.get('melee_crit_rating', 0), 'melee_crit_rating', 0, 100000, True)
        number(player.get('ranged_crit_rating', 0), 'ranged_crit_rating', 0, 100000, True)
        number(player.get('ranged_hit_rating', 0), 'ranged_hit_rating', 0, 100000, True)
        number(player.get('melee_hit_rating', 0), 'melee_hit_rating', 0, 100000, True)
        number(player.get('expertise_rating', 0), 'expertise_rating', 0, 100000, True)
        for stat in ('attack_power', 'ranged_attack_power', 'spell_power'):
            number(player.get(stat, 0), stat, 0, 100000, True)
        number(player.get('security', 0), 'security', 0, 3, True)
        require(type(player.get('allow_regeneration', True)) is bool, 'allow_regeneration must be boolean')
        validate_raid_role(player)
    for creature in creatures:
        keys(creature, {'id', 'owner', 'entry'},
             {'id', 'owner', 'entry', 'distance', 'dx', 'dy', 'faction', 'level', 'health', 'reaction',
              'spell_hit_bonus', 'melee_hit_bonus', 'stationary', 'min_level_armor', 'face_caster'},
             'creature')
        identity = creature['id']
        require(isinstance(identity, str) and ACTOR_ID.fullmatch(identity), 'Invalid creature id')
        require(identity not in actor_ids, 'Duplicate actor id')
        actor_ids.add(identity)
        require(creature['owner'] in player_ids, 'Creature owner must be a player')
        for key, default in (('entry', None), ('faction', 14), ('health', 100000)):
            number(creature.get(key, default), key, 1, 2**31 - 1, True)
        number(creature.get('level', 80), 'creature level', 1, 255, True)
        if 'dx' in creature or 'dy' in creature:
            require('distance' not in creature, 'Creature cannot set both distance and dx/dy')
            dx = creature.get('dx', 0)
            dy = creature.get('dy', 0)
            number(dx, 'dx', -100, 100)
            number(dy, 'dy', -100, 100)
            require(math.hypot(dx, dy) <= 100, 'Creature offset exceeds 100 yd')
        else:
            number(creature.get('distance', 3), 'distance', 0, 100)
        number(creature.get('reaction', 0), 'reaction', 0, 2, True)
        require(type(creature.get('stationary', False)) is bool, 'stationary must be boolean')
        require(type(creature.get('min_level_armor', False)) is bool, 'min_level_armor must be boolean')
        require(type(creature.get('face_caster', False)) is bool, 'face_caster must be boolean')
        number(creature.get('spell_hit_bonus', 0), 'creature spell hit bonus', 0, 100)
        number(creature.get('melee_hit_bonus', 0), 'creature melee hit bonus', 0, 100)
    if 'location' in scenario:
        location = scenario['location']
        keys(location, {'map', 'x', 'y', 'z'}, {'map', 'x', 'y', 'z', 'o', 'ignore_access'}, 'location')
        require(type(location.get('ignore_access', False)) is bool, 'ignore_access must be boolean')
        number(location['map'], 'map', 0, 2**32 - 1, True)
        for key in ('x', 'y', 'z'):
            number(location[key], key, -17000, 17000)
        number(location.get('o', 0), 'orientation', 0, 2 * math.pi)
    steps = scenario['steps']
    require(isinstance(steps, list) and 1 <= len(steps) <= 10000, 'Expected 1..10000 steps')
    snapshots = {}
    assertions = 0
    encounter_started = False
    placement_audited = False
    for index, step in enumerate(steps):
        where = f'step {index}'
        require(isinstance(step, dict) and step.get('action') in ACTIONS, f'{where}: unknown action')
        action = step['action']
        required, allowed = ACTIONS[action]
        keys(step, required | {'action'}, allowed | {'action', 'label'}, where)
        if action in {'console', 'command'}:
            for field in ('command', 'restore'):
                if field in step:
                    require(isinstance(step[field], str) and step[field].strip()
                            and '\n' not in step[field] and '\r' not in step[field],
                            f'{where}: expected one {field} command')
            if action == 'command':
                require(step['command'].startswith('.') and len(step['command']) > 1,
                        f'{where}: player command must start with a dot')
                if 'rejected' in step:
                    require(type(step['rejected']) is bool, f'{where}: rejected must be boolean')
        if action == 'game_event':
            number(step['event'], f'{where}.event', 1, 2**16 - 1, True)
        if action in {'arena_season', 'game_event'}:
            require(type(step['active']) is bool, f'{where}: active must be boolean')
        if action == 'ping_enabled':
            require(type(step['enabled']) is bool, f'{where}: enabled must be boolean')
            require('ping_enabled' in scenario, f'{where}: ping_enabled needs a scenario-level ping_enabled')
        if action == 'boss_spell_health_scaling':
            require(type(step['enabled']) is bool, f'{where}: enabled must be boolean')
            require('boss_spell_health_scaling' in scenario.get('dungeon_difficulty', {}).get('mythic', {}),
                    f'{where}: boss_spell_health_scaling needs a scenario-level '
                    'dungeon_difficulty.mythic.boss_spell_health_scaling')
        if action == 'placement_audit':
            validate_placement_audit(step, where)
            placement_audited = True
        if action == 'whisper':
            require(isinstance(step['to'], str) and step['to'].strip()
                    and isinstance(step['text'], str) and step['text'].strip(),
                    f'{where}: whisper needs a target and text')
            if 'language' in step:
                number(step['language'], f'{where}.language', 0, 2**32 - 1, True)
            if 'repeat' in step:
                number(step['repeat'], f'{where}.repeat', 1, 100, True)
        if action == 'chat_log_cleanup':
            number(step['days_ahead'], f'{where}.days_ahead', 0, 3650, True)
            require(type(step.get('background', False)) is bool, f'{where}: background must be boolean')
        if action == 'group' and 'raid' in step:
            require(type(step['raid']) is bool, f'{where}: raid must be boolean')
        if action == 'guild':
            require(step['actor'] in player_ids, f'{where}: guild needs a player leader')
            require(type(step['members']) is list and step['members'] and all(m in player_ids and m != step['actor']
                    for m in step['members']), f'{where}: guild members must be other players')
            if 'name' in step:
                require(isinstance(step['name'], str) and step['name'].isalpha() and 0 < len(step['name']) <= 24,
                        f'{where}: guild name must be 1 to 24 letters')
        if action == 'addon_message':
            require(isinstance(step['prefix'], str) and step['prefix'].strip() and '\t' not in step['prefix']
                    and isinstance(step['text'], str), f'{where}: addon_message needs a prefix without tabs and text')
        if action == 'economy_log_cleanup':
            number(step['days_ahead'], f'{where}.days_ahead', 0, 3650, True)
            require(type(step.get('background', False)) is bool, f'{where}: background must be boolean')
        if action == 'economy_log_keep_days':
            number(step['days'], f'{where}.days', 0, 3650, True)
            require(scenario.get('economy_log') is True,
                    f'{where}: economy_log_keep_days changes the whole worldserver and needs "economy_log": true')
        if action == 'system_mail':
            require(step['kind'] in SYSTEM_MAIL_KINDS,
                    f'{where}: system_mail kind must be one of {sorted(SYSTEM_MAIL_KINDS)}')
            number(step['item'], f'{where}.item', 1, 2**32 - 1, True)
        if action in {'summon', 'bind_nearby'}:
            require(isinstance(step['as'], str) and step['as'] not in actor_ids, f'{where}: duplicate summon id')
            actor_ids.add(step['as'])
        if 'actor' in step:
            require(step['actor'] in actor_ids, f'{where}: unknown actor')
            require(action in {'snapshot', 'assert', 'set_health', 'cast', 'attack_owned_creature', 'move_point',
                               'creature_attack'}
                    or step['actor'] in player_ids,
                    f'{where}: action needs a player')
            if action == 'creature_attack':
                require(step['actor'] not in player_ids, f'{where}: creature_attack needs a creature actor')
                require(('target' in step) != (step.get('stop') is True)
                        and step.get('stop', True) is True,
                        f'{where}: creature_attack names a target to attack or stop: true, not both')
            if action == 'cast' and 'allowed_refusal' in step:
                require(step['actor'] not in player_ids, f'{where}: allowed_refusal is for a creature cast')
                number(step['allowed_refusal'], f'{where}.allowed_refusal', 1, 254, True)
            if action == 'cast' and step['actor'] not in player_ids:
                require('destination' not in step and 'destination_unit' not in step,
                        f'{where}: creature cast has no destination')
            if action == 'cast' and 'triggered' in step:
                require(type(step['triggered']) is bool, f'{where}: triggered must be boolean')
            if action == 'cast' and step['actor'] in player_ids and step.get('triggered'):
                require(not set(step) & {'target_item', 'target_pet', 'target_gameobject', 'target_owned_entry',
                                         'destination', 'destination_unit', 'ignore_gcd'},
                        f'{where}: a triggered player cast takes only a unit target')
            if action == 'cast' and 'target_item' in step:
                require(step['actor'] in player_ids and 'target' not in step and 'target_pet' not in step,
                        f'{where}: item targets cast from a player at an owned item')
            if action == 'cast' and 'target_pet' in step:
                require(type(step['target_pet']) is bool, f'{where}: target_pet must be boolean')
                require(step['actor'] in player_ids and 'target' not in step,
                        f'{where}: target_pet casts from a player at their current pet')
            if action == 'cast' and 'target_owner' in step:
                require('target_owned_entry' in step and 'target' not in step and step['target_owner'] in player_ids,
                        f'{where}: target_owner casts at a creature that player owns')
            if action == 'cast' and 'target_owned_entry' in step:
                require((step['actor'] in player_ids or 'target_owner' in step) and 'target' not in step
                        and 'target_pet' not in step,
                        f'{where}: target_owned_entry casts from a player at a creature they own, or at a creature '
                        f'the target_owner owns')
                number(step['target_owned_entry'], f'{where}.target_owned_entry', 1, 2**32 - 1, True)
        for key in ('target', 'caster'):
            if key in step:
                require(step[key] in actor_ids, f'{where}: unknown {key}')
        if 'destination_unit' in step:
            require(step['destination_unit'] in actor_ids and 'destination' not in step,
                    f'{where}: destination_unit names a scenario unit, in place of destination')
        if 'trajectory' in step:
            keys(step['trajectory'], {'elevation', 'speed'}, {'elevation', 'speed'}, f'{where}.trajectory')
            number(step['trajectory']['elevation'], f'{where}.trajectory.elevation', -1.6, 1.6)
            number(step['trajectory']['speed'], f'{where}.trajectory.speed', 0.1, 1000)
        if 'destination' in step:
            destination = step['destination']
            keys(destination, {'x', 'y', 'z'}, {'x', 'y', 'z'}, f'{where}.destination')
            for key in ('x', 'y', 'z'):
                number(destination[key], f'{where}.destination.{key}', -17000, 17000)
        if action in {'dungeon_difficulty_packet', 'ascension_dungeon_difficulty_packet'}:
            number(step['value'], f'{where}.value', 0, 2, True)
        if action == 'raid_difficulty_packet':
            number(step['value'], f'{where}.value', 0, 3, True)
        if action == 'instance_lock_response':
            require(type(step['accept']) is bool, f'{where}: accept must be boolean')
        if action == 'teleport_to_spawn':
            number(step['guid'], f'{where}.guid', 1, 2**32 - 1, True)
        if action == 'teleport':
            number(step['map'], f'{where}.map', 0, 2**31 - 1, True)
            for key in ('x', 'y', 'z', 'o'):
                if key in step:
                    number(step[key], f'{where}.{key}', -17000, 17000)
            require(type(step.get('ignore_access', False)) is bool, f'{where}: ignore_access must be boolean')
            require(type(step.get('keep_combat', False)) is bool, f'{where}: keep_combat must be boolean')
        for key in ('spell', 'item', 'talent', 'count', 'entry', 'quest', 'id', 'challenge', 'level',
                    'target_item', 'target_gameobject', 'achievement', 'criteria', 'title'):
            if key in step:
                number(step[key], f'{where}.{key}', 1, 2**31 - 1, True)
        for key, maximum in (('rank', 4), ('effect', 2), ('slot', 22),('power', 6), ('choice', 5),
                             ('reward', 5), ('option', 2**32 - 1)):
            if key in step and not (key == 'slot' and (action in {'quest_abandon', 'personal_bank_swap'}
                                                       or step.get('metric')
                                                       == 'quest_log_sent_slot_at_extended_state')):
                number(step[key], f'{where}.{key}', 0, maximum, True)
        if 'stacks' in step:
            number(step['stacks'], f'{where}.stacks', 0, 255, True)
        if action == 'set_action_button':
            require(('spell' in step) != ('wildcard_slot' in step), f'{where}: needs a spell or a wildcard_slot')
            if 'wildcard_slot' in step:
                number(step['wildcard_slot'], f'{where}.wildcard_slot', 0, 255, True)
        if action in ('set_aura', 'attack', 'set_health', 'set_power') and 'pet' in step:
            require(type(step['pet']) is bool, f'{where}: pet must be boolean')
            require(step['actor'] in player_ids, f'{where}: pet fixture needs a player')
        if action == 'pet_autocast':
            require(type(step['enabled']) is bool, f'{where}: enabled must be boolean')
            require(step.get('via', 'autocast') in ('autocast', 'set_action'),
                    f'{where}: via must be autocast or set_action')
        if action == 'spell_mod_mutant':
            validate_spell_mod_mutant(step, where, player_ids)
        if action == 'set_aura':
            require(sum(bool(step.get(key)) for key in ('target', 'pet', 'owned_entry')) <= 1,
                    f'{where}: aura fixture selects one recipient')
        if action == 'set_aura' and 'refusable' in step:
            require(type(step['refusable']) is bool and step['stacks'] > 0,
                    f'{where}: refusable is a boolean on an aura fixture that applies stacks')
        if action == 'set_aura' and ('effect' in step or 'amount' in step):
            require('amount' in step, f'{where}: an aura effect fixture needs an amount')
            require(step['stacks'] > 0, f'{where}: an aura amount needs a present aura')
            number(step['amount'], f'{where}.amount', -2**31, 2**31 - 1, True)
        if action == 'set_aura' and 'owned_entry' in step:
            require(step['actor'] in player_ids, f'{where}: owned creature fixture needs a player')
            require(not step.get('pet', False), f'{where}: select either a pet or an owned creature')
            number(step['owned_entry'], f'{where}.owned_entry', 1, 2**32 - 1, True)
        if action == 'use_gameobject' and 'owner' in step:
            require(step['owner'] in player_ids, f'{where}: a gameobject owner is a player')
        if action in ('use_gameobject', 'use_nearby_gameobject'):
            require(type(step.get('nearest', False)) is bool, f'{where}.nearest must be boolean')
        if action == 'set_power' and 'target' in step:
            require(step['target'] in actor_ids and not step.get('pet', False),
                    f'{where}: a power fixture target is a known unit and not a pet')
        if action == 'set_aura' and 'target' in step:
            require(step['target'] in actor_ids, f'{where}: unknown target')
            require(not step.get('pet', False) and 'owned_entry' not in step,
                    f'{where}: select one of target, pet and owned creature')
        if action in {'pvp', 'set_moving'}:
            require(type(step['enabled']) is bool, f'{where}: enabled must be boolean')
        if action == 'pvp':
            require(type(step.get('expect_flag', False)) is bool, f'{where}: expect_flag must be boolean')
        if action == 'set_moving' and 'flag' in step:
            require(step['flag'] in {'forward', 'backward', 'strafe_left', 'strafe_right', 'falling'},
                f'{where}: flag must be forward, backward, strafe_left, strafe_right or falling')
        if action == 'relocate' and 'around_owner' in step:
            require(step['around_owner'] in player_ids and not ({'dx', 'dy', 'dz'} & step.keys()),
                    f'{where}: a relocation around an owned creature names its owner player and no offsets')
            number(step.get('around_entry'), f'{where}.around_entry', 1, 2**32 - 1, True)
            number(step.get('radius'), f'{where}.radius', 0, 100)
            number(step.get('edge_offset', 0), f'{where}.edge_offset', -5, 5)
            number(step.get('bearing', 0), f'{where}.bearing', -7, 7)
        elif action == 'relocate':
            require(not ({'around_entry', 'radius', 'edge_offset', 'bearing'} & step.keys()),
                    f'{where}: around fields need around_owner')
            for key in ('dx', 'dy', 'dz'):
                number(step.get(key, 0), f'{where}.{key}', -20, 20)
        if action == 'relocate_to_creature':
            number(step.get('radius', 20), f'{where}.radius', 1, 60)
        if action == 'fall':
            require(step['actor'] in player_ids, f'{where}: fall needs a player')
            number(step['height'], f'{where}.height', 1, 60)
        if 'all_specs' in step:
            require(type(step['all_specs']) is bool, f'{where}: all_specs must be boolean')
        if action == 'talent' and 'command' in step:
            require(type(step['command']) is bool, f'{where}: command must be boolean')
        for key in ('race_mask', 'class_mask'):
            if key in step:
                number(step[key], f'{where}.{key}', 0, 2**32 - 1, True)
        if action == 'binder_activate':
            require(('target' in step) != ('owner' in step) and ('owner' in step) == ('entry' in step),
                    f'{where}: binder_activate needs a target, or an owner and an entry')
            if 'owner' in step:
                require(step['owner'] in player_ids, f'{where}: binder owner needs a player')
                number(step['entry'], f'{where}.entry', 1, 2**32 - 1, True)
        if action == 'use_nearby_gameobject':
            require(('entry' in step) != ('entries' in step), f'{where}: use_nearby_gameobject needs entry or entries')
            if 'entries' in step:
                require(type(step['entries']) is list and 0 < len(step['entries']) <= 50,
                        f'{where}.entries must be a list of 1 to 50 entries')
                for index, entry in enumerate(step['entries']):
                    number(entry, f'{where}.entries[{index}]', 1, 2**32 - 1, True)
                require(len(set(step['entries'])) == len(step['entries']), f'{where}.entries has a duplicate entry')
            if 'owner' in step:
                require(step['owner'] in player_ids, f'{where}: nearby gameobject owner needs a player')
        if action == 'voidportal':
            require(step['op'] in {'force', 'roll'}, f'{where}: unknown voidportal op')
            if step['op'] == 'force':
                number(step['group'], f'{where}.group', 1, 2**31 - 1, True)
                number(step['spawn'], f'{where}.spawn', 1, 2**31 - 1, True)
            else:
                require(type(step['success']) is bool, f'{where}: success must be boolean')
        if action == 'who' and 'target' in step:
            require(step['target'] in player_ids, f'{where}: Who name filter needs a player')
        if action == 'attack_owned_creature':
            require(step['actor'] not in player_ids and step['target'] in player_ids,
                    f'{where}: attack needs a creature and a player who owns the target')
        if action == 'move_point':
            require(step['actor'] not in player_ids, f'{where}: point move needs a fixture creature')
            number(step['dx'], f'{where}.dx', -100, 100)
            if 'dy' in step:
                number(step['dy'], f'{where}.dy', -100, 100)
        if action == 'start_group_loot' and 'money' in step:
            number(step['money'], f'{where}.money', 0, 2**32 - 1, True)
        if action == 'set_item_random_property':
            number(step['item'], f'{where}.item', 1, 2**32 - 1, True)
            number(step['property'], f'{where}.property', -(2**31), 2**31 - 1, True)
        if action == 'group':
            require(step['target'] in player_ids and step['target'] != step['actor'],
                    f'{where}: group needs another player')
            if 'loot_method' in step:
                number(step['loot_method'], f'{where}.loot_method', 0, 4, True)
            if 'master_looter' in step:
                require('loot_method' in step and step['master_looter'] in player_ids,
                        f'{where}: master looter needs a loot method and a player')
        if action in {'ignore', 'befriend', 'add_friend', 'remove_friend'}:
            require(step['target'] in player_ids and step['target'] != step['actor'],
                    f'{where}: {action} needs another player')
        if action == 'loot_roll':
            number(step['vote'], f'{where}.vote', 0, 3, True)
        if action == 'master_loot_give':
            require(step['target'] in player_ids, f'{where}: master loot needs a player recipient')
        if action == 'add_at_login_flag':
            number(step['id'], f'{where}.id', 1, 0xFFFF, True)
        if action == 'send_mail':
            require(step['target'] in player_ids and step['target'] != step['actor'],
                    f'{where}: mail needs another player as recipient')
        if action == 'lfg_dungeon':
            number(step['dungeon'], f'{where}.dungeon', 1, 2**24 - 1, True)
            if 'loot_method' in step:
                number(step['loot_method'], f'{where}.loot_method', 0, 4, True)
        if action == 'encounter_credit':
            number(step['entry'], f'{where}.entry', 1, 2**32 - 1, True)
        if action == 'encounter_start':
            number(step['boss_entry'], f'{where}.boss_entry', 1, 2**32 - 1, True)
            if 'radius' in step:
                number(step['radius'], f'{where}.radius', 0, MAX_ENCOUNTER_RADIUS)
                require(step['radius'] > 0, f'{where}: radius must be positive')
            require(not encounter_started, f'{where}: a scenario allows only one encounter_start')
            encounter_started = True
        if action in {'attack_nearby', 'bind_nearby'}:
            if 'radius' in step:
                number(step['radius'], f'{where}.radius', 0, MAX_NEAREST_CREATURE_RADIUS)
                require(step['radius'] > 0, f'{where}: radius must be positive')
            if action == 'attack_nearby' and 'all' in step:
                require(type(step['all']) is bool, f'{where}: all must be boolean')
        if action == 'collect_loot' and 'target' in step:
            require(step.get('all') is True and step['target'] in actor_ids - player_ids,
                    f'{where}: collecting corpse loot requires all and a creature target')
        if action == 'collect_loot' and 'all' in step:
            require(type(step['all']) is bool, f'{where}: all must be a boolean')
        if action == 'lfg_join':
            require(type(step['dungeons']) is list and 0 < len(step['dungeons']) <= 50,
                    f'{where}: dungeons must list 1-50 LFGDungeons ids')
            for index, dungeon in enumerate(step['dungeons']):
                number(dungeon, f'{where}.dungeons[{index}]', 1, 2**24 - 1, True)
        if action in {'lfg_join', 'lfg_set_roles'}:
            number(step['roles'], f'{where}.roles', 0, 15, True)
        if action == 'lfg_teleport' and 'out' in step:
            require(type(step['out']) is bool, f'{where}: out must be boolean')
        for key in ('ms', 'within_ms'):
            if key in step:
                number(step[key], f'{where}.{key}', 0, scenario.get('timeout_ms', 90000), True)
        if action == 'cast' and 'ignore_gcd' in step:
            require(type(step['ignore_gcd']) is bool and step['actor'] in player_ids,
                    f'{where}: ignore_gcd must be boolean on a player cast')
        if action == 'cast_until_aura':
            number(step['spell'], f'{where}.spell', 1, 2**32 - 1, True)
            number(step['aura'], f'{where}.aura', 1, 2**32 - 1, True)
            number(step['max_casts'], f'{where}.max_casts', 1, 200, True)
            number(step['every_ms'], f'{where}.every_ms', 1, scenario.get('timeout_ms', 90000) // step['max_casts'],
                   True)
            if 'cast_power' in step:
                number(step['cast_power'], f'{where}.cast_power', 0, 2**31 - 1, True)
            if 'power' in step:
                number(step['power'], f'{where}.power', 0, 6, True)
                require('cast_power' in step, f'{where}: power selects the type of cast_power')
            if 'reset_cooldown' in step:
                require(type(step['reset_cooldown']) is bool, f'{where}: reset_cooldown must be boolean')
            if 'stop_target' in step:
                require(step['stop_target'] in actor_ids, f'{where}: unknown stop_target')
        if action == 'cast_until_owned_creature':
            number(step['spell'], f'{where}.spell', 1, 2**32 - 1, True)
            number(step['entry'], f'{where}.entry', 1, 2**31 - 1, True)
            number(step['max_casts'], f'{where}.max_casts', 1, 200, True)
            number(step['every_ms'], f'{where}.every_ms', 1, scenario.get('timeout_ms', 90000) // step['max_casts'],
                   True)
            if 'cast_power' in step:
                number(step['cast_power'], f'{where}.cast_power', 0, 2**31 - 1, True)
            if 'power' in step:
                number(step['power'], f'{where}.power', 0, 6, True)
                require('cast_power' in step, f'{where}: power selects the type of cast_power')
            if 'reset_cooldown' in step:
                require(type(step['reset_cooldown']) is bool, f'{where}: reset_cooldown must be boolean')
        if action == 'attack_until_swings':
            require(step['actor'] in player_ids, f'{where}: attack_until_swings needs a player')
            number(step['swings'], f'{where}.swings', 1, 50, True)
            number(step['timeout_ms'], f'{where}.timeout_ms', 1, scenario.get('timeout_ms', 90000), True)
            if 'hand' in step:
                number(step['hand'], f'{where}.hand', 0, 1, True)
        if action in {'set_skill', 'gather_skill'}:
            number(step['skill'], f'{where}.skill', 1, 65535, True)
        if action == 'set_skill':
            number(step['maximum'], f'{where}.maximum', 1, 450, True)
            number(step['value'], f'{where}.value', 0, step['maximum'], True)
        if action == 'gather_skill':
            require(step['skill'] in {182, 186, 393, 633, 732, 773, 755}, f'{where}: unsupported gathering skill')
            number(step['required'], f'{where}.required', 0, 450, True)
        if action == 'give_xp':
            number(step['amount'], f'{where}.amount', 1, 2**31 - 1, True)
        if action == 'set_xp_enabled':
            require(type(step['enabled']) is bool, f'{where}: enabled must be boolean')
        if action == 'money':
            number(step['copper'], f'{where}.copper', 1, 2**31 - 1, True)
        if action == 'repair_at':
            require(step['owner'] in player_ids, f'{where}: owner must be a player')
            number(step['entry'], f'{where}.entry', 1, 2**32 - 1, True)
        if action == 'durability_loss':
            number(step['percent'], f'{where}.percent', 0.001, 100, False)
        if action == 'end_battleground':
            require(step['actor'] in player_ids, f'{where}: end_battleground needs a player')
            require(step['winner'] in {'alliance', 'horde', 'draw'}, f'{where}: winner must be alliance, horde or draw')
        if action == 'set_level':
            number(step['value'], f'{where}.value', 1, 80, True)
        if action == 'complete_achievement':
            require(type(step.get('stored', False)) is bool, f'{where}: stored must be boolean')
        if action == 'set_reputation':
            number(step['id'], f'{where}.id', 1, 2**16 - 1, True)
            number(step['value'], f'{where}.value', -42000, 42999, True)
        if action == 'level_scaling_packet':
            number(step['value'], f'{where}.value', 0, 1, True)
        if action == 'quest_abandon' and 'slot' in step:
            number(step['slot'], f'{where}.slot', 0, MAX_QUEST_LOG_SIZE - 1, True)
        if action in {'quest_accept', 'quest_turn_in'}:
            require(sum(key in step for key in ('entry', 'gameobject', 'item')) == 1,
                    f'{where}: quest giver needs an entry, a gameobject or an item')
            if 'gameobject' in step:
                number(step['gameobject'], f'{where}.gameobject', 1, 2**31 - 1, True)
        if action == 'gossip_select':
            require(not ('code' in step and 'code_actor' in step), f'{where}: code and code_actor are exclusive')
            if 'code' in step:
                require(isinstance(step['code'], str) and 0 < len(step['code']) <= 255, f'{where}: invalid code')
            if 'code_actor' in step:
                require(step['code_actor'] in player_ids, f'{where}: code_actor must be a player')
        if action == 'die' and 'revived' in step:
            require(type(step['revived']) is bool, f'{where}: revived must be boolean')
        if action == 'die' and 'pet' in step:
            require(type(step['pet']) is bool and 'revived' not in step,
                    f'{where}: pet death is a boolean without revived')
        if action == 'relog':
            require(step['actor'] in player_ids, f'{where}: relog needs a player')
            if 'race' in step:
                number(step['race'], f'{where}.race', 1, 255, True)
            if 'offline_seconds' in step:
                number(step['offline_seconds'], f'{where}.offline_seconds', 1, 2**31 - 1, True)
            require(type(step.get('logout_repop', False)) is bool, f'{where}: logout_repop must be boolean')
        if action == 'specialization':
            require(step['actor'] in player_ids, f'{where}: specialization needs a player')
            number(step['id'], f'{where}.id', 1, 0xFFFF, True)
            if 'entries' in step:
                require(type(step['entries']) is list and 0 < len(step['entries']) <= 50,
                        f'{where}: entries must list 1-50 CharacterAdvancement entries')
                for index, entry in enumerate(step['entries']):
                    number(entry, f'{where}.entries[{index}]', 1, 2**32 - 1, True)
            require(type(step.get('refused', False)) is bool, f'{where}: refused must be boolean')
        if action == 'advancement_rank':
            require(step['actor'] in player_ids, f'{where}: advancement_rank needs a player')
            number(step['entry'], f'{where}.entry', 1, 2**32 - 1, True)
            number(step['rank'], f'{where}.rank', 0, 3, True)
            require(type(step.get('refused', False)) is bool, f'{where}: refused must be boolean')
        if action == 'apply_appearances':
            require(step['actor'] in player_ids, f'{where}: apply_appearances needs a player')
            selection = step['selection']
            require(isinstance(selection, dict), f'{where}: selection must map categories to appearances')
            for category, appearance in selection.items():
                require(category.isdigit() and 0 < int(category) < 256, f'{where}.selection: invalid category')
                number(appearance, f'{where}.selection.{category}', 0, 2**32 - 1, True)
        if action == 'mapless_loot_hook':
            require(step['actor'] in player_ids, f'{where}: mapless loot needs a player')
            require(step.get('store') in {'mail', 'gameobject'}, f'{where}: unsupported mapless loot store')
        if action == 'personal_bank_deposit_money':
            require(step['actor'] in player_ids, f'{where}: {action} needs a player')
            number(step['entry'], f'{where}.entry', 1, 2**32 - 1, True)
            number(step['copper'], f'{where}.copper', 0, 2**32 - 1, True)
        if action == 'personal_bank_buy_tab':
            require(step['actor'] in player_ids, f'{where}: {action} needs a player')
            number(step['entry'], f'{where}.entry', 1, 2**32 - 1, True)
            number(step['tab'], f'{where}.tab', 0, 5, True)
        if action == 'personal_bank_refund':
            require(step['actor'] in player_ids, f'{where}: {action} needs a player')
        if action == 'personal_bank_store_money':
            require(step['actor'] in player_ids, f'{where}: {action} needs a player')
            require(step['bank_kind'] in {'personal', 'realm'}, f'{where}: bank_kind must be personal or realm')
            number(step['copper'], f'{where}.copper', 0, 2**63 - 1, True)
            if 'owner_id' in step:
                number(step['owner_id'], f'{where}.owner_id', 1, 2**63 - 1, True)
        if action == 'personal_bank_swap':
            require(step['direction'] in {'deposit', 'withdraw'}, f'{where}: invalid bank direction')
            if step.get('slot') != 255 or step['direction'] != 'deposit':
                number(step.get('slot', 0), f'{where}.slot', 0, 97, True)
            number(step.get('count', 0), f'{where}.count', 0, 2**31 - 1, True)
            if step['direction'] == 'deposit':
                number(step.get('item'), f'{where}.item', 1, 2**32 - 1, True)
            if 'inventory_slot' in step:
                require(step['direction'] == 'withdraw', f'{where}: inventory_slot needs withdrawal')
                number(step['inventory_slot'], f'{where}.inventory_slot', 23, 38, True)
        if action in {'summon_gameobject', 'loot_gameobject'}:
            require(step['actor'] in player_ids, f'{where}: {action} needs a player')
            number(step['entry'], f'{where}.entry', 1, 2**32 - 1, True)
            number(step.get('distance', 2), f'{where}.distance', 0, 20)
            number(step.get('duration_s', 300), f'{where}.duration_s', 0, 86400, True)
        if action == 'hook_fish':
            require(step['actor'] in player_ids, f'{where}: hook_fish needs a player')
            number(step.get('distance', 3), f'{where}.distance', 0, 20)
        if action == 'discover_taxi_node':
            number(step['entry'], f'{where}.entry', 1, 2**31 - 1, True)
        if action == 'client_packet':
            if 'process_queued' in step:
                require(type(step['process_queued']) is bool, f'{where}: process_queued must be boolean')
            if 'cast_before' in step:
                number(step['cast_before'], f'{where}.cast_before', 1, 2**32 - 1, True)
            if 'pet_loading_before' in step:
                require(type(step['pet_loading_before']) is bool,
                        f'{where}: pet_loading_before must be boolean')
            number(step['opcode'], f'{where}.opcode', 1, 0xFFFF, True)
            if 'consumed' in step:
                require(type(step['consumed']) is bool, f'{where}: consumed must be boolean')
            if 'early' in step:
                require(type(step['early']) is bool, f'{where}: early must be boolean')
            fields = step.get('fields', [])
            require(isinstance(fields, list), f'{where}: fields must be a list')
            for index, field in enumerate(fields):
                require(isinstance(field, dict) and len(field) == 1, f'{where}.fields[{index}]: expected one typed value')
                (kind, value), = field.items()
                require(kind in {'f32', 'actor_point',
                                 'u8', 'u32', 'u64', 'string', 'buyback_guid', 'item_guid', 'item_bag', 'item_slot', 'gameobject_guid',
                                 'vendor_slot', 'mail_id', 'mail_item_guid', 'money_mail_id', 'auction_id', 'equipment_set_guid',
                                 'packed_equipment_set_guid',
                                 'actor_guid', 'packed_actor_guid', 'nearest_creature_guid',
                                 'pet_guid', 'stabled_pet', 'duel_arbiter', 'invited_battleground_type',
                                 'wildcard_entry', 'wildcard_pending_cards', 'wildcard_lowest_card'},
                        f'{where}.fields[{index}]: unknown field type')
                if kind == 'string':
                    require(isinstance(value, str), f'{where}.fields[{index}]: expected a string')
                elif kind == 'f32':
                    number(value, f'{where}.fields[{index}]', -1e9, 1e9)
                elif kind == 'actor_point':
                    require(isinstance(value, dict) and value.get('actor') in actor_ids
                            and set(value) <= {'actor', 'dx'}, f'{where}.fields[{index}]: expected an actor and dx')
                    number(value.get('dx', 0), f'{where}.fields[{index}].dx', -1000, 1000)
                elif kind in {'actor_guid', 'packed_actor_guid'}:
                    require(value in actor_ids, f'{where}.fields[{index}]: expected a player or creature id')
                elif kind in {'pet_guid', 'duel_arbiter', 'invited_battleground_type'}:
                    require(value in player_ids, f'{where}.fields[{index}]: expected a player id')
                elif kind == 'money_mail_id':
                    number(value, f'{where}.fields[{index}]', 1, 2**32 - 1, True)
                else:
                    maximum = {'u8': 255, 'u32': 2**32 - 1, 'u64': 2**64 - 1, 'buyback_guid': 2**31 - 1,
                               'item_guid': 2**32 - 1, 'item_bag': 2**32 - 1, 'item_slot': 2**32 - 1, 'gameobject_guid': 2**32 - 1,
                               'vendor_slot': 2**32 - 1, 'mail_id': 2**32 - 1, 'mail_item_guid': 2**32 - 1,
                               'auction_id': 2**32 - 1, 'nearest_creature_guid': 2**32 - 1,
                               'equipment_set_guid': 9, 'packed_equipment_set_guid': 9,
                               'stabled_pet': 3, 'wildcard_entry': 255, 'wildcard_pending_cards': 1000,
                               'wildcard_lowest_card': 7}[kind]
                    number(value, f'{where}.fields[{index}]', 0, maximum, True)
        if 'value' in step and action != 'set_reputation':
            number(step['value'], f'{where}.value', 1 if action == 'set_health' else 0, 2**31 - 1, True)
        if action == 'set_health_pct':
            require(('entry' in step) != ('target' in step), f'{where}: needs exactly one of entry or target')
            number(step['pct'], f'{where}.pct', 1, 99, True)
        if action == 'set_combat_avoidance':
            require(step.get('target', step['actor']) in player_ids,
                    f'{where}: combat avoidance fixture needs a player target')
            for key in ('dodge', 'parry', 'block'):
                if key in step:
                    number(step[key], f'{where}.{key}', 0, 100)
            if 'rejected' in step:
                require(type(step['rejected']) is bool and 'block' in step,
                        f'{where}: rejected is a boolean that expects the block fixture to be refused')
                require(step['rejected'] is not True or step['block'] > 0,
                        f'{where}: a block chance of 0 is always reached, so it cannot be refused')
        if action == 'set_health' and 'maximum' in step:
            require(step['actor'] in player_ids, f'{where}: maximum health fixture needs a player or their pet')
            number(step['maximum'], f'{where}.maximum', 1, 2**31 - 1, True)
            require(step['value'] <= step['maximum'], f'{where}: health exceeds fixture maximum')
        if action in {'snapshot', 'assert'}:
            metric = step['metric']
            if 'difficulty' in step:
                number(step['difficulty'], f'{where}.difficulty', 0, 3, True)
            if metric in TIMELINE_METRICS:
                validate_timeline_step(step, where, encounter_started, actor_ids)
            else:
                require(not TIMELINE_FIELDS & step.keys(), f'{where}: event fields only apply to timeline metrics')
            require(('chat_type' in step) == (metric == 'chat_log_rows'), f'{where}: chat_type belongs to chat_log_rows')
            require(metric == 'chat_log_rows' or not {f for f in step if f.startswith('chat_')},
                    f'{where}: chat fields belong to chat_log_rows')
            if metric == 'chat_log_rows':
                require(step['actor'] in player_ids, f'{where}: chat_log_rows needs a player')
                require(step['chat_type'] in CHAT_TYPES, f'{where}: unknown chat_type')
                if 'chat_target' in step:
                    require(step['chat_target'] in player_ids, f'{where}: chat_target must name a player')
                for field in ('chat_text', 'chat_channel', 'chat_subject', 'chat_name', 'chat_target_name'):
                    if field in step:
                        require(isinstance(step[field], str), f'{where}: {field} must be a string')
                for field in CHAT_LOG_FLAGS:
                    if field in step:
                        require(type(step[field]) is bool, f'{where}: {field} must be boolean')
                if 'chat_emote' in step:
                    number(step['chat_emote'], f'{where}.chat_emote', 0, 65535, True)
            if metric == 'chat_log_dropped':
                require(scenario.get('chat_log') is True, f'{where}: chat_log_dropped needs chat_log')
            if metric in EVENT_TIME_METRICS:
                validate_event_time_step(step, where, actor_ids, player_ids)
            else:
                require(not EVENT_TIME_FIELDS & step.keys(),
                        f'{where}: stream and since_spell only apply to event time metrics')
            require(('economy_event' in step) == (metric == 'economy_log_rows'), f'{where}: economy_event belongs to economy_log_rows')
            require(metric == 'economy_log_rows' or not {f for f in step if f.startswith('economy_')},
                    f'{where}: economy fields belong to economy_log_rows')
            if metric == 'economy_log_queued':
                require(step['actor'] in player_ids, f'{where}: economy_log_queued needs a player')
            if metric == 'economy_log_rows':
                require(step['actor'] in player_ids, f'{where}: economy_log_rows needs a player')
                require(step['economy_event'] in ECONOMY_EVENTS, f'{where}: unknown economy_event')
                if 'item' in step:
                    number(step['item'], f'{where}.item', 1, 2**31 - 1, True)
                if 'economy_save' in step:
                    require(type(step['economy_save']) is bool, f'{where}: economy_save must be boolean')
                for field in ('economy_other', 'economy_other_account'):
                    if field in step:
                        require(step[field] in player_ids, f'{where}: {field} must name a player')
                if 'economy_item_of' in step:
                    number(step['economy_item_of'], f'{where}.economy_item_of', 1, 2**31 - 1, True)
                for field in ('economy_count', 'economy_cost_item', 'economy_cost_count', 'economy_source'):
                    if field in step:
                        number(step[field], f'{where}.{field}', 0, 2**32 - 1, True)
                for field in ('economy_gold', 'economy_tokens', 'economy_min_tokens'):
                    if field in step:
                        number(step[field], f'{where}.{field}', -2**62, 2**62, True)
            if 'creator_only' in step:
                require(metric == 'owned_creature_count', f'{where}: creator_only needs owned_creature_count')
                require(type(step['creator_only']) is bool, f'{where}: creator_only must be boolean')
            if metric == 'owned_creature_count' and 'target' in step:
                require(step['target'] in actor_ids, f'{where}: owned creature victim target must be a scenario unit')
            if metric in {'equipped_item', 'visible_item', 'equip_result'}:
                require(step['actor'] in player_ids, f'{where}: equipment metric needs a player')
                number(step.get('slot'), f'{where}.slot', 0, 18, True)
            if metric == 'equip_result':
                number(step.get('item'), f'{where}.item', 1, 2**31 - 1, True)
            if metric in {'known_entry_rank', 'owned_creature_spell_proc_count', 'owned_creature_summon_count',
                          'owned_creature_spell_cast_count', 'owned_creature_total_cast_count'}:
                require(step['actor'] in player_ids, f'{where}: metric needs a player')
                number(step.get('entry'), f'{where}.entry', 1, 2**31 - 1, True)
            if metric in {'pet_autocast_enabled', 'owned_creature_spell_proc_count', 'owned_creature_spell_cast_count'}:
                number(step.get('spell'), f'{where}.spell', 1, 2**31 - 1, True)
            if metric == 'owned_creature_total_cast_count' and 'spell' in step:
                number(step['spell'], f'{where}.spell', 1, 2**31 - 1, True)
            if 'triggered' in step:
                require(metric == 'owned_creature_total_cast_count',
                        f'{where}: triggered applies to owned_creature_total_cast_count')
                require(type(step['triggered']) is bool, f'{where}: triggered must be boolean')
            if 'cumulative' in step:
                require(metric == 'owned_creature_total_cast_count',
                        f'{where}: cumulative applies to owned_creature_total_cast_count')
                require(type(step['cumulative']) is bool, f'{where}: cumulative must be boolean')
            if metric in {'spell_damage_done', 'spell_damage_taken'} and 'base' in step:
                number(step['base'], f'{where}.base', 0, 2**32 - 1, True)
            if 'stacks' in step:
                require(metric == 'spell_damage_taken', f'{where}: stacks applies to spell_damage_taken')
                number(step['stacks'], f'{where}.stacks', 1, 255, True)
                require(step.get('base', 1000) * step['stacks'] <= 2**32 - 1,
                        f'{where}: base times stacks must fit in 32 bits')
            if metric in {'combo_points', 'game_mode_mask', 'pet_autocast_enabled'}:
                require(step['actor'] in player_ids, f'{where}: metric needs a player')
            if metric == 'victim':
                require('target' in step, f'{where}: victim metric requires a target')
            if metric == 'unit_target':
                require(step.get('target') in actor_ids, f'{where}: unit_target metric needs the targeted unit')
            if metric == 'can_attack':
                require(step.get('target') in actor_ids, f'{where}: can_attack metric needs the attacked unit')
                if 'spell' in step:
                    number(step['spell'], f'{where}.spell', 1, 2**32 - 1, True)
            if metric == 'reaction_to':
                require(step.get('target') in actor_ids, f'{where}: reaction_to metric needs the target unit')
            if metric == 'carried_aura_count':
                require(type(step.get('spells')) is list and 0 < len(step['spells']) <= 50,
                        f'{where}: carried_aura_count must list 1-50 spells')
                for index, spell in enumerate(step['spells']):
                    number(spell, f'{where}.spells[{index}]', 1, 2**32 - 1, True)
            elif 'spells' in step:
                require(False, f'{where}: spells only applies to carried_aura_count')
            if 'periodic' in step:
                require(metric in SPELL_DAMAGE_METRICS | {'spell_damage_done', 'spell_damage_taken',
                                                         'spell_healing_done', 'spell_healing_taken',
                                                         'spell_log_count', 'spell_absorb_total',
                                                         'spell_resist_total', 'spell_damage_with_resist_total',
                                                         'script_damage_dealt'}
                        and type(step['periodic']) is bool,
                        f'{where}: periodic requires a damage/healing calculation and a boolean')
            require(metric in METRICS, f'{where}: unknown metric')
            if metric == 'creature_cast_result':
                require(step['actor'] not in player_ids and 'spell' in step,
                        f'{where}: creature_cast_result needs a creature actor and a spell')
            if metric in {'xp', 'next_level_xp', 'skill_value', 'skill_maximum', 'skill_bonus'}:
                require(step['actor'] in player_ids, f'{where}: XP/skill metric needs a player')
                if metric in {'skill_value', 'skill_maximum', 'skill_bonus'}:
                    number(step.get('skill'), f'{where}.skill', 1, 65535, True)
            if metric in {'player_name', 'name_lookup'}:
                require(step['actor'] in player_ids and isinstance(step.get('name'), str)
                        and bool(step['name']), f'{where}: name metric needs a player and name')
            elif 'name' in step:
                require(False, f'{where}: name only applies to name metrics')
            if metric in {'view_level', 'sent_level', 'sent_max_health', 'sent_faction', 'sent_free_for_all_pvp',
                          'sent_visible_item'}:
                require(step['actor'] in player_ids and 'target' in step,
                        f'{where}: view metric needs a player and target')
            if metric in {'level_for_target', 'reward_level_for_target', 'weapon_skill_for_target',
                          'defense_skill_for_target'}:
                require(step['actor'] in player_ids and step.get('target') in actor_ids,
                        f'{where}: target combat metric needs a player and target')
            if metric == 'weapon_skill_for_target':
                number(step.get('hand', 0), f'{where}.hand', 0, 2, True)
            if metric == 'honor_points':
                require(step['actor'] in player_ids, f'{where}: honor metric needs a player')
            if metric == 'battleground_output_ratio':
                require(step['actor'] in player_ids, f'{where}: output ratio metric needs a player')
                require(not ('pet' in step and 'entry' in step), f'{where}: pet and entry are exclusive')
                if 'entry' in step:
                    number(step['entry'], f'{where}.entry', 1, 2**31 - 1, True)
            if metric == 'scaled_output':
                require(step['actor'] in player_ids and step.get('target') in actor_ids,
                        f'{where}: scaled output needs a player and target')
                number(step.get('amount'), f'{where}.amount', 1, 2**31 - 1, True)
                require(type(step.get('healing', False)) is bool, f'{where}.healing must be a boolean')
                require(type(step.get('absorb', False)) is bool, f'{where}.absorb must be a boolean')
            if metric == 'sent_visible_item':
                number(step.get('slot'), f'{where}.slot', 0, 18, True)
            if metric in {'creature_query_rank', 'creature_query_quest_item'}:
                require(step['actor'] in player_ids, f'{where}: creature query metric needs a player')
                number(step.get('entry'), f'{where}.entry', 1, 2**31 - 1, True)
            if metric == 'creature_query_quest_item':
                number(step.get('item'), f'{where}.item', 1, 2**32 - 1, True)
            if metric in {'map_id', 'instance_id', 'battleground_queued', 'battleground_invited_max_level', 'map_difficulty', 'nearby_creature_template',
                          'area_id', 'nearby_creature_max_health',
                          'nearby_creature_health_pct', 'nearby_creature_sent_spellclick', 'nearby_creature_sent_gossip', 'nearby_creature_can_attack',
                          'nearby_creature_mount_display', 'nearby_creature_display', 'nearby_creature_aura_count',
                          'nearby_creature_scale', 'nearby_creature_at_client', 'nearby_creature_selectable',
                          'loot_gear_item_level'}:
                require(step['actor'] in player_ids, f'{where}: dungeon/loot metric needs a player')
            if metric in {'nearby_creature_template', 'nearby_creature_max_health', 'nearby_creature_health_pct',
                          'nearby_creature_sent_spellclick', 'nearby_creature_sent_gossip', 'nearby_creature_can_attack',
                          'nearby_creature_mount_display', 'nearby_creature_display', 'nearby_creature_aura_count',
                          'nearby_creature_scale', 'nearby_creature_at_client', 'nearby_creature_selectable'}:
                number(step.get('entry'), f'{where}.entry', 1, 2**32 - 1, True)
            if metric == 'nearby_creature_aura_count':
                number(step.get('spell'), f'{where}.spell', 1, 2**31 - 1, True)
            if metric == 'spawn_respawn_remaining':
                require(step['actor'] in player_ids, f'{where}: spawn respawn metric needs a player')
                number(step.get('spawn'), f'{where}.spawn', 1, 2**32 - 1, True)
            validate_placement_metric(step, where, player_ids)
            require(metric not in PLACEMENT_AUDIT_METRICS or placement_audited,
                    f'{where}: placement audit metric needs an earlier placement_audit')
            require('entries' not in step or metric in {'map_creature_count', 'nearby_gameobject_count'},
                    f'{where}: entries only applies to map creature and nearby gameobject counts')
            if metric == 'nearby_gameobject_count':
                require(('entry' in step) != ('entries' in step), f'{where}: give entry or entries, not both')
                if 'entries' in step:
                    require(type(step['entries']) is list and 0 < len(step['entries']) <= 50,
                            f'{where}.entries must be a list of 1 to 50 entries')
                    for index, entry in enumerate(step['entries']):
                        number(entry, f'{where}.entries[{index}]', 1, 2**32 - 1, True)
                    require(len(set(step['entries'])) == len(step['entries']), f'{where}.entries has a duplicate entry')
            if metric == 'map_creature_count':
                require(step['actor'] in player_ids, f'{where}: creature count needs a player')
                if 'entry' in step:
                    number(step['entry'], f'{where}.entry', 1, 2**32 - 1, True)
                if 'entries' in step:
                    require('entry' not in step, f'{where}: give entry or entries, not both')
                    require(isinstance(step['entries'], list) and step['entries'],
                            f'{where}.entries must be a non-empty list')
                    for index, entry in enumerate(step['entries']):
                        number(entry, f'{where}.entries[{index}]', 1, 2**32 - 1, True)
            if metric in {'nearest_creature_distance', 'nearby_creature_orientation', 'nearby_creature_height',
                          'nearby_creature_facing_offset'}:
                require(step['actor'] in player_ids, f'{where}: creature distance needs a player')
                number(step.get('entry'), f'{where}.entry', 1, 2**32 - 1, True)
            if 'radius' in step:
                require(metric == 'nearest_creature_distance',
                        f'{where}: radius only applies to the nearest creature distance')
                number(step['radius'], f'{where}.radius', 0, MAX_NEAREST_CREATURE_RADIUS)
                require(step['radius'] > 0, f'{where}: radius must be positive')
            if metric == 'nearby_creature_facing_offset':
                number(step.get('target_entry'), f'{where}.target_entry', 1, 2**32 - 1, True)
            if metric == 'nearby_creature_height':
                require(step.get('target') in actor_ids, f'{where}: creature height needs the reference unit')
            if metric == 'map_creatures_below_floor':
                require(step['actor'] in player_ids, f'{where}: floor check needs a player')
            if metric == 'nearby_creature_count':
                require(step['actor'] in player_ids, f'{where}: creature count needs a player')
                number(step.get('entry'), f'{where}.entry', 1, 2**32 - 1, True)
                if 'spell' in step:
                    number(step['spell'], f'{where}.spell', 1, 2**32 - 1, True)
            if 'dead' in step:
                require(metric == 'nearby_creature_count' and type(step['dead']) is bool,
                        f'{where}: dead is a boolean of nearby creature counts')
            for field in ('min_level', 'max_level', 'min_home_distance'):
                if field in step:
                    require(metric == 'nearby_creature_count',
                            f'{where}: {field} only applies to nearby creature counts')
                    if field == 'min_home_distance':
                        number(step[field], f'{where}.{field}', 0)
                    else:
                        number(step[field], f'{where}.{field}', 1, 255, True)
            if metric == 'nearby_creature_count':
                require(step.get('min_level', 1) <= step.get('max_level', 255),
                        f'{where}: creature level bounds are reversed')
            if metric == 'lfg_state':
                require(step['actor'] in player_ids, f'{where}: LFG state metric needs a player')
            if metric in {'lfg_selected_dungeon_count', 'lfg_selected_dungeon'}:
                require(step['actor'] in player_ids, f'{where}: LFG selected dungeon metric needs a player')
            if metric == 'lfg_selected_dungeon':
                number(step.get('dungeon'), f'{where}.dungeon', 1, 2**24 - 1, True)
            if metric == 'lfg_need_allowed':
                require(step['actor'] in player_ids, f'{where}: LFG Need metric needs a player')
                number(step.get('item'), f'{where}.item', 1, 2**32 - 1, True)
            if metric == 'item_usable':
                require(step['actor'] in player_ids, f'{where}: item usability metric needs a player')
                number(step.get('item'), f'{where}.item', 1, 2**32 - 1, True)
            if metric == 'lfg_lock_status':
                require(step['actor'] in player_ids, f'{where}: LFG lock metric needs a player')
                number(step.get('dungeon'), f'{where}.dungeon', 1, 2**24 - 1, True)
            if metric in {'in_arena', 'arena_points', 'arena_team_members', 'arena_team_season_games',
                          'arena_team_season_wins'}:
                require(step['actor'] in player_ids, f'{where}: arena metric needs a player')
            if metric in {'arena_team_members', 'arena_team_season_games', 'arena_team_season_wins'}:
                number(step.get('slot'), f'{where}.slot', 0, 2, True)
            if metric in {'battleground_team', 'battleground_status', 'team', 'name_query_race'}:
                require(step['actor'] in player_ids, f'{where}: team metric needs a player')
            if metric == 'lfg_dungeon_disabled':
                number(step.get('dungeon'), f'{where}.dungeon', 1, 2**24 - 1, True)
            if metric in {'quest_level', 'quest_xp', 'quest_log_sent_level', 'quest_log_sent_level_count', 'quest_log_sent_xp',
                          'quest_offer_sent_xp', 'quest_query_scaled',
                          'quest_query_reward_choice', 'quest_query_text_contains', 'quest_query_type',
                          'quest_query_sort'}:
                require(step['actor'] in player_ids and 'quest' in step,
                        f'{where}: quest metric needs a player and quest')
            if metric == 'quest_query_text_contains':
                require(isinstance(step.get('text'), str) and bool(step['text']),
                        f'{where}: quest_query_text_contains needs text')
            if metric.startswith('aura') or metric in {
                    'knows_spell', 'spell_rank', 'first_rank_spell', 'cooldown_ms', 'vehicle_spell_cooldown_ms', 'spell_cooldown_packet_ms',
                    'spell_cooldown_modify_count', 'sent_aura_amount', 'global_cooldown_ms', 'spell_charges', 'cast_remaining_ms', 'has_talent',
                    'pet_knows_spell', 'client_knows_spell', 'client_spellbook_copies', 'learned_spell_at',
                    'client_cooldown_ready', 'client_cooldown_clears', 'client_cooldown_blocked_casts',
                    'skill_line_ability', 'skill_line_ability_at', 'skill_line_ability_race_mask',
                    'skill_line_after_initial', 'skill_line_after_learned',
                    'pet_aura_stacks', 'pet_aura_duration_ms', 'charm_aura_stacks', 'spell_active',
                    'dynamic_object', 'dynamic_object_count', 'dynamic_object_duration_ms', 'dynamic_object_height',
                    'dynamic_object_radius', 'dynamic_object_size', 'spell_power_cost',
                    'skill_line_for_spell',
                    'spell_damage_done', 'spell_damage_taken', 'spell_healing_taken', 'spell_hit_bonus_taken',
                    'spell_cast_count', 'spell_go_count', 'spell_modifier', 'spell_cast_time_ms',
                    'client_cast_time_ms', 'client_attributes', 'client_spell_targets', 'spell_start_unit_target',
                    'spell_start_mechanic_immune',
                    'spell_max_range', 'spell_ignores_los', 'spell_max_stacks', 'spell_duration_ms', 'spell_healing_done',
                    'spell_done_crit_chance',
                    'spell_family_flags',
                    'spell_taken_crit_chance',
                    'spell_done_crit_chance_scripted',
                    'melee_spell_damage_done', 'melee_spell_damage_done_scripted',
                    'script_spell_damage_taken', 'spell_id_for_difficulty', 'script_periodic_damage_taken',
                    'script_spell_damage_dealt', 'script_periodic_damage_dealt',
                    'script_heal_received', 'spell_effect_value', 'spell_effect_radius', 'spell_critical_damage',
                    'armor_reduced_damage', 'spell_calc_amount_hooks',
                    'spell_immune', 'spell_effect_immune',
                    'spell_log_count', 'spell_absorb_total', 'spell_resist_total', 'spell_damage_with_resist_total',
                    'spell_uses_armor', 'pet_aura_amount', 'pet_aura_amplitude_ms', 'spell_heal_absorb_total',
                    'spell_energize_count', 'spell_energize_total', 'spell_proc_count', 'spell_proc_chance',
                    'spell_proc_cooldown_ms',
                    'aura_proc_rate', 'aura_proc_pair_rate',
                    'temporary_spell_replacement',
                    'cast_failure',
                    'trainer_window_state', 'trainer_window_ability', 'spellbook_superseded_for',
                    'spellbook_loud_supersedes_for', 'spellbook_client_notable',
                    'spellbook_notify_id_mismatches', 'client_chat_lines_for',
                    'client_removals_keeping_buttons_for', 'client_placing_learns_for',
                    'client_placing_supersedes_for', 'client_spell_rank_for', 'client_spell_caster_aura_for',
                    'client_spell_row_restored', 'client_spell_field'} | SPELL_DAMAGE_METRICS | SPELL_HEAL_METRICS:
                require('spell' in step, f'{where}: metric needs spell')
                if metric == 'spell_id_for_difficulty':
                    require('target' in step, f'{where}: spell_id_for_difficulty needs a target')
            if 'victim_state' in step:
                require(metric in ('melee_attacks_taken', 'melee_attack_taken_last_ms'),
                        f'{where}: victim_state only filters melee attacks taken')
                number(step['victim_state'], f'{where}.victim_state', 0, MAX_VICTIM_STATE, True)
            if 'block_kind' in step:
                require(metric in ('melee_blocks_taken_count', 'melee_blocks_taken_total'),
                        f'{where}: block_kind only filters melee_blocks_taken metrics')
                allowed_kinds = {'all', 'normal', 'critical', 'other', 'full'} if metric == 'melee_blocks_taken_count' \
                    else {'all', 'normal', 'critical', 'other'}
                require(step['block_kind'] in allowed_kinds, f'{where}: invalid block_kind')
            for key in ('glancing', 'blocked'):
                if key in step:
                    require(metric in MELEE_OUTCOME_METRICS or (key == 'blocked' and metric in SPELL_DAMAGE_METRICS),
                            f'{where}: {key} only filters melee or spell damage events')
                    require(type(step[key]) is bool, f'{where}: {key} must be boolean')
            if 'caster_entry' in step:
                require(metric in SPELL_DAMAGE_METRICS | SPELL_HEAL_METRICS |
                        {'spell_energize_count', 'spell_energize_total'},
                        f'{where}: caster_entry only filters spell damage or healing events')
                require(not ({'entry', 'pet', 'caster'} & step.keys()),
                        f'{where}: caster_entry replaces the entry, pet and caster filters')
                number(step['caster_entry'], f'{where}.caster_entry', 1, 2**32 - 1, True)
            if 'target_entry' in step and metric != 'nearby_creature_facing_offset':
                require(metric in SPELL_DAMAGE_METRICS, f'{where}: target_entry only filters spell damage events')
                require('target' not in step, f'{where}: target_entry replaces the target filter')
                number(step['target_entry'], f'{where}.target_entry', 1, 2**32 - 1, True)
            if 'resisted' in step:
                require(metric in SPELL_DAMAGE_METRICS, f'{where}: resisted only filters spell damage events')
                require(type(step['resisted']) is bool, f'{where}: resisted must be boolean')
            for key in ('pet', 'critical'):
                if key in step:
                    require(metric in SPELL_DAMAGE_METRICS | SPELL_HEAL_METRICS |
                            {'spell_log_count', 'spell_absorb_total', 'spell_resist_total'}
                            or (key == 'critical' and metric == 'spell_heal_absorb_total')
                            or (key == 'critical' and metric in MELEE_OUTCOME_METRICS | EVENT_TIME_METRICS
                                | {'spell_damage_with_resist_total'})
                            or (key == 'pet' and metric in {'spell_go_count', 'spell_energize_count',
                                                           'spell_energize_total',
                                                           'armor_reduced_damage', 'spell_effect_value',
                                                           'spell_damage_done', 'script_melee_damage_dealt',
                                                           'script_spell_damage_dealt',
                                                           'script_periodic_damage_dealt',
                                                           'battleground_output_ratio', 'can_detect',
                                                           'can_attack', 'aura_seen_icons', 'aura_seen_count'}),
                            f'{where}: {key} only filters supported spell combat events')
                    require(type(step[key]) is bool, f'{where}: {key} must be boolean')
            if metric in SPELL_DAMAGE_METRICS | {'spell_go_count'} and 'entry' in step:
                number(step['entry'], f'{where}.entry', 1, 2**32 - 1, True)
                require('pet' not in step, f'{where}: spell combat query selects either pet or entry')
            if metric in SPELL_DAMAGE_METRICS | {'spell_go_count'} and 'caster' in step:
                require('pet' not in step and 'entry' not in step, f'{where}: cast query selects one caster source')
            if 'target_pet' in step:
                require(metric in SPELL_HEAL_METRICS | {'spell_energize_count', 'spell_energize_total'}
                        and step.get('target') in player_ids, f'{where}: target_pet needs a healing or energize target player')
                require(type(step['target_pet']) is bool, f'{where}: target_pet must be boolean')
            if metric in {'spell_damage_done', 'melee_damage_done', 'spell_damage_taken', 'melee_damage_taken',
                          'spell_healing_done', 'spell_healing_taken', 'spell_done_crit_chance',
                          'spell_taken_crit_chance', 'spell_done_crit_chance_scripted', 'melee_spell_damage_done',
                          'melee_spell_damage_done_scripted',
                          'spell_critical_damage', 'armor_reduced_damage', 'spell_immune', 'spell_effect_immune',
                          'distance_2d', 'can_detect'} \
                    or metric.startswith('script_'):
                require('target' in step, f'{where}: damage metric needs target')
            if 'owned_entry' in step:
                require(metric in {'can_detect', 'can_attack'} and not step.get('pet', False),
                        f'{where}: owned_entry selects an observing creature instead of a pet')
                number(step['owned_entry'], f'{where}.owned_entry', 1, 2**32 - 1, True)
            if metric == 'school_prohibited':
                number(step.get('school_mask'), f'{where}.school_mask', 1, 127, True)
            elif metric in SPELL_DAMAGE_METRICS and 'school_mask' in step:
                number(step['school_mask'], f'{where}.school_mask', 1, 127, True)
            if metric == 'aura_proc_pair_rate':
                number(step.get('other_spell'), f'{where}.other_spell', 1, 2**32 - 1, True)
                if 'other_item' in step:
                    number(step['other_item'], f'{where}.other_item', 1, 2**32 - 1, True)
                require(step.get('outcome') in ('first', 'second', 'both', 'none'),
                        f'{where}: outcome must be first, second, both or none')
            if metric in ('aura_proc_rate', 'aura_proc_pair_rate'):
                require('target' in step, f'{where}: {metric} metric needs target')
                number(step.get('type_mask'), f'{where}.type_mask', 1, 2**32 - 1, True)
                for key in ('trigger_spell', 'hit_mask', 'spell_type_mask', 'phase_mask'):
                    if key in step:
                        number(step[key], f'{where}.{key}', 0, 2**32 - 1, True)
                if 'trials' in step:
                    number(step['trials'], f'{where}.trials', 1, 1000000, True)
                if 'attack_type' in step:
                    number(step['attack_type'], f'{where}.attack_type', 0, 2, True)
                if 'item' in step:
                    number(step['item'], f'{where}.item', 1, 2**32 - 1, True)
                for key in ('incoming', 'heal'):
                    if key in step:
                        require(type(step[key]) is bool, f'{where}: {key} must be boolean')
            if metric in {'distance', 'target_facing_offset'}:
                require('target' in step, f'{where}: {metric} metric needs target')
            if metric == 'has_aura_state':
                require('target' in step, f'{where}: {metric} metric needs target')
                number(step.get('aura_state'), f'{where}.aura_state', 0, 32, True)
            if metric in {'point_distance_2d', 'point_line_of_sight', 'spawn_distance'} or metric in POINT_PLACEMENT_METRICS:
                for key in ('x', 'y'):
                    number(step.get(key), f'{where}.{key}', -17000, 17000)
            elif 'x' in step or 'y' in step:
                require(False, f'{where}: x and y only apply to point metrics')
            if metric == 'owned_creature_aura_type_count':
                number(step.get('aura_type'), f'{where}.aura_type', 1, 366, True)
            if metric in {'stat', 'stat_exact', 'owned_creature_stat', 'pet_stat'}:
                number(step.get('stat'), f'{where}.stat', 0, 4, True)
            if metric == 'track_creature_type':
                number(step.get('id'), f'{where}.id', 1, 32, True)
            if metric == 'aura_script_value':
                number(step.get('key'), f'{where}.key', 0, 2**32 - 1, True)
            if metric in {'resistance', 'spell_power', 'healing_power', 'spell_resist_chance'}:
                number(step.get('school'), f'{where}.school', 1, 6, True)
            if metric == 'spell_resist_chance':
                require('target' in step, f'{where}: {metric} metric needs target')
            if metric in {'combat_rating', 'combat_rating_bonus'}:
                number(step.get('rating'), f'{where}.rating', 0, 24, True)
            if metric == 'aoe_damage_taken':
                number(step.get('school'), f'{where}.school', 0, 6, True)
            if metric in {'reputation', 'reputation_gain'}:
                require('id' in step, f'{where}: reputation metric needs faction id')
            if metric == 'spell_modifier':
                number(step.get('op'), f'{where}.op', 0, 31, True)
                number(step.get('base'), f'{where}.base')
            if 'flat_coefficient_modifier' in step:
                require(metric == 'spell_effect_value' and not step.get('pet', False),
                        f'{where}: flat_coefficient_modifier needs a player spell effect query')
                number(step['flat_coefficient_modifier'], f'{where}.flat_coefficient_modifier',
                       -(2**31), 2**31 - 1, True)
            if metric == 'spell_family_flags':
                number(step.get('index', 0), f'{where}.index', 0, 2, True)
            if metric == 'client_spell_field':
                require('field' in step, f'{where}: client_spell_field needs a field')
                number(step['field'], f'{where}.field', 0, 135, True)
            if 'hand' in step:
                maximum = 1 if metric in {'melee_attack_count', 'melee_damage_count', 'melee_damage_total',
                                          'melee_misses_dealt', 'melee_dodges_dealt', 'melee_parries_dealt'} else 2
                number(step['hand'], f'{where}.hand', 0, maximum, True)
            if 'school' in step and metric == 'spell_crit_chance':
                number(step['school'], f'{where}.school', 0, 6, True)
            if metric in {'carried_item_level', 'carried_item_required_level', 'carried_item_armor',
                          'carried_item_scaling_level', 'carried_item_stat', 'loot_offered_item_count',
                          'forced_loot_count', 'bank_item_count'}:
                require('item' in step, f'{where}: metric needs item')
            if metric == 'skinning_loot_chance':
                number(step.get('entry'), f'{where}.entry', 1, 2**32 - 1, True)
                number(step.get('item'), f'{where}.item', 1, 2**32 - 1, True)
            if metric == 'bank_item_count':
                require(step['actor'] in player_ids, f'{where}: bank_item_count needs a player')
            if metric == 'item_count':
                require(('item' in step) != ('items' in step), f'{where}: metric needs item or items')
                if 'items' in step:
                    require(isinstance(step['items'], list) and step['items'],
                            f'{where}.items must be a non-empty list')
                    for index, item in enumerate(step['items']):
                        number(item, f'{where}.items[{index}]', 1, 2**32 - 1, True)
            require('items' not in step or metric in ('item_count', 'item_loot_item_rate'),
                    f'{where}: items only applies to item counts and item loot rates')
            if metric == 'carried_item_stat':
                number(step.get('stat'), f'{where}.stat', 0, 255, True)
            if metric in {'item_random_property', 'item_suffix_factor', 'item_enchantment',
                          'item_enchantment_duration', 'item_guid', 'item_soulbound', 'item_duration',
                          'vanity_owned'}:
                require(step['actor'] in player_ids, f'{where}: item observation needs a player')
                number(step.get('item'), f'{where}.item', 1, 2**32 - 1, True)
                if metric in {'item_enchantment', 'item_enchantment_duration'}:
                    number(step.get('slot'), f'{where}.slot', 0, 11, True)
            if metric == 'carried_pool_item_count':
                require('cache' in step, f'{where}: metric needs the cache item it checks against')
                for option in ('dominant_stat', 'off_stat'):
                    if option in step:
                        number(step[option], f'{where}.{option}', 3, 6, True)
                if 'unwearable' in step:
                    require(isinstance(step['unwearable'], bool), f'{where}.unwearable must be a boolean')
            if 'below_armor_class' in step:
                require(metric in {'carried_pool_item_count', 'loot_count'},
                        f'{where}: below_armor_class applies only to cache rewards and the open loot window')
                number(step['below_armor_class'], f'{where}.below_armor_class', 2, 4, True)
            if 'reference' in step:
                require(metric == 'loot_count' or
                        (metric == 'carried_pool_item_count' and step.get('table') == 'loot'),
                        f'{where}: reference only applies to loot pools and the open loot window')
                number(step['reference'], f'{where}.reference', 1, 2**32 - 1, True)
            if 'tank_stats' in step:
                require(metric in {'carried_item_count', 'carried_pool_item_count'},
                        f'{where}: tank_stats only applies to carried item counts')
                require(isinstance(step['tank_stats'], bool), f'{where}.tank_stats must be a boolean')
            if metric == 'pool_variant_count':
                require('cache' in step, f'{where}: metric needs the cache item it checks against')
            if metric == 'pool_retired_item_count':
                require('cache' in step, f'{where}: metric needs the cache item it checks against')
            if metric == 'pool_row_count':
                require('cache' in step, f'{where}: metric needs the cache item it checks against')
            if metric == 'pool_wieldable_item_count':
                require('cache' in step, f'{where}: metric needs the cache item it checks against')
                if 'inventory_type' in step:
                    number(step['inventory_type'], f'{where}.inventory_type', 0, 28, True)
            if metric == 'pool_item_present':
                require('cache' in step, f'{where}: metric needs the cache item it checks against')
                require('item' in step, f'{where}: metric needs the item to look for')
            if metric in ('cache_token_count', 'cache_token_stage', 'cache_token_present'):
                require('cache' in step, f'{where}: metric needs the cache item it checks against')
            if metric == 'cache_token_present':
                require('item' in step, f'{where}: metric needs the token to look for')
            if metric in ('mail_has_item', 'account_other_item_count', 'account_other_bank_item_count'):
                require('item' in step, f'{where}: metric needs the item to look for')
            if metric in ('personal_bank_money', 'personal_bank_money_row', 'personal_bank_tab_rows'):
                require(step.get('bank_kind') in {'personal', 'realm'}, f'{where}: bank_kind must be personal or realm')
                if 'owner_id' in step:
                    number(step['owner_id'], f'{where}.owner_id', 1, 2**63 - 1, True)
            if metric == 'mail_pool_item_count':
                require('cache' in step, f'{where}: metric needs the cache item it checks against')
            if metric in ('notification_contains', 'area_message_contains'):
                require(isinstance(step.get('text'), str) and step['text'].strip(),
                        f'{where}: metric needs the text to look for')
            if metric == 'quest_rewarded':
                require('quest' in step, f'{where}: metric needs quest')
            if metric == 'has_achievement':
                require('achievement' in step, f'{where}: metric needs achievement')
            if metric == 'achievement_criteria_progress':
                require('criteria' in step, f'{where}: metric needs criteria')
            if metric == 'has_title':
                require('title' in step, f'{where}: metric needs title')
            if metric == 'who_class':
                require(step.get('target') in player_ids, f'{where}: Who class metric needs a target player')
            if metric in {'friend_status', 'friend_area', 'friend_notices'}:
                require(step.get('target') in player_ids and step['target'] != step.get('actor'),
                        f'{where}: friend metric needs another target player')
            if metric == 'friend_notices':
                require(step.get('notice') in {'online', 'offline'},
                        f'{where}: friend notice must be online or offline')
            if metric in {'controlled_aura_count', 'controlled_aura_min_damage', 'controlled_aura_max_damage'}:
                require('spell' in step, f'{where}: metric needs the aura spell')
            if metric == 'owned_creature_count':
                require('entry' in step, f'{where}: metric needs creature entry')
                require('caster' not in step or 'spell' in step, f'{where}: aura caster filter needs spell')
                if 'ranged_weapon_subclass' in step:
                    number(step['ranged_weapon_subclass'], f'{where}.ranged_weapon_subclass', 0, 20, True)
                if 'sheath_state' in step:
                    number(step['sheath_state'], f'{where}.sheath_state', 0, 2, True)
            if metric in {'owned_creature_scale', 'owned_creature_visible', 'owned_creature_display',
                          'owned_creature_virtual_item', 'owned_creature_spacing', 'owned_creature_weapon_damage_min',
                          'owned_creature_spell_hit_chance', 'owned_creature_attackable', 'owned_creature_sent_faction', 'owned_creature_victim',
                          'owned_creature_distance_2d', 'owned_creature_remaining_ms',
                          'owned_creature_armor', 'owned_creature_stat', 'owned_creature_aura_max_duration_ms',
                          'owned_creature_aura_type_count',
                          'owned_creature_applied_aura_count', 'owned_creature_max_health',
                          'owned_creature_health', 'owned_creature_health_modifier',
                          'owned_creature_attack_time_ms', 'owned_creature_crit_chance',
                          'owned_creature_run_speed_rate', 'owned_creature_attack_power',
                          'owned_creature_spell_power', 'owned_creature_resistance',
                          'owned_creature_melee_hit_chance', 'owned_creature_cast_speed', 'owned_creature_threat',
                          'owned_creature_power', 'owned_creature_threat_multiplier',
                          'owned_creature_spell_crit_chance', 'owned_creature_react_state',
                          'owned_creature_school_spell_crit_chance', 'owned_creature_combat_reach',
                          'owned_creature_position_x', 'owned_creature_position_y', 'owned_creature_position_z',
                          'owned_creature_copy_x', 'owned_creature_copy_y'}:
                require('entry' in step, f'{where}: metric needs creature entry')
            if metric in {'owned_creature_copy_x', 'owned_creature_copy_y'}:
                require('index' in step, f'{where}: owned_creature_copy metric needs index')
                number(step['index'], f'{where}.index', 0, 31, True)
            if metric == 'owned_creature_school_spell_crit_chance':
                require('spell' in step, f'{where}: metric needs a magic probe spell')
            if metric in {'owned_creature_crit_chance', 'owned_creature_threat', 'melee_crit_chance_against'}:
                require('target' in step, f'{where}: metric needs the victim as target')
            if metric == 'owned_creature_resistance':
                require('school' in step, f'{where}: metric needs the resistance school')
            if metric == 'active_power':
                require('power' in step, f'{where}: metric needs the power type')
                number(step['power'], f'{where}.power', 0, 6, True)
            if metric == 'unit_flag_set':
                require('target' in step, f'{where}: metric needs the unit as target')
                number(step.get('field'), f'{where}.field', 1, 2, True)
                number(step.get('mask'), f'{where}.mask', 1, 2**32 - 1, True)
            elif metric == 'spell_start_mechanic_immune':
                require('spell' in step, f'{where}: metric needs the spell')
                require('field' not in step, f'{where}: field does not apply to spell_start_mechanic_immune')
                number(step.get('mask'), f'{where}.mask', 1, 2**32 - 1, True)
            elif 'mask' in step or ('field' in step and metric != 'client_spell_field'):
                require(
                    False,
                    f'{where}: field and mask apply to unit_flag_set, mask to spell_start_mechanic_immune, '
                    f'and field to client_spell_field',
                )
            if metric == 'owned_creature_health_modifier':
                require('part' in step, f'{where}: metric needs the health modifier part')
                number(step['part'], f'{where}.part', 0, 3, True)
            if metric in {'owned_creature_damage_total', 'owned_creature_damage_count',
                          'owned_creature_attack_count', 'owned_creature_avoided_count',
                          'owned_creature_heal_count',
                          'owned_creature_heal_total', 'owned_creature_effective_heal_total'}:
                require('entry' in step, f'{where}: metric needs creature entry')
                number(step['entry'], f'{where}.entry', 1, 2**32 - 1, True)
            if metric == 'owned_creature_attackable':
                require(step.get('target') in actor_ids, f'{where}: metric needs the attacking unit')
            if metric == 'owned_creature_sent_faction':
                require(step.get('target') in player_ids, f'{where}: metric needs the viewing player')
            if metric in {'aura_seen_icons', 'aura_seen_count', 'aura_seen_group_icons'}:
                require(step.get('target') in player_ids, f'{where}: metric needs the viewing player')
            if metric == 'owned_creature_victim':
                require(step.get('target') in actor_ids, f'{where}: metric needs the expected victim')
            if metric == 'owned_creature_distance_2d':
                require(step.get('target') in actor_ids, f'{where}: metric needs the unit the distance is read to')
            if metric in {'system_message_contains', 'whisper_contains'}:
                require(isinstance(step.get('text'), str) and step['text'].strip(),
                        f'{where}: metric needs the text to look for')
            if metric == 'whispers_received':
                require(step.get('from') in player_ids and isinstance(step.get('text'), str)
                        and step['text'].strip(), f'{where}: metric needs a sending player and text')
            if metric == 'armor_reduced_damage' and 'from' in step:
                require(step['from'] in actor_ids and 'pet' not in step,
                        f'{where}: from names the attacking player or creature, without pet')
            if metric in {'spellbook_offers_spell', 'spellbook_learned_alerts',
                          'spellbook_buy_succeeded', 'spellbook_buy_failed', 'cast_failure'}:
                require('spell' in step, f'{where}: metric needs spell')
            if metric in {'owned_gameobject_count', 'gameobject_remaining_ms', 'gameobject_display', 'gameobject_scale',
                          'nearby_gameobject_display', 'nearby_gameobject_orientation'}:
                require('entry' in step, f'{where}: metric needs gameobject entry')
            if metric in {'quest_status', 'quest_takeable', 'quest_objective_count', 'quest_log_slot',
                          'quest_log_client_slot', 'quest_log_client_count', 'quest_poi_count'}:
                require('quest' in step, f'{where}: metric needs quest')
            if metric == 'quest_log_sent_slot_at_extended_state':
                number(step.get('slot'), f'{where}.slot', 0, NATIVE_QUEST_LOG_SIZE - 1, True)
            if metric == 'dialog_status':
                require('entry' in step, f'{where}: metric needs creature entry')
            if metric == 'item_loot_item_rate':
                require('entry' in step and ('item' in step or 'items' in step),
                        f'{where}: metric needs an item loot entry and an item or items')
                if 'items' in step:
                    require('item' not in step, f'{where}: give item or items, not both')
                    require(isinstance(step['items'], list) and step['items'],
                            f'{where}.items must be a non-empty list of item entries')
                    for index, item in enumerate(step['items']):
                        number(item, f'{where}.items[{index}]', 1, 2**32 - 1, True)
            if 'in_container' in step:
                require(metric == 'item_loot_item_rate', f'{where}: in_container only applies to item loot rates')
                require(type(step['in_container']) is bool, f'{where}.in_container must be a boolean')
            if metric == 'creature_loot_item_rate':
                require('entry' in step and 'item' in step, f'{where}: metric needs a creature loot entry and an item')
            if metric == 'fishing_loot_item_rate':
                require('entry' in step and 'item' in step, f'{where}: metric needs a fishing loot area or zone and an item')
            if metric in ('gameobject_loot_item_rate', 'gameobject_loot_visible_item_rate'):
                require('entry' in step and 'item' in step,
                        f'{where}: metric needs a gameobject loot entry and an item')
            if metric == 'taxi_node':
                number(step.get('entry'), f'{where}.entry', 1, 2**31 - 1, True)
            if metric == 'ball_offers_quest':
                require('quest' in step, f'{where}: metric needs quest')
            if metric in {'ball_carried_quest', 'ball_turn_in_quest'}:
                require('quest' in step, f'{where}: metric needs quest')
            if metric == 'gossip_text':
                require('id' in step, f'{where}: metric needs text id')
            if metric == 'gossip_option_text':
                require(isinstance(step.get('text'), str) and step['text'].strip(),
                        f'{where}: metric needs the option text')
                number(step.get('index'), f'{where}.index', 0, 255, True)
            if metric == 'quest_menu_has':
                require('quest' in step, f'{where}: metric needs quest')
            if metric == 'world_state':
                number(step.get('variable'), f'{where}.variable', 1, 2**32 - 1, True)
            if metric == 'player_setting':
                require(isinstance(step.get('source'), str) and step['source'].strip() and 'index' in step,
                        f'{where}: metric needs a setting source and index')
                number(step['index'], f'{where}.index', 0, 2**16 - 1, True)
            if metric in {'server_packets', 'server_packet_u8', 'server_packet_u16', 'server_packet_u32',
                          'server_packet_float', 'server_packet_contains', 'server_packet_guid_of',
                          'server_packet_position_of'}:
                number(step.get('opcode'), f'{where}.opcode', 1, 0xFFFF, True)
            if metric in {'server_packet_guid_of', 'server_packet_position_of'}:
                require(step.get('target') in actor_ids, f'{where}: metric needs a target unit')
                number(step.get('offset', 0), f'{where}.offset', 0, 2**16 - 1, True)
            if metric == 'action_button_packed':
                number(step.get('button'), f'{where}.button', 0, 143, True)
            if metric in {'server_packet_u8', 'server_packet_u16', 'server_packet_u32', 'server_packet_float'}:
                number(step.get('index', 0), f'{where}.index', 0, 2**16 - 1, True)
                number(step.get('offset', 0), f'{where}.offset', 0, 2**16 - 1, True)
                number(step.get('skip_strings', 0), f'{where}.skip_strings', 0, 32, True)
            if 'from_end' in step:
                require(metric == 'server_packet_float' and isinstance(step['from_end'], bool),
                        f'{where}: from_end is a boolean for server_packet_float')
                require(not step['from_end'] or (not step.get('offset', 0) and not step.get('skip_strings', 0)),
                        f'{where}: from_end cannot combine with offset or skip_strings')
            if 'row' in step:
                require(metric in {'server_packets', 'server_packet_u8', 'server_packet_u16', 'server_packet_u32',
                                   'server_packet_float', 'server_packet_contains'},
                        f'{where}: row applies only to captured packet counts, values or text')
                number(step['row'], f'{where}.row', 0, 2**32 - 1, True)
            if 'heroic' in step:
                require(metric == 'loot_bloodforged' and isinstance(step['heroic'], bool),
                        f'{where}.heroic must be a boolean on loot_bloodforged')
            if 'rolls' in step:
                require(metric in {'creature_loot_item_rate', 'creature_loot_quality_rate', 'fishing_loot_item_rate'},
                        f'{where}: rolls applies only to loot rates')
                number(step['rolls'], f'{where}.rolls', 1, 1000000, True)
            if 'quest_loot' in step:
                require(metric == 'creature_loot_item_rate' and isinstance(step['quest_loot'], bool),
                        f'{where}.quest_loot must be a boolean on creature_loot_item_rate')
            if 'quality' in step:
                require(metric in {'loot_count', 'loot_entry', 'loot_required_level', 'loot_item_level', 'loot_bloodforged',
                                   'carried_pool_item_count'},
                        f'{where}: quality applies only to loot items and carried cache rewards')
                number(step['quality'], f'{where}.quality', 0, 7, True)
            if metric in ('at_login_flag', 'account_other_at_login_flag'):
                number(step.get('id'), f'{where}.id', 1, 0xFFFF, True)
            if metric == 'server_packet_contains':
                require(isinstance(step.get('text'), str) and step['text'].strip(),
                        f'{where}: metric needs the text to look for')
            if metric in {'knows_spell', 'spell_rank', 'first_rank_spell', 'client_knows_spell', 'client_spellbook_copies', 'has_talent',
                          'talent_points', 'active_talent_spec', 'cooldown_ms', 'vehicle_spell_cooldown_ms',
                          'spell_charges', 'client_cooldown_ready', 'client_cooldown_clears',
                          'client_cooldown_blocked_casts',
                          'action_button', 'action_button_packed', 'persisted_action_button', 'item_count',
                          'carried_item_count', 'carried_pool_item_count', 'carried_variant_item_count',
                          'carried_statless_armor_count',
                          'bank_bag_slots', 'guild_bank_tabs', 'taxi_node', 'in_flight', 'taxi_destination',
                          'stabled_pet_count',
                          'stable_result', 'pet_rows', 'permanent_instance_bind', 'instance_binds_listed', 'spell_active',
                          'cast_pushback_ms',
                          'bank_shows', 'system_messages', 'system_message_contains', 'whispers_received',
                          'whisper_contains',
                          'challenge_start_responses', 'challenge_start_code', 'owned_creature_scale', 'cast_failure',
                          'owned_creature_weapon_damage_min', 'owned_creature_spell_hit_chance',
                          'owned_creature_attackable', 'owned_creature_sent_faction', 'owned_creature_victim', 'owned_creature_virtual_item',
                          'owned_creature_distance_2d', 'owned_creature_remaining_ms',
                          'owned_creature_armor', 'owned_creature_stat', 'owned_creature_aura_max_duration_ms',
                          'owned_creature_aura_type_count',
                          'owned_creature_applied_aura_count', 'owned_creature_max_health',
                          'owned_creature_health', 'owned_creature_health_modifier',
                          'owned_creature_attack_time_ms', 'owned_creature_crit_chance',
                          'owned_creature_run_speed_rate', 'owned_creature_attack_power',
                          'owned_creature_spell_power', 'owned_creature_resistance',
                          'owned_creature_melee_hit_chance', 'owned_creature_cast_speed', 'owned_creature_threat',
                          'owned_creature_power', 'owned_creature_threat_multiplier',
                          'owned_creature_spell_crit_chance', 'owned_creature_react_state',
                          'owned_creature_school_spell_crit_chance', 'owned_creature_combat_reach',
                          'owned_creature_position_x', 'owned_creature_position_y', 'owned_creature_position_z',
                          'owned_creature_copy_x', 'owned_creature_copy_y',
                          'pet_entry', 'pet_aura_stacks', 'pet_is_banker', 'pet_display', 'pet_flags', 'pet_mirror_image', 'pet_name_is', 'pet_native_display', 'pet_scale',
                          'pet_knows_spell', 'pet_distance', 'pet_bearing', 'pet_casting', 'pet_loading',
                          'owned_creature_count', 'owned_creature_spacing', 'charm_entry', 'charm_distance',
                          'charm_aura_stacks', 'controls_self', 'charmed', 'private_instance',
                          'dynamic_object', 'dynamic_object_count', 'dynamic_object_duration_ms',
                          'dynamic_object_height', 'dynamic_object_radius', 'dynamic_object_size',
                          'gossip_options', 'gossip_option_text',
                          'owned_gameobject_count', 'gameobject_remaining_ms', 'gameobject_display', 'gameobject_scale',
                          'nearby_gameobject_display', 'nearby_gameobject_orientation', 'at_homebind', 'summon_pending',
                          'spellbook_rows', 'spellbook_offers_spell', 'spellbook_covers_spell',
                          'spellbook_learned_alerts', 'spellbook_buy_succeeded', 'spellbook_buy_failed',
                          'spellbook_buys_granted', 'spellbook_unannounced_buys',
                          'spellbook_misannounced_buys', 'spellbook_silent_buys',
                          'spellbook_multi_announced_buys',
                          'spellbook_notify_rows', 'spellbook_notified_spells',
                          'spellbook_notify_id_mismatches',
                          'spellbook_unnotified_buys',
                          'trainer_list_packets', 'trainer_window_rows', 'trainer_window_state',
                          'trainer_window_ability', 'vendor_list_packets', 'vendor_items',
                          'vendor_price', 'vendor_price_sum', 'vendor_extended_cost', 'vendor_stock',
                          'spellbook_superseded_packets',
                          'spellbook_superseded_for', 'spellbook_loud_supersedes_for', 'client_chat_lines_for',
                          'client_removals_keeping_buttons_for', 'client_placing_learns_for',
                          'client_placing_supersedes_for', 'client_spell_rank_for', 'client_spell_caster_aura_for',
                          'client_spell_row_restored', 'client_spell_field',
                          'spellbook_client_notable',
                          'spellbook_cues_in_last_buy', 'spellbook_last_buy_cued',
                          'cast_speed_multiplier', 'spell_crit_chance', 'spell_power_cost', 'skill_line_for_spell',
                          'spell_damage_done', 'melee_damage_done',
                          'who_count', 'who_class', 'friend_status', 'friend_area', 'friend_notices',
                          'loot_count', 'loot_entry', 'loot_required_level', 'loot_item_level', 'loot_received',
                          'loot_offered_item_count', 'loot_unlooted_count', 'loot_source_entry',
                          'corpse_loot_template', 'corpse_loot_min_gold', 'corpse_loot_max_gold', 'skinning_loot_chance',
                          'fishing_event_armed', 'fishing_event_misses',
                          'quest_rewarded', 'has_achievement', 'achievement_criteria_progress',
                          'loot_base_entry', 'loot_item_armor',
                          'carried_item_level', 'carried_item_required_level', 'carried_item_armor',
                          'carried_item_scaling_level', 'carried_item_stat',
                          'has_title',
                          'quest_status', 'quest_takeable', 'quest_objective_count', 'dialog_status',
                          'quest_log_slot', 'quest_log_client_slot', 'quest_log_client_count', 'quest_log_has_room',
                          'quest_poi_count', 'quest_log_sent_slot_at_extended_state',
                          'ball_offer_count', 'ball_offers_quest',
                          'ball_carried_count', 'ball_carried_quest',
                          'ball_turn_in_count', 'ball_turn_in_quest',
                          'temporary_spell_replacement', 'quest_menu_items', 'quest_menu_has',
                          'player_setting', 'server_packets', 'server_packet_u8', 'server_packet_u32', 'server_packet_float',
                          'server_packet_contains', 'server_packet_u16', 'server_packet_guid_of',
                          'server_packet_position_of',
                          'quest_log_sent_level', 'quest_log_sent_level_count', 'quest_log_sent_xp', 'quest_offer_sent_xp',
                          'sent_average_item_level', 'sent_average_item_level_count',
                          'sent_loot_preview_flag', 'sent_loot_preview_flag_count',
                          'player_class', 'cached_class', 'at_login_flag',
                          'wildcard_starter_spells_known', 'action_bar_unknown_spells',
                          'wildcard_spells_known', 'wildcard_cards_pending',
                          'wildcard_cards_collected', 'wildcard_roll_cards_set',
                          'wildcard_roll_cards_used', 'wildcard_bonus_pack_progress'} | PLAYER_STAT_METRICS:
                require(step['actor'] in player_ids, f'{where}: metric needs a player')
            snapshot_metric = 'spell_event_count' if metric in {'spell_cast_count', 'spell_proc_count'} else metric
            shape = (snapshot_metric, step.get('exclude'))
            if 'relative_to' in step:
                require(snapshots.get(step['relative_to']) == shape, f'{where}: missing or incompatible snapshot')
            if 'ratio_to' in step:
                require(step['ratio_to'] in snapshots, f'{where}: missing ratio snapshot')
            require(metric not in SPELL_EXTREMUM_METRICS or not {'relative_to', 'ratio_to'} & step.keys(),
                    f'{where}: a spell extremum is not compared to a snapshot')
            if action == 'snapshot':
                name = step['save_as']
                require(isinstance(name, str) and ACTOR_ID.fullmatch(name), f'{where}: invalid snapshot name')
                require(name not in snapshots, f'{where}: duplicate snapshot')
                snapshots[name] = shape
            else:
                assertions += 1
                require(any(key in step for key in ('equals', 'min', 'max')), f'{where}: no expected value')
                for key in ('equals', 'min', 'max'):
                    if key in step:
                        number(step[key], f'{where}.{key}')
                require(step.get('min', -math.inf) <= step.get('max', math.inf), f'{where}: reversed range')
                if 'equals' in step:
                    require(step.get('min', -math.inf) <= step['equals'] <= step.get('max', math.inf),
                            f'{where}: contradictory assertion')
    require(assertions > 0, 'Scenario must contain assertions')
    return scenario


def read_config(path):
    values = {}
    for line in Path(path).read_text(encoding='utf-8-sig').splitlines():
        match = re.match(r'^\s*([A-Za-z0-9_.]+)\s*=\s*(.*)$', line)
        if not match:
            continue
        key, value = match.groups()
        if value.startswith('"'):
            require('"' in value[1:], f'Unterminated config value: {key}')
            value = value[1:value.index('"', 1)]
        else:
            value = value.split('#', 1)[0].strip()
        values[key] = value
    return values


def env_var_name(key):
    result = []
    for index, char in enumerate(key):
        if char in ' .-':
            result.append('_')
            continue
        if index + 1 < len(key):
            following = key[index + 1]
            if ((not char.isupper() and following.isupper())
                    or ('0' <= char <= '9') != ('0' <= following <= '9')):
                result.append(char.upper() + '_')
                continue
        result.append(char.upper())
    return 'AC_' + ''.join(result)


def utc_now():
    return datetime.now(timezone.utc)


def hour_timezone(hour, now=None):
    utc = (now or utc_now()).astimezone(timezone.utc)
    ahead = (hour - utc.hour) * MINUTES_PER_HOUR - utc.minute
    offset = (ahead + MINUTES_PER_DAY // 2) % MINUTES_PER_DAY - MINUTES_PER_DAY // 2
    hours, minutes = divmod(abs(offset), MINUTES_PER_HOUR)
    return f"UTC{'-' if offset > 0 else '+'}{hours:02d}:{minutes:02d}"


def scenario_timezone(scenario, now=None):
    return {'TZ': hour_timezone(scenario['hour'], now)} if 'hour' in scenario else {}


def server_environment(overrides, environment=None):
    blocked = {env_var_name(key) for key in overrides}
    source = os.environ if environment is None else environment
    return {name: value for name, value in source.items() if name not in blocked}


def source_setting(config, key, default=None, environment=None):
    source = os.environ if environment is None else environment
    value = source.get(env_var_name(key), config.get(key, default))
    require(value is not None, f'Missing source setting: {key}')
    return value


@dataclass(frozen=True)
class Connection:
    host: str
    port: int
    user: str
    password: str = field(repr=False)
    database: str

    @classmethod
    def parse(cls, value):
        parts = value.split(';')
        require(len(parts) == 5, 'Expected five database connection fields')
        host, port, user, password, database = parts
        require(host in LOCAL_HOSTS, 'Only local database sources are supported')
        require(IDENTIFIER.fullmatch(database), 'Invalid source database name')
        require(port.isdecimal() and 0 < int(port) <= 65535, 'Invalid database port')
        return cls(host, int(port), user, password, database)

    def with_database(self, name):
        return ';'.join((self.host, str(self.port), self.user, self.password, name))


def cnf_quote(value):
    return '"' + value.replace('\\', '\\\\').replace('"', '\\"').replace('\n', '\\n').replace('\r', '\\r') + '"'


def database_credentials(connections, path):
    parser = configparser.ConfigParser(interpolation=None)
    try:
        parser.read_string(path.read_text(encoding='utf-8-sig'))
    except configparser.Error:
        raise ValueError('Invalid database client config') from None
    require('client' in parser, 'Database client config needs a [client] section')
    settings = parser['client']

    def value(key):
        require(key in settings, f'Database client config needs {key}')
        text = settings[key].strip()
        if text.startswith(('"', "'")):
            require(len(text) >= 2 and text[-1] == text[0], f'Invalid client config quoting for {key}')
            text = text[1:-1]
        escapes = {'b': '\b', 't': '\t', 'n': '\n', 'r': '\r', 's': ' ', '\\': '\\', '"': '"', "'": "'"}
        return re.sub(r'\\(.)', lambda match: escapes.get(match[1], match[0]), text)

    host, port, user, password = (value(key) for key in ('host', 'port', 'user', 'password'))
    require(host in LOCAL_HOSTS and port.isdecimal(), 'Client config must select a local MySQL endpoint')
    require(user and not any(char in user + password for char in ';\r\n"'),
            'Client credentials cannot be represented in a worldserver connection string')
    result = {}
    for role, source in connections.items():
        require(host == source.host and int(port) == source.port,
                'Client config endpoint must match every source database connection')
        result[role] = Connection(source.host, source.port, user, password, source.database)
    return result


DEFAULT_COPY_WORKERS = min(8, os.cpu_count() or 1)
MAX_COPY_WORKERS = 32
COPY_TIMEOUT = 1800
DROP_TIMEOUT = 600
ERROR_LIMIT = 500
COPY_SESSION = ("SET SESSION sql_mode = 'NO_AUTO_VALUE_ON_ZERO', foreign_key_checks = 0, "
                "transaction_isolation = 'READ-COMMITTED';")
COPY_OBSTACLES = ('views', 'triggers', 'routines', 'events', 'statement-based binary logging')
BATCH_ESCAPES = {'n': '\n', 't': '\t', '0': '\0', '\\': '\\'}


def copy_worker_count(value):
    number = int(value)
    if not 1 <= number <= MAX_COPY_WORKERS:
        raise argparse.ArgumentTypeError(f'must be an integer from 1 to {MAX_COPY_WORKERS}')
    return number


def batch_unescape(text):
    return re.sub(r'\\(.)', lambda match: BATCH_ESCAPES.get(match[1], match[0]), text)


def quote_name(name):
    return '`' + name.replace('`', '``') + '`'


class Databases:
    def __init__(self, mysql, dump, directory, connections, run_id, copy_workers=1):
        require(re.fullmatch(r'[0-9a-f]{12}', run_id), 'Invalid run id')
        require(type(copy_workers) is int and 1 <= copy_workers <= MAX_COPY_WORKERS,
                f'Database copy workers must be from 1 to {MAX_COPY_WORKERS}')
        self.mysql = str(mysql)
        self.dump = str(dump)
        self.directory = directory
        self.connections = connections
        self.copy_workers = copy_workers
        self.names = {role: f'coa_test_{run_id}_{role}' for role in connections}
        self.created = []
        self.option_files = {}
        self.inventories = {}
        try:
            for role, connection in connections.items():
                require(self.names[role] != connection.database, 'Source and test database must differ')
                path = directory / f'{role}-client.cnf'
                self.option_files[role] = path
                content = '[client]\n' + '\n'.join(f'{key}={cnf_quote(str(value))}' for key, value in {
                    'host': connection.host, 'port': connection.port, 'user': connection.user,
                    'password': connection.password, 'protocol': 'TCP', 'default-character-set': 'utf8mb4',
                }.items()) + '\n'
                path.write_text(content, encoding='utf-8')
                path.chmod(0o600)
        except BaseException:
            self.remove_credentials()
            raise

    def redact(self, detail):
        for connection in self.connections.values():
            if connection.password:
                detail = detail.replace(connection.password, '[redacted]')
        return detail.strip()[-4000:]

    def sql(self, role, statement, timeout=60):
        result = subprocess.run([self.mysql, f'--defaults-extra-file={self.option_files[role]}',
                                 '--batch', '--skip-column-names'], input=statement, text=True,
                                encoding='utf-8', capture_output=True, timeout=timeout, creationflags=CREATE_FLAGS)
        if result.returncode:
            detail = self.redact(result.stderr)
            raise ValueError(f'MySQL operation failed for {role}: {detail or result.returncode}')
        return result.stdout.strip()

    def drop(self, role, name):
        self.sql(role, f'DROP DATABASE `{name}`;', timeout=DROP_TIMEOUT)

    def inventory(self, role):
        if role in self.inventories:
            return self.inventories[role]
        source = self.connections[role].database
        counts = self.sql(role, 'SELECT ' + ', '.join(
            f"(SELECT COUNT(*) FROM information_schema.{view} WHERE {column}='{source}')"
            for view, column in (('VIEWS', 'TABLE_SCHEMA'), ('TRIGGERS', 'TRIGGER_SCHEMA'),
                                 ('ROUTINES', 'ROUTINE_SCHEMA'), ('EVENTS', 'EVENT_SCHEMA')))
            + ", @@log_bin AND @@binlog_format = 'STATEMENT';").split('\t')
        require(len(counts) == len(COPY_OBSTACLES) and all(count.isdecimal() for count in counts),
                f'Unreadable copy prerequisites for {role}')
        inventory = {'obstacles': [name for name, count in zip(COPY_OBSTACLES, counts) if int(count)], 'tables': {}}
        if not inventory['obstacles']:
            rows = self.sql(role, 'SELECT TABLE_NAME, TABLE_TYPE, COALESCE(DATA_LENGTH, 0) + COALESCE(INDEX_LENGTH, 0) '
                            f"FROM information_schema.TABLES WHERE TABLE_SCHEMA='{source}';").splitlines()
            for row in rows:
                table, kind, size = row.split('\t')
                if kind == 'BASE TABLE':
                    inventory['tables'][table] = int(size)
        self.inventories[role] = inventory
        return inventory

    def columns(self, role):
        source = self.connections[role].database
        result = {}
        for row in self.sql(role, 'SELECT TABLE_NAME, COLUMN_NAME FROM information_schema.COLUMNS '
                            f"WHERE TABLE_SCHEMA='{source}' AND GENERATION_EXPRESSION = '' "
                            'ORDER BY TABLE_NAME, ORDINAL_POSITION;').splitlines():
            table, column = row.split('\t')
            result.setdefault(table, []).append(quote_name(column))
        return result

    def definitions(self, role, tables):
        source = quote_name(self.connections[role].database)
        statement = '\n'.join(f'SHOW CREATE TABLE {source}.{quote_name(table)};' for table in tables)
        for _ in range(3):
            rows = dict(row.split('\t', 1) for row in self.sql(role, statement, timeout=300).splitlines())
            if rows.keys() == set(tables):
                return {table: batch_unescape(definition) for table, definition in rows.items()}
        raise ValueError(f'Incomplete table definitions for {role}')

    def copy(self, role, schema_only=False, tables=(), where=None):
        inventory = self.inventory(role)
        source = self.connections[role].database
        if inventory['obstacles']:
            print(f"Copying {role} with mysqldump: {source} has {', '.join(inventory['obstacles'])}.", flush=True)
            self.dump_copy(role, schema_only, tables, where)
            return
        missing = [table for table in tables if table not in inventory['tables']]
        require(not missing, f"Missing source table for {role}: {', '.join(missing)}")
        selected = sorted(tables or inventory['tables'], key=lambda table: (-inventory['tables'][table], table))
        definitions = self.definitions(role, selected) if schema_only or not tables else {}
        columns = {} if schema_only else self.columns(role)
        target = quote_name(self.names[role])
        scripts = []
        for table in selected:
            parts = [COPY_SESSION]
            if definitions:
                parts += [f'USE {target};', definitions[table] + ';']
            if not schema_only:
                names = ', '.join(columns[table])
                condition = f' WHERE {where}' if where else ''
                parts += [f'USE {quote_name(source)};', f'INSERT INTO {target}.{quote_name(table)} ({names}) '
                                                        f'SELECT {names} FROM {quote_name(table)}{condition};']
            scripts.append('\n'.join(parts))
        self.run_copies(role, scripts)

    def run_copies(self, role, scripts):
        try:
            run_parallel(lambda script: self.sql(role, script, timeout=COPY_TIMEOUT), scripts, self.copy_workers)
        except Exception as error:
            raise ValueError(f'Database copy failed for {role}: {error}') from error

    def dump_copy(self, role, schema_only, tables, where):
        connection = self.connections[role]
        arguments = [self.dump, f'--defaults-extra-file={self.option_files[role]}',
                     '--single-transaction', '--skip-lock-tables', '--no-tablespaces', '--skip-add-locks',
                     '--set-gtid-purged=OFF', '--column-statistics=0', '--skip-triggers']
        if schema_only:
            arguments.append('--no-data')
        elif tables:
            arguments.append('--no-create-info')
        if where:
            arguments.append(f'--where={where}')
        arguments.extend([connection.database, *tables])
        with tempfile.TemporaryFile() as errors:
            source = subprocess.Popen(arguments, stdout=subprocess.PIPE, stderr=errors, creationflags=CREATE_FLAGS)
            target = None
            try:
                target = subprocess.Popen([self.mysql, f'--defaults-extra-file={self.option_files[role]}',
                                           self.names[role]], stdin=source.stdout, stdout=subprocess.DEVNULL,
                                          stderr=errors, creationflags=CREATE_FLAGS)
                source.stdout.close()
                target.wait(timeout=1800)
                source.wait(timeout=60)
                if source.returncode or target.returncode:
                    errors.seek(0)
                    detail = self.redact(errors.read().decode('utf-8', errors='replace'))
                    raise ValueError(f'Database copy failed for {role}: {detail}')
            finally:
                for process in (target, source):
                    if process is not None and process.poll() is None:
                        process.kill()
                        process.wait()

    def prepare(self, roles=('auth', 'characters', 'world')):
        for role in roles:
            name = self.names[role]
            self.sql(role, f'CREATE DATABASE `{name}` CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;')
            self.created.append(role)
            print(f'Preparing isolated {role} database...', flush=True)
            self.copy(role, schema_only=(role != 'world'))
            if role != 'world':
                tables = ['updates', 'updates_include']
                if role == 'auth':
                    tables += ['rbac_permissions', 'rbac_linked_permissions', 'rbac_default_permissions', 'realmlist']
                else:
                    tables += ['active_arena_season']
                self.copy(role, tables=tables)
                if role == 'characters':
                    self.copy(role, tables=SEEDED_BUILD_TABLES, where=SEEDED_BUILDS)

    def cleanup(self):
        failures = []
        for role in reversed(self.created):
            try:
                self.drop(role, self.names[role])
            except (ValueError, subprocess.SubprocessError) as error:
                failures.append(cleanup_failure(self.names[role], error))
        return failures

    def remove_credentials(self):
        for path in self.option_files.values():
            path.unlink(missing_ok=True)


def unused_port():
    with socket.socket() as listener:
        listener.bind(('127.0.0.1', 0))
        return listener.getsockname()[1]


SEEDED_BUILD_TABLES = ('coa_build_creator', 'coa_build_creator_spell', 'coa_build_creator_enchant',
                       'coa_build_creator_item_type')
SEEDED_BUILDS = 'entry IN (SELECT entry FROM coa_build_creator WHERE owner_account = 0)'
DATABASE_SETTINGS = {'auth': 'LoginDatabaseInfo', 'characters': 'CharacterDatabaseInfo', 'world': 'WorldDatabaseInfo'}
RUN_SETTINGS = ('DataDir', 'SourceDirectory', 'LogsDir', 'TempDir', 'WorldServerPort', 'CoAGameplayTest.RunId',
                'CoAGameplayTest.WorldDatabaseId')
SERVER_SETTINGS = {
    'BindIP': '127.0.0.1', 'Console.Enable': 1, 'Ra.Enable': 0, 'SOAP.Enabled': 0, 'MapUpdate.Threads': 0,
    'Warden.Enabled': 0, 'Network.UseSocketActivation': 0,
    'LoginDatabase.WorkerThreads': 1, 'CharacterDatabase.WorkerThreads': 1,
    'LoginDatabase.TransactionIsolation': '', 'CharacterDatabase.TransactionIsolation': '',
    'WorldDatabase.TransactionIsolation': '',
    'Updates.EnableDatabases': 7, 'CoAGameplayTest.Enable': 1,
}
HARNESS_FILES = {'start': 'StartFile', 'scenario': 'ScenarioFile', 'ready': 'ReadyFile', 'result': 'ResultFile',
                 'cases': 'CaseDirectory'}
CLOCK_SETTINGS = {'Clock': 'real', 'Lanes': 1, 'StepMs': 3, 'ActiveWaitCapMs': 25, 'PollCapMs': 10, 'StartHour': 10}


def reserved_settings():
    return {*DATABASE_SETTINGS.values(), *RUN_SETTINGS, *SERVER_SETTINGS,
            *(f'CoAGameplayTest.{name}' for name in (*HARNESS_FILES.values(), *CLOCK_SETTINGS))}


def source_connections(config, client_config=None):
    connections = {role: Connection.parse(source_setting(config, key)) for role, key in DATABASE_SETTINGS.items()}
    if client_config:
        connections = database_credentials(connections, client_config)
    return connections


def data_directory(config, binary):
    data_dir = Path(source_setting(config, 'DataDir', '.'))
    if not data_dir.is_absolute():
        data_dir = binary.parent / data_dir
    return data_dir.resolve()


def harness_overrides(connections, names, data_dir, logs, private, run_id, world_id, files, clock=None):
    unknown = files.keys() - HARNESS_FILES.keys()
    require(not unknown, f'Unknown harness files: {sorted(unknown)}')
    clock = clock or {}
    unknown = clock.keys() - CLOCK_SETTINGS.keys()
    require(not unknown, f'Unknown clock settings: {sorted(unknown)}')
    overrides = {key: connections[role].with_database(names[role]) for role, key in DATABASE_SETTINGS.items()}
    overrides.update(zip(RUN_SETTINGS, (data_dir.as_posix(), ROOT.as_posix(), logs.as_posix(), private.as_posix(),
                                        unused_port(), run_id, world_id)))
    overrides.update(SERVER_SETTINGS)
    overrides.update({f'CoAGameplayTest.{name}': Path(files[key]).as_posix() if files.get(key) else ''
                      for key, name in HARNESS_FILES.items()})
    overrides.update({f'CoAGameplayTest.{name}': value for name, value in (CLOCK_SETTINGS | clock).items()})
    return overrides


def world_cache_info(cache):
    return cache.info if cache else {'mode': 'fresh', 'retained': False}


def prepare_databases(database, cache, refresh=False):
    if cache:
        cache.prepare(refresh=refresh)
    database.prepare(roles=('auth', 'characters') if cache else ('auth', 'characters', 'world'))


def failure_text(error):
    if isinstance(error, subprocess.TimeoutExpired):
        return f'timed out after {error.timeout:g} s'
    return str(error).strip()[-ERROR_LIMIT:]


def cleanup_failure(schema, error):
    return {'schema': schema, 'error': error if isinstance(error, str) else failure_text(error)}


def release_databases(database, cache, server_still_running, summary):
    failures = ([cleanup_failure(name, 'worldserver still running') for name in database.names.values()]
                if server_still_running else database.cleanup())
    if cache:
        try:
            cache.finish(server_still_running=server_still_running)
        except (ValueError, OSError, subprocess.SubprocessError, KeyError) as error:
            summary['cache_cleanup_error'] = failure_text(error)
            failures.append(cleanup_failure(database.names['world'], error))
    if failures:
        summary.update(status='failed', cleanup_failed=failures)
    return failures


def write_config(source, destination, overrides):
    lines = []
    for line in source.read_text(encoding='utf-8-sig').splitlines():
        match = re.match(r'^\s*([A-Za-z0-9_.]+)\s*=', line)
        if not match or match.group(1) not in overrides:
            lines.append(line)
    for key, value in overrides.items():
        require('"' not in str(value) and '\n' not in str(value) and '\r' not in str(value),
                f'Unsupported config characters in {key}')
        lines.append(f'{key} = "{value}"')
    destination.write_text('\n'.join(lines) + '\n', encoding='utf-8')
    destination.chmod(0o600)


def check_no_reserved_overrides(path, reserved):
    settings = read_config(path)
    require(not settings.keys() & reserved
            and not any(key.startswith('CoAGameplayTest.') for key in settings),
            f'Module config overrides harness controls: {path.name}')


CLASS_TUNING_CONFIG_NAME = 'coa_class_tuning.conf'
CLASS_TUNING_DBC_BASELINE = b'[worldserver]\nClassTuning.Config.Enable = 1\n'


def stage_modules(source, destination, reserved):
    if destination.exists():
        for path in sorted(destination.glob('*.conf')):
            check_no_reserved_overrides(path, reserved)
            require((source / path.name).is_file(),
                    f'Unexpected server module config: {path.name}; use an empty module config directory')
    staged = []
    try:
        for path in sorted(source.glob('*.conf')):
            check_no_reserved_overrides(path, reserved)
            target = destination / path.name
            target.parent.mkdir(parents=True, exist_ok=True)
            content = CLASS_TUNING_DBC_BASELINE if path.name == CLASS_TUNING_CONFIG_NAME else path.read_bytes()
            with target.open('xb') as staged_file:
                staged.append(target)
                staged_file.write(content)
            target.chmod(0o600)
        return staged
    except BaseException:
        for path in staged:
            path.unlink(missing_ok=True)
        raise


class ServerStillRunning(RuntimeError):
    def __init__(self, pid):
        super().__init__(f'Test process {pid} could not be stopped; databases were retained')
        self.pid = pid


def check_report(report, run_id, scenario, returncode):
    require(int(report.get('schema', 0)) == 1, 'Unsupported result schema')
    require(report.get('run_id') == run_id, 'Result belongs to a different run')
    require(report.get('scenario') == scenario['name'], 'Result belongs to a different scenario')
    require(report.get('execution') == 'socketless-session-handlers', 'Unexpected execution mode')
    require(report.get('status') == 'passed', report.get('message', 'Scenario failed'))
    require(returncode == 0, f'Worldserver exited with code {returncode}')
    expected = sum(step['action'] == 'assert' for step in scenario['steps'])
    require(int(report.get('assertions', 0)) == expected, 'Not all assertions ran')
    require(int(report.get('completed_steps', 0)) == len(scenario['steps']), 'Scenario did not complete')
    records = report.get('steps', [])
    require(isinstance(records, list) and len(records) == len(scenario['steps']), 'Missing step evidence')
    for index, (record, step) in enumerate(zip(records, scenario['steps'])):
        require(int(record.get('index', -1)) == index and record.get('action') == step['action'],
                'Step evidence does not match the scenario')
        if step['action'] == 'assert':
            require(record.get('status') == 'passed', 'A recorded assertion failed')
            actual = float(record['actual'])
            require(math.isfinite(actual), 'Non-finite assertion result')
            require('equals' not in step or actual == step['equals'], 'Equality assertion failed')
            require('min' not in step or actual >= step['min'], 'Minimum assertion failed')
            require('max' not in step or actual <= step['max'], 'Maximum assertion failed')
        else:
            require(record.get('status') == 'completed', 'An action did not complete')


def read_ready(path, run_id):
    ready = read_published_json(path)
    require(ready.get('run_id') == run_id and ready.get('status') == 'ready', 'Invalid readiness record')
    return ready


def server_command(binary, config):
    return [str(binary), '-c', str(config)]


def start_server(command, directory, log, environment=None):
    return subprocess.Popen(command, cwd=directory, stdin=subprocess.PIPE, stdout=log, stderr=log,
                            env=environment, creationflags=CREATE_FLAGS)


def stop_process(process):
    if process.poll() is None:
        try:
            process.stdin.write(b'server shutdown 0\n')
            process.stdin.flush()
            process.wait(timeout=15)
        except (OSError, subprocess.TimeoutExpired):
            try:
                process.kill()
                process.wait(timeout=15)
            except (OSError, subprocess.TimeoutExpired) as error:
                if process.poll() is None:
                    raise ServerStillRunning(process.pid) from error
    process.stdin.close()


def run_process(command, directory, ready_path, result_path, run_id, startup_timeout, timeout,
                on_ready=None, environment=None, should_stop=None):
    with (directory / 'worldserver.log').open('wb') as log:
        if should_stop and should_stop():
            raise KeyboardInterrupt
        process = start_server(command, directory, log, environment)
        start = time.monotonic()
        ready_at = None
        try:
            while process.poll() is None:
                if should_stop and should_stop():
                    raise KeyboardInterrupt
                now = time.monotonic()
                if ready_at is None and ready_path.exists():
                    ready = read_ready(ready_path, run_id)
                    if on_ready:
                        on_ready(ready)
                    ready_at = time.monotonic()
                    print('Worldserver harness is ready; executing scenario...', flush=True)
                if ready_at is None:
                    require(now - start < startup_timeout, 'Worldserver/harness readiness timed out')
                else:
                    require(now - ready_at < timeout, 'Gameplay scenario/shutdown timed out')
                time.sleep(0.1)
            require(result_path.exists(), f'Worldserver exited with code {process.returncode} without a result; '
                    'check the build and server log')
            report = read_published_json(result_path)
            if report.get('status') == 'passed':
                require(on_ready is None or ready_at is not None, 'Startup barrier was not observed')
                require(ready_path.exists(), 'Successful result is missing harness readiness')
                read_ready(ready_path, run_id)
            return report, process.returncode
        finally:
            stop_process(process)


def sha256(path):
    with path.open('rb') as source:
        return hashlib.file_digest(source, 'sha256').hexdigest()


def execute(args, scenario):
    started = time.monotonic()
    binary = args.worldserver.resolve(strict=True)
    source_config = args.config.resolve(strict=True)
    mysql = args.mysql.resolve(strict=True)
    dump = args.mysqldump.resolve(strict=True)
    config = read_config(source_config)
    connections = source_connections(config, args.database_client_config)
    run_id = secrets.token_hex(6)
    output = (args.output or ROOT / '.cache' / 'coa-gameplay-tests' / run_id).resolve()
    output.mkdir(parents=True, exist_ok=False)
    args.result_directory = output
    result_path = output / 'result.json'
    ready_path = output / 'ready.json'
    scenario_path = output / 'scenario.json'
    scenario_path.write_text(json.dumps(scenario, indent=2) + '\n', encoding='utf-8')
    print(f'Run {run_id}: {output}', flush=True)
    credentials_dir = Path(tempfile.mkdtemp(prefix='coa-gameplay-test-'))
    generated_config = credentials_dir / 'worldserver.conf'
    module_configs = []
    cache = None
    retain_databases = False
    summary = {'schema': 1, 'run_id': run_id, 'scenario': scenario['name'], 'status': 'failed',
               'binary_sha256': sha256(binary), 'scenario_sha256': sha256(scenario_path),
               'binary': str(binary)}
    database = Databases(mysql, dump, credentials_dir, connections, run_id, args.copy_workers)
    summary['databases'] = database.names
    try:
        module_source = args.modules_config_dir or source_config.parent / 'modules'
        if not args.fresh_databases:
            cache = WorldCache(database, args.world_cache_dir.resolve(),
                               input_fingerprint(ROOT, source_config, module_source), result_directory=output)
        summary['world_cache'] = world_cache_info(cache)
        prepare_databases(database, cache, args.refresh_world)
        summary['database_prepare_seconds'] = round(time.monotonic() - started, 3)
        start_path = output / 'start.json' if cache else None
        overrides = harness_overrides(connections, database.names, data_directory(config, binary), output,
                                      credentials_dir, run_id, cache.metadata['world_id'] if cache else run_id,
                                      {'start': start_path, 'scenario': scenario_path, 'ready': ready_path,
                                       'result': result_path})
        staged_configs = getattr(args, 'staged_module_configs', None)
        if staged_configs is None:
            module_target = args.server_modules_dir or output / 'configs' / 'modules'
            module_configs = stage_modules(module_source, module_target, set(overrides))
            staged_configs = module_configs
        summary['module_config_sha256'] = {path.name: sha256(path) for path in staged_configs}
        write_config(source_config, generated_config, overrides)
        server_started = time.monotonic()
        on_ready = (lambda record: cache.ready(record, start_path, run_id)) if cache else None
        zone = scenario_timezone(scenario)
        if zone:
            summary['timezone'] = zone['TZ']
        report, returncode = run_process(server_command(binary, generated_config), output, ready_path,
                                         result_path, run_id, args.startup_timeout,
                                         scenario.get('timeout_ms', 90000) / 1000 + 30,
                                         on_ready=on_ready, environment=server_environment(overrides) | zone,
                                         should_stop=getattr(args, 'should_stop', None))
        summary['server_seconds'] = round(time.monotonic() - server_started, 3)
        if report.get('realm_local_start'):
            summary['realm_local_start'] = report['realm_local_start']
        check_report(report, run_id, scenario, returncode)
        summary.update(status='passed', assertions=int(report['assertions']))
    except ServerStillRunning as error:
        retain_databases = True
        summary.update(message=str(error), process_id=error.pid)
    except (ValueError, OSError, subprocess.SubprocessError, KeyError) as error:
        summary['message'] = str(error)
    finally:
        release_databases(database, cache, retain_databases, summary)
        generated_config.unlink(missing_ok=True)
        for path in module_configs:
            path.unlink(missing_ok=True)
        database.remove_credentials()
        shutil.rmtree(credentials_dir, ignore_errors=True)
        summary['total_seconds'] = round(time.monotonic() - started, 3)
        (output / 'summary.json').write_text(json.dumps(summary, indent=2) + '\n', encoding='utf-8')
    stage = 'COMPLETE' if summary['status'] == 'passed' else 'FAILED'
    print(f"NATIVE STAGE {stage}: {scenario['name']}\nResults: {output}")
    if 'message' in summary:
        print(summary['message'])
    return 0 if summary['status'] == 'passed' else 1


def _raise_keyboard_interrupt(signum, frame):
    raise KeyboardInterrupt


def add_run_arguments(run):
    run.add_argument('--worldserver', type=Path, required=True)
    run.add_argument('--config', type=Path, required=True, help='Source worldserver config; never changed')
    run.add_argument('--mysql', type=Path, required=True)
    run.add_argument('--mysqldump', type=Path, required=True)
    run.add_argument('--database-client-config', type=Path,
                     help='Optional MySQL [client] file with credentials allowed to create/drop test schemas')
    run.add_argument('--modules-config-dir', type=Path, help='Defaults to the source config directory/modules')
    run.add_argument('--server-modules-dir', type=Path,
                     help='Directory the worldserver reads module configs from; required outside Windows')
    run.add_argument('--output', type=Path, help='New directory for logs and results')
    run.add_argument('--native-only', action='store_true',
                     help='Exploratory execution only; explicitly skip combined verification')
    run.add_argument('--startup-timeout', type=float, default=600)
    mode = run.add_mutually_exclusive_group()
    mode.add_argument('--fresh-databases', action='store_true', help='Use disposable copies without the world cache')
    mode.add_argument('--refresh-world', action='store_true', help='Replace the owned world cache before this run')
    run.add_argument('--world-cache-dir', type=Path, default=ROOT / '.cache/coa-gameplay-tests/world-cache',
                     help='Local cache metadata/lease directory; database ownership is verified separately')
    run.add_argument('--copy-workers', type=copy_worker_count, default=DEFAULT_COPY_WORKERS,
                     help='MySQL connections that copy test schemas in parallel and, capped at 8, checksum the world '
                          f'(1-{MAX_COPY_WORKERS}, default {DEFAULT_COPY_WORKERS}: min(8, CPU count))')


def main(argv=None):
    parser = argparse.ArgumentParser(description=CLI_DESCRIPTION)
    subparsers = parser.add_subparsers(dest='command', required=True)
    check = subparsers.add_parser('validate', help='Validate a scenario without starting a server')
    check.add_argument('scenario', type=Path)
    run = subparsers.add_parser('run', help='Prepare isolated test DBs, run a scenario, and clean up')
    run.add_argument('scenario', type=Path)
    add_run_arguments(run)
    args = parser.parse_args(argv)
    previous_sigterm_handler = None
    sigterm_installed = False
    try:
        scenario = validate(read_json(args.scenario))
        if args.command == 'validate':
            print(f"Valid scenario: {scenario['name']} ({len(scenario['steps'])} steps)")
            return 0
        require(math.isfinite(args.startup_timeout) and args.startup_timeout > 0, 'Invalid startup timeout')
        require(args.server_modules_dir or os.name == 'nt',
                '--server-modules-dir is required outside Windows (the worldserver reads CONF_DIR/modules)')
        if hasattr(signal, 'SIGTERM'):
            previous_sigterm_handler = signal.signal(signal.SIGTERM, _raise_keyboard_interrupt)
            sigterm_installed = True
        from workflow import run_registered
        return run_registered(args, scenario, execute)
    except (ValueError, OSError, KeyError, TypeError) as error:
        print(f'ERROR: {error}', file=sys.stderr)
        return 1
    finally:
        if sigterm_installed:
            signal.signal(signal.SIGTERM, previous_sigterm_handler)


if __name__ == '__main__':
    sys.exit(main())
