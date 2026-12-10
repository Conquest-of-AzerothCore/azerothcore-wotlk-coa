from dataclasses import dataclass, field, replace
import math
from pathlib import Path
import re
from statistics import fmean, pstdev
from typing import Mapping, Sequence

from block_value import block_value_steps
from bonus_data import POWER_TERM
from classes import PASSIVE_ATTRIBUTE, ClassSpell, DataSet, dataset
from profile import (BONUS_HEALING_TOKEN, CASTER, DBC_DIR, EQUIP_FIELDS, MAX_MANA_TOKEN, WEAPON_REQUIREMENT_FIELDS,
                     armed, base_steps, bonus_healing_label, bonus_healing_steps, character_of, healing_power_steps,
                     known_aura_label, max_mana_steps, measurement, player_fixture, server_requirement, skill_target,
                     token_reads)
from tooltip import (BONUS_HEALING, FIRST_EFFECT_DIGIT, MIXED_PERIOD, OVER_TICKS, PERMANENT_DURATION_MS, TICKING_AURAS,
                     CasterStats, Displayed, ForcedPoints, Records, Tooltip, Unreadable, mixed_period_reason,
                     period_reading, read_tooltip)

CHECKS = ('effect_value', 'aura_amount', 'aura_duration_ms', 'max_stacks', 'spell_duration', 'power_cost',
          'cooldown_ms', 'known_aura', 'effect_radius', 'aura_amplitude_ms')
TARGET = 'dummy'
DUMMY_ENTRY = 36
DUMMY_HEALTH = 50000000
DUMMY_DISTANCE = 3
EFFECTS = range(3)
HOSTILE_TARGETS = frozenset({2, 6, 15, 16, 24})
SELF_TARGETS = frozenset({0, 1})
FRIEND_TARGETS = frozenset({21})
RAID_TARGETS = frozenset({57})
RESURRECT_EFFECTS = frozenset({18, 113})
ALLY = 'ally'
ALLY_CASTS_KEY = 'value_ally_casts'
VALUE_REAGENTS_KEY = 'value_reagents'
VALUE_READ_EFFECTS_KEY = 'value_read_effects'
HONOUR_MIN_RANGE_KEY = 'honour_min_range'
SKIP_RANKS_ABOVE_LEVEL_KEY = 'skip_ranks_above_level'
AURA_AMOUNT_REQUIRES_AURA_EFFECT_KEY = 'aura_amount_requires_aura_effect'
MISSILE_WAIT_AT_MELEE_DISTANCE_KEY = 'missile_wait_at_melee_distance'
SPELL_ATTR0_COOLDOWN_ON_EVENT = 0x02000000
COOLDOWN_ON_EVENT_RULE = ('; read after cancelling the rank\'s own aura: SPELL_ATTR0_COOLDOWN_ON_EVENT holds the '
                          'cooldown until the aura is removed (Aura::_UnapplyForTarget, Player::SendCooldownEvent)')
MISSILE_WAIT_AT_DUMMY_KEY = 'missile_wait_at_dummy'
BASE_MANA_POWER_COST_KEY = 'base_mana_power_cost'
BASE_HEALTH_KEY = 'base_health'
BASE_ENERGY_KEY = 'base_energy'
PERCENT_POWER_COST_CONTRACT = (
    ' Percentage power_cost multiplies ManaCostPercentage by server create mana/health from the class file '
    '(the same server table SpellInfo::CalcPowerCost reads), proving the percentage is applied in '
    'CalcPowerCost rather than that the base mana/health table value is right or that power was spent in a cast.')
PERCENT_ENERGY_COST_CONTRACT = (
    ' Percentage power_cost multiplies ManaCostPercentage by server create energy from the class file '
    '(the same value SpellInfo::CalcPowerCost reads via GetCreatePowers(POWER_ENERGY)), proving the percentage is '
    'applied in CalcPowerCost rather than that the base energy value is right or that energy was spent in a cast.')
ALLY_SETUP_SETTLE_MS = 2000
CHARGE_OFFSET_YD = 10
NOMINAL_MELEE_RANGE_YD = 5.0
SPELL_RANGE_RANGED = 2
GAP_CLOSER_MARGIN_YD = 2.0
GAP_CLOSER_DISTANCE = 'gap_closer_distance'
POWER_DISPLAY_DIVISOR = {0: 1, 1: 10, 2: 1, 3: 1, 4: 1000, 5: 1, 6: 10}
MANA = 0
ENERGY = 3
HEALTH_POWER = 4294967294
CAST_MARGIN_MS = 500
GCD_WAIT_MS = 1600
CAST_WAIT_LABEL = 'cast time'
MISSILE_WAIT_LABEL = 'missile travel'
MISSILE_MIN_DISTANCE_YD = 5.0
VALUE_SETTLE_KEY = 'settle_ms'
VALUE_CAST_TIME_KEY = 'cast_time_ms'
AREA_AURA_SETTLE_LABEL = 'area aura settle'
MAX_VALUE_SETTLE_MS = 5000
MAX_VALUE_CAST_TIME_MS = 30000
UNREADABLE = 'unreadable: '
UNMEASURABLE = 'unmeasurable: '
REMOVED_RADIUS = 'radius of an effect a class contract removes (removed_own_effects)'
REMOVED_VALUE = 'value of an effect a class contract removes (removed_own_effects)'
CALC_AMOUNT_HOOKS_METRIC = 'spell_calc_amount_hooks'
CALC_AMOUNT_HOOKS_SUFFIX = ' calc_amount_hooks'
GENERIC = 'generic: '
EXT_NOTE = re.compile(r'@ext:.*:ext@', re.DOTALL)
OWN_DURATION = re.compile(r'\$(\d*)[dD]')
EFFECT_KINDS = ('flat', 'percent', 'duration_ms')
EFFECT_TOKEN = re.compile(r'\$(?:/\d+;)?(?P<spell>\d*)[sSmM](?P<digit>[1-3])')
RADIUS_TOKEN = re.compile(r'\$(?:/\d+;)?(?P<spell>\d*)[aA](?P<digit>[1-3]?)')
STACKS_TOKEN = re.compile(r'\$(?P<spell>\d*)[uU]')
LEVEL_PLACEHOLDER_STAT = 1.0
Z_99 = 2.576
MEAN_HALF_WIDTH = 0.01
MAX_SCENARIO_STEPS = 10000
DEFAULT_TIMEOUT_MS = 90000
READ_STEP_MS = 25
READ_BUDGET_MS = DEFAULT_TIMEOUT_MS // 2
FIXED_DIE_SIDES = (0, 1)
SAMPLE_SUFFIX = ' sample '
AURA_STATE_HEALTHLESS_20_PERCENT = 2
AURA_STATE_FROZEN = 4
AURA_STATE_HEALTHLESS_35_PERCENT = 13
TARGET_HEALTH_FIXTURES = {AURA_STATE_HEALTHLESS_20_PERCENT: 15, AURA_STATE_HEALTHLESS_35_PERCENT: 30}
FROST_NOVA = 122
TARGET_STATE_AURAS = {AURA_STATE_FROZEN: FROST_NOVA}
TARGET_HEALTH_WAIT_MS = 1000
FORCED_CRIT_RATING = 100000
RANGED_FORCE_CRIT = 'ranged'
FORCE_CRIT_RATINGS = {'melee': 'melee_crit_rating', 'spell': 'spell_crit_rating',
                      RANGED_FORCE_CRIT: 'ranged_crit_rating'}


class Unmodelled(Exception):
    def __init__(self, reason: str):
        super().__init__(reason)
        self.reason = reason


@dataclass(frozen=True)
class Expectation:
    label: str
    check: str
    spell_id: int
    rank_id: int
    effect_index: int | None
    displayed: str
    rule: str
    model: dict | None = field(default=None, hash=False)


@dataclass(frozen=True)
class RankFacts:
    passive: bool
    effects: tuple[int, ...]
    aura_names: tuple[int, ...]
    target_a: tuple[int, ...]
    target_b: tuple[int, ...]
    power_type: int
    mana_cost: int
    mana_cost_per_level: int
    mana_cost_percentage: int
    recast_ms: int
    cast_time_ms: int
    caster_aura_spell: int
    target_aura_state: int


def facts_of(records: Records, rank_id: int) -> RankFacts:
    def spell(name: str):
        return records.field('Spell', rank_id, name)

    def indexed(name: str) -> tuple[int, ...]:
        return tuple(spell(f'{name}[{effect}]') for effect in EFFECTS)

    try:
        cast_time = records.field('SpellCastTimes', spell('CastingTimeIndex'), 'CastTime')
    except Unreadable:
        cast_time = 0
    return RankFacts(
        passive=bool(spell('Attributes') & PASSIVE_ATTRIBUTE),
        effects=indexed('Effect'),
        aura_names=indexed('EffectApplyAuraName'),
        target_a=indexed('EffectImplicitTargetA'),
        target_b=indexed('EffectImplicitTargetB'),
        power_type=spell('PowerType'),
        mana_cost=spell('ManaCost'),
        mana_cost_per_level=spell('ManaCostPerlevel'),
        mana_cost_percentage=spell('ManaCostPercentage'),
        recast_ms=max(spell('RecoveryTime'), spell('CategoryRecoveryTime')),
        cast_time_ms=max(cast_time, 0),
        caster_aura_spell=spell('CasterAuraSpell'),
        target_aura_state=spell('TargetAuraState'))


def equip_requirement(records: Records, rank_id: int, class_file: dict | None = None) -> Mapping[str, int]:
    requirement = {name: records.field('Spell', rank_id, name) for name in EQUIP_FIELDS}
    return requirement if class_file is None else server_requirement(class_file, rank_id, requirement)


def weapon_requirement(records: Records, rank_id: int, class_file: dict | None = None) -> Mapping[str, int]:
    requirement = {name: records.field('Spell', rank_id, name) for name in WEAPON_REQUIREMENT_FIELDS}
    return requirement if class_file is None else server_requirement(class_file, rank_id, requirement)


def armed_for(class_file: dict, records: Records, rank_id: int) -> dict:
    return armed(class_file, weapon_requirement(records, rank_id, class_file), rank_id)


def class_flag(class_file: dict | None, key: str) -> bool:
    if class_file is None or key not in class_file:
        return False
    value = class_file[key]
    if type(value) is not bool:
        raise ValueError(f'{key} must be a boolean')
    return value


def aura_amount_requires_aura_effect(class_file: dict | None) -> bool:
    return class_flag(class_file, AURA_AMOUNT_REQUIRES_AURA_EFFECT_KEY)


def honour_min_range(class_file: dict | None) -> bool:
    return class_flag(class_file, HONOUR_MIN_RANGE_KEY)


def skip_ranks_above_level(class_file: dict | None) -> bool:
    return class_flag(class_file, SKIP_RANKS_ABOVE_LEVEL_KEY)


def missile_wait_at_melee_distance(class_file: dict | None) -> bool:
    return class_flag(class_file, MISSILE_WAIT_AT_MELEE_DISTANCE_KEY)


def missile_wait_at_dummy(class_file: dict | None) -> bool:
    return class_flag(class_file, MISSILE_WAIT_AT_DUMMY_KEY)


def cast_distance(records: Records, spell_id: int, min_range: bool = False) -> float:
    range_index = records.field('Spell', spell_id, 'RangeIndex')
    flags = records.field('SpellRange', range_index, 'Flags')
    low = records.field('SpellRange', range_index, 'RangeMin[0]')
    if flags != SPELL_RANGE_RANGED and not (min_range and low > 0):
        return DUMMY_DISTANCE
    high = records.field('SpellRange', range_index, 'RangeMax[0]')
    distance = (low + high) / 2
    if flags == SPELL_RANGE_RANGED:
        if distance <= low + NOMINAL_MELEE_RANGE_YD:
            raise ValueError(f'{spell_id} range {range_index} ({low:g}-{high:g} yd, ranged) leaves no distance past its '
                             f'minimum plus the {NOMINAL_MELEE_RANGE_YD:g} yd melee range')
    elif distance <= low or distance >= high:
        raise ValueError(f'{spell_id} range {range_index} ({low:g}-{high:g} yd) leaves no valid cast distance '
                         f'between its minimum and maximum')
    return distance


def missile_wait_ms(records: Records, spell_id: int, distance: float, force: bool = False) -> int:
    speed = records.field('Spell', spell_id, 'Speed')
    if speed <= 0 or (not force and distance == DUMMY_DISTANCE):
        return 0
    return math.ceil(max(distance, MISSILE_MIN_DISTANCE_YD) / speed * 1000) + CAST_MARGIN_MS


def structure_stats(class_file: dict, known_spells: frozenset[int] = frozenset()) -> CasterStats:
    skills = {line: float(skill_target(class_file)) for line in class_file.get('skill_lines', [])}
    return CasterStats(
        ap=LEVEL_PLACEHOLDER_STAT, rap=LEVEL_PLACEHOLDER_STAT,
        sp_by_school={school: LEVEL_PLACEHOLDER_STAT for school in range(1, 7)},
        stats={stat: LEVEL_PLACEHOLDER_STAT for stat in range(5)},
        known_spells=known_spells,
        max_mana=LEVEL_PLACEHOLDER_STAT,
        bonus_healing=(LEVEL_PLACEHOLDER_STAT if BONUS_HEALING in token_reads(class_file)
                       or bonus_healing_label(class_file) is not None else None),
        **character_of(class_file, skills))


def sizing_stats(caster: CasterStats) -> CasterStats:
    return replace(caster, ap=LEVEL_PLACEHOLDER_STAT, rap=LEVEL_PLACEHOLDER_STAT,
                   sp_by_school={school: LEVEL_PLACEHOLDER_STAT for school in range(1, 7)},
                   stats={stat: LEVEL_PLACEHOLDER_STAT for stat in range(5)},
                   max_mana=None if caster.max_mana is None else LEVEL_PLACEHOLDER_STAT,
                   bonus_healing=None if caster.bonus_healing is None else LEVEL_PLACEHOLDER_STAT)


def is_hostile(facts: RankFacts) -> bool:
    return any(facts.effects[effect] and (facts.target_a[effect] in HOSTILE_TARGETS
                                          or facts.target_b[effect] in HOSTILE_TARGETS)
               for effect in EFFECTS)


def targets_ally(facts: RankFacts) -> bool:
    return any(facts.effects[effect] and (facts.target_a[effect] in FRIEND_TARGETS
                                          or facts.target_b[effect] in FRIEND_TARGETS)
               for effect in EFFECTS)


def targets_raid(facts: RankFacts) -> bool:
    return any(facts.effects[effect] and (facts.target_a[effect] in RAID_TARGETS
                                          or facts.target_b[effect] in RAID_TARGETS)
               for effect in EFFECTS)


def targets_resurrect(facts: RankFacts) -> bool:
    return any(facts.effects[effect] in RESURRECT_EFFECTS for effect in EFFECTS)


CHARGE_EFFECTS = frozenset({42, 96, 149})


def closes_distance(facts: RankFacts) -> bool:
    return any(facts.effects[effect] in CHARGE_EFFECTS for effect in EFFECTS)


def gap_closer_target(facts: RankFacts) -> str:
    return TARGET if is_hostile(facts) else ALLY


def gap_closer_expectation(rank_id: int, spell_id: int, label: str, target_kind: str) -> tuple[list[dict], Expectation]:
    gap_label = f'{label} gap_closer_distance'
    steps = [measurement(gap_label, CASTER, 'distance_2d', target=target_kind)]
    rule = (f'gap-closer effect (SPELL_EFFECT_CHARGE/CHARGE_DEST/JUMP_DEST, SharedDefines.h) must bring the '
            f'caster within {NOMINAL_MELEE_RANGE_YD} yd of {target_kind} (NOMINAL_MELEE_RANGE, '
            f'ObjectDefines.h)')
    expectation = Expectation(gap_label, GAP_CLOSER_DISTANCE, spell_id, rank_id, None, str(NOMINAL_MELEE_RANGE_YD),
                              rule)
    return steps, expectation


PERSISTENT_AREA_AURA = 27


def aura_carrier(facts: RankFacts, effect: int, ally_cast: bool = False,
                 destination_unit: str | None = None) -> dict:
    if facts.target_a[effect] in SELF_TARGETS:
        return {'actor': CASTER, 'caster': CASTER}
    if destination_unit == TARGET and facts.effects[effect] == PERSISTENT_AREA_AURA:
        return {'actor': TARGET, 'caster': CASTER}
    if ally_cast and facts.target_a[effect] in FRIEND_TARGETS | RAID_TARGETS:
        return {'actor': ALLY, 'caster': CASTER}
    if not is_hostile(facts):
        return {'actor': CASTER, 'caster': CASTER}
    return {'actor': TARGET, 'caster': CASTER}


SUMMON_AURA_EFFECT = 190
AURA_APPLYING_EFFECTS = frozenset({6, PERSISTENT_AREA_AURA, 35, 65, 119, 128, 129, 143, SUMMON_AURA_EFFECT})
SUMMON_AURA_METRICS = {'aura': 'owned_creature_count', 'aura_duration_ms': 'owned_creature_aura_max_duration_ms'}
SUMMON_AURA_SETTLE_MS = 8000
SUMMON_AURA_ONLY = ("the aura is applied to the caster's summons only (SPELL_EFFECT_ASCENSION_APPLY_AURA_TO_SUMMONS "
                    "190, UnitAura::FillTargetMap)")


def applies_to_summons(facts: RankFacts, effect: int) -> bool:
    return facts.effects[effect] == SUMMON_AURA_EFFECT


def summon_aura_carrier(class_file: dict, rank_id: int) -> dict | None:
    return next((carrier for carrier in class_file.get('summon_aura_carriers', []) if carrier['spell'] == rank_id),
                None)


def summon_aura_gap(metric: str) -> str:
    if metric not in SUMMON_AURA_METRICS:
        return f'{SUMMON_AURA_ONLY} and no harness metric reads {metric} on an owned creature'
    return ''


def summon_aura_measurement(label: str, metric: str, spell: int, carrier: dict) -> dict:
    fields = {'caster': CASTER} if metric == 'aura' else {}
    return measurement(label, CASTER, SUMMON_AURA_METRICS[metric], spell=spell, entry=carrier['entry'], **fields)


def summon_aura_setup_steps(records: Records, carrier: dict) -> list[dict]:
    facts = facts_of(records, carrier['summon'])
    steps = [{'action': 'learn', 'actor': CASTER, 'spell': spell}
             for spell in [*carrier.get('learn', []), carrier['summon']]]
    if facts.mana_cost > 0 and facts.power_type != MANA:
        steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
    cast = {'action': 'cast', 'actor': CASTER, 'spell': carrier['summon']}
    if is_hostile(facts):
        cast['target'] = TARGET
    return steps + [cast, {'action': 'assert', 'label': f'SETUP: the {carrier["entry"]} summon carries the aura read',
                           'actor': CASTER, 'metric': 'owned_creature_count', 'entry': carrier['entry'],
                           'equals': carrier.get('count', 1), 'within_ms': SUMMON_AURA_SETTLE_MS}]


def pay_power_steps(power_type: int, cost: int, actor: str = CASTER) -> list[dict]:
    if power_type == HEALTH_POWER:
        return [{'action': 'assert', 'label': f'SETUP: {actor} health pays the {cost} health cost', 'actor': actor,
                 'metric': 'health', 'min': cost + 1}]
    return [{'action': 'set_power', 'actor': actor, 'power': power_type, 'value': cost}]


def stacks_set_since_last_cast(steps: list[dict], spell: int) -> int | None:
    for step in reversed(steps):
        if step.get('action') == 'cast':
            return None
        if (step.get('action') == 'set_aura' and step.get('spell') == spell and step.get('actor') == CASTER
                and 'target' not in step):
            return step['stacks'] if step['stacks'] > 0 else None
    return None


def required_aura_steps(facts: RankFacts, preceding: list[dict] | None = None) -> list[dict]:
    if not facts.caster_aura_spell:
        return []
    stacks = 1 if preceding is None else stacks_set_since_last_cast(preceding, facts.caster_aura_spell) or 1
    return [{'action': 'set_aura', 'actor': CASTER, 'spell': facts.caster_aura_spell, 'stacks': stacks}]


def cast_aura_entry(aura) -> tuple[int, int]:
    if type(aura) is int and aura > 0:
        return aura, 1
    if (isinstance(aura, list) and len(aura) == 2
            and type(aura[0]) is int and aura[0] > 0
            and type(aura[1]) is int and aura[1] > 0):
        return aura[0], aura[1]
    raise ValueError(f'cast_auras entry must be a positive spell id or [spell, positive_stacks], not {aura!r}')


def cast_aura_steps(class_file: dict, spell: int) -> list[dict]:
    steps = []
    for entry in class_file.get('cast_auras', []):
        if entry['spell'] == spell:
            for aura in entry['auras']:
                aura_spell, stacks = cast_aura_entry(aura)
                steps.append({'action': 'set_aura', 'actor': CASTER, 'spell': aura_spell, 'stacks': stacks})
    return steps


def value_reagent_entry(class_file: dict, rank_id: int) -> tuple[tuple[tuple[int, int], ...], str | None]:
    entries = [entry for entry in class_file.get(VALUE_REAGENTS_KEY, []) if entry['spell'] == rank_id]
    if not entries:
        return (), None
    if len(entries) > 1:
        raise ValueError(f'{VALUE_REAGENTS_KEY} lists {rank_id} more than once')
    entry = entries[0]
    extra = set(entry) - {'spell', 'items', 'destination_unit', 'target_entry', 'distance', 'target_auras', 'location',
                          VALUE_SETTLE_KEY, VALUE_CAST_TIME_KEY, 'reason'}
    raw_items = entry.get('items', [])
    destination = entry.get('destination_unit')
    target_entry = entry.get('target_entry')
    distance = entry.get('distance')
    raw_target_auras = entry.get('target_auras', [])
    location = entry.get('location')
    settle_ms = entry.get(VALUE_SETTLE_KEY, 0)
    cast_time_ms = entry.get(VALUE_CAST_TIME_KEY)
    if type(settle_ms) is not int or not 0 <= settle_ms <= MAX_VALUE_SETTLE_MS:
        raise ValueError(f'{VALUE_REAGENTS_KEY} {VALUE_SETTLE_KEY} for {rank_id} must be a whole number of ms in '
                         f'[0, {MAX_VALUE_SETTLE_MS}], not {settle_ms!r}')
    if cast_time_ms is not None and (type(cast_time_ms) is not int or not 0 < cast_time_ms <= MAX_VALUE_CAST_TIME_MS):
        raise ValueError(f'{VALUE_REAGENTS_KEY} {VALUE_CAST_TIME_KEY} for {rank_id} must be a whole number of ms in '
                         f'(0, {MAX_VALUE_CAST_TIME_MS}], not {cast_time_ms!r}')
    if extra or not isinstance(raw_items, list) or not isinstance(raw_target_auras, list) or destination not in (None, CASTER, TARGET):
        raise ValueError(f'{VALUE_REAGENTS_KEY} entry for {rank_id} takes spell, items, and optional destination_unit '
                         f'{CASTER!r} or {TARGET!r}, target_entry, distance, target_auras, location, '
                         f'{VALUE_SETTLE_KEY}, and {VALUE_CAST_TIME_KEY}, not {entry!r}')
    if location is not None and (not isinstance(location, dict) or set(location) != {'map', 'x', 'y', 'z', 'o'}):
        raise ValueError(f'{VALUE_REAGENTS_KEY} location for {rank_id} must define map, x, y, z, o, not {location!r}')
    if target_entry is not None and (type(target_entry) is not int or target_entry <= 0):
        raise ValueError(f'{VALUE_REAGENTS_KEY} target_entry for {rank_id} must be a positive int, not {target_entry!r}')
    if distance is not None and (isinstance(distance, bool) or not isinstance(distance, (int, float))
                                 or not math.isfinite(distance) or not 0 < distance <= 100):
        raise ValueError(f'{VALUE_REAGENTS_KEY} distance for {rank_id} must be in (0, 100], not {distance!r}')
    for raw_aura in raw_target_auras:
        cast_aura_entry(raw_aura)
    items = []
    for raw in raw_items:
        if (not isinstance(raw, list) or len(raw) != 2
                or type(raw[0]) is not int or raw[0] <= 0
                or type(raw[1]) is not int or raw[1] <= 0):
            raise ValueError(f'{VALUE_REAGENTS_KEY} item for {rank_id} must be [positive_item, positive_count], '
                             f'not {raw!r}')
        items.append((raw[0], raw[1]))
    if (not items and destination is None and target_entry is None and distance is None and not raw_target_auras
            and location is None and not settle_ms and cast_time_ms is None):
        raise ValueError(f'{VALUE_REAGENTS_KEY} entry for {rank_id} must name items, destination_unit, target_entry, '
                         f'distance, target_auras, location, {VALUE_SETTLE_KEY}, or {VALUE_CAST_TIME_KEY}')
    return tuple(items), destination


def value_target_auras(class_file: dict, rank_id: int) -> list[dict]:
    entries = [entry for entry in class_file.get(VALUE_REAGENTS_KEY, []) if entry['spell'] == rank_id]
    if not entries:
        return []
    steps = []
    for raw_aura in entries[0].get('target_auras', []):
        aura_spell, stacks = cast_aura_entry(raw_aura)
        steps.append({'action': 'set_aura', 'actor': CASTER, 'target': TARGET, 'spell': aura_spell, 'stacks': stacks})
    return steps


def value_settle_ms(class_file: dict, rank_id: int) -> int:
    entries = [entry for entry in class_file.get(VALUE_REAGENTS_KEY, []) if entry['spell'] == rank_id]
    if not entries:
        return 0
    return entries[0].get(VALUE_SETTLE_KEY, 0)


def value_cast_time_ms(class_file: dict, rank_id: int) -> int | None:
    entries = [entry for entry in class_file.get(VALUE_REAGENTS_KEY, []) if entry['spell'] == rank_id]
    if not entries:
        return None
    return entries[0].get(VALUE_CAST_TIME_KEY)


def area_aura_settle_steps(records: Records, facts: RankFacts, rank_id: int, settle_ms: int) -> list[dict]:
    if not settle_ms:
        return []
    if PERSISTENT_AREA_AURA not in facts.effects or records.field('Spell', rank_id, 'Speed') != 0:
        raise ValueError(f'{VALUE_REAGENTS_KEY} {VALUE_SETTLE_KEY} for {rank_id} needs a persistent area aura effect '
                         f'({PERSISTENT_AREA_AURA}) and Speed 0: a missile is already waited for as missile travel')
    return [{'action': 'wait', 'label': AREA_AURA_SETTLE_LABEL, 'ms': settle_ms}]


def value_location_override(class_file: dict, rank_id: int) -> dict | None:
    entries = [entry for entry in class_file.get(VALUE_REAGENTS_KEY, []) if entry['spell'] == rank_id]
    if not entries or entries[0].get('location') is None:
        return None
    return dict(entries[0]['location'])


def value_target_override(class_file: dict, rank_id: int) -> tuple[int | None, float | None]:
    entries = [entry for entry in class_file.get(VALUE_REAGENTS_KEY, []) if entry['spell'] == rank_id]
    if not entries:
        return None, None
    entry = entries[0]
    distance = entry.get('distance')
    return entry.get('target_entry'), (float(distance) if distance is not None else None)


def value_ally_cast(class_file: dict, rank_id: int) -> tuple[int, ...] | None:
    entries = [entry for entry in class_file.get(ALLY_CASTS_KEY, []) if entry['spell'] == rank_id]
    if not entries:
        return None
    if len(entries) > 1:
        raise ValueError(f'{ALLY_CASTS_KEY} lists {rank_id} more than once')
    extra = set(entries[0]) - {'spell', 'setup_casts'}
    setup = entries[0].get('setup_casts', [])
    if extra or not isinstance(setup, list) or not all(isinstance(spell, int) and spell > 0 for spell in setup):
        raise ValueError(f'{ALLY_CASTS_KEY} entry for {rank_id} takes spell and a list of setup_casts spell ids, '
                         f'not {entries[0]!r}')
    return tuple(setup)


def ally_setup_steps(records: Records, setup: tuple[int, ...]) -> list[dict]:
    from behaviours import cast_gate_power_step
    steps = []
    for spell in setup:
        facts = facts_of(records, spell)
        steps += (cast_gate_power_step(facts) + required_aura_steps(facts)
                  + [{'action': 'cast', 'actor': CASTER, 'spell': spell, 'target': ALLY},
                     {'action': 'wait', 'label': f'{spell} ally setup settle', 'ms': ALLY_SETUP_SETTLE_MS}])
    return steps


def required_target_health_steps(facts: RankFacts, target: str = TARGET) -> list[dict]:
    if not facts.target_aura_state:
        return []
    if facts.target_aura_state in TARGET_STATE_AURAS:
        return [{'action': 'set_aura', 'actor': CASTER, 'target': target,
                 'spell': TARGET_STATE_AURAS[facts.target_aura_state], 'stacks': 1}]
    if facts.target_aura_state not in TARGET_HEALTH_FIXTURES:
        raise Unmodelled(f'target aura state {facts.target_aura_state} has no scenario fixture')
    pct = TARGET_HEALTH_FIXTURES[facts.target_aura_state]
    return [{'action': 'set_health_pct', 'actor': CASTER, 'target': target, 'pct': pct},
            {'action': 'wait', 'ms': TARGET_HEALTH_WAIT_MS}]


FIXTURE_MAX_HEALTH = 10000


def fixture_health_step(actor: str, pct: int) -> dict:
    value = (pct * FIXTURE_MAX_HEALTH) // 100
    return {'action': 'set_health', 'actor': actor, 'value': value, 'maximum': FIXTURE_MAX_HEALTH}


def cooldown_starts_on_aura_removal(records: Records, rank_id: int, facts: RankFacts) -> bool:
    return (bool(records.field('Spell', rank_id, 'Attributes') & SPELL_ATTR0_COOLDOWN_ON_EVENT)
            and any(facts.effects[effect] and facts.aura_names[effect] and facts.target_a[effect] in SELF_TARGETS
                    for effect in EFFECTS))


def first_aura_effect(facts: RankFacts, removed: frozenset[int] = frozenset()) -> int | None:
    return next((effect for effect in EFFECTS
                 if facts.effects[effect] and facts.aura_names[effect] and effect not in removed), None)


def foreign_aura_grants(class_file: dict) -> frozenset[tuple[int, int]]:
    return frozenset((entry['spell'], entry['target']) for entry in class_file.get('foreign_aura_grants', []))


def roll_range(base_points: int, die_sides: int) -> range:
    low, high = sorted((base_points + 1, base_points + die_sides))
    return range(low, high + 1)


def sample_labels(label: str, samples: int) -> list[str]:
    return [label] + [f'{label}{SAMPLE_SUFFIX}{index}' for index in range(1, samples)]


def mean_samples(values: Sequence[float]) -> int | None:
    mean = fmean(values)
    if abs(mean) < 1e-9:
        return None
    return max(1, math.ceil((Z_99 * pstdev(values) / (MEAN_HALF_WIDTH * abs(mean))) ** 2))


def rolled_samples(dbc: DataSet, records: Records, rank_id: int, caster: CasterStats, ordinal: int, text: str,
                   spell_id: int, effect: int) -> int | None:
    base_points = records.field('Spell', spell_id, f'EffectBasePoints[{effect}]')
    die_sides = records.field('Spell', spell_id, f'EffectDieSides[{effect}]')
    if die_sides in FIXED_DIE_SIDES:
        return None
    description = records.field('Spell', rank_id, 'Description[enUS]')
    values = []
    for roll in roll_range(base_points, die_sides):
        try:
            readout = Tooltip(ForcedPoints(dbc, spell_id, effect, roll), rank_id, caster).read(description)
        except Unreadable:
            return 1
        if ordinal >= len(readout.values) or readout.values[ordinal].text != text:
            return 1
        values.append(readout.values[ordinal].value)
    return mean_samples(values) or 1


def token_spell(digits: str, rank_id: int, shown: Displayed) -> int:
    return int(digits) if digits else shown.spell_id or rank_id


def foreign_effect(records: Records, rank_id: int, shown: Displayed,
                   disabled: frozenset[tuple[int, int]] = frozenset()) -> tuple[dict | None, str]:
    if shown.effect_index is not None or shown.spell_id in (None, rank_id) or shown.kind not in EFFECT_KINDS:
        return None, ''
    token = next((match for match in EFFECT_TOKEN.finditer(shown.text)
                  if token_spell(match.group('spell'), rank_id, shown) == shown.spell_id), None)
    if token is None:
        return None, f'{shown.kind} token of spell {shown.spell_id} without a readable effect'
    effect = int(token.group('digit')) - 1
    if (shown.spell_id, effect) in disabled:
        return None, f'effect {effect} of spell {shown.spell_id} is disabled by a server correction'
    if not records.field('Spell', shown.spell_id, f'Effect[{effect}]'):
        return None, f'effect {effect} of spell {shown.spell_id} does not exist'
    return {'effect_spell': shown.spell_id, 'effect': effect}, ''


def value_read_effects(class_file: dict, records: Records, rank_id: int) -> dict[tuple[int, int], dict]:
    reads: dict[tuple[int, int], dict] = {}
    for entry in class_file.get(VALUE_READ_EFFECTS_KEY, ()):
        if entry['spell'] != rank_id:
            continue
        token, read = tuple(entry['token']), tuple(entry['read'])
        if token in reads or token == read:
            raise ValueError(f'{VALUE_READ_EFFECTS_KEY}: {rank_id} token {list(token)} is listed twice or reads '
                             'itself')
        if not records.field('Spell', read[0], f'Effect[{read[1]}]'):
            raise ValueError(f'{VALUE_READ_EFFECTS_KEY}: {rank_id} reads effect {read[1]} of spell {read[0]}, '
                             'which Spell.dbc does not define')
        reads[token] = {'effect_spell': read[0], 'effect': read[1], 'token_effect': list(token)}
    return reads


def carries_coefficient(text: str) -> bool:
    return any(pattern.search(text) for pattern in (MAX_MANA_TOKEN, BONUS_HEALING_TOKEN, POWER_TERM))


def shown_effect(records: Records, rank_id: int, shown: Displayed,
                 disabled: frozenset[tuple[int, int]]) -> tuple[int, int] | None:
    if shown.kind in EFFECT_KINDS and shown.effect_index is not None and shown.spell_id in (None, rank_id):
        return rank_id, shown.effect_index
    foreign, _ = foreign_effect(records, rank_id, shown, disabled)
    return (foreign['effect_spell'], foreign['effect']) if foreign else None


def static_conditional_known(class_file: dict, rank_id: int) -> frozenset[int]:
    entry = next((item for item in class_file.get('conditional_spells', ()) if item['spell'] == rank_id), None)
    return frozenset({entry['learn']}) if entry is not None else frozenset()


def conditional_extra_values(base_values: Sequence[Displayed], gated_values: Sequence[Displayed], rank_id: int,
                             gating: int) -> list[Displayed]:
    extra: list[Displayed] = []
    matched = 0
    for shown in gated_values:
        if matched < len(base_values) and shown.text == base_values[matched].text:
            matched += 1
        else:
            extra.append(shown)
    if matched != len(base_values) or not extra:
        raise ValueError(f'{rank_id}: learning {gating} did not add exactly the expected new token(s) to the '
                         f'tooltip (matched {matched}/{len(base_values)} baseline tokens, {len(extra)} extra)')
    return extra


def disabled_foreign_effects(class_file: dict) -> frozenset[tuple[int, int]]:
    return frozenset((entry['spell'], entry['effect']) for entry in class_file.get('disabled_foreign_effects', []))


def foreign_radius(records: Records, rank_id: int, shown: Displayed,
                   disabled: frozenset[tuple[int, int]] = frozenset()) -> tuple[dict | None, str]:
    if shown.effect_index is not None or shown.spell_id in (None, rank_id) or shown.kind != 'radius_yards':
        return None, ''
    token = next((match for match in RADIUS_TOKEN.finditer(shown.text)
                  if token_spell(match.group('spell'), rank_id, shown) == shown.spell_id), None)
    if token is None:
        return None, f'{shown.kind} token of spell {shown.spell_id} without a readable effect'
    effect = int(token.group('digit') or FIRST_EFFECT_DIGIT) - 1
    if (shown.spell_id, effect) in disabled:
        return None, f'effect {effect} of spell {shown.spell_id} is disabled by a server correction'
    if not records.field('Spell', shown.spell_id, f'Effect[{effect}]'):
        return None, f'effect {effect} of spell {shown.spell_id} does not exist'
    return {'effect_spell': shown.spell_id, 'effect': effect}, ''


def foreign_counter(pattern: re.Pattern, rank_id: int, shown: Displayed) -> int | None:
    match = pattern.fullmatch(shown.text)
    if match is None:
        return None
    spell_id = token_spell(match.group(1), rank_id, shown)
    return None if spell_id == rank_id else spell_id


def foreign_stacks(rank_id: int, shown: Displayed) -> int | None:
    return foreign_counter(STACKS_TOKEN, rank_id, shown)


def foreign_duration(rank_id: int, shown: Displayed) -> int | None:
    return foreign_counter(OWN_DURATION, rank_id, shown)


OVER_TICKS_REASON = 'a total over the ticks of periodic effect'
PER_TICK_FOREIGN_TOTALS = 'per_tick_foreign_totals'
PER_TICK_LITERAL_TOTALS = 'per_tick_literal_totals'
PER_TICK_TICKS = 'ticks'


def periodic_reason(records: Records, rank_id: int, caster: CasterStats, shown: Displayed,
                    token: tuple[int, int] | None = None, ordinal: int | None = None) -> str:
    spell, effect = token if token is not None else (rank_id, shown.effect_index)
    aura = records.field('Spell', spell, f'EffectApplyAuraName[{effect}]')
    if aura not in TICKING_AURAS or records.field('Spell', spell, f'EffectAmplitude[{effect}]') <= 0:
        return ''
    try:
        reading = period_reading(records, rank_id, caster, shown, effect, period_spell=spell, ordinal=ordinal)
    except Unreadable as error:
        return error.reason
    if reading == OVER_TICKS:
        return f'{OVER_TICKS_REASON} {effect}; the hit scenario judges one tick'
    if reading == MIXED_PERIOD:
        return mixed_period_reason(shown.text, effect)
    return ''


def per_tick_foreign_totals(class_file: dict) -> frozenset[tuple[int, int]]:
    return frozenset((entry['spell'], entry['effect']) for entry in class_file.get(PER_TICK_FOREIGN_TOTALS, []))


PER_TICK_COUNT_PRODUCTS = 'per_tick_count_products'


def per_tick_count_products(class_file: dict) -> dict[tuple[int, int], tuple[int, int]]:
    products: dict[tuple[int, int], tuple[int, int]] = {}
    for entry in class_file.get(PER_TICK_COUNT_PRODUCTS, ()):
        token = (entry['spell'], entry['effect'])
        if token in products:
            raise ValueError(f'{PER_TICK_COUNT_PRODUCTS} lists spell {token[0]} effect {token[1]} twice')
        products[token] = (entry['ticks_spell'], entry['ticks_effect'])
    return products


def names_tick_count(text: str, spell_id: int, effect: int, ticks_spell: int, ticks_effect: int) -> bool:
    duration = re.search(rf'\${ticks_spell}d(?!\d)', text)
    amplitude = re.search(rf'\${ticks_spell}[tT]{ticks_effect + 1}(?!\d)', text)
    points = re.search(rf'\${spell_id}[mMsS]{effect + 1}(?!\d)', text)
    return all((duration, amplitude, points))


def per_tick_ticks(records: Records, spell_id: int, effect: int) -> float:
    ticks = records.duration_ms(spell_id) / records.amplitude_ms(spell_id, effect)
    return int(ticks) if ticks.is_integer() else ticks


def per_tick_literal_totals(class_file: dict) -> frozenset[tuple[int, int]]:
    totals: set[tuple[int, int]] = set()
    for entry in class_file.get(PER_TICK_LITERAL_TOTALS, []):
        if (not isinstance(entry, dict) or set(entry) != {'spell', 'effect', 'reason'}
                or type(entry['spell']) is not int or type(entry['effect']) is not int
                or entry['effect'] not in EFFECTS
                or not isinstance(entry['reason'], str) or not entry['reason'].strip()):
            raise ValueError(f'{PER_TICK_LITERAL_TOTALS} entry {entry} needs exactly an integer spell, an effect '
                             'index and a reason')
        token = (entry['spell'], entry['effect'])
        if token in totals:
            raise ValueError(f'{PER_TICK_LITERAL_TOTALS} lists spell {token[0]} effect {token[1]} twice')
        totals.add(token)
    return frozenset(totals)


def literal_total_ticks(records: Records, rank_id: int, effect: int) -> int:
    refusal = f'{PER_TICK_LITERAL_TOTALS}: {rank_id} token [{rank_id}, {effect}]'
    if (records.field('Spell', rank_id, f'EffectApplyAuraName[{effect}]') not in TICKING_AURAS
            or records.field('Spell', rank_id, f'EffectAmplitude[{effect}]') <= 0):
        raise ValueError(f'{refusal} is no ticking aura with a positive amplitude')
    try:
        ticks = per_tick_ticks(records, rank_id, effect)
    except Unreadable as error:
        raise ValueError(f'{refusal} has no readable tick count: {error.reason}') from error
    if type(ticks) is not int or ticks < 2:
        raise ValueError(f'{refusal} has {ticks:g} ticks, not an integer of at least 2')
    return ticks


def is_literal_total(records: Records, rank_id: int, caster: CasterStats, shown: Displayed, ticks: int) -> bool:
    per_tick, factors = re.subn(rf'\*{ticks}(?![\d.])', '', shown.text)
    if not factors:
        return False
    values = Tooltip(records, rank_id, caster).read(per_tick).values
    return len(values) == 1 and math.isclose(values[0].value, shown.value / ticks)


def base_mana_for_power_cost(class_file: dict | None) -> int | None:
    if class_file is None or BASE_MANA_POWER_COST_KEY not in class_file:
        return None
    enabled = class_file[BASE_MANA_POWER_COST_KEY]
    if type(enabled) is not bool:
        raise ValueError(f'{BASE_MANA_POWER_COST_KEY} must be a boolean')
    if not enabled:
        return None
    base = class_file.get('base_mana')
    if (not isinstance(base, dict) or base.get('power') != MANA
            or type(base.get('value')) is not int or base['value'] < 0):
        raise ValueError(f'{BASE_MANA_POWER_COST_KEY} requires base_mana with power {MANA} and a non-negative integer '
                         f'value')
    return base['value']


def base_health_for_power_cost(class_file: dict | None) -> int | None:
    if base_mana_for_power_cost(class_file) is None or BASE_HEALTH_KEY not in class_file:
        return None
    base = class_file[BASE_HEALTH_KEY]
    if not isinstance(base, dict) or type(base.get('value')) is not int or base['value'] <= 0:
        raise ValueError(f'{BASE_HEALTH_KEY} requires a positive integer value')
    return base['value']


def base_energy_for_power_cost(class_file: dict | None) -> int | None:
    if class_file is None or BASE_ENERGY_KEY not in class_file:
        return None
    base = class_file[BASE_ENERGY_KEY]
    if (not isinstance(base, dict) or base.get('power') != ENERGY
            or type(base.get('value')) is not int or base['value'] <= 0):
        raise ValueError(f'{BASE_ENERGY_KEY} requires power {ENERGY} and a positive integer value')
    return base['value']


def cast_power_cost(facts: RankFacts, base_energy: int | None) -> int:
    if facts.power_type == MANA:
        return 0
    if facts.power_type == ENERGY and facts.mana_cost_percentage and base_energy is not None:
        return facts.mana_cost + (base_energy * facts.mana_cost_percentage) // 100
    return facts.mana_cost


def power_cost_expectation(label: str, spell_id: int, rank_id: int, facts: RankFacts,
                           base_mana: int | None = None, base_health: int | None = None,
                           base_energy: int | None = None) -> Expectation:
    divisor = POWER_DISPLAY_DIVISOR.get(facts.power_type, 1)
    if facts.mana_cost_per_level:
        displayed = f'{facts.mana_cost} + {facts.mana_cost_per_level} per level'
        rule = UNREADABLE + f'ManaCostPerlevel {facts.mana_cost_per_level} scales with the spell rank of the client'
    elif facts.mana_cost_percentage:
        if base_mana is not None and facts.power_type == MANA:
            expected = facts.mana_cost + (base_mana * facts.mana_cost_percentage) // 100
            displayed = str(expected // divisor)
            rule = (f'ManaCost {facts.mana_cost} + {facts.mana_cost_percentage}% of base_mana {base_mana} '
                    f'divisor {divisor}')
        elif base_health is not None and facts.power_type == HEALTH_POWER:
            expected = facts.mana_cost + (base_health * facts.mana_cost_percentage) // 100
            displayed = str(expected // divisor)
            rule = (f'ManaCost {facts.mana_cost} + {facts.mana_cost_percentage}% of base_health {base_health} '
                    f'divisor {divisor}')
        elif base_energy is not None and facts.power_type == ENERGY:
            expected = facts.mana_cost + (base_energy * facts.mana_cost_percentage) // 100
            displayed = str(expected // divisor)
            rule = (f'ManaCost {facts.mana_cost} + {facts.mana_cost_percentage}% of base_energy {base_energy} '
                    f'divisor {divisor}')
        else:
            displayed = f'{facts.mana_cost} + {facts.mana_cost_percentage}% of base power'
            rule = UNREADABLE + f'ManaCostPercentage {facts.mana_cost_percentage} needs the base power of the caster'
    else:
        displayed = str(facts.mana_cost // divisor)
        rule = f'ManaCost divisor {divisor}'
    return Expectation(label, 'power_cost', spell_id, rank_id, None, displayed, rule)


def calc_amount_hooks_label(label: str) -> str:
    return label + CALC_AMOUNT_HOOKS_SUFFIX


EFFECT_MODIFIER_OPS = {'all': 8, 0: 3, 1: 12, 2: 23}
EFFECT_MODIFIER_BASE = 1000


def effect_modifier_label(label: str, op: str | int) -> str:
    return f'{label} effect_modifier {op if op == "all" else f"e{op}"}'


def effect_modifier_measurements(records: Records, label: str, spell_id: int, effect: int) -> list[dict]:
    if not records.per_level(spell_id, effect):
        return []
    return [measurement(effect_modifier_label(label, op), CASTER, 'spell_modifier', spell=spell_id,
                        op=EFFECT_MODIFIER_OPS[op], base=EFFECT_MODIFIER_BASE) for op in ('all', effect)]


def calc_amount_hooks_measurement(label: str, spell_id: int, effect: int) -> dict:
    return measurement(calc_amount_hooks_label(label), CASTER, CALC_AMOUNT_HOOKS_METRIC, spell=spell_id,
                       effect=effect)


def sampled_reads(measured: list[dict], rolled: dict[str, int], budget: int) -> tuple[list[dict], dict[str, int]]:
    steps, samples = [], {}
    for step in measured:
        steps.append(step)
        wanted = rolled.get(step['label'])
        if wanted is None:
            continue
        if wanted - 1 > budget:
            wanted = 1
        budget -= wanted - 1
        samples[step['label']] = wanted
        steps += [{**step, 'label': label} for label in sample_labels(step['label'], wanted)[1:]]
    return steps, samples


def value_scenario(class_file: dict, spell: ClassSpell, rank_id: int,
                   known_spells: frozenset[int] = frozenset()) -> tuple[dict, list[Expectation], list[dict]]:
    if rank_id not in spell.ranks:
        raise ValueError(f'Spell {rank_id} is not a rank of {spell.spell_id}')
    dbc = dataset(Path(class_file.get('dbc_dir', DBC_DIR)))
    records = Records(dbc)
    class_file = armed_for(class_file, records, rank_id)
    facts = facts_of(records, rank_id)
    conditional_known = static_conditional_known(class_file, rank_id)
    caster = structure_stats(class_file, known_spells | conditional_known)
    readout = read_tooltip(dbc, rank_id, caster)
    conditional_note = ''
    conditional_extra_ids: frozenset[int] = frozenset()
    if conditional_known:
        gating, = conditional_known
        base_readout = read_tooltip(dbc, rank_id, structure_stats(class_file, known_spells))
        extra = conditional_extra_values(base_readout.values, readout.values, rank_id, gating)
        conditional_extra_ids = frozenset(id(shown) for shown in extra)
        conditional_note = (f'the true branch of the $?s{gating} conditional, read unconditionally because the '
                            'referenced value does not depend on caster state')
    measured: list[dict] = []
    after_cast: list[dict] = []
    after_removal: list[dict] = []
    ally_grant_proofs: list[dict] = []
    expectations: list[Expectation] = []
    periodic_totals: list[dict] = []
    cast_wanted = False
    needs_ally_target = False
    removed = {(entry['spell'], entry['effect']) for entry in class_file.get('removed_own_effects', [])}
    removed_effects = frozenset(effect for spell_id, effect in removed if spell_id == rank_id)
    first_effect = next((effect for effect in EFFECTS if facts.effects[effect] and (rank_id, effect) not in removed),
                        None)
    rolled: dict[str, int] = {}
    base_mana = base_mana_for_power_cost(class_file)
    base_health = base_health_for_power_cost(class_file)
    base_energy = base_energy_for_power_cost(class_file)
    disabled_effects = disabled_foreign_effects(class_file)
    aura_grants = foreign_aura_grants(class_file)
    per_tick_totals = per_tick_foreign_totals(class_file)
    tick_products = per_tick_count_products(class_file)
    read_effects = value_read_effects(class_file, records, rank_id)
    read_tokens: set[tuple[int, int]] = set()
    literal_ticks = {effect: literal_total_ticks(records, rank_id, effect)
                     for spell_id, effect in sorted(per_tick_literal_totals(class_file)) if spell_id == rank_id}
    literal_effects: set[int] = set()

    def sample_rolled(label: str, ordinal: int, text: str, spell_id: int, effect: int):
        samples = rolled_samples(dbc, records, rank_id, caster, ordinal, text, spell_id, effect)
        if samples is not None:
            rolled[label] = samples

    def effect_measurement(label: str, effect: int) -> dict:
        return measurement(label, CASTER, 'spell_effect_value', spell=rank_id, effect=effect)

    def effect_measurements(label: str, spell_id: int, effect: int) -> list[dict]:
        return ([measurement(label, CASTER, 'spell_effect_value', spell=spell_id, effect=effect),
                 calc_amount_hooks_measurement(label, spell_id, effect)]
                + effect_modifier_measurements(records, label, spell_id, effect))

    ally_cast = value_ally_cast(class_file, rank_id)
    reagent_items, destination_unit = value_reagent_entry(class_file, rank_id)
    target_entry_override, target_distance_override = value_target_override(class_file, rank_id)
    summon_carrier = summon_aura_carrier(class_file, rank_id)
    summon_reads = False

    def carried_by_summon(carrier_effect: int) -> bool:
        return summon_carrier is not None and applies_to_summons(facts, carrier_effect)

    def aura_measurement(label: str, metric: str, carrier_effect: int, **fields) -> dict:
        nonlocal summon_reads
        if carried_by_summon(carrier_effect):
            summon_reads = True
            return summon_aura_measurement(label, metric, rank_id, summon_carrier)
        use_ally_cast = ally_cast is not None and not is_hostile(facts) and not targets_resurrect(facts)
        return measurement(label, metric=metric, spell=rank_id,
                           **aura_carrier(facts, carrier_effect, use_ally_cast, destination_unit), **fields)

    def summon_gap(carrier_effect: int, metric: str) -> str:
        return summon_aura_gap(metric) if carried_by_summon(carrier_effect) else ''

    def expect(label: str, check: str, effect: int | None, displayed: str, rule: str, model: dict | None = None):
        expectations.append(Expectation(label, check, spell.spell_id, rank_id, effect, displayed, rule, model))

    def note_rule(rule: str, note: str) -> str:
        return f'{rule} ({note})' if note else rule

    def handle_shown(ordinal: int, shown: Displayed, note: str = ''):
        nonlocal cast_wanted, needs_ally_target
        effect = shown.effect_index
        token = shown_effect(records, rank_id, shown, disabled_effects) if read_effects else None
        if token in read_effects:
            if not carries_coefficient(shown.text):
                raise ValueError(f'{VALUE_READ_EFFECTS_KEY}: {rank_id} token #{ordinal} {shown.text} has no '
                                 'coefficient term')
            read = read_effects[token]
            read_tokens.add(token)
            label = f'{rank_id} effect_value {read["effect_spell"]}e{read["effect"]} #{ordinal}'
            measured.extend(effect_measurements(label, read['effect_spell'], read['effect']))
            expect(label, 'effect_value', None, shown.text, note_rule(f'read {shown.kind}', note), read)
            sample_rolled(label, ordinal, shown.text, read['effect_spell'], read['effect'])
            return
        if shown.kind in EFFECT_KINDS and effect in removed_effects:
            expect(f'{rank_id} effect_value e{effect} #{ordinal}', 'effect_value', effect, shown.text,
                   note_rule(UNMEASURABLE + REMOVED_VALUE, note))
            return
        periodic = (periodic_reason(records, rank_id, caster, shown)
                   if effect is not None and shown.kind in EFFECT_KINDS else '')
        ticks = literal_ticks.get(effect) if shown.kind in EFFECT_KINDS else None
        if ticks:
            refusal = f'{PER_TICK_LITERAL_TOTALS}: {rank_id} token [{rank_id}, {effect}] #{ordinal} {shown.text}'
            if periodic:
                raise ValueError(f'{refusal} has its own periodic route: {periodic}')
            if not is_literal_total(records, rank_id, caster, shown, ticks):
                raise ValueError(f'{refusal} is no literal total over {ticks} ticks')
            literal_effects.add(effect)
        if periodic:
            label = f'{rank_id} effect_value #{ordinal}'
            if periodic.startswith(OVER_TICKS_REASON):
                periodic_totals.append({'label': label, 'effect': effect})
            else:
                expect(label, 'effect_value', effect, shown.text, note_rule(UNMEASURABLE + periodic, note))
            return
        if shown.kind in EFFECT_KINDS and effect is not None and facts.effects[effect]:
            label = f'{rank_id} effect_value e{effect} #{ordinal}'
            rule, model = f'read {shown.kind}', None
            if ticks:
                rule = (f"read {shown.kind} per tick: the text's total over the {ticks} ticks of effect {effect} "
                        'divided by its tick count')
                model = {PER_TICK_TICKS: ticks}
            measured.extend(effect_measurements(label, rank_id, effect))
            expect(label, 'effect_value', effect, shown.text, note_rule(rule, note), model)
            sample_rolled(label, ordinal, shown.text, rank_id, effect)
            if (facts.aura_names[effect] and not facts.passive
                    and (facts.effects[effect] in AURA_APPLYING_EFFECTS
                         or not aura_amount_requires_aura_effect(class_file))):
                aura_label = f'{rank_id} aura_amount e{effect} #{ordinal}'
                gap = summon_gap(effect, 'aura_amount')
                if gap:
                    expect(aura_label, 'aura_amount', effect, shown.text, note_rule(UNMEASURABLE + gap, note))
                    return
                after_cast.append(aura_measurement(aura_label, 'aura_amount', effect, effect=effect))
                expect(aura_label, 'aura_amount', effect, shown.text, note_rule(rule, note), model)
                cast_wanted = True
            return
        stacks_spell = foreign_stacks(rank_id, shown) or (rank_id if STACKS_TOKEN.fullmatch(shown.text) else None)
        if stacks_spell:
            label = f'{rank_id} max_stacks {stacks_spell} #{ordinal}'
            measured.append(measurement(label, CASTER, 'spell_max_stacks', spell=stacks_spell))
            expect(label, 'max_stacks', None, shown.text, note_rule(f'read {shown.kind}', note),
                   {'effect_spell': stacks_spell} if stacks_spell != rank_id else None)
            return
        if shown.kind == 'radius_yards':
            if shown.effect_index is not None:
                radius_effect = shown.effect_index
                label = f'{rank_id} effect_radius e{radius_effect} #{ordinal}'
                if (rank_id, radius_effect) in removed:
                    expect(label, 'effect_radius', radius_effect, shown.text,
                           note_rule(UNMEASURABLE + REMOVED_RADIUS, note))
                    return
                measured.append(measurement(label, CASTER, 'spell_effect_radius', spell=rank_id,
                                            effect=radius_effect))
                expect(label, 'effect_radius', radius_effect, shown.text, note_rule(f'read {shown.kind}', note))
                return
            radius_foreign, radius_unmeasurable = foreign_radius(records, rank_id, shown, disabled_effects)
            if radius_foreign:
                label = (f'{rank_id} effect_radius {radius_foreign["effect_spell"]}'
                         f'e{radius_foreign["effect"]} #{ordinal}')
                if (radius_foreign['effect_spell'], radius_foreign['effect']) in removed:
                    expect(label, 'effect_radius', None, shown.text, note_rule(UNMEASURABLE + REMOVED_RADIUS, note),
                           radius_foreign)
                    return
                measured.append(measurement(label, CASTER, 'spell_effect_radius',
                                            spell=radius_foreign['effect_spell'], effect=radius_foreign['effect']))
                expect(label, 'effect_radius', None, shown.text, note_rule(f'read {shown.kind}', note), radius_foreign)
                return
            expect(f'{rank_id} effect_radius #{ordinal}', 'effect_radius', None, shown.text,
                   note_rule(UNMEASURABLE + radius_unmeasurable, note))
            return
        if shown.kind == 'amplitude_ms':
            amplitude_effect = shown.effect_index
            label = f'{rank_id} aura_amplitude_ms #{ordinal}'
            if shown.spell_id not in (None, rank_id) or amplitude_effect is None or facts.passive:
                expect(label, 'aura_amplitude_ms', None, shown.text,
                       note_rule(UNMEASURABLE + 'amplitude of a foreign spell or a passive effect has no scenario '
                                 'yet', note))
            elif facts.cast_time_ms:
                expect(label, 'aura_amplitude_ms', None, shown.text,
                       note_rule(UNMEASURABLE + 'the remaining amplitude of a cast-time spell is read after its '
                                 'cast', note))
            elif summon_gap(amplitude_effect, 'aura_amplitude_ms'):
                expect(label, 'aura_amplitude_ms', None, shown.text,
                       note_rule(UNMEASURABLE + summon_gap(amplitude_effect, 'aura_amplitude_ms'), note))
            else:
                after_cast.append(aura_measurement(label, 'aura_amplitude_ms', amplitude_effect,
                                                   effect=amplitude_effect))
                expect(label, 'aura_amplitude_ms', amplitude_effect, shown.text, note_rule(f'read {shown.kind}',
                                                                                           note))
                cast_wanted = True
            return
        duration_spell = foreign_duration(rank_id, shown)
        if duration_spell:
            label = f'{rank_id} spell_duration {duration_spell} #{ordinal}'
            measured.append(measurement(label, CASTER, 'spell_duration_ms', spell=duration_spell))
            expect(label, 'spell_duration', None, shown.text, note_rule(f'read {shown.kind}', note),
                   {'effect_spell': duration_spell})
            if (rank_id, duration_spell) in aura_grants:
                live_label = f'{rank_id} aura_duration_ms {duration_spell} #{ordinal}'
                live_actor = ALLY if targets_ally(facts) else CASTER
                if live_actor == ALLY:
                    needs_ally_target = True
                    ally_grant_proofs.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': rank_id})
                    ally_grant_proofs.append({'action': 'wait', 'label': 'Global cooldown', 'ms': GCD_WAIT_MS})
                    cost = cast_power_cost(facts, base_energy)
                    if cost > 0:
                        ally_grant_proofs.extend(pay_power_steps(facts.power_type, cost))
                    ally_grant_proofs.append({'action': 'cast', 'actor': CASTER, 'spell': rank_id,
                                              'target': ALLY})
                    ally_grant_proofs.append(measurement(f'{rank_id} cast_failure {duration_spell} #{ordinal}',
                                                         CASTER, 'cast_failure', spell=rank_id))
                    ally_grant_proofs.append(measurement(live_label, live_actor, 'aura_duration_ms',
                                                         spell=duration_spell, caster=CASTER))
                else:
                    after_cast.append(measurement(live_label, live_actor, 'aura_duration_ms',
                                                  spell=duration_spell, caster=CASTER))
                expect(live_label, 'aura_duration_ms', None, shown.text,
                       note_rule(f'read {shown.kind} (live aura actually applied by the cast)', note))
                cast_wanted = True
            return
        foreign, unmeasurable = foreign_effect(records, rank_id, shown, disabled_effects)
        if foreign:
            label = f'{rank_id} effect_value {foreign["effect_spell"]}e{foreign["effect"]} #{ordinal}'
            token = (foreign['effect_spell'], foreign['effect'])
            if token in removed:
                expect(label, 'effect_value', None, shown.text, note_rule(UNMEASURABLE + REMOVED_VALUE, note), foreign)
                return
            periodic = periodic_reason(records, rank_id, caster, shown, token, ordinal)
            if token in per_tick_totals and not periodic.startswith(OVER_TICKS_REASON):
                raise ValueError(f'{PER_TICK_FOREIGN_TOTALS} lists spell {token[0]} effect {token[1]}, but '
                                 f'{rank_id} token #{ordinal} {shown.text} is no total over its ticks')
            if token in per_tick_totals:
                ticks = per_tick_ticks(records, *token)
                measured.extend(effect_measurements(label, *token))
                expect(label, 'effect_value', None, shown.text,
                       note_rule(f'read {shown.kind} per tick: the total over the {ticks:g} ticks of spell {token[0]} '
                                 f'effect {token[1]} divided by its tick count', note),
                       {**foreign, PER_TICK_TICKS: ticks})
                sample_rolled(label, ordinal, shown.text, *token)
                return
            if token in tick_products:
                ticks_spell, ticks_effect = tick_products[token]
                if periodic or not names_tick_count(shown.text, *token, ticks_spell, ticks_effect):
                    raise ValueError(f'{PER_TICK_COUNT_PRODUCTS} lists spell {token[0]} effect {token[1]}, but '
                                     f'{rank_id} token #{ordinal} {shown.text} is no product of its points and the '
                                     f'tick count of spell {ticks_spell} effect {ticks_effect}')
                ticks = per_tick_ticks(records, ticks_spell, ticks_effect)
                measured.extend(effect_measurements(label, *token))
                expect(label, 'effect_value', None, shown.text,
                       note_rule(f'read {shown.kind} per tick: the points of spell {token[0]} effect {token[1]} times '
                                 f'the {ticks:g} ticks of spell {ticks_spell} effect {ticks_effect}, the token '
                                 f'divided by that tick count', note),
                       {**foreign, PER_TICK_TICKS: ticks})
                sample_rolled(label, ordinal, shown.text, *token)
                return
            if periodic.startswith(OVER_TICKS_REASON):
                periodic_totals.append({'label': label, 'effect': foreign['effect'], **foreign})
                return
            if periodic:
                expect(label, 'effect_value', None, shown.text, note_rule(UNMEASURABLE + periodic, note), foreign)
                return
            measured.extend(effect_measurements(label, foreign['effect_spell'], foreign['effect']))
            expect(label, 'effect_value', None, shown.text, note_rule(f'read {shown.kind}', note), foreign)
            sample_rolled(label, ordinal, shown.text, foreign['effect_spell'], foreign['effect'])
            return
        if unmeasurable:
            expect(f'{rank_id} effect_value #{ordinal}', 'effect_value', None, shown.text,
                   note_rule(UNMEASURABLE + unmeasurable, note))
            return
        own_duration = OWN_DURATION.fullmatch(shown.text)
        aura_effect = first_aura_effect(facts, removed_effects)
        if shown.kind == 'duration_ms' and own_duration and own_duration.group(1) in ('', str(rank_id)):
            if shown.value == PERMANENT_DURATION_MS:
                label = f'{rank_id} spell_duration {rank_id} #{ordinal}'
                measured.append(measurement(label, CASTER, 'spell_duration_ms', spell=rank_id))
                expect(label, 'spell_duration', None, shown.text, note_rule('read permanent duration', note),
                       {'effect_spell': rank_id})
                return
            label = f'{rank_id} aura_duration_ms #{ordinal}'
            if facts.passive or aura_effect is None:
                expect(label, 'aura_duration_ms', None, shown.text,
                       note_rule(UNMEASURABLE + 'the spell is passive or applies no aura', note))
            elif facts.cast_time_ms:
                expect(label, 'aura_duration_ms', None, shown.text,
                       note_rule(UNMEASURABLE + 'the remaining duration of a cast-time spell is read after its '
                                 'cast', note))
            elif summon_gap(aura_effect, 'aura_duration_ms'):
                expect(label, 'aura_duration_ms', None, shown.text,
                       note_rule(UNMEASURABLE + summon_gap(aura_effect, 'aura_duration_ms'), note))
            else:
                after_cast.append(aura_measurement(label, 'aura_duration_ms', aura_effect))
                read = (f'read {shown.kind} as the maximum duration on the owned {summon_carrier["entry"]}'
                        if carried_by_summon(aura_effect) else f'read {shown.kind}')
                expect(label, 'aura_duration_ms', None, shown.text, note_rule(read, note))
                cast_wanted = True
            return
        reason = f'{shown.kind} token without a no-combat metric'
        if shown.kind == 'chance_pct':
            reason += (f' (see the "{rank_id} proc_rate" trial-based verdict, if one exists, for the real '
                       'measurement)')
        expect(f'{rank_id} effect_value #{ordinal}', 'effect_value', effect, shown.text,
               note_rule(UNMEASURABLE + reason, note))

    for ordinal, shown in enumerate(readout.values):
        handle_shown(ordinal, shown, conditional_note if id(shown) in conditional_extra_ids else '')
    unread = sorted(set(read_effects) - read_tokens)
    if unread:
        raise ValueError(f'{VALUE_READ_EFFECTS_KEY}: {rank_id} shows no readable token of {[list(t) for t in unread]}')
    stale = sorted(set(literal_ticks) - literal_effects)
    if stale:
        raise ValueError(f'{PER_TICK_LITERAL_TOTALS}: {rank_id} shows no token of its own effects {stale}')
    for ordinal, entry in enumerate(readout.unreadable, start=len(readout.values)):
        label = f'{rank_id} effect_value #{ordinal}'
        if first_effect is not None:
            measured.append(effect_measurement(label, first_effect))
        if EXT_NOTE.fullmatch(entry):
            expect(label, 'effect_value', None, entry, GENERIC + f'client extension note, never a number: {entry}')
        else:
            expect(label, 'effect_value', None, entry, UNREADABLE + entry)
    if not readout.values and not readout.unreadable:
        label = f'{rank_id} effect_value #0'
        if first_effect is not None:
            measured.append(effect_measurement(label, first_effect))
        expect(label, 'effect_value', None, '',
               GENERIC + 'tooltip has no $ token to check (prose-only effect; see README "Tooltip reading")')

    cast_steps: list[dict] = []
    percent_cost_checked = False
    if not facts.passive:
        label = f'{rank_id} power_cost'
        measured.append(measurement(label, CASTER, 'spell_power_cost', spell=rank_id))
        power_cost = power_cost_expectation(label, spell.spell_id, rank_id, facts,
                                            base_mana, base_health, base_energy)
        expectations.append(power_cost)
        percent_cost_checked = (not facts.mana_cost_per_level and bool(facts.mana_cost_percentage)
                                and not power_cost.rule.startswith(UNREADABLE))
        if facts.recast_ms > 0:
            label = f'{rank_id} cooldown_ms'
            cooldown_read = measurement(label, CASTER, 'cooldown_ms', spell=rank_id)
            rule = 'max(RecoveryTime, CategoryRecoveryTime)'
            if cooldown_starts_on_aura_removal(records, rank_id, facts):
                after_removal.extend([{'action': 'cancel_aura', 'actor': CASTER, 'spell': rank_id}, cooldown_read])
                rule += COOLDOWN_ON_EVENT_RULE
            else:
                after_cast.append(cooldown_read)
            expect(label, 'cooldown_ms', None, str(facts.recast_ms), rule)
            cast_wanted = True
    target_aura_steps = value_target_auras(class_file, rank_id)
    if target_aura_steps and not cast_wanted:
        raise ValueError(f'{VALUE_REAGENTS_KEY} target_auras for {rank_id} requires a cast, but no cast is generated')
    settle_ms = value_settle_ms(class_file, rank_id)
    if settle_ms and not cast_wanted:
        raise ValueError(f'{VALUE_REAGENTS_KEY} {VALUE_SETTLE_KEY} for {rank_id} requires a cast, '
                         'but no cast is generated')
    cast_time_override = value_cast_time_ms(class_file, rank_id)
    if cast_time_override is not None and (not cast_wanted or not facts.cast_time_ms):
        raise ValueError(f'{VALUE_REAGENTS_KEY} {VALUE_CAST_TIME_KEY} for {rank_id} requires a cast with a non-zero '
                         'DBC cast time')
    if cast_wanted:
        cost = cast_power_cost(facts, base_energy)
        cast = {'action': 'cast', 'actor': CASTER, 'spell': rank_id}
        if is_hostile(facts):
            if cost > 0:
                cast_steps.extend(pay_power_steps(facts.power_type, cost))
            cast['target'] = TARGET
            cast_steps += required_target_health_steps(facts)
        elif targets_resurrect(facts):
            if cost > 0:
                cast_steps.extend(pay_power_steps(facts.power_type, cost))
            cast_steps.append({'action': 'die', 'actor': ALLY})
            cast['target'] = ALLY
        elif ally_cast is not None:
            if targets_raid(facts):
                cast_steps.append({'action': 'group', 'actor': CASTER, 'target': ALLY})
            cast_steps += ally_setup_steps(records, ally_cast)
            if cost > 0:
                cast_steps.extend(pay_power_steps(facts.power_type, cost))
            cast['target'] = ALLY
        elif cost > 0:
            cast_steps.extend(pay_power_steps(facts.power_type, cost))
        cast_steps += required_aura_steps(facts) + cast_aura_steps(class_file, rank_id) + target_aura_steps
        for item_id, count in reagent_items:
            cast_steps.append({'action': 'add_item', 'actor': CASTER, 'item': item_id, 'count': count})
        if destination_unit is not None:
            cast['destination_unit'] = destination_unit
        if summon_reads:
            cast_steps += summon_aura_setup_steps(records, summon_carrier)
        cast_steps.append(cast)
        if facts.cast_time_ms:
            cast_ms = cast_time_override if cast_time_override is not None else facts.cast_time_ms
            cast_steps.append({'action': 'wait', 'label': CAST_WAIT_LABEL,
                               'ms': cast_ms + CAST_MARGIN_MS})
        use_min_range = honour_min_range(class_file)
        wait_at_dummy = missile_wait_at_dummy(class_file) and any(
            step.get('metric', '').startswith('aura_') or step.get('metric') in SUMMON_AURA_METRICS.values()
            for step in after_cast)
        distance = (target_distance_override if target_distance_override is not None
                    else cast_distance(records, rank_id, use_min_range))
        force_wait = wait_at_dummy or destination_unit == TARGET or missile_wait_at_melee_distance(class_file)
        travel_ms = (missile_wait_ms(records, rank_id, distance, force=force_wait)
                     if is_hostile(facts) or destination_unit == TARGET else 0)
        if travel_ms:
            cast_steps.append({'action': 'wait', 'label': MISSILE_WAIT_LABEL, 'ms': travel_ms})
        cast_steps += area_aura_settle_steps(records, facts, rank_id, settle_ms)
        cast_steps.append(measurement(f'{rank_id} cast_failure', CASTER, 'cast_failure', spell=rank_id))
        if any(step.get('metric', '').startswith('aura_') or step.get('metric') in SUMMON_AURA_METRICS.values()
               for step in after_cast):
            effect = first_aura_effect(facts) or 0
            cast_steps.append(aura_measurement(f'{rank_id} aura_present', 'aura', effect))

    for aura in class_file.get('known_auras', []):
        expectations.append(Expectation(
            known_aura_label(aura), 'known_aura', aura, aura, None, str(aura), 'reference profile aura'))
    learn = (base_steps(class_file) + healing_power_steps(class_file)
             + max_mana_steps(shown.text for shown in readout.values)
             + bonus_healing_steps(class_file, [shown.text for shown in readout.values])
             + block_value_steps(class_file, spell.spell_id)
            + [{'action': 'learn', 'actor': CASTER, 'spell': rank_id}]
            + [{'action': 'learn', 'actor': CASTER, 'spell': gating} for gating in sorted(known_spells)]
            + [{'action': 'learn', 'actor': CASTER, 'spell': setup} for setup in ally_cast or ()])
    budget = min(MAX_SCENARIO_STEPS - len(learn) - len(measured) - len(cast_steps) - len(after_cast)
                 - len(after_removal) - len(ally_grant_proofs), READ_BUDGET_MS // READ_STEP_MS)
    sampled, samples = sampled_reads(measured, rolled, budget)
    expectations = [replace(item, model={**(item.model or {}), 'samples': samples[item.label]})
                    if item.check == 'effect_value' and item.label in samples else item for item in expectations]
    percent_contract = (PERCENT_ENERGY_COST_CONTRACT if percent_cost_checked and facts.power_type == ENERGY
                        else PERCENT_POWER_COST_CONTRACT if percent_cost_checked else '')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spell.name} {rank_id}',
        'contract': ('No-combat check of the effect values, cost, cooldown and aura of one rank against its tooltip.'
                     + percent_contract),
        'players': [player_fixture(class_file)],
        'steps': learn + sampled + cast_steps + after_cast + after_removal + ally_grant_proofs}
    summon_target = summon_reads and is_hostile(facts_of(records, summon_carrier['summon']))
    if (is_hostile(facts) or destination_unit == TARGET or summon_target or target_aura_steps) and cast_wanted:
        placed = (rank_id if is_hostile(facts) or destination_unit == TARGET or target_aura_steps
                  else summon_carrier['summon'])
        distance = (target_distance_override if target_distance_override is not None
                    else cast_distance(records, placed, honour_min_range(class_file)))
        scenario['creatures'] = [{'id': TARGET, 'owner': CASTER,
                                  'entry': target_entry_override if target_entry_override is not None else DUMMY_ENTRY,
                                  'level': class_file['level'], 'health': DUMMY_HEALTH, 'distance': distance}]
    if (targets_resurrect(facts) or needs_ally_target or ally_cast is not None) and cast_wanted:
        scenario['players'].append({**player_fixture(class_file), 'id': ALLY})
    location_override = value_location_override(class_file, rank_id)
    if location_override is not None:
        scenario['location'] = location_override
    return scenario, expectations, periodic_totals
