from dataclasses import dataclass, replace
import math
import re
from statistics import NormalDist
from typing import Sequence

from hits import (DRAIN_MS, EXCLUDED_OUTCOME_MARGIN, MAIN_HAND, PART_BUDGET_MS, UNMODELLED, Z_99, Unmodelled,
                  base_mana_steps, cast_steps, creature_fixture, records_of, reference_caster, scenario_shell, timed,
                  weapon_profile)
from proc_stacks import (STACK_EVENTS, baseline_casts_step, baseline_model as stack_baseline_model, counts_stacks,
                         drain_steps as stack_drain_steps, drained_label, read_label, read_step, rule as stack_rule,
                         stack_model)
import proc_target_state
from proc_critical import (EXCLUSIONS as CRITICAL_EXCLUSIONS, KEY as CRITICAL_KEY, control_model, control_steps,
                           critical_fields, critical_rating, excluded_spells, exclusion_model, exclusion_steps,
                           forced_player, rule as critical_rule)
from profile import (CASTER, EQUIPMENT_SLOT_MAIN_HAND, INVTYPE_WEAPON, INVTYPE_WEAPON_MAIN_HAND, SETTLE_MS,
                     measurement, player_fixture, weapon_set_spells)
from tooltip import read_tooltip
from values import (ALLY, CAST_MARGIN_MS, CHARGE_OFFSET_YD, DUMMY_DISTANCE, EFFECTS, READ_STEP_MS, TARGET, Expectation,
                    RankFacts, armed_for, facts_of, is_hostile, targets_ally)

PROC_CHECK = 'proc_rate'
PROC_ENERGIZE_CHECK = 'proc_energize_amount'
AMBIGUOUS_TOOLTIP = 'ambiguous_tooltip: '
ENTRY_STATUSES = {'ambiguous_tooltip': AMBIGUOUS_TOOLTIP, 'unmodelled': UNMODELLED}
RATE_HALF_WIDTH = 0.025
BAND_RELATIVE = 0.05
BAND_POINTS = 0.02
CHANCE_KIND = 'chance_pct'
LITERAL_CHANCE = re.compile(r'(?P<points>\d+(?:\.\d+)?)%')
ADD_FLAT_MODIFIER = 107
ADD_PCT_MODIFIER = 108
SPELLMOD_CHANCE_OF_SUCCESS = 18
SPELL_AURA_DUMMY = 4
DUMMY_POINTS_KEYS = frozenset({'spell', 'points_spell', 'effect', 'while_held'})
SPELLMOD_MAX_AURA_STACKS = 31
PER_STACK_CHANCE = 'per_stack_chance'
PER_STACK_MODE = 'mode'
PERCENT_OF_BASE = 'percent_of_base'
PER_STACK_POINTS_KEYS = frozenset({'token', 'aura', 'added', 'source'})
PER_STACK_PERCENT_KEYS = frozenset({PER_STACK_MODE, 'aura', 'effect', 'added', 'source'})
EVENT_MINION = 'event_minion'
MINION_LIFETIME = 'minion_lifetime_ms'
MINION_LIFETIME_SOURCE = 'minion_lifetime_source'
MINION_LIFETIME_MARGIN_MS = 5000
PERCENT_KIND = 'percent'
ATTACK = 'attack'
CAST = 'cast'
MINION = 'minion'
TAKEN_HIT = 'taken_hit'
TAKEN_HIT_STRIKER = 'striker'
TAKEN_HIT_MIN_INTERVAL_MS = 500
TAKEN_HIT_BLOCK_GUARDS = 'taken_hit_block_guards'
FIERCE_BLOW = 975011
MINION_PROC_TRIALS = frozenset({'pet_melee_crits', 'owned_creature_damage_count'})
MINION_BASELINE_ATTEMPTS = 20
BASELINE_MISS_RISK = 0.01
CAST_COUNT = 'spell_cast_count'
MELEE_EVENTS = 'melee_attack_count'
MINION_PROC_COUNT = 'owned_creature_spell_proc_count'
MINION_TOTAL_CASTS = 'owned_creature_total_cast_count'
ENERGIZE_EVENTS = 'spell_energize_count'
EVENT_METRICS = frozenset({CAST_COUNT, 'spell_damage_count', MELEE_EVENTS, MINION_PROC_COUNT, ENERGIZE_EVENTS})
SUMMON_EVENTS = 'owned_creature_summon_count'
CHARGES = 'spell_charges'
CHARGE_SPEND = 'charge_spend'
SELF = 'self'
TRIGGER_TARGETS = frozenset({TARGET, ALLY, SELF})
PERIODIC_DAMAGE_AURA = 3
PERIODIC_LEECH_AURA = 53
TICKS_PER_ATTEMPT = 2
TRIGGERING_HITS = 'triggering hits only'
EXTRA_ATTACKS = 'extra_attacks'
MINUS_EVENTS_FACTOR = 'minus_events_factor'
SPELL_EFFECT_ADD_EXTRA_ATTACKS = 19
TRIGGER_SPELLS = 'trigger_spells'
TRIGGER_SPELLS_SOURCE = 'trigger_spells_source'
LANDED_HIT_METRIC = 'spell_damage_count'
TRIGGER_LANDS_NO_HIT = 'trigger_lands_no_hit'
CODE_LINE = re.compile(r'\b\w+\.(?:cpp|h):\d+')
WILSON_RULE = f'Wilson {Z_99:g} (99%) interval of the proc rate holds the tooltip chance'
PER_TRIGGER = 'most_procs_per_trigger'
PER_TRIGGER_SOURCE = 'most_procs_per_trigger_source'
PER_TRIGGER_RULE = ('each auto attack is its own trigger, read before and after; only triggers with exactly one landed '
                    'main-hand hit count, and a trigger with more procs than the stated limit is an alert')
TRIGGER_ACTIONS = 3
DELTA_CHECK = 'proc_rate_delta'
DELTA_SANITY_FACTOR = 3
DELTA_RULE = (f'two-proportion z >= {Z_99:g} (one-sided, 99%) that the with-aura rate exceeds the baseline rate, '
             f'and the measured chance (with-rate / baseline-rate - 1) is between 0 and {DELTA_SANITY_FACTOR:g}x '
             'the tooltip chance; proves the chance is positive and roughly the right order of magnitude, not a '
             'tight match (see README \'Nested proc rate\')')

BASE_MANA_PER_ATTEMPT = 'base_mana_per_attempt'
CONTROL_WEAPON = 'control_weapon'
INVTYPE_TWO_HAND_WEAPON = 17
ONE_HAND_INVENTORY_TYPES = (INVTYPE_WEAPON, INVTYPE_WEAPON_MAIN_HAND)
DUMMY_DISTANCE_FIELD = 'dummy_distance'
MAX_DUMMY_DISTANCE_YD = 100
RESIDUAL_TARGET = 'residual_target'
MIN_DETECTABLE = 'min_detectable'
SIZED_ATTEMPTS = 'sized_attempts'
EVENTS_BASELINE = 'events_baseline_per_attempt'
CHANCE_REDUCTION = 'chance_reduction'
STRIKER_SPELL_TRIALS = 'striker_spell_trials'
UNBLOCKED_DAMAGE = 'unblocked_damage_count'
ABSORB_AURAS = (69, 97)
PRESENCE_READ = 'presence_read'
TRIAL_FIELD = 'trial'
EFFECTIVE_HEAL = 'effective_heal'
HEAL_POOL = 2000000000
HEAL_COUNT = 'spell_heal_count'
TARGET_UNIT_TARGET_CHAINHEAL_ALLY = 45
CAST_SELF_BUFF = 'cast_self_buff'
CAST_SELF_BUFF_POWER = 'cast_self_buff_power'
VOLLEY_ICD = 'volley_icd'
VOLLEY_KEYS = frozenset({'strikes', 'volleys', 'inside_ms', 'logged_trials'})
VOLLEY_RESIDUAL = 1e-3
VOLLEY_LABEL = 'volley'
RESTORE_CHARGES = 'restore_charges'


@dataclass(frozen=True)
class ProcPlan:
    chance_pct: float
    needed: int
    scheduled: int
    attempt_ms: int
    parts: int
    per_part: int


def rate_band(p: float) -> float:
    return max(BAND_RELATIVE * p, BAND_POINTS)


def certain_trials(z: float) -> int:
    band = rate_band(1.0)
    return math.ceil(z ** 2 * (1 - band) / band)


def band_trials_needed(p: float) -> int:
    if p >= 1:
        return certain_trials(Z_99)
    return math.ceil(Z_99 ** 2 * p * (1 - p) / (rate_band(p) / 2) ** 2)


def trials_needed(p: float) -> int:
    if not 0 < p < 1:
        raise ValueError(f'A proc chance of {p} has no rate to measure')
    return math.ceil(Z_99 ** 2 * p * (1 - p) / RATE_HALF_WIDTH ** 2)


def wilson_interval(events: float, trials: float, z: float = Z_99) -> tuple[float, float]:
    if trials <= 0 or not 0 <= events <= trials:
        raise ValueError(f'{events} procs in {trials} trials have no rate')
    z2 = z ** 2
    centre = (events + z2 / 2) / (trials + z2)
    half = z / (trials + z2) * math.sqrt(events * (trials - events) / trials + z2 / 4)
    return centre - half, centre + half


def residual_z(target: float) -> float:
    return NormalDist().inv_cdf(1 - target / 4)


def residual_sizing(entry: dict, chance_pct: float) -> dict | None:
    if RESIDUAL_TARGET not in entry and MIN_DETECTABLE not in entry:
        return None
    aura, target, detectable = entry['aura'], entry.get(RESIDUAL_TARGET), entry.get(MIN_DETECTABLE)
    if not entry.get('band') or isinstance(target, bool) or not isinstance(target, (int, float)) \
            or not 0 < target < 1 or isinstance(detectable, bool) or not isinstance(detectable, (int, float)):
        raise ValueError(f'Proc {aura} {RESIDUAL_TARGET} is a per-pair probability in (0, 1) with a '
                         f'{MIN_DETECTABLE} in percentage points, on a banded entry')
    p, band, shift = chance_pct / 100, rate_band(chance_pct / 100), detectable / 100
    if shift < band - 1e-12:
        raise ValueError(f'Proc {aura} {MIN_DETECTABLE} {detectable:g} points lies inside the band of '
                         f'{band * 100:g} points (D-198)')
    room = (shift - band) / 2
    z = residual_z(target)
    if room <= 0:
        raise ValueError(f'Proc {aura} is under-sized: {MIN_DETECTABLE} {detectable:g} points equals the band, so '
                         f'no trial count leaves room for an interval')
    trials = certain_trials(z) if p >= 1 else math.ceil(z ** 2 * p * (1 - p) / room ** 2)
    return {'target': float(target), 'z': z, 'confidence': 1 - target / 2, 'min_detectable': shift,
            'trials': trials, 'attempts': math.ceil(trials * EXCLUDED_OUTCOME_MARGIN)}


def residual_probabilities(residual: dict, chance: float, trials: float) -> tuple[float, float]:
    normal, band, z, shift = NormalDist(), rate_band(chance), residual['z'], residual['min_detectable']

    def spread(rate: float) -> float:
        return math.sqrt(max(rate * (1 - rate), 0.0) / trials)

    room = band - z * spread(chance)
    false_alert = 2 * normal.cdf(-room / spread(chance)) if spread(chance) > 0 else 0.0
    passes = [normal.cdf((room - shift) / spread(rate)) if spread(rate) > 0 else float(shift <= room)
              for rate in (chance + shift, chance - shift) if 0 <= rate <= 1]
    return 1 - max(passes, default=0.0), min(1.0, 2 * false_alert)


def residual_note(residual: dict, chance: float, trials: float) -> str:
    rejected, false_alert = residual_probabilities(residual, chance, trials)
    return (f'; residual_target {residual["target"]:g} per pair: Wilson confidence {residual["confidence"]:g} per run '
            f'(z {residual["z"]:.3f}), {trials:g} trials (at least {residual["trials"]}); a deviation of '
            f'{residual["min_detectable"] * 100:g} points from the chance rejected with probability >= '
            f'{rejected:.6f}; false alert at the chance <= {false_alert:.2e} per pair (normal approximation, Wilson '
            f'coverage nominal)')


def proc_label(aura: int, proc_spell: int | None = None, trigger: int | str | None = None) -> str:
    label = f'{aura} proc_rate' if proc_spell is None else f'{aura} proc_rate {proc_spell}'
    return label if trigger is None else f'{label} {trigger}'


def proc_measurements(aura: int) -> dict[str, str]:
    return {part: f'{aura} proc {part}' for part in ('trials', 'events', 'attempts', 'aura')}


def baseline_attempts(chance_pct: float) -> int:
    if chance_pct >= 100:
        return MINION_BASELINE_ATTEMPTS
    return max(MINION_BASELINE_ATTEMPTS, math.ceil(math.log(BASELINE_MISS_RISK) / math.log(1 - chance_pct / 100)))


def cast_baseline_steps(class_file: dict, entry: dict, plan: ProcPlan) -> list[dict]:
    if entry['trigger']['action'] != CAST:
        raise ValueError(f'Proc {entry["aura"]} has a baseline without a minion or cast trigger')
    labels = baseline_labels(entry['aura'])
    held = replace(plan, per_part=baseline_attempts(plan.chance_pct))
    return ([{'action': 'learn', 'actor': CASTER, 'spell': trigger_spell(entry)}] + cast_attempts(class_file, entry, held)
            + [{'action': 'wait', 'label': 'baseline drain', 'ms': DRAIN_MS}, trials_step(entry, labels['trials']),
               {**event_steps(entry)[0], 'label': labels['events']}])


def control_weapon(class_file: dict, entry: dict) -> dict | None:
    name = entry.get(CONTROL_WEAPON)
    if name is None:
        return None
    aura = entry['aura']
    if entry['trigger']['action'] != ATTACK or per_trigger_limit(entry) is not None or trial_hand(entry) != MAIN_HAND:
        raise ValueError(f'Proc {aura} sets {CONTROL_WEAPON}, which needs a main-hand attack trigger')
    if entry.get('baseline') or entry.get('extra_event_terms') or entry.get('trial_readings') \
            or counts_charges(entry):
        raise ValueError(f'Proc {aura} sets {CONTROL_WEAPON} with a baseline, extra event terms, trial readings or '
                         f'charges, which its control arm does not count')
    sets = class_file.get('weapon_sets', {})
    control = sets.get(name, {}).get('main_hand') if isinstance(name, str) else None
    if control is None:
        raise ValueError(f'Proc {aura} {CONTROL_WEAPON} {name!r} is not a weapon set of the class file with a '
                         f'main hand')
    treatment = sets.get(class_file.get('weapon_set'), {}).get('main_hand') or {}
    if treatment.get('inventory_type') != INVTYPE_TWO_HAND_WEAPON:
        raise ValueError(f'Proc {aura} sets {CONTROL_WEAPON}, but its own weapon set '
                         f'{class_file.get("weapon_set")!r} holds no two-handed main hand')
    if control.get('inventory_type') not in ONE_HAND_INVENTORY_TYPES:
        raise ValueError(f'Proc {aura} {CONTROL_WEAPON} {name!r} holds no one-handed main hand')
    own = class_file.get('weapon_set')
    unlearned = set(weapon_set_spells(class_file, name)) - set(weapon_set_spells(class_file, own))
    if unlearned:
        raise ValueError(f'Proc {aura} {CONTROL_WEAPON} {name!r} needs the weapon set spells {sorted(unlearned)}, '
                         f'which its own weapon set {own!r} does not learn')
    return control


def control_swings(chance_pct: float) -> int:
    return math.ceil(baseline_attempts(chance_pct) * EXCLUDED_OUTCOME_MARGIN)


def control_weapon_ms(class_file: dict, entry: dict, chance_pct: float) -> int:
    control = control_weapon(class_file, entry)
    return control_swings(chance_pct) * control['speed_ms'] + DRAIN_MS if control else 0


def control_weapon_steps(class_file: dict, entry: dict, plan: ProcPlan) -> list[dict]:
    control = control_weapon(class_file, entry)
    treatment = class_file['weapon_sets'][class_file['weapon_set']]['main_hand']
    labels = baseline_labels(entry['aura'])
    return [{'action': 'add_item', 'actor': CASTER, 'item': control['item']},
            {'action': 'equip', 'actor': CASTER, 'item': control['item'], 'slot': EQUIPMENT_SLOT_MAIN_HAND},
            {'action': 'attack', 'actor': CASTER, 'target': TARGET},
            {'action': 'wait', 'label': 'control swings',
             'ms': control_swings(plan.chance_pct) * control['speed_ms']},
            {'action': 'stop_attack', 'actor': CASTER},
            {'action': 'wait', 'label': 'control drain', 'ms': DRAIN_MS},
            measurement(labels['trials'], CASTER, 'melee_damage_count', hand=MAIN_HAND),
            {**event_steps(entry)[0], 'label': labels['events']},
            {'action': 'equip', 'actor': CASTER, 'item': treatment['item'], 'slot': EQUIPMENT_SLOT_MAIN_HAND}]


def excluded_trial_labels(entry: dict) -> list[str]:
    return [f'{entry["aura"]} proc trials excluded {spell}' for spell in entry.get('trial_excluded_spells', [])]


def excluded_trial_steps(entry: dict) -> list[dict]:
    if entry.get('trial_excluded_spells') and minion_entry(entry) is None:
        raise ValueError(f'Proc {entry["aura"]} excludes trial spells without a minion trigger')
    return [measurement(label, CASTER, 'spell_damage_count', spell=spell, entry=minion_entry(entry))
            for label, spell in zip(excluded_trial_labels(entry), entry.get('trial_excluded_spells', []))]


def baseline_labels(aura: int) -> dict[str, str]:
    return {'trials': f'{aura} proc baseline trials', 'events': f'{aura} proc baseline events'}


def minion_baseline_steps(class_file: dict, entry: dict, plan: ProcPlan) -> list[dict]:
    from triggers import minion_attempt_steps
    labels = baseline_labels(entry['aura'])
    creature = entry['trigger']['entry']
    events = event_steps(entry)[0]
    return (minion_attempt_steps(entry, baseline_attempts(plan.chance_pct) * plan.attempt_ms, 'baseline ')
            + [{'action': 'wait', 'label': 'baseline drain', 'ms': DRAIN_MS},
               measurement(labels['trials'], CASTER, entry['trial_metric'], entry=creature),
               {**events, 'label': labels['events']}])


def cast_baseline_steps(class_file: dict, entry: dict, plan: ProcPlan) -> list[dict]:
    labels = baseline_labels(entry['aura'])
    spell, target = trigger_spell(entry), trigger_target(entry)
    facts = facts_of(records_of(class_file), spell)
    stacks = counts_stacks(entry)
    events = [baseline_casts_step(entry)] if stacks else [{**event_steps(entry)[0], 'label': labels['events']}]
    casts = [aimed(step, target) for attempt in range(1, stream_baseline_attempts(entry, plan.chance_pct) + 1)
             for step in attempt_power_steps(class_file, entry, facts)
             + cast_steps(facts, spell, cast_target(entry), plan.attempt_ms, 1, attempt_fixtures(entry))
             + ([read_step(entry, read_label(entry['aura'], attempt, True))] if stacks else [])]
    drain = {'action': 'wait', 'label': 'baseline drain', 'ms': DRAIN_MS}
    return ([{'action': 'learn', 'actor': CASTER, 'spell': spell}] + casts
            + (stack_drain_steps(entry, drain, True) if stacks else [drain])
            + [{**trials_step(entry, labels['trials'])}]
            + events
            + [spell_count_step(baseline_trigger_label(entry['aura'], term['spell']), term['metric'], term['spell'])
               for term in trigger_spell_terms(entry)])


def same_roll(entry: dict, other: dict) -> bool:
    from proc_avoided import blocks, is_avoided, learned
    return other['aura'] == entry['aura'] and chance_modifiers(other) == chance_modifiers(entry) \
        and per_stack_held(other) == per_stack_held(entry) \
        and is_avoided(other) == is_avoided(entry) \
        and (not is_avoided(entry) or learned(other) == learned(entry) and blocks(other) == blocks(entry)) \
        and taken_hit_blocks(other) == taken_hit_blocks(entry) \
        and (other.get(VOLLEY_ICD) is None) == (entry.get(VOLLEY_ICD) is None)


def shares_aura(class_file: dict, entry: dict) -> bool:
    return sum(1 for other in class_file.get('procs', []) if same_roll(entry, other)) > 1


def shares_proc_spell(class_file: dict, entry: dict) -> bool:
    if 'proc_spell' not in entry:
        return False
    return sum(1 for other in class_file.get('procs', [])
              if same_roll(entry, other) and other.get('proc_spell') == entry['proc_spell']) > 1


def dummy_points_item(item) -> bool:
    return isinstance(item, dict) and set(item) == DUMMY_POINTS_KEYS \
        and all(type(item[key]) is int and item[key] > 0 for key in ('spell', 'points_spell', 'while_held')) \
        and type(item['effect']) is int and item['effect'] in EFFECTS


def chance_modifier_item(item) -> bool:
    if isinstance(item, dict):
        return dummy_points_item(item)
    if not isinstance(item, list | tuple):
        return False
    if len(item) == 2:
        return isinstance(item[0], int) and isinstance(item[1], str)
    return len(item) == 3 and all(type(part) is int and part > 0 for part in item[:2]) \
        and type(item[2]) is int and item[2] in EFFECTS


def chance_modifier(item) -> tuple[int, str | tuple[int, ...]]:
    if isinstance(item, dict):
        return item['spell'], (item['points_spell'], item['effect'], item['while_held'])
    return (item[0], item[1]) if len(item) == 2 else (item[0], (item[1], item[2]))


def chance_modifiers(entry: dict) -> tuple[tuple[int, str | tuple[int, ...]], ...]:
    raw = entry.get('chance_modifiers', ())
    if not isinstance(raw, list | tuple) or not all(chance_modifier_item(item) for item in raw):
        raise ValueError(f'Proc {entry["aura"]} chance_modifiers must list [spell, tooltip token] pairs, [held or '
                         f'learned spell, points spell, effect index] triples or {{spell, points_spell, effect, '
                         f'while_held}} dummy points')
    return tuple(chance_modifier(item) for item in raw)


def token_modifiers(entry: dict) -> tuple[tuple[int, str], ...]:
    return tuple((spell, source) for spell, source in chance_modifiers(entry) if isinstance(source, str))


def held_modifier_stacks(entry: dict, spell: int) -> int | None:
    return next((aura['stacks'] for aura in entry.get('attempt_auras', [])
                 if aura['spell'] == spell and 'target' not in aura), None)


def learned_modifiers(entry: dict) -> list[int]:
    return [spell for spell, source in chance_modifiers(entry)
            if isinstance(source, str) or held_modifier_stacks(entry, spell) is None]


def dbc_modifier_points(class_file: dict, entry: dict, spell: int, points_spell: int, effect: int,
                        while_held: int | None = None) -> dict:
    from hits import effect_points
    records = records_of(class_file)
    where = f'Proc {entry["aura"]} chance modifier {spell}: {points_spell} Effect[{effect}]'
    aura = records.field('Spell', points_spell, f'EffectApplyAuraName[{effect}]')
    modifier = records.field('Spell', points_spell, f'EffectMiscValue[{effect}]')
    if while_held is not None:
        if aura != SPELL_AURA_DUMMY:
            raise ValueError(f'{where} is aura {aura}, not the dummy aura {SPELL_AURA_DUMMY} the dummy points form '
                             f'reads')
        if held_modifier_stacks(entry, while_held) is None:
            raise ValueError(f'{where} counts while {while_held} is held, which needs a caster attempt_auras fixture '
                             f'of {while_held}')
    elif aura != ADD_FLAT_MODIFIER or modifier != SPELLMOD_CHANCE_OF_SUCCESS:
        raise ValueError(f'{where} is aura {aura} on modifier {modifier}, not a flat SPELLMOD_CHANCE_OF_SUCCESS '
                         f'modifier')
    if records.field('Spell', points_spell, f'EffectRealPointsPerLevel[{effect}]') \
            or records.field('Spell', points_spell, f'EffectDieSides[{effect}]') > 1:
        raise ValueError(f'{where} scales with level or rolls dice; its points are not one DBC value')
    stacks = held_modifier_stacks(entry, spell)
    limit = records.field('Spell', spell, 'StackAmount')
    if stacks is not None and (stacks < 1 or (limit and stacks > limit)):
        raise ValueError(f'{where}: the attempt aura holds {spell} at {stacks} stacks, not 1 to its StackAmount')
    points = effect_points(records, points_spell, effect, reference_caster(class_file).level)
    return {'spell': spell, 'points_spell': points_spell, 'effect': effect, 'stacks': stacks or 1,
            'held': stacks is not None, 'points': points * (stacks or 1),
            **({'while_held': while_held} if while_held is not None else {})}


def dbc_modifiers(class_file: dict, entry: dict) -> list[dict]:
    return [dbc_modifier_points(class_file, entry, spell, *source) for spell, source in chance_modifiers(entry)
            if not isinstance(source, str)]


def modifier_key(entry: dict) -> tuple:
    from proc_avoided import AVOIDED, BLOCKED, blocks, is_avoided, learned
    return tuple(part for spell, _ in chance_modifiers(entry) for part in ('with', spell)) \
        + ((AVOIDED,) if is_avoided(entry) else ()) \
        + ((BLOCKED,) if is_avoided(entry) and blocks(entry) or taken_hit_blocks(entry) else ()) \
        + (tuple(part for spell in learned(entry) for part in ('learn', spell)) if is_avoided(entry) else ()) \
        + (('held', per_stack_held(entry)) if per_stack_chance(entry) else ()) \
        + ((VOLLEY_LABEL,) if volley_icd(entry) else ())


def entry_proc_label(class_file: dict, entry: dict) -> str:
    trigger = trigger_key(entry) if shares_proc_spell(class_file, entry) else None
    label = (proc_label(entry['aura'], entry['proc_spell'], trigger) if shares_aura(class_file, entry)
             else proc_label(entry['aura']))
    return ' '.join((label, *map(str, modifier_key(entry))))


def modifier_shown(class_file: dict, entry: dict, spell: int, token: str) -> tuple[float, int, int]:
    records = records_of(class_file)
    caster = reference_caster(class_file)
    shown = next((value for value in read_tooltip(records.dbc, spell, caster).values
                  if value.text == token and value.kind == PERCENT_KIND), None)
    if shown is not None and shown.effect_index is not None:
        return shown.value, shown.effect_index, spell
    reference = re.fullmatch(rf'\${spell}s([1-3])', token)
    stated = next((value for value in read_tooltip(records.dbc, entry['aura'], caster).values
                   if value.text == token and value.kind == PERCENT_KIND), None) if reference else None
    if shown is None and stated is not None:
        return stated.value, int(reference[1]) - 1, entry['aura']
    raise ValueError(f'The tooltip of {spell} shows no percent token {token}')


def modifier_points(class_file: dict, entry: dict) -> float:
    records = records_of(class_file)
    points = float(sum(modifier['points'] for modifier in dbc_modifiers(class_file, entry)))
    for spell, token in token_modifiers(entry):
        value, effect, _ = modifier_shown(class_file, entry, spell, token)
        aura = records.field('Spell', spell, f'EffectApplyAuraName[{effect}]')
        modifier = records.field('Spell', spell, f'EffectMiscValue[{effect}]')
        if aura != ADD_FLAT_MODIFIER or modifier != SPELLMOD_CHANCE_OF_SUCCESS:
            raise ValueError(f'{token} of {spell} is effect {effect}, aura {aura} on modifier {modifier}, not a flat '
                             f'SPELLMOD_CHANCE_OF_SUCCESS modifier')
        points += value
    return points


def modifier_tooltips(class_file: dict, entry: dict) -> dict:
    shown = {str(spell): modifier_shown(class_file, entry, spell, token)[2] for spell, token in token_modifiers(entry)}
    borrowed = {spell: tooltip for spell, tooltip in shown.items() if tooltip != int(spell)}
    return {'chance_modifier_tooltips': borrowed} if borrowed else {}


def trigger_key(entry: dict) -> int | str:
    trigger = entry['trigger']
    return trigger['spell'] if trigger['action'] in (CAST, MINION) else trigger['action']


def chance_of(values: Sequence, token: str, kind: str = CHANCE_KIND) -> float | None:
    return next((value.value for value in values if value.kind == kind and value.text == token), None)


def applied_by(entry: dict) -> int | None:
    applied = entry.get('applied_by')
    if applied is None:
        return None
    if not isinstance(applied, dict) or set(applied) != {'spell', 'source'} or not isinstance(applied['spell'], int):
        raise ValueError(f'Proc {entry["aura"]} applied_by must name the spell whose cast grants it and the source')
    return applied['spell']


def reduces_chance(entry: dict) -> bool:
    if CHANCE_REDUCTION not in entry:
        return False
    if entry[CHANCE_REDUCTION] is not True:
        raise ValueError(f'Proc {entry["aura"]} {CHANCE_REDUCTION} is true or absent, not {entry[CHANCE_REDUCTION]!r}')
    if entry['trigger']['action'] != TAKEN_HIT or not entry.get('baseline') or applied_by(entry) is not None \
            or chance_modifiers(entry) or entry['event_metric'] not in EVENT_METRICS or counts_stacks(entry) \
            or entry.get('events_per_proc', 1) != 1:
        raise ValueError(f'Proc {entry["aura"]} sets {CHANCE_REDUCTION}, which needs a taken_hit trigger, a measured '
                         f'baseline arm, one counted event per proc and no applied_by or chance_modifiers')
    return True


def chance_source(entry: dict) -> tuple[int, str]:
    if reduces_chance(entry):
        return entry['aura'], PERCENT_KIND
    granted = applied_by(entry)
    if granted is None:
        return entry['aura'], CHANCE_KIND
    if entry['chance_token'] == f'${entry["aura"]}h':
        return granted, CHANCE_KIND
    if entry['chance_token'] != f'${entry["aura"]}s1':
        raise ValueError(f'Proc {entry["aura"]} applied by {granted} must show its chance as ${entry["aura"]}s1 or '
                         f'${entry["aura"]}h')
    return granted, PERCENT_KIND


def literal_chance(class_file: dict, entry: dict, shown: int) -> float | None:
    literal = LITERAL_CHANCE.fullmatch(entry['chance_token'])
    if literal is None:
        return None
    description = records_of(class_file).field('Spell', shown, 'Description[enUS]') or ''
    if not re.search(rf'(?<![\d.]){re.escape(entry["chance_token"])} chance', description):
        raise ValueError(f'The tooltip of {shown} shows no literal chance {entry["chance_token"]}')
    return float(literal.group('points'))


def proc_chance(class_file: dict, entry: dict) -> float:
    shown, kind = chance_source(entry)
    chance = literal_chance(class_file, entry, shown) if kind == CHANCE_KIND else None
    if chance is None:
        readout = read_tooltip(records_of(class_file).dbc, shown, reference_caster(class_file))
        chance = chance_of(readout.values, entry['chance_token'], kind)
    if chance is None:
        raise ValueError(f'The tooltip of {shown} shows no chance token {entry["chance_token"]}')
    if reduces_chance(entry):
        return event_chance(chance)
    chance = min(100.0, chance + modifier_points(class_file, entry)) if chance_modifiers(entry) else chance
    if percent_of_base(entry):
        chance = min(100.0, chance * (1 + per_stack_points(class_file, entry) * per_stack_count(class_file, entry)
                                      / 100))
    elif per_stack_chance(entry):
        chance = min(100.0, chance + per_stack_points(class_file, entry) * per_stack_count(class_file, entry))
    return chance


def per_stack_chance(entry: dict) -> dict | None:
    added = entry.get(PER_STACK_CHANCE)
    if added is None:
        return None
    where = f'Proc {entry["aura"]} {PER_STACK_CHANCE}'
    percent = isinstance(added, dict) and added.get(PER_STACK_MODE) is not None
    if percent and (set(added) != PER_STACK_PERCENT_KEYS or added[PER_STACK_MODE] != PERCENT_OF_BASE
                    or type(added['effect']) is not int or added['effect'] not in EFFECTS):
        raise ValueError(f'{where} in mode {PERCENT_OF_BASE!r} is {{"mode", "aura", "effect", "added", "source"}}: '
                         f'the stack aura, its percent SPELLMOD_CHANCE_OF_SUCCESS effect index, the whole stacks the '
                         f'trigger adds before the roll and where that count comes from')
    if not isinstance(added, dict) or (not percent and set(added) != PER_STACK_POINTS_KEYS) \
            or (not percent and (not isinstance(added['token'], str) or not added['token'].strip())) \
            or type(added['aura']) is not int or added['aura'] <= 0 \
            or type(added['added']) is not int or added['added'] < 0 \
            or not isinstance(added['source'], str) or not added['source'].strip():
        raise ValueError(f'{where} is {{"token", "aura", "added", "source"}}: a percent token, the stack aura, the '
                         f'whole stacks the trigger adds before the roll and where that count comes from')
    if CHANCE_REDUCTION in entry:
        raise ValueError(f'{where} cannot combine with {CHANCE_REDUCTION}')
    held = [aura for aura in entry.get('attempt_auras', []) if aura.get('spell') == added['aura']]
    if len(held) != 1 or 'target' in held[0]:
        raise ValueError(f'{where} needs one attempt_auras fixture of {added["aura"]} on the caster, which holds the '
                         f'stacks before every attempt')
    return added


def per_stack_held(entry: dict) -> int | None:
    added = per_stack_chance(entry)
    if added is None:
        return None
    return next(aura['stacks'] for aura in entry['attempt_auras'] if aura['spell'] == added['aura'])


def per_stack_count(class_file: dict, entry: dict) -> int:
    added = per_stack_chance(entry)
    records = records_of(class_file)
    raising = [spell for spell in caster_fixture_spells(entry) for effect in EFFECTS
               if records.has_spell(spell)
               and records.field('Spell', spell, f'EffectApplyAuraName[{effect}]') in (ADD_FLAT_MODIFIER,
                                                                                        ADD_PCT_MODIFIER)
               and records.field('Spell', spell, f'EffectMiscValue[{effect}]') == SPELLMOD_MAX_AURA_STACKS]
    if raising:
        raise Unmodelled(f'{sorted(set(raising))} modify the maximum stacks, so the cap of {added["aura"]} is not its '
                         f'StackAmount')
    cap = records.field('Spell', added['aura'], 'StackAmount')
    return min(per_stack_held(entry) + added['added'], cap) if cap > 0 else per_stack_held(entry) + added['added']


def percent_of_base(entry: dict) -> bool:
    added = per_stack_chance(entry)
    return added is not None and added.get(PER_STACK_MODE) == PERCENT_OF_BASE


def per_stack_percent(class_file: dict, entry: dict) -> float:
    from hits import effect_points
    added = per_stack_chance(entry)
    records = records_of(class_file)
    aura, effect = added['aura'], added['effect']
    where = f'Proc {entry["aura"]} {PER_STACK_CHANCE}: {aura} Effect[{effect}]'
    applied = records.field('Spell', aura, f'EffectApplyAuraName[{effect}]')
    modifier = records.field('Spell', aura, f'EffectMiscValue[{effect}]')
    if applied != ADD_PCT_MODIFIER or modifier != SPELLMOD_CHANCE_OF_SUCCESS:
        raise ValueError(f'{where} is aura {applied} on modifier {modifier}, not a percent SPELLMOD_CHANCE_OF_SUCCESS '
                         f'modifier')
    if records.field('Spell', aura, f'EffectRealPointsPerLevel[{effect}]') \
            or records.field('Spell', aura, f'EffectDieSides[{effect}]') > 1:
        raise ValueError(f'{where} scales with level or rolls dice; its points are not one DBC value')
    same_family = records.field('Spell', aura, 'SpellFamilyName') == records.field('Spell', entry['aura'],
                                                                                    'SpellFamilyName')
    if not same_family or not any(records.field('Spell', aura, f'EffectSpellClassMask[{effect * 3 + word}]')
                                  & records.field('Spell', entry['aura'], f'SpellFamilyFlags[{word}]')
                                  for word in range(3)):
        raise ValueError(f'{where} does not modify {entry["aura"]}: its class mask meets none of the proc aura\'s '
                         f'family flags')
    return float(effect_points(records, aura, effect, reference_caster(class_file).level))


def per_stack_points(class_file: dict, entry: dict) -> float:
    if percent_of_base(entry):
        return per_stack_percent(class_file, entry)
    token = per_stack_chance(entry)['token']
    shown, _ = chance_source(entry)
    points = chance_of(read_tooltip(records_of(class_file).dbc, shown, reference_caster(class_file)).values, token,
                       PERCENT_KIND)
    if points is None:
        raise ValueError(f'The tooltip of {shown} shows no percent token {token} for {PER_STACK_CHANCE}')
    return points


def per_stack_model(class_file: dict, entry: dict) -> dict:
    if not per_stack_chance(entry):
        return {}
    if percent_of_base(entry):
        added = per_stack_chance(entry)
        return {PER_STACK_CHANCE: {PER_STACK_MODE: PERCENT_OF_BASE, 'aura': added['aura'], 'effect': added['effect'],
                                   'stacks': per_stack_count(class_file, entry)}}
    return {PER_STACK_CHANCE: {'tooltip': chance_source(entry)[0], 'token': per_stack_chance(entry)['token'],
                               'stacks': per_stack_count(class_file, entry)}}


def per_stack_rule(class_file: dict, entry: dict) -> str:
    added = per_stack_chance(entry)
    if percent_of_base(entry):
        return (f'; the expected chance is {entry["chance_token"]} times (1 + {per_stack_points(class_file, entry):g}% '
                f'for each {added["aura"]} stack at the roll), the percent SPELLMOD_CHANCE_OF_SUCCESS of '
                f'{added["aura"]} Effect[{added["effect"]}] multiplied by its stacks: {per_stack_held(entry)} held by '
                f'attempt_auras plus {added["added"]} the trigger adds before the roll ({added["source"]}), capped at '
                f'the StackAmount of {added["aura"]}, {per_stack_count(class_file, entry)} stacks in all')
    return (f'; the expected chance is {entry["chance_token"]} plus {added["token"]} for each {added["aura"]} stack '
            f'at the roll: {per_stack_held(entry)} held by attempt_auras plus {added["added"]} the trigger adds '
            f'before the roll ({added["source"]}), capped at the StackAmount of {added["aura"]}, '
            f'{per_stack_count(class_file, entry)} stacks in all')


def event_chance(reduction: float) -> float:
    return 100 - abs(reduction)


def chance_model(entry: dict) -> dict:
    if reduces_chance(entry):
        return {'chance_kind': PERCENT_KIND, CHANCE_REDUCTION: True}
    if applied_by(entry) is None:
        return {}
    shown, kind = chance_source(entry)
    return {'chance_spell': shown, 'chance_kind': kind}


def casts_self_buff(entry: dict) -> bool:
    flag = entry.get(CAST_SELF_BUFF, False)
    if type(flag) is not bool:
        raise ValueError(f'Proc {entry["aura"]} {CAST_SELF_BUFF} must be boolean, not {flag!r}')
    if not flag:
        if CAST_SELF_BUFF_POWER in entry:
            raise ValueError(f'Proc {entry["aura"]} {CAST_SELF_BUFF_POWER} requires {CAST_SELF_BUFF}: true')
        return False
    if applied_by(entry) is not None:
        raise ValueError(f'Proc {entry["aura"]} {CAST_SELF_BUFF} cannot combine with applied_by')
    if entry.get('aura_on_minion'):
        raise ValueError(f'Proc {entry["aura"]} {CAST_SELF_BUFF} cannot combine with aura_on_minion')
    power = entry.get(CAST_SELF_BUFF_POWER)
    if power is not None and (type(power) is not int or power < 0):
        raise ValueError(f'Proc {entry["aura"]} {CAST_SELF_BUFF_POWER} must be a non-negative int, not {power!r}')
    return True


def self_buff_wait_ms(class_file: dict, entry: dict) -> int:
    if not casts_self_buff(entry):
        return 0
    records = records_of(class_file)
    aura = entry['aura']
    facts = facts_of(records, aura)
    if facts.passive:
        raise ValueError(f'Proc {aura} {CAST_SELF_BUFF} requires an active (non-passive) self-buff spell')
    start_recovery = records.field('Spell', aura, 'StartRecoveryTime')
    return max(facts.cast_time_ms, start_recovery) + CAST_MARGIN_MS


def self_buff_steps(class_file: dict, entry: dict) -> list[dict]:
    from behaviours import reagent_steps
    from values import pay_power_steps, required_aura_steps
    records = records_of(class_file)
    aura = entry['aura']
    facts = facts_of(records, aura)
    wait_ms = self_buff_wait_ms(class_file, entry)
    power = entry.get(CAST_SELF_BUFF_POWER)
    if power is not None:
        power_steps = [{'action': 'set_power', 'actor': CASTER, 'power': facts.power_type, 'value': power}]
    elif facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
        power_steps = pay_power_steps(facts.power_type, facts.mana_cost)
    else:
        power_steps = []
    return ([{'action': 'reset_cooldown', 'actor': CASTER, 'spell': aura}]
            + power_steps + required_aura_steps(facts) + reagent_steps(records, aura)
            + [{'action': 'cast', 'actor': CASTER, 'spell': aura, 'target': CASTER},
               {'action': 'wait', 'label': f'cast self buff {aura}', 'ms': wait_ms}])


def attack_baseline_steps(class_file: dict, entry: dict, plan: ProcPlan) -> list[dict]:
    if entry.get('extra_event_terms'):
        raise ValueError(f'Proc {entry["aura"]} attack baseline cannot combine with extra_event_terms')
    labels = baseline_labels(entry['aura'])
    from proc_held import swing_block
    return (attempt_auras(entry)
            + swing_block(entry, 'baseline swings', baseline_attempts(plan.chance_pct) * plan.attempt_ms,
                          hand_fields(entry), 'after the baseline swings',
                          [{'action': 'wait', 'label': 'baseline drain', 'ms': DRAIN_MS}])
            + [measurement(labels['trials'], CASTER, 'melee_damage_count', **hand_fields(entry)),
               {**event_steps(entry)[0], 'label': labels['events']}])


def aura_steps(entry: dict, class_file: dict | None = None) -> list[dict]:
    modifiers = [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in learned_modifiers(entry)]
    if applied_by(entry) is not None:
        return [{'action': 'set_aura', 'actor': CASTER, 'spell': entry['aura'], 'stacks': 1}] + modifiers
    steps = [{'action': 'learn', 'actor': CASTER, 'spell': entry['aura']}] + modifiers
    if casts_self_buff(entry):
        if class_file is None:
            raise ValueError(f'Proc {entry["aura"]} {CAST_SELF_BUFF} requires class_file')
        steps += self_buff_steps(class_file, entry)
    return steps


def trigger_spell(entry: dict) -> int:
    return entry['trigger']['spell'] if entry['trigger']['action'] == CAST else 0


def trigger_spells(entry: dict) -> list[int]:
    spells = entry.get(TRIGGER_SPELLS)
    if spells is None:
        return []
    where = f'Proc {entry["aura"]} {TRIGGER_SPELLS} {spells!r}'
    if entry['trigger']['action'] != CAST or trigger_target(entry) == ALLY or entry.get('trial_casts'):
        raise ValueError(f'{where} needs a cast trigger whose trials are its landed hits on the dummy')
    if (not isinstance(spells, list) or len(spells) < 2 or len(set(spells)) != len(spells)
            or not all(isinstance(spell, int) for spell in spells) or spells[0] != trigger_spell(entry)):
        raise ValueError(f'{where} lists the trigger spell first, then at least one other spell, each once')
    if entry.get('trial_readings') or not entry.get(TRIGGER_SPELLS_SOURCE):
        raise ValueError(f'{where} needs {TRIGGER_SPELLS_SOURCE} and no trial_readings')
    return spells


def trigger_lands_no_hit(entry: dict) -> bool:
    source = entry.get(TRIGGER_LANDS_NO_HIT)
    if source is None:
        return False
    if not trigger_spells(entry):
        raise ValueError(f'Proc {entry["aura"]} {TRIGGER_LANDS_NO_HIT} needs {TRIGGER_SPELLS}: the trials are the '
                         f'landed hits of the spells the trigger adds')
    if not isinstance(source, str) or not CODE_LINE.search(source):
        raise ValueError(f'Proc {entry["aura"]} {TRIGGER_LANDS_NO_HIT} cites the code line (File.cpp:N) where the '
                         f'handler rolls once per landed hit of the added spell')
    return True


def trigger_spell_terms(entry: dict) -> list[dict]:
    return [{'metric': LANDED_HIT_METRIC, 'spell': spell} for spell in trigger_spells(entry)[1:]]


def baseline_trigger_label(aura: int, spell: int) -> str:
    return f'{aura} proc baseline trials {spell}'


def minion_entry(entry: dict) -> int | None:
    return entry['trigger']['entry'] if entry['trigger']['action'] == MINION else None


def minion_lifetime_ms(entry: dict) -> int | None:
    lifetime = entry.get(MINION_LIFETIME)
    if lifetime is None:
        return None
    floor = DRAIN_MS + MINION_LIFETIME_MARGIN_MS
    if entry['trigger']['action'] != MINION or type(lifetime) is not int or lifetime <= floor \
            or not str(entry.get(MINION_LIFETIME_SOURCE, '')).strip():
        raise ValueError(f'Proc {entry["aura"]} {MINION_LIFETIME} is a whole number of milliseconds above {floor}, '
                         f'with its {MINION_LIFETIME_SOURCE}, on a minion trigger')
    return lifetime


def part_budget_ms(entry: dict) -> int:
    lifetime = minion_lifetime_ms(entry)
    return PART_BUDGET_MS if lifetime is None else min(PART_BUDGET_MS,
                                                       lifetime - DRAIN_MS - MINION_LIFETIME_MARGIN_MS)


def minion_lifetime_rule(entry: dict) -> str:
    lifetime = minion_lifetime_ms(entry)
    if lifetime is None:
        return ''
    return (f'; each part ends, its reads included, inside the {lifetime} ms the minion lives '
            f'({entry[MINION_LIFETIME_SOURCE]}): the baseline arm, the attempts and the drain fit in '
            f'{part_budget_ms(entry) + DRAIN_MS} ms from the summon')


def event_minion(entry: dict) -> dict | None:
    raw = entry.get(EVENT_MINION)
    if raw is None:
        return None
    if entry['trigger']['action'] != CAST or entry.get('event_actor') != MINION or not isinstance(raw, dict) \
            or set(raw) - {'learn'} != {'spell', 'entry', 'source'} \
            or any(type(raw[key]) is not int or raw[key] <= 0 for key in ('spell', 'entry')) \
            or not str(raw['source']).strip() or any(type(spell) is not int for spell in raw.get('learn', [])):
        raise ValueError(f'Proc {entry["aura"]} {EVENT_MINION} is {{"spell", "entry", "source", "learn" (optional)}} '
                         f'with positive spell and entry, on a cast trigger with event_actor {MINION!r}')
    return raw


def event_creature(entry: dict) -> int | None:
    raised = event_minion(entry)
    return raised['entry'] if raised else minion_entry(entry)


def event_minion_steps(class_file: dict, entry: dict) -> list[dict]:
    raised = event_minion(entry)
    if raised is None:
        return []
    from triggers import minion_setup_steps
    return minion_setup_steps(class_file, {'spell': raised['spell'], 'entry': raised['entry'],
                                           'learn': raised.get('learn', [])})


def event_minion_ms(class_file: dict, entry: dict) -> int:
    return sum(step['ms'] for step in event_minion_steps(class_file, entry) if step['action'] == 'wait')


def event_minion_rule(entry: dict) -> str:
    raised = event_minion(entry)
    if raised is None:
        return ''
    return (f'; events: casts of {entry["proc_spell"]} by the owned creature {raised["entry"]}, raised once by '
            f'{raised["spell"]} before the baseline and the learn and present at the start ({raised["source"]})')


def trigger_target(entry: dict) -> str:
    target = entry['trigger'].get('target', TARGET)
    if target not in TRIGGER_TARGETS:
        raise ValueError(f'Proc {entry["aura"]} casts at {target!r}, not one of {sorted(TRIGGER_TARGETS)}')
    return target


def cast_target(entry: dict) -> str | None:
    target = trigger_target(entry)
    return None if target == SELF else target


def checked_self_trigger(entry: dict, facts) -> None:
    spell = entry['trigger']['spell']
    if facts.passive or is_hostile(facts) or targets_ally(facts):
        raise Unmodelled(f'trigger spell {spell} is not a self cast: it is passive or names an enemy or ally target')
    if not entry.get('trial_casts') and not trigger_lands_no_hit(entry):
        raise ValueError(f'Proc {entry["aura"]} casts {spell} on the caster, whose trials are its completed casts '
                         f'(trial_casts) or the landed hits of the spells it adds ({TRIGGER_LANDS_NO_HIT})')


def counts_charges(entry: dict) -> bool:
    if entry['event_metric'] != CHARGES:
        if CHARGE_SPEND in entry:
            raise ValueError(f'Proc {entry["aura"]} {CHARGE_SPEND} goes with the {CHARGES} event')
        return False
    if entry['trigger']['action'] != CAST or (entry['proc_spell'] != entry['trigger']['spell']
                                              and charge_spend(entry) != entry['proc_spell']):
        raise ValueError(f'Proc {entry["aura"]} counts charges of {entry["proc_spell"]}, not of a cast trigger')
    return True


def restores_charges(entry: dict) -> bool:
    restore = entry.get(RESTORE_CHARGES, False)
    if type(restore) is not bool:
        raise ValueError(f'Proc {entry["aura"]} {RESTORE_CHARGES} is true or false, not {restore!r}')
    if restore and (entry['trigger']['action'] != CAST or counts_charges(entry)):
        raise ValueError(f'Proc {entry["aura"]} {RESTORE_CHARGES} restores the charges of a cast trigger whose '
                         f'events are not its charges (a spell_charges entry restores them already)')
    return restore


def restore_charges_rule(entry: dict) -> str:
    return (f'; before every cast of {trigger_spell(entry)} (baseline, control and trials) its native charges are '
            f'restored ({RESTORE_CHARGES}), so no attempt is refused for a spent charge')


def charge_spend(entry: dict) -> int | None:
    spend = entry.get(CHARGE_SPEND)
    if spend is None:
        return None
    if not isinstance(spend, dict) or set(spend) != {'spell'} or type(spend['spell']) is not int \
            or spend['spell'] < 1 or spend['spell'] == entry['trigger'].get('spell') \
            or spend['spell'] != entry['proc_spell'] or entry['trigger']['action'] != CAST:
        raise ValueError(f'Proc {entry["aura"]} {CHARGE_SPEND} is {{"spell": the proc_spell whose charge pool a '
                         f'cast trigger refreshes, other than the trigger}}, not {spend!r}')
    return spend['spell']


def charge_spell(entry: dict) -> int:
    return charge_spend(entry) or trigger_spell(entry)


def charge_spend_ms(class_file: dict, entry: dict) -> int:
    spend = charge_spend(entry) if entry['event_metric'] == CHARGES else None
    return cast_interval(class_file, spend) if spend else 0


def charge_spend_steps(class_file: dict, entry: dict) -> list[dict]:
    spend = charge_spend(entry) if entry['event_metric'] == CHARGES else None
    if not spend:
        return []
    from values import required_aura_steps
    facts = facts_of(records_of(class_file), spend)
    return (base_mana_steps(class_file, facts) + [{**step, 'actor': CASTER} for step in required_aura_steps(facts)]
            + [{'action': 'cast', 'actor': CASTER, 'spell': spend},
               {'action': 'wait', 'ms': charge_spend_ms(class_file, entry)}])


def charge_spends_label(aura: int) -> str:
    return f'{aura} proc charge spends'


def charge_label(aura: int, attempt: int) -> str:
    return f'{aura} proc charges {attempt}'


def charge_pool_label(aura: int) -> str:
    return f'{aura} proc charge pool'


def tick_spacing(class_file: dict, facts: RankFacts, spell: int) -> int:
    ticks = [records_of(class_file).field('Spell', spell, f'EffectAmplitude[{effect}]') for effect in EFFECTS
             if facts.aura_names[effect] in (PERIODIC_DAMAGE_AURA, PERIODIC_LEECH_AURA)]
    return TICKS_PER_ATTEMPT * max(ticks) + CAST_MARGIN_MS if ticks else 0


OFF_HAND = 1
BOTH_HANDS = 'both'
TRIAL_HAND = 'trial_hand'


def trial_hand(entry: dict) -> int | str:
    hand = entry.get(TRIAL_HAND, MAIN_HAND)
    if hand not in (MAIN_HAND, OFF_HAND, BOTH_HANDS) or isinstance(hand, bool):
        raise ValueError(f'Proc {entry["aura"]} trial_hand is {MAIN_HAND}, {OFF_HAND} or {BOTH_HANDS!r}, not {hand!r}')
    if hand != MAIN_HAND and (entry['trigger']['action'] != ATTACK or entry.get(PER_TRIGGER) is not None):
        raise ValueError(f'Proc {entry["aura"]} counts off-hand or both-hand trials only for an attack trigger '
                         f'without {PER_TRIGGER}')
    return hand


def hand_fields(entry: dict) -> dict:
    hand = trial_hand(entry)
    return {} if hand == BOTH_HANDS else {'hand': hand}


def off_hand_weapon_of(class_file: dict) -> dict:
    name = class_file.get('weapon_set', class_file.get('default_weapon_set'))
    off_hand = class_file.get('weapon_sets', {}).get(name, {}).get('off_hand')
    if not off_hand or 'speed_ms' not in off_hand:
        raise ValueError(f'off-hand trials need an off-hand weapon in the {name!r} weapon set')
    return off_hand


def hand_swing_interval(class_file: dict, entry: dict) -> int:
    if trial_hand(entry) == OFF_HAND:
        return off_hand_weapon_of(class_file)['speed_ms']
    if trial_hand(entry) == BOTH_HANDS:
        main, off = swing_interval(class_file), off_hand_weapon_of(class_file)['speed_ms']
        return main * off // (main + off)
    return swing_interval(class_file)


def swing_interval(class_file: dict, cooldown: int = 0) -> int:
    weapon = weapon_profile(class_file)
    if weapon is None:
        raise Unmodelled('auto attacks need the weapon stats of the class file')
    if cooldown:
        raise Unmodelled(f'auto attacks cannot be spaced beyond the internal cooldown of {cooldown} ms')
    return weapon.speed_ms


def cast_interval(class_file: dict, spell: int, cooldown: int = 0) -> int:
    records = records_of(class_file)
    facts = facts_of(records, spell)
    start_recovery = records.field('Spell', spell, 'StartRecoveryTime')
    return max(start_recovery, facts.cast_time_ms, cooldown) + CAST_MARGIN_MS


def per_trigger_limit(entry: dict) -> int | None:
    limit = entry.get(PER_TRIGGER)
    if limit is None:
        return None
    if isinstance(limit, bool) or not isinstance(limit, int) or limit < 1:
        raise ValueError(f'Proc {entry["aura"]} states {limit!r} procs per trigger, not a positive whole number')
    if entry['trigger']['action'] != ATTACK:
        raise ValueError(f'Proc {entry["aura"]} counts procs per trigger, which needs an attack trigger')
    if entry.get('trial_readings'):
        raise ValueError(f'Proc {entry["aura"]} counts procs per trigger, whose trials are the triggers alone')
    if not entry.get(PER_TRIGGER_SOURCE):
        raise ValueError(f'Proc {entry["aura"]} states {limit} procs per trigger without {PER_TRIGGER_SOURCE}')
    return limit


def boundary_reads(entry: dict) -> int:
    return 1 + len(event_terms(entry))


def attempt_interval(class_file: dict, entry: dict) -> int:
    trigger = entry['trigger']
    cooldown = entry.get('internal_cooldown_ms', 0)
    off_hand = trial_hand(entry) in (OFF_HAND, BOTH_HANDS)
    if trigger['action'] == ATTACK:
        swing = swing_interval(class_file, cooldown)
        if off_hand:
            return hand_swing_interval(class_file, entry)
        if per_trigger_limit(entry) is None:
            return swing
        return swing + (TRIGGER_ACTIONS + boundary_reads(entry)) * READ_STEP_MS
    if trigger['action'] == MINION:
        from triggers import checked_minion_trigger
        checked_minion_trigger(entry['aura'], trigger, entry)
        if entry.get('trial_metric') not in MINION_PROC_TRIALS:
            raise ValueError(f'Proc {entry["aura"]} counts {entry.get("trial_metric")!r} minion trials, not one of '
                             f'{sorted(MINION_PROC_TRIALS)}')
        return trigger['swing_ms']
    if trigger['action'] == TAKEN_HIT:
        if not (trigger.get('spell', 0) > 0 and trigger.get('striker_entry', 0) > 0):
            raise ValueError(f'Proc {entry["aura"]} taken_hit trigger needs a positive spell and striker_entry')
        return max(cast_interval(class_file, trigger['spell'], cooldown), TAKEN_HIT_MIN_INTERVAL_MS)
    from proc_avoided import AVOIDED, checked_trigger
    if trigger['action'] == AVOIDED:
        if cooldown:
            raise Unmodelled(f'avoided swings cannot be spaced beyond the internal cooldown of {cooldown} ms')
        return checked_trigger(entry)['swing_ms']
    if trigger['action'] != CAST:
        raise ValueError(f'Unknown trigger action {trigger["action"]!r} of proc {entry["aura"]}')
    facts = facts_of(records_of(class_file), trigger['spell'])
    if trigger_target(entry) == ALLY:
        if facts.passive or not (targets_ally(facts) or counts_effective_heals(entry) and chain_heals_ally(facts)):
            raise Unmodelled(f'trigger spell {trigger["spell"]} is not cast at an ally')
    elif trigger_target(entry) == SELF:
        checked_self_trigger(entry, facts)
    elif facts.passive or not (is_hostile(facts) or events_baseline(entry)):
        raise Unmodelled(f'trigger spell {trigger["spell"]} is not cast at an enemy')
    return (max(cast_interval(class_file, trigger['spell'], cooldown),
                tick_spacing(class_file, facts, trigger['spell'])) + charge_spend_ms(class_file, entry))


def sized_attempts(entry: dict, default: int) -> int:
    sized = entry[SIZED_ATTEMPTS]
    if isinstance(sized, bool) or not isinstance(sized, int) or sized < default:
        raise ValueError(f'Proc {entry["aura"]} {SIZED_ATTEMPTS} {sized!r} is a whole number of attempts at least the '
                         f'{default} the band sizing schedules')
    if RESIDUAL_TARGET not in entry:
        raise ValueError(f'Proc {entry["aura"]} sets {SIZED_ATTEMPTS} without the {RESIDUAL_TARGET} it is sized for')
    return sized


def attempt_trials(entry: dict) -> int:
    from proc_avoided import is_avoided, strikers
    per_attempt = strikers(entry) if is_avoided(entry) else entry.get('trials_per_attempt', 1)
    if type(per_attempt) is not int or per_attempt < 1:
        raise ValueError(f'Proc {entry["aura"]} needs a positive integer trials_per_attempt')
    return per_attempt


def proc_plan(class_file: dict, entry: dict, attempts: int | None = None) -> ProcPlan:
    if entry.get('status'):
        raise ValueError(f'Proc {entry["aura"]} is {entry["status"]}: {entry.get("reason", "")}')
    if volley_icd(entry):
        return volley_plan(class_file, entry)
    minion_cast_events = entry.get('event_actor') == MINION and entry['event_metric'] in ('spell_go_count',
                                                                                         MINION_TOTAL_CASTS)
    events_baseline(entry)
    if counts_summons(entry):
        checked_summon_entry(entry)
    elif entry['event_metric'] not in EVENT_METRICS and not counts_charges(entry) and not minion_cast_events \
            and not counts_stacks(entry):
        raise ValueError(f'Unknown event metric {entry["event_metric"]!r} of proc {entry["aura"]}')
    if entry['event_metric'] == MINION_PROC_COUNT and entry.get('event_actor') != MINION:
        raise ValueError(f'Proc {entry["aura"]} counts minion procs without a minion event actor')
    if entry['event_metric'] == MELEE_EVENTS and entry['trigger']['action'] != CAST:
        raise ValueError(f'Proc {entry["aura"]} counts auto attacks as events, which needs a cast trigger')
    per_trigger_limit(entry)
    trigger_spells(entry)
    trigger_lands_no_hit(entry)
    restores_charges(entry)
    counts_effective_heals(entry)
    if striker_spell_trials(entry) and striker_spell_guard_labels(entry):
        refuse_absorb_fixtures(class_file, entry, STRIKER_SPELL_TRIALS)
    if taken_hit_blocks(entry):
        refuse_absorb_fixtures(class_file, entry, 'taken_hit block')
    chance = proc_chance(class_file, entry)
    needed = band_trials_needed(chance / 100) if entry.get('band') else trials_needed(chance / 100)
    if chance >= 100 and residual_sizing(entry, chance):
        needed = max(needed, residual_sizing(entry, chance)['trials'])
    from proc_avoided import is_avoided
    avoided = is_avoided(entry)
    if avoided:
        attempt_interval(class_file, entry)
    per_attempt = attempt_trials(entry)
    scheduled = math.ceil(needed * EXCLUDED_OUTCOME_MARGIN / per_attempt) if attempts is None else attempts
    if attempts is None and SIZED_ATTEMPTS in entry:
        scheduled = sized_attempts(entry, scheduled)
    if scheduled * per_attempt < needed:
        raise ValueError(f'{scheduled} attempts are fewer than the {needed} trials a {chance:g}% proc needs')
    interval = attempt_interval(class_file, entry)
    from proc_held import held_cast_ms, held_casts, modifier_cast, modifier_plan
    attack_baseline = (entry['trigger']['action'] == ATTACK and (casts_self_buff(entry) or bool(held_casts(entry)))
                       and entry.get('baseline'))
    held = baseline_attempts(chance) * interval + DRAIN_MS \
        if (entry['trigger']['action'] in (MINION, CAST, TAKEN_HIT) and entry.get('baseline')) or attack_baseline \
        else 0
    if avoided:
        from proc_avoided import engage_ms
        held = engage_ms(entry) + (baseline_attempts(chance) * interval + DRAIN_MS if entry.get('baseline') else 0)
    held += control_weapon_ms(class_file, entry, chance) + self_buff_wait_ms(class_file, entry)
    held += held_cast_ms(class_file, entry) + held_target_state_ms(class_file, entry)
    held += event_minion_ms(class_file, entry)
    budget_interval = interval
    if modifier_cast(entry) is not None:
        _, modifier_wait, block = modifier_plan(class_file, entry, interval)
        budget_interval = interval + math.ceil(modifier_wait / block)
    capacity = (part_budget_ms(entry) - held) // budget_interval
    if capacity < 1:
        raise Unmodelled(f'one attempt of {interval} ms exceeds the scenario budget of {part_budget_ms(entry)} ms')
    parts = math.ceil(scheduled / capacity)
    per_part = math.ceil(scheduled / parts)
    minimum_parts = entry.get('min_parts', 1)
    if not isinstance(minimum_parts, int) or minimum_parts < 1:
        raise ValueError(f'Proc {entry["aura"]} needs a positive integer min_parts')
    if parts < minimum_parts:
        parts, scheduled = minimum_parts, per_part * minimum_parts
    residual = residual_sizing(entry, chance)
    if residual and scheduled * per_attempt < residual['attempts']:
        raise ValueError(f'Proc {entry["aura"]} is under-sized for {RESIDUAL_TARGET} {residual["target"]:g}: needs '
                         f'{residual["attempts"]} attempts ({residual["trials"]} trials with the '
                         f'{float(EXCLUDED_OUTCOME_MARGIN):g}x outcome margin), has {scheduled * per_attempt}')
    return ProcPlan(chance_pct=chance, needed=needed, scheduled=scheduled, attempt_ms=interval, parts=parts,
                    per_part=per_part)


def chain_heals_ally(facts) -> bool:
    return any(facts.effects[effect] and facts.target_a[effect] == TARGET_UNIT_TARGET_CHAINHEAL_ALLY
               for effect in EFFECTS)


def counts_effective_heals(entry: dict) -> bool:
    if TRIAL_FIELD not in entry:
        return False
    if entry[TRIAL_FIELD] != EFFECTIVE_HEAL or entry['trigger']['action'] != CAST or trigger_target(entry) != ALLY \
            or entry.get('trial_casts') or entry.get('trial_readings') or trigger_spells(entry):
        raise ValueError(f'Proc {entry["aura"]} {TRIAL_FIELD} is {EFFECTIVE_HEAL!r} only, on a cast trigger at the '
                         f'{ALLY} with no trial_casts, trial_readings or trigger_spells')
    return True


def heal_guard_labels(aura: int) -> dict[str, str]:
    return {part: f'{aura} proc heal {part}' for part in ('ally total', 'ally effective', 'caster effective')}


def heal_guard_steps(entry: dict) -> list[dict]:
    if not counts_effective_heals(entry):
        return []
    labels, spell = heal_guard_labels(entry['aura']), trigger_spell(entry)
    return [measurement(labels['ally total'], CASTER, 'spell_heal_total', spell=spell, target=ALLY),
            measurement(labels['ally effective'], CASTER, 'spell_effective_heal_total', spell=spell, target=ALLY),
            measurement(labels['caster effective'], CASTER, 'spell_effective_heal_total', spell=spell, target=CASTER)]


def heal_trial_rule(entry: dict) -> str:
    return (f'trials: heals of {trigger_spell(entry)} on the ally ({HEAL_COUNT}, target ally), each one effective: '
            f'the ally is set to 1 health of a {HEAL_POOL} maximum before every cast; the caster stays at full health, '
            f'so a heal of it is not effective and does not roll; the overheal on the ally and the effective healing '
            f'on the caster, both of {trigger_spell(entry)} and read at the end of each part, must be 0, otherwise '
            f'the rate is unmeasured')


def trial_rule(entry: dict) -> str:
    trigger = entry['trigger']
    if trigger['action'] == MINION:
        from triggers import MINION_GRANT_READ_MS, minion_caster_aura_note, minion_command_note
        fixtures = minion_command_note(trigger) + minion_caster_aura_note(entry) + ''.join(
            f'; minion aura {aura["spell"]} granted every {entry["minion_aura_refresh_ms"]} ms by a real '
            f'{aura["grant_cast"]} cast at the dummy, its presence on the creature {trigger["entry"]} read '
            f'{MINION_GRANT_READ_MS} ms after each cast ({aura["source"]})' if 'grant_cast' in aura
            else f'; minion aura {aura["spell"]}' + (f' at amount {aura["amount"]}' if 'amount' in aura else '')
            + f' set every {entry["minion_aura_refresh_ms"]} ms by harness set_aura ({aura["source"]})'
            for aura in entry.get('minion_auras', []))
        return (f'trials: {entry["trial_metric"]} of the creature {trigger["entry"]} raised by {trigger["spell"]}, '
                f'attacking the dummy with the caster, {trigger["swing_ms"]} ms swings ({trigger["swing_source"]})'
                f'{fixtures}')
    if entry['trigger']['action'] == ATTACK and trial_hand(entry) == BOTH_HANDS:
        return ('trials: melee hits dealing damage in either hand (melee_damage_count with no hand, the sum of both), '
                'the caster dual wielding')
    if entry['trigger']['action'] == ATTACK and trial_hand(entry) == OFF_HAND:
        return (f'trials: off-hand melee hits dealing damage (melee_damage_count hand {OFF_HAND}), the caster '
                f'dual wielding; main-hand swings are not trials')
    if entry['trigger']['action'] == ATTACK:
        return 'trials: main-hand melee hits dealing damage (melee_damage_count hand 0)'
    from proc_avoided import is_avoided, trial_rule as avoided_trial_rule
    if is_avoided(entry):
        return avoided_trial_rule(entry)
    if taken_hit_blocks(entry):
        return taken_hit_block_rule(entry)
    if entry['trigger']['action'] == TAKEN_HIT:
        return (f'trials: damage events of {trigger["spell"]} cast by the striker {trigger["striker_entry"]} at the '
                f'caster (spell_damage_count, caster striker, target caster)')
    if counts_effective_heals(entry):
        return heal_trial_rule(entry)
    if trigger_target(entry) == ALLY:
        return f'trials: completed casts of {entry["trigger"]["spell"]} at the ally (spell_cast_count)'
    if trigger_target(entry) == SELF and entry.get('trial_casts'):
        return (f'trials: completed casts of {entry["trigger"]["spell"]} on the caster (spell_cast_count), the trigger '
                f'cast with no explicit target')
    if trigger_lands_no_hit(entry):
        added = ' or '.join(map(str, trigger_spells(entry)[1:]))
        return (f'trials: damage events of {added} on the target (spell_damage_count of each), one trial per landed '
                f'hit; the trigger {trigger_spell(entry)} lands no hit of its own, so any landed hit of it alerts'
                + ('; a baseline arm without a landed hit is not judged' if entry.get('baseline') else ''))
    if trigger_spells(entry):
        return (f'trials: damage events of {" or ".join(map(str, trigger_spells(entry)))} on the target '
                f'(spell_damage_count of each), one trial per landed hit of any listed spell')
    return f'trials: damage events of {entry["trigger"]["spell"]} on the target (spell_damage_count)'


def trials_step(entry: dict, label: str) -> dict:
    spell = trigger_spell(entry)
    if counts_effective_heals(entry):
        return measurement(label, CASTER, HEAL_COUNT, spell=spell, target=ALLY)
    if trigger_target(entry) == ALLY or entry.get('trial_casts'):
        return measurement(label, CASTER, CAST_COUNT, spell=spell)
    return measurement(label, CASTER, 'spell_damage_count', spell=spell, target=TARGET, **critical_fields(entry))


def attempt_auras(entry: dict) -> list[dict]:
    auras = entry.get('attempt_auras', [])
    from proc_avoided import AVOIDED
    active_attack = entry['trigger']['action'] == ATTACK and casts_self_buff(entry)
    if auras and entry['trigger']['action'] not in (CAST, AVOIDED, TAKEN_HIT) and not active_attack:
        raise ValueError(f'Proc {entry["aura"]} sets attempt_auras without a cast, an avoided trigger, an active '
                         f'attack self-buff or a taken_hit trigger')
    for aura in auras:
        if set(aura) - {'target'} != {'spell', 'stacks', 'source'} or not isinstance(aura['stacks'], int) \
                or aura['stacks'] < 0:
            raise ValueError(f'Proc {entry["aura"]} attempt aura {aura!r} must name its spell, stacks and source')
        if aura.get('target', TARGET) != TARGET:
            raise ValueError(f'Proc {entry["aura"]} attempt aura {aura!r} sets an aura on the caster or the {TARGET}')
    return [{'action': 'set_aura', 'actor': CASTER, 'spell': aura['spell'], 'stacks': aura['stacks'],
             **({'target': TARGET} if 'target' in aura else {})}
            for aura in auras]


def attempt_fixtures(entry: dict, class_file: dict | None = None) -> list[dict]:
    spell = charge_spell(entry)
    restored = counts_charges(entry) or restores_charges(entry)
    fixtures = [{'action': 'restore_charges', 'actor': CASTER, 'spell': spell}] if restored else []
    fixtures += charge_spend_steps(class_file, entry) if class_file is not None else []
    fixtures += attempt_auras(entry)
    if counts_effective_heals(entry):
        fixtures.append({'action': 'set_health', 'actor': ALLY, 'value': 1, 'maximum': HEAL_POOL})
    elif trigger_target(entry) == ALLY:
        fixtures.append({'action': 'relocate', 'actor': CASTER, 'dx': CHARGE_OFFSET_YD})
    return fixtures


def attempt_power_steps(class_file: dict, entry: dict, facts) -> list[dict]:
    if not entry.get(BASE_MANA_PER_ATTEMPT):
        return []
    steps = base_mana_steps(class_file, facts)
    if not steps:
        raise ValueError(f'Proc {entry["aura"]} sets {BASE_MANA_PER_ATTEMPT}, but its trigger costs no percentage of '
                         f'base mana or the class file states no base mana')
    return steps


def aimed(step: dict, target: str) -> dict:
    return {**step, 'target': ALLY} if step['action'] == 'cast' and target == ALLY else step


def cast_attempts(class_file: dict, entry: dict, plan: ProcPlan) -> list[dict]:
    spell, target = trigger_spell(entry), trigger_target(entry)
    facts = facts_of(records_of(class_file), spell)
    steps = []
    from proc_held import modifier_steps
    for attempt in range(1, plan.per_part + 1):
        steps += modifier_steps(class_file, entry, plan.attempt_ms, attempt, False)
        steps += attempt_power_steps(class_file, entry, facts)
        steps += [aimed(step, target) if step.get('spell') == spell else step
                  for step in cast_steps(facts, spell, cast_target(entry),
                                         plan.attempt_ms - charge_spend_ms(class_file, entry), 1,
                                         attempt_fixtures(entry, class_file))]
        if counts_charges(entry):
            steps.append(measurement(charge_label(entry['aura'], attempt), CASTER, CHARGES, spell=charge_spell(entry)))
        if counts_stacks(entry):
            steps.append(read_step(entry, read_label(entry['aura'], attempt)))
    return steps + modifier_steps(class_file, entry, plan.attempt_ms, plan.per_part, True)


def charge_pool_steps(entry: dict) -> list[dict]:
    if not counts_charges(entry):
        return []
    spell = charge_spell(entry)
    learn = [{'action': 'learn', 'actor': CASTER, 'spell': spell}] if charge_spend(entry) else []
    return learn + [{'action': 'restore_charges', 'actor': CASTER, 'spell': spell},
                    measurement(charge_pool_label(entry['aura']), CASTER, CHARGES, spell=spell)]


def charge_spend_reads(entry: dict) -> list[dict]:
    if not counts_charges(entry) or not charge_spend(entry):
        return []
    return [measurement(charge_spends_label(entry['aura']), CASTER, CAST_COUNT, spell=charge_spend(entry))]


def trigger_boundary(entry: dict, index: int) -> dict:
    aura = entry['aura']
    return {'hits': f'{aura} proc trigger {index} hits',
            'events': [f'{aura} proc trigger {index} events {term["metric"]} {term["spell"]}'
                       for _, term in event_terms(entry)]}


def trigger_boundaries(entry: dict, triggers: int) -> list[dict]:
    return [trigger_boundary(entry, index) for index in range(triggers + 1)]


def boundary_steps(boundary: dict, entry: dict) -> list[dict]:
    hits = measurement(boundary['hits'], CASTER, 'melee_damage_count', hand=MAIN_HAND)
    return [hits] + [spell_count_step(label, term['metric'], term['spell'])
                     for label, (_, term) in zip(boundary['events'], event_terms(entry))]


def per_trigger_steps(class_file: dict, entry: dict, plan: ProcPlan) -> list[dict]:
    swing = swing_interval(class_file)
    boundaries = trigger_boundaries(entry, plan.per_part)
    steps = boundary_steps(boundaries[0], entry)
    prefix = attempt_auras(entry)
    for boundary in boundaries[1:]:
        steps += (prefix + [{'action': 'attack', 'actor': CASTER, 'target': TARGET}, {'action': 'wait', 'ms': swing},
                            {'action': 'stop_attack', 'actor': CASTER}] + boundary_steps(boundary, entry))
    return steps


def attempt_steps(class_file: dict, entry: dict, plan: ProcPlan, labels: dict[str, str]) -> list[dict]:
    if per_trigger_limit(entry) is not None:
        return per_trigger_steps(class_file, entry, plan)
    if entry['trigger']['action'] == MINION:
        from triggers import minion_attempt_steps
        creature = entry['trigger']['entry']
        return (minion_attempt_steps(entry, plan.per_part * plan.attempt_ms, '')
                + [{'action': 'wait', 'label': 'drain', 'ms': DRAIN_MS},
                   measurement(labels['trials'], CASTER, entry['trial_metric'], entry=creature),
                   measurement(labels['attempts'], CASTER, 'pet_melee_swings', entry=creature)])
    if entry['trigger']['action'] == ATTACK:
        from proc_held import swing_block
        return (attempt_auras(entry)
                + swing_block(entry, 'swings', plan.per_part * plan.attempt_ms, hand_fields(entry), 'after the swings',
                              [{'action': 'wait', 'label': 'drain', 'ms': DRAIN_MS}])
                + [measurement(labels['trials'], CASTER, 'melee_damage_count', **hand_fields(entry)),
                   measurement(labels['attempts'], CASTER, 'melee_attack_count', **hand_fields(entry))])
    from proc_avoided import (attempt_steps as avoided_attempts, blocks, counts_misses, guard_steps, is_avoided,
                              pause_steps, trial_steps)
    if is_avoided(entry):
        drain = {'action': 'wait', 'label': 'drain', 'ms': DRAIN_MS}
        unpause = pause_steps(entry, False)
        if counts_stacks(entry):
            from proc_stacks import avoided_attempt_steps
            swings = unpause + avoided_attempt_steps(entry, plan.per_part, plan.attempt_ms) + stack_drain_steps(entry, drain)
        else:
            swings = unpause + avoided_attempts(entry, plan.per_part, plan.attempt_ms) + [drain]
        return (swings + pause_steps(entry, True) + guard_steps(entry)
                + trial_steps(labels['trials'], labels['attempts'], counts_misses(entry), blocks(entry)))
    if entry['trigger']['action'] == TAKEN_HIT:
        drain = {'action': 'wait', 'label': 'drain', 'ms': DRAIN_MS}
        return (taken_hit_attempts(entry, plan, plan.per_part)
                + (stack_drain_steps(entry, drain) if counts_stacks(entry) else [drain])
                + [taken_hit_trials(entry, labels['trials']), taken_hit_trials(entry, labels['attempts'])])
    spell = trigger_spell(entry)
    drain = {'action': 'wait', 'label': 'drain', 'ms': DRAIN_MS}
    return ([{'action': 'learn', 'actor': CASTER, 'spell': spell}] + charge_pool_steps(entry)
            + cast_attempts(class_file, entry, plan)
            + (stack_drain_steps(entry, drain) if counts_stacks(entry) else [drain])
            + [trials_step(entry, labels['trials']), measurement(labels['attempts'], CASTER, CAST_COUNT, spell=spell)]
            + charge_spend_reads(entry))


def taken_hit_attempts(entry: dict, plan: ProcPlan, attempts: int, baseline: bool = False) -> list[dict]:
    from values import fixture_health_step
    stacks = counts_stacks(entry)
    return [step for attempt in range(1, attempts + 1) for step in (
        [fixture_health_step(CASTER, 100)] + attempt_auras(entry) + taken_hit_block_avoidance(entry)
        + [{'action': 'cast', 'actor': TAKEN_HIT_STRIKER, 'spell': entry['trigger']['spell'], 'target': CASTER},
           {'action': 'wait', 'ms': plan.attempt_ms}]
        + ([read_step(entry, read_label(entry['aura'], attempt, baseline))] if stacks else []))]


def taken_hit_trials(entry: dict, label: str) -> dict:
    metric = 'spell_log_count' if taken_hit_blocks(entry) else 'spell_damage_count'
    return measurement(label, CASTER, metric, spell=entry['trigger']['spell'], target=CASTER,
                       caster=TAKEN_HIT_STRIKER)


def taken_hit_blocks(entry: dict) -> bool:
    from proc_avoided import AVOIDED
    trigger = entry['trigger']
    if 'block' not in trigger or trigger['action'] == AVOIDED:
        return False
    if trigger['action'] != TAKEN_HIT or trigger['block'] is not True or counts_stacks(entry):
        raise ValueError(f'Proc {entry["aura"]} trigger block takes only true, on an avoided trigger or on a taken_hit '
                         f'trigger without stack events')
    return True


def taken_hit_block_avoidance(entry: dict) -> list[dict]:
    if not taken_hit_blocks(entry):
        return []
    from proc_avoided import BLOCK_PCT
    return [{'action': 'set_combat_avoidance', 'actor': CASTER, 'dodge': 0, 'parry': 0, 'block': BLOCK_PCT}]


def taken_hit_block_guards(entry: dict) -> dict[str, dict]:
    if not taken_hit_blocks(entry):
        return {}
    aura, spell = entry['aura'], entry['trigger']['spell']
    striker = {'caster': TAKEN_HIT_STRIKER, 'target': CASTER}
    return {
        f'{aura} taken_hit block {spell} unblocked spell_damage_count': {
            'metric': 'spell_damage_count', 'spell': spell, **striker, 'blocked': False},
        f'{aura} taken_hit block melee swings taken': {'metric': 'melee_attacks_taken', 'target': TAKEN_HIT_STRIKER},
        f'{aura} taken_hit block {FIERCE_BLOW} logs': {'metric': 'spell_log_count', 'spell': FIERCE_BLOW, **striker}}


def taken_hit_block_guard_steps(entry: dict) -> list[dict]:
    return [measurement(label, CASTER, read.pop('metric'), **read)
            for label, read in ((label, dict(read)) for label, read in taken_hit_block_guards(entry).items())]


def taken_hit_block_rule(entry: dict) -> str:
    from proc_avoided import BLOCK_PCT
    spell = entry['trigger']['spell']
    return (f'trials: logs of {spell} cast by the striker {entry["trigger"]["striker_entry"]} at the caster '
            f'(spell_log_count, caster striker, target caster), since a fully blocked hit logs no damage event; '
            f'before every strike the caster\'s dodge and parry are set to 0% and its block chance to {BLOCK_PCT}% '
            f'(set_combat_avoidance), so every hit that lands is blocked, fully or partially; the part is unmeasured '
            f'unless the striker\'s unblocked damage events of {spell} (spell_damage_count, blocked false), its melee '
            f'swings at the caster (melee_attacks_taken) and its logs of {FIERCE_BLOW} at the caster all read 0')


def taken_hit_baseline_steps(entry: dict, plan: ProcPlan) -> list[dict]:
    labels = baseline_labels(entry['aura'])
    if counts_stacks(entry):
        drain = {'action': 'wait', 'label': 'baseline drain', 'ms': DRAIN_MS}
        return (taken_hit_attempts(entry, plan, baseline_attempts(plan.chance_pct), True)
                + stack_drain_steps(entry, drain, True) + [taken_hit_trials(entry, labels['trials'])])
    return (taken_hit_attempts(entry, plan, baseline_attempts(plan.chance_pct))
            + [{'action': 'wait', 'label': 'baseline drain', 'ms': DRAIN_MS},
               taken_hit_trials(entry, labels['trials']), {**event_steps(entry)[0], 'label': labels['events']}])


def volley_icd(entry: dict) -> dict | None:
    raw = entry.get(VOLLEY_ICD)
    if raw is None:
        return None
    where = f'Proc {entry["aura"]} {VOLLEY_ICD}'
    if not isinstance(raw, dict) or not {'strikes', 'volleys'} <= set(raw) <= VOLLEY_KEYS \
            or any(type(raw[key]) is not int for key in raw if key != 'logged_trials') or raw['strikes'] < 2 \
            or raw['volleys'] < 1 or raw.get('inside_ms', 1) < 1 or raw.get('logged_trials', True) is not True:
        raise ValueError(f'{where} is {{"strikes": at least 2, "volleys": at least 1, optional "inside_ms": a positive '
                         f'whole number of ms, optional "logged_trials": true}}, not {raw!r}')
    cooldown = entry.get('internal_cooldown_ms')
    if entry['trigger']['action'] != TAKEN_HIT or type(cooldown) is not int or cooldown <= 0:
        raise ValueError(f'{where} needs a taken_hit trigger and a positive internal_cooldown_ms')
    if entry.get('baseline') or CHANCE_REDUCTION in entry or chance_modifiers(entry) or per_stack_chance(entry) \
            or applied_by(entry) is not None or entry.get('events_per_proc', 1) != 1 \
            or entry['event_metric'] not in EVENT_METRICS or counts_stacks(entry) or counts_charges(entry) \
            or len(event_steps(entry)) != 1 or stream_count(entry) != 1 or PER_TRIGGER in entry \
            or proc_target_state.KEY in entry:
        raise ValueError(f'{where} counts one event metric per proc, with no baseline, chance reduction, chance '
                         f'modifiers, per-stack chance, applied_by, streams, per-trigger limit or target state')
    return raw


def volley_odds(chance_pct: float, strikes: int, volleys: int) -> dict[str, float]:
    p = chance_pct / 100
    at_most_one = (1 - p) ** strikes + strikes * p * (1 - p) ** (strikes - 1)
    return {'per_volley_at_most_one': at_most_one, 'all_at_most_one': at_most_one ** volleys,
            'silent': (1 - p) ** (strikes * volleys)}


def logged_volley_odds(chance_pct: float, trials: Sequence[float]) -> dict[str, float]:
    p = chance_pct / 100
    return {'all_at_most_one': math.prod((1 - p) ** n + n * p * (1 - p) ** (n - 1) for n in trials if n > 0),
            'silent': math.prod((1 - p) ** n for n in trials)}


def volley_labels(aura: int, volley: int, inside: bool = False) -> dict[str, str]:
    where = f'{aura} proc volley {volley}' + (' inside' if inside else '')
    return {'events': f'{where} events', 'trials': f'{where} trials'}


def volley_reads(entry: dict, labels: dict[str, str]) -> list[dict]:
    return [{**event_steps(entry)[0], 'label': labels['events']}, taken_hit_trials(entry, labels['trials'])]


def volley_strikes(entry: dict) -> list[dict]:
    from values import fixture_health_step
    strike = {'action': 'cast', 'actor': TAKEN_HIT_STRIKER, 'spell': entry['trigger']['spell'], 'target': CASTER}
    return attempt_auras(entry) + taken_hit_block_avoidance(entry) + [
        step for _ in range(volley_icd(entry)['strikes']) for step in (fixture_health_step(CASTER, 100), strike)]


def volley_steps(entry: dict, gap_ms: int, volley: int) -> list[dict]:
    inside = volley_icd(entry).get('inside_ms')
    steps = volley_strikes(entry)
    if inside is not None:
        steps += ([{'action': 'wait', 'label': f'volley {volley} inside the cooldown', 'ms': inside}]
                  + volley_reads(entry, volley_labels(entry['aura'], volley)) + volley_strikes(entry))
    steps += [{'action': 'wait', 'label': f'volley {volley} beyond the cooldown', 'ms': gap_ms}]
    return steps + volley_reads(entry, volley_labels(entry['aura'], volley, inside is not None))


def volley_window_ms(entry: dict, gap_ms: int) -> int:
    steps = volley_steps(entry, gap_ms, 1)
    strikes = [index for index, step in enumerate(steps) if step['action'] == 'cast']
    between = steps[strikes[0]:strikes[-1] + 1]
    return sum(step['ms'] if step['action'] == 'wait' else READ_STEP_MS for step in between)


def volley_plan(class_file: dict, entry: dict) -> ProcPlan:
    volley = volley_icd(entry)
    chance = proc_chance(class_file, entry)
    odds = volley_odds(chance, volley['strikes'], volley['volleys'])
    if odds['all_at_most_one'] >= VOLLEY_RESIDUAL or odds['silent'] >= VOLLEY_RESIDUAL:
        raise ValueError(f'Proc {entry["aura"]} {VOLLEY_ICD} of {volley["volleys"]} volleys of {volley["strikes"]} '
                         f'strikes at {chance:g}% leaves P(every volley <= 1 event | no cooldown) = '
                         f'{odds["all_at_most_one"]:.3g} and P(no event) = {odds["silent"]:.3g}; both must be under '
                         f'{VOLLEY_RESIDUAL:g}')
    gap = attempt_interval(class_file, entry)
    window = volley_window_ms(entry, gap)
    if window >= entry['internal_cooldown_ms']:
        raise ValueError(f'Proc {entry["aura"]} {VOLLEY_ICD} strikes span {window} ms from the first strike to the '
                         f'last, not inside the {entry["internal_cooldown_ms"]} ms cooldown')
    steps = volley_steps(entry, gap, 1)
    volley_ms = sum(step['ms'] if step['action'] == 'wait' else READ_STEP_MS for step in steps)
    capacity = PART_BUDGET_MS // volley_ms
    if capacity < 1:
        raise Unmodelled(f'one volley of {volley_ms} ms exceeds the scenario budget of {PART_BUDGET_MS} ms')
    parts = math.ceil(volley['volleys'] / capacity)
    per_part = math.ceil(volley['volleys'] / parts)
    return ProcPlan(chance_pct=chance, needed=volley['volleys'], scheduled=per_part * parts, attempt_ms=volley_ms,
                    parts=parts, per_part=per_part)


def volley_rule(entry: dict, plan: ProcPlan, window_ms: int, gap_ms: int) -> str:
    volley = volley_icd(entry)
    k, cooldown = volley['strikes'], entry['internal_cooldown_ms']
    odds = volley_odds(plan.chance_pct, k, plan.scheduled)
    inside = volley.get('inside_ms')
    rule = (f'volleys of {k} strikes of {entry["trigger"]["spell"]} by the striker at the caster, every strike of a '
            f'volley inside the {cooldown} ms cooldown (the first to the last strike planned at {window_ms} ms), the '
            f'last strike of a volley followed by {gap_ms} ms, beyond it, before the next; the events and trials are '
            f'read after every volley; '
            + (f'every volley is judged on the trials it logged (n_v of {k}, more than {k} or a part of a trial is '
               f'unmeasured, a volley with none adds nothing to the odds), gives at most 1 event, and at least one '
               f'volley must give 1; P(every volley <= 1 | no cooldown) = prod_v [(1-p)^n_v + n_v p (1-p)^(n_v-1)] '
               f'and P(no event) = prod_v (1-p)^n_v are recomputed from the logged trials and must both stay under '
               f'{VOLLEY_RESIDUAL:g} (else unmeasured with both figures); as planned, without'
               if volley.get('logged_trials') else
               f'every volley must log {k} trials (else unmeasured), give at most 1 event, and at least one volley '
               f'must give 1; without')
            + f' a cooldown a {plan.chance_pct:g}% roll gives at most 1 event in a volley with '
            f'q = (1-p)^k + k p (1-p)^(k-1) = {odds["per_volley_at_most_one"]:.4f}, so every one of the '
            f'{plan.scheduled} volleys with q^V = {odds["all_at_most_one"]:.3g}, and no event at all with '
            f'(1-p)^(kV) = {odds["silent"]:.3g}, both under {VOLLEY_RESIDUAL:g}')
    if inside is not None:
        rule += (f'; {inside} ms after each volley a second volley of {k} strikes still inside the cooldown must give '
                 f'0 events when the first gave 1, while the next volley beyond the cooldown rolls again')
    if taken_hit_blocks(entry):
        rule += '; ' + taken_hit_block_rule(entry)
    return rule


def volley_scenario(class_file: dict, entry: dict, part: int = 0) -> tuple[dict, list[Expectation]]:
    plan = volley_plan(class_file, entry)
    if not 0 <= part < plan.parts:
        raise ValueError(f'Proc {entry["aura"]} has parts 0 to {plan.parts - 1}, not {part}')
    aura, volley = entry['aura'], volley_icd(entry)
    inside = volley.get('inside_ms') is not None
    gap = attempt_interval(class_file, entry)
    labels = proc_measurements(aura)
    marks = [{**volley_labels(aura, 0), 'inside': False}]
    steps = aura_steps(entry, class_file) + volley_reads(entry, volley_labels(aura, 0))
    for index in range(1, plan.per_part + 1):
        steps += volley_steps(entry, gap, index)
        marks.append({**volley_labels(aura, index), 'inside': False})
        if inside:
            marks.append({**volley_labels(aura, index, True), 'inside': True})
    steps += taken_hit_block_guard_steps(entry) + [measurement(labels['aura'], CASTER, 'aura', spell=aura)]
    window = volley_window_ms(entry, gap)
    name = f'Conformance proc {class_file["name"]} {entry["name"]} {aura} volley part {part + 1} of {plan.parts}'
    contract = (f'Internal cooldown of a taken-hit proc by volleys: {plan.per_part} volleys of {volley["strikes"]} '
                f'strikes in this part, each volley inside the {entry["internal_cooldown_ms"]} ms cooldown and the '
                f'volleys beyond it, the events counted per volley.')
    scenario = scenario_shell(class_file, name, contract, steps)
    scenario['creatures'] = [taken_hit_striker(class_file, entry)]
    model = {'part': part, 'parts': plan.parts, 'chance_pct': plan.chance_pct, 'minimum_trials': plan.needed,
             'scheduled_attempts': plan.scheduled, 'part_attempts': plan.per_part, 'attempt_ms': plan.attempt_ms,
             'trigger': dict(entry['trigger']), 'proc_spell': entry['proc_spell'],
             'event_metric': entry['event_metric'], 'events_per_proc': 1, 'measurements': labels,
             VOLLEY_ICD: {'strikes': volley['strikes'], 'volleys': plan.scheduled, 'part_volleys': plan.per_part,
                          'inside_ms': volley.get('inside_ms'), 'internal_cooldown_ms': entry['internal_cooldown_ms'],
                          'window_ms': window, 'gap_ms': gap, 'marks': marks,
                          **volley_odds(plan.chance_pct, volley['strikes'], plan.scheduled),
                          **({'logged_trials': True} if volley.get('logged_trials') else {})}}
    if taken_hit_blocks(entry):
        model[TAKEN_HIT_BLOCK_GUARDS] = list(taken_hit_block_guards(entry))
    expectation = Expectation(entry_proc_label(class_file, entry), PROC_CHECK, aura, aura, None, entry['chance_token'],
                              f'{volley_rule(entry, plan, window, gap)}{handler_note(entry)}', model)
    waited = sum(step['ms'] for step in steps if step['action'] == 'wait')
    return timed(scenario, SETTLE_MS + waited + DRAIN_MS), [expectation]


def taken_hit_striker(class_file: dict, entry: dict) -> dict:
    from behaviours import STRIKER_DISTANCE, STRIKER_HEALTH
    return {'id': TAKEN_HIT_STRIKER, 'owner': CASTER, 'entry': entry['trigger']['striker_entry'],
            'level': class_file['level'], 'health': STRIKER_HEALTH, 'distance': STRIKER_DISTANCE, 'reaction': 0,
            'stationary': True}


def spell_count_step(label: str, metric: str, spell: int) -> dict:
    if metric not in EVENT_METRICS:
        raise ValueError(f'Unknown count metric {metric!r}')
    if metric == MELEE_EVENTS:
        return measurement(label, CASTER, metric, hand=MAIN_HAND)
    fields = {'target': TARGET} if metric == 'spell_damage_count' else {}
    return measurement(label, CASTER, metric, spell=spell, **fields)


def event_labels(entry: dict, plan: ProcPlan) -> list[str]:
    if counts_charges(entry):
        return [charge_label(entry['aura'], attempt) for attempt in range(1, plan.per_part + 1)]
    if counts_stacks(entry):
        return [read_label(entry['aura'], attempt) for attempt in range(1, plan.per_part + 1)] + [
            drained_label(entry['aura'])]
    return [label for label, _ in event_terms(entry)]


def event_terms(entry: dict) -> list[tuple[str, dict]]:
    labels = proc_measurements(entry['aura'])
    first = {'metric': entry['event_metric'], 'spell': entry['proc_spell']}
    return [(labels['events'], first)] + [(f'{entry["aura"]} proc events {term["metric"]} {term["spell"]}', term)
                                          for term in entry.get('extra_event_terms', [])]


def counts_summons(entry: dict) -> bool:
    return entry['event_metric'] == SUMMON_EVENTS


def checked_summon_entry(entry: dict) -> None:
    if entry['trigger']['action'] not in (CAST, ATTACK) or entry.get('event_actor') or entry.get('extra_event_terms'):
        raise ValueError(f'Proc {entry["aura"]} counts summons, which needs a cast or attack trigger and no other '
                         f'event terms')
    if not isinstance(entry.get('event_entry'), int) or entry['event_entry'] <= 0:
        raise ValueError(f'Proc {entry["aura"]} counts summons of a positive creature event_entry')


def events_baseline(entry: dict) -> int:
    if EVENTS_BASELINE not in entry:
        return 0
    per_attempt = entry[EVENTS_BASELINE]
    if isinstance(per_attempt, bool) or not isinstance(per_attempt, int) or per_attempt < 1:
        raise ValueError(f'Proc {entry["aura"]} {EVENTS_BASELINE} is a positive whole number of events per cast')
    if not counts_summons(entry) or not entry.get('baseline') or not entry.get('trial_casts') \
            or entry.get('trial_readings') or excludes_trigger_casts(entry):
        raise ValueError(f'Proc {entry["aura"]} sets {EVENTS_BASELINE}, which needs summon events, a measured '
                         f'baseline arm and the completed casts as its only trials')
    return per_attempt


def events_baseline_rule(entry: dict, plan: 'ProcPlan') -> str:
    per_attempt = events_baseline(entry)
    return (f'; each completed cast of {trigger_spell(entry)} summons {per_attempt} creature {entry["event_entry"]} by '
            f'itself: the baseline arm of {baseline_attempts(plan.chance_pct)} casts before the passive is learned '
            f'must read exactly {per_attempt} per completed cast (a missing or empty arm leaves the rate unmeasured, '
            f'another count alerts), and {per_attempt} per completed cast is subtracted from the events of every '
            f'part')


def chance_reduction_rule(entry: dict, plan: 'ProcPlan') -> str:
    strikes = baseline_attempts(plan.chance_pct)
    return (f'; {entry["chance_token"]} reduces by its absolute value the chance of an event that every trial gives '
            f'without the aura: the expected event rate is 100 - |{entry["chance_token"]}| = {plan.chance_pct:g}%; '
            f'the baseline arm of {strikes} strikes before the passive is learned must read exactly one event per '
            f'trial (a missing or empty arm leaves the rate unmeasured, another count alerts; a server that already '
            f'reduces the chance there passes with probability {(plan.chance_pct / 100) ** strikes:.2g}), and its '
            f'events and trials are subtracted from the part')


def event_steps(entry: dict) -> list[dict]:
    if counts_charges(entry) or counts_stacks(entry):
        return []
    if counts_summons(entry):
        return [measurement(proc_measurements(entry['aura'])['events'], CASTER, SUMMON_EVENTS,
                            entry=entry['event_entry'])]
    if entry.get('event_actor') == MINION:
        if entry['event_metric'] not in ('spell_damage_count', 'spell_go_count', MINION_PROC_COUNT,
                                         MINION_TOTAL_CASTS) or event_creature(entry) is None:
            raise ValueError(f'Proc {entry["aura"]} reads minion events other than damage, casts, '
                             f'{MINION_TOTAL_CASTS} or {MINION_PROC_COUNT} of a minion')
        on_target = {'target': TARGET} \
            if entry['event_metric'] == 'spell_damage_count' and not entry.get('extra_dummies') else {}
        return [measurement(label, CASTER, term['metric'], spell=term['spell'], entry=event_creature(entry),
                            **on_target, **({'cumulative': True} if term['metric'] == MINION_TOTAL_CASTS else {}))
                for label, term in event_terms(entry)]
    return [spell_count_step(label, term['metric'], term['spell']) for label, term in event_terms(entry)]


def excludes_trigger_casts(entry: dict) -> bool:
    excluded = bool(entry.get('events_exclude_trigger_casts'))
    if excluded and entry['trigger']['action'] != CAST:
        raise ValueError(f'Proc {entry["aura"]} excludes trigger casts without a cast trigger')
    return excluded


def added_trials_label(aura: int, term: dict) -> str:
    return f'{aura} proc trials {term["metric"]} {term["spell"]}'


def reading_trials_label(entry: dict, reading: dict) -> str:
    labels = proc_measurements(entry['aura'])
    metric = reading.get('trials_metric')
    if metric is None:
        return labels['trials']
    if metric != CAST_COUNT or entry['trigger']['action'] != CAST:
        raise ValueError(f'Reading {reading["name"]!r} of proc {entry["aura"]} counts {metric!r}, not the casts of '
                         f'a cast trigger')
    return labels['attempts']


def trial_readings(entry: dict) -> list[dict]:
    readings = entry.get('trial_readings') or [{'name': TRIGGERING_HITS, 'adds': trigger_spell_terms(entry)}]
    return [{'name': reading['name'], 'adds': list(reading.get('adds', [])),
             'minus_events': reading.get('minus_events', False),
             'labels': [reading_trials_label(entry, reading)] + [added_trials_label(entry['aura'], term)
                                                                 for term in reading.get('adds', [])]}
            for reading in readings]


def extra_attacks_per_proc(records, entry: dict) -> int:
    spell = entry['proc_spell']
    effects = [effect for effect in EFFECTS
               if records.field('Spell', spell, f'Effect[{effect}]') == SPELL_EFFECT_ADD_EXTRA_ATTACKS]
    if len(effects) != 1:
        raise ValueError(f'Proc {entry["aura"]} subtracts the extra attacks of {spell}, which needs exactly one '
                         f'SPELL_EFFECT_ADD_EXTRA_ATTACKS effect, not {len(effects)}')
    effect = effects[0]
    sides = int(records.field('Spell', spell, f'EffectDieSides[{effect}]') or 0)
    if sides not in (0, 1) or float(records.field('Spell', spell, f'EffectRealPointsPerLevel[{effect}]') or 0):
        raise ValueError(f'Proc {entry["aura"]} subtracts the extra attacks of {spell} effect {effect}, whose count '
                         f'is not fixed')
    attacks = int(records.field('Spell', spell, f'EffectBasePoints[{effect}]')) + sides
    if attacks < 1:
        raise ValueError(f'Proc {entry["aura"]}: {spell} effect {effect} grants {attacks} extra attacks')
    return attacks


def reading_model(class_file: dict, entry: dict, reading: dict) -> dict:
    model = {key: reading[key] for key in ('name', 'labels', 'minus_events')}
    if reading['minus_events'] == EXTRA_ATTACKS:
        if entry.get('events_per_proc', 1) != 1:
            raise ValueError(f'Proc {entry["aura"]} subtracts extra attacks per event, which needs one event per proc')
        model.update({'minus_events': True,
                      MINUS_EVENTS_FACTOR: extra_attacks_per_proc(records_of(class_file), entry)})
    elif not isinstance(reading['minus_events'], bool):
        raise ValueError(f'Reading {reading["name"]!r} of proc {entry["aura"]} sets minus_events to '
                         f'{reading["minus_events"]!r}, not true, false or {EXTRA_ATTACKS!r}')
    return model


def added_trial_steps(entry: dict) -> list[dict]:
    terms = {added_trials_label(entry['aura'], term): term
             for reading in trial_readings(entry) for term in reading['adds']}
    return [{**spell_count_step(label, term['metric'], term['spell']),
             **(critical_fields(entry) if term['metric'] == LANDED_HIT_METRIC else {})} for label, term in terms.items()]


def striker_spell_trials(entry: dict) -> dict | None:
    added = entry.get(STRIKER_SPELL_TRIALS)
    if added is None:
        return None
    from proc_avoided import is_avoided
    spell = added.get('spell') if isinstance(added, dict) else None
    if not isinstance(added, dict) or not is_avoided(entry) or counts_stacks(entry) \
            or set(added) != {'spell', 'source'} or isinstance(spell, bool) or not isinstance(spell, int) \
            or spell <= 0 or not isinstance(added['source'], str) or not added['source'].strip():
        raise ValueError(f'Proc {entry["aura"]} {STRIKER_SPELL_TRIALS} is {{"spell", "source"}} on an avoided trigger '
                         f'without stack events')
    return added


def caster_fixture_spells(entry: dict) -> list[int]:
    return ([entry['aura']] + [aura['spell'] for aura in entry.get('attempt_auras', [])]
            + list(entry['trigger'].get('learn', [])) + [spell for spell, _ in chance_modifiers(entry)])


def refuse_absorb_fixtures(class_file: dict, entry: dict, key: str) -> None:
    records = records_of(class_file)
    spells = caster_fixture_spells(entry)
    unread = [spell for spell in spells if not records.has_spell(spell)]
    if unread:
        raise ValueError(f'Proc {entry["aura"]} {key} needs every caster fixture spell in Spell.dbc to rule out an '
                         f'absorb, and {unread} is not there')
    absorbing = [spell for spell in spells for effect in EFFECTS
                 if records.field('Spell', spell, f'EffectApplyAuraName[{effect}]') in ABSORB_AURAS]
    if absorbing:
        raise ValueError(f'Proc {entry["aura"]} {key} reads unblocked hits as damage events, but the caster holds the '
                         f'absorb {sorted(set(absorbing))}: a fully absorbed unblocked hit would log no damage')


def striker_spell_log_label(entry: dict, striker: str, baseline: bool = False) -> str:
    trials = baseline_labels(entry['aura'])['trials'] if baseline else proc_measurements(entry['aura'])['trials']
    return f'{trials} {striker_spell_trials(entry)["spell"]} logs {striker}'


def striker_spell_guard_labels(entry: dict) -> dict[str, str]:
    from proc_avoided import blocks
    if not blocks(entry):
        return {}
    spell = striker_spell_trials(entry)['spell']
    return {UNBLOCKED_DAMAGE: f'{entry["aura"]} proc {spell} unblocked spell_damage_count'}


def striker_spell_steps(entry: dict, baseline: bool = False) -> list[dict]:
    if striker_spell_trials(entry) is None:
        return []
    from proc_avoided import striker_ids
    spell = striker_spell_trials(entry)['spell']
    steps = [measurement(striker_spell_log_label(entry, striker, baseline), CASTER, 'spell_log_count', spell=spell,
                         caster=striker, target=CASTER) for striker in striker_ids(entry)]
    if baseline:
        return steps
    return steps + [measurement(label, CASTER, 'spell_damage_count', spell=spell,
                                caster_entry=entry['trigger']['striker_entry'], target=CASTER, blocked=False)
                    for label in striker_spell_guard_labels(entry).values()]


def striker_spell_model(entry: dict) -> dict:
    from proc_avoided import striker_ids
    return {'spell': striker_spell_trials(entry)['spell'],
            'logs': [striker_spell_log_label(entry, striker) for striker in striker_ids(entry)],
            'guard': striker_spell_guard_labels(entry)}


def striker_spell_rule(entry: dict) -> str:
    added = striker_spell_trials(entry)
    trigger = entry['trigger']
    rule = (f'; the {added["spell"]} hits of every striker {trigger["striker_entry"]} at the caster are trials too '
            f'({added["source"]}): spell_log_count of {added["spell"]} per striker, added to the trials of the '
            f'reading, its held baseline subtracted like the swings')
    from proc_avoided import blocks
    if blocks(entry):
        rule += (f'; no {added["spell"]} hit may deal unblocked damage (spell_damage_count of {added["spell"]} '
                 f'from strikers {trigger["striker_entry"]} with blocked false is 0: a full block logs no damage '
                 f'event and a partial block a blocked one, both successful blocks), otherwise the part is '
                 f'unmeasured')
    return rule


STREAMS_FIELD = 'streams'


def proc_isolation(entry: dict):
    from kinds.stack_chance_rate import isolation_of
    isolation = isolation_of({**entry, 'spell': entry['aura']}, 'procs', proc_dummy_distance(entry))
    if isolation.streams > 1 and (entry['trigger']['action'] != CAST or trigger_target(entry) != TARGET
                                  or counts_charges(entry) or entry.get('extra_dummies') or entry.get('event_actor')
                                  or entry.get('trial_excluded_spells')):
        raise ValueError(f'Proc {entry["aura"]} runs {isolation.streams} streams, which needs a cast trigger at the '
                         f'dummy, no charges, extra dummies, minion events or excluded trial spells')
    return isolation


def stream_count(entry: dict) -> int:
    return proc_isolation(entry).streams


def held_target_state(class_file: dict, entry: dict) -> proc_target_state.HeldState | None:
    if proc_target_state.KEY not in entry:
        return None
    at_dummy = entry['trigger']['action'] == CAST and trigger_target(entry) == TARGET and stream_count(entry) == 1
    facts = facts_of(records_of(class_file), trigger_spell(entry)) if at_dummy else None
    return proc_target_state.held_state(entry, facts)


def held_target_state_ms(class_file: dict, entry: dict) -> int:
    held = held_target_state(class_file, entry)
    return held.wait_ms if held else 0


def stream_baseline_attempts(entry: dict, chance_pct: float) -> int:
    return math.ceil(baseline_attempts(chance_pct) / stream_count(entry))


def streamed_steps(steps: list[dict], streams: list) -> list[dict]:
    from kinds.stack_chance_rate import on_stream
    expanded, run = [], []
    for step in steps + [None]:
        if step is not None and step['action'] != 'wait':
            run.append(step)
            continue
        for stream in streams:
            for item in run:
                moved = on_stream(item, stream)
                if moved['action'] == 'assert':
                    moved['label'] = f'{moved["label"]}{stream.suffix}'
                expanded.append(moved)
        run = []
        if step is not None:
            expanded.append(step)
    return expanded


def stream_proc_scenario(class_file: dict, entry: dict, scenario: dict, model: dict,
                         steps: list[dict]) -> dict:
    from kinds.stack_chance_rate import (crossing_steps, isolation_bounds, placement_steps, stream_base_steps,
                                         stream_scenario, streams_of, triggered_spells)
    isolation = proc_isolation(entry)
    streams = streams_of(isolation)
    aura = entry['aura']

    def mark(text: str) -> str:
        return f'{entry_proc_label(class_file, entry)} {text}'

    spell = trigger_spell(entry)
    damage = tuple(dict.fromkeys((spell, *triggered_spells(records_of(class_file), spell),
                                  *trigger_spells(entry)[1:])))
    body = streamed_steps(steps, streams)
    isolation_steps = placement_steps(isolation, streams, mark)
    crossing = crossing_steps(isolation, streams, mark, damage, ())
    scenario['steps'] = stream_base_steps(class_file, streams) + isolation_steps + body + crossing
    scenario = stream_scenario(scenario, isolation, streams)
    model[STREAMS_FIELD] = isolation.streams
    model['stream_suffixes'] = [stream.suffix for stream in streams]
    model['summed_labels'] = list(dict.fromkeys(step['label'] for step in steps if step['action'] == 'assert'))
    model['isolation'] = isolation_bounds(isolation_steps + crossing)
    scenario['contract'] += (f'; every stream makes {model["part_attempts"] // isolation.streams} attempts of this '
                             f'part, and the reads of the {isolation.streams} streams are summed per label before '
                             f'the unchanged proc judge (aura {aura})')
    return scenario


def proc_scenario(class_file: dict, entry: dict, part: int = 0, *,
                  attempts: int | None = None) -> tuple[dict, list[Expectation]]:
    if volley_icd(entry):
        return volley_scenario(class_file, entry, part)
    plan = proc_plan(class_file, entry, attempts)
    streams = stream_count(entry)
    if streams > 1:
        plan = replace(plan, per_part=math.ceil(plan.per_part / streams))
    if entry['trigger']['action'] == CAST:
        class_file = armed_for(class_file, records_of(class_file), entry['trigger']['spell'])
    if not 0 <= part < plan.parts:
        raise ValueError(f'Proc {entry["aura"]} has parts 0 to {plan.parts - 1}, not {part}')
    aura = entry['aura']
    labels = proc_measurements(aura)
    minion = entry['trigger']['action'] == MINION
    cast_baseline = entry['trigger']['action'] == CAST and part == 0 and entry.get('baseline', False)
    taken_baseline = entry['trigger']['action'] == TAKEN_HIT and part == 0 and entry.get('baseline', False)
    from proc_held import held_cast_ms, held_cast_steps, held_casts, modifier_ms, rule as held_rule
    attack_baseline = (entry['trigger']['action'] == ATTACK and (casts_self_buff(entry) or bool(held_casts(entry)))
                       and part == 0 and entry.get('baseline', False))
    baseline = ((minion and part == 0 and entry.get('baseline', False))
                or cast_baseline or taken_baseline or attack_baseline)
    from proc_avoided import is_avoided
    avoided = is_avoided(entry)
    control = control_weapon(class_file, entry) if part == 0 else None
    if minion:
        from triggers import minion_setup_steps
        steps = minion_setup_steps(class_file, entry['trigger'])
        steps += minion_baseline_steps(class_file, entry, plan) if baseline else []
        steps += aura_steps(entry, class_file)
    elif avoided:
        from proc_avoided import baseline_steps
        steps = (baseline_steps(entry, plan, entry.get('baseline', False) and part == 0)
                 + striker_spell_steps(entry, baseline=True) + aura_steps(entry, class_file))
    elif taken_baseline:
        steps = taken_hit_baseline_steps(entry, plan) + aura_steps(entry, class_file)
    elif attack_baseline:
        steps = attack_baseline_steps(class_file, entry, plan) + aura_steps(entry, class_file)
    else:
        steps = event_minion_steps(class_file, entry)
        steps += (cast_baseline_steps(class_file, entry, plan) if cast_baseline else []) + aura_steps(entry, class_file)
        steps += control_weapon_steps(class_file, entry, plan) if control else []
    target_state = held_target_state(class_file, entry)
    if target_state:
        steps = proc_target_state.start_steps(aura, target_state) + steps
    steps = held_cast_steps(class_file, entry) + steps
    limit = per_trigger_limit(entry)
    critical = critical_rating(entry) is not None
    hit_spells = [trigger_spell(entry)] + trigger_spells(entry)[1:] if critical else []
    steps += control_steps(class_file, entry, plan, hit_spells, event_steps(entry)) if critical and part == 0 else []
    steps += attempt_steps(class_file, entry, plan, labels)
    if limit is None:
        steps += added_trial_steps(entry) + event_steps(entry) + energize_steps(entry) + excluded_trial_steps(entry)
        steps += exclusion_steps(entry)
        steps += striker_spell_steps(entry) + taken_hit_block_guard_steps(entry)
        steps += heal_guard_steps(entry)
    steps += proc_target_state.end_steps(aura, target_state) if target_state else []
    if presence_read(entry):
        read = presence_read(entry)
        steps += [measurement(labels['aura'], CASTER, 'owned_creature_count', entry=read['entry'], spell=read['spell'],
                              caster=CASTER)]
    elif entry.get('aura_on_minion'):
        if minion_entry(entry) is None:
            raise ValueError(f'Proc {aura} reads its aura on a minion without a minion trigger')
        steps += [measurement(labels['aura'], CASTER, 'owned_creature_count', entry=minion_entry(entry), spell=aura,
                              caster=CASTER)]
    else:
        steps += [measurement(labels['aura'], CASTER, 'aura', spell=aura)]
    name = f'Conformance proc {class_file["name"]} {entry["name"]} {aura} part {part + 1} of {plan.parts}'
    contract = 'Proc rate of an aura over enough triggering hits, summed over its parts, against its tooltip chance.'
    if trigger_spells(entry):
        contract += (f' Each landed hit of {" or ".join(map(str, trigger_spells(entry)))} rolls the proc and is one '
                     f'trial: {entry[TRIGGER_SPELLS_SOURCE]}')
    if trigger_lands_no_hit(entry):
        contract += f' The trigger {trigger_spell(entry)} lands no hit of its own: {entry[TRIGGER_LANDS_NO_HIT]}'
    scenario = scenario_shell(class_file, name, contract, steps)
    from proc_suppressed import apply as suppress_rolls, rule as suppressed_rule
    if streams > 1 and entry.get('suppressed_rolls') is not None:
        raise ValueError(f'Proc {aura} suppressed_rolls runs in one stream, not {streams}')
    suppress_rolls(class_file, entry, scenario)
    if trigger_target(entry) == ALLY:
        scenario['players'].append({**player_fixture(class_file), 'id': ALLY})
    elif avoided:
        from proc_avoided import striker_fixtures
        scenario['creatures'] = striker_fixtures(class_file, entry)
    elif entry['trigger']['action'] == TAKEN_HIT:
        scenario['creatures'] = [taken_hit_striker(class_file, entry)]
    else:
        scenario['creatures'] = [creature_fixture(class_file, proc_dummy_distance(entry))] + extra_dummies(class_file,
                                                                                                         entry)
        if entry.get(DUMMY_DISTANCE_FIELD) is not None:
            scenario['contract'] += f' The dummy stands {proc_dummy_distance(entry):g} yd from the caster.'
    if critical:
        scenario['players'][0] = forced_player(scenario['players'][0], entry)
    model = {'part': part, 'parts': plan.parts, 'chance_pct': plan.chance_pct, 'minimum_trials': plan.needed,
             'scheduled_attempts': plan.scheduled, 'part_attempts': plan.per_part * streams,
             'attempt_ms': plan.attempt_ms,
             'trigger': dict(entry['trigger']), 'proc_spell': entry['proc_spell'],
             **chance_model(entry), **({'chance_modifiers': [list(pair) for pair in token_modifiers(entry)]}
                                        if token_modifiers(entry) else {}), **modifier_tooltips(class_file, entry),
             **({'chance_modifier_points': dbc_modifiers(class_file, entry)} if dbc_modifiers(class_file, entry)
                else {}),
             **per_stack_model(class_file, entry),
             'event_metric': entry['event_metric'], 'events_per_proc': entry.get('events_per_proc', 1),
             'measurements': labels, 'event_labels': event_labels(entry, plan),
             'exclude_trigger_casts': excludes_trigger_casts(entry),
             **({TRIGGER_LANDS_NO_HIT: True} if trigger_lands_no_hit(entry) else {}),
             **({EVENTS_BASELINE: events_baseline(entry)} if events_baseline(entry) else {}),
             'readings': [reading_model(class_file, entry, reading) for reading in trial_readings(entry)]}
    if presence_read(entry):
        model[PRESENCE_READ] = dict(presence_read(entry))
    if taken_hit_blocks(entry):
        model[TAKEN_HIT_BLOCK_GUARDS] = list(taken_hit_block_guards(entry))
    if counts_charges(entry):
        model['charge_pool'] = charge_pool_label(aura)
        if charge_spend(entry):
            model['charge_spends'] = charge_spends_label(aura)
    if counts_stacks(entry):
        model[STACK_EVENTS] = stack_model(entry, labels['attempts'])
    if minion:
        from triggers import minion_grants
        reads = [step.get('label', '') for step in steps if step['action'] == 'assert']
        grants = [{'aura': fixture['spell'], 'cast': fixture['grant_cast'], 'entry': entry['trigger']['entry'],
                   'labels': [label for label in reads if label.startswith(f'{fixture["spell"]} grant '
                                                                           f'{fixture["grant_cast"]} ')]}
                  for fixture in minion_grants(entry)]
        if grants:
            model['grants'] = grants
    if baseline:
        model['baseline'] = {**baseline_labels(aura),
                             'attempts': stream_baseline_attempts(entry, plan.chance_pct) * streams}
        if counts_stacks(entry):
            model['baseline'][STACK_EVENTS] = stack_baseline_model(
                entry, model['baseline']['attempts'], baseline_labels(aura)['trials'] if taken_baseline else None)
        if cast_baseline and trigger_spells(entry):
            model['baseline']['added_trials'] = {
                added_trials_label(aura, term): baseline_trigger_label(aura, term['spell'])
                for term in trigger_spell_terms(entry)}
    if avoided:
        from proc_avoided import (ATTACK_BALANCE, attack_balance, avoided_baseline_model, balances_attacks, blocks,
                                  counts_misses, miss_exclusion_model, reading)
        model['readings'] = [reading(labels['trials'], counts_misses(entry), blocks(entry))]
        model['baseline'] = avoided_baseline_model(entry, plan, part)
        if balances_attacks(entry):
            model[ATTACK_BALANCE] = attack_balance(labels['trials'], labels['attempts'], blocks(entry))
        if miss_exclusion_model(entry, labels['trials']):
            model['miss_exclusion'] = miss_exclusion_model(entry, labels['trials'])
        if striker_spell_trials(entry):
            from proc_avoided import striker_ids
            model['readings'][0]['labels'] += striker_spell_model(entry)['logs']
            model['baseline']['added_trials'].update({
                striker_spell_log_label(entry, striker): striker_spell_log_label(entry, striker, baseline=True)
                for striker in striker_ids(entry)})
            model[STRIKER_SPELL_TRIALS] = striker_spell_model(entry)
    if control:
        model['baseline'] = {**baseline_labels(aura), 'attempts': baseline_attempts(plan.chance_pct),
                             CONTROL_WEAPON: entry[CONTROL_WEAPON], 'control_item': control['item'],
                             'minimum_trials': baseline_attempts(plan.chance_pct)}
    if entry.get('band'):
        model['band'] = rate_band(plan.chance_pct / 100)
    if critical and part == 0:
        model[CRITICAL_KEY] = control_model(entry, plan, hit_spells, event_steps(entry))
    if excluded_spells(entry):
        if streams > 1:
            raise ValueError(f'Proc {aura} {CRITICAL_KEY} excludes echo casts, which needs a single stream')
        model[CRITICAL_EXCLUSIONS] = exclusion_model(entry, labels['attempts'], scenario['steps'])
    residual = residual_sizing(entry, plan.chance_pct)
    if residual:
        model['residual'] = residual
        model['minimum_trials'] = max(plan.needed, residual['trials'])
    if entry.get('trial_excluded_spells'):
        model['trial_exclusions'] = excluded_trial_labels(entry)
    if counts_effective_heals(entry):
        model['heal_guards'] = heal_guard_labels(aura)
    if target_state:
        model.update(proc_target_state.model(aura, target_state))
    rule = f'{WILSON_RULE}; {trial_rule(entry)}'
    if entry.get('band'):
        rule += (f'; the 99% interval inside the band of {rate_band(plan.chance_pct / 100) * 100:g} points around '
                 f'the chance (G-19, ADR 0346)')
    if residual:
        rule += (f'; {RESIDUAL_TARGET} {residual["target"]:g} per pair: Wilson confidence {residual["confidence"]:g} '
                 f'per run instead of 99%, at least {residual["trials"]} trials so that a deviation of '
                 f'{residual["min_detectable"] * 100:g} points is outside the band')
    if critical:
        rule += critical_rule(entry, plan)
    if restores_charges(entry):
        rule += restore_charges_rule(entry)
    rule += suppressed_rule(entry)
    if entry.get('trial_excluded_spells'):
        rule += (f'; the minion hits of {entry["trial_excluded_spells"]} are left out of the trials '
                 f'({entry["trial_excluded_reason"]})')
    if entry.get('extra_dummies'):
        rule += (f'; {len(entry["extra_dummies"])} more dummies at {entry["extra_dummies"]} yd from the caster, the '
                 f'events counted on every dummy')
    if counts_stacks(entry):
        rule += stack_rule(entry, baseline_attempts(plan.chance_pct))
    if striker_spell_trials(entry):
        rule += striker_spell_rule(entry)
    if per_stack_chance(entry):
        rule += per_stack_rule(class_file, entry)
    if events_baseline(entry):
        rule += events_baseline_rule(entry, plan)
    elif reduces_chance(entry):
        rule += chance_reduction_rule(entry, plan)
    elif entry.get('baseline') and (entry['trigger']['action'] in (MINION, CAST)
                                    or (entry['trigger']['action'] == ATTACK
                                        and (casts_self_buff(entry) or bool(held_casts(entry))))):
        beyond = ' beyond their own completed casts' if excludes_trigger_casts(entry) else ''
        source = 'active self-buff is cast' if casts_self_buff(entry) else 'passive is learned'
        rule += (f'; no event{beyond} in the {baseline_attempts(plan.chance_pct)} baseline attempts before the {source}'
                 f', which a {plan.chance_pct:g}% roll passes with under {BASELINE_MISS_RISK:g} probability')
    if casts_self_buff(entry):
        rule += f'; active self-buff {aura} is cast on the caster before trials'
    if presence_read(entry):
        read = presence_read(entry)
        rule += (f'; the aura read is the owned creature {read["entry"]} holding {read["spell"]} at the end of the '
                 f'part, in place of {aura} (absent: the part is not counted)')
    if target_state:
        rule += proc_target_state.rule(target_state)
    if control_weapon(class_file, entry):
        rule += (f'; control arm in part 1: the {entry[CONTROL_WEAPON]} one-handed main hand '
                 f'{control_weapon(class_file, entry)["item"]} wielded with the passive learned, '
                 f'{control_swings(plan.chance_pct)} swings, at least {baseline_attempts(plan.chance_pct)} landed '
                 f'main-hand hits and no event; a server that ignores the two-handed condition at {plan.chance_pct:g}% '
                 f'passes it with under {BASELINE_MISS_RISK:g} probability per run')
    if limit is not None:
        model[PER_TRIGGER] = limit
        model['trigger_boundaries'] = trigger_boundaries(entry, plan.per_part)
        rule = f'{rule}; {PER_TRIGGER_RULE} ({limit})'
    rule += held_rule(entry) + event_minion_rule(entry) + minion_lifetime_rule(entry)
    label = entry_proc_label(class_file, entry)
    expectation = Expectation(label, PROC_CHECK, aura, aura, None, entry['chance_token'],
                              f'{rule}{handler_note(entry)}', model)
    baseline_ms = stream_baseline_attempts(entry, plan.chance_pct) * plan.attempt_ms + DRAIN_MS if baseline else 0
    if avoided:
        from proc_avoided import baseline_ms as avoided_baseline_ms
        baseline_ms = avoided_baseline_ms(entry, plan, part)
    baseline_ms += control_weapon_ms(class_file, entry, plan.chance_pct) if control else 0
    baseline_ms += target_state.wait_ms if target_state else 0
    if streams > 1:
        scenario = stream_proc_scenario(class_file, entry, scenario, model, steps)
    return (timed(scenario, SETTLE_MS + self_buff_wait_ms(class_file, entry) + baseline_ms
                  + plan.per_part * plan.attempt_ms + DRAIN_MS + held_cast_ms(class_file, entry)
                  + event_minion_ms(class_file, entry)
                  + modifier_ms(class_file, entry, plan.attempt_ms, plan.per_part)),
            [expectation] + energize_expectations(entry, part, plan.parts))


def energize_labels(aura: int, power: int) -> dict[str, str]:
    return {part: f'{aura} proc energize {power} {part}' for part in ('total', 'count', 'max_power')}


ENERGIZE_RECIPIENTS = ('pet',)


def energize_steps(entry: dict) -> list[dict]:
    steps = []
    for amount in entry.get('energize_amounts', []):
        labels = energize_labels(entry['aura'], amount['power'])
        pet = {'pet': True} if amount.get('recipient') == 'pet' else {}
        steps += [measurement(labels['total'], CASTER, 'spell_energize_total', spell=entry['proc_spell'],
                              power=amount['power'], **pet),
                  measurement(labels['count'], CASTER, 'spell_energize_count', spell=entry['proc_spell'],
                              power=amount['power'], **pet)]
        if 'percent_of_max' in amount:
            steps.append(measurement(labels['max_power'], CASTER, 'pet_max_power' if pet else 'max_power',
                                     power=amount['power']))
    return steps


def energize_expectations(entry: dict, part: int, parts: int) -> list[Expectation]:
    expectations = []
    for amount in entry.get('energize_amounts', []):
        if set(amount) - {'power', 'expected', 'percent_of_max', 'source', 'recipient'} or ('expected' in amount) == \
                ('percent_of_max' in amount) or not amount.get('source') \
                or amount.get('recipient', 'pet') not in ENERGIZE_RECIPIENTS:
            raise ValueError(f'Proc {entry["aura"]} energize amount is {{"power", "expected" or "percent_of_max", '
                             f'"source", optional "recipient": "pet"}}')
        pet = amount.get('recipient') == 'pet'
        owner = "pet's " if pet else ''
        stated = (f'{amount["expected"]:g}' if 'expected' in amount
                  else f'{amount["percent_of_max"]:g}% of the {owner}maximum')
        recipient = (' cast by the caster\'s pet (energize logs whose caster is the current pet; its maximum is read '
                     'as pet_max_power)' if pet else '')
        rule = (f'every energize of power {amount["power"]} by {entry["proc_spell"]}{recipient} restores {stated}, '
                f'summed over the proc parts ({amount["source"]})')
        model = {'part': part, 'parts': parts, 'power': amount['power'], 'expected': amount.get('expected'),
                 'percent_of_max': amount.get('percent_of_max'),
                 'measurements': energize_labels(entry['aura'], amount['power'])}
        expectations.append(Expectation(f'{entry["aura"]} {PROC_ENERGIZE_CHECK} {amount["power"]}',
                                        PROC_ENERGIZE_CHECK, entry['aura'], entry['aura'], None, stated, rule, model))
    return expectations


def presence_read(entry: dict) -> dict | None:
    read = entry.get(PRESENCE_READ)
    if read is None:
        return None
    if not isinstance(read, dict) or set(read) != {'entry', 'spell'} or any(
            isinstance(read[key], bool) or not isinstance(read[key], int) or read[key] <= 0 for key in read):
        raise ValueError(f'Proc {entry["aura"]} {PRESENCE_READ} is {{"entry", "spell"}}, two positive ids')
    if entry['trigger']['action'] != MINION or not entry.get('aura_on_minion'):
        raise ValueError(f'Proc {entry["aura"]} {PRESENCE_READ} replaces the minion aura read of a minion trigger '
                         f'with aura_on_minion')
    return read


def proc_dummy_distance(entry: dict) -> float:
    stated = entry.get(DUMMY_DISTANCE_FIELD)
    if stated is None:
        return DUMMY_DISTANCE
    if isinstance(stated, bool) or not 0 < stated <= MAX_DUMMY_DISTANCE_YD:
        raise ValueError(f'Proc {entry["aura"]} places the dummy {stated!r} yd away, outside (0, '
                         f'{MAX_DUMMY_DISTANCE_YD}] yd')
    return float(stated)


def extra_dummies(class_file: dict, entry: dict) -> list[dict]:
    extras = entry.get('extra_dummies', [])
    if extras and minion_entry(entry) is None:
        raise ValueError(f'Proc {entry["aura"]} places extra dummies without a minion trigger')
    return [{**creature_fixture(class_file), 'id': f'{TARGET}_{index + 2}', 'distance': distance}
            for index, distance in enumerate(extras)]


def handler_note(entry: dict) -> str:
    return f'; handler: {entry["handler"]}' if entry.get('handler') else ''


def delta_proc_measurements(aura: int) -> dict[str, str]:
    return {'baseline_trials': f'{aura} proc delta baseline trials',
            'baseline_events': f'{aura} proc delta baseline events', 'trials': f'{aura} proc delta trials',
            'events': f'{aura} proc delta events', 'aura': f'{aura} proc delta aura'}


def checked_delta_entry(entry: dict) -> dict:
    aura = entry['aura']
    if entry['trigger']['action'] != CAST:
        raise ValueError(f'Proc delta {aura} needs a cast trigger, not {entry["trigger"]["action"]!r}')
    if entry['event_metric'] not in EVENT_METRICS:
        raise ValueError(f'Unknown event metric {entry["event_metric"]!r} of proc delta {aura}')
    if not entry.get('baseline_co_learn'):
        raise ValueError(f'Proc delta {aura} needs baseline_co_learn: the spell(s) that produce the trigger '
                         f'without {aura} itself')
    if any(not isinstance(spell, int) for spell in entry['baseline_co_learn']):
        raise ValueError(f'Proc delta {aura} has a non-integer baseline_co_learn spell')
    return entry


def delta_proc_plan(class_file: dict, entry: dict, attempts: int | None = None) -> ProcPlan:
    if entry.get('status'):
        raise ValueError(f'Proc {entry["aura"]} is {entry["status"]}: {entry.get("reason", "")}')
    checked_delta_entry(entry)
    chance = proc_chance(class_file, entry)
    scheduled = attempts if attempts is not None else entry.get('delta_attempts', trials_needed(chance / 100))
    interval = attempt_interval(class_file, entry)
    capacity = PART_BUDGET_MS // (interval * 2)
    if capacity < 1:
        raise Unmodelled(f'two attempts of {interval} ms each exceed the scenario budget of {PART_BUDGET_MS} ms')
    parts = math.ceil(scheduled / capacity)
    return ProcPlan(chance_pct=chance, needed=scheduled, scheduled=scheduled, attempt_ms=interval, parts=parts,
                    per_part=math.ceil(scheduled / parts))


def delta_attempt_block(class_file: dict, entry: dict, plan: ProcPlan, learn_spells: list[int], trials_label: str,
                        events_label: str) -> list[dict]:
    steps = [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in learn_spells]
    steps += [{'action': 'learn', 'actor': CASTER, 'spell': trigger_spell(entry)}]
    steps += cast_attempts(class_file, entry, plan)
    steps += [{'action': 'wait', 'label': 'drain', 'ms': DRAIN_MS}, trials_step(entry, trials_label),
             spell_count_step(events_label, entry['event_metric'], entry['proc_spell'])]
    return steps


def delta_proc_scenario(class_file: dict, entry: dict, part: int = 0, *,
                        attempts: int | None = None) -> tuple[dict, list[Expectation]]:
    plan = delta_proc_plan(class_file, entry, attempts)
    class_file = armed_for(class_file, records_of(class_file), entry['trigger']['spell'])
    if not 0 <= part < plan.parts:
        raise ValueError(f'Proc delta {entry["aura"]} has parts 0 to {plan.parts - 1}, not {part}')
    aura = entry['aura']
    labels = delta_proc_measurements(aura)
    steps = delta_attempt_block(class_file, entry, plan, entry['baseline_co_learn'],
                                labels['baseline_trials'], labels['baseline_events'])
    steps += [{'action': 'learn', 'actor': CASTER, 'spell': aura}]
    steps += delta_attempt_block(class_file, entry, plan, [], labels['trials'], labels['events'])
    steps += [measurement(labels['aura'], CASTER, 'aura', spell=aura)]
    name = f'Conformance proc delta {class_file["name"]} {entry["name"]} {aura} part {part + 1} of {plan.parts}'
    contract = ('Two-proportion rate delta of a nested proc chance: a baseline phase without the aura, then a '
               'phase with it, over the same trigger, summed over its parts, against a positive-effect floor.')
    scenario = scenario_shell(class_file, name, contract, steps)
    scenario['creatures'] = [creature_fixture(class_file)]
    model = {'part': part, 'parts': plan.parts, 'chance_pct': plan.chance_pct, 'scheduled_attempts': plan.scheduled,
            'part_attempts': plan.per_part, 'attempt_ms': plan.attempt_ms, 'trigger': dict(entry['trigger']),
            'proc_spell': entry['proc_spell'], 'event_metric': entry['event_metric'], 'measurements': labels,
            'baseline_co_learn': list(entry['baseline_co_learn'])}
    label = entry_proc_label(class_file, entry)
    expectation = Expectation(label, DELTA_CHECK, aura, aura, None, entry['chance_token'],
                              f'{DELTA_RULE}; {trial_rule(entry)}{handler_note(entry)}', model)
    return timed(scenario, SETTLE_MS + 2 * plan.per_part * plan.attempt_ms + 2 * DRAIN_MS), [expectation]


def proc_status_expectation(entry: dict) -> Expectation:
    status = entry.get('status')
    if status not in ENTRY_STATUSES:
        raise ValueError(f'Proc {entry["aura"]} status {status!r} is not one of {sorted(ENTRY_STATUSES)}')
    return Expectation(proc_label(entry['aura']), PROC_CHECK, entry['aura'], entry['aura'], None,
                       entry.get('chance_token', ''), ENTRY_STATUSES[status] + entry['reason'] + handler_note(entry))


def proc_unmodelled_expectation(entry: dict, reason: str) -> Expectation:
    return Expectation(proc_label(entry['aura']), PROC_CHECK, entry['aura'], entry['aura'], None,
                       entry.get('chance_token', ''), UNMODELLED + reason + handler_note(entry))


def proc_entries(class_file: dict, auras: Sequence[int] | None = None) -> list[dict]:
    entries = class_file.get('procs', [])
    if auras is None:
        return list(entries)
    unknown = set(auras) - {entry['aura'] for entry in entries}
    if unknown:
        raise ValueError(f'Auras {sorted(unknown)} have no proc entry in the {class_file["name"]} class file')
    return [entry for entry in entries if entry['aura'] in auras]
