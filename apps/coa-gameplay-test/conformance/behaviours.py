from dataclasses import dataclass, replace
import math
from pathlib import Path
import re

from bonus import POINT_BAND, bonus_band
import control_excluded
import hit_ratio_amounts
import hit_ratio_avoided
import hit_ratio_mean_ratio
import hit_ratio_owned
import hit_ratio_stat_slope
import hit_ratio_swing_cast
import hit_ratio_versus
import hit_ratio_void
from hits import (ARMOR_LABEL, CREATURE_WEAPON, DAMAGE_TAKEN, DRAIN_MS, HEAL_KINDS, MAIN_HAND,
                  MAX_ACCELERATED_SCENARIO_MS, MAX_SCENARIO_MS, TIMEOUT_MARGIN_MS, VIEW_LEVEL_LABEL, Unmodelled,
                  aura_modifiers, cast_steps, creature_fixture,
                  SCHOOL_DAMAGE, magic_schools, model_record, reference_script_hit_model, resistance_label, timed)
from kinds import kind_module, kind_names
import script_hit_creature
from metric_delta_options import shield_after_learn
from metric_delta_options.use_time_contrast import class_model as use_time_class_model
from metric_delta_options import (checked_options, forbids_expected, option_after_trigger_steps,
                                  option_attack_phase_steps, option_class_file, option_fixtures, option_model,
                                  option_phase_steps, option_setup_cast_steps, option_setup_cast_target,
                                  option_swing_steps, option_trigger_cast, parsed_options)
from procs import cast_interval, swing_interval
from profile import (CASTER, DBC_DIR, DISPEL_TYPE_NAMES, base_steps, measurement, off_hand_steps, off_hand_weapon,
                     USES_RANGED_SLOT_ATTRIBUTE, one_hand_main, player_fixture)
from tooltip import COLOR_CODE, SKILL_PER_LEVEL, CasterStats, Records, Tooltip, Unreadable
from values import (ALLY, CAST_MARGIN_MS, CHARGE_OFFSET_YD, DUMMY_DISTANCE, DUMMY_ENTRY, DUMMY_HEALTH,
                    FORCE_CRIT_RATINGS, RANGED_FORCE_CRIT,
                    FORCED_CRIT_RATING, GCD_WAIT_MS, TARGET_STATE_AURAS, Expectation, TARGET, armed_for,
                    cast_distance, closes_distance, cooldown_starts_on_aura_removal, dataset, facts_of,
                    FIXTURE_MAX_HEALTH, fixture_health_step, required_aura_steps,
                    pay_power_steps, required_target_health_steps, TARGET_HEALTH_FIXTURES,
                    TARGET_HEALTH_WAIT_MS)

BEHAVIOUR_COUNT = 'behaviour_count'
BEHAVIOUR_RATIO = 'behaviour_ratio'
BEHAVIOUR_DURATION = 'behaviour_duration'
BEHAVIOUR_DURATION_RATIO = 'behaviour_duration_ratio'
BEHAVIOUR_TRIGGER = 'behaviour_trigger'
BEHAVIOUR_METRIC_DELTA = 'behaviour_metric_delta'
BEHAVIOUR_DURATION_REFRESH = 'behaviour_duration_refresh'
BEHAVIOUR_AMOUNT_DELTA = 'behaviour_amount_delta'
BEHAVIOUR_CRIT_GUARANTEE = 'behaviour_crit_guarantee'
BEHAVIOUR_AURA_GRANT = 'behaviour_aura_grant'
BEHAVIOUR_OATH_CONSUMPTION = 'behaviour_oath_consumption'
BEHAVIOUR_OATH_CONSUMPTION_REMOVAL = 'behaviour_oath_consumption_removal'
BEHAVIOUR_INTERNAL_COOLDOWN_GATE = 'behaviour_internal_cooldown_gate'
BEHAVIOUR_EXCLUSIVITY = 'behaviour_exclusivity'
BEHAVIOUR_GROUP_STACK_CAP = 'behaviour_group_stack_cap'
BEHAVIOUR_SINGLE_TARGET = 'behaviour_single_target'
BEHAVIOUR_CRIT_MAGNITUDE = 'behaviour_crit_magnitude'
BEHAVIOUR_CHARGE_RECHARGE = 'behaviour_charge_recharge'
BEHAVIOUR_FIXED_COUNT = 'behaviour_fixed_count'
BEHAVIOUR_PARTY_STAT_RATIO = 'behaviour_party_stat_ratio'
BEHAVIOUR_CAST_GATE = 'behaviour_cast_gate'
BEHAVIOUR_CAST_CONDITION = 'behaviour_cast_condition'
BEHAVIOUR_MOUNT_GRANT = 'behaviour_mount_grant'
BEHAVIOUR_INTERNAL_COOLDOWN = 'behaviour_internal_cooldown'
BEHAVIOUR_CAST_COMBAT = 'behaviour_cast_combat'
BEHAVIOUR_AGGRO_REDIRECT = 'behaviour_aggro_redirect'
BEHAVIOUR_HEAL_BLOCK = 'behaviour_heal_block'
BEHAVIOUR_CAST_APPLIES_AURA = 'behaviour_cast_applies_aura'
BEHAVIOUR_METRIC_RATIO_DELTA = 'behaviour_metric_ratio_delta'
BEHAVIOUR_ABSORB_PIERCE_RATIO = 'behaviour_absorb_pierce_ratio'
BEHAVIOUR_HIT_RATIO = 'behaviour_hit_ratio'
BEHAVIOUR_IMMUNITY = 'behaviour_immunity'
BEHAVIOUR_THREAT_SLOPE = 'behaviour_threat_slope'
BEHAVIOUR_EVENT_DELAY = 'behaviour_event_delay'
BEHAVIOUR_PROC_RESET = 'behaviour_proc_reset'
BEHAVIOUR_TAKEN_HIT = 'behaviour_taken_hit'
BEHAVIOUR_THREAT_REDIRECT = 'behaviour_threat_redirect'
BEHAVIOUR_DISPEL_COUNT = 'behaviour_dispel_count'
BEHAVIOUR_TAKEN_OUTCOME = 'behaviour_taken_outcome'
BEHAVIOUR_FALL_DAMAGE = 'behaviour_fall_damage'
BEHAVIOUR_CRIT_RATE = 'behaviour_crit_rate'
BEHAVIOUR_AMOUNT_MATCH = 'behaviour_amount_match'
BEHAVIOUR_SOURCE_STACK = 'behaviour_source_stack'
BEHAVIOUR_CHECKS = (BEHAVIOUR_COUNT, BEHAVIOUR_RATIO, BEHAVIOUR_DURATION, BEHAVIOUR_DURATION_RATIO, BEHAVIOUR_TRIGGER,
                    BEHAVIOUR_METRIC_DELTA, BEHAVIOUR_DURATION_REFRESH, BEHAVIOUR_AMOUNT_DELTA,
                    BEHAVIOUR_CRIT_GUARANTEE, BEHAVIOUR_AURA_GRANT, BEHAVIOUR_OATH_CONSUMPTION,
                    BEHAVIOUR_OATH_CONSUMPTION_REMOVAL, BEHAVIOUR_INTERNAL_COOLDOWN_GATE, BEHAVIOUR_EXCLUSIVITY,
                    BEHAVIOUR_GROUP_STACK_CAP, BEHAVIOUR_SINGLE_TARGET, BEHAVIOUR_CRIT_MAGNITUDE,
                    BEHAVIOUR_CHARGE_RECHARGE, BEHAVIOUR_FIXED_COUNT, BEHAVIOUR_PARTY_STAT_RATIO,
                    BEHAVIOUR_CAST_GATE, BEHAVIOUR_CAST_CONDITION, BEHAVIOUR_MOUNT_GRANT,
                    BEHAVIOUR_INTERNAL_COOLDOWN, BEHAVIOUR_CAST_COMBAT, BEHAVIOUR_AGGRO_REDIRECT,
                    BEHAVIOUR_HEAL_BLOCK, BEHAVIOUR_CAST_APPLIES_AURA, BEHAVIOUR_METRIC_RATIO_DELTA,
                    BEHAVIOUR_ABSORB_PIERCE_RATIO, BEHAVIOUR_HIT_RATIO, BEHAVIOUR_IMMUNITY, BEHAVIOUR_THREAT_SLOPE,
                    BEHAVIOUR_EVENT_DELAY, BEHAVIOUR_PROC_RESET, BEHAVIOUR_TAKEN_HIT, BEHAVIOUR_THREAT_REDIRECT,
                    BEHAVIOUR_DISPEL_COUNT, BEHAVIOUR_TAKEN_OUTCOME, BEHAVIOUR_CRIT_RATE, BEHAVIOUR_AMOUNT_MATCH,
                    BEHAVIOUR_SOURCE_STACK, BEHAVIOUR_FALL_DAMAGE)
KINDS = ('count', 'ratio', 'duration', 'duration_ratio', 'trigger', 'metric_delta', 'duration_refresh',
        'amount_delta', 'crit_guarantee', 'aura_grant', 'oath_consumption', 'oath_consumption_removal',
        'internal_cooldown_gate', 'exclusivity', 'group_stack_cap', 'single_target', 'crit_magnitude',
        'charge_recharge', 'fixed_count', 'party_stat_ratio', 'cast_gate', 'cast_condition', 'mount_grant',
        'internal_cooldown', 'cast_combat', 'aggro_redirect', 'dispel_removal', 'aura_presence', 'heal_block',
        'aura_metric_delta', 'cast_applies_aura', 'cast_stat_ratio', 'threat_tick_ratio', 'absorb_pierce_ratio',
        'hit_ratio', 'cast_state', 'immunity', 'threat_slope', 'group_target', 'cost_gate', 'site_purchase',
        'periodic_dispel', 'event_delay', 'proc_reset', 'taken_hit', 'threat_redirect', 'dispel_count',
        'script_hit', 'taken_outcome', 'charm_immunity', 'school_lockout', 'crit_rate', 'amount_match', 'detection',
        'source_stack', 'mount_block', 'stat_gain', 'fall_damage', 'flee_block')
CRIT_GUARANTEE_ATTEMPTS = 100
CRIT_GUARANTEE_MINIMUM_EVENTS = 5
CRIT_GUARANTEE_CONTROL_TARGET = 'dummy_control'
CRIT_GUARANTEE_CONTROL_MAX_RATIO = 0.9
PROSE = 'prose: '
BEFORE = 'before'
AFTER = 'after'
LEARNED_CONTRAST = 'learned'
CONDITION_CONTRAST = 'condition'
OWN_CAST_CONTRAST = 'own_cast'
HEALING_RATIO_METRICS = {'effect_value': 'spell_effect_value', 'taken': 'spell_healing_taken'}
LINE_BREAKS = re.compile(r'\s+')


class NotModelled(Exception):
    pass


@dataclass(frozen=True)
class BehaviourEntry:
    spell: int
    name: str
    tooltip: str
    kind: str
    quote: str
    expected: float


def cleaned_tooltip(records: Records, spell_id: int) -> str:
    return LINE_BREAKS.sub(' ', COLOR_CODE.sub('', records.field('Spell', spell_id, 'Description[enUS]')))


def prose_rule(quote: str, spell_id: int) -> str:
    return f'{PROSE}"{quote}" ({spell_id})'


def behaviour_kinds() -> tuple[str, ...]:
    return KINDS + kind_names()


def behaviour_entry(records: Records, spell_id: int, name: str, kind: str, quote: str, expected: float
                    ) -> BehaviourEntry:
    if kind not in behaviour_kinds():
        raise ValueError(f'behaviour kind {kind!r} is not one of {behaviour_kinds()}')
    tooltip = cleaned_tooltip(records, spell_id)
    if quote not in tooltip:
        raise ValueError(f'{spell_id} tooltip {tooltip!r} does not contain the quote {quote!r}')
    return BehaviourEntry(spell_id, name, tooltip, kind, quote, expected)


HIT_METRICS = frozenset({'spell_damage_count', 'aura'})


@dataclass(frozen=True)
class TargetCountSpec:
    spell: int
    name: str
    quote: str
    expected: int
    target_rank: int
    radius: float
    radius_reason: str
    metric: str = 'spell_damage_count'
    repeats: int = 5


def dummy_id(index: int) -> str:
    return 'primary' if index == 0 else f'extra{index}'


def dummy_fixture(index: int, class_file: dict, distance: float) -> dict:
    fixture = creature_fixture(class_file)
    fixture['id'] = dummy_id(index)
    fixture['distance'] = distance
    return fixture


def count_label_prefix(spec) -> str:
    suffix = getattr(spec, 'label_suffix', '')
    return f'{spec.spell} {suffix}' if suffix else f'{spec.spell}'


def hit_label(spell: TargetCountSpec, index: int, moment: str) -> str:
    return f'{count_label_prefix(spell)} {dummy_id(index)} {spell.metric} {moment}'


def per_cast_label(spec, index: int, cast: int) -> str:
    return hit_label(spec, index, f'cast {cast}')


def per_cast_reads(spec, dummy_count: int, cast: int) -> list[dict]:
    return [hit_measurement(spec, index, f'cast {cast}') for index in range(dummy_count)]


def per_cast_model(spec, dummy_count: int, start: str) -> dict | None:
    if spec.metric != 'spell_damage_count':
        return None
    return {'start': [hit_label(spec, index, start) for index in range(dummy_count)],
            'casts': [[per_cast_label(spec, index, cast) for index in range(dummy_count)]
                      for cast in range(1, spec.repeats + 1)]}


def hit_measurement(spec: TargetCountSpec, index: int, moment: str) -> dict:
    if spec.metric not in HIT_METRICS:
        raise NotModelled(f'target-count metric {spec.metric!r} is not one of {sorted(HIT_METRICS)}')
    label = hit_label(spec, index, moment)
    if spec.metric == 'spell_damage_count':
        minion = {'caster_entry': spec.caster_entry} if getattr(spec, 'caster_entry', None) else {}
        return measurement(label, CASTER, spec.metric, spell=spec.target_rank, target=dummy_id(index), **minion)
    if getattr(spec, 'caster_entry', None):
        return measurement(label, dummy_id(index), spec.metric, spell=spec.target_rank)
    return measurement(label, dummy_id(index), spec.metric, spell=spec.target_rank, caster=CASTER)


def target_count_scenario(class_file: dict, spec: TargetCountSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'count', spec.quote, spec.expected)
    dummy_count = spec.expected + 1 + COUNT_HEADROOM
    primary_distance = 3.0
    distances = [primary_distance] + [
        primary_distance + spec.radius * (index / dummy_count) for index in range(1, dummy_count)]
    creatures = [dummy_fixture(index, class_file, distances[index]) for index in range(dummy_count)]

    facts = facts_of(records, spec.target_rank)
    wait_ms = facts.cast_time_ms + CAST_MARGIN_MS
    per_cast = per_cast_model(spec, dummy_count, BEFORE)

    def cast_steps(read: bool = False) -> list[dict]:
        steps = []
        for cast in range(1, spec.repeats + 1):
            if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
                steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
            steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.target_rank})
            steps += required_aura_steps(facts)
            steps.append({'action': 'cast', 'actor': CASTER, 'spell': spec.target_rank, 'target': dummy_id(0)})
            steps.append({'action': 'wait', 'ms': wait_ms})
            if read and per_cast:
                steps += per_cast_reads(spec, dummy_count, cast)
        return steps

    def measure(moment: str) -> list[dict]:
        return [hit_measurement(spec, index, moment) for index in range(dummy_count)]

    before_labels = [hit_label(spec, index, BEFORE) for index in range(1, dummy_count)]
    after_labels = [hit_label(spec, index, AFTER) for index in range(1, dummy_count)]
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour count',
        'contract': f'{spec.repeats} casts per phase, "ever hit at least once" per dummy rather than a single-'
                    f'cast snapshot, {spec.expected + COUNT_HEADROOM} candidates inside the radius for '
                    f'{spec.expected} stated: {spec.radius_reason}',
        'players': [player_fixture(class_file)],
        'creatures': creatures,
        'steps': base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.target_rank}] +
                 cast_steps() + measure(BEFORE) +
                 [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}] + cast_steps(read=True) +
                 measure(AFTER)}
    label = f'{spec.spell} behaviour_count'
    model = {'kind': 'count', 'dummy_labels': list(zip(before_labels, after_labels)), 'expected': spec.expected,
             'headroom': COUNT_HEADROOM, 'quote': entry.quote}
    if per_cast:
        model['per_cast'] = per_cast
    expectation = Expectation(label, BEHAVIOUR_COUNT, spec.spell, spec.target_rank, None, str(spec.expected),
                              prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


@dataclass(frozen=True)
class FixedTargetCountSpec:
    spell: int
    name: str
    quote: str
    expected: int
    radius: float
    radius_reason: str
    cast_spell: int = 0
    target_rank: int = 0
    metric: str = 'spell_damage_count'
    repeats: int = 5
    clear_auras: tuple[int, ...] = ()
    cast_target: str = TARGET
    cast_target_health_pct: int | None = None
    learn: tuple[int, ...] = ()
    uncapped: bool = False
    auras: tuple[tuple[int, int], ...] = ()
    pull_reads: bool = False
    settle_ms: int = 0
    layout: str = ''
    headroom: int | None = None
    far_dummy: bool = True
    primary_distance_reads: bool = False
    label_suffix: str = ''
    behind_yd: float | None = None
    cluster_yd: float | None = None
    caster_entry: int | None = None
    setup_casts: tuple[tuple[int, str], ...] = ()
    select_primary: bool = False
    dummy_entry: int | None = None
    count_primary: bool = False
    post_cast_auras: tuple[tuple[int, int], ...] = ()
    gate: tuple[str, str, int] | None = None
    push_reads: bool = False
    swing_cleave: tuple[int, int, int, int, tuple[int, ...]] | None = None
    swing_dummy_auras: tuple[tuple[int, int, int], ...] = ()
    swing_ms: int = 0
    dummy_distance: float | None = None

    def __post_init__(self):
        if not self.cast_spell:
            object.__setattr__(self, 'cast_spell', self.spell)
        if not self.target_rank:
            object.__setattr__(self, 'target_rank', self.cast_spell)


FIXED_COUNT_FAR_MARGIN_YD = 5.0
PULL_MINIMUM_YD = 1.0
PULL_STILL_YD = 0.5


def pull_label(spec, index: int, moment: str) -> str:
    return f'{spec.spell} {dummy_id(index)} distance {moment}'
COUNT_HEADROOM = 1
GATE_BELOW = 'below'
GATE_AT = 'at'
GATE_ARMS = (GATE_BELOW, GATE_AT)
GATE_MOMENT = 'gate'
SWING_CLEAVE_PHASES = ('control', 'arm')
SWING_CLEAVE_FIELDS = {'entry', 'aura', 'arm_wait_ms', 'control_ms'}
SWING_CLEAVE_OPTIONAL = {'creature_spells', 'dummy_auras'}
SWING_DUMMY_AURA_FIELDS = {'spell', 'effect', 'amount'}
SWING_CLEAVE_HITS = 'owned_creature_damage_count'


def swing_cleave_label(spec, read: str, moment: str) -> str:
    return f'{count_label_prefix(spec)} hound {read} {moment}'


def swing_dummy_aura_label(spec, spell: int, effect: int, index: int, moment: str) -> str:
    return f'{count_label_prefix(spec)} dummy aura {spell} effect {effect} {dummy_id(index)} {moment}'


def swing_cleave_reads(spec, dummy_total: int, moment: str, presence: bool, extras: int = 0) -> list[dict]:
    entry, aura, _, _, spells = spec.swing_cleave
    reads = [hit_measurement(spec, index, moment) for index in range(dummy_total)]
    reads.append(measurement(swing_cleave_label(spec, SWING_CLEAVE_HITS, moment), CASTER, SWING_CLEAVE_HITS,
                             entry=entry))
    reads += [measurement(swing_cleave_label(spec, f'spell {spell} spell_damage_count', moment), CASTER,
                          'spell_damage_count', spell=spell, caster_entry=entry) for spell in spells]
    if presence:
        reads += [measurement(swing_dummy_aura_label(spec, spell, effect, index, moment), dummy_id(index),
                              'aura_amount', spell=spell, effect=effect)
                  for index in range(1, extras) for spell, effect, _ in spec.swing_dummy_auras]
        reads.append(measurement(swing_cleave_label(spec, 'on primary', moment), CASTER, 'owned_creature_count',
                                 entry=entry, target=dummy_id(0)))
        reads.append(measurement(swing_cleave_label(spec, f'aura {aura} on primary', moment), CASTER,
                                 'owned_creature_count', entry=entry, spell=aura, target=dummy_id(0)))
    return reads


def swing_cleave_phase(spec, dummy_count: int, far: bool, phase: str) -> dict:
    _, aura, _, _, spells = spec.swing_cleave
    start, end = f'{phase} start', f'{phase} end'
    pair = lambda index: [hit_label(spec, index, start), hit_label(spec, index, end)]
    moments = (end,) if phase == 'control' else (start, end)
    return {'primary': pair(0), 'extras': [pair(index) for index in range(1, dummy_count)],
            'far': pair(dummy_count) if far else None,
            'hits': [swing_cleave_label(spec, SWING_CLEAVE_HITS, moment) for moment in (start, end)],
            'spells': [[swing_cleave_label(spec, f'spell {spell} spell_damage_count', moment)
                        for moment in (start, end)] for spell in spells],
            'presence': [swing_cleave_label(spec, 'on primary', moment) for moment in moments],
            'aura': [swing_cleave_label(spec, f'aura {aura} on primary', moment) for moment in moments],
            'aura_held': phase == 'arm',
            **({'dummy_auras': [{'labels': [swing_dummy_aura_label(spec, spell, effect, index, moment)
                                            for moment in moments], 'expected': amount}
                                for index in range(1, dummy_count) for spell, effect, amount in spec.swing_dummy_auras]}
               if spec.swing_dummy_auras else {})}


def fixed_count_swing_cleave(raw) -> tuple[int, int, int, int, tuple[int, ...]] | None:
    if raw is None:
        return None
    if not isinstance(raw, dict) or not SWING_CLEAVE_FIELDS <= set(raw) <= SWING_CLEAVE_FIELDS | SWING_CLEAVE_OPTIONAL:
        raise ValueError(f'fixed_count swing_cleave {raw!r} has the fields {sorted(SWING_CLEAVE_FIELDS)} and the '
                         f'optional {sorted(SWING_CLEAVE_OPTIONAL)}')
    return (int(raw['entry']), int(raw['aura']), int(raw['arm_wait_ms']), int(raw['control_ms']),
            tuple(int(spell) for spell in raw.get('creature_spells', ())))


def fixed_count_swing_dummy_auras(raw) -> tuple[tuple[int, int, int], ...]:
    fixtures = (raw or {}).get('dummy_auras', ())
    if not isinstance(fixtures, (list, tuple)) or any(
            not isinstance(fixture, dict) or set(fixture) != SWING_DUMMY_AURA_FIELDS for fixture in fixtures):
        raise ValueError(f'fixed_count swing_cleave dummy_auras {fixtures!r} is a list of objects with exactly the '
                         f'fields {sorted(SWING_DUMMY_AURA_FIELDS)}')
    return tuple((int(fixture['spell']), int(fixture['effect']), int(fixture['amount'])) for fixture in fixtures)


def gate_spec(spec: FixedTargetCountSpec) -> FixedTargetCountSpec:
    _, metric, spell = spec.gate
    return replace(spec, metric=metric, target_rank=spell, caster_entry=None)


def fixed_target_count_scenario(class_file: dict, spec: FixedTargetCountSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'fixed_count', spec.quote, spec.expected)
    if spec.cast_target not in (TARGET, CASTER):
        raise ValueError(f'{spec.spell} fixed_count casts at {TARGET} or {CASTER}, not {spec.cast_target!r}')
    if spec.layout not in ('', CASTER) or spec.settle_ms < 0:
        raise ValueError(f'{spec.spell} fixed_count layout {spec.layout!r} is not the caster, or its settle is '
                         f'negative')
    if any(stacks < 1 for _, stacks in spec.post_cast_auras):
        raise ValueError(f'{spec.spell} fixed_count post_cast_auras set at least one stack')
    if spec.headroom is not None and (spec.uncapped or spec.headroom < 1):
        raise ValueError(f'{spec.spell} fixed_count states a headroom of {spec.headroom} for a capped count only')
    if not spec.far_dummy and (spec.pull_reads or spec.push_reads):
        raise ValueError(f'{spec.spell} fixed_count reads pulls against a far dummy it does not place')
    if spec.pull_reads and spec.push_reads:
        raise ValueError(f'{spec.spell} fixed_count reads either pulls or pushes, not both')
    if spec.behind_yd is not None and not 0 < spec.behind_yd <= spec.radius:
        raise ValueError(f'{spec.spell} fixed_count behind_yd {spec.behind_yd!r} must lie inside the radius '
                         f'{spec.radius:g} yd, where only the facing keeps it unhit')
    if spec.cluster_yd is not None and (spec.cast_target == CASTER or spec.layout == CASTER
                                        or not 0 < spec.cluster_yd < spec.radius or not spec.primary_distance_reads):
        raise ValueError(f'{spec.spell} fixed_count clusters its dummies within {spec.cluster_yd} yd of the primary '
                         f'only around a target, inside the radius and with the primary distances read')
    if spec.gate is not None and (spec.gate[0] not in GATE_ARMS or not spec.uncapped or spec.expected < 2
                                  or spec.gate[1] not in HIT_METRICS or not spec.count_primary):
        raise ValueError(f'{spec.spell} fixed_count gate {spec.gate!r} needs an arm of {GATE_ARMS}, a metric of '
                         f'{sorted(HIT_METRICS)}, an uncapped count of every dummy and a gate of at least 2')
    if spec.swing_cleave is not None and (
            spec.spell in spec.learn or spec.repeats != 1 or spec.metric != 'spell_damage_count'
            or spec.count_primary or spec.gate is not None or spec.cast_target != TARGET or spec.layout
            or spec.behind_yd is not None or spec.pull_reads or spec.push_reads or spec.settle_ms <= 0
            or spec.uncapped or min(spec.swing_cleave[2:4]) <= 0):
        raise ValueError(f'{spec.spell} fixed_count swing_cleave learns {spec.spell} itself between its control and '
                         f'arm phases: one cast at the primary, spell_damage_count, a positive settle_ms, '
                         f'arm_wait_ms and control_ms, a capped count, and no gate, count_primary, layout, behind_yd '
                         f'or distance reads')
    if spec.swing_ms < 0 or spec.swing_ms and (spec.cast_target != TARGET or spec.layout or spec.swing_cleave
                                               or spec.gate is not None):
        raise ValueError(f'{spec.spell} fixed_count swing_ms {spec.swing_ms} replaces each cast with an auto attack '
                         f'on the primary: a positive time, cast_target {TARGET}, no layout, swing_cleave or gate')
    if spec.dummy_distance is not None and (spec.cast_target == CASTER or spec.layout == CASTER
                                            or spec.behind_yd is not None or spec.swing_cleave or spec.swing_ms):
        raise ValueError(f'{spec.spell} fixed_count dummy_distance stands the primary away from the caster, which '
                         f'needs a cast at the primary, no caster layout, behind_yd, swing_cleave or swing_ms')
    headroom = 0 if spec.uncapped else (COUNT_HEADROOM if spec.headroom is None else spec.headroom)
    dummy_count = spec.expected + 1 + headroom
    if spec.gate is not None:
        dummy_count = spec.expected - 1 if spec.gate[0] == GATE_BELOW else spec.expected
    if spec.cast_target == CASTER or spec.layout == CASTER:
        distances = [spec.radius * (index + 1) / (dummy_count + 1) for index in range(dummy_count)]
        distances.append(spec.radius + FIXED_COUNT_FAR_MARGIN_YD)
    else:
        primary_distance = (3.0 if spec.dummy_distance is None
                            else dummy_placement(records, spec.spell, spec.dummy_distance, None))
        spread = spec.radius if spec.cluster_yd is None else spec.cluster_yd
        distances = [primary_distance] + [
            primary_distance + spread * (index / dummy_count) for index in range(1, dummy_count)]
        distances.append(primary_distance + spec.radius + FIXED_COUNT_FAR_MARGIN_YD)
    far_index = dummy_count
    placed = far_index + 1 if spec.far_dummy else dummy_count
    distances = distances[:placed]
    relocation = []
    if spec.behind_yd is not None:
        shift = 2 * spec.behind_yd
        distances = [distance + shift for distance in distances] + [spec.behind_yd]
        relocation = [{'action': 'relocate', 'actor': CASTER, 'dx': shift}]
    last_index = len(distances) - 1
    creatures = [dummy_fixture(index, class_file, distances[index]) for index in range(last_index + 1)]
    if spec.dummy_entry is not None:
        creatures = [{**creature, 'entry': spec.dummy_entry} for creature in creatures]
    primary_distances = [f'{spec.spell} {dummy_id(index)} distance_2d primary'
                         for index in range(1, dummy_count)] if spec.primary_distance_reads else []

    facts = facts_of(records, spec.cast_spell)
    wait_ms = facts.cast_time_ms + CAST_MARGIN_MS
    per_cast = None if spec.gate is not None or spec.swing_cleave else per_cast_model(spec, dummy_count, 'cast 0')
    gate_labels = [] if spec.gate is None else [hit_label(gate_spec(spec), index, GATE_MOMENT)
                                                 for index in range(dummy_count)]

    def distance_reads(moment: str) -> list[dict]:
        if not spec.pull_reads and not spec.push_reads:
            return []
        return [measurement(pull_label(spec, index, moment), dummy_id(index), 'distance_2d', target=CASTER)
                for index in range(last_index + 1)]

    def cast_steps() -> list[dict]:
        steps = per_cast_reads(spec, dummy_count, 0) if per_cast else []
        steps += [measurement(label, dummy_id(index), 'distance_2d', target=dummy_id(0))
                  for index, label in enumerate(primary_distances, start=1)]
        steps += distance_reads(BEFORE)
        for cast in range(1, spec.repeats + 1):
            if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
                steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
            steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.cast_spell})
            steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': 0} for aura in spec.clear_auras]
            steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': stacks}
                      for aura, stacks in spec.auras]
            steps += required_aura_steps(facts)
            if spec.cast_target_health_pct is not None:
                steps.append(fixture_health_step(spec.cast_target, spec.cast_target_health_pct))
            cast_target = dummy_id(0) if spec.cast_target == TARGET else spec.cast_target
            if spec.select_primary:
                steps.append({'action': 'select', 'actor': CASTER, 'target': dummy_id(0)})
            steps += ([{'action': 'attack', 'actor': CASTER, 'target': cast_target},
                       {'action': 'wait', 'label': f'cast {cast} swings', 'ms': spec.swing_ms},
                       {'action': 'stop_attack', 'actor': CASTER}] if spec.swing_ms else
                      [{'action': 'cast', 'actor': CASTER, 'spell': spec.cast_spell, 'target': cast_target}])
            steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': stacks}
                      for aura, stacks in spec.post_cast_auras]
            steps.append({'action': 'wait', 'ms': wait_ms})
            if spec.settle_ms:
                steps.append({'action': 'wait', 'label': f'cast {cast} settle', 'ms': spec.settle_ms})
            if per_cast:
                steps += per_cast_reads(spec, dummy_count, cast)
        return steps

    def swing_cleave_steps() -> list[dict]:
        _, _, arm_wait_ms, control_ms, _ = spec.swing_cleave
        steps = [measurement(label, dummy_id(index), 'distance_2d', target=dummy_id(0))
                 for index, label in enumerate(primary_distances, start=1)]
        steps += [{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.cast_spell},
                  {'action': 'cast', 'actor': CASTER, 'spell': spec.cast_spell, 'target': dummy_id(0)},
                  *[{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': 1, 'target': dummy_id(index),
                     'caster': CASTER, 'effect': effect, 'amount': amount}
                    for index in range(1, dummy_count) for spell, effect, amount in spec.swing_dummy_auras],
                  {'action': 'attack', 'actor': CASTER, 'target': dummy_id(0), 'pet': True},
                  {'action': 'wait', 'ms': wait_ms}]
        steps += swing_cleave_reads(spec, last_index + 1, 'control start', False)
        steps.append({'action': 'wait', 'label': 'control', 'ms': control_ms})
        steps += swing_cleave_reads(spec, last_index + 1, 'control end', True, dummy_count)
        steps += [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell},
                  {'action': 'wait', 'label': 'arm wait', 'ms': arm_wait_ms}]
        steps += swing_cleave_reads(spec, last_index + 1, 'arm start', True, dummy_count)
        steps.append({'action': 'wait', 'label': 'arm', 'ms': spec.settle_ms})
        return steps + swing_cleave_reads(spec, last_index + 1, 'arm end', True, dummy_count)

    def measure() -> list[dict]:
        gate_reads = [] if spec.gate is None else [hit_measurement(gate_spec(spec), index, GATE_MOMENT)
                                                   for index in range(dummy_count)]
        return (distance_reads(AFTER) + [hit_measurement(spec, index, AFTER) for index in range(last_index + 1)]
                + gate_reads)

    final_moment = 'arm end' if spec.swing_cleave else AFTER
    extra_labels = [hit_label(spec, index, final_moment)
                    for index in range(0 if spec.count_primary else 1, dummy_count)]
    far_label = hit_label(spec, far_index, final_moment) if spec.far_dummy else None
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour fixed count',
        'contract': f'{spec.repeats} casts{" at the caster" if spec.cast_target == CASTER else ""}, "ever hit at '
                    f'least once" per dummy, single phase (the breadth is '
                    f'inherent to the cast, not gated by a separate passive learn), '
                    f'{spec.expected + headroom} candidates inside the radius for {spec.expected} stated, '
                    + (f'plus one dummy '
                       f'{FIXED_COUNT_FAR_MARGIN_YD:g} yd beyond the radius that must stay unhit, proving the limit '
                       f'and not only the count' if spec.far_dummy else 'with no dummy beyond the radius')
                    + (f', and one dummy {spec.behind_yd:g} yd behind the caster, inside the radius, that must stay '
                       f'unhit, proving the facing (every dummy spawns {2 * spec.behind_yd:g} yd further out and the '
                       f'caster steps that far forward along its facing before the casts)'
                       if spec.behind_yd is not None else '')
                    + f': {spec.radius_reason}',
        'players': [player_fixture(class_file)],
        'creatures': creatures,
        'steps': base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spell}
                                           for spell in dict.fromkeys((*spec.learn, spec.cast_spell,
                                                                       *(spell for spell, _ in spec.setup_casts)))] +
                 relocation + [step for spell, target in spec.setup_casts
                               for step in hit_ratio_cast(records, spell, CASTER, target)] +
                 (swing_cleave_steps() if spec.swing_cleave else cast_steps() + measure())}
    if spec.settle_ms or spec.swing_ms:
        timed(scenario, waited_ms(scenario['steps']))
    label = f'{count_label_prefix(spec)} behaviour_fixed_count'
    within = spec.radius if spec.cluster_yd is None else spec.cluster_yd
    if primary_distances:
        scenario['contract'] += (f' Every additional dummy\'s distance to the primary is read before the casts and '
                                 f'must be under {within:g} yd.')
    if spec.dummy_distance is not None:
        scenario['contract'] += (f' The primary dummy stands {float(spec.dummy_distance):g} yd from the caster, the '
                                 f'other dummies beyond it on the same line.')
    model = {'kind': 'fixed_count', 'dummy_labels': extra_labels, 'far_label': far_label, 'expected': spec.expected,
             'headroom': headroom, 'quote': entry.quote}
    if spec.uncapped:
        model['all_offered'] = True
    if spec.gate is not None:
        arm, metric, spell = spec.gate
        model.update({'expected': len(extra_labels), 'gate': {'arm': arm, 'labels': gate_labels}})
        scenario['contract'] += (f' Gate arm {arm}: {dummy_count} dummies inside the radius, '
                                 f'{"one fewer than" if arm == GATE_BELOW else "exactly"} the {spec.expected} the '
                                 f'tooltip names; every one must be struck, and {metric} of {spell} on each must read '
                                 f'{"0 (the outcome stays off below the gate)" if arm == GATE_BELOW else "above 0"}.')
    if spec.behind_yd is not None:
        model['behind_label'] = hit_label(spec, last_index, AFTER)
    if spec.swing_ms:
        scenario['contract'] += (f' Swing route: each cast is the caster\'s own auto attack on the primary for '
                                 f'{spec.swing_ms} ms, then a stop; every {spec.target_rank} that a landed swing '
                                 f'triggers belongs to that cast.')
    if spec.swing_cleave:
        entry_id, aura, arm_wait_ms, control_ms, spells = spec.swing_cleave
        model['swing_cleave'] = {phase: swing_cleave_phase(spec, dummy_count, spec.far_dummy, phase)
                                 for phase in SWING_CLEAVE_PHASES}
        if spec.swing_dummy_auras:
            model['fixtures'] = {'unit': 'extra dummies', 'auras': [f'{spell} effect {effect} amount {amount}'
                                                                    for spell, effect, amount in spec.swing_dummy_auras]}
        scenario['contract'] += (
            f' Swing cleave: one cast of {spec.cast_spell} and a pet attack command send creature {entry_id} at the '
            f'primary (the caster does not attack); a control phase of {control_ms} ms without {spec.spell} must show '
            f'{aura} absent on it and no {spec.target_rank} hit on '
            f'any dummy, then {spec.spell} is learned, {arm_wait_ms} ms pass for {aura} to reach it, and over '
            f'{spec.settle_ms} ms the extra dummies together must take {spec.expected} {spec.target_rank} hit per '
            f'landed hit of the creature ({SWING_CLEAVE_HITS} of entry {entry_id}), the primary and the far dummy '
            f'none. Each phase needs the creature on the primary and at least one landed hit, or the check is '
            f'unmeasured.' + (f' Fixture auras {list(spec.swing_dummy_auras)} (spell, effect, amount) are set by the '
                              f'harness on every extra dummy only, never the primary or the far dummy, before the '
                              f'attack, and each read (aura_amount) must equal its amount in every phase.'
                              if spec.swing_dummy_auras else '')
            + (f' The damage the creature\'s own spells {", ".join(map(str, spells))} deal is read in '
                              f'each phase (spell_damage_count by caster entry).' if spells else ''))
    if per_cast:
        model['per_cast'] = per_cast
    if primary_distances:
        model.update({'primary_distances': primary_distances, 'radius': within})
    if spec.pull_reads:
        model['pull'] = {'near': [[pull_label(spec, index, BEFORE), pull_label(spec, index, AFTER)]
                                  for index in range(dummy_count)],
                         'far': [pull_label(spec, far_index, BEFORE), pull_label(spec, far_index, AFTER)],
                         'minimum_yd': PULL_MINIMUM_YD, 'still_yd': PULL_STILL_YD}
    if spec.push_reads:
        model['push'] = {'near': [[pull_label(spec, index, BEFORE), pull_label(spec, index, AFTER)]
                                  for index in range(dummy_count)],
                         'far': [pull_label(spec, far_index, BEFORE), pull_label(spec, far_index, AFTER)],
                         'minimum_yd': PULL_MINIMUM_YD, 'still_yd': PULL_STILL_YD}
        scenario['contract'] += (f' Every dummy\'s distance to the caster is read before the casts and after them: '
                                 f'each one inside the area must end at least {PULL_MINIMUM_YD:g} yd farther, the '
                                 f'one beyond it must move less than {PULL_STILL_YD:g} yd.')
    expectation = Expectation(label, BEHAVIOUR_FIXED_COUNT, spec.spell, spec.target_rank, None, str(spec.expected),
                              prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


PARTY_STAT_RATIO_SETTLE_MS = 2000
PARTY_ALLY_NEAR_DISTANCE_YD = 3.0
PARTY_ALLY_FAR_MARGIN_YD = 15.0


@dataclass(frozen=True)
class PartyStatRatioSpec:
    spell: int
    name: str
    quote: str
    expected: float
    metric: str
    metric_fields: tuple[tuple[str, object], ...] = ()
    radius: float | None = None
    radius_reason: str = ''
    near_distance: float = PARTY_ALLY_NEAR_DISTANCE_YD
    far_margin: float = PARTY_ALLY_FAR_MARGIN_YD
    needs_dummy_target: bool = False
    settle_ms: int = PARTY_STAT_RATIO_SETTLE_MS
    relation: str | None = None
    label_suffix: str = ''
    raid: bool = False


ADDITIVE_RELATION = 'additive'
PARTY_RAID_FILLERS = ('ally2', 'ally3', 'ally4', 'ally5')
RELOCATE_STEP_LIMIT_YD = 20.0


def relocate_steps(actor: str, distance: float) -> list[dict]:
    steps = []
    remaining = distance
    while remaining > 0:
        chunk = min(remaining, RELOCATE_STEP_LIMIT_YD)
        steps.append({'action': 'relocate', 'actor': actor, 'dx': chunk})
        remaining -= chunk
    return steps


def party_ally_id(index: int) -> str:
    return 'ally' if index == 0 else 'ally_far'


def party_ally_fixture(index: int, class_file: dict) -> dict:
    fixture = player_fixture(class_file)
    fixture['id'] = party_ally_id(index)
    return fixture


def party_stat_label(spec: PartyStatRatioSpec, ally: str, moment: str) -> str:
    return f'{spec.spell} {ally} {spec.metric} {moment}'


def party_stat_measurement(spec: PartyStatRatioSpec, ally: str, moment: str) -> tuple[str, dict]:
    label = party_stat_label(spec, ally, moment)
    fields = dict(spec.metric_fields)
    if spec.needs_dummy_target:
        fields['target'] = dummy_id(0)
    return label, measurement(label, ally, spec.metric, **fields)


def party_stat_ratio_scenario(class_file: dict, spec: PartyStatRatioSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'party_stat_ratio', spec.quote, spec.expected)
    far = spec.radius is not None
    allies = [party_ally_fixture(0, class_file)] + ([party_ally_fixture(1, class_file)] if far else [])
    creatures = [dummy_fixture(0, class_file, 5.0)] if spec.needs_dummy_target else []

    near_before_label, near_before_step = party_stat_measurement(spec, party_ally_id(0), BEFORE)
    near_after_label, near_after_step = party_stat_measurement(spec, party_ally_id(0), AFTER)
    far_before_label = far_after_label = None
    far_before_steps: list[dict] = []
    far_after_steps: list[dict] = []
    if far:
        far_before_label, far_before_step = party_stat_measurement(spec, party_ally_id(1), BEFORE)
        far_after_label, far_after_step = party_stat_measurement(spec, party_ally_id(1), AFTER)
        far_before_steps = [far_before_step]
        far_after_steps = [far_after_step]

    fillers = PARTY_RAID_FILLERS if spec.raid else ()
    position_steps = [{'action': 'group', 'actor': CASTER, 'target': filler} for filler in fillers]
    position_steps += relocate_steps(party_ally_id(0), spec.near_distance) + [
        {'action': 'group', 'actor': CASTER, 'target': party_ally_id(0)}]
    if far:
        position_steps += relocate_steps(party_ally_id(1), spec.radius + spec.far_margin) + [
            {'action': 'group', 'actor': CASTER, 'target': party_ally_id(1)}]

    radius_clause = (f'; a second ally beyond the {spec.radius:g} yd radius must show no change ('
                     f'{spec.radius_reason})') if far else '; raid- or party-wide, no distance token in the tooltip'
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour party stat ratio',
        'contract': f'No-combat with/without check: {spec.metric} measured on a grouped, non-caster ally before '
                    f'and after {spec.spell} is learned on the caster, settling {spec.settle_ms} ms for the aura '
                    f'to propagate{radius_clause}.',
        'players': [player_fixture(class_file)] + allies + [{**player_fixture(class_file), 'id': filler}
                                                            for filler in fillers],
        'creatures': creatures,
        'steps': base_steps(class_file) + position_steps + [near_before_step] + far_before_steps +
                 [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell},
                  {'action': 'wait', 'ms': spec.settle_ms}] +
                 [near_after_step] + far_after_steps}
    model = {'kind': 'party_stat_ratio', 'near_before_label': near_before_label,
             'near_after_label': near_after_label, 'far_before_label': far_before_label,
             'far_after_label': far_after_label, 'expected': spec.expected, 'metric': spec.metric,
             'quote': entry.quote}
    if spec.relation is not None:
        if spec.relation != ADDITIVE_RELATION:
            raise ValueError(f'{spec.spell} party_stat_ratio relation {spec.relation!r} is not {ADDITIVE_RELATION!r}')
        model['relation'] = spec.relation
    if spec.raid:
        scenario['contract'] += (f' {len(fillers)} other players fill the party first, so grouping the measured '
                                 f'ally converts it to a raid: the ally is a raid member outside the caster\'s '
                                 f'subgroup.')
    label = f'{spec.spell} behaviour_party_stat_ratio' + (f' {spec.label_suffix}' if spec.label_suffix else '')
    expectation = Expectation(label, BEHAVIOUR_PARTY_STAT_RATIO, spec.spell, spec.spell, None, str(spec.expected),
                              prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def party_stat_ratio_spec(entry: dict) -> PartyStatRatioSpec:
    return PartyStatRatioSpec(entry['spell'], entry['name'], entry['quote'], entry['expected'], entry['metric'],
                              tuple(entry.get('metric_fields', {}).items()), entry.get('radius'),
                              entry.get('radius_reason', ''),
                              entry.get('near_distance', PARTY_ALLY_NEAR_DISTANCE_YD),
                              entry.get('far_margin', PARTY_ALLY_FAR_MARGIN_YD),
                              entry.get('needs_dummy_target', False),
                              entry.get('settle_ms', PARTY_STAT_RATIO_SETTLE_MS), entry.get('relation'),
                              entry.get('label_suffix', ''), bool(entry.get('raid', False)))


NEARBY_ALLY_DISTANCE_YD = 3.0
NEARBY_ALLY_TRIGGER_DISTANCE_YD = 3.0


def nearby_ally_id(index: int) -> str:
    return f'nearby_ally{index}'


def nearby_ally_fixture(index: int, class_file: dict) -> dict:
    fixture = player_fixture(class_file)
    fixture['id'] = nearby_ally_id(index)
    return fixture


@dataclass(frozen=True)
class AllyHealBreadthSpec:
    spell: int
    name: str
    quote: str
    expected: int
    heal_spell: int
    trigger_spell: int
    radius_reason: str
    near_distance: float = NEARBY_ALLY_DISTANCE_YD
    repeats: int = 5


def ally_heal_label(spec: AllyHealBreadthSpec, index: int, moment: str) -> str:
    return f'{spec.spell} {nearby_ally_id(index)} spell_heal_count {moment}'


def ally_heal_measurement(spec: AllyHealBreadthSpec, index: int, moment: str) -> dict:
    label = ally_heal_label(spec, index, moment)
    return measurement(label, CASTER, 'spell_heal_count', spell=spec.heal_spell, target=nearby_ally_id(index))


def ally_heal_breadth_scenario(class_file: dict, spec: AllyHealBreadthSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'count', spec.quote, spec.expected)
    class_file = armed_for(class_file, records, spec.trigger_spell)
    allies = [nearby_ally_fixture(index, class_file) for index in range(spec.expected)]
    creatures = [dummy_fixture(0, class_file, NEARBY_ALLY_TRIGGER_DISTANCE_YD)]

    facts = facts_of(records, spec.trigger_spell)
    wait_ms = facts.cast_time_ms + CAST_MARGIN_MS

    def cast_steps() -> list[dict]:
        steps = []
        for _ in range(spec.repeats):
            if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
                steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
            steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.trigger_spell})
            steps += required_aura_steps(facts)
            steps.append({'action': 'cast', 'actor': CASTER, 'spell': spec.trigger_spell, 'target': dummy_id(0)})
            steps.append({'action': 'wait', 'ms': wait_ms})
        return steps

    def measure(moment: str) -> list[dict]:
        return [ally_heal_measurement(spec, index, moment) for index in range(spec.expected)]

    def activation_steps() -> list[dict]:
        aura = facts_of(records, spec.spell)
        if aura.passive:
            return []
        steps = [{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.spell}]
        if aura.mana_cost > 0 and not aura.mana_cost_percentage and not aura.mana_cost_per_level:
            steps.extend(pay_power_steps(aura.power_type, aura.mana_cost))
        return steps + required_aura_steps(aura) + [
            {'action': 'cast', 'actor': CASTER, 'spell': spec.spell, 'target': CASTER},
            {'action': 'wait', 'ms': aura.cast_time_ms + CAST_MARGIN_MS}]

    position_steps = []
    for index in range(spec.expected):
        position_steps += relocate_steps(nearby_ally_id(index), spec.near_distance) + [
            {'action': 'group', 'actor': CASTER, 'target': nearby_ally_id(index)}]

    before_labels = [ally_heal_label(spec, index, BEFORE) for index in range(spec.expected)]
    after_labels = [ally_heal_label(spec, index, AFTER) for index in range(spec.expected)]
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour ally heal breadth',
        'contract': f'{spec.repeats} casts of {spec.trigger_spell} per phase, before without {spec.spell} known '
                    f'and after with it learned and, unless passive, cast on the caster, counting spell_heal_count '
                    f'of {spec.heal_spell} toward {spec.expected} grouped, non-caster ally fixtures '
                    f'{spec.near_distance:g} yd from the caster: '
                    f'{spec.radius_reason}',
        'players': [player_fixture(class_file)] + allies,
        'creatures': creatures,
        'steps': base_steps(class_file) + position_steps +
                 [{'action': 'learn', 'actor': CASTER, 'spell': spec.trigger_spell}] +
                 cast_steps() + measure(BEFORE) +
                 [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}] + activation_steps() + cast_steps() +
                 measure(AFTER)}
    label = f'{spec.spell} behaviour_count'
    model = {'kind': 'count', 'dummy_labels': list(zip(before_labels, after_labels)), 'expected': spec.expected,
             'all_offered': True, 'quote': entry.quote}
    expectation = Expectation(label, BEHAVIOUR_COUNT, spec.spell, spec.trigger_spell, None, str(spec.expected),
                              prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def ally_heal_breadth_spec(entry: dict) -> AllyHealBreadthSpec:
    return AllyHealBreadthSpec(entry['spell'], entry['name'], entry['quote'], entry['expected'], entry['heal_spell'],
                               entry['trigger_spell'], entry.get('radius_reason', ''),
                               entry.get('near_distance', NEARBY_ALLY_DISTANCE_YD), entry.get('repeats', 5))


@dataclass(frozen=True)
class HealingRatioTarget:
    spell: int
    name: str
    method: str = 'cast'
    effect: int = 0


def healing_ratio_target(raw) -> HealingRatioTarget:
    if len(raw) == 2:
        rank_id, name = raw
        return HealingRatioTarget(rank_id, name)
    rank_id, name, extra = raw
    return HealingRatioTarget(rank_id, name, extra.get('method', 'cast'), extra.get('effect', 0))


@dataclass(frozen=True)
class HealingRatioSpec:
    spell: int
    name: str
    quote: str
    expected: float
    targets: tuple[HealingRatioTarget, ...]


def healing_ratio_scenario(class_file: dict, spec: HealingRatioSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'ratio', spec.quote, spec.expected)

    def label(target: HealingRatioTarget, moment: str) -> str:
        if target.method == 'effect_value':
            return f'{spec.spell} {target.spell} spell_effect_value {moment}'
        if target.method == 'taken':
            return f'{spec.spell} {target.spell} spell_healing_taken {moment}'
        return f'{spec.spell} {target.spell} spell_healing_done {moment}'

    def cast_all() -> list[dict]:
        steps = []
        for target in spec.targets:
            if target.method not in ('cast', 'taken'):
                continue
            facts = facts_of(records, target.spell)
            if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
                steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
            steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': target.spell})
            steps += required_aura_steps(facts)
            steps.append({'action': 'cast', 'actor': CASTER, 'spell': target.spell, 'target': CASTER})
            steps.append({'action': 'wait', 'ms': facts.cast_time_ms + CAST_MARGIN_MS})
        return steps

    def measure(moment: str) -> list[dict]:
        steps = []
        for target in spec.targets:
            if target.method == 'effect_value':
                steps.append(measurement(label(target, moment), CASTER, 'spell_effect_value', spell=target.spell,
                                         effect=target.effect))
            elif target.method == 'taken':
                steps.append(measurement(label(target, moment), CASTER, 'spell_healing_taken', spell=target.spell,
                                         target=CASTER))
            else:
                steps.append(measurement(label(target, moment), CASTER, 'spell_healing_done', spell=target.spell,
                                         target=CASTER))
        return steps

    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour ratio',
        'contract': 'No-combat with/without check: healing of the named spells, measured before and after the '
                    'passive is learned.',
        'players': [player_fixture(class_file)],
        'steps': base_steps(class_file) + cast_all() + measure(BEFORE) +
                 [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}] + cast_all() + measure(AFTER)}
    expectations = []
    for target in spec.targets:
        model = {'kind': 'ratio', 'before_label': label(target, BEFORE), 'after_label': label(target, AFTER),
                 'expected': spec.expected, 'quote': entry.quote, 'target_name': target.name,
                 'metric': HEALING_RATIO_METRICS.get(target.method, 'spell_healing_done')}
        expectations.append(Expectation(f'{spec.spell} {target.spell} behaviour_ratio', BEHAVIOUR_RATIO, spec.spell,
                                        target.spell, None, str(spec.expected), prose_rule(entry.quote, spec.spell),
                                        model))
    return scenario, expectations


LEECH_RATIO_DAMAGE = 'damage'
LEECH_RATIO_HEAL = 'heal'


@dataclass(frozen=True)
class LeechRatioSpec:
    spell: int
    name: str
    quote: str
    target_rank: int
    expected_before: float
    expected_after: float


def leech_ratio_dummy_id(phase: str) -> str:
    return f'leech_{phase}'


def leech_ratio_label(spec: LeechRatioSpec, part: str, phase: str) -> str:
    return f'{spec.target_rank} {part} {phase}'


def leech_ratio_phase_steps(class_file: dict, facts, spec: LeechRatioSpec, phase: str) -> list[dict]:
    dummy_id = leech_ratio_dummy_id(phase)
    steps = []
    if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
        steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
    steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.target_rank})
    steps += required_aura_steps(facts)
    steps += required_target_health_steps(facts, dummy_id)
    steps.append({'action': 'cast', 'actor': CASTER, 'spell': spec.target_rank, 'target': dummy_id})
    steps.append({'action': 'wait', 'ms': facts.cast_time_ms + CAST_MARGIN_MS})
    steps.append(measurement(leech_ratio_label(spec, LEECH_RATIO_DAMAGE, phase), CASTER, 'spell_damage_total',
                             spell=spec.target_rank, target=dummy_id))
    steps.append(measurement(leech_ratio_label(spec, LEECH_RATIO_HEAL, phase), CASTER, 'spell_heal_total',
                             spell=spec.target_rank, target=CASTER))
    return steps


def leech_heal_modifier_factor(records: Records, class_file: dict) -> float:
    factor = 1.0
    for modifier in aura_modifiers(records, class_file.get('known_auras', []), class_file['level']):
        if modifier.applies_to == 'heal':
            factor *= (100 + modifier.percent) / 100
    return factor


SPELL_ATTR3_IGNORE_CASTER_MODIFIERS = 0x20000000
SPELL_ATTR6_IGNORE_HEALTH_MODIFIERS = 0x08000000


def ignores_caster_heal_modifiers(records: Records, spell_id: int) -> bool:
    return bool(records.field('Spell', spell_id, 'AttributesEx3') & SPELL_ATTR3_IGNORE_CASTER_MODIFIERS or
                records.field('Spell', spell_id, 'AttributesEx6') & SPELL_ATTR6_IGNORE_HEALTH_MODIFIERS)


def leech_ratio_scenario(class_file: dict, spec: LeechRatioSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'ratio', spec.quote, spec.expected_after)
    facts = facts_of(records, spec.target_rank)
    before_dummy = dict(creature_fixture(class_file)) | {'id': leech_ratio_dummy_id(BEFORE)}
    after_dummy = dict(creature_fixture(class_file)) | {'id': leech_ratio_dummy_id(AFTER)}
    heal_factor = leech_heal_modifier_factor(records, class_file)
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour leech ratio',
        'contract': f'Real cast of {spec.target_rank} against a dummy below its own TargetAuraState health '
                    f'threshold, once before {spec.name} is learned and once after, measuring the real heal and '
                    f'damage of the same cast, which share one random roll, so their ratio is exactly deterministic '
                    f'per cast once the reference character\'s own known heal-done modifiers are folded in.',
        'players': [player_fixture(class_file)],
        'creatures': [before_dummy, after_dummy],
        'steps': base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.target_rank}] +
                 leech_ratio_phase_steps(class_file, facts, spec, BEFORE) +
                 [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}] +
                 leech_ratio_phase_steps(class_file, facts, spec, AFTER)}
    expectations = [
        Expectation(f'{spec.spell} {spec.target_rank} leech_ratio before', BEHAVIOUR_RATIO, spec.spell,
                   spec.target_rank, None, str(spec.expected_before * heal_factor),
                   prose_rule('healing you equal to the damage dealt', spec.target_rank),
                   {'kind': 'leech_ratio', 'damage_label': leech_ratio_label(spec, LEECH_RATIO_DAMAGE, BEFORE),
                    'heal_label': leech_ratio_label(spec, LEECH_RATIO_HEAL, BEFORE), 'heal_baseline_label': None,
                    'expected': spec.expected_before * heal_factor, 'quote': 'healing you equal to the damage dealt',
                    'target_name': f'{spec.name} (before learning it)', 'metric': 'spell_heal_total'}),
        Expectation(f'{spec.spell} {spec.target_rank} leech_ratio after', BEHAVIOUR_RATIO, spec.spell,
                   spec.target_rank, None, str(spec.expected_after * heal_factor), prose_rule(entry.quote, spec.spell),
                   {'kind': 'leech_ratio', 'damage_label': leech_ratio_label(spec, LEECH_RATIO_DAMAGE, AFTER),
                    'heal_label': leech_ratio_label(spec, LEECH_RATIO_HEAL, AFTER),
                    'heal_baseline_label': leech_ratio_label(spec, LEECH_RATIO_HEAL, BEFORE),
                    'expected': spec.expected_after * heal_factor, 'quote': entry.quote,
                    'target_name': f'{spec.name} (after learning it)', 'metric': 'spell_heal_total'}),
    ]
    return scenario, expectations


def leech_ratio_spec(entry: dict) -> LeechRatioSpec:
    return LeechRatioSpec(entry['spell'], entry['name'], entry['quote'], entry['target_rank'],
                          entry['expected_before'], entry['expected_after'])


@dataclass(frozen=True)
class CastLeechRatioSpec:
    spell: int
    name: str
    quote: str
    heal_spell: int
    expected: float
    cast_spell: int = 0
    auras: tuple[tuple[int, int], ...] = ()
    label_suffix: str = ''
    damage_also_spell: int = 0
    prelude_casts: tuple[int, ...] = ()
    dummy_distance: float | None = None
    damage_spell: int = 0
    wait_ms: int = 0
    periodic_damage: bool = False

    def __post_init__(self):
        if not self.cast_spell:
            object.__setattr__(self, 'cast_spell', self.spell)
        if not self.damage_spell:
            object.__setattr__(self, 'damage_spell', self.cast_spell)
        if self.damage_also_spell and (self.auras or self.prelude_casts):
            raise ValueError(f'{self.spell} cast_leech_ratio: damage_also_spell has no control arm read')
        if isinstance(self.wait_ms, bool) or not isinstance(self.wait_ms, int) or self.wait_ms < 0:
            raise ValueError(f'{self.spell} cast_leech_ratio: wait_ms {self.wait_ms!r} is a whole number of ms from 0')
        if type(self.periodic_damage) is not bool or (self.periodic_damage and self.damage_also_spell):
            raise ValueError(f'{self.spell} cast_leech_ratio: periodic_damage is true or absent, without '
                             f'damage_also_spell')


def periodic_damage_links(records: Records, spec: CastLeechRatioSpec) -> list[tuple[int, int, int]]:
    links = [(spell, effect, int(records.field('Spell', spell, f'Effect[{effect}]')))
             for spell in dict.fromkeys((spec.spell, spec.cast_spell)) for effect in range(3)
             if int(records.field('Spell', spell, f'EffectTriggerSpell[{effect}]')) == spec.heal_spell]
    if not links:
        raise ValueError(f'{spec.spell} cast_leech_ratio periodic_damage {spec.heal_spell} is not triggered by any '
                         f'Spell.dbc effect of {spec.spell} or the cast spell {spec.cast_spell} (EffectTriggerSpell)')
    duration = int(records.duration_ms(spec.heal_spell))
    if spec.wait_ms < duration:
        raise ValueError(f'{spec.spell} cast_leech_ratio periodic_damage waits {spec.wait_ms} ms, less than the '
                         f'{duration} ms of {spec.heal_spell}\'s ticks')
    return links


def damage_spell_links(records: Records, spec: CastLeechRatioSpec) -> list[tuple[int, int]]:
    links = [(effect, int(records.field('Spell', spec.cast_spell, f'Effect[{effect}]'))) for effect in range(3)
             if int(records.field('Spell', spec.cast_spell, f'EffectTriggerSpell[{effect}]')) == spec.damage_spell]
    if not links:
        raise ValueError(f'{spec.spell} cast_leech_ratio damage_spell {spec.damage_spell} is not triggered by any '
                         f'Spell.dbc effect of the cast spell {spec.cast_spell} (EffectTriggerSpell)')
    return links


def cast_leech_ratio_scenario(class_file: dict, spec: CastLeechRatioSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'ratio', spec.quote, spec.expected)
    links = damage_spell_links(records, spec) if spec.damage_spell != spec.cast_spell else []
    facts = facts_of(records, spec.cast_spell)
    dummy = creature_fixture(class_file)
    if spec.dummy_distance is not None:
        dummy = creature_fixture(class_file, dummy_placement(records, spec.spell, spec.dummy_distance, None))
    periodic_links = periodic_damage_links(records, spec) if spec.periodic_damage else []
    heal_factor = (1.0 if spec.periodic_damage or ignores_caster_heal_modifiers(records, spec.heal_spell)
                  else leech_heal_modifier_factor(records, class_file))
    prefix = f'{spec.spell} cast_leech_ratio' + (f' {spec.label_suffix}' if spec.label_suffix else '')
    damage_label = f'{prefix} damage'
    heal_label = f'{prefix} heal'
    control_labels = (f'{prefix} control damage', f'{prefix} control heal') if spec.auras or spec.prelude_casts else None
    damage_also_label = f'{prefix} damage also' if spec.damage_also_spell else None

    def cast() -> list[dict]:
        steps = []
        if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
            steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
        steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.cast_spell})
        steps += required_aura_steps(facts)
        steps += required_target_health_steps(facts, dummy['id'])
        steps.append({'action': 'cast', 'actor': CASTER, 'spell': spec.cast_spell, 'target': dummy['id']})
        steps.append({'action': 'wait', 'ms': facts.cast_time_ms + CAST_MARGIN_MS})
        if spec.wait_ms:
            steps.append({'action': 'wait', 'label': f'{prefix} ticks', 'ms': spec.wait_ms})
        return steps

    def reads(labels: tuple[str, str]) -> list[dict]:
        also = ([measurement(damage_also_label, CASTER, 'spell_damage_total', spell=spec.damage_also_spell,
                             target=dummy['id'])] if damage_also_label else [])
        returned = (measurement(labels[1], CASTER, 'spell_damage_total', spell=spec.heal_spell, target=dummy['id'])
                    if spec.periodic_damage else
                    measurement(labels[1], CASTER, 'spell_heal_total', spell=spec.heal_spell, target=CASTER))
        return [measurement(labels[0], CASTER, 'spell_damage_total', spell=spec.damage_spell, target=dummy['id']),
                *also, returned]

    def prelude() -> list[dict]:
        steps = []
        for spell in spec.prelude_casts:
            steps += [{'action': 'learn', 'actor': CASTER, 'spell': spell},
                      {'action': 'reset_cooldown', 'actor': CASTER, 'spell': spell},
                      {'action': 'cast', 'actor': CASTER, 'spell': spell, 'target': CASTER},
                      {'action': 'wait', 'ms': facts_of(records, spell).cast_time_ms + GCD_WAIT_MS}]
        return steps

    steps = base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.cast_spell}]
    if control_labels:
        steps += cast() + reads(control_labels) + [{'action': 'wait', 'ms': GCD_WAIT_MS}]
        steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks}
                  for spell, stacks in spec.auras]
        steps += prelude()
    steps += cast() + reads((damage_label, heal_label))
    contract = (f'Single real cast of {spec.spell} against a dummy, measuring its own spell_damage_total and '
                f'the self-heal spell {spec.heal_spell}\'s spell_heal_total from that one cast, which share '
                f'the triggering hit\'s damage roll, so the heal/damage ratio is exactly deterministic once '
                f'the reference character\'s own known heal-done modifiers are folded in.')
    if control_labels and spec.prelude_casts:
        contract = (f'A cast of {spec.cast_spell} against a dummy without {list(spec.prelude_casts)} (the control, '
                    f'which must heal nothing with {spec.heal_spell}), then a real cast of {list(spec.prelude_casts)} '
                    f'on the caster and a second cast of {spec.cast_spell}; the second cast\'s damage and the '
                    f'{spec.heal_spell} healing it gives are read from the combat logs, the heal/damage ratio judged '
                    f'once the reference character\'s known heal-done modifiers are folded in.')
    elif control_labels:
        contract = (f'A cast of {spec.cast_spell} against a dummy without the auras {list(spec.auras)} (the control, '
                    f'which must heal nothing with {spec.heal_spell}), then one with them set on the caster; the '
                    f'second cast\'s damage and the {spec.heal_spell} healing it gives are read from the combat '
                    f'logs, the heal/damage ratio judged once the reference character\'s known heal-done modifiers '
                    f'are folded in.')
    if damage_also_label:
        contract = (f'Single real cast of {spec.cast_spell} against a dummy, measuring its own spell_damage_total, '
                    f'the spell_damage_total of the strike {spec.damage_also_spell} it lands with it, and the '
                    f'self-heal spell {spec.heal_spell}\'s spell_heal_total from that one cast; the heal is judged '
                    f'against the sum of both strikes\' damage, once the reference character\'s known heal-done '
                    f'modifiers are folded in.')
    if spec.damage_spell != spec.cast_spell:
        contract += (f' The damage read is the spell_damage_total of {spec.damage_spell}, the strike each cast of '
                     f'{spec.cast_spell} lands, not of {spec.cast_spell} itself (Spell.dbc {spec.cast_spell} '
                     + ', '.join(f'Effect[{effect}] {kind}' for effect, kind in links)
                     + f' -> {spec.damage_spell}).')
    if spec.wait_ms:
        contract += (f' Every cast is followed by {spec.wait_ms} ms over its periodic ticks before the damage and '
                     f'heal totals are read.')
    if spec.periodic_damage:
        contract += (f' The "heal" read is the periodic damage {spec.heal_spell} deals the dummy, not a heal '
                     f'(Spell.dbc ' + ', '.join(f'{spell} Effect[{effect}] {kind}' for spell, effect, kind
                                                in periodic_links)
                     + f' -> {spec.heal_spell}): its total over the wait is judged against the hit, with no heal-done '
                       f'modifier, and a run where it dealt nothing is unmeasured.')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour cast leech ratio'
                + (f' {spec.label_suffix}' if spec.label_suffix else ''),
        'contract': contract,
        'players': [player_fixture(class_file)],
        'creatures': [dummy],
        'steps': steps}
    model = {'kind': 'leech_ratio', 'damage_label': damage_label, 'heal_label': heal_label,
             'heal_baseline_label': None, 'expected': spec.expected * heal_factor,
             'quote': entry.quote, 'target_name': spec.name, 'metric': 'spell_heal_total'}
    if control_labels:
        model.update({'damage_baseline_label': control_labels[0], 'heal_baseline_label': control_labels[1],
                      'control_heal_label': control_labels[1]})
    if damage_also_label:
        model['damage_also_label'] = damage_also_label
    if spec.periodic_damage:
        model.update({'metric': 'spell_damage_total', 'periodic_damage': True})
    label = f'{spec.spell} {spec.heal_spell} behaviour_ratio' + (f' {spec.label_suffix}' if spec.label_suffix else '')
    expectation = Expectation(label, BEHAVIOUR_RATIO, spec.spell,
                              spec.heal_spell, None, str(spec.expected * heal_factor),
                              prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def cast_leech_ratio_spec(entry: dict) -> CastLeechRatioSpec:
    return CastLeechRatioSpec(entry['spell'], entry['name'], entry['quote'], entry['heal_spell'], entry['expected'],
                              entry.get('cast_spell', 0),
                              tuple((int(spell), int(stacks)) for spell, stacks in entry.get('auras', ())),
                              entry.get('label_suffix', ''), entry.get('damage_also_spell', 0),
                              tuple(int(spell) for spell in entry.get('prelude_casts', ())),
                              None if entry.get('dummy_distance') is None else float(entry['dummy_distance']),
                              int(entry.get('damage_spell', 0)), entry.get('wait_ms', 0),
                              entry.get('periodic_damage', False))


@dataclass(frozen=True)
class CastStatRatioSpec:
    spell: int
    name: str
    quote: str
    stat_metric: str
    expected: float
    effect: int = 0


def cast_stat_ratio_scenario(class_file: dict, spec: CastStatRatioSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'cast_stat_ratio', spec.quote, spec.expected)
    facts = facts_of(records, spec.spell)
    stat_label = f'{spec.spell} {spec.stat_metric} cast_stat_ratio stat'
    amount_label = f'{spec.spell} {spec.effect} aura_amount cast_stat_ratio amount'
    steps = base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}]
    if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
        steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
    steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.spell})
    steps += required_aura_steps(facts)
    steps.append(measurement(stat_label, CASTER, spec.stat_metric))
    steps.append({'action': 'cast', 'actor': CASTER, 'spell': spec.spell, 'target': CASTER})
    steps.append({'action': 'wait', 'ms': facts.cast_time_ms + CAST_MARGIN_MS})
    steps.append(measurement(amount_label, CASTER, 'aura_amount', spell=spec.spell, effect=spec.effect))
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour cast stat ratio',
        'contract': f'Real cast of {spec.spell} on the caster, measuring the caster\'s own {spec.stat_metric} stat '
                    f'right before the cast and the magnitude {spec.spell} applies to its own effect {spec.effect} '
                    f'aura on the caster right after, proving that magnitude tracks the stat (a script-computed '
                    f'amount, not a fixed Spell.dbc base point) rather than only matching it by the coincidence of '
                    f'the reference character\'s own fixed stat value.',
        'players': [player_fixture(class_file)],
        'steps': steps}
    label = f'{spec.spell} behaviour_ratio'
    model = {'kind': 'stat_ratio', 'stat_label': stat_label, 'amount_label': amount_label,
             'expected': spec.expected, 'quote': entry.quote, 'target_name': spec.name,
             'stat_metric': spec.stat_metric, 'metric': 'aura_amount'}
    expectation = Expectation(label, BEHAVIOUR_RATIO, spec.spell, spec.spell, None, str(spec.expected),
                              prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def cast_stat_ratio_spec(entry: dict) -> CastStatRatioSpec:
    return CastStatRatioSpec(entry['spell'], entry['name'], entry['quote'], entry['stat_metric'], entry['expected'],
                             entry.get('effect', 0))


@dataclass(frozen=True)
class HealthRatioSpec:
    spell: int
    name: str
    quote: str
    probe_spell: int
    levels: tuple[tuple[int, float], ...]


def health_ratio_label(spec: HealthRatioSpec, health_pct: int, moment: str) -> str:
    return f'{spec.spell} {health_pct} script_spell_damage_taken {moment}'


def health_threshold_ratio_scenario(class_file: dict, spec: HealthRatioSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'ratio', spec.quote, spec.levels[0][1])

    def measure(moment: str) -> list[dict]:
        steps = []
        for health_pct, _ in spec.levels:
            steps.append(fixture_health_step(CASTER, health_pct))
            steps.append(measurement(health_ratio_label(spec, health_pct, moment), CASTER,
                                      'script_spell_damage_taken', spell=spec.probe_spell, target=TARGET))
        return steps

    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour health ratio',
        'contract': 'No-combat with/without check: scripted spell damage taken at caster health 90%/50%/10%, '
                    'measured before and after the passive is learned, proving both the reduction and the '
                    '"while above 80% or below 20% health" gate.',
        'players': [player_fixture(class_file)],
        'creatures': [creature_fixture(class_file)],
        'steps': base_steps(class_file) + measure(BEFORE) +
                 [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}] + measure(AFTER)}
    expectations = []
    for health_pct, expected_ratio in spec.levels:
        model = {'kind': 'ratio', 'before_label': health_ratio_label(spec, health_pct, BEFORE),
                 'after_label': health_ratio_label(spec, health_pct, AFTER), 'expected': expected_ratio,
                 'quote': entry.quote, 'target_name': f'{health_pct}% health', 'metric': 'script_spell_damage_taken'}
        expectations.append(Expectation(f'{spec.spell} {health_pct} behaviour_ratio', BEHAVIOUR_RATIO, spec.spell,
                                        health_pct, None, str(expected_ratio), prose_rule(entry.quote, spec.spell),
                                        model))
    return scenario, expectations


def health_ratio_spec(entry: dict) -> HealthRatioSpec:
    return HealthRatioSpec(entry['spell'], entry['name'], entry['quote'], entry['probe_spell'],
                           tuple((pct, ratio) for pct, ratio in entry['levels']))


@dataclass(frozen=True)
class AuraSpreadSpec:
    spell: int
    name: str
    quote: str
    expected: int
    seed_spell: int
    aura_spell: int
    target_rank: int
    radius: float
    radius_reason: str
    repeats: int = 3
    first_tick: bool = False
    force_crit: str | None = None


SPREAD_CLEARANCE_YD = 5.0
SPREAD_EDGE_YD = 0.5


def spread_tick(records: Records, rank: int) -> tuple[int, int, float]:
    for effect in range(3):
        tick = records.field('Spell', rank, f'EffectTriggerSpell[{effect}]')
        amplitude = records.field('Spell', rank, f'EffectAmplitude[{effect}]')
        if tick and amplitude:
            radii = [records.radius(tick, index) for index in range(3)
                     if records.field('Spell', tick, f'EffectRadiusIndex[{index}]')]
            if not radii:
                raise NotModelled(f'{tick}, the periodic trigger of {rank}, has no radius')
            return effect, tick, max(radii)
    raise NotModelled(f'{rank} has no periodic trigger whose first tick can be read alone')


def spread_distances(primary: float, reach: float, radius: float, extras: int) -> list[float]:
    low, high = reach + SPREAD_CLEARANCE_YD, primary + radius - SPREAD_EDGE_YD
    if extras < 2 or high <= low:
        raise NotModelled(f'no {extras} dummies fit beyond the {reach:g} yd reach and within {radius:g} yd of the '
                          f'primary dummy')
    step = (high - low) / (extras - 1)
    return [low + step * index for index in range(extras)]


def aura_spread_label(spec: AuraSpreadSpec, index: int, moment: str) -> str:
    return f'{spec.spell} {dummy_id(index)} aura {moment}'


def aura_spread_scenario(class_file: dict, spec: AuraSpreadSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'count', spec.quote, spec.expected)
    primary_distance = cast_distance(records, spec.target_rank) if spec.force_crit else 3.0
    duration_ms = int(records.duration_ms(spec.target_rank))
    if spec.first_tick:
        dummy_count = spec.expected + 2
        tick_effect, tick_spell, reach = spread_tick(records, spec.target_rank)
        amplitude = int(records.amplitude_ms(spec.target_rank, tick_effect))
        distances = [primary_distance] + spread_distances(primary_distance, reach, spec.radius, dummy_count - 1)
        wait_ms = amplitude // 2
        settle_ms = duration_ms - wait_ms + CAST_MARGIN_MS
    else:
        dummy_count = spec.expected + (2 if spec.force_crit else 1)
        distances = [primary_distance] + [
            primary_distance + spec.radius * (index / dummy_count) for index in range(1, dummy_count)]
        wait_ms = duration_ms + CAST_MARGIN_MS
        settle_ms = 0
    creatures = [dummy_fixture(index, class_file, distances[index]) for index in range(dummy_count)]

    seed_facts = facts_of(records, spec.seed_spell)
    tempest_facts = facts_of(records, spec.target_rank)
    repeats = 1 if spec.first_tick else spec.repeats

    def power_step(facts) -> list[dict]:
        if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
            return pay_power_steps(facts.power_type, facts.mana_cost)
        return []

    def primary_hits(moment: str, edge: str) -> list[dict]:
        if not spec.first_tick:
            return []
        return [measurement(f'{spec.spell} primary hits {moment} {edge}', CASTER, 'spell_damage_count',
                            spell=tick_spell, target=dummy_id(0))]

    def cast_steps(moment: str) -> list[dict]:
        steps = []
        for _ in range(repeats):
            steps += power_step(seed_facts)
            steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.seed_spell})
            steps += required_aura_steps(seed_facts)
            steps.append({'action': 'cast', 'actor': CASTER, 'spell': spec.seed_spell, 'target': dummy_id(0)})
            steps.append({'action': 'wait', 'ms': seed_facts.cast_time_ms + CAST_MARGIN_MS})
            steps.append({'action': 'wait', 'label': 'Global cooldown', 'ms': GCD_WAIT_MS})
            steps += power_step(tempest_facts)
            steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.target_rank})
            steps += required_aura_steps(tempest_facts)
            steps += primary_hits(moment, 'start')
            steps.append({'action': 'cast', 'actor': CASTER, 'spell': spec.target_rank}
                         | ({'target': dummy_id(0)} if spec.force_crit else {}))
            steps.append({'action': 'wait', 'ms': wait_ms})
            steps += primary_hits(moment, 'end')
        return steps

    def measure(moment: str) -> list[dict]:
        reads = [measurement(aura_spread_label(spec, index, moment), dummy_id(index), 'aura', spell=spec.aura_spell,
                             caster=CASTER)
                 for index in range(1, dummy_count)]
        settle = settle_ms and moment == BEFORE
        return reads + ([{'action': 'wait', 'label': 'periodic buff end', 'ms': settle_ms}] if settle else [])

    before_labels = [aura_spread_label(spec, index, BEFORE) for index in range(1, dummy_count)]
    after_labels = [aura_spread_label(spec, index, AFTER) for index in range(1, dummy_count)]
    learn_ranks = [{'action': 'learn', 'actor': CASTER, 'spell': rank}
                  for rank in dict.fromkeys((spec.seed_spell, spec.target_rank))]
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour count',
        'contract': (f'one seed+cast per phase: seed {spec.seed_spell} on the primary dummy, cast {spec.target_rank} '
                     f'and count the afflicted dummies after the first hit of {tick_spell} on the primary dummy, '
                     f'with one dummy beyond the stated count, all beyond its reach: {spec.radius_reason}'
                     if spec.first_tick else
                     f'{spec.repeats} seed+cast cycles per phase: seed {spec.seed_spell} on the primary dummy, cast '
                     f'{spec.target_rank} and wait its full periodic buff, then count newly-afflicted nearby '
                     f'dummies: {spec.radius_reason}'),
        'players': [spread_player(class_file, spec)],
        'creatures': creatures,
        'steps': base_steps(class_file) + learn_ranks + cast_steps(BEFORE) + measure(BEFORE) +
                 [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}] + cast_steps(AFTER) + measure(AFTER)}
    if spec.force_crit:
        scenario['contract'] += (f'; {spec.target_rank} is cast at the primary dummy with the '
                                 f'{FORCE_CRIT_RATINGS[spec.force_crit]} fixture at {FORCED_CRIT_RATING}, so every '
                                 f'hit on it is a critical strike in both phases')
    label = f'{spec.spell} behaviour_count'
    model = {'kind': 'count', 'dummy_labels': list(zip(before_labels, after_labels)), 'expected': spec.expected,
             'headroom': dummy_count - 1 - spec.expected, 'quote': entry.quote}
    if spec.first_tick:
        model['primary_hits'] = [[f'{spec.spell} primary hits {moment} {edge}' for edge in ('start', 'end')]
                                 for moment in (BEFORE, AFTER)]
    expectation = Expectation(label, BEHAVIOUR_COUNT, spec.spell, spec.target_rank, None, str(spec.expected),
                              prose_rule(entry.quote, spec.spell), model)
    return (timed(scenario, waited_ms(scenario['steps'])) if spec.first_tick else scenario), [expectation]


def spread_player(class_file: dict, spec: AuraSpreadSpec) -> dict:
    player = player_fixture(class_file)
    return {**player, FORCE_CRIT_RATINGS[spec.force_crit]: FORCED_CRIT_RATING} if spec.force_crit else player


def aura_spread_spec(entry: dict) -> AuraSpreadSpec:
    force_crit = entry.get('force_crit')
    if force_crit is not None and (force_crit not in FORCE_CRIT_RATINGS or entry.get('first_tick', False)):
        raise ValueError(f'{entry["spell"]} spread force_crit is one of {sorted(FORCE_CRIT_RATINGS)}, without '
                         f'first_tick, not {force_crit!r}')
    return AuraSpreadSpec(entry['spell'], entry['name'], entry['quote'], entry['expected'], entry['seed_spell'],
                          entry['aura_spell'], entry['target_rank'], entry['radius'], entry['radius_reason'],
                          entry.get('repeats', 3), entry.get('first_tick', False), force_crit)


def target_count_spec(entry: dict) -> TargetCountSpec:
    return TargetCountSpec(entry['spell'], entry['name'], entry['quote'], entry['expected'], entry['target_rank'],
                           entry['radius'], entry['radius_reason'], entry.get('metric', 'spell_damage_count'),
                           entry.get('repeats', 5))


def fixed_target_count_spec(entry: dict) -> FixedTargetCountSpec:
    return FixedTargetCountSpec(entry['spell'], entry['name'], entry['quote'], entry['expected'], entry['radius'],
                                entry['radius_reason'], entry.get('cast_spell', 0), entry.get('target_rank', 0),
                                entry.get('metric', 'spell_damage_count'), entry.get('repeats', 5),
                                tuple(entry.get('clear_auras', ())), entry.get('cast_target', TARGET),
                                entry.get('cast_target_health_pct'), tuple(entry.get('learn', ())),
                                entry.get('uncapped', False),
                                tuple((int(spell), int(stacks)) for spell, stacks in entry.get('auras', ())),
                                bool(entry.get('pull_reads', False)), int(entry.get('settle_ms', 0)),
                                entry.get('layout', ''), entry.get('headroom'), bool(entry.get('far_dummy', True)),
                                bool(entry.get('primary_distance_reads', False)), entry.get('label_suffix', ''),
                                None if entry.get('behind_yd') is None else float(entry['behind_yd']),
                                entry.get('cluster_yd'), entry.get('caster_entry'),
                                tuple((int(spell), str(target)) for spell, target in entry.get('setup_casts', ())),
                                bool(entry.get('select_primary', False)), entry.get('dummy_entry'),
                                bool(entry.get('count_primary', False)),
                                tuple((int(spell), int(stacks)) for spell, stacks in entry.get('post_cast_auras', ())),
                                fixed_count_gate(entry.get('gate')), bool(entry.get('push_reads', False)),
                                fixed_count_swing_cleave(entry.get('swing_cleave')),
                                fixed_count_swing_dummy_auras(entry.get('swing_cleave')),
                                int(entry.get('swing_ms', 0)), entry.get('dummy_distance'))


def fixed_count_gate(raw) -> tuple[str, str, int] | None:
    if raw is None:
        return None
    if not isinstance(raw, dict) or set(raw) != {'arm', 'metric', 'spell'}:
        raise ValueError(f'fixed_count gate {raw!r} has exactly the fields arm, metric and spell')
    return str(raw['arm']), str(raw['metric']), int(raw['spell'])


def healing_ratio_spec(entry: dict) -> HealingRatioSpec:
    return HealingRatioSpec(entry['spell'], entry['name'], entry['quote'], entry['expected'],
                            tuple(healing_ratio_target(raw) for raw in entry['targets']))


STRIKER = 'striker'
STRIKER_HEALTH = 1_000_000
STRIKER_DISTANCE = 3.0
DEFAULT_BREAK_TIMEOUT_MS = 3000
CAST_SETTLE_MS = 500


@dataclass(frozen=True)
class ShieldBreakTriggerSpec:
    spell: int
    name: str
    quote: str
    expected: float
    shield_aura: int
    trigger_spell: int
    breaker_spell: int
    striker_entry: int
    break_timeout_ms: int = DEFAULT_BREAK_TIMEOUT_MS


def trigger_label(spec: ShieldBreakTriggerSpec, phase: str, moment: str) -> str:
    return f'{spec.spell} {phase} {spec.trigger_spell} {moment}'


def shield_break_phase(spec: ShieldBreakTriggerSpec, phase: str) -> tuple[list[dict], str, str]:
    before = trigger_label(spec, phase, BEFORE)
    after = trigger_label(spec, phase, AFTER)
    steps = [
        {'action': 'set_aura', 'actor': CASTER, 'spell': spec.shield_aura, 'stacks': 1},
        {'action': 'assert', 'label': f'{spec.spell} {phase} SETUP: the shield is up', 'actor': CASTER,
         'metric': 'aura', 'spell': spec.shield_aura, 'equals': 1, 'within_ms': 2000},
        measurement(before, CASTER, 'spell_damage_count', spell=spec.trigger_spell, target=STRIKER),
        {'action': 'cast', 'actor': STRIKER, 'spell': spec.breaker_spell, 'target': CASTER},
        {'action': 'wait', 'label': f'{spec.spell} {phase} settle', 'ms': CAST_SETTLE_MS},
        {'action': 'assert', 'label': f'{spec.spell} {phase} SETUP: the shield is fully consumed by real damage',
         'actor': CASTER, 'metric': 'aura', 'spell': spec.shield_aura, 'equals': 0,
         'within_ms': spec.break_timeout_ms},
        measurement(after, CASTER, 'spell_damage_count', spell=spec.trigger_spell, target=STRIKER),
    ]
    return steps, before, after


def shield_break_trigger_scenario(class_file: dict, spec: ShieldBreakTriggerSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'trigger', spec.quote, spec.expected)
    striker = {'id': STRIKER, 'owner': CASTER, 'entry': spec.striker_entry, 'level': class_file['level'],
              'health': STRIKER_HEALTH, 'distance': STRIKER_DISTANCE, 'reaction': 1}
    without_steps, without_before, without_after = shield_break_phase(spec, 'without')
    with_steps, with_before, with_after = shield_break_phase(spec, 'with')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour trigger',
        'contract': f'A striker (creature entry {spec.striker_entry}) casts {spec.breaker_spell} directly at the '
                    f'caster, the one school of damage shield aura {spec.shield_aura} actually absorbs, to fully '
                    f'consume it deterministically (melee from a hostile creature cannot: {spec.shield_aura} only '
                    f'absorbs its own school, not the physical damage a generic striker swings for), once without '
                    f'{spec.name} known and once with it known, counting {spec.trigger_spell} casts on the '
                    f'striker each time.',
        'players': [player_fixture(class_file)],
        'creatures': [striker],
        'steps': base_steps(class_file) + without_steps +
                 [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}] + with_steps}
    label = f'{spec.spell} behaviour_trigger'
    model = {'kind': 'trigger', 'without_before_label': without_before, 'without_after_label': without_after,
             'with_before_label': with_before, 'with_after_label': with_after, 'expected': spec.expected,
             'trigger_spell': spec.trigger_spell, 'quote': entry.quote}
    expectation = Expectation(label, BEHAVIOUR_TRIGGER, spec.spell, spec.trigger_spell, None, str(spec.expected),
                              prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def shield_break_trigger_spec(entry: dict) -> ShieldBreakTriggerSpec:
    return ShieldBreakTriggerSpec(entry['spell'], entry['name'], entry['quote'], entry['expected'],
                                  entry['shield_aura'], entry['trigger_spell'], entry['breaker_spell'],
                                  entry['striker_entry'], entry.get('break_timeout_ms', DEFAULT_BREAK_TIMEOUT_MS))


DEFAULT_METRIC_DELTA_WAIT_MS = 3000
DEFAULT_METRIC_DELTA_EXPIRE_MS = 20500
DEFAULT_ABSORB_PIERCE_WAIT_MS = 3000


@dataclass(frozen=True)
class MetricDeltaSpec:
    spell: int
    name: str
    quote: str
    expected: float | None
    trigger_spell: int
    metric: str
    fields: dict
    before_expected: float | None
    wait_ms: int = DEFAULT_METRIC_DELTA_WAIT_MS
    expire_ms: int = DEFAULT_METRIC_DELTA_EXPIRE_MS
    target: str = CASTER
    disable_regeneration: bool = False
    setup_casts: tuple[int, ...] = ()
    setup_actor_aura: int | None = None
    gate_spell: int | None = None
    label_suffix: str = ''
    setup_only_after: bool = False
    measure_actor: str = CASTER
    tolerance: float | None = None
    cast_in_before: bool = True
    gate_timing: str = 'between'
    trigger_only_after: bool = False
    expiry_wait_ms: int | None = None
    after_expiry_expected: float | None = None
    attack_swings: int = 0
    force_crit: str | None = None
    setup_wait_ms: int = 0
    phase_auras: tuple[tuple[int, int, str, str], ...] = ()
    after_auras: tuple[tuple[int, int, str, str], ...] = ()
    select_dummy: bool = False
    after_at_least: float | None = None
    cast_power: int | None = None
    enemy_player_race: int = 0
    gate_settle_ms: int = 0
    learn: tuple[int, ...] = ()
    setup_in_before: bool = False
    expected_gain: float | None = None
    gate_cast: bool = False
    setup_target: str | None = None
    expected_ratio: float | None = None
    target_entry: int | None = None
    enemy_casts: tuple[int, ...] = ()
    enemy_cast_wait_ms: int = 0
    target_health_pct: int | None = None
    enemy_casts_in_before: bool = False
    helper_casts: tuple[int, ...] = ()
    target_casts: tuple[int, ...] = ()
    strike: 'MetricDeltaStrike | None' = None
    player_ratings: tuple[tuple[str, int], ...] = ()
    after_at_most: float | None = None
    caster_health_pct: int | None = None
    target_casts_before: tuple[int, ...] = ()
    target_health_after: tuple[int, int] | None = None
    trigger_item: int | None = None
    phase_power: tuple[int, int, int] | None = None
    caster_health: tuple[int, int] | None = None
    forced_chance: tuple[int, int, int] | None = None
    game_time: tuple[tuple[int, int], tuple[int, int] | None] | None = None
    dummy_distance: float | None = None
    enemy_player_class: int | None = None
    options: tuple[tuple[str, object], ...] = ()
    evidence_metric: str | None = None
    post_swing_wait_ms: int = 0


TARGET_CAST_SETTLE_MS = 300
ENEMY_PLAYER = 'enemy'
ENEMY_HELPER = 'enemy_helper'
ENEMY_PLAYER_SETTLE_MS = 500
METRIC_DELTA_UNTIMED_WAIT_MS = 80000
METRIC_DELTA_MAX_DUMMY_DISTANCE = 100


def dummy_placement(records: Records, spell: int, stated: float | None, cast_spell: int | None) -> float:
    if stated is None:
        return DUMMY_DISTANCE if cast_spell is None else cast_distance(records, cast_spell)
    if not 0 < stated <= METRIC_DELTA_MAX_DUMMY_DISTANCE:
        raise ValueError(f'{spell} places the dummy {stated:g} yd away, outside (0, '
                         f'{METRIC_DELTA_MAX_DUMMY_DISTANCE}] yd')
    return float(stated)


def dummy_placement_text(distance: float) -> str:
    return '' if distance == DUMMY_DISTANCE else f' The dummy stands {distance:g} yd from the caster.'


@dataclass(frozen=True)
class MetricDeltaStrike:
    spell: int
    health: int
    max_health: int
    count: int = 1
    wait_ms: int = 200
    dx: float = 0.0
    after_trigger_ms: int | None = None
    in_before: bool = False
    owned_entry: int | None = None
    reaction: int | None = None
    striker_entry: int | None = None
    attack_after: bool = False
    melee_hit_bonus: bool = False
    triggered: bool = True
    crit: bool = False
    actors: tuple[str, ...] = ()


STRIKER_CRIT_AURA = 34640
STRIKER_CRIT_EFFECT = 0
STRIKER_CRIT_AMOUNT = 100000
STRIKER_CRIT_DAMAGE_CLASSES = (2, 3)
SPELL_ATTR2_CANT_CRIT = 0x20000000


def striker_crit_steps(strike: 'MetricDeltaStrike') -> list[dict]:
    if not strike.crit:
        return []
    aura = {'action': 'set_aura', 'actor': CASTER, 'spell': STRIKER_CRIT_AURA, 'stacks': 1, 'target': STRIKER}
    return [aura, {**aura, 'effect': STRIKER_CRIT_EFFECT, 'amount': STRIKER_CRIT_AMOUNT}]


def striker_crit_guard(strike: 'MetricDeltaStrike') -> list[dict]:
    if not strike.crit:
        return []
    return [{'action': 'assert', 'label': f'{strike.spell} SETUP: every landed strike of the striker is critical',
             'actor': CASTER, 'metric': 'spell_damage_count', 'spell': strike.spell, 'caster': STRIKER,
             'target': CASTER, 'critical': False, 'max': 0}]


def require_striker_crit(records: Records, strike: 'MetricDeltaStrike | None', spell: int) -> None:
    if strike is None or not strike.crit:
        return
    damage_class = int(records.field('Spell', strike.spell, 'DmgClass') or 0)
    if damage_class not in STRIKER_CRIT_DAMAGE_CLASSES \
            or int(records.field('Spell', strike.spell, 'AttributesEx2') or 0) & SPELL_ATTR2_CANT_CRIT:
        raise ValueError(f'{spell} strike crit forces a creature crit through aura {STRIKER_CRIT_AURA} '
                         f'Effect[{STRIKER_CRIT_EFFECT}] (SPELL_AURA_MOD_WEAPON_CRIT_PERCENT), which '
                         f'Unit::SpellDoneCritChance reads for a melee or ranged damage class strike that can crit; '
                         f'{strike.spell} has damage class {damage_class}')


def striker_crit_text(strike: 'MetricDeltaStrike | None') -> str:
    if strike is None or not strike.crit:
        return ''
    return (f' Before each block of strikes the striker holds aura {STRIKER_CRIT_AURA} with Effect'
            f'[{STRIKER_CRIT_EFFECT}] (SPELL_AURA_MOD_WEAPON_CRIT_PERCENT) set to {STRIKER_CRIT_AMOUNT}, so every '
            f'landed {strike.spell} is a critical strike, and after them an assert reads no non-critical landed '
            f'{strike.spell} of the striker on the caster (a failed check fails the scenario).')


def strike_health_steps(strike: 'MetricDeltaStrike') -> list[dict]:
    return [{'action': 'set_health', 'actor': actor, 'value': strike.health, 'maximum': strike.max_health}
            for actor in strike.actors or (CASTER,)]


def strike_cast_steps(strike: 'MetricDeltaStrike') -> list[dict]:
    steps = [{'action': 'relocate', 'actor': CASTER, 'dx': strike.dx}] if strike.dx else []
    steps += striker_crit_steps(strike)
    steps += strike_health_steps(strike)
    targets = ([{'target': actor} for actor in strike.actors] if strike.actors
               else [{'target': CASTER}] if strike.owned_entry is None
               else [{'target_owner': CASTER, 'target_owned_entry': strike.owned_entry}])
    for _ in range(strike.count):
        steps += [{'action': 'cast', 'actor': STRIKER, 'spell': strike.spell, **target,
                   **({} if strike.triggered else {'triggered': False})} for target in targets]
        steps.append({'action': 'wait', 'label': 'strike', 'ms': strike.wait_ms})
    steps += striker_crit_guard(strike)
    if strike.attack_after:
        steps.append({'action': 'creature_attack', 'label': 'the striker melees the caster', 'actor': STRIKER,
                      'target': CASTER})
    return steps


def striker_creature(class_file: dict, strike: 'MetricDeltaStrike') -> dict:
    return {'id': STRIKER, 'owner': CASTER,
            'entry': TAKEN_HIT_STRIKER_ENTRY if strike.striker_entry is None else strike.striker_entry,
            'level': class_file['level'], 'health': STRIKER_HEALTH, 'distance': STRIKER_DISTANCE,
            'reaction': 1 if strike.reaction is None else strike.reaction, 'spell_hit_bonus': 100,
            **({'melee_hit_bonus': 100} if strike.melee_hit_bonus else {})}


SCRIPTED_CRIT_METRIC = 'spell_done_crit_chance_scripted'
SPELL_DAMAGE_CLASS_MELEE = 1
SPELL_DAMAGE_CLASS_RANGED = 3
SPELL_ATTR2_AUTO_REPEAT = 0x00000020
SPELL_ATTR3_REQUIRES_OFF_HAND_WEAPON = 0x01000000


def require_scripted_crit_probe(records: Records, spec) -> None:
    evidence_metric = spec.evidence_metric
    if SCRIPTED_CRIT_METRIC in (spec.metric, evidence_metric) and evidence_metric not in (None, spec.metric):
        raise NotModelled(f'{spec.spell}: {SCRIPTED_CRIT_METRIC} is read and judged under its own name only, not '
                          f'{spec.metric} judged as {evidence_metric}')
    if spec.metric != SCRIPTED_CRIT_METRIC:
        return
    spell = int(spec.fields.get('spell', 0))
    damage_class = int(records.field('Spell', spell, 'DmgClass') or 0)
    if damage_class == SPELL_DAMAGE_CLASS_RANGED or \
            int(records.field('Spell', spell, 'AttributesEx2') or 0) & SPELL_ATTR2_AUTO_REPEAT:
        raise NotModelled(f'{spec.spell}: {SCRIPTED_CRIT_METRIC} probes {spell} on the base attack, but the spell '
                          f'rolls its crit on the ranged attack')
    if damage_class == SPELL_DAMAGE_CLASS_MELEE and \
            int(records.field('Spell', spell, 'AttributesEx3') or 0) & SPELL_ATTR3_REQUIRES_OFF_HAND_WEAPON:
        raise NotModelled(f'{spec.spell}: {SCRIPTED_CRIT_METRIC} probes {spell} on the base attack, but the spell '
                          f'rolls its crit on the off hand')
    if spec.measure_actor != CASTER:
        raise NotModelled(f'{spec.spell}: {SCRIPTED_CRIT_METRIC} probes the player as the caster, not '
                          f'{spec.measure_actor}')
    if spec.expected_gain is None:
        raise NotModelled(f'{spec.spell}: {SCRIPTED_CRIT_METRIC} is judged on its expected_gain only, so that each '
                          f'arm names its gain')


def metric_delta_contrast(spec) -> str:
    from coverage import STATE, metric_evidence
    if not spec.setup_only_after:
        return LEARNED_CONTRAST
    own = bool(spec.setup_casts) and all(spell == spec.spell for spell in spec.setup_casts)
    return OWN_CAST_CONTRAST if own and metric_evidence().get(spec.metric) == STATE else CONDITION_CONTRAST


def reagent_steps(records: Records, spell: int) -> list[dict]:
    steps = []
    for index in range(8):
        item = int(records.field('Spell', spell, f'Reagent[{index}]') or 0)
        count = int(records.field('Spell', spell, f'ReagentCount[{index}]') or 0)
        if item > 0 and count > 0:
            steps.append({'action': 'add_item', 'actor': CASTER, 'item': item, 'count': count})
    for index in range(2):
        item = int(records.field('Spell', spell, f'Totem[{index}]') or 0)
        if item > 0:
            steps.append({'action': 'add_item', 'actor': CASTER, 'item': item, 'count': 1})
    return steps


def metric_delta_strike(raw: dict | None) -> MetricDeltaStrike | None:
    if raw is None:
        return None
    unknown = set(raw) - {'spell', 'health', 'max_health', 'count', 'wait_ms', 'dx', 'after_trigger_ms', 'in_before',
                          'owned_entry', 'reaction', 'striker_entry', 'attack_after', 'melee_hit_bonus',
                          'triggered', 'crit', 'actors'}
    if unknown:
        raise ValueError(f'metric_delta strike fields {sorted(unknown)} are unknown')
    strike = MetricDeltaStrike(int(raw['spell']), int(raw['health']), int(raw['max_health']),
                               int(raw.get('count', 1)), int(raw.get('wait_ms', 200)), float(raw.get('dx', 0.0)),
                               None if raw.get('after_trigger_ms') is None else int(raw['after_trigger_ms']),
                               raw.get('in_before', False),
                               None if raw.get('owned_entry') is None else int(raw['owned_entry']),
                               raw.get('reaction'), raw.get('striker_entry'), raw.get('attack_after', False),
                               raw.get('melee_hit_bonus', False), raw.get('triggered', True),
                               raw.get('crit', False), strike_actors(raw.get('actors')))
    if type(strike.crit) is not bool or (strike.crit and strike.owned_entry is not None):
        raise ValueError('metric_delta strike crit is a boolean, for strikes at the caster (no owned_entry)')
    if strike.actors and (strike.after_trigger_ms is None or strike.in_before or strike.owned_entry is not None
                          or strike.attack_after or strike.dx):
        raise ValueError('metric_delta strike actors are struck after the trigger in the after phase only '
                         '(after_trigger_ms, no in_before, owned_entry, attack_after or dx); the before phase only '
                         'sets their health')
    if type(strike.melee_hit_bonus) is not bool:
        raise ValueError('metric_delta strike melee_hit_bonus is a boolean')
    if type(strike.triggered) is not bool:
        raise ValueError('metric_delta strike triggered is a boolean')
    if strike.striker_entry is not None and (type(strike.striker_entry) is not int or strike.striker_entry < 1):
        raise ValueError('metric_delta strike striker_entry names a positive creature entry')
    if strike.reaction is not None and (type(strike.reaction) is not int or strike.reaction not in (0, 1, 2)):
        raise ValueError('metric_delta strike reaction is the striker\'s react state: 0 passive, 1 defensive, '
                         '2 aggressive')
    if type(strike.attack_after) is not bool or (strike.attack_after and (strike.owned_entry is not None
                                                                         or strike.reaction == 2)):
        raise ValueError('metric_delta strike attack_after is a boolean; the striker then melees the caster after its '
                         'strikes, so it strikes the caster (no owned_entry) and is not aggressive (reaction 2 engages '
                         'at spawn)')
    if strike.owned_entry is not None and (strike.in_before or strike.owned_entry < 1):
        raise ValueError('metric_delta strike owned_entry names a positive creature entry, struck in the after phase '
                         'only')
    if not 0 < strike.health <= strike.max_health or strike.count < 1:
        raise ValueError('metric_delta strike needs 0 < health <= max_health and at least one strike')
    if type(strike.in_before) is not bool or (strike.in_before and strike.after_trigger_ms is not None):
        raise ValueError('metric_delta strike in_before is a boolean, for a strike before the trigger only')
    return strike


def strike_actors(raw) -> tuple[str, ...]:
    if raw is None:
        return ()
    if not isinstance(raw, list) or not raw or len(set(raw)) != len(raw) or not all(
            isinstance(actor, str) and actor.startswith(ALLY) for actor in raw):
        raise ValueError(f'metric_delta strike actors is a list of distinct ally_arm allies, not {raw!r}')
    return tuple(raw)
CORPSE = 'corpse'


def metric_delta_game_time(raw: dict | None) -> tuple[tuple[int, int], tuple[int, int] | None] | None:
    if raw is None:
        return None
    if not set(raw) <= {'after', 'expired'} or 'after' not in raw:
        raise ValueError(f'metric_delta game_time {raw!r} needs an after window and at most an expired one')
    windows = []
    for moment in ('after', 'expired'):
        window = raw.get(moment)
        if window is None:
            windows.append(None)
            continue
        if len(window) != 2 or not 0 < int(window[0]) <= int(window[1]):
            raise ValueError(f'metric_delta game_time {moment} window {window!r} needs 0 < low <= high')
        windows.append((int(window[0]), int(window[1])))
    return windows[0], windows[1]


def game_time_labels(spec: MetricDeltaSpec) -> tuple[str, str, str]:
    return tuple(f'{spec.spell} game_time {moment}' for moment in ('cast', AFTER, 'expired'))


def with_game_time(steps: list[dict], spec: MetricDeltaSpec, after_label: str, expired_label: str | None) -> list[dict]:
    cast_label, after_stamp, expired_stamp = game_time_labels(spec)
    reads = [index for index, step in enumerate(steps) if step.get('label') == after_label]
    if len(reads) != 1:
        raise ValueError(f'{spec.spell} game_time needs exactly one after reading')
    if spec.attack_swings:
        trigger = [index for index, step in enumerate(steps[:reads[0]])
                   if step.get('actor') == CASTER and step['action'] == 'attack' and not step.get('pet')]
        if not trigger:
            raise ValueError(f'{spec.spell} game_time finds no attack trigger before its after reading')
    else:
        trigger = [index for index, step in enumerate(steps[:reads[0]]) if step.get('actor') == CASTER and (
            (step['action'] == 'cast' and step['spell'] == spec.trigger_spell)
            or (step['action'] == 'use_item' and step.get('spell') == spec.trigger_spell))]
        if not trigger:
            raise ValueError(f'{spec.spell} game_time finds no trigger cast before its after reading')
    stamped = list(steps)
    if expired_label is not None:
        expired = next(index for index, step in enumerate(stamped) if step.get('label') == expired_label)
        stamped.insert(expired, measurement(expired_stamp, CASTER, 'game_time_ms'))
    stamped.insert(reads[0], measurement(after_stamp, CASTER, 'game_time_ms'))
    stamped.insert(trigger[-1], measurement(cast_label, CASTER, 'game_time_ms'))
    return stamped


PHASE_AURA_UNITS = frozenset({CASTER, TARGET, STRIKER})


def phase_aura(raw, units: frozenset[str] = PHASE_AURA_UNITS) -> tuple[int, int, str, str]:
    from metric_delta_options.bind_owned import ID_PATTERN as OWNED_ID
    spell, stacks, on, by = raw
    units = units | {ALLY}
    held_by_owned = isinstance(on, str) and OWNED_ID.match(on) is not None
    if (on not in units and not held_by_owned) or (by not in units and not (held_by_owned and by == on)):
        raise ValueError(f'aura {spell} is set on {on!r} by {by!r}, not on {sorted(units)} or a bound owned creature '
                         f'({OWNED_ID.pattern}) and by {sorted(units)} or that creature')
    return int(spell), int(stacks), str(on), str(by)


def phase_aura_units(entry: dict) -> frozenset[str]:
    units = PHASE_AURA_UNITS | ({ENEMY_PLAYER} if entry.get('enemy_player_race') else set())
    if entry.get('area_dummies') is None:
        return units
    from metric_delta_options import area_dummies
    count = len(area_dummies.parse(entry['area_dummies']))
    return units | {area_dummies.area_dummy_id(index) for index in range(count)}


def phase_aura_step(aura: tuple[int, int, str, str]) -> dict:
    spell, stacks, on, by = aura
    return {'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks,
            **({'target': on} if on != CASTER else {}), **({'caster': by} if by != on else {})}


def gate_cast_steps(records: Records, spell: int) -> list[dict]:
    facts = facts_of(records, spell)
    return ([{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spell}] + cast_gate_power_step(facts)
            + required_aura_steps(facts) + [{'action': 'cast', 'actor': CASTER, 'spell': spell, 'target': CASTER}])


def attack_setup_cast_steps(records: Records, spell: int, wait_ms: int) -> list[dict]:
    return ([{'action': 'learn', 'actor': CASTER, 'spell': spell}] + gate_cast_steps(records, spell)
            + ([{'action': 'wait', 'ms': wait_ms}] if wait_ms else []))


FORCED_CHANCE_OP = 18
FORCED_CHANCE_PERCENT = 1000
FORCED_CHANCE_OWNER_AURA = 100523


def forced_chance_of(raw: dict | None) -> tuple[int, int, int] | None:
    if raw is None:
        return None
    unknown = set(raw) - {'talent', 'aura', 'entry'}
    if unknown or len(raw) != 3:
        raise ValueError(f'forced_chance needs exactly talent, aura and entry, not {sorted(raw)}')
    return int(raw['talent']), int(raw['aura']), int(raw['entry'])


def forced_chance_labels(spec: MetricDeltaSpec) -> tuple[str, str, str, str]:
    return (f'{spec.spell} forced_chance {spec.forced_chance[1]} absent',
            f'{spec.spell} forced_chance {spec.forced_chance[1]} present',
            f'{spec.spell} forced_chance {spec.forced_chance[2]} count',
            f'{spec.spell} forced_chance released')


def with_forced_chance(steps: list[dict], spec: MetricDeltaSpec, settled: int, before_label: str,
                       after_label: str) -> list[dict]:
    talent, aura, entry = spec.forced_chance
    absent, present, count, released = forced_chance_labels(spec)
    before = next(index for index, step in enumerate(steps) if step.get('label') == before_label)
    after = next(index for index, step in enumerate(steps) if step.get('label') == after_label)
    return (steps[:settled]
            + [{'action': 'spell_mod_mutant', 'actor': CASTER, 'spell': talent, 'op': FORCED_CHANCE_OP,
                'percent': FORCED_CHANCE_PERCENT}]
            + steps[settled:before]
            + [measurement(absent, CASTER, 'owned_creature_count', entry=entry, spell=aura)]
            + steps[before:after]
            + [measurement(present, CASTER, 'owned_creature_count', entry=entry, spell=aura),
               measurement(count, CASTER, 'owned_creature_count', entry=entry)]
            + steps[after:]
            + [{'action': 'set_aura', 'actor': CASTER, 'spell': FORCED_CHANCE_OWNER_AURA, 'stacks': 0},
               measurement(released, CASTER, 'spell_mod_mutants')])


def metric_delta_label(spec: MetricDeltaSpec, moment: str) -> str:
    return f'{spec.spell} {spec.metric} {moment}'


UNTIMED_PHASE_ACTIONS = frozenset({'add_item', 'reset_cooldown', 'select', 'set_aura', 'set_health', 'set_power'})


def settled_health_gates(records, steps: list[dict]) -> list[dict]:
    settled, unsettled = [], {}
    for step in steps:
        if step['action'] == 'set_health_pct':
            unsettled[step.get('target')] = len(settled)
        elif step['action'] == 'wait':
            unsettled.clear()
        elif (step['action'] == 'cast' and step.get('target') in unsettled
              and facts_of(records, step['spell']).target_aura_state in TARGET_HEALTH_FIXTURES):
            health = start = unsettled[step['target']]
            while start and settled[start - 1]['action'] in UNTIMED_PHASE_ACTIONS:
                start -= 1
            settled[start:health + 1] = [settled[health], {'action': 'wait', 'ms': TARGET_HEALTH_WAIT_MS},
                                         *settled[start:health]]
            unsettled.clear()
        settled.append(step)
    return settled


def metric_delta_scenario(class_file: dict, spec: MetricDeltaSpec) -> tuple[dict, list[Expectation]]:
    striker_auras = [aura[0] for aura in (*spec.phase_auras, *spec.after_auras,
                                          *(dict(spec.options).get('before_auras') or ())) if STRIKER in aura[2:]]
    if striker_auras and spec.strike is None:
        raise ValueError(f'{spec.spell} sets auras {striker_auras} on or by the striker without a strike, so there '
                         f'is no striker in its scenario')
    ally_auras = [aura[0] for aura in (*spec.phase_auras, *spec.after_auras,
                                       *(dict(spec.options).get('before_auras') or ())) if ALLY in aura[2:]]
    arm = dict(spec.options).get('ally_arm')
    if ally_auras and (arm is None or ALLY not in arm.ally_ids):
        raise ValueError(f'{spec.spell} sets auras {ally_auras} on or by the ally without an ally_arm ally, so there '
                         f'is no ally in its scenario')
    struck = [actor for actor in (spec.strike.actors if spec.strike else ()) if arm is None
              or actor not in arm.ally_ids]
    if struck:
        raise ValueError(f'{spec.spell} strikes {struck} without those ally_arm allies in its scenario')
    if spec.setup_only_after and not spec.setup_casts:
        raise ValueError(f'{spec.spell} sets setup_only_after without a setup_casts to withhold then apply')
    if spec.setup_only_after and spec.expiry_wait_ms is not None:
        raise ValueError(f'{spec.spell} sets setup_only_after with expiry_wait_ms, but that layout never reads an '
                         f'expiry')
    if (spec.expiry_wait_ms is None) != (spec.after_expiry_expected is None):
        raise ValueError(f'{spec.spell} must set expiry_wait_ms and after_expiry_expected together')
    if spec.setup_in_before and (spec.cast_in_before or not spec.setup_casts or spec.gate_timing != 'between'
                                 or spec.setup_only_after):
        raise ValueError(f'{spec.spell} sets setup_in_before without cast_in_before false, setup_casts and the '
                         f'default gate timing')
    if spec.strike is not None and spec.strike.in_before and (
            spec.cast_in_before or spec.gate_timing != 'between' or spec.setup_only_after or spec.attack_swings):
        raise ValueError(f'{spec.spell} repeats its strike in an uncast before phase only with cast_in_before false '
                         f'and the default gate timing')
    if spec.expiry_wait_ms is not None and spec.gate_timing != 'start' and not spec.attack_swings:
        raise ValueError(f'{spec.spell} sets expiry_wait_ms but gate_timing is not "start" or attack_swings')
    if type(spec.post_swing_wait_ms) is not int or spec.post_swing_wait_ms < 0:
        raise ValueError(f'{spec.spell} post_swing_wait_ms must be a non-negative int, not '
                         f'{spec.post_swing_wait_ms!r}')
    if spec.post_swing_wait_ms and not spec.attack_swings:
        raise ValueError(f'{spec.spell} sets post_swing_wait_ms without attack_swings')
    if spec.expected_gain is not None and (spec.after_at_least is not None or spec.expiry_wait_ms is not None
                                           or spec.expected - spec.before_expected != spec.expected_gain):
        raise ValueError(f'{spec.spell} judges a gain without an after floor or expiry read, and its expected '
                         f'reading is its least before reading plus the gain')
    if spec.attack_swings and (spec.gate_timing != 'between' or (spec.setup_casts and not spec.gate_cast)
                               or spec.target != TARGET
                               or spec.setup_actor_aura is not None or spec.trigger_only_after
                               or spec.after_auras):
        raise ValueError(f'{spec.spell} attacks the dummy as its trigger, so it learns the gate between the two '
                         f'attack phases and takes no setup casts, setup aura or after-only trigger')
    if spec.gate_cast and not spec.attack_swings:
        raise ValueError(f'{spec.spell} casts its gate between two attack phases only')
    if spec.enemy_casts and (not spec.enemy_player_race or spec.attack_swings or spec.force_crit is not None):
        raise ValueError(f'{spec.spell} has the enemy player cast at itself only with an enemy player and a cast '
                         f'trigger')
    if spec.target_casts and (spec.target != TARGET or spec.attack_swings):
        raise ValueError(f'{spec.spell} has the dummy cast at itself only when the trigger targets the dummy')
    if spec.helper_casts and (not spec.enemy_player_race or spec.enemy_casts):
        raise ValueError(f'{spec.spell} has a second enemy player cast at the enemy only with an enemy player that '
                         f'casts nothing itself')
    if spec.enemy_casts_in_before and (not spec.enemy_casts or spec.cast_in_before or spec.gate_timing != 'between'
                                       or spec.setup_only_after):
        raise ValueError(f'{spec.spell} has the enemy cast in an uncast before phase only with enemy casts and the '
                         f'default gate timing')
    if spec.target_health_pct is not None and (spec.target not in (TARGET, ENEMY_PLAYER) or spec.attack_swings
                                               or not 0 < spec.target_health_pct < 100):
        raise ValueError(f'{spec.spell} sets the health percent of a cast target that is not the dummy or the enemy')
    if spec.caster_health_pct is not None and (spec.attack_swings or not 0 < spec.caster_health_pct < 100):
        raise ValueError(f'{spec.spell} holds the caster at a health percent between 0 and 100, outside attack phases')
    if spec.trigger_item is not None and (spec.target != CASTER or spec.attack_swings or spec.cast_in_before
                                          or not spec.setup_only_after or spec.trigger_only_after):
        raise ValueError(f'{spec.spell} uses its trigger item on the caster only, in the treatment phase only')
    if spec.target_health_after is not None and (
            spec.target != TARGET or spec.attack_swings or not 0 < spec.target_health_after[0] < spec.wait_ms
            or not 0 < spec.target_health_after[1] < 100):
        raise ValueError(f'{spec.spell} sets the dummy\'s health after the trigger only for a dummy target, inside '
                         f'the wait and between 0 and 100 percent')
    if spec.target_casts_before and (spec.target not in (TARGET, ENEMY_PLAYER) or spec.attack_swings):
        raise ValueError(f'{spec.spell} has the target cast before the trigger only with the dummy or enemy as its '
                         f'target')
    if spec.game_time is not None and (spec.game_time[1] is None) != (spec.expiry_wait_ms is None):
        raise ValueError(f'{spec.spell} stamps game time with an expired window exactly when it reads an expiry')
    if spec.setup_target is not None and (not spec.setup_casts or spec.gate_cast
                                          or spec.setup_target not in (CASTER, TARGET, ENEMY_PLAYER, CORPSE)):
        raise ValueError(f'{spec.spell} names a setup target without setup casts, or one that is not a scenario unit')
    if spec.expected_ratio is not None and (spec.expected_gain is not None or spec.after_at_least is not None
                                            or spec.expiry_wait_ms is not None or spec.tolerance is None
                                            or abs(spec.expected - spec.before_expected * spec.expected_ratio)
                                            > spec.tolerance * spec.before_expected):
        raise ValueError(f'{spec.spell} judges a ratio with a stated tolerance, without a gain, an after floor or an '
                         f'expiry read, and its expected reading is its least before reading times the ratio')
    if spec.force_crit is not None and spec.force_crit not in FORCE_CRIT_RATINGS:
        raise ValueError(f'{spec.spell} has an unknown force_crit {spec.force_crit!r}')
    if spec.attack_swings and spec.force_crit == RANGED_FORCE_CRIT:
        raise ValueError(f'{spec.spell} forces a ranged crit for melee auto-attack swings')
    if spec.enemy_player_class is not None and not spec.enemy_player_race:
        raise ValueError(f'{spec.spell} metric_delta names an enemy player class without enemy_player_race')
    if bool(spec.enemy_player_race) != (ENEMY_PLAYER in (spec.target, spec.measure_actor, spec.fields.get('target'))):
        raise ValueError(f'{spec.spell} names the enemy player as its target or measured unit only with an '
                         f'enemy_player_race, and the race only with it')
    checked_options(spec)
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    require_scripted_crit_probe(records, spec)
    require_striker_crit(records, spec.strike, spec.spell)
    entry = behaviour_entry(records, spec.spell, spec.name, 'metric_delta', spec.quote,
                            0.0 if spec.expected is None else spec.expected)
    facts = facts_of(records, spec.trigger_spell)
    class_file = armed_for(option_class_file(class_file, spec, records), records, spec.trigger_spell)

    def setup_cast_steps(after: bool = True) -> list[dict]:
        if not spec.setup_casts:
            return []
        steps = []
        for index, setup_spell in enumerate(spec.setup_casts):
            setup_facts = facts_of(records, setup_spell)
            if setup_facts.mana_cost > 0 and not setup_facts.mana_cost_percentage \
                    and not setup_facts.mana_cost_per_level:
                steps.extend(pay_power_steps(setup_facts.power_type, setup_facts.mana_cost))
            steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': setup_spell})
            steps += required_aura_steps(setup_facts) + reagent_steps(records, setup_spell)
            steps.append({'action': 'cast', 'actor': CASTER, 'spell': setup_spell,
                          'target': option_setup_cast_target(spec, index) or spec.setup_target or spec.target})
            if spec.setup_wait_ms:
                steps.append({'action': 'wait', 'ms': spec.setup_wait_ms})
            steps += option_setup_cast_steps(spec, index, after)
        if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
            steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
        return steps

    def cast_steps(apply_setup_casts: bool = True, include_cast: bool = True, after: bool = True) -> list[dict]:
        return settled_health_gates(records, phase_cast_steps(apply_setup_casts, include_cast, after))

    def phase_cast_steps(apply_setup_casts: bool, include_cast: bool, after: bool) -> list[dict]:
        steps = [{'action': 'select', 'actor': CASTER, 'target': TARGET}] if spec.select_dummy else []
        if spec.setup_actor_aura is not None:
            steps.append({'action': 'set_aura', 'actor': CASTER, 'spell': spec.setup_actor_aura, 'stacks': 1})
        steps += [phase_aura_step(aura) for aura in (*(spec.after_auras if after else ()), *spec.phase_auras)]
        steps += option_phase_steps(spec, after)
        if spec.caster_health is not None:
            steps.append({'action': 'set_health', 'actor': CASTER, 'value': spec.caster_health[0],
                          'maximum': spec.caster_health[1]})
        if not include_cast:
            return (steps + (strike_steps(after) if spec.strike and spec.strike.after_trigger_ms is not None else [])
                    + target_cast_steps())
        if spec.cast_power is not None:
            steps.append({'action': 'set_power', 'actor': CASTER, 'power': facts.power_type,
                         'value': spec.cast_power})
        elif facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
            steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
        if spec.phase_power is not None:
            power, before, after_value = spec.phase_power
            steps.append({'action': 'set_power', 'actor': CASTER, 'power': power,
                          'value': after_value if after else before})
        steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.trigger_spell})
        steps += required_aura_steps(facts, steps) + reagent_steps(records, spec.trigger_spell)
        if apply_setup_casts:
            steps += setup_cast_steps(after)
        after_trigger = spec.strike is not None and spec.strike.after_trigger_ms is not None
        if not after_trigger:
            steps += strike_steps(after)
        if spec.target_health_pct is not None:
            steps.append({'action': 'set_health_pct', 'actor': CASTER, 'target': spec.target,
                          'pct': spec.target_health_pct})
        if spec.caster_health_pct is not None:
            steps.append(fixture_health_step(CASTER, spec.caster_health_pct))
        steps += target_cast_steps()
        if spec.trigger_item is not None:
            steps.append({'action': 'use_item', 'actor': CASTER, 'item': spec.trigger_item,
                          'spell': spec.trigger_spell})
        else:
            steps.append(option_trigger_cast(spec, {'action': 'cast', 'actor': CASTER, 'spell': spec.trigger_spell,
                                                    'target': spec.target}))
        if after_trigger:
            steps += [{'action': 'wait', 'label': 'before the strike', 'ms': spec.strike.after_trigger_ms}]
            steps += strike_steps(after)
        steps += option_after_trigger_steps(spec, after)
        if spec.target_health_after is not None:
            delay_ms, pct = spec.target_health_after
            steps += [{'action': 'wait', 'ms': delay_ms},
                      {'action': 'set_health_pct', 'actor': CASTER, 'target': spec.target, 'pct': pct},
                      {'action': 'wait', 'ms': spec.wait_ms - delay_ms}]
        else:
            steps.append({'action': 'wait', 'ms': spec.wait_ms})
        return steps + enemy_cast_steps() + [step for spell in spec.helper_casts for step in (
            {'action': 'cast', 'actor': ENEMY_HELPER, 'spell': spell, 'target': ENEMY_PLAYER},
            {'action': 'wait', 'ms': spec.enemy_cast_wait_ms})] + [step for spell in spec.target_casts for step in (
            {'action': 'cast', 'actor': TARGET, 'spell': spell, 'target': TARGET},
            {'action': 'wait', 'ms': spec.enemy_cast_wait_ms})]

    def target_cast_steps() -> list[dict]:
        if spec.target == ENEMY_PLAYER:
            return [step for spell in spec.target_casts_before
                    for step in ({'action': 'cast', 'actor': ENEMY_PLAYER, 'spell': spell, 'target': ENEMY_PLAYER},
                                 {'action': 'wait', 'label': f'{spell} cast settle', 'ms': TARGET_CAST_SETTLE_MS})]
        return [step for spell in spec.target_casts_before
                for step in ({'action': 'cast', 'actor': TARGET, 'spell': spell},
                             {'action': 'wait', 'label': f'{spell} cast settle', 'ms': TARGET_CAST_SETTLE_MS})]

    def enemy_cast_steps() -> list[dict]:
        return [step for spell in spec.enemy_casts
                for step in ({'action': 'cast', 'actor': ENEMY_PLAYER, 'spell': spell, 'target': ENEMY_PLAYER},
                             {'action': 'wait', 'ms': spec.enemy_cast_wait_ms})]

    def strike_steps(after: bool = True) -> list[dict]:
        strike = spec.strike
        if strike is None or (strike.owned_entry is not None and not after):
            return []
        if strike.actors and not after:
            return strike_health_steps(strike)
        return strike_cast_steps(strike)

    if spec.gate_timing not in ('between', 'start'):
        raise ValueError(f'unknown gate_timing {spec.gate_timing!r}')
    if spec.gate_settle_ms and spec.gate_timing != 'start':
        raise ValueError(f'{spec.spell} sets gate_settle_ms but gate_timing is not "start"')
    gate_spell = spec.gate_spell if spec.gate_spell is not None else spec.spell
    gate_step = [{'action': 'learn', 'actor': CASTER, 'spell': gate_spell}]
    start_gate_steps = gate_step if spec.gate_timing == 'start' else []
    if start_gate_steps and spec.gate_settle_ms:
        start_gate_steps = [*gate_step, {'action': 'wait', 'label': 'let the gate settle', 'ms': spec.gate_settle_ms}]
    between_gate_steps = gate_step if spec.gate_timing == 'between' else []

    before_label = metric_delta_label(spec, BEFORE)
    after_label = metric_delta_label(spec, AFTER)
    gate_learn_step = {'action': 'learn', 'actor': CASTER, 'spell': gate_spell}
    if spec.setup_only_after:
        contract = (f'A/B target-condition check: {spec.metric} {spec.fields} around a cast of '
                    f'{spec.trigger_spell}, with {gate_spell} known throughout, once with none of '
                    f'{spec.setup_casts} applied first and once with them applied first, waiting '
                    f'{spec.expire_ms} ms between phases for the first cast\'s effect to fully expire before '
                    f'the second cast.')
        learn_steps = [gate_learn_step, {'action': 'learn', 'actor': CASTER, 'spell': spec.trigger_spell}] + \
            [{'action': 'learn', 'actor': CASTER, 'spell': setup_spell} for setup_spell in spec.setup_casts] + \
            [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in spec.learn]
        steps = (base_steps(class_file) + learn_steps +
                 cast_steps(apply_setup_casts=False, include_cast=spec.trigger_item is None, after=False) +
                 [measurement(before_label, spec.measure_actor, spec.metric, **spec.fields)] +
                 [{'action': 'wait', 'label': 'let the first phase fully expire', 'ms': spec.expire_ms}] +
                 cast_steps(apply_setup_casts=True) +
                 [measurement(after_label, spec.measure_actor, spec.metric, **spec.fields)])
    elif spec.gate_timing == 'start':
        contract = (f'With/without-the-buff check: {spec.metric} {spec.fields} measured once with no cast of '
                    f'{spec.trigger_spell} and once right after casting it, {gate_spell} already learned '
                    f'throughout, isolating whether the buff is actually active rather than whether the passive '
                    f'is known.')
        learn_steps = [{'action': 'learn', 'actor': CASTER, 'spell': spec.trigger_spell}] + \
            [{'action': 'learn', 'actor': CASTER, 'spell': setup_spell} for setup_spell in spec.setup_casts] + \
            [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in spec.learn]
        if spec.expiry_wait_ms is not None:
            contract += (f' A third measurement follows {spec.expiry_wait_ms} ms later, past the triggering '
                         f'cast\'s own aura duration, to confirm the effect actually ends rather than '
                         f'outliving the aura it is scoped to.')
        steps = (base_steps(class_file) + learn_steps + start_gate_steps +
                 cast_steps(include_cast=not spec.trigger_only_after, after=False) +
                 [measurement(before_label, spec.measure_actor, spec.metric, **spec.fields)] +
                 between_gate_steps +
                 [{'action': 'wait', 'label': 'let the first effect fully expire', 'ms': spec.expire_ms}] +
                 cast_steps() + [measurement(after_label, spec.measure_actor, spec.metric, **spec.fields)])
        if spec.expiry_wait_ms is not None:
            expired_label = metric_delta_label(spec, 'expired')
            steps = steps + [{'action': 'wait', 'label': 'let the triggering aura actually expire',
                              'ms': spec.expiry_wait_ms},
                             measurement(expired_label, spec.measure_actor, spec.metric, **spec.fields)]
    elif spec.attack_swings:
        swings = [{'action': 'attack', 'actor': CASTER, 'target': TARGET},
                  {'action': 'wait', 'label': 'swings', 'ms': spec.attack_swings * swing_interval(class_file)},
                  {'action': 'stop_attack', 'actor': CASTER}]
        contract = (f'With/without check: {spec.metric} {spec.fields} after {spec.attack_swings} auto-attack swing '
                    f'intervals at the dummy, measured before and after {gate_spell} is learned, waiting '
                    f'{spec.expire_ms} ms between phases for the first phase\'s effect to fully expire.')
        gate_steps = [gate_learn_step]
        setup_steps = []
        if spec.gate_cast:
            contract = (f'With/without check: {spec.metric} {spec.fields} after {spec.attack_swings} auto-attack '
                        f'swing intervals at the dummy, measured before and after a real cast of {gate_spell} at the '
                        f'caster, the setup casts {list(spec.setup_casts)} made once before the first phase, '
                        f'waiting {spec.expire_ms} ms after the cast.')
            gate_steps = gate_cast_steps(records, gate_spell)
            setup_steps = [gate_learn_step] + [step for setup_spell in spec.setup_casts
                                               for step in attack_setup_cast_steps(records, setup_spell,
                                                                                   spec.setup_wait_ms)]
        peaceful_gate = spec.gate_cast and bool(
            int(records.field('Spell', gate_spell, 'Attributes') or 0) & NOT_IN_COMBAT_ONLY_PEACEFUL)

        def attack_phase(after: bool) -> list[dict]:
            prefix = ([phase_aura_step(aura) for aura in spec.phase_auras]
                      + option_attack_phase_steps(spec, after))
            if prefix:
                prefix += [{'action': 'wait', 'label': 'let the phase auras settle', 'ms': spec.wait_ms}]
            tail = [] if peaceful_gate else option_after_trigger_steps(spec, after)
            if spec.post_swing_wait_ms:
                tail += [{'action': 'wait', 'label': 'after swings', 'ms': spec.post_swing_wait_ms}]
            return prefix + (option_swing_steps(spec, records, swing_interval(class_file), after) or swings) + tail

        if peaceful_gate:
            unsupported = [name for name, value in (('forced_chance', spec.forced_chance),
                                                    ('expected_gain', spec.expected_gain),
                                                    ('expected_ratio', spec.expected_ratio),
                                                    ('expiry_wait_ms', spec.expiry_wait_ms),
                                                    ('game_time', spec.game_time),
                                                    ('post_swing_wait_ms', spec.post_swing_wait_ms or None),
                                                    ('after_trigger_casts',
                                                     dict(spec.options).get('after_trigger_casts')),
                                                    ('swing_cast', dict(spec.options).get('swing_cast')))
                           if value is not None]
            if unsupported:
                raise ValueError(f'{spec.spell} peaceful gate-cast attack_swings runs after before before and does '
                                 f'not support {unsupported}')
            swings = [{'action': 'attack', 'actor': CASTER, 'target': TARGET},
                      {'action': 'wait', 'label': 'swings',
                       'ms': spec.attack_swings * swing_interval(class_file) + CAST_MARGIN_MS},
                      {'action': 'stop_attack', 'actor': CASTER}]
            contract = (f'Peaceful gate-cast attack check: {gate_spell} requires out of combat, so the treatment '
                        f'phase casts {gate_spell} first while peaceful (setup casts {list(spec.setup_casts)} made '
                        f'once beforehand), attempts {spec.attack_swings} auto-attack swing interval(s) plus '
                        f'{CAST_MARGIN_MS} ms at the dummy and reads {spec.metric} {spec.fields} (after), then '
                        f'cancels {gate_spell}, waits {spec.expire_ms} ms and swings at the dummy without it '
                        f'(before).')
        if spec.phase_auras:
            contract += (f' Each phase sets the auras {[list(aura) for aura in spec.phase_auras]} (spell, stacks, on, '
                         f'by) and waits {spec.wait_ms} ms before it starts attacking.')
        if spec.post_swing_wait_ms:
            contract += f' Each phase waits {spec.post_swing_wait_ms} ms after stopping auto-attacks before reading.'
        learn_steps = [{'action': 'learn', 'actor': CASTER, 'spell': spell}
                       for spell in spec.learn if spell not in spec.setup_casts]
        if peaceful_gate:
            steps = (base_steps(class_file) + learn_steps + setup_steps + gate_steps
                     + [{'action': 'wait', 'label': 'let the gate cast settle', 'ms': spec.expire_ms}]
                     + attack_phase(True)
                     + [measurement(after_label, spec.measure_actor, spec.metric, **spec.fields),
                        {'action': 'cancel_aura', 'actor': CASTER, 'spell': gate_spell},
                        {'action': 'wait', 'label': 'let the cancelled aura clear', 'ms': spec.expire_ms}]
                     + attack_phase(False)
                     + [measurement(before_label, spec.measure_actor, spec.metric, **spec.fields)])
        else:
            steps = (base_steps(class_file) + learn_steps + setup_steps + attack_phase(False)
                     + [measurement(before_label, spec.measure_actor, spec.metric, **spec.fields)] + gate_steps
                     + [{'action': 'wait', 'label': 'let the first effect fully expire', 'ms': spec.expire_ms}]
                     + attack_phase(True) + [measurement(after_label, spec.measure_actor, spec.metric, **spec.fields)])
            if spec.expiry_wait_ms is not None:
                expired_label = metric_delta_label(spec, 'expired')
                steps = steps + [{'action': 'wait', 'label': 'let the triggering aura actually expire',
                                  'ms': spec.expiry_wait_ms},
                                 measurement(expired_label, spec.measure_actor, spec.metric, **spec.fields)]
                contract += (f' A third measurement follows {spec.expiry_wait_ms} ms later, past the triggering '
                             f'aura\'s duration, to confirm the effect actually ends rather than outliving it.')
    else:
        contract = (f'No-combat with/without check: {spec.metric} {spec.fields} around a cast of '
                    f'{spec.trigger_spell}, measured before and after {gate_spell} is learned, waiting '
                    f'{spec.expire_ms} ms between phases for the first cast\'s effect to fully expire before the '
                    f'second cast.' + ('' if spec.cast_in_before else ' The before phase skips casting '
                    f'{spec.trigger_spell} entirely (cast_in_before=False), measuring the baseline state alone.') +
                    (f' The before phase still makes the setup casts {list(spec.setup_casts)}, so the measured '
                     f'unit exists in both phases.' if spec.setup_in_before else '') +
                    (' The before phase repeats the strike after its setup casts.'
                     if spec.strike and spec.strike.in_before else ''))
        learn_steps = [{'action': 'learn', 'actor': CASTER, 'spell': spec.trigger_spell}] + \
            [{'action': 'learn', 'actor': CASTER, 'spell': setup_spell} for setup_spell in spec.setup_casts] + \
            [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in spec.learn]
        steps = (base_steps(class_file) + learn_steps +
                 cast_steps(include_cast=spec.cast_in_before and not spec.trigger_only_after, after=False) +
                 (setup_cast_steps(False) if spec.setup_in_before else []) +
                 (strike_steps() if spec.strike and spec.strike.in_before else []) +
                 (enemy_cast_steps() if spec.enemy_casts_in_before else []) +
                 [measurement(before_label, spec.measure_actor, spec.metric, **spec.fields), gate_learn_step] +
                 [{'action': 'wait', 'label': 'let the first effect fully expire', 'ms': spec.expire_ms}] +
                 cast_steps(apply_setup_casts='setup_only_before' not in dict(spec.options)) +
                 [measurement(after_label, spec.measure_actor, spec.metric, **spec.fields)])
    if spec.forced_chance is not None:
        steps = with_forced_chance(steps, spec, len(base_steps(class_file)), before_label, after_label)
        contract += (f' A forcing fixture raises the roll of {spec.forced_chance[0]} by {FORCED_CHANCE_PERCENT}% '
                     f'(a SPELLMOD_CHANCE_OF_SUCCESS spell modifier mutant) for the whole scenario, so the aura '
                     f'{spec.forced_chance[1]} it applies is read at a known time; its presence on creature '
                     f'{spec.forced_chance[2]} is read before both readings (absent without the passive, on every '
                     f'creature of that entry with it), and the modifier is removed at the end and read gone.')
    if spec.game_time is not None:
        steps = with_game_time(steps, spec, after_label,
                               metric_delta_label(spec, 'expired') if spec.expiry_wait_ms is not None else None)
        contract += (' The game time is read right before the treatment phase\'s trigger cast and right before each '
                     'judged reading, so the reading\'s time after the cast is judged in game time, not as the sum '
                     'of the nominal waits.')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour metric delta',
        'contract': contract,
        'players': [{**player_fixture(class_file), 'allow_regeneration': False}] if spec.disable_regeneration
                   else [player_fixture(class_file)],
        'steps': steps}
    if spec.force_crit:
        scenario['players'][0][FORCE_CRIT_RATINGS[spec.force_crit]] = FORCED_CRIT_RATING
    if spec.enemy_player_race:
        settled = len(base_steps(class_file))
        steps[settled:settled] = [{'action': 'pvp', 'actor': CASTER, 'enabled': True},
                                  {'action': 'pvp', 'actor': ENEMY_PLAYER, 'enabled': True},
                                  {'action': 'wait', 'label': 'pvp settle', 'ms': ENEMY_PLAYER_SETTLE_MS}]
        scenario['players'].append({**player_fixture(class_file), 'id': ENEMY_PLAYER, 'race': spec.enemy_player_race,
                                    **({'class': spec.enemy_player_class} if spec.enemy_player_class else {})})
        enemy_learned = (*spec.enemy_casts, *(spec.target_casts_before if spec.target == ENEMY_PLAYER else ()))
        steps[settled:settled] = [{'action': 'learn', 'actor': ENEMY_PLAYER, 'spell': spell}
                                  for spell in dict.fromkeys(enemy_learned)]
        if spec.helper_casts:
            scenario['players'].append({**player_fixture(class_file), 'id': ENEMY_HELPER,
                                        'race': spec.enemy_player_race})
            steps[settled:settled] = ([{'action': 'pvp', 'actor': ENEMY_HELPER, 'enabled': True}]
                                      + [{'action': 'learn', 'actor': ENEMY_HELPER, 'spell': spell}
                                         for spell in dict.fromkeys(spec.helper_casts)])
        scenario['location'] = dict(TAKEN_HIT_PVP_LOCATION)
    waited = sum(step['ms'] for step in steps if step['action'] == 'wait')
    if spec.attack_swings:
        if waited > METRIC_DELTA_UNTIMED_WAIT_MS:
            timed(scenario, waited, MAX_ACCELERATED_SCENARIO_MS)
        else:
            timed(scenario, waited)
    elif waited > METRIC_DELTA_UNTIMED_WAIT_MS:
        timed(scenario, waited, MAX_ACCELERATED_SCENARIO_MS)
    if spec.select_dummy or TARGET in (spec.target, spec.measure_actor, spec.fields.get('target')) or any(
            TARGET in aura[2:] for aura in (*spec.phase_auras, *spec.after_auras)):
        scenario['creatures'] = [creature_fixture(class_file)]
        if spec.target_entry is not None:
            scenario['creatures'][0]['entry'] = spec.target_entry
        if spec.dummy_distance is not None:
            if not 0 < spec.dummy_distance <= METRIC_DELTA_MAX_DUMMY_DISTANCE:
                raise ValueError(f'{spec.spell} places the dummy {spec.dummy_distance:g} yd away, outside (0, '
                                 f'{METRIC_DELTA_MAX_DUMMY_DISTANCE}] yd')
            scenario['creatures'][0]['distance'] = spec.dummy_distance
            scenario['contract'] += f' The dummy stands {spec.dummy_distance:g} yd from the caster.'
    elif spec.target_entry is not None or spec.dummy_distance is not None:
        raise ValueError(f'{spec.spell} names a target entry or a dummy distance without the dummy in its scenario')
    if spec.player_ratings:
        unknown = {key for key, _ in spec.player_ratings} - set(class_file.get('ratings', {}))
        if unknown:
            raise ValueError(f'{spec.spell} overrides player ratings {sorted(unknown)} the class file does not set')
        scenario['players'][0].update(dict(spec.player_ratings))
    option_fixtures(class_file, spec, scenario)
    if spec.strike is not None:
        reaction = 1 if spec.strike.reaction is None else spec.strike.reaction
        scenario.setdefault('creatures', []).append(striker_creature(class_file, spec.strike))
        scenario['contract'] += striker_crit_text(spec.strike)
        if spec.strike.striker_entry is not None:
            scenario['contract'] += f' The striker is creature {spec.strike.striker_entry}.'
        if spec.strike.actors:
            scenario['contract'] += (
                f' The strikes land on {", ".join(spec.strike.actors)} instead of the caster, in the after phase '
                f'only, {spec.strike.after_trigger_ms} ms after the trigger cast; their health is set to '
                f'{spec.strike.health} of {spec.strike.max_health} right before the strikes, and to the same value '
                f'in the before phase, which strikes nothing.')
        if spec.strike.attack_after:
            scenario['contract'] += (' After its strikes in each phase the striker melees the caster '
                                     '(creature_attack), so it engages only after the setup and the equipment.')
        if spec.strike.melee_hit_bonus:
            scenario['contract'] += (' The striker\'s melee_hit_bonus is 100, so its melee strikes cannot miss the '
                                     'caster.')
        if not spec.strike.triggered:
            scenario['contract'] += (' The striker casts its strikes untriggered, so a taken-damage proc without '
                                     'PROC_ATTR_TRIGGERED_CAN_PROC still reaches its check.')
        if spec.strike.reaction is not None:
            scenario['contract'] += (f' The striker\'s react state is {reaction}, so it fights only through its '
                                     f'scripted casts.' if reaction == 0 else
                                     f' The striker\'s react state is {reaction}.')
    label = f'{spec.spell} behaviour_metric_delta' + (f' {spec.label_suffix}' if spec.label_suffix else '')
    model = {'kind': 'metric_delta', 'before_label': before_label, 'after_label': after_label,
             'expected': spec.expected, 'before_expected': spec.before_expected, 'metric': spec.metric,
             'contrast': metric_delta_contrast(spec), 'quote': entry.quote}
    if (spec.metric == 'stat_exact' and 'stat' in spec.fields
            and re.search(r'\bprimary attributes\b', entry.quote, re.IGNORECASE)):
        model['stat'] = int(spec.fields['stat'])
    if spec.evidence_metric is not None:
        model['evidence_metric'] = spec.evidence_metric
    if spec.tolerance is not None:
        model['tolerance'] = spec.tolerance
    if spec.after_at_least is not None:
        model['after_at_least'] = spec.after_at_least
    if spec.expected_gain is not None:
        model['expected_gain'] = spec.expected_gain
    if spec.expected_ratio is not None:
        model['expected_ratio'] = spec.expected_ratio
    if spec.after_at_most is not None:
        if spec.after_at_least is None or spec.after_at_most < spec.after_at_least:
            raise ValueError(f'{spec.spell} sets after_at_most without an after_at_least at or below it')
        model['after_at_most'] = spec.after_at_most
    if spec.forced_chance is not None:
        absent, present, count, released = forced_chance_labels(spec)
        model['forced_chance'] = {'talent': spec.forced_chance[0], 'aura': spec.forced_chance[1],
                                  'entry': spec.forced_chance[2], 'absent_label': absent, 'present_label': present,
                                  'count_label': count, 'released_label': released}
    if spec.expiry_wait_ms is not None:
        model['expired_label'] = metric_delta_label(spec, 'expired')
        model['after_expiry_expected'] = spec.after_expiry_expected
    if spec.game_time is not None:
        cast_stamp, after_stamp, expired_stamp = game_time_labels(spec)
        model['game_time'] = {'cast_label': cast_stamp, 'after_label': after_stamp,
                              'after_window': list(spec.game_time[0])}
        if spec.game_time[1] is not None:
            model['game_time'].update({'expired_label': expired_stamp, 'expired_window': list(spec.game_time[1])})
    model.update(option_model(spec))
    model = use_time_class_model(class_file, spec, model)
    displayed = 'direction' if spec.expected is None else str(spec.expected)
    expectation = Expectation(label, BEHAVIOUR_METRIC_DELTA, spec.spell, spec.trigger_spell, None,
                              displayed, prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def metric_delta_spec(entry: dict) -> MetricDeltaSpec:
    if forbids_expected(entry):
        forbidden = ('expected', 'before_expected', 'expected_gain', 'expected_ratio',
                     'after_at_least', 'after_at_most', 'after_expiry_expected')
        present = [key for key in forbidden if entry.get(key) is not None or key in ('expected', 'before_expected')
                   and key in entry]
        if present:
            raise ValueError(f'{entry["spell"]} metric_delta direction option forbids {present}')
        expected, before_expected = None, None
    else:
        expected, before_expected = entry['expected'], entry['before_expected']
    return MetricDeltaSpec(entry['spell'], entry['name'], entry['quote'], expected, entry['trigger_spell'],
                           entry['metric'], entry['fields'], before_expected,
                           entry.get('wait_ms', DEFAULT_METRIC_DELTA_WAIT_MS),
                           entry.get('expire_ms', DEFAULT_METRIC_DELTA_EXPIRE_MS), entry.get('target', CASTER),
                           entry.get('disable_regeneration', False), tuple(entry.get('setup_casts', ())),
                           entry.get('setup_actor_aura'), entry.get('gate_spell'), entry.get('label_suffix', ''),
                           entry.get('setup_only_after', False),
                           entry.get('measure_actor', CASTER), entry.get('tolerance'),
                           entry.get('cast_in_before', True),
                           entry.get('gate_timing', 'between'), entry.get('trigger_only_after', False),
                           entry.get('expiry_wait_ms'), entry.get('after_expiry_expected'),
                           entry.get('attack_swings', 0), entry.get('force_crit'), entry.get('setup_wait_ms', 0),
                           tuple(phase_aura(raw, phase_aura_units(entry)) for raw in entry.get('phase_auras', ())),
                           tuple(phase_aura(raw, phase_aura_units(entry)) for raw in entry.get('after_auras', ())),
                           entry.get('select_dummy', False), entry.get('after_at_least'), entry.get('cast_power'),
                           entry.get('enemy_player_race', 0), entry.get('gate_settle_ms', 0),
                           tuple(entry.get('learn', ())), entry.get('setup_in_before', False),
                           entry.get('expected_gain'), entry.get('gate_cast', False), entry.get('setup_target'),
                           entry.get('expected_ratio'), entry.get('target_entry'),
                           tuple(entry.get('enemy_casts', ())), entry.get('enemy_cast_wait_ms', 0),
                           entry.get('target_health_pct'), entry.get('enemy_casts_in_before', False),
                           tuple(entry.get('helper_casts', ())), tuple(entry.get('target_casts', ())),
                           metric_delta_strike(entry.get('strike')),
                           tuple((str(key), int(value)) for key, value in entry.get('player_ratings', {}).items()),
                           entry.get('after_at_most'), entry.get('caster_health_pct'), tuple(entry.get('target_casts_before', ())),
                           tuple(entry['target_health_after']) if 'target_health_after' in entry else None,
                           entry.get('trigger_item'),
                           None if entry.get('phase_power') is None
                           else tuple(int(value) for value in entry['phase_power']),
                           None if entry.get('caster_health') is None
                           else (int(entry['caster_health'][0]), int(entry['caster_health'][1])),
                           forced_chance_of(entry.get('forced_chance')),
                           metric_delta_game_time(entry.get('game_time')),
                           None if entry.get('dummy_distance') is None else float(entry['dummy_distance']),
                           enemy_player_class=entry.get('enemy_player_class'), options=parsed_options(entry),
                           evidence_metric=entry.get('evidence_metric'),
                           post_swing_wait_ms=entry.get('post_swing_wait_ms', 0))


CRIT_MAGNITUDE_DEFAULT_ATTEMPTS = 10
CRIT_MAGNITUDE_OBSERVE_METRICS = frozenset({'spell_energize_total'})


@dataclass(frozen=True)
class CritMagnitudeSpec:
    spell: int
    name: str
    quote: str
    observe_spell: int
    metric: str
    base_expected: float
    crit_bonus_expected: float
    attempts: int = CRIT_MAGNITUDE_DEFAULT_ATTEMPTS
    force_crit: str = 'melee'


def crit_magnitude_labels(spec: CritMagnitudeSpec) -> dict[str, str]:
    base = f'{spec.spell} {spec.observe_spell} crit_magnitude'
    return {'attempts': f'{base} attempts', 'crits': f'{base} crits', 'total': f'{base} total'}


def crit_magnitude_contract(spec: CritMagnitudeSpec) -> str:
    return (f'Forced-crit melee check: {spec.metric} of {spec.observe_spell} over {spec.attempts} forced-crit '
            f'({FORCE_CRIT_RATINGS[spec.force_crit]} {FORCED_CRIT_RATING}) swings matches melee_attack_count x '
            f'{spec.base_expected:g} plus melee_damage_count(critical) x {spec.crit_bonus_expected:g}.')


def crit_magnitude_scenario(class_file: dict, spec: CritMagnitudeSpec) -> tuple[dict, list[Expectation]]:
    if spec.metric not in CRIT_MAGNITUDE_OBSERVE_METRICS:
        raise ValueError(f'crit_magnitude metric must be one of {sorted(CRIT_MAGNITUDE_OBSERVE_METRICS)}, not '
                         f'{spec.metric!r}')
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'crit_magnitude', spec.quote,
                            spec.base_expected + spec.crit_bonus_expected)
    interval = swing_interval(class_file)
    labels = crit_magnitude_labels(spec)
    steps = [
        {'action': 'learn', 'actor': CASTER, 'spell': spec.spell},
        {'action': 'attack', 'actor': CASTER, 'target': TARGET},
        {'action': 'wait', 'label': f'{spec.spell} crit_magnitude swings', 'ms': spec.attempts * interval},
        {'action': 'stop_attack', 'actor': CASTER},
        {'action': 'wait', 'label': f'{spec.spell} crit_magnitude drain', 'ms': DRAIN_MS},
        measurement(labels['attempts'], CASTER, 'melee_attack_count', hand=MAIN_HAND),
        measurement(labels['crits'], CASTER, 'melee_damage_count', hand=MAIN_HAND, critical=True),
        measurement(labels['total'], CASTER, spec.metric, spell=spec.observe_spell),
    ]
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour crit magnitude',
        'contract': crit_magnitude_contract(spec),
        'players': [{**player_fixture(class_file), FORCE_CRIT_RATINGS[spec.force_crit]: FORCED_CRIT_RATING}],
        'creatures': [creature_fixture(class_file)],
        'steps': base_steps(class_file) + steps}
    label = f'{spec.spell} behaviour_crit_magnitude'
    model = {'kind': 'crit_magnitude', 'attempts_label': labels['attempts'], 'crits_label': labels['crits'],
            'total_label': labels['total'], 'base_expected': spec.base_expected,
            'crit_bonus_expected': spec.crit_bonus_expected, 'metric': spec.metric, 'quote': entry.quote}
    expectation = Expectation(label, BEHAVIOUR_CRIT_MAGNITUDE, spec.spell, spec.observe_spell, None,
                              str(spec.base_expected + spec.crit_bonus_expected), prose_rule(entry.quote, spec.spell),
                              model)
    return scenario, [expectation]


def crit_magnitude_spec(entry: dict) -> CritMagnitudeSpec:
    return CritMagnitudeSpec(entry['spell'], entry['name'], entry['quote'], entry['observe_spell'], entry['metric'],
                             entry['base_expected'], entry['crit_bonus_expected'],
                             entry.get('attempts', CRIT_MAGNITUDE_DEFAULT_ATTEMPTS), entry.get('force_crit', 'melee'))


DEFAULT_DISPEL_REMOVAL_WAIT_MS = 1500


@dataclass(frozen=True)
class DispelRemovalSpec:
    spell: int
    name: str
    quote: str
    debuffs: tuple[int, ...]
    target: str = CASTER
    wait_ms: int = DEFAULT_DISPEL_REMOVAL_WAIT_MS
    label_suffix: str = ''
    gameplay_clock: str | None = None
    arms: tuple['DispelArm', ...] = ()


@dataclass(frozen=True)
class DispelArm:
    name: str
    target: str
    removed: bool
    away_yd: float = 0.0
    refused: int = 0
    caster_removed: bool | None = None

    def removed_on(self, unit: str) -> bool:
        return self.caster_removed if unit == CASTER and self.caster_removed is not None else self.removed


DISPEL_ARM_STEP_YD = 20.0


def dispel_removal_label(spec: DispelRemovalSpec, debuff: int, moment: str) -> str:
    return f'{spec.spell} aura {debuff} {moment}'


def dispel_arm_outcome(arm: DispelArm) -> str:
    caster, target = ('removed' if arm.removed_on(unit) else 'kept' for unit in (CASTER, arm.target))
    return caster if caster == target else f'{caster} on the caster, {target} on the target'


def dispel_arm_label(spec: DispelRemovalSpec, arm: DispelArm, unit: str, debuff: int, moment: str) -> str:
    return f'{spec.spell} {arm.name} {unit} aura {debuff} {moment}'


def dispel_arm_cast_label(spec: DispelRemovalSpec, arm: DispelArm) -> str:
    return f'{spec.spell} {arm.name} cast_failure'


def dispel_arm_relocation(distance: float) -> list[dict]:
    steps, left = [], abs(distance)
    while left > 0:
        step = min(DISPEL_ARM_STEP_YD, left)
        steps.append({'action': 'relocate', 'actor': CASTER, 'dx': step if distance > 0 else -step})
        left -= step
    return steps


def dispel_set_step(unit: str, debuff: int) -> dict:
    if unit == TARGET:
        return {'action': 'set_aura', 'actor': CASTER, 'spell': debuff, 'stacks': 1, 'target': TARGET}
    return {'action': 'set_aura', 'actor': unit, 'spell': debuff, 'stacks': 1}


def dispel_arms_scenario(class_file: dict, spec: DispelRemovalSpec, entry, facts) -> tuple[dict, list[Expectation]]:
    steps = base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}]
    expectations = []
    for arm in spec.arms:
        if arm.target not in (TARGET, ALLY) or arm.away_yd < 0:
            raise ValueError(f'{spec.spell} dispel arm {arm.name} casts at {arm.target!r} from {arm.away_yd} yd; it '
                             f'needs the dummy or the ally and a distance of at least 0')
        units = (CASTER, arm.target)
        steps += [dispel_set_step(unit, debuff) for unit in units for debuff in spec.debuffs]
        steps += [measurement(dispel_arm_label(spec, arm, unit, debuff, BEFORE), unit, 'aura', spell=debuff)
                  for unit in units for debuff in spec.debuffs]
        steps += dispel_arm_relocation(arm.away_yd)
        if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
            steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
        steps += [{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.spell}] + required_aura_steps(facts)
        steps += [{'action': 'cast', 'actor': CASTER, 'spell': spec.spell, 'target': arm.target},
                  {'action': 'wait', 'ms': spec.wait_ms},
                  measurement(dispel_arm_cast_label(spec, arm), CASTER, 'cast_failure', spell=spec.spell)]
        expectations.append(Expectation(dispel_arm_cast_label(spec, arm), BEHAVIOUR_CAST_CONDITION, spec.spell,
                                        spec.spell, None, str(arm.refused), prose_rule(entry.quote, spec.spell),
                                        {'kind': 'cast_gate', 'arm': arm.name, 'quote': entry.quote}))
        steps += [measurement(dispel_arm_label(spec, arm, unit, debuff, AFTER), unit, 'aura', spell=debuff)
                  for unit in units for debuff in spec.debuffs]
        steps += dispel_arm_relocation(-arm.away_yd)
        for unit in units:
            removed = arm.removed_on(unit)
            for debuff in spec.debuffs:
                model = {'kind': 'metric_delta', 'before_label': dispel_arm_label(spec, arm, unit, debuff, BEFORE),
                         'after_label': dispel_arm_label(spec, arm, unit, debuff, AFTER),
                         'expected': 0.0 if removed else 1.0, 'before_expected': 1.0, 'metric': 'aura',
                         'quote': entry.quote, 'gameplay_clock': spec.gameplay_clock}
                label = (f'{spec.spell} behaviour_dispel_removal {debuff} {arm.name} '
                         f'{"caster" if unit == CASTER else "target"}')
                expectations.append(Expectation(label, BEHAVIOUR_METRIC_DELTA, spec.spell, spec.spell, None,
                                                '0' if removed else '1', prose_rule(entry.quote, spec.spell),
                                                model))
    arms_text = '; '.join(f'{arm.name}: cast at the {arm.target} from {arm.away_yd:g} yd, {dispel_arm_outcome(arm)}'
                          for arm in spec.arms)
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour dispel removal arms',
        'contract': f'Debuffs {list(spec.debuffs)} set on the caster and on the arm\'s target, each read before and '
                    f'{spec.wait_ms} ms after a cast of {spec.spell} at that target ({arms_text}).',
        'players': [player_fixture(class_file)] + ([{**player_fixture(class_file), 'id': ALLY}]
                                                   if any(arm.target == ALLY for arm in spec.arms) else []),
        'steps': steps}
    if any(arm.target == TARGET for arm in spec.arms):
        scenario['creatures'] = [creature_fixture(class_file)]
    return scenario, expectations


def dispel_removal_scenario(class_file: dict, spec: DispelRemovalSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'dispel_removal', spec.quote, 0.0)
    facts = facts_of(records, spec.spell)
    if spec.arms:
        return dispel_arms_scenario(class_file, spec, entry, facts)

    debuff_steps = [{'action': 'set_aura', 'actor': spec.target, 'spell': debuff, 'stacks': 1}
                   for debuff in spec.debuffs]
    before_measurements = [measurement(dispel_removal_label(spec, debuff, BEFORE), spec.target, 'aura', spell=debuff)
                           for debuff in spec.debuffs]
    after_measurements = [measurement(dispel_removal_label(spec, debuff, AFTER), spec.target, 'aura', spell=debuff)
                          for debuff in spec.debuffs]
    cast_steps = []
    if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
        cast_steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
    cast_steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.spell})
    cast_steps += required_aura_steps(facts)
    cast_steps.append({'action': 'cast', 'actor': CASTER, 'spell': spec.spell, 'target': spec.target})
    cast_steps.append({'action': 'wait', 'ms': spec.wait_ms})

    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour dispel removal',
        'contract': f'Debuffs {list(spec.debuffs)} applied to {spec.target}, then {spec.spell} cast on them; each '
                    f'debuff\'s aura metric is measured before and after, waiting {spec.wait_ms} ms for the '
                    f'removal to take effect.',
        'players': [player_fixture(class_file)],
        'steps': base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}]
                + debuff_steps + before_measurements + cast_steps + after_measurements}
    if spec.target != CASTER:
        scenario['players'].append({**player_fixture(class_file), 'id': spec.target})

    expectations = []
    for debuff in spec.debuffs:
        before_label = dispel_removal_label(spec, debuff, BEFORE)
        after_label = dispel_removal_label(spec, debuff, AFTER)
        model = {'kind': 'metric_delta', 'before_label': before_label, 'after_label': after_label,
                 'expected': 0.0, 'before_expected': 1.0, 'metric': 'aura', 'quote': entry.quote,
                 'gameplay_clock': spec.gameplay_clock}
        label = f'{spec.spell} behaviour_dispel_removal {debuff}' + \
            (f' {spec.label_suffix}' if spec.label_suffix else '')
        expectations.append(Expectation(label, BEHAVIOUR_METRIC_DELTA, spec.spell, spec.spell, None, '0',
                                        prose_rule(entry.quote, spec.spell), model))
    return scenario, expectations


def dispel_removal_spec(entry: dict) -> DispelRemovalSpec:
    return DispelRemovalSpec(entry['spell'], entry['name'], entry['quote'], tuple(entry['debuffs']),
                             entry.get('target', CASTER), entry.get('wait_ms', DEFAULT_DISPEL_REMOVAL_WAIT_MS),
                             entry.get('label_suffix', ''), entry.get('gameplay_clock'),
                             tuple(DispelArm(str(arm['name']), str(arm['target']), bool(arm['removed']),
                                             float(arm.get('away_yd', 0.0)), int(arm.get('refused', 0)),
                                             None if arm.get('caster_removed') is None
                                             else bool(arm['caster_removed']))
                                   for arm in entry.get('arms', ())))


AMOUNT_MATCH_SIDES = ('first', 'second')
AMOUNT_MATCH_METRICS = {'spell_damage_total': 'spell_damage_count', 'spell_heal_total': 'spell_heal_count'}


@dataclass(frozen=True)
class AmountSide:
    metric: str
    spell: int
    target: str


@dataclass(frozen=True)
class AmountMatchSpec:
    spell: int
    name: str
    quote: str
    cast_spell: int
    cast_target: str
    first: AmountSide
    second: AmountSide
    trials: int = 20
    tolerance: float = 1.0
    auras: tuple[tuple[int, int], ...] = ()
    group: bool = False
    wait_ms: int = 1000


def amount_match_label(spec: AmountMatchSpec) -> str:
    return f'{spec.spell} {BEHAVIOUR_AMOUNT_MATCH}'


def amount_match_reads(spec: AmountMatchSpec, side: str, mark) -> tuple[str, str]:
    base = f'{amount_match_label(spec)} {side} {mark}'
    return f'{base} total', f'{base} count'


def amount_match_scenario(class_file: dict, spec: AmountMatchSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'amount_match', spec.quote, 1.0)
    sides = {'first': spec.first, 'second': spec.second}
    for side in sides.values():
        if side.metric not in AMOUNT_MATCH_METRICS or side.target not in (TARGET, ALLY, CASTER):
            raise ValueError(f'{spec.spell} amount_match reads {side.metric!r} on {side.target!r}, not one of '
                             f'{sorted(AMOUNT_MATCH_METRICS)} on the dummy, the ally or the caster')
    if spec.trials < 1 or spec.tolerance < 0:
        raise ValueError(f'{spec.spell} amount_match needs at least one trial and a non-negative tolerance')

    def reads(mark) -> list[dict]:
        steps = []
        for name, side in sides.items():
            total, count = amount_match_reads(spec, name, mark)
            fields = {'spell': side.spell, 'target': side.target, 'critical': False}
            steps += [measurement(total, CASTER, side.metric, **fields),
                      measurement(count, CASTER, AMOUNT_MATCH_METRICS[side.metric], **fields)]
        return steps

    allies = any(side.target == ALLY for side in sides.values()) or spec.cast_target == ALLY
    steps = (base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.cast_spell}]
             + ([{'action': 'group', 'actor': CASTER, 'target': ALLY}] if spec.group and allies else [])
             + reads('start'))
    for trial in range(1, spec.trials + 1):
        steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': stacks}
                  for aura, stacks in spec.auras]
        steps += hit_ratio_cast(records, spec.cast_spell, CASTER, spec.cast_target)
        steps += [{'action': 'wait', 'label': f'trial {trial} amounts', 'ms': spec.wait_ms}] + reads(trial)
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour amount match',
        'contract': f'{spec.trials} casts of {spec.cast_spell} at the {spec.cast_target}; after each, the non-critical '
                    f'{spec.first.metric} of {spec.first.spell} on the {spec.first.target} and '
                    f'{spec.second.metric} of {spec.second.spell} on the {spec.second.target} are read; in every '
                    f'trial with both, the per-event amounts must be equal within {spec.tolerance:g}.',
        'players': [player_fixture(class_file)] + ([{**player_fixture(class_file), 'id': ALLY}] if allies else []),
        'creatures': [creature_fixture(class_file)],
        'steps': steps}
    model = {'kind': 'amount_match', 'trials': spec.trials, 'tolerance': spec.tolerance, 'quote': entry.quote,
             'reads': {name: [list(amount_match_reads(spec, name, mark))
                              for mark in ('start', *range(1, spec.trials + 1))] for name in sides},
             'minimum_trials': max(1, spec.trials // 2)}
    expectation = Expectation(amount_match_label(spec), BEHAVIOUR_AMOUNT_MATCH, spec.spell, spec.cast_spell, None,
                              '1', prose_rule(entry.quote, spec.spell), model)
    return timed(scenario, waited_ms(steps)), [expectation]


def amount_match_spec(entry: dict) -> AmountMatchSpec:
    def side(raw: dict) -> AmountSide:
        return AmountSide(raw['metric'], int(raw['spell']), raw['target'])
    return AmountMatchSpec(entry['spell'], entry['name'], entry['quote'], int(entry['cast_spell']),
                           entry.get('cast_target', TARGET), side(entry['first']), side(entry['second']),
                           int(entry.get('trials', 20)), float(entry.get('tolerance', 1.0)),
                           tuple((int(spell), int(stacks)) for spell, stacks in entry.get('auras', ())),
                           bool(entry.get('group', False)), int(entry.get('wait_ms', 1000)))


DEFAULT_AURA_PRESENCE_WAIT_MS = 1500


@dataclass(frozen=True)
class AuraPresenceSpec:
    spell: int
    name: str
    quote: str
    metric: str
    fields: dict
    target: str = CASTER
    wait_ms: int = DEFAULT_AURA_PRESENCE_WAIT_MS
    label_suffix: str = ''
    caster_auras: tuple[int, ...] = ()
    target_distance: float = 0.0
    present: bool = True


def aura_presence_label(spec: AuraPresenceSpec, moment: str) -> str:
    return f'{spec.spell} {spec.metric} {moment}'


def aura_presence_scenario(class_file: dict, spec: AuraPresenceSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'aura_presence', spec.quote, 1.0)
    facts = facts_of(records, spec.spell)

    before_label = aura_presence_label(spec, BEFORE)
    after_label = aura_presence_label(spec, AFTER)

    cast_steps = []
    if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
        cast_steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
    cast_steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.spell})
    cast_steps += required_aura_steps(facts)
    cast_steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': 1} for aura in spec.caster_auras]
    cast_steps.append({'action': 'cast', 'actor': CASTER, 'spell': spec.spell, 'target': CASTER})
    cast_steps.append({'action': 'wait', 'ms': spec.wait_ms})

    if (spec.target_distance or not spec.present) and spec.target == CASTER:
        raise ValueError(f'{spec.spell} aura_presence places or excludes the target, so the target is not the caster')
    steps = base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}]
    if spec.target != CASTER:
        steps.append({'action': 'group', 'actor': CASTER, 'target': spec.target})
        steps += relocate_steps(spec.target, spec.target_distance)
    caster_before, caster_label = aura_presence_label(spec, 'caster before'), aura_presence_label(spec, 'caster')
    steps.append(measurement(before_label, spec.target, spec.metric, **spec.fields))
    if not spec.present:
        steps.append(measurement(caster_before, CASTER, spec.metric, **spec.fields))
    steps += cast_steps
    steps.append(measurement(after_label, spec.target, spec.metric, **spec.fields))
    if not spec.present:
        steps.append(measurement(caster_label, CASTER, spec.metric, **spec.fields))

    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour aura presence',
        'contract': f'{spec.metric} measured on {spec.target} before and after casting {spec.spell} on the caster, '
                    f'waiting {spec.wait_ms} ms for the area aura to apply.',
        'players': [player_fixture(class_file)],
        'steps': steps}
    if spec.target != CASTER:
        scenario['players'].append({**player_fixture(class_file), 'id': spec.target})

    if spec.target_distance:
        scenario['contract'] += f' {spec.target} stands {spec.target_distance:g} yd away.'
    if not spec.present:
        scenario['contract'] += f' {spec.target} must stay without it while the caster carries it.'
    present = 1.0 if spec.present else 0.0
    model = {'kind': 'metric_delta', 'before_label': before_label, 'after_label': after_label, 'expected': present,
             'before_expected': 0.0, 'metric': spec.metric, 'quote': entry.quote}
    label = f'{spec.spell} behaviour_aura_presence' + (f' {spec.label_suffix}' if spec.label_suffix else '')
    expectations = [Expectation(label, BEHAVIOUR_METRIC_DELTA, spec.spell, spec.spell, None, f'{present:g}',
                                prose_rule(entry.quote, spec.spell), model)]
    if not spec.present:
        caster_model = {'kind': 'metric_delta', 'before_label': caster_before, 'after_label': caster_label,
                        'expected': 1.0, 'before_expected': 0.0, 'metric': spec.metric, 'quote': entry.quote}
        expectations.append(Expectation(f'{label} caster', BEHAVIOUR_METRIC_DELTA, spec.spell, spec.spell, None, '1',
                                        prose_rule(entry.quote, spec.spell), caster_model))
    return scenario, expectations


def aura_presence_spec(entry: dict) -> AuraPresenceSpec:
    return AuraPresenceSpec(entry['spell'], entry['name'], entry['quote'], entry['metric'], entry.get('fields', {}),
                            entry.get('target', CASTER), entry.get('wait_ms', DEFAULT_AURA_PRESENCE_WAIT_MS),
                            entry.get('label_suffix', ''), tuple(int(aura) for aura in entry.get('caster_auras', ())),
                            float(entry.get('target_distance', 0.0)), bool(entry.get('present', True)))


DEFAULT_HEAL_BLOCK_WAIT_MS = 1000


@dataclass(frozen=True)
class HealBlockSpec:
    spell: int
    name: str
    quote: str
    creature_entry: int
    block_spell: int
    blocked: bool
    wait_ms: int = DEFAULT_HEAL_BLOCK_WAIT_MS
    label_suffix: str = ''


def heal_block_label(spec: HealBlockSpec, moment: str) -> str:
    return f'{spec.spell} aura {spec.block_spell} {spec.creature_entry} {moment}'


def heal_block_scenario(class_file: dict, spec: HealBlockSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'heal_block', spec.quote, 1.0 if spec.blocked else 0.0)
    facts = facts_of(records, spec.spell)

    before_label = heal_block_label(spec, BEFORE)
    after_label = heal_block_label(spec, AFTER)

    cast_steps = []
    if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
        cast_steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
    cast_steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.spell})
    cast_steps += required_aura_steps(facts)
    cast_steps.append({'action': 'cast', 'actor': CASTER, 'spell': spec.spell, 'target': TARGET})
    cast_steps.append({'action': 'wait', 'ms': spec.wait_ms})

    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour heal block '
                f'{spec.creature_entry}',
        'contract': f'{spec.spell} cast on a creature (entry {spec.creature_entry}); the creature\'s own '
                    f'{spec.block_spell} (the heal-block aura {spec.spell} triggers) is measured before the cast '
                    f'and {spec.wait_ms} ms after.',
        'players': [player_fixture(class_file)],
        'creatures': [{'id': TARGET, 'owner': CASTER, 'entry': spec.creature_entry, 'level': class_file['level'],
                       'health': 100000, 'distance': 3, 'stationary': True}],
        'steps': base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}] +
                 [measurement(before_label, TARGET, 'aura', spell=spec.block_spell)] + cast_steps +
                 [measurement(after_label, TARGET, 'aura', spell=spec.block_spell)]}

    model = {'kind': 'heal_block', 'before_label': before_label, 'after_label': after_label, 'blocked': spec.blocked,
             'quote': entry.quote}
    label = f'{spec.spell} behaviour_heal_block {spec.creature_entry}' + \
        (f' {spec.label_suffix}' if spec.label_suffix else '')
    expectation = Expectation(label, BEHAVIOUR_HEAL_BLOCK, spec.spell, spec.spell, None,
                              'blocked' if spec.blocked else 'heals', prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def heal_block_spec(entry: dict) -> HealBlockSpec:
    return HealBlockSpec(entry['spell'], entry['name'], entry['quote'], entry['creature_entry'], entry['block_spell'],
                        entry['blocked'], entry.get('wait_ms', DEFAULT_HEAL_BLOCK_WAIT_MS),
                        entry.get('label_suffix', ''))


@dataclass(frozen=True)
class AuraMetricDeltaSpec:
    spell: int
    name: str
    quote: str
    expected: float
    aura_spell: int
    metric: str
    fields: dict
    before_expected: float
    aura_stacks: int = 1
    target: str = CASTER
    label_suffix: str = ''


def aura_metric_delta_label(spec: AuraMetricDeltaSpec, moment: str) -> str:
    return f'{spec.spell} {spec.metric} aura_gated {moment}'


def aura_metric_delta_scenario(class_file: dict, spec: AuraMetricDeltaSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'aura_metric_delta', spec.quote, spec.expected)
    before_label = aura_metric_delta_label(spec, BEFORE)
    after_label = aura_metric_delta_label(spec, AFTER)
    steps = base_steps(class_file) + [
        measurement(before_label, CASTER, spec.metric, **spec.fields),
        {'action': 'set_aura', 'actor': CASTER, 'spell': spec.aura_spell, 'stacks': spec.aura_stacks},
        measurement(after_label, CASTER, spec.metric, **spec.fields)]
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour aura metric delta',
        'contract': f'{spec.metric} {spec.fields} is read once with no aura on the caster and once right after '
                    f'{spec.aura_spell} is set directly on the caster at {spec.aura_stacks} stack(s), isolating the '
                    f'aura\'s own effect from however it is normally applied in play (already proven by a separate '
                    f'verdict).',
        'players': [player_fixture(class_file)],
        'steps': steps}
    if spec.target == TARGET:
        scenario['creatures'] = [creature_fixture(class_file)]
    label = f'{spec.spell} behaviour_metric_delta' + (f' {spec.label_suffix}' if spec.label_suffix else '')
    model = {'kind': 'metric_delta', 'before_label': before_label, 'after_label': after_label,
             'expected': spec.expected, 'before_expected': spec.before_expected, 'metric': spec.metric,
             'quote': entry.quote}
    expectation = Expectation(label, BEHAVIOUR_METRIC_DELTA, spec.spell, spec.aura_spell, None,
                              str(spec.expected), prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def aura_metric_delta_spec(entry: dict) -> AuraMetricDeltaSpec:
    return AuraMetricDeltaSpec(entry['spell'], entry['name'], entry['quote'], entry['expected'], entry['aura_spell'],
                               entry['metric'], entry['fields'], entry['before_expected'],
                               entry.get('aura_stacks', 1), entry.get('target', CASTER),
                               entry.get('label_suffix', ''))


@dataclass(frozen=True)
class ThreatTickRatioSpec:
    spell: int
    name: str
    quote: str
    expected_ratio: float
    aura_spell: int
    attack_wait_ms: int
    tick_wait_ms: int
    tolerance: float
    aura_stacks: int = 1
    ticks: int = 1
    label_suffix: str = ''
    cast_target: str | None = None
    threat_unit: str = CASTER


def threat_tick_ratio_label(spec: ThreatTickRatioSpec, moment: str) -> str:
    return f'{spec.spell} threat aura_gated {moment}'


def threat_tick_aura_label(spec: ThreatTickRatioSpec, moment: str) -> str:
    return f'{spec.spell} {spec.aura_spell} aura_duration_ms threat_tick_cast {moment}'


def threat_tick_application(records: Records, spec: ThreatTickRatioSpec) -> tuple[list[dict], list[dict]]:
    if spec.cast_target is None:
        return [], [{'action': 'set_aura', 'actor': CASTER, 'spell': spec.aura_spell, 'stacks': spec.aura_stacks}]
    facts = facts_of(records, spec.aura_spell)
    return ([{'action': 'learn', 'actor': CASTER, 'spell': spec.aura_spell}],
            [measurement(threat_tick_aura_label(spec, BEFORE), spec.cast_target, 'aura_duration_ms',
                         spell=spec.aura_spell)]
            + cast_gate_power_step(facts) + required_aura_steps(facts)
            + [{'action': 'cast', 'actor': CASTER, 'spell': spec.aura_spell, 'target': spec.cast_target},
               measurement(threat_tick_aura_label(spec, AFTER), spec.cast_target, 'aura_duration_ms',
                           spell=spec.aura_spell)])


def tick_words(ticks: int) -> tuple[str, str]:
    if ticks == 1:
        return 'let exactly one periodic tick fire', 'exactly one of its periodic ticks fires'
    return f'let exactly {ticks} periodic ticks fire', f'exactly {ticks} of its periodic ticks fire'


def threat_tick_ratio_scenario(class_file: dict, spec: ThreatTickRatioSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'threat_tick_ratio', spec.quote, spec.expected_ratio)
    before_label = threat_tick_ratio_label(spec, BEFORE)
    after_label = threat_tick_ratio_label(spec, AFTER)
    wait_words, contract_words = tick_words(spec.ticks)
    learned, application = threat_tick_application(records, spec)
    attackers = [CASTER] + ([ALLY] if spec.cast_target == ALLY else [])
    attack = ([{'action': 'attack', 'actor': unit, 'target': TARGET} for unit in attackers]
              + [{'action': 'wait', 'label': 'build threat on the dummy', 'ms': spec.attack_wait_ms}]
              + [{'action': 'stop_attack', 'actor': unit} for unit in attackers])
    before = [measurement(before_label, TARGET, 'threat', target=spec.threat_unit)]
    tick = [{'action': 'wait', 'label': wait_words, 'ms': spec.tick_wait_ms},
            measurement(after_label, TARGET, 'threat', target=spec.threat_unit)]
    ordered = attack + application + before if spec.cast_target else attack + before + application
    steps = base_steps(class_file) + ally_group_steps(set(attackers)) + learned + ordered + tick
    suffix = f' {spec.label_suffix}' if spec.label_suffix else ''
    applied = (f'{spec.aura_spell} is cast by the caster on the {spec.cast_target} (its aura read absent before '
               f'the cast and present after it) and' if spec.cast_target
               else f'{spec.aura_spell} is set directly on the caster and')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour threat tick ratio{suffix}',
        'contract': f'The dummy\'s own threat against the {spec.threat_unit} is read once after '
                    f'{" and ".join(f"the {unit}" for unit in attackers)} build'
                    f'{"s" if len(attackers) == 1 else ""} it through '
                    f'real melee attacks, and once more after {applied} '
                    f'{contract_words} ({spec.tick_wait_ms} ms), isolating the percentage '
                    f'the tick removes as a ratio rather than an absolute value, since the baseline threat a real '
                    f'attack sequence builds is not a deterministic number.',
        'players': [player_fixture(class_file)] + ally_players(class_file, set(attackers)),
        'creatures': [creature_fixture(class_file)],
        'steps': steps}
    label = threat_tick_ratio_entry_label(spec.spell, spec.label_suffix)
    model = {'kind': 'metric_ratio_delta', 'before_label': before_label, 'after_label': after_label,
             'expected_ratio': spec.expected_ratio, 'tolerance': spec.tolerance, 'metric': 'threat',
             'quote': entry.quote}
    if spec.ticks != 1:
        model['ticks'] = spec.ticks
    if spec.cast_target:
        model['aura_before_label'] = threat_tick_aura_label(spec, BEFORE)
        model['aura_after_label'] = threat_tick_aura_label(spec, AFTER)
    expectation = Expectation(label, BEHAVIOUR_METRIC_RATIO_DELTA, spec.spell, spec.aura_spell, None,
                              str(spec.expected_ratio), prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def threat_tick_ratio_entry_label(spell: int, suffix: str = '') -> str:
    return f'{spell} {BEHAVIOUR_METRIC_RATIO_DELTA}' + (f' {suffix}' if suffix else '')


def threat_tick_ratio_spec(entry: dict) -> ThreatTickRatioSpec:
    cast_target = entry.get('cast_target')
    threat_unit = entry.get('threat_unit', cast_target or CASTER)
    if cast_target not in (None, CASTER, ALLY):
        raise ValueError(f'{entry["spell"]} threat_tick_ratio casts {entry["aura_spell"]} on {cast_target!r}, not '
                         f'on {CASTER!r} or {ALLY!r}')
    if threat_unit not in (CASTER, cast_target):
        raise ValueError(f'{entry["spell"]} threat_tick_ratio reads the threat of {threat_unit!r}, which neither '
                         f'casts nor receives {entry["aura_spell"]}')
    if cast_target and entry.get('aura_stacks', 1) != 1:
        raise ValueError(f'{entry["spell"]} threat_tick_ratio casts {entry["aura_spell"]}, which applies one stack, '
                         f'not aura_stacks {entry["aura_stacks"]}')
    return ThreatTickRatioSpec(entry['spell'], entry['name'], entry['quote'], entry['expected_ratio'],
                               entry['aura_spell'], entry.get('attack_wait_ms', 3000),
                               entry.get('tick_wait_ms', 1200), entry.get('tolerance', 0.005),
                               entry.get('aura_stacks', 1), entry.get('ticks', 1), entry.get('label_suffix', ''),
                               cast_target, threat_unit)


@dataclass(frozen=True)
class AbsorbPierceRatioSpec:
    spell: int
    name: str
    quote: str
    expected_ratio: float
    damage_spell: int
    shield_aura: int
    tolerance: float
    wait_ms: int = DEFAULT_ABSORB_PIERCE_WAIT_MS
    target_auras: tuple[tuple[int, int], ...] = ()


def absorb_pierce_damage_label(spec: AbsorbPierceRatioSpec, phase: str) -> str:
    return f'{spec.spell} {spec.damage_spell} spell_damage_total {phase}'


def absorb_pierce_shield_label(spec: AbsorbPierceRatioSpec, moment: str) -> str:
    return f'{spec.spell} {spec.shield_aura} aura_amount {moment}'


def absorb_pierce_ratio_scenario(class_file: dict, spec: AbsorbPierceRatioSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'absorb_pierce_ratio', spec.quote, spec.expected_ratio)
    facts = facts_of(records, spec.spell)
    zero_label = absorb_pierce_damage_label(spec, 'zero')
    unshielded_label = absorb_pierce_damage_label(spec, 'unshielded')
    shielded_label = absorb_pierce_damage_label(spec, 'shielded')
    shield_before_label = absorb_pierce_shield_label(spec, BEFORE)
    shield_after_label = absorb_pierce_shield_label(spec, AFTER)

    def cast_steps() -> list[dict]:
        steps = [{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.spell}]
        if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
            steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
        steps += required_aura_steps(facts)
        steps += [{'action': 'set_aura', 'actor': CASTER, 'target': TARGET, 'spell': aura, 'stacks': stacks}
                  for aura, stacks in spec.target_auras]
        steps.append({'action': 'cast', 'actor': CASTER, 'spell': spec.spell, 'target': TARGET})
        steps.append({'action': 'wait', 'label': f'{spec.spell} settle', 'ms': spec.wait_ms})
        return steps

    steps = base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}] + [
        measurement(zero_label, CASTER, 'spell_damage_total', spell=spec.damage_spell, target=TARGET)] + \
        cast_steps() + [
        measurement(unshielded_label, CASTER, 'spell_damage_total', spell=spec.damage_spell, target=TARGET),
        {'action': 'set_aura', 'actor': CASTER, 'target': TARGET, 'spell': spec.shield_aura, 'stacks': 1},
        {'action': 'assert', 'label': f'{spec.spell} SETUP: the shield is up on the dummy', 'actor': TARGET,
         'metric': 'aura', 'spell': spec.shield_aura, 'equals': 1, 'within_ms': 2000},
        measurement(shield_before_label, TARGET, 'aura_amount', spell=spec.shield_aura, effect=0)] + \
        cast_steps() + [
        measurement(shielded_label, CASTER, 'spell_damage_total', spell=spec.damage_spell, target=TARGET),
        measurement(shield_after_label, TARGET, 'aura_amount', spell=spec.shield_aura, effect=0)]
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour absorb pierce ratio',
        'contract': f'{spec.damage_spell}\'s own cumulative spell_damage_total against the dummy is read once '
                    f'with no shield present and once more after {spec.shield_aura} is set directly on the '
                    f'dummy (recipient of its own real SPELL_AURA_SCHOOL_ABSORB effect), isolating whether the '
                    f'second cast\'s own damage increment is reduced by that shield; {spec.shield_aura}\'s own '
                    f'remaining aura_amount is read immediately before and after that second cast too, so a '
                    f'shield the piercing claim should leave untouched cannot quietly absorb part of the hit '
                    f'without the damage ratio catching it.',
        'players': [player_fixture(class_file)],
        'creatures': [creature_fixture(class_file)],
        'steps': steps}
    label = f'{spec.spell} {BEHAVIOUR_ABSORB_PIERCE_RATIO}'
    model = {'kind': 'absorb_pierce_ratio', 'zero_label': zero_label, 'unshielded_label': unshielded_label,
             'shielded_label': shielded_label, 'shield_before_label': shield_before_label,
             'shield_after_label': shield_after_label, 'expected_ratio': spec.expected_ratio,
             'tolerance': spec.tolerance, 'quote': entry.quote}
    expectation = Expectation(label, BEHAVIOUR_ABSORB_PIERCE_RATIO, spec.spell, spec.shield_aura, None,
                              str(spec.expected_ratio), prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def absorb_pierce_ratio_spec(entry: dict) -> AbsorbPierceRatioSpec:
    return AbsorbPierceRatioSpec(entry['spell'], entry['name'], entry['quote'], entry['expected_ratio'],
                                 entry['damage_spell'], entry['shield_aura'], entry.get('tolerance', 0.05),
                                 entry.get('wait_ms', DEFAULT_ABSORB_PIERCE_WAIT_MS),
                                 tuple((int(spell), int(stacks)) for spell, stacks in entry.get('target_auras', ())))


@dataclass(frozen=True)
class CastAppliesAuraSpec:
    spell: int
    name: str
    quote: str
    expected_ms: float
    applied_aura: int
    target: str = CASTER
    cast_spell: int | None = None
    cast_target: str | None = None
    control_ms: float | None = None
    control_clear: tuple[int, ...] = ()
    label_suffix: str = ''
    extra_cast: 'ExtraCast | None' = None
    cast_target_health_pct: int | None = None
    force_crit: str | None = None
    caster_auras: tuple[int, ...] = ()
    dummy_distance: float | None = None
    read_after_ms: int | None = None
    dummy_entry: int | None = None
    target_auras: tuple[tuple[int, int], ...] = ()
    ranged_slot_cast: bool = False


@dataclass(frozen=True)
class ExtraCast:
    spell: int
    target: str
    after_ms: int


def cast_applies_aura_steps(records: Records, spec: CastAppliesAuraSpec) -> tuple[list[dict], list[dict]]:
    auras = [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': 1} for aura in spec.caster_auras]
    auras += [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': stacks, 'target': TARGET,
               'caster': CASTER} for aura, stacks in spec.target_auras]
    if spec.cast_spell is None:
        return [], auras + [{'action': 'cast', 'actor': CASTER, 'spell': spec.spell, 'target': spec.target}]
    facts = facts_of(records, spec.cast_spell)
    target = spec.cast_target or spec.target
    health = [] if spec.cast_target_health_pct is None else [fixture_health_step(target, spec.cast_target_health_pct)]
    return ([{'action': 'learn', 'actor': CASTER, 'spell': spec.cast_spell}],
            cast_gate_power_step(facts) + required_aura_steps(facts) + auras + health
            + [{'action': 'cast', 'actor': CASTER, 'spell': spec.cast_spell, 'target': target}])


def cast_applies_aura_target_auras(entry: dict) -> tuple[tuple[int, int], ...]:
    raw = entry.get('target_auras', ())
    target = entry.get('target', CASTER)
    cast_target = (entry.get('cast_target') or target) if entry.get('cast_spell') is not None else target
    if (not isinstance(raw, (list, tuple))
            or any(not isinstance(item, (list, tuple)) or len(item) != 2
                   or any(type(value) is not int or value < 1 for value in item) for item in raw)):
        raise ValueError(f'{entry["spell"]} cast_applies_aura target_auras are [aura, stacks] pairs of positive whole '
                         f'numbers, not {raw!r}')
    if raw and cast_target != TARGET:
        raise ValueError(f'{entry["spell"]} cast_applies_aura target_auras are set on the {TARGET}, so the cast needs '
                         f'the {TARGET} as its target, not {cast_target!r}')
    return tuple((aura, stacks) for aura, stacks in raw)


def cast_applies_aura_target_auras_text(spec: CastAppliesAuraSpec) -> str:
    if not spec.target_auras:
        return ''
    return (f' Right before every cast of {spec.cast_spell or spec.spell}, the caster sets the fixture auras '
            f'{[list(aura) for aura in spec.target_auras]} (spell, stacks) on the {TARGET}, after the absent read, so '
            f'a cast effect that needs that state on its target finds it.')


def extra_cast_setup(records: Records, extra: ExtraCast | None, known: int) -> list[dict]:
    if extra is None:
        return []
    learn = [] if extra.spell == known else [{'action': 'learn', 'actor': CASTER, 'spell': extra.spell}]
    return learn + required_target_health_steps(facts_of(records, extra.spell), extra.target)


def extra_cast_steps(records: Records, extra: ExtraCast) -> list[dict]:
    facts = facts_of(records, extra.spell)
    return ([{'action': 'wait', 'label': f'{extra.spell} extra cast wait', 'ms': extra.after_ms},
             {'action': 'reset_cooldown', 'actor': CASTER, 'spell': extra.spell}]
            + cast_gate_power_step(facts) + required_aura_steps(facts)
            + [{'action': 'cast', 'actor': CASTER, 'spell': extra.spell, 'target': extra.target}])


def cast_applies_aura_distance(records: Records, spec: CastAppliesAuraSpec) -> float:
    cast_at_dummy = (spec.cast_target or spec.target) == TARGET
    return dummy_placement(records, spec.spell, spec.dummy_distance,
                           (spec.cast_spell or spec.spell) if cast_at_dummy else None)


def cast_applies_aura_creature(class_file: dict, spec: CastAppliesAuraSpec, distance: float) -> dict:
    creature = creature_fixture(class_file, distance)
    return creature if spec.dummy_entry is None else {**creature, 'entry': spec.dummy_entry}


def cast_applies_aura_entry_text(spec: CastAppliesAuraSpec) -> str:
    if spec.dummy_entry is None:
        return ''
    return (f' The dummy is creature entry {spec.dummy_entry} instead of entry {DUMMY_ENTRY}, so that its own '
            f'creature template state (its equipment, for a disarm) is what {spec.applied_aura} acts on.')


def cast_applies_aura_label(spec: CastAppliesAuraSpec, moment: str) -> str:
    return f'{spec.spell} {spec.applied_aura} aura_duration_ms cast_applies_aura {moment}'


def cast_applies_aura_scenario(class_file: dict, spec: CastAppliesAuraSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'cast_applies_aura', spec.quote, spec.expected_ms)
    before_label = cast_applies_aura_label(spec, BEFORE)
    after_label = cast_applies_aura_label(spec, AFTER)
    cast_time_ms = cast_applies_aura_read_after_bound(records, spec)
    learned, cast = cast_applies_aura_steps(records, spec)
    extra = extra_cast_steps(records, spec.extra_cast) if spec.extra_cast else []
    expected_ms = spec.expected_ms - (spec.extra_cast.after_ms if spec.extra_cast else 0)
    steps = (base_steps(class_file) + ally_group_steps({spec.cast_target})
             + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}] + learned
             + extra_cast_setup(records, spec.extra_cast, spec.spell)
             + [measurement(before_label, spec.target, 'aura_duration_ms', spell=spec.applied_aura)] + cast + extra
             + read_after_wait(spec)
             + [measurement(after_label, spec.target, 'aura_duration_ms', spell=spec.applied_aura)])
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour cast applies aura',
        'contract': f'{spec.applied_aura}\'s remaining aura_duration_ms on the {spec.target} is read once right '
                    f'after {spec.spell} is learned, before it is ever cast (expected absent, 0 ms, since nothing else '
                    f'in this scenario could have applied {spec.applied_aura}), and once right after casting '
                    f'{spec.spell} (expected within {CAST_MARGIN_MS:g} ms below its own SpellDuration.dbc value '
                    f'of {spec.expected_ms:g} ms, the same instant-cast tick loss every aura_duration_ms check in '
                    f'this tool tolerates), proving the cast itself applies {spec.applied_aura} rather than only '
                    f'its $d token matching when read without a cast.',
        'players': [cast_applies_aura_player(class_file, spec)] + ally_players(class_file, {spec.cast_target}),
        'steps': steps}
    if TARGET in (spec.target, spec.cast_target):
        distance = cast_applies_aura_distance(records, spec)
        scenario['creatures'] = [cast_applies_aura_creature(class_file, spec, distance)]
        scenario['contract'] += dummy_placement_text(distance) + cast_applies_aura_entry_text(spec)
    label = f'{spec.spell} behaviour_cast_applies_aura' + (f' {spec.label_suffix}' if spec.label_suffix else '')
    if spec.read_after_ms is not None and cast_time_ms:
        scenario['contract'] += (f' The cast of {spec.cast_spell or spec.spell} takes {cast_time_ms} ms '
                                 f'and '
                                 f'{spec.applied_aura} travels to the {spec.target} after it, so the second read waits '
                                 f'{spec.read_after_ms} ms from the start of the cast for it to land, below that cast '
                                 f'time plus the same {CAST_MARGIN_MS:g} ms band.')
    elif spec.read_after_ms is not None:
        scenario['contract'] += (f' {spec.applied_aura} travels to the {spec.target} after the cast, so the second '
                                 f'read waits {spec.read_after_ms} ms for it to land, inside the same '
                                 f'{CAST_MARGIN_MS:g} ms band.')
    scenario['contract'] += cast_applies_aura_target_auras_text(spec)
    if spec.extra_cast:
        scenario['contract'] += (f' {spec.extra_cast.spell} is cast at the {spec.extra_cast.target} '
                                 f'{spec.extra_cast.after_ms} ms after the cast and before the second read, which '
                                 f'expects the stated {spec.expected_ms:g} ms less those {spec.extra_cast.after_ms} '
                                 f'ms.')
    model = {'kind': 'cast_applies_aura', 'before_label': before_label, 'after_label': after_label,
             'expected_ms': expected_ms, 'quote': entry.quote}
    expectation = Expectation(label, BEHAVIOUR_CAST_APPLIES_AURA, spec.spell, spec.applied_aura, None,
                              str(spec.expected_ms), prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def read_after_wait(spec: CastAppliesAuraSpec) -> list[dict]:
    if spec.read_after_ms is None:
        return []
    return [{'action': 'wait', 'label': f'{spec.spell} {spec.applied_aura} read after wait', 'ms': spec.read_after_ms}]


def cast_applies_aura_read_after(entry: dict) -> int | None:
    raw = entry.get('read_after_ms')
    if raw is None:
        return None
    if isinstance(raw, bool) or not isinstance(raw, int) or raw <= 0:
        raise ValueError(f'{entry["spell"]} cast_applies_aura read_after_ms {raw!r} is not a whole number of ms '
                         f'above 0')
    return raw


def ranged_slot_cast_ms(records: Records, spell: int) -> int:
    cast_time_ms = facts_of(records, spell).cast_time_ms
    ranged = records.field('Spell', spell, 'Attributes') & USES_RANGED_SLOT_ATTRIBUTE
    return RANGED_SLOT_CAST_MS if ranged and cast_time_ms else 0


def cast_applies_aura_read_after_bound(records: Records, spec: CastAppliesAuraSpec) -> int:
    cast_spell = spec.cast_spell or spec.spell
    cast_time_ms = facts_of(records, cast_spell).cast_time_ms
    if spec.ranged_slot_cast:
        raise ValueError(f'{spec.spell} cast_applies_aura ranged_slot_cast is obsolete: '
                         f'SpellInfo::CalcCastTime no longer adds 500 ms to ranged-slot spells')
    if spec.read_after_ms is not None and spec.read_after_ms >= cast_time_ms + CAST_MARGIN_MS:
        raise ValueError(f'{spec.spell} cast_applies_aura read_after_ms {spec.read_after_ms} is not below the '
                         f'{cast_time_ms} ms cast time of {cast_spell} plus the {CAST_MARGIN_MS:g} ms band')
    return cast_time_ms


def cast_applies_aura_player(class_file: dict, spec: CastAppliesAuraSpec) -> dict:
    player = player_fixture(class_file)
    return {**player, FORCE_CRIT_RATINGS[spec.force_crit]: FORCED_CRIT_RATING} if spec.force_crit else player


def cast_applies_aura_dummy_entry(entry: dict) -> int | None:
    raw = entry.get('dummy_entry')
    if raw is None:
        return None
    if isinstance(raw, bool) or not isinstance(raw, int) or raw <= 0:
        raise ValueError(f'{entry["spell"]} cast_applies_aura dummy_entry {raw!r} is not a creature entry above 0')
    if TARGET not in (entry.get('target', CASTER), entry.get('cast_target')):
        raise ValueError(f'{entry["spell"]} cast_applies_aura dummy_entry {raw} needs the {TARGET} as target or '
                         f'cast_target')
    return raw


def cast_applies_aura_spec(entry: dict) -> CastAppliesAuraSpec:
    control = entry.get('control')
    force_crit = entry.get('force_crit')
    if force_crit is not None and (force_crit not in FORCE_CRIT_RATINGS or entry.get('cast_spell') is None):
        raise ValueError(f'{entry["spell"]} cast_applies_aura forces a {force_crit!r} crit, which needs a cast_spell '
                         f'and one of {sorted(FORCE_CRIT_RATINGS)}')
    if control is not None and entry.get('cast_spell') is None:
        raise ValueError(f'{entry["spell"]} cast_applies_aura sets a control arm without a cast_spell to cast '
                         f'before {entry["spell"]} is learned')
    raw = control.get('extra_cast') if control else None
    if raw is not None and set(raw) != {'spell', 'target', 'after_ms'}:
        raise ValueError(f'{entry["spell"]} cast_applies_aura extra_cast names {sorted(raw)}, not spell, target and '
                         f'after_ms')
    extra = ExtraCast(raw['spell'], raw['target'], int(raw['after_ms'])) if raw is not None else None
    return CastAppliesAuraSpec(entry['spell'], entry['name'], entry['quote'], entry['expected_ms'],
                               entry['applied_aura'], entry.get('target', CASTER), entry.get('cast_spell'),
                               entry.get('cast_target'), control['expected_ms'] if control else None,
                               tuple(control.get('clear_auras', ())) if control else (),
                               entry.get('label_suffix', ''), extra, entry.get('cast_target_health_pct'), force_crit,
                               tuple(int(aura) for aura in entry.get('caster_auras', ())), entry.get('dummy_distance'),
                               cast_applies_aura_read_after(entry), cast_applies_aura_dummy_entry(entry),
                               cast_applies_aura_target_auras(entry), cast_applies_aura_ranged_slot(entry))


def cast_applies_aura_ranged_slot(entry: dict) -> bool:
    raw = entry.get('ranged_slot_cast', False)
    if type(raw) is not bool:
        raise ValueError(f'{entry["spell"]} cast_applies_aura ranged_slot_cast is true or false, not {raw!r}')
    return raw


DEBT_ASSERT_TIMEOUT_MS = 2000
AMOUNT_DELTA_CAST_WAIT_MS = 150


@dataclass(frozen=True)
class DurationSpec:
    spell: int
    name: str
    quote: str
    expected_ms: float
    target_aura: int
    debt_aura: int
    breaker_spell: int
    striker_entry: int
    mechanism_file: str
    override_file: str
    reduce_function: str


def duration_label(spec: DurationSpec, moment: str) -> str:
    return f'{spec.spell} {spec.target_aura} duration {moment}'


def duration_crit_label(spec: DurationSpec) -> str:
    return f'{spec.spell} forced_crit_count'


def duration_debt_label(spec: DurationSpec) -> str:
    return f'{spec.spell} {spec.target_aura} debt_amount'


def duration_scenario(class_file: dict, spec: DurationSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'duration', spec.quote, spec.expected_ms)
    swing_ms = swing_interval(class_file)
    if swing_ms <= CAST_SETTLE_MS:
        raise NotModelled(f'{spec.name} needs a swing interval above {CAST_SETTLE_MS} ms to isolate one forced '
                          f'crit from the next natural swing, got {swing_ms} ms')
    fixture = dict(player_fixture(class_file)) | {'melee_crit_rating': FORCED_CRIT_RATING}
    target = creature_fixture(class_file)
    striker = {'id': STRIKER, 'owner': CASTER, 'entry': spec.striker_entry, 'level': class_file['level'],
              'health': STRIKER_HEALTH, 'distance': STRIKER_DISTANCE, 'reaction': 1, 'spell_hit_bonus': 100}
    before_label = duration_label(spec, BEFORE)
    after_label = duration_label(spec, AFTER)
    crit_label = duration_crit_label(spec)
    debt_label = duration_debt_label(spec)
    steps = base_steps(class_file) + [
        {'action': 'set_aura', 'actor': CASTER, 'spell': spec.debt_aura, 'stacks': 1},
        {'action': 'cast', 'actor': STRIKER, 'spell': spec.breaker_spell, 'target': CASTER},
        {'action': 'wait', 'label': f'{spec.spell} debt settle', 'ms': CAST_SETTLE_MS},
        {'action': 'assert', 'label': debt_label, 'actor': CASTER, 'metric': 'aura_amount', 'spell': spec.target_aura,
         'effect': 0, 'min': 1, 'within_ms': DEBT_ASSERT_TIMEOUT_MS},
        {'action': 'learn', 'actor': CASTER, 'spell': spec.spell},
        measurement(before_label, CASTER, 'aura_duration_ms', spell=spec.target_aura),
        {'action': 'attack', 'actor': CASTER, 'target': TARGET},
        {'action': 'wait', 'label': 'forced swing', 'ms': CAST_SETTLE_MS},
        {'action': 'stop_attack', 'actor': CASTER},
        measurement(after_label, CASTER, 'aura_duration_ms', spell=spec.target_aura),
        measurement(crit_label, CASTER, 'melee_damage_count', hand=MAIN_HAND, critical=True),
    ]
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour duration',
        'contract': f'A striker (creature entry {spec.striker_entry}) casts {spec.breaker_spell} directly at the '
                    f'caster, who carries {spec.debt_aura} (the real "delay 40% of direct damage taken" shield), '
                    f'so the real damage-absorb hook applies a nonzero debt to {spec.target_aura} and resets its '
                    f'duration to its DBC maximum (`{spec.mechanism_file}` `Delay`), rather than `set_aura`-ing '
                    f'{spec.target_aura} directly: a stacks-only fixture leaves its debt amount at 0 (the '
                    f'SPELL_AURA_PERIODIC_DUMMY `BasePoints -1` override in `{spec.override_file}`), and '
                    f'a zero debt makes `{spec.reduce_function}`\'s own `reduction >= amount` branch remove the '
                    f'aura outright on the very first crit regardless of whether {spec.name}\'s duration claim '
                    f'holds, which would misjudge every run as `alert` for the wrong reason (confirmed by an '
                    f'exploratory `coa-verify --ram` run of the `set_aura`-only shape). A single forced melee crit '
                    f'({FORCED_CRIT_RATING} melee_crit_rating on the scenario\'s own player fixture, not the class '
                    f'file\'s shared ratings) against a plain dummy then reads {spec.target_aura}\'s '
                    f'aura_duration_ms before and after a {CAST_SETTLE_MS} ms wait: starting an attack lands its '
                    f'first swing immediately (observed: a {swing_ms} ms wait after \'attack\' measures two '
                    f'crits, one immediate and one at the weapon\'s own {swing_ms} ms speed, so the wait here is '
                    f'kept under {swing_ms} ms to isolate exactly one), and the natural elapsed time the engine '
                    f'decrements regardless is this wait, plus {spec.expected_ms:g} ms if the passive\'s own '
                    f'claim holds. The striker\'s spell_hit_bonus is forced to 100 so this single direct-damage '
                    f'swing cannot miss (Unit::MagicSpellHitResult, Unit.cpp:3970-4028, gives Smite only a base '
                    f'~96% hit chance at equal level otherwise), which was the actual source of a round-2 flaky '
                    f'failure (round2/run-report.md), misdiagnosed there as a wait-margin issue.',
        'players': [fixture],
        'creatures': [target, striker],
        'steps': steps}
    label = f'{spec.spell} behaviour_duration'
    model = {'kind': 'duration', 'before_label': before_label, 'after_label': after_label,
             'count_label': crit_label, 'expected_ms': spec.expected_ms, 'wait_ms': CAST_SETTLE_MS,
             'quote': entry.quote}
    expectation = Expectation(label, BEHAVIOUR_DURATION, spec.spell, spec.target_aura, None, str(spec.expected_ms),
                              prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def duration_spec(entry: dict) -> DurationSpec:
    return DurationSpec(entry['spell'], entry['name'], entry['quote'], entry['expected_ms'], entry['target_aura'],
                        entry['debt_aura'], entry['breaker_spell'], entry['striker_entry'],
                        entry['mechanism_file'], entry['override_file'], entry['reduce_function'])


@dataclass(frozen=True)
class AmountDeltaSpec:
    spell: int
    name: str
    quote: str
    fraction: float
    target_aura: int
    debt_aura: int
    breaker_spell: int
    striker_entry: int
    trigger_spell: int
    mechanism_file: str
    reduce_function: str
    mechanism_label: str


def amount_delta_label(spec: AmountDeltaSpec, phase: str, moment: str) -> str:
    return f'{spec.target_aura} amount {phase} {moment}'


def amount_delta_phase_steps(spec: AmountDeltaSpec, facts_trigger, phase: str) -> tuple[list[dict], str, str]:
    before_label = amount_delta_label(spec, phase, BEFORE)
    after_label = amount_delta_label(spec, phase, AFTER)
    steps = [
        {'action': 'set_aura', 'actor': CASTER, 'spell': spec.debt_aura, 'stacks': 1},
        {'action': 'cast', 'actor': STRIKER, 'spell': spec.breaker_spell, 'target': CASTER},
        {'action': 'wait', 'label': f'{spec.spell} {phase} debt settle', 'ms': CAST_SETTLE_MS},
        {'action': 'assert', 'label': f'{spec.spell} {phase} SETUP: the debt is established', 'actor': CASTER,
         'metric': 'aura_amount', 'spell': spec.target_aura, 'effect': 0, 'min': 1,
         'within_ms': DEBT_ASSERT_TIMEOUT_MS},
        measurement(before_label, CASTER, 'aura_amount', spell=spec.target_aura, effect=0),
    ]
    if facts_trigger.mana_cost > 0 and not facts_trigger.mana_cost_percentage and not facts_trigger.mana_cost_per_level:
        steps.extend(pay_power_steps(facts_trigger.power_type, facts_trigger.mana_cost))
    steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.trigger_spell})
    steps += required_aura_steps(facts_trigger)
    steps.append({'action': 'cast', 'actor': CASTER, 'spell': spec.trigger_spell, 'target': CASTER})
    steps.append({'action': 'wait', 'label': f'{spec.spell} {phase} cast settle', 'ms': AMOUNT_DELTA_CAST_WAIT_MS})
    steps.append(measurement(after_label, CASTER, 'aura_amount', spell=spec.target_aura, effect=0))
    return steps, before_label, after_label


def amount_delta_scenario(class_file: dict, spec: AmountDeltaSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'amount_delta', spec.quote, spec.fraction)
    class_file = armed_for(class_file, records, spec.trigger_spell)
    facts_trigger = facts_of(records, spec.trigger_spell)
    striker = {'id': STRIKER, 'owner': CASTER, 'entry': spec.striker_entry, 'level': class_file['level'],
              'health': STRIKER_HEALTH, 'distance': STRIKER_DISTANCE, 'reaction': 1, 'spell_hit_bonus': 100}
    without_steps, without_before, without_after = amount_delta_phase_steps(spec, facts_trigger, 'without')
    with_steps, with_before, with_after = amount_delta_phase_steps(spec, facts_trigger, 'with')
    steps = base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.trigger_spell}] \
        + without_steps + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}] + with_steps
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour amount delta',
        'contract': f'A striker (creature entry {spec.striker_entry}, forced to hit) casts {spec.breaker_spell} '
                    f'directly at the caster, who carries {spec.debt_aura}, to apply a nonzero debt to '
                    f'{spec.target_aura}; {spec.target_aura}\'s aura_amount effect 0 is read before and after a '
                    f'cast of {spec.trigger_spell}, once before {spec.name} is learned (the '
                    f'`{spec.mechanism_file}` `{spec.reduce_function}` call is gated on the passive and must leave '
                    f'the amount unchanged) and once after (must drop by {spec.fraction:.0%}, truncating integer '
                    f'division), each phase re-establishing its own debt from a fresh striker hit rather than '
                    f'reusing one amount across phases. The wait after the cast is kept at '
                    f'{AMOUNT_DELTA_CAST_WAIT_MS} ms, well under {spec.target_aura}\'s own 1000 ms periodic tick '
                    f'(EffectAmplitude[0] of {spec.target_aura}, which releases part of the staggered debt on its '
                    f'own schedule regardless of {spec.mechanism_label}), so neither read straddles a natural tick '
                    f'and the measured delta is attributable only to the cast.',
        'players': [player_fixture(class_file)],
        'creatures': [striker],
        'steps': steps}
    label = f'{spec.spell} behaviour_amount_delta'
    model = {'kind': 'amount_delta', 'without_before_label': without_before, 'without_after_label': without_after,
             'with_before_label': with_before, 'with_after_label': with_after, 'fraction': spec.fraction,
             'quote': entry.quote}
    expectation = Expectation(label, BEHAVIOUR_AMOUNT_DELTA, spec.spell, spec.target_aura, None,
                              str(spec.fraction), prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def amount_delta_spec(entry: dict) -> AmountDeltaSpec:
    return AmountDeltaSpec(entry['spell'], entry['name'], entry['quote'], entry['fraction'], entry['target_aura'],
                           entry['debt_aura'], entry['breaker_spell'], entry['striker_entry'],
                           entry['trigger_spell'], entry['mechanism_file'], entry['reduce_function'],
                           entry['mechanism_label'])


@dataclass(frozen=True)
class CritGuaranteeSpec:
    spell: int
    name: str
    quote: str
    trial_spell: int
    target_entry: int
    target_type: int
    target_type_name: str
    attempts: int = CRIT_GUARANTEE_ATTEMPTS
    minimum_events: int = CRIT_GUARANTEE_MINIMUM_EVENTS


def crit_guarantee_labels(spec: CritGuaranteeSpec) -> tuple[str, str]:
    return (f'{spec.spell} {spec.trial_spell} crit_guarantee crit',
            f'{spec.spell} {spec.trial_spell} crit_guarantee noncrit')


def crit_guarantee_control_labels(spec: CritGuaranteeSpec) -> tuple[str, str]:
    return (f'{spec.spell} {spec.trial_spell} crit_guarantee control crit',
            f'{spec.spell} {spec.trial_spell} crit_guarantee control noncrit')


def crit_guarantee_scenario(class_file: dict, spec: CritGuaranteeSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'crit_guarantee', spec.quote, 1.0)
    crit_label, noncrit_label = crit_guarantee_labels(spec)
    control_crit_label, control_noncrit_label = crit_guarantee_control_labels(spec)
    attempt_ms = swing_interval(class_file)
    waited_ms = spec.attempts * attempt_ms
    target = {**creature_fixture(class_file), 'entry': spec.target_entry, 'reaction': 0}
    control = {**creature_fixture(class_file), 'id': CRIT_GUARANTEE_CONTROL_TARGET, 'reaction': 0}
    steps = (base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell},
             {'action': 'attack', 'actor': CASTER, 'target': TARGET},
             {'action': 'wait', 'label': 'swings', 'ms': waited_ms},
             {'action': 'stop_attack', 'actor': CASTER},
             {'action': 'wait', 'label': 'drain', 'ms': DRAIN_MS},
             measurement(crit_label, CASTER, 'spell_damage_count', spell=spec.trial_spell, target=TARGET,
                        critical=True),
             measurement(noncrit_label, CASTER, 'spell_damage_count', spell=spec.trial_spell, target=TARGET,
                        critical=False),
             {'action': 'attack', 'actor': CASTER, 'target': CRIT_GUARANTEE_CONTROL_TARGET},
             {'action': 'wait', 'label': 'control swings', 'ms': waited_ms},
             {'action': 'stop_attack', 'actor': CASTER},
             {'action': 'wait', 'label': 'control drain', 'ms': DRAIN_MS},
             measurement(control_crit_label, CASTER, 'spell_damage_count', spell=spec.trial_spell,
                        target=CRIT_GUARANTEE_CONTROL_TARGET, critical=True),
             measurement(control_noncrit_label, CASTER, 'spell_damage_count', spell=spec.trial_spell,
                        target=CRIT_GUARANTEE_CONTROL_TARGET, critical=False)])
    scenario = {'schema': 1,
               'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour crit guarantee',
               'contract': f'{spec.attempts} auto-attack swings against a {spec.target_type_name} target '
                           f'(creature_template.type {spec.target_type}, entry {spec.target_entry}); every '
                           f'triggered hit of {spec.trial_spell} logged against it must be critical. A further '
                           f'{spec.attempts} swings against a non-{spec.target_type_name} control target (entry '
                           f'{DUMMY_ENTRY}) must NOT read an unconditional 100% crit ratio, proving the guarantee '
                           f'is specific to {spec.target_type_name} and not a universal crit override.',
               'players': [player_fixture(class_file)], 'creatures': [target, control], 'steps': steps,
               'timeout_ms': 2 * (waited_ms + DRAIN_MS) + TIMEOUT_MARGIN_MS}
    label = f'{spec.spell} behaviour_crit_guarantee {spec.trial_spell}'
    model = {'crit_label': crit_label, 'noncrit_label': noncrit_label, 'minimum_events': spec.minimum_events,
            'trial_spell': spec.trial_spell, 'target_name': f'{spec.target_type_name} (entry {spec.target_entry})',
            'creature_type_source': f'creature_template.type {spec.target_type} ({spec.target_type_name})',
            'control_crit_label': control_crit_label, 'control_noncrit_label': control_noncrit_label,
            'control_target_name': f'a non-{spec.target_type_name} control (entry {DUMMY_ENTRY})',
            'control_max_ratio': CRIT_GUARANTEE_CONTROL_MAX_RATIO, 'quote': entry.quote}
    expectation = Expectation(label, BEHAVIOUR_CRIT_GUARANTEE, spec.spell, spec.trial_spell, None, '1.0',
                              prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def crit_guarantee_spec(entry: dict) -> CritGuaranteeSpec:
    return CritGuaranteeSpec(entry['spell'], entry['name'], entry['quote'], entry['trial_spell'],
                             entry['target_entry'], entry['target_type'], entry['target_type_name'],
                             entry.get('attempts', CRIT_GUARANTEE_ATTEMPTS),
                             entry.get('minimum_events', CRIT_GUARANTEE_MINIMUM_EVENTS))


AURA_GRANT_SETTLE_MS = 500
DEFAULT_CHAIN_AURA = 704576


@dataclass(frozen=True)
class AuraGrantSpec:
    spell: int
    name: str
    quote: str
    trigger_spell: int
    oath_aura: int
    chain_aura: int = DEFAULT_CHAIN_AURA


def aura_grant_label(spec: AuraGrantSpec, moment: str) -> str:
    return f'{spec.chain_aura} amount grant {spec.spell} {moment}'


def aura_grant_scenario(class_file: dict, spec: AuraGrantSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'aura_grant', spec.quote, 1)
    class_file = armed_for(class_file, records, spec.trigger_spell)
    facts = facts_of(records, spec.trigger_spell)
    before_label = aura_grant_label(spec, BEFORE)
    after_label = aura_grant_label(spec, AFTER)
    oath_label = f'{spec.oath_aura} aura grant {spec.spell} after'
    steps = []
    if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
        steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
    steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.trigger_spell})
    steps += required_aura_steps(facts)
    steps.append(measurement(before_label, CASTER, 'aura_stacks', spell=spec.chain_aura))
    steps.append({'action': 'cast', 'actor': CASTER, 'spell': spec.trigger_spell, 'target': TARGET})
    steps.append({'action': 'wait', 'ms': AURA_GRANT_SETTLE_MS})
    steps.append(measurement(after_label, CASTER, 'aura_stacks', spell=spec.chain_aura))
    steps.append(measurement(oath_label, CASTER, 'aura', spell=spec.oath_aura))
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour aura grant',
        'contract': f'A single cast of {spec.trigger_spell} against a fresh target, by a caster holding no prior '
                    f'Oath, grants Oath aura {spec.oath_aura} and increases the Oath Chain ({spec.chain_aura}) '
                    f'stack by exactly 1, read via aura_stacks before and after the cast.',
        'players': [player_fixture(class_file)], 'creatures': [creature_fixture(class_file)],
        'steps': base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.trigger_spell}]
                 + steps}
    label = f'{spec.spell} behaviour_aura_grant'
    model = {'kind': 'aura_grant', 'before_label': before_label, 'after_label': after_label,
            'oath_label': oath_label, 'oath_aura': spec.oath_aura, 'chain_aura': spec.chain_aura, 'expected': 1,
            'quote': entry.quote}
    expectation = Expectation(label, BEHAVIOUR_AURA_GRANT, spec.spell, spec.trigger_spell, None, '1',
                              prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def aura_grant_spec(entry: dict) -> AuraGrantSpec:
    return AuraGrantSpec(entry['spell'], entry['name'], entry['quote'], entry['trigger_spell'], entry['oath_aura'],
                        entry.get('chain_aura', DEFAULT_CHAIN_AURA))


OATH_CONSUMPTION_SETTLE_MS = 500


@dataclass(frozen=True)
class OathConsumptionSpec:
    spell: int
    name: str
    quote: str
    trigger_spell: int
    oath_spell: int
    relation: str
    expected: float
    metric: str
    effect: int = 0
    periodic: bool = False
    target: str = TARGET
    other_oath_spell: int = 0
    combine: str = 'multiplicative'


def oath_consumption_label(spec: OathConsumptionSpec, moment: str) -> str:
    return f'{spec.spell} {spec.metric} oath_consumption_{moment}'


def oath_consumption_scenario(class_file: dict, spec: OathConsumptionSpec) -> tuple[dict, list[Expectation]]:
    if spec.relation not in ('ratio', 'flat'):
        raise NotModelled(f'oath_consumption relation {spec.relation!r} is neither ratio nor flat')
    if spec.combine not in ('multiplicative', 'additive'):
        raise NotModelled(f'oath_consumption combine {spec.combine!r} is neither multiplicative nor additive')
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'oath_consumption', spec.quote, spec.expected)
    class_file = armed_for(class_file, records, spec.trigger_spell)
    facts = facts_of(records, spec.trigger_spell)
    before_label = oath_consumption_label(spec, BEFORE)
    after_label = oath_consumption_label(spec, AFTER)
    stacks_label = f'{spec.oath_spell} aura_stacks oath_consumption {spec.spell} after'
    read_fields = {'spell': spec.trigger_spell, 'target': spec.target, 'effect': spec.effect,
                  'periodic': spec.periodic}
    steps = [measurement(before_label, CASTER, spec.metric, **read_fields),
             {'action': 'set_aura', 'actor': CASTER, 'spell': spec.oath_spell, 'stacks': 1},
             measurement(after_label, CASTER, spec.metric, **read_fields)]
    other_alone_label = other_label = other_stacks_label = None
    if spec.other_oath_spell:
        other_alone_label = f'{spec.other_oath_spell} {spec.metric} oath_consumption_other_alone'
        other_label = f'{spec.oath_spell}+{spec.other_oath_spell} {spec.metric} oath_consumption_both'
        other_stacks_label = f'{spec.other_oath_spell} aura_stacks oath_consumption {spec.spell} after'
        steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spec.oath_spell, 'stacks': 0},
                 {'action': 'set_aura', 'actor': CASTER, 'spell': spec.other_oath_spell, 'stacks': 1},
                 measurement(other_alone_label, CASTER, spec.metric, **read_fields),
                 {'action': 'set_aura', 'actor': CASTER, 'spell': spec.oath_spell, 'stacks': 1},
                 measurement(other_label, CASTER, spec.metric, **read_fields)]
    if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
        steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
    steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.trigger_spell})
    steps += required_aura_steps(facts)
    steps.append({'action': 'cast', 'actor': CASTER, 'spell': spec.trigger_spell, 'target': spec.target})
    steps.append({'action': 'wait', 'ms': OATH_CONSUMPTION_SETTLE_MS})
    steps.append(measurement(stacks_label, CASTER, 'aura_stacks', spell=spec.oath_spell))
    if spec.other_oath_spell:
        steps.append(measurement(other_stacks_label, CASTER, 'aura_stacks', spell=spec.other_oath_spell))
    other_contract = ''
    if spec.other_oath_spell:
        combine_note = ('ratio relations add their bonus over the baseline, flat relations add'
                        if spec.combine == 'additive'
                        else 'ratio relations compound multiplicatively, flat relations add')
        other_contract = (f' A second, different Oath aura {spec.other_oath_spell} is also fixtured alone (with '
                          f'{spec.oath_spell} cleared) and then together with {spec.oath_spell}; the combined '
                          f'reading must match each Oath\'s own standalone contribution over the no-Oath baseline '
                          f'({combine_note}), proving the plural '
                          f'"for each consumed" wording credits distinct held Oaths rather than crediting only '
                          f'one. {spec.other_oath_spell}\'s own aura_stacks must also read 0 after the cast: every '
                          f'held Oath type is consumed, not just the one this metric happens to measure.')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour oath consumption',
        'contract': f'{spec.metric} of {spec.trigger_spell} (effect {spec.effect}) is read once with no Oath held '
                    f'and once immediately after fixturing Oath aura {spec.oath_spell} to 1 stack (set_aura, no '
                    f'cast), a deterministic formula call with no combat roll; the {spec.relation} delta between '
                    f'the two readings must match the Oath\'s own Spell.dbc SpellMod effect. {spec.trigger_spell} '
                    f'is then actually cast once and {spec.oath_spell}\'s aura_stacks is read afterward, which '
                    f'must read 0: casting a Breaker spell consumes the Oath (AscensionTemplar.cpp '
                    f'ClearOaths).{other_contract}',
        'players': [player_fixture(class_file)],
        'steps': base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.trigger_spell}]
                 + steps}
    if spec.target == TARGET:
        scenario['creatures'] = [creature_fixture(class_file)]
    label = f'{spec.spell} behaviour_oath_consumption'
    model = {'kind': 'oath_consumption', 'before_label': before_label, 'after_label': after_label,
            'stacks_label': stacks_label, 'relation': spec.relation, 'expected': spec.expected,
            'metric': spec.metric, 'oath_spell': spec.oath_spell, 'quote': entry.quote}
    if spec.other_oath_spell:
        model.update(other_oath_spell=spec.other_oath_spell, other_alone_label=other_alone_label,
                     both_label=other_label, other_stacks_label=other_stacks_label)
    if spec.combine != 'multiplicative':
        model['combine'] = spec.combine
    expectation = Expectation(label, BEHAVIOUR_OATH_CONSUMPTION, spec.spell, spec.trigger_spell, None,
                              str(spec.expected), prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def oath_consumption_spec(entry: dict) -> OathConsumptionSpec:
    return OathConsumptionSpec(entry['spell'], entry['name'], entry['quote'], entry['trigger_spell'],
                               entry['oath_spell'], entry['relation'], entry['expected'], entry['metric'],
                               entry.get('effect', 0), entry.get('periodic', False), entry.get('target', TARGET),
                               entry.get('other_oath_spell', 0), entry.get('combine', 'multiplicative'))


OATH_CONSUMPTION_REMOVAL_SETTLE_MS = 500
OATH_CONSUMPTION_REMOVAL_EXPIRE_MARGIN_MS = 1500


@dataclass(frozen=True)
class OathConsumptionRemovalSpec:
    spell: int
    name: str
    quote: str
    trigger_spell: int
    oath_spells: tuple[int, ...]
    oath_effect: int = 2
    settle_ms: int = OATH_CONSUMPTION_REMOVAL_SETTLE_MS
    expire_margin_ms: int = OATH_CONSUMPTION_REMOVAL_EXPIRE_MARGIN_MS


def oath_consumption_removal_amount_label(spec: OathConsumptionRemovalSpec, oath: int) -> str:
    return f'{spec.spell} {oath} aura_amount oath_consumption_removal before'


def oath_consumption_removal_script_label(spec: OathConsumptionRemovalSpec) -> str:
    return f'{spec.spell} aura_script_value oath_consumption_removal'


def oath_consumption_removal_stacks_label(spec: OathConsumptionRemovalSpec, oath: int, moment: str) -> str:
    return f'{spec.spell} {oath} aura_stacks oath_consumption_removal {moment}'


def oath_consumption_removal_scenario(class_file: dict, spec: OathConsumptionRemovalSpec
                                      ) -> tuple[dict, list[Expectation]]:
    if not spec.oath_spells:
        raise NotModelled('oath_consumption_removal needs at least one oath_spell')
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'oath_consumption_removal', spec.quote, 0.0)
    class_file = armed_for(class_file, records, spec.trigger_spell)
    facts = facts_of(records, spec.trigger_spell)
    amount_labels = [oath_consumption_removal_amount_label(spec, oath) for oath in spec.oath_spells]
    script_label = oath_consumption_removal_script_label(spec)
    before_removal_labels = [oath_consumption_removal_stacks_label(spec, oath, 'held') for oath in spec.oath_spells]
    after_removal_labels = [oath_consumption_removal_stacks_label(spec, oath, 'removed')
                            for oath in spec.oath_spells]
    duration_ms = records.duration_ms(spec.trigger_spell)
    remaining_ms = max(0, int(duration_ms) - spec.settle_ms) + spec.expire_margin_ms
    steps = []
    if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
        steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
    steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.trigger_spell})
    steps += required_aura_steps(facts)
    for oath in spec.oath_spells:
        steps.append({'action': 'set_aura', 'actor': CASTER, 'spell': oath, 'stacks': 1})
    for oath, label in zip(spec.oath_spells, amount_labels):
        steps.append(measurement(label, CASTER, 'aura_amount', spell=oath, effect=spec.oath_effect))
    steps.append({'action': 'cast', 'actor': CASTER, 'spell': spec.trigger_spell, 'target': CASTER})
    steps.append({'action': 'wait', 'label': f'{spec.spell} oath consumption removal settle', 'ms': spec.settle_ms})
    steps.append(measurement(script_label, CASTER, 'aura_script_value', spell=spec.trigger_spell,
                             key=spec.trigger_spell))
    for oath, label in zip(spec.oath_spells, before_removal_labels):
        steps.append(measurement(label, CASTER, 'aura_stacks', spell=oath))
    steps.append({'action': 'wait', 'label': f'{spec.spell} let the lifecycle aura expire', 'ms': remaining_ms})
    for oath, label in zip(spec.oath_spells, after_removal_labels):
        steps.append(measurement(label, CASTER, 'aura_stacks', spell=oath))
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour oath consumption removal',
        'contract': f'Each of {spec.oath_spells} is fixtured to 1 stack (set_aura, no cast) and its own EFFECT_'
                    f'{spec.oath_effect} aura_amount is read; {spec.trigger_spell} is then cast once at the caster '
                    f'and, {spec.settle_ms} ms later (well inside its own {duration_ms:g} ms duration), its own '
                    f'applied aura\'s aura_script_value (key {spec.trigger_spell}) must equal the sum of the '
                    f'fixtured Oaths\' own aura_amount readings; every Oath\'s own aura_stacks must still read 1 at '
                    f'that same moment (the Oath is not consumed by the cast), then after waiting out the rest of '
                    f'the aura\'s duration plus a {spec.expire_margin_ms} ms margin so it expires naturally, every '
                    f'Oath\'s own aura_stacks must read 0 (consumed only once the lifecycle aura is removed, '
                    f'AscensionTemplarAuras.cpp aura_ascension_templar_lifecycle::Remove).',
        'players': [player_fixture(class_file)],
        'steps': base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.trigger_spell}]
                 + steps}
    label = f'{spec.spell} behaviour_oath_consumption_removal'
    model = {'kind': 'oath_consumption_removal', 'amount_labels': amount_labels, 'script_label': script_label,
            'before_removal_labels': before_removal_labels, 'after_removal_labels': after_removal_labels,
            'oath_spells': list(spec.oath_spells), 'quote': entry.quote}
    expectation = Expectation(label, BEHAVIOUR_OATH_CONSUMPTION_REMOVAL, spec.spell, spec.trigger_spell, None,
                              'sum(oath aura_amount)', prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def oath_consumption_removal_spec(entry: dict) -> OathConsumptionRemovalSpec:
    return OathConsumptionRemovalSpec(entry['spell'], entry['name'], entry['quote'], entry['trigger_spell'],
                                      tuple(entry['oath_spells']), entry.get('oath_effect', 2),
                                      entry.get('settle_ms', OATH_CONSUMPTION_REMOVAL_SETTLE_MS),
                                      entry.get('expire_margin_ms', OATH_CONSUMPTION_REMOVAL_EXPIRE_MARGIN_MS))


ICD_GATE_REOPEN_MARGIN_MS = 500
ICD_GATE_FORCE_CRIT_RATINGS = {'melee': 'melee_crit_rating', 'spell': 'spell_crit_rating',
                               'ranged': 'ranged_crit_rating'}
ICD_GATE_KILL = 'kill'
ICD_GATE_KILL_VICTIMS = ('dummy', 'dummy2', 'dummy3')
ICD_GATE_KILL_STEP_YD = 2.0
ICD_GATE_KILL_BAND = 0.05


@dataclass(frozen=True)
class IcdGateSpec:
    spell: int
    name: str
    quote: str
    trigger_spell: int
    observe_spell: int
    internal_cooldown_ms: int
    target: str | None = TARGET
    caster_health_pct: int | None = None
    restore_charges: bool = False
    force_crit: str | None = None
    reopen_margin_ms: int = ICD_GATE_REOPEN_MARGIN_MS
    trigger_actor: str = CASTER
    striker_entry: int | None = None
    forced_roll: int | None = None
    dummy_distance: float | None = None
    closed_gap_ms: int | None = None
    forced_percent: int | None = None


def icd_gate_label(spec: IcdGateSpec, moment: str) -> str:
    return f'{spec.spell} spell_cast_count icd_gate_{moment}'


def icd_gate_time_label(spec: IcdGateSpec, moment: str) -> str:
    return f'{spec.spell} game_time_ms icd_gate_{moment}'


def icd_gate_kill_attempt(spec: IcdGateSpec, gap_ms: int, moment: str) -> list[dict]:
    return [{'action': 'attack_nearby', 'actor': CASTER, 'entry': DUMMY_ENTRY, 'kill': True},
            measurement(icd_gate_time_label(spec, moment), CASTER, 'game_time_ms'),
            {'action': 'wait', 'ms': gap_ms}]


def icd_gate_kill_victims(class_file: dict) -> list[dict]:
    return [{**creature_fixture(class_file, DUMMY_DISTANCE + index * ICD_GATE_KILL_STEP_YD), 'id': victim}
            for index, victim in enumerate(ICD_GATE_KILL_VICTIMS)]


def icd_gate_attempt_fixtures(spec: IcdGateSpec) -> list[dict]:
    fixtures = []
    if spec.target == ALLY:
        fixtures.append({'action': 'relocate', 'actor': CASTER, 'dx': CHARGE_OFFSET_YD})
    if spec.restore_charges:
        fixtures.append({'action': 'restore_charges', 'actor': CASTER, 'spell': spec.trigger_spell})
    if spec.caster_health_pct is not None:
        fixtures.append(fixture_health_step(CASTER, spec.caster_health_pct))
    return fixtures


def icd_gate_striker_attempt(spec: IcdGateSpec, gap_ms: int) -> list[dict]:
    health = [] if spec.caster_health_pct is None else [fixture_health_step(CASTER, spec.caster_health_pct)]
    return [*health, {'action': 'cast', 'actor': STRIKER, 'spell': spec.trigger_spell, 'target': CASTER},
            {'action': 'wait', 'ms': gap_ms}]


def icd_gate_scenario(class_file: dict, spec: IcdGateSpec) -> tuple[dict, list[Expectation]]:
    if spec.internal_cooldown_ms <= 0:
        raise NotModelled('internal_cooldown_gate needs a positive internal_cooldown_ms')
    if spec.trigger_actor == STRIKER and not (spec.striker_entry and spec.striker_entry > 0):
        raise ValueError(f'{spec.spell} internal_cooldown_gate needs a positive striker_entry when triggered by a '
                          f'striker')
    if spec.closed_gap_ms is not None and not 0 < spec.closed_gap_ms < spec.internal_cooldown_ms:
        raise ValueError(f'{spec.spell} internal_cooldown_gate closed_gap_ms {spec.closed_gap_ms} lies outside the '
                         f'{spec.internal_cooldown_ms} ms internal cooldown')
    kill = spec.trigger_actor == ICD_GATE_KILL
    if spec.trigger_actor == STRIKER and (spec.restore_charges or spec.force_crit or spec.forced_roll is not None
                                          or spec.dummy_distance is not None):
        raise ValueError(f'{spec.spell} internal_cooldown_gate triggered by a striker takes caster_health_pct and no '
                         f'restore_charges, force_crit, forced_roll or dummy_distance')
    if kill and (spec.trigger_spell or spec.target is not None or spec.forced_roll is not None
                 or spec.dummy_distance is not None or spec.force_crit or spec.restore_charges
                 or spec.caster_health_pct is not None or spec.closed_gap_ms is None):
        raise ValueError(f'{spec.spell} internal_cooldown_gate triggered by kills takes closed_gap_ms and no '
                         f'trigger_spell, target, forced_roll, dummy_distance, force_crit, restore_charges or '
                         f'caster_health_pct')
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'internal_cooldown_gate', spec.quote, 0.0)
    short_gap_ms = spec.closed_gap_ms or max(1, spec.internal_cooldown_ms // 2)
    reopen_gap_ms = spec.internal_cooldown_ms - short_gap_ms + spec.reopen_margin_ms
    labels = {moment: icd_gate_label(spec, moment) for moment in ('after1', 'after2', 'after3')}
    steps = []
    learn_steps = [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}]
    moments = iter(('kill1', 'kill2', 'kill3'))
    if kill:
        attempt = lambda gap_ms: icd_gate_kill_attempt(spec, gap_ms, next(moments))
    elif spec.trigger_actor == STRIKER:
        attempt = lambda gap_ms: icd_gate_striker_attempt(spec, gap_ms)
    else:
        class_file = armed_for(class_file, records, spec.trigger_spell)
        facts = facts_of(records, spec.trigger_spell)
        cast_target = spec.target if spec.target in (TARGET, ALLY) else None
        fixtures = icd_gate_attempt_fixtures(spec)
        attempt = lambda gap_ms: cast_steps(facts, spec.trigger_spell, cast_target, gap_ms, 1, fixtures)
        learn_steps = [{'action': 'learn', 'actor': CASTER, 'spell': spec.trigger_spell}] + learn_steps
        if spec.target == ALLY:
            steps.append({'action': 'group', 'actor': CASTER, 'target': ALLY})
    steps += attempt(short_gap_ms)
    steps.append(measurement(labels['after1'], CASTER, 'spell_cast_count', spell=spec.observe_spell))
    steps += attempt(reopen_gap_ms)
    steps.append(measurement(labels['after2'], CASTER, 'spell_cast_count', spell=spec.observe_spell))
    steps += attempt(DRAIN_MS)
    steps.append(measurement(labels['after3'], CASTER, 'spell_cast_count', spell=spec.observe_spell))
    trials = (f'Three killing blows of the caster on the dummies {list(ICD_GATE_KILL_VICTIMS)} (creature '
              f'{DUMMY_ENTRY}, nearest living first, harness attack_nearby with kill)' if kill else
              f'Three {"strikes" if spec.trigger_actor == STRIKER else "casts"} of {spec.trigger_spell}')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour internal cooldown gate',
        'contract': f'{trials}, '
                    f'{short_gap_ms} ms then {reopen_gap_ms} ms apart (total {short_gap_ms + reopen_gap_ms} ms, '
                    f'{spec.reopen_margin_ms} ms past the tooltip\'s own {spec.internal_cooldown_ms} ms internal '
                    f'cooldown): {spec.observe_spell}\'s spell_cast_count is read after each. It must not increase '
                    f'between the first and second cast (the gate is still closed {short_gap_ms} ms after the '
                    f'first fire, inside the {spec.internal_cooldown_ms} ms window) and must increase by exactly 1 '
                    f'between the second and third (the gate has reopened by then).',
        'players': [player_fixture(class_file)],
        'steps': base_steps(class_file) + learn_steps + steps}
    if kill:
        scenario['creatures'] = icd_gate_kill_victims(class_file)
    elif spec.trigger_actor == STRIKER:
        scenario['creatures'] = [{'id': STRIKER, 'owner': CASTER, 'entry': spec.striker_entry,
                                  'level': class_file['level'], 'health': STRIKER_HEALTH,
                                  'distance': STRIKER_DISTANCE, 'reaction': 0, 'stationary': True}]
    elif spec.target == TARGET:
        scenario['creatures'] = [creature_fixture(class_file)]
        if spec.dummy_distance is not None:
            distance = dummy_placement(records, spec.spell, spec.dummy_distance, None)
            scenario['creatures'] = [creature_fixture(class_file, distance)]
            scenario['contract'] += dummy_placement_text(distance)
    if spec.target == ALLY:
        scenario['players'].append({**player_fixture(class_file), 'id': ALLY})
    if spec.force_crit:
        scenario['players'][0][ICD_GATE_FORCE_CRIT_RATINGS[spec.force_crit]] = FORCED_CRIT_RATING
    model = {'kind': 'internal_cooldown_gate', 'after1_label': labels['after1'], 'after2_label': labels['after2'],
            'after3_label': labels['after3'], 'internal_cooldown_ms': spec.internal_cooldown_ms,
            'short_gap_ms': short_gap_ms, 'reopen_gap_ms': reopen_gap_ms, 'quote': entry.quote}
    if kill:
        model['time_labels'] = [icd_gate_time_label(spec, moment) for moment in ('kill1', 'kill2', 'kill3')]
        model['band'] = ICD_GATE_KILL_BAND
        scenario['contract'] += (f' The first kill must fire exactly once. The game time is read right after each '
                                 f'kill: the refused kill must lie at least {1 - ICD_GATE_KILL_BAND:.0%} and the '
                                 f'answered one at most {1 + ICD_GATE_KILL_BAND:.0%} of the internal cooldown after '
                                 f'the first (G-19), else the bracket is unmeasured; a kill answered below or '
                                 f'refused above that band alerts.')
    if spec.forced_roll is not None:
        from metric_delta_options import forced_roll
        forced_roll.fixtures(class_file, spec, forced_roll.ForcedRoll(spec.forced_roll, None, spec.forced_percent),
                             scenario)
        scenario['contract'] += ' With the roll forced, the first cast must fire exactly once.'
        model['forced_roll'] = {'talent': spec.forced_roll, 'released_label': forced_roll.released_label(spec)}
        if spec.forced_percent is not None:
            model['forced_roll']['forced_percent'] = spec.forced_percent
    if waited_ms(scenario['steps']) + TIMEOUT_MARGIN_MS > RUN_DEFAULT_TIMEOUT_MS:
        timed(scenario, waited_ms(scenario['steps']))
    expectation = Expectation(f'{spec.spell} behaviour_internal_cooldown_gate', BEHAVIOUR_INTERNAL_COOLDOWN_GATE,
                              spec.spell, spec.spell if kill else spec.trigger_spell, None, '1',
                              prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def icd_gate_forced_roll(entry: dict):
    raw = entry.get('forced_roll')
    if raw is None:
        return None
    from metric_delta_options import forced_roll
    roll = forced_roll.parse(raw)
    if roll.release_after_setup is not None:
        raise ValueError(f'{entry["spell"]} internal_cooldown_gate has no setup casts, so its forced_roll takes no '
                         f'release_after_setup')
    return roll


def icd_gate_spec(entry: dict) -> IcdGateSpec:
    kill = entry.get('trigger_actor') == ICD_GATE_KILL
    roll = icd_gate_forced_roll(entry)
    return IcdGateSpec(entry['spell'], entry['name'], entry['quote'], entry.get('trigger_spell', 0) if kill
                      else entry['trigger_spell'],
                      entry['observe_spell'], entry['internal_cooldown_ms'],
                      entry.get('target') if kill else entry.get('target', TARGET),
                      entry.get('caster_health_pct'), entry.get('restore_charges', False),
                      entry.get('force_crit'), entry.get('reopen_margin_ms', ICD_GATE_REOPEN_MARGIN_MS),
                      entry.get('trigger_actor', CASTER), entry.get('striker_entry'),
                      None if roll is None else roll.talent,
                      None if entry.get('dummy_distance') is None else float(entry['dummy_distance']),
                      None if entry.get('closed_gap_ms') is None else int(entry['closed_gap_ms']),
                      None if roll is None else roll.forced_percent)
EXCLUSIVITY_CAST_WAIT_MS = 300


@dataclass(frozen=True)
class ExclusivityChainSpec:
    spell: int
    name: str
    quote: str
    chain: tuple[int, ...]
    wait_ms: int = EXCLUSIVITY_CAST_WAIT_MS


def exclusivity_label(spell: int, phase: str) -> str:
    return f'{spell} aura {phase}'


def exclusivity_chain_scenario(class_file: dict, spec: ExclusivityChainSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    if len(spec.chain) < 2:
        raise ValueError(f'{spec.name} exclusivity chain needs at least 2 spells, got {spec.chain}')
    for member in spec.chain:
        behaviour_entry(records, member, spec.name, 'exclusivity', spec.quote, 1.0)

    def cast_steps(sid: int) -> list[dict]:
        facts = facts_of(records, sid)
        steps = []
        if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
            steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
        steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': sid})
        steps += required_aura_steps(facts)
        steps.append({'action': 'cast', 'actor': CASTER, 'spell': sid, 'target': CASTER})
        steps.append({'action': 'wait', 'ms': spec.wait_ms})
        return steps

    sequence = list(spec.chain) + [spec.chain[0]]
    steps = base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': sid} for sid in spec.chain]
    steps += cast_steps(sequence[0])
    steps.append(measurement(exclusivity_label(sequence[0], 'kept_initial'), CASTER, 'aura', spell=sequence[0]))
    expectations = []
    for previous, following in zip(sequence, sequence[1:]):
        steps += cast_steps(following)
        removed_label = exclusivity_label(previous, f'removed_by_{following}')
        kept_label = exclusivity_label(following, f'kept_after_{previous}')
        steps.append(measurement(removed_label, CASTER, 'aura', spell=previous))
        steps.append(measurement(kept_label, CASTER, 'aura', spell=following))
        model = {'kind': 'exclusivity', 'removed_label': removed_label, 'kept_label': kept_label,
                 'removed_spell': previous, 'kept_spell': following, 'quote': spec.quote}
        expectations.append(Expectation(f'{previous} behaviour_exclusivity', BEHAVIOUR_EXCLUSIVITY, previous,
                                        following, None, '0', prose_rule(spec.quote, previous), model))
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} behaviour exclusivity',
        'contract': f'Casts each spell of the mutual exclusivity chain {spec.chain} in turn, looping back to the '
                    f'first member, and after each cast reads the just-cast member\'s own aura (expected 1, kept) '
                    f'and the previous member\'s aura (expected 0, removed): {spec.quote!r}.',
        'players': [player_fixture(class_file)],
        'steps': steps}
    return scenario, expectations


def exclusivity_chain_spec(entry: dict) -> ExclusivityChainSpec:
    return ExclusivityChainSpec(entry['spell'], entry['name'], entry['quote'], tuple(entry['chain']),
                                entry.get('wait_ms', EXCLUSIVITY_CAST_WAIT_MS))


GROUP_STACK_CAP_LEARN_WAIT_MS = 300
SWING_INTERVAL_METRIC = 'event_interval_median_ms'


@dataclass(frozen=True)
class GroupStackCapSpec:
    spell: int
    name: str
    quote: str
    effect: int
    partner: int
    partner_effect: int
    metric: str
    fields: dict
    personal_effect: int | None = None
    wait_ms: int = GROUP_STACK_CAP_LEARN_WAIT_MS
    mechanism: str = 'spell_group'
    value_spell: int | None = None
    swing_ms: int = 0
    marker_spell: int | None = None
    tolerance: float | None = None
    relation: str | None = None


def strongest_percent(*percents: float) -> float:
    if any(value > 0 for value in percents) and any(value < 0 for value in percents):
        raise ValueError(f'percentages {list(percents)} move the metric in opposite directions; the stack cap of '
                         f'similar effects compares effects of one direction')
    return max(percents, key=abs)


def group_stack_cap_label(spec: GroupStackCapSpec, moment: str) -> str:
    return f'{spec.spell} {spec.partner} {spec.metric} {moment}'


GROUP_STACK_CAP_MECHANISM_PHRASES = {
    'spell_group': 'a different spell carrying the identical SPELL_GROUP_STACK_RULE_EXCLUSIVE_SAME_EFFECT '
                   'spell_group membership (stock Unit::GetHighestExclusiveSameEffectSpellGroupValue)',
    'aura_cap': "a different spell whose own aura is capped by the same aura type's global cap (stock "
                'Unit::GetMaxPositiveAuraModifier), with no spell_group row needed at all',
}


def group_stack_cap_level_text(records: Records, spec: GroupStackCapSpec, level: int) -> str:
    scaled = [f'{spell} effect {effect}' for spell, effect in (
        (spec.value_spell or spec.spell, spec.effect), (spec.partner, spec.partner_effect),
        *(((spec.spell, spec.personal_effect),) if spec.personal_effect is not None else ()))
        if records.per_level(spell, effect)]
    if not scaled:
        return ''
    return (f' The EffectRealPointsPerLevel term of {", ".join(scaled)} is resolved at the reference level {level}, '
            f'counted from the spell\'s BaseLevel.')


def group_stack_cap_scenario(class_file: dict, spec: GroupStackCapSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'group_stack_cap', spec.quote, 1.0)
    if spec.swing_ms and (spec.marker_spell is None or spec.metric != SWING_INTERVAL_METRIC
                          or spec.fields.get('since_spell') != spec.marker_spell):
        raise ValueError(f'{spec.spell} group_stack_cap swings read {SWING_INTERVAL_METRIC} since its marker_spell')
    level = class_file['level']
    own_pct = records.single_value(spec.value_spell or spec.spell, spec.effect, level)
    partner_pct = records.single_value(spec.partner, spec.partner_effect, level)
    personal_pct = records.single_value(spec.spell, spec.personal_effect, level) \
        if spec.personal_effect is not None else 0.0
    baseline_label = group_stack_cap_label(spec, 'baseline')
    own_label = group_stack_cap_label(spec, 'own')
    combined_label = group_stack_cap_label(spec, 'combined')
    def swings() -> list[dict]:
        if not spec.swing_ms:
            return []
        return [{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.marker_spell},
                {'action': 'cast', 'actor': CASTER, 'spell': spec.marker_spell, 'target': CASTER},
                {'action': 'attack', 'actor': CASTER, 'target': TARGET},
                {'action': 'wait', 'label': 'swings', 'ms': spec.swing_ms},
                {'action': 'stop_attack', 'actor': CASTER},
                {'action': 'wait', 'label': 'swings settle', 'ms': SWING_SETTLE_MS}]

    marker = [{'action': 'learn', 'actor': CASTER, 'spell': spec.marker_spell}] if spec.swing_ms else []
    steps = base_steps(class_file) + marker + swings() + [
        measurement(baseline_label, CASTER, spec.metric, **spec.fields)]
    steps.append({'action': 'learn', 'actor': CASTER, 'spell': spec.spell})
    steps.append({'action': 'wait', 'ms': spec.wait_ms})
    steps += swings() + [measurement(own_label, CASTER, spec.metric, **spec.fields)]
    steps.append({'action': 'learn', 'actor': CASTER, 'spell': spec.partner})
    steps.append({'action': 'wait', 'ms': spec.wait_ms})
    steps += swings() + [measurement(combined_label, CASTER, spec.metric, **spec.fields)]
    mechanism_phrase = GROUP_STACK_CAP_MECHANISM_PHRASES[spec.mechanism]
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour group stack cap',
        'contract': f'Reads {spec.metric} with neither passive known, after learning {spec.spell} alone '
                    f'({own_pct:g}%, effect {spec.effect}, plus an uncapped personal '
                    f'{personal_pct:g}% from effect {spec.personal_effect} when one is given), waiting '
                    f'{spec.wait_ms} ms for the area aura\'s own target-map rescan (Aura::UpdateOwner, '
                    f'SpellAuras.cpp) to reach the caster, and again after additionally learning {spec.partner} '
                    f'({partner_pct:g}%, effect {spec.partner_effect}), {mechanism_phrase}: {spec.quote!r}. The '
                    f'combined reading must reflect only the stronger of the two area-aura percentages, never '
                    f'their sum, while any separate personal (non-area) effect of {spec.spell} keeps applying '
                    f'in full.',
        'players': [player_fixture(class_file)],
        'steps': steps}
    scenario['contract'] += group_stack_cap_level_text(records, spec, level)
    if spec.fields.get('target') == TARGET or spec.swing_ms:
        scenario['creatures'] = [creature_fixture(class_file)]
    if spec.swing_ms:
        timed(scenario, waited_ms(steps))
    label = f'{spec.spell} behaviour_group_stack_cap'
    model = {'kind': 'group_stack_cap', 'baseline_label': baseline_label, 'own_label': own_label,
             'combined_label': combined_label, 'own_pct': own_pct, 'partner_pct': partner_pct,
             'mechanism': spec.mechanism, 'metric': spec.metric,
             'personal_pct': personal_pct, 'quote': entry.quote}
    if spec.swing_ms:
        model['relation'] = 'inverse'
    if spec.relation is not None:
        if spec.relation != ADDITIVE_RELATION or spec.swing_ms:
            raise ValueError(f'{spec.spell} group_stack_cap relation {spec.relation!r} is not {ADDITIVE_RELATION!r} '
                             f'on a read without swings')
        model['relation'] = spec.relation
    if spec.tolerance is not None:
        model['tolerance'] = spec.tolerance
    expectation = Expectation(label, BEHAVIOUR_GROUP_STACK_CAP, spec.spell, spec.partner, None,
                              str(strongest_percent(own_pct, partner_pct)), prose_rule(entry.quote, spec.spell),
                              model)
    return scenario, [expectation]


def group_stack_cap_spec(entry: dict) -> GroupStackCapSpec:
    return GroupStackCapSpec(entry['spell'], entry['name'], entry['quote'], entry['effect'], entry['partner'],
                             entry['partner_effect'], entry['metric'], entry.get('fields', {}),
                             entry.get('personal_effect'), entry.get('wait_ms', GROUP_STACK_CAP_LEARN_WAIT_MS),
                             entry.get('mechanism', 'spell_group'), entry.get('value_spell'),
                             entry.get('swing_ms', 0), entry.get('marker_spell'), entry.get('tolerance'),
                             entry.get('relation'))


SINGLE_TARGET_CAST_WAIT_MS = 300
SINGLE_TARGET_SECOND_ALLY = 'ally2'
SINGLE_TARGET_SECOND_DUMMY = 'dummy2'
SINGLE_TARGET_DUMMY_DISTANCE = 5
SINGLE_TARGET_GCD_WAIT_MS = 1600


@dataclass(frozen=True)
class SingleTargetSpec:
    spell: int
    name: str
    quote: str
    wait_ms: int = SINGLE_TARGET_CAST_WAIT_MS
    target_entry: int | None = None
    cast_power: int | None = None


def single_target_label(spec: SingleTargetSpec, moment: str) -> str:
    return f'{spec.spell} {moment}'


def single_target_scenario(class_file: dict, spec: SingleTargetSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'single_target', spec.quote, 1.0)
    class_file = armed_for(class_file, records, spec.spell)
    facts = facts_of(records, spec.spell)
    second_ally = SINGLE_TARGET_SECOND_ALLY
    hostile = spec.target_entry is not None
    first_target = TARGET if hostile else ALLY
    second_target = SINGLE_TARGET_SECOND_DUMMY if hostile else second_ally

    def cast_steps(target: str) -> list[dict]:
        steps = []
        if spec.cast_power is not None:
            steps.append({'action': 'set_power', 'actor': CASTER, 'power': facts.power_type,
                          'value': spec.cast_power})
        elif facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
            steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
        steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.spell})
        steps += required_aura_steps(facts)
        steps += required_target_health_steps(facts, target)
        steps.append({'action': 'cast', 'actor': CASTER, 'spell': spec.spell, 'target': target})
        steps.append({'action': 'wait', 'ms': spec.wait_ms})
        return steps

    first_label = single_target_label(spec, 'first_after_first_cast')
    removed_label = single_target_label(spec, 'first_after_second_cast')
    second_label = single_target_label(spec, 'second_after_second_cast')
    steps = base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}]
    if not hostile:
        steps += [{'action': 'group', 'actor': CASTER, 'target': ALLY},
                  {'action': 'group', 'actor': CASTER, 'target': second_ally}]
    steps += cast_steps(first_target)
    steps.append(measurement(first_label, first_target, 'aura', spell=spec.spell))
    steps.append({'action': 'wait', 'label': 'Global cooldown', 'ms': SINGLE_TARGET_GCD_WAIT_MS})
    steps += cast_steps(second_target)
    steps.append(measurement(removed_label, first_target, 'aura', spell=spec.spell))
    steps.append(measurement(second_label, second_target, 'aura', spell=spec.spell))
    if hostile:
        dummy = {'owner': CASTER, 'entry': spec.target_entry, 'level': class_file['level'],
                 'health': DUMMY_HEALTH, 'distance': SINGLE_TARGET_DUMMY_DISTANCE, 'stationary': True}
        scenario = {
            'schema': 1,
            'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour single target',
            'contract': f'Casts {spec.spell} on a first hostile creature (entry {spec.target_entry}), reads its own '
                        f'aura ({first_label!r}, expected present), then casts it again on a second hostile creature '
                        f'(entry {spec.target_entry}) and reads the first creature\'s aura again ({removed_label!r}, '
                        f'expected removed) alongside the second creature\'s aura ({second_label!r}, expected '
                        f'present): {spec.quote!r}.',
            'players': [player_fixture(class_file)],
            'creatures': [{**dummy, 'id': TARGET}, {**dummy, 'id': SINGLE_TARGET_SECOND_DUMMY}],
            'steps': steps}
    else:
        scenario = {
            'schema': 1,
            'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour single target',
            'contract': f'Casts {spec.spell} on a first grouped ally, reads its own aura ({first_label!r}, expected '
                        f'present), then casts it again on a second grouped ally and reads the first ally\'s aura '
                        f'again ({removed_label!r}, expected removed) alongside the second ally\'s aura '
                        f'({second_label!r}, expected present): {spec.quote!r}.',
            'players': [player_fixture(class_file), {**player_fixture(class_file), 'id': ALLY},
                        {**player_fixture(class_file), 'id': second_ally}],
            'steps': steps}
    label = f'{spec.spell} behaviour_single_target'
    model = {'kind': 'single_target', 'first_label': first_label, 'removed_label': removed_label,
             'second_label': second_label, 'quote': entry.quote}
    expectation = Expectation(label, BEHAVIOUR_SINGLE_TARGET, spec.spell, spec.spell, None, '0',
                              prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def single_target_spec(entry: dict) -> SingleTargetSpec:
    return SingleTargetSpec(entry['spell'], entry['name'], entry['quote'],
                            entry.get('wait_ms', SINGLE_TARGET_CAST_WAIT_MS),
                            entry.get('target_entry'), entry.get('cast_power'))


GROUP_TARGET_FILLERS = ('ally2', 'ally3', 'ally4')
GROUP_TARGET_RAIDER = 'ally5'
SPELL_FAILED_BAD_TARGETS = 12


@dataclass(frozen=True)
class GroupTargetSpec:
    spell: int
    name: str
    quote: str
    outsider_result: int = SPELL_FAILED_BAD_TARGETS
    raid: bool = True


def group_target_label(spell: int, arm: str, metric: str) -> str:
    return f'{spell} group_target {arm} {metric}'


def group_target_arms(spec: GroupTargetSpec) -> list[tuple[str, str, int, int]]:
    arms = [('outsider', ALLY, spec.outsider_result, 0), ('party', ALLY, NO_CAST_FAILURE, STATE_PRESENT)]
    if spec.raid:
        arms.append(('raid', GROUP_TARGET_RAIDER, NO_CAST_FAILURE, STATE_PRESENT))
    return arms


def group_target_scenario(class_file: dict, spec: GroupTargetSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'group_target', spec.quote, NO_CAST_FAILURE)
    facts = facts_of(records, spec.spell)
    joins = {'party': [ALLY], 'raid': [*GROUP_TARGET_FILLERS, GROUP_TARGET_RAIDER]}
    steps = base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}]
    expectations = []
    rule = prose_rule(entry.quote, spec.spell)
    model = {'kind': 'group_target', 'quote': entry.quote}
    for arm, target, result, presence in group_target_arms(spec):
        steps += [{'action': 'group', 'actor': CASTER, 'target': member} for member in joins.get(arm, ())]
        cast_label = group_target_label(spec.spell, arm, 'cast')
        aura_label = group_target_label(spec.spell, arm, 'aura')
        steps += ([{'action': 'wait', 'label': f'{arm} global cooldown', 'ms': SINGLE_TARGET_GCD_WAIT_MS},
                   {'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.spell}]
                  + cast_gate_power_step(facts)
                  + [{'action': 'cast', 'actor': CASTER, 'spell': spec.spell, 'target': target},
                     {'action': 'wait', 'ms': CAST_GATE_WAIT_MS},
                     measurement(cast_label, CASTER, 'cast_failure', spell=spec.spell),
                     measurement(aura_label, target, 'aura', spell=spec.spell)])
        expectations += [Expectation(cast_label, BEHAVIOUR_CAST_CONDITION, spec.spell, spec.spell, None,
                                     str(result), rule, dict(model)),
                         Expectation(aura_label, BEHAVIOUR_CAST_CONDITION, spec.spell, spec.spell, None,
                                     str(presence), rule, dict(model))]
    members = [ALLY, *(GROUP_TARGET_FILLERS + (GROUP_TARGET_RAIDER,) if spec.raid else ())]
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour group target',
        'contract': f'{spec.spell} is cast at an ungrouped player (refused with {spec.outsider_result}, no aura), '
                    f'then at the same player once grouped (cast goes through, aura present)'
                    + (f', then the group is filled to a raid and {spec.spell} is cast at the member that '
                       f'converted it (cast goes through, aura present)' if spec.raid else '')
                    + f', proving the "{spec.quote}" clause.',
        'players': [player_fixture(class_file)] + [{**player_fixture(class_file), 'id': member} for member in members],
        'steps': steps}
    return scenario, expectations


def group_target_spec(entry: dict) -> GroupTargetSpec:
    return GroupTargetSpec(entry['spell'], entry['name'], entry['quote'],
                           entry.get('outsider_result', SPELL_FAILED_BAD_TARGETS), entry.get('raid', True))


SPELL_FAILED_NOT_READY = 67
SPELL_FAILED_NO_POWER = 85
COST_GATE_RESOURCES = {'power': SPELL_FAILED_NO_POWER, 'cooldown': SPELL_FAILED_NOT_READY}
COST_GATE_MARGIN_MS = 500
COST_GATE_DURATION_MARGIN_MS = 300


@dataclass(frozen=True)
class CostGateSpec:
    spell: int
    name: str
    quote: str
    gated_spell: int
    resource: str
    reduction: float
    target: str = TARGET
    talent_aura: int | None = None
    setup_casts: tuple[tuple[int, str], ...] = ()
    margin_ms: int = COST_GATE_MARGIN_MS
    label_suffix: str = ''
    next_arm: bool = False
    aura_duration_ms: int | None = None
    duration_margin_ms: int = COST_GATE_DURATION_MARGIN_MS
    after_casts: tuple[tuple[int, str], ...] = ()
    after_wait_ms: int = 0
    resets: bool = False
    talent_aura_each_arm: bool = False
    restore_charges: bool = False
    target_health_pct: int | None = None
    unset_arm: bool = False
    charges: int | None = None
    arm_wait_ms: int = 0
    cast_power: int | None = None
    removal_wait_ms: int | None = None
    after_cast_gap_ms: int = 0
    forced_roll: int | None = None
    cast_auras: tuple[dict, ...] = ()
    talent_cast: bool = False
    dummy_distance: float | None = None
    target_entry: int | None = None
    learn: tuple[int, ...] = ()
    shield_after_learn: dict | None = None
    strike: 'MetricDeltaStrike | None' = None
    strike_victim_auras: tuple[tuple[int, int], ...] = ()
    caster_health_pct: int | None = None
    refused_with: bool = False
    extra_reads: tuple[tuple[str, int | None, str | None, int | None], ...] = ()
    only_arm: str | None = None
    priming_reads: tuple[tuple[int, int], ...] = ()
    area_dummies: tuple[float, ...] = ()
    priming_arm_states: tuple[tuple[int, str, int], ...] = ()
    relocate_before_attempt: float | None = None
    rooted_dummy: bool = False
    force_crit: str | None = None
    target_auras: tuple[tuple[int, int], ...] = ()
    location: dict | None = None
    cooldown_from_cast_end: bool = False
    clear_excluding_aura: bool = False


COST_GATE_DUMMY_ROOT = 42716
RANGED_SLOT_CAST_MS = 0


@dataclass(frozen=True)
class CostGateArm:
    name: str
    with_talent: bool
    level: float
    result: int
    setup: bool = True
    held_ms: int = 0
    skip_setup: bool = False


COST_GATE_ONLY_ARMS = ('without', 'with', 'beyond', 'unfulfilled')
COST_GATE_EXTRA_READ_METRICS = frozenset({'cooldown_ms', 'global_cooldown_ms', 'knows_spell', 'aura', 'power'})
EXTRA_READ_ARMS = ('without', 'with')


EXTRA_READ_MOMENTS = ('before_cast', 'after_cast')


def extra_read_label(label: str, metric: str, spell: int | None, moment: str | None = None,
                     cast: int | None = None) -> str:
    return (f'{label} extra {metric}' + ('' if spell is None else f' {spell}')
            + ('' if moment is None else f' {moment} {cast}'))


def extra_read_steps(spec: CostGateSpec, arm: CostGateArm, label: str, facts, moment: str | None = None,
                     cast: int | None = None) -> list[dict]:
    if arm.name not in EXTRA_READ_ARMS:
        return []
    return [measurement(extra_read_label(label, metric, spell, at, of), CASTER, metric,
                        **({'power': facts.power_type} if metric == 'power' else {'spell': spell}))
            for metric, spell, at, of in spec.extra_reads if (at, of) == (moment, cast)]


def cost_gate_label(spec: CostGateSpec, arm: str) -> str:
    suffix = f' {spec.label_suffix}' if spec.label_suffix else ''
    return f'{spec.spell} cost_gate {spec.gated_spell}{suffix} {arm}'


def cost_gate_aura_steps(spec: CostGateSpec, spell: int) -> list[dict]:
    return [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': item.get('stacks', 1)}
            for item in spec.cast_auras if item['spell'] == spell for aura in item['auras']]


def cost_gate_target_aura_steps(spec: CostGateSpec) -> list[dict]:
    return [{'action': 'set_aura', 'actor': CASTER, 'target': TARGET, 'spell': aura, 'stacks': stacks}
            for aura, stacks in spec.target_auras]


def cost_gate_base(spec: CostGateSpec, facts) -> float:
    if spec.resource == 'power':
        if facts.mana_cost <= 0 or facts.mana_cost_percentage or facts.mana_cost_per_level:
            raise NotModelled(f'{spec.gated_spell} has no plain power cost to gate')
        return float(facts.mana_cost)
    if facts.recast_ms <= 0:
        raise NotModelled(f'{spec.gated_spell} has no cooldown to gate')
    return float(facts.recast_ms)


def cost_gate_levels(spec: CostGateSpec, base: float) -> tuple[float, float | None]:
    if spec.resets:
        opened = spec.after_wait_ms + spec.margin_ms
        if spec.resource != 'cooldown' or not spec.after_casts or not GCD_WAIT_MS <= opened < base:
            raise ValueError(f'{spec.spell} resets a running cooldown through after_casts, with the attempt '
                             f'{opened} ms after the priming cast below the {base:g} ms cooldown')
        return opened, opened
    reduced = base - spec.reduction
    if removes_cooldown(spec, base):
        allowed = spec.removal_wait_ms if spec.removal_wait_ms is not None else GCD_WAIT_MS + spec.margin_ms
        if not allowed < base:
            raise NotModelled(f'{spec.gated_spell} cooldown {base:g} ms leaves no wait above the global cooldown '
                              f'that only its removal separates')
        return allowed, None
    if spec.resource == 'power':
        allowed = math.ceil(reduced)
        if allowed == reduced == 0 < base:
            return 0, None
        if lengthens(spec):
            if reduced != allowed or not base < allowed - 1:
                raise NotModelled(f'{spec.gated_spell} cost {base:g} plus {-spec.reduction:g} leaves no whole power '
                                  f'level that only the increase separates')
            return allowed, allowed - 1
        beyond = allowed - 1 if allowed == reduced else allowed - 2
        if not 0 <= beyond < allowed < base:
            raise NotModelled(f'{spec.gated_spell} cost {base:g} less {spec.reduction:g} leaves no power level that '
                              f'only the reduction separates')
        return allowed, beyond
    allowed, beyond = reduced + spec.margin_ms, reduced - spec.margin_ms
    if lengthens(spec):
        if not base + spec.margin_ms < beyond:
            raise NotModelled(f'{spec.gated_spell} cooldown {base:g} ms plus {-spec.reduction:g} ms leaves no wait '
                              f'that only the increase separates at {spec.margin_ms} ms')
        return allowed, beyond
    if not GCD_WAIT_MS <= beyond < allowed < base:
        raise NotModelled(f'{spec.gated_spell} cooldown {base:g} ms less {spec.reduction:g} ms leaves no wait that '
                          f'only the reduction separates at {spec.margin_ms} ms')
    return allowed, beyond


def next_power_arm_on_cooldown(spec: CostGateSpec, arm: CostGateArm, facts) -> bool:
    return arm.name == 'next' and spec.resource == 'power' and facts.recast_ms > 0


def lengthens(spec: CostGateSpec) -> bool:
    return spec.reduction < 0


def removes_cooldown(spec: CostGateSpec, base: float) -> bool:
    return spec.resource == 'cooldown' and spec.reduction == base and not spec.resets


def cost_gate_selected_arms(spec: CostGateSpec, base: float) -> list[CostGateArm]:
    arms = cost_gate_arms(spec, base)
    if spec.only_arm is None:
        return arms
    if (spec.only_arm not in COST_GATE_ONLY_ARMS or spec.resource != 'cooldown' or spec.resets or lengthens(spec)
            or spec.next_arm or spec.unset_arm or spec.aura_duration_ms is not None or spec.talent_aura
            or spec.charges is not None or spec.removal_wait_ms is not None):
        raise ValueError(f'{spec.spell} cost_gate only_arm is one of {list(COST_GATE_ONLY_ARMS)} on a plain cooldown '
                         f'gate (no resets, longer cooldown, next, unset or duration arm, talent aura, charges or '
                         f'removal wait)')
    if spec.only_arm == 'unfulfilled':
        with_arm = next(arm for arm in arms if arm.name == 'with')
        return [CostGateArm('unfulfilled', True, with_arm.level, COST_GATE_RESOURCES[spec.resource])]
    return [arm for arm in arms if arm.name == spec.only_arm]


def cost_gate_arms(spec: CostGateSpec, base: float) -> list[CostGateArm]:
    refused = COST_GATE_RESOURCES[spec.resource]
    allowed, beyond = cost_gate_levels(spec, base)
    if spec.refused_with and not spec.resets:
        raise ValueError(f'{spec.spell} refused_with states a reset that must not happen, so it needs resets')
    if spec.resets:
        return [CostGateArm('without', False, allowed, refused),
                CostGateArm('with', True, allowed, refused if spec.refused_with else NO_CAST_FAILURE)]
    if lengthens(spec):
        if spec.next_arm or spec.aura_duration_ms is not None or spec.after_casts:
            raise ValueError(f'{spec.spell} lengthens a cooldown, which takes no next, duration or after-cast arms')
        opened = base + spec.margin_ms if spec.resource == 'cooldown' else base
        return [CostGateArm('without', False, opened, NO_CAST_FAILURE), CostGateArm('base', True, opened, refused),
                CostGateArm('with', True, allowed, NO_CAST_FAILURE), CostGateArm('beyond', True, beyond, refused)]
    arms = [CostGateArm('without', False, allowed, refused), CostGateArm('with', True, allowed, NO_CAST_FAILURE)]
    if spec.next_arm:
        arms.append(CostGateArm('next', True, allowed, refused, setup=False))
    if spec.unset_arm:
        if not spec.setup_casts:
            raise ValueError(f'{spec.spell} cost_gate unset_arm withholds setup_casts it does not have')
        arms.append(CostGateArm('unset', True, allowed, refused, skip_setup=True))
    if beyond is not None:
        arms.append(CostGateArm('beyond', True, beyond, refused))
    if spec.aura_duration_ms is not None:
        if spec.resource != 'power' or not spec.setup_casts:
            raise ValueError(f'{spec.spell} aura_duration_ms needs a power gate opened by setup_casts')
        lead = spec.aura_duration_ms - SINGLE_TARGET_GCD_WAIT_MS
        if lead - spec.duration_margin_ms <= 0:
            raise NotModelled(f'{spec.spell} aura of {spec.aura_duration_ms} ms ends within the setup wait')
        arms += [CostGateArm('held', True, allowed, NO_CAST_FAILURE, held_ms=lead - spec.duration_margin_ms),
                 CostGateArm('expired', True, allowed, refused, held_ms=lead + spec.duration_margin_ms)]
    return arms


def cost_gate_cast_end_lead_ms(records: Records, spec: CostGateSpec, facts) -> int:
    if not spec.cooldown_from_cast_end:
        return 0
    if (spec.resource != 'cooldown' or spec.resets or spec.after_casts or spec.strike is not None
            or spec.charges is not None or cost_gate_aura_removal(records, spec, facts)):
        raise ValueError(f'{spec.spell} cost_gate cooldown_from_cast_end times a plain cooldown gate from the end of '
                         f'the priming cast, with no resets, after_casts, strike, charges or aura-removal start')
    if not facts.cast_time_ms:
        raise ValueError(f'{spec.spell} cost_gate cooldown_from_cast_end needs a gated spell with a cast time; '
                         f'{spec.gated_spell} is instant, so its cooldown already starts at the cast')
    ranged = records.field('Spell', spec.gated_spell, 'Attributes') & USES_RANGED_SLOT_ATTRIBUTE
    return facts.cast_time_ms + (RANGED_SLOT_CAST_MS if ranged else 0)


def cost_gate_excluding_aura(records: Records, spec: CostGateSpec, facts) -> int | None:
    if not spec.clear_excluding_aura:
        return None
    aura = int(records.field('Spell', spec.gated_spell, 'ExcludeCasterAuraSpell'))
    if spec.resource != 'cooldown' or not aura or cost_gate_aura_removal(records, spec, facts):
        raise ValueError(f'{spec.spell} cost_gate clear_excluding_aura clears the ExcludeCasterAuraSpell of a cooldown '
                         f'gate\'s spell before each of its casts; {spec.gated_spell} names none, or its cooldown '
                         f'starts on aura removal')
    return aura


def cost_gate_excluding_aura_steps(aura: int | None) -> list[dict]:
    return [] if aura is None else [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': 0}]


def cost_gate_aura_removal(records: Records, spec: CostGateSpec, facts) -> list[dict]:
    if spec.resource != 'cooldown' or not cooldown_starts_on_aura_removal(records, spec.gated_spell, facts):
        return []
    return [{'action': 'cancel_aura', 'actor': CASTER, 'spell': spec.gated_spell}]


def cost_gate_scenario(class_file: dict, spec: CostGateSpec) -> tuple[dict, list[Expectation]]:
    if spec.resource not in COST_GATE_RESOURCES:
        raise ValueError(f'{spec.spell} cost_gate resource {spec.resource!r} is not one of '
                         f'{sorted(COST_GATE_RESOURCES)}')
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    require_striker_crit(records, spec.strike, spec.spell)
    class_file = armed_for(class_file, records, spec.gated_spell)
    entry = behaviour_entry(records, spec.spell, spec.name, 'cost_gate', spec.quote, spec.reduction)
    facts = facts_of(records, spec.gated_spell)
    distance = dummy_placement(records, spec.spell, spec.dummy_distance,
                               spec.gated_spell if spec.target == TARGET else None)
    base = cost_gate_base(spec, facts)
    cast_end_lead = cost_gate_cast_end_lead_ms(records, spec, facts)
    excluding_aura = cost_gate_excluding_aura(records, spec, facts)
    if spec.after_casts and not spec.resets and (spec.resource != 'cooldown'
                                                 or not 0 <= spec.after_wait_ms < cost_gate_levels(spec, base)[1]):
        raise ValueError(f'{spec.spell} after_casts needs a cooldown gate and an after_wait_ms below the beyond wait')
    if spec.strike is not None and (spec.resource != 'cooldown' or spec.resets or spec.strike.in_before
                                    or spec.strike.owned_entry is not None or spec.strike.after_trigger_ms is not None
                                    or spec.strike.attack_after
                                    or not 0 < spec.after_wait_ms + spec.strike.wait_ms * spec.strike.count
                                    < cost_gate_levels(spec, base)[1]):
        raise ValueError(f'{spec.spell} cost_gate strike is a cooldown gate\'s strike of the caster after '
                         f'after_wait_ms, before the beyond wait, with no in_before, owned_entry, after_trigger_ms '
                         f'or attack_after')
    if spec.strike_victim_auras and spec.strike is None:
        raise ValueError(f'{spec.spell} cost_gate strike_victim_auras need a strike')
    if spec.cast_power is not None and spec.resource != 'cooldown':
        raise ValueError(f'{spec.spell} cost_gate cast_power sets the power of a cooldown gate only')
    full_power = (cast_gate_power_step(facts) if spec.cast_power is None
                  else [{'action': 'set_power', 'actor': CASTER, 'power': facts.power_type, 'value': spec.cast_power}])
    approach = ([{'action': 'relocate', 'actor': CASTER, 'dx': CHARGE_OFFSET_YD}]
                if spec.target == ALLY and closes_distance(facts) else [])

    def setup() -> list[dict]:
        steps = []
        for spell, target in spec.setup_casts:
            setup_facts = facts_of(records, spell)
            steps += ([{'action': 'relocate', 'actor': CASTER, 'dx': CHARGE_OFFSET_YD}]
                      if target == ALLY and closes_distance(setup_facts) else [])
            steps += ([{'action': 'restore_charges', 'actor': CASTER, 'spell': spell}] if spec.restore_charges else [])
            steps += ([{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spell}]
                      + cast_gate_power_step(setup_facts) + required_aura_steps(setup_facts)
                      + cost_gate_aura_steps(spec, spell)
                      + [{'action': 'cast', 'actor': CASTER, 'spell': spell, 'target': target},
                         {'action': 'wait', 'ms': SINGLE_TARGET_GCD_WAIT_MS}])
        return steps

    if spec.charges is not None and (spec.charges < 1 or not spec.talent_aura
                                     or spec.resets or lengthens(spec) or spec.setup_casts or spec.after_casts):
        raise ValueError(f'{spec.spell} cost_gate charges chain a gate of a talent aura with no setup or after casts')
    if spec.charges is not None and spec.resource == 'power' and (
            not spec.talent_aura_each_arm or spec.next_arm or spec.unset_arm or spec.aura_duration_ms is not None):
        raise ValueError(f'{spec.spell} cost_gate power charges need talent_aura_each_arm and no next, unset or '
                         f'duration arm, so the chain alone spends the aura')
    if spec.target_health_pct is not None and (spec.target != TARGET or not 0 < spec.target_health_pct < 100):
        raise ValueError(f'{spec.spell} cost_gate holds a target health of {spec.target_health_pct}, which needs the '
                         f'dummy as its target and a percent between 0 and 100')
    if spec.caster_health_pct is not None and (not spec.after_casts or spec.strike is not None
                                               or not 0 < spec.caster_health_pct < 100):
        raise ValueError(f'{spec.spell} cost_gate sets the caster to {spec.caster_health_pct}% health before its '
                         f'after casts, which needs after_casts, no strike and a percent between 0 and 100')
    if spec.target_entry is not None and (spec.target != TARGET or type(spec.target_entry) is not int
                                          or spec.target_entry < 1):
        raise ValueError(f'{spec.spell} cost_gate target_entry {spec.target_entry!r} replaces the dummy\'s creature '
                         f'entry, so it needs the dummy as its target and a positive entry')

    def attempt(label: str, power: list[dict]) -> list[dict]:
        return (approach + power + required_aura_steps(facts) + cost_gate_aura_steps(spec, spec.gated_spell)
                + cost_gate_target_aura_steps(spec)
                + ([] if spec.relocate_before_attempt is None
                   else [{'action': 'relocate', 'actor': CASTER, 'dx': spec.relocate_before_attempt}])
                + cost_gate_excluding_aura_steps(excluding_aura)
                + [{'action': 'cast', 'actor': CASTER, 'spell': spec.gated_spell, 'target': spec.target},
                   {'action': 'wait', 'ms': CAST_GATE_WAIT_MS},
                   measurement(label, CASTER, 'cast_failure', spell=spec.gated_spell)])

    def after_casts(arm: CostGateArm) -> tuple[tuple[int, str], ...]:
        return spec.after_casts if arm.with_talent else tuple(
            (spell, target) for spell, target in spec.after_casts if spell != spec.spell)

    def strike_phase() -> list[dict]:
        if spec.strike is None:
            return []
        return ([{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': stacks}
                 for aura, stacks in spec.strike_victim_auras] + strike_cast_steps(spec.strike))

    def after(arm: CostGateArm) -> list[dict]:
        if spec.strike is not None:
            return ([{'action': 'wait', 'label': f'{arm.name} wait before the strike', 'ms': spec.after_wait_ms}]
                    + strike_phase())
        if not after_casts(arm):
            return []
        steps = [{'action': 'wait', 'label': f'{arm.name} wait before the after casts', 'ms': spec.after_wait_ms}]
        if spec.caster_health_pct is not None:
            steps.append(fixture_health_step(CASTER, spec.caster_health_pct))
        for spell, target in after_casts(arm):
            after_facts = facts_of(records, spell)
            steps += ([{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spell}]
                      + cast_gate_power_step(after_facts) + required_aura_steps(after_facts)
                      + cost_gate_aura_steps(spec, spell)
                      + extra_read_steps(spec, arm, cost_gate_label(spec, arm.name), facts, 'before_cast', spell)
                      + [{'action': 'cast', 'actor': CASTER, 'spell': spell, 'target': target}])
            if spec.after_cast_gap_ms:
                steps.append({'action': 'wait', 'label': f'{arm.name} gap after an after cast',
                              'ms': spec.after_cast_gap_ms})
            steps += extra_read_steps(spec, arm, cost_gate_label(spec, arm.name), facts, 'after_cast', spell)
        return steps

    def cooldown_wait(arm: CostGateArm) -> int:
        if spec.strike is not None:
            return int(arm.level) - spec.after_wait_ms - spec.strike.wait_ms * spec.strike.count
        return int(arm.level) + cast_end_lead - (spec.after_wait_ms + spec.after_cast_gap_ms * len(after_casts(arm))
                                                 if after_casts(arm) else 0)

    steps = base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.gated_spell}]
    if spec.rooted_dummy:
        steps.append({'action': 'set_aura', 'actor': CASTER, 'target': TARGET, 'caster': TARGET,
                      'spell': COST_GATE_DUMMY_ROOT, 'stacks': 1})
    steps += [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in dict.fromkeys(
        spell for spell, _ in spec.setup_casts + spec.after_casts if spell != spec.spell)]
    steps += [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in spec.learn]
    if spec.shield_after_learn is not None:
        steps += [step for step in shield_after_learn.phase_steps(spec, spec.shield_after_learn, False)
                  if step['action'] != 'assert']
    if spec.forced_roll is not None:
        steps.append({'action': 'spell_mod_mutant', 'actor': CASTER, 'spell': spec.forced_roll,
                      'op': FORCED_CHANCE_OP, 'percent': FORCED_CHANCE_PERCENT})
    if spec.target_health_pct is not None:
        steps += [{'action': 'set_health_pct', 'actor': CASTER, 'target': TARGET, 'pct': spec.target_health_pct},
                  {'action': 'wait', 'ms': HIT_RATIO_HEALTH_SETTLE_MS}]
    expectations = []
    rule = prose_rule(entry.quote, spec.spell)
    model = {'kind': 'cost_gate', 'resource': spec.resource, 'base': base, 'reduction': spec.reduction,
             'quote': entry.quote}
    if removes_cooldown(spec, base):
        global_cooldown = int(records.field('Spell', spec.gated_spell, 'StartRecoveryTime'))
        if spec.removal_wait_ms is not None and not global_cooldown < spec.removal_wait_ms < base:
            raise ValueError(f'{spec.spell} removal_wait_ms {spec.removal_wait_ms} must lie between the '
                             f'{global_cooldown} ms global cooldown and the {base:g} ms cooldown')
        model['removal'] = {'global_cooldown_ms': global_cooldown, 'gcd_wait_ms': GCD_WAIT_MS}
    talent_steps = ([{'action': 'set_aura', 'actor': CASTER, 'spell': spec.talent_aura, 'stacks': 1}]
                    if spec.talent_aura else [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}])
    if spec.talent_cast:
        if not spec.talent_aura or spec.talent_aura_each_arm:
            raise ValueError(f'{spec.spell} cost_gate talent_cast casts its talent_aura once, which needs a '
                             f'talent_aura and no talent_aura_each_arm')
        talent_steps = ([{'action': 'learn', 'actor': CASTER, 'spell': spec.talent_aura}]
                        + gate_cast_steps(records, spec.talent_aura)
                        + [{'action': 'wait', 'label': 'talent cast settle', 'ms': SINGLE_TARGET_GCD_WAIT_MS}])
    if spec.talent_aura and spec.talent_aura_each_arm:
        talent_steps = [{'action': 'set_aura', 'actor': CASTER, 'spell': spec.talent_aura, 'stacks': 0}] + talent_steps
    learned = False
    for arm in cost_gate_selected_arms(spec, base):
        arm_start = len(expectations)
        if arm.with_talent and (not learned or (spec.talent_aura_each_arm and arm.setup)):
            steps += talent_steps
            learned = True
        label = cost_gate_label(spec, arm.name)
        steps.append({'action': 'wait', 'label': f'{arm.name} global cooldown',
                      'ms': SINGLE_TARGET_GCD_WAIT_MS + spec.arm_wait_ms + cast_end_lead})
        if arm.setup or next_power_arm_on_cooldown(spec, arm, facts):
            steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.gated_spell})
        opening = setup() if arm.setup and not arm.skip_setup else []
        if arm.held_ms:
            opening.append({'action': 'wait', 'label': f'{arm.name} aura wait', 'ms': arm.held_ms})
        if spec.talent_aura and arm.with_talent:
            aura_label = f'{label} aura'
            opening.append(measurement(aura_label, CASTER, 'aura', spell=spec.talent_aura))
            state = STATE_ABSENT if arm.name == 'next' else STATE_PRESENT
            expectations.append(Expectation(aura_label, BEHAVIOUR_CAST_CONDITION, spec.spell, spec.talent_aura, None,
                                            str(state), rule, {**model, 'arm': arm.name, 'reading': 'aura'}))
        if spec.resource == 'power':
            steps += opening + attempt(label, [{'action': 'set_power', 'actor': CASTER, 'power': facts.power_type,
                                                'value': int(arm.level)}])
        else:
            steps += (opening + full_power + required_aura_steps(facts) + cost_gate_aura_steps(spec, spec.gated_spell)
                      + cost_gate_target_aura_steps(spec)
                      + [measurement(f'{label} priming {aura}', CASTER, 'aura', spell=aura)
                         for aura, _ in spec.priming_reads]
                      + cost_gate_excluding_aura_steps(excluding_aura)
                      + [{'action': 'cast', 'actor': CASTER, 'spell': spec.gated_spell, 'target': spec.target}]
                      + cost_gate_aura_removal(records, spec, facts)
                      + ([measurement(f'{label} cooldown', CASTER, 'cooldown_ms', spell=spec.gated_spell)]
                         if spec.removal_wait_ms is not None else [])
                      + after(arm)
                      + [{'action': 'wait', 'label': f'{arm.name} cooldown wait', 'ms': cooldown_wait(arm)}]
                      + ([measurement(f'{label} after_cast', CASTER, 'cast_failure', spell=spec.spell)]
                         if spec.refused_with and arm.with_talent else [])
                      + attempt(label, full_power) + extra_read_steps(spec, arm, label, facts))
            if spec.refused_with and arm.with_talent:
                expectations.append(Expectation(f'{label} after_cast', BEHAVIOUR_CAST_CONDITION, spec.spell,
                                                spec.spell, None, str(NO_CAST_FAILURE), rule,
                                                {**model, 'arm': arm.name, 'reading': 'after_cast'}))
        expectations += [Expectation(f'{label} priming {aura}', BEHAVIOUR_CAST_CONDITION, spec.spell, aura, None,
                                     str(priming_state(spec, aura, state, arm.name)), rule,
                                     {**model, 'arm': arm.name, 'reading': 'aura'})
                         for aura, state in spec.priming_reads]
        expectations.append(Expectation(label, BEHAVIOUR_CAST_CONDITION, spec.spell, spec.gated_spell, None,
                                        str(arm.result), rule,
                                        {**model, 'arm': arm.name, 'level': arm.level, 'held_ms': arm.held_ms}))
        if spec.charges and arm.name == 'with' and spec.resource == 'power':
            power_level = [{'action': 'set_power', 'actor': CASTER, 'power': facts.power_type,
                            'value': int(arm.level)}]
            for cast in range(2, spec.charges + 2):
                chained = cost_gate_label(spec, f'cast_{cast}')
                if cast == spec.charges + 1:
                    spent = cost_gate_label(spec, f'cast_{spec.charges} aura')
                    steps.append(measurement(spent, CASTER, 'aura', spell=spec.talent_aura))
                    expectations.append(Expectation(spent, BEHAVIOUR_CAST_CONDITION, spec.spell, spec.talent_aura,
                                                    None, str(STATE_ABSENT), rule,
                                                    {**model, 'arm': f'cast_{spec.charges}', 'reading': 'aura'}))
                steps += ([{'action': 'wait', 'label': f'{chained} global cooldown',
                            'ms': SINGLE_TARGET_GCD_WAIT_MS + spec.arm_wait_ms}]
                          + ([{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.gated_spell}]
                             if facts.recast_ms > 0 else [])
                          + attempt(chained, power_level))
                result = NO_CAST_FAILURE if cast <= spec.charges else COST_GATE_RESOURCES[spec.resource]
                expectations.append(Expectation(chained, BEHAVIOUR_CAST_CONDITION, spec.spell, spec.gated_spell,
                                                None, str(result), rule,
                                                {**model, 'arm': f'cast_{cast}', 'level': arm.level, 'held_ms': 0}))
        elif spec.charges and arm.name == 'with':
            for cast in range(3, spec.charges + 3):
                chained = cost_gate_label(spec, f'cast_{cast}')
                steps += ([{'action': 'wait', 'label': f'{chained} cooldown wait', 'ms': cooldown_wait(arm)}]
                          + attempt(chained, full_power))
                result = NO_CAST_FAILURE if cast <= spec.charges + 1 else COST_GATE_RESOURCES[spec.resource]
                expectations.append(Expectation(chained, BEHAVIOUR_CAST_CONDITION, spec.spell, spec.gated_spell,
                                                None, str(result), rule,
                                                {**model, 'arm': f'cast_{cast}', 'level': arm.level, 'held_ms': 0}))
        if spec.removal_wait_ms is not None and arm.with_talent:
            expectations.append(Expectation(f'{label} cooldown', BEHAVIOUR_CAST_CONDITION, spec.spell,
                                            spec.gated_spell, None, '0', rule,
                                            {'kind': 'cost_gate', 'arm': arm.name, 'reading': 'cooldown_ms'}))
        expectations[arm_start:] = priming_voided(spec, label, arm.name, expectations[arm_start:])
    if spec.forced_roll is not None:
        released = cost_gate_label(spec, 'released')
        steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': FORCED_CHANCE_OWNER_AURA, 'stacks': 0},
                  measurement(released, CASTER, 'spell_mod_mutants')]
        expectations.append(Expectation(released, BEHAVIOUR_CAST_CONDITION, spec.spell, spec.forced_roll, None, '0',
                                        rule, {**model, 'arm': 'released', 'reading': 'spell_mod_mutants'}))
    unit = 'power' if spec.resource == 'power' else 'ms after a cast'
    players = [{**player_fixture(class_file), 'allow_regeneration': False}]
    if spec.force_crit is not None:
        players[0][FORCE_CRIT_RATINGS[spec.force_crit]] = FORCED_CRIT_RATING
    if ALLY in (spec.target, *(target for _, target in (*spec.setup_casts, *spec.after_casts))):
        players.append({**player_fixture(class_file), 'id': ALLY})
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour cost gate'
                + (f' {spec.label_suffix}' if spec.label_suffix else '')
                + (f' {spec.only_arm}' if spec.only_arm else ''),
        'contract': f'{spec.gated_spell} is attempted at {base:g} less {spec.reduction:g} {unit}: without '
                    f'{spec.spell} it must be refused, with it it must go through, and one step beyond the stated '
                    f'reduction it must be refused again, proving the "{spec.quote}" clause.'
                    + (f' The dummy is set to {spec.target_health_pct}% health before the arms.'
                       if spec.target_health_pct is not None else '')
                    + (f' {spec.gated_spell} starts its cooldown when its own aura ends '
                       f'(SPELL_ATTR0_COOLDOWN_ON_EVENT): that aura is cancelled right after each cast, so the '
                       f'cooldown runs from there.'
                       if cost_gate_aura_removal(records, spec, facts) else '')
                    + (f' The caster is set to {spec.caster_health_pct}% health before every arm\'s after casts, so '
                       f'a heal among them is effective.' if spec.caster_health_pct is not None else '')
                    + (f' The talent aura {spec.talent_aura} comes from a real cast of it at the caster, read present '
                       f'before the with arm and absent before the next arm, which the with arm\'s cast consumed.'
                       if spec.talent_cast else '')
                    + (f' The next arm clears the {facts.recast_ms} ms cooldown of {spec.gated_spell} the with arm '
                       f'started, without the setup casts, so only the power can refuse it.'
                       if spec.next_arm and spec.resource == 'power' and facts.recast_ms > 0 else '')
                    + (f' After the with arm, {spec.gated_spell} is attempted again at the same wait after each cast, '
                       f'without a fresh {spec.talent_aura}: casts 3 to {spec.charges + 1} go through and cast '
                       f'{spec.charges + 2} is refused, since only the first {spec.charges} casts are reduced.'
                       if spec.charges and spec.resource != 'power' else '')
                    + (f' After the with arm, whose attempt is cast 1, {spec.gated_spell} is attempted again at the '
                       f'same {spec.reduction:g}-less power after each global cooldown, without a fresh '
                       f'{spec.talent_aura}: casts up to {spec.charges} go through, {spec.talent_aura} is read absent '
                       f'after cast {spec.charges} and cast {spec.charges + 1} is refused, since only '
                       f'{spec.charges} casts are reduced.'
                       if spec.charges and spec.resource == 'power' else '')
                    + (f' The reduction is negative, a longer cooldown: without {spec.spell} the cast goes through '
                       f'{spec.margin_ms} ms after the base cooldown, with it it is refused there, goes through '
                       f'{spec.margin_ms} ms after the lengthened cooldown and is refused {spec.margin_ms} ms before '
                       f'it.' if lengthens(spec) and spec.resource == 'cooldown' else '')
                    + (f' The reduction is negative, a higher cost: without {spec.spell} the cast goes through at '
                       f'{base:g} power, with it it is refused there, goes through at the raised cost and is refused '
                       f'one point below it.' if lengthens(spec) and spec.resource == 'power' else '')
                    + (f' The talent removes the cooldown: the attempt comes {spec.margin_ms} ms after the global '
                       f'cooldown, refused without {spec.spell}, through with it; no later wait is refused, so there '
                       f'is no beyond arm.' if removes_cooldown(spec, base) else '')
                    + (f' The talent resets the running cooldown: both arms attempt {spec.gated_spell} '
                       f'{spec.margin_ms} ms after the after casts, refused without {spec.spell}, through with it.'
                       if spec.resets and not spec.refused_with else '')
                    + (f' The cast of {spec.spell} here must not reset the running cooldown: both arms attempt '
                       f'{spec.gated_spell} {spec.margin_ms} ms after the after casts and both must be refused; the with '
                       f'arm reads cast_failure 0 of {spec.spell} before the attempt (after_cast), so a refused '
                       f'{spec.spell} cast alerts instead of reading as a refused reset.' if spec.refused_with else '')
                    + (f' {[spell for spell, _ in spec.after_casts]} are cast {spec.after_wait_ms} ms after the '
                       f'priming cast, in every arm except {spec.spell} itself, which only the arms with it cast and '
                       f'learn.' if spec.after_casts else '')
                    + (f' The caster holds {FORCED_CRIT_RATING} {FORCE_CRIT_RATINGS[spec.force_crit]} in every arm, '
                       f'so every {"setup" if spec.resource == "power" else "after"} cast strikes critically (a '
                       f'forced-crit fixture).' if spec.force_crit is not None else '')
                    + (f' This scenario runs the {spec.only_arm} arm alone, so no other arm leaves an aura or a cooldown '
                       f'behind.' if spec.only_arm else '')
                    + (f' Before the priming cast of {spec.gated_spell}, the auras {[aura for aura, _ in spec.priming_reads]} '
                       f'are read on the caster and judged against {[state for _, state in spec.priming_reads]}: a '
                       f'precondition check, so a mismatch voids the arm.' if spec.priming_reads else '')
                    + (f' Per-arm priming states (arm_expected): {[list(item) for item in spec.priming_arm_states]} '
                       f'as [aura, arm, state]; a priming read off its arm\'s state voids every reading of that arm '
                       f'(unmeasured).' if spec.priming_arm_states else '')
                    + (f' In the without and with arms, {len(spec.extra_reads)} diagnostic reads (after the attempt or around an '
                       f'after cast) are recorded in the result and never judged.' if spec.extra_reads else '')
                    + (f' A forcing fixture raises the roll of {spec.forced_roll} by {FORCED_CHANCE_PERCENT}% (a '
                       f'SPELLMOD_CHANCE_OF_SUCCESS spell modifier mutant) for the whole scenario, so the proc lands '
                       f'on every roll; it is removed at the end and read gone.' if spec.forced_roll is not None
                       else ''),
        'players': players,
        'creatures': [creature_fixture(class_file, distance)],
        'steps': steps}
    scenario['contract'] += dummy_placement_text(distance)
    if spec.strike is not None:
        scenario['creatures'].append(striker_creature(class_file, spec.strike))
        scenario['contract'] += (f' In every arm, {spec.after_wait_ms} ms after the priming cast, a striker casts '
                                 f'{spec.strike.spell} at the caster{" with " + str(list(spec.strike_victim_auras)) + " set on the caster first" if spec.strike_victim_auras else ""}; the arms differ only by {spec.spell}.')
        scenario['contract'] += striker_crit_text(spec.strike)
    if spec.shield_after_learn is not None:
        scenario['contract'] += (f' The shield item {spec.shield_after_learn["item"]} is added and equipped after '
                                 f'{list(spec.learn)} are learned, in every arm.')
    if spec.relocate_before_attempt is not None:
        scenario['contract'] += (f' Right before each judged attempt of {spec.gated_spell} the caster is moved '
                                 f'{spec.relocate_before_attempt:g} yd along x from where it stands, facing unchanged '
                                 f'(the dummy stands on +x), so a dash among the earlier casts does not leave the '
                                 f'dummy behind it or out of range.')
    if spec.rooted_dummy:
        scenario['contract'] += (f' The dummy is rooted (Self Root Forever {COST_GATE_DUMMY_ROOT}) before the arms, '
                                 f'so a knockback of the gated spell leaves it in place (Spell::EffectKnockBack '
                                 f'skips a rooted target).')
    if spec.target_entry is not None:
        scenario['creatures'][0]['entry'] = spec.target_entry
        scenario['contract'] += f' The dummy is creature entry {spec.target_entry}.'
    if spec.target_auras:
        scenario['contract'] += (f' Before every cast of {spec.gated_spell}, the dummy sets the auras '
                                 f'{[list(aura) for aura in spec.target_auras]} (spell, stacks) on itself, so a '
                                 f'cast that needs something on its target to remove is not refused for its absence.')
    if spec.location is not None:
        from metric_delta_options import location
        location.fixtures(class_file, spec, spec.location, scenario)
    if excluding_aura is not None:
        scenario['contract'] += (f' {spec.gated_spell} cannot be cast while the caster has {excluding_aura} '
                                 f'(ExcludeCasterAuraSpell), which its own cast leaves: that aura is removed (harness '
                                 f'set_aura 0) right before every cast of {spec.gated_spell}, so each priming cast '
                                 f'and judged attempt is refused only by the cooldown.')
    if cast_end_lead:
        scenario['contract'] += (f' {spec.gated_spell} casts for {cast_end_lead} ms and its cooldown starts when the '
                                 f'cast ends, so every attempt waits that much longer after its priming cast, and '
                                 f'every arm starts that much later so the previous arm\'s cast has ended.')
    if spec.area_dummies:
        from metric_delta_options import area_dummies
        area_dummies.fixtures(class_file, spec, spec.area_dummies, scenario)
        scenario['contract'] += (f' The after casts strike the dummy and the {len(spec.area_dummies)} area dummies, '
                                 f'{1 + len(spec.area_dummies)} targets, in the arms that make them.')
    limit = MAX_ACCELERATED_SCENARIO_MS if spec.resource == 'cooldown' else MAX_SCENARIO_MS
    return timed(scenario, waited_ms(steps), limit), expectations


def cost_gate_spec(entry: dict) -> CostGateSpec:
    return CostGateSpec(entry['spell'], entry['name'], entry['quote'], entry['gated_spell'], entry['resource'],
                        float(entry['reduction']), entry.get('target', TARGET), entry.get('talent_aura'),
                        tuple((int(spell), target) for spell, target in entry.get('setup_casts', ())),
                        entry.get('margin_ms', COST_GATE_MARGIN_MS), entry.get('label_suffix', ''),
                        entry.get('next_arm', False), entry.get('aura_duration_ms'),
                        entry.get('duration_margin_ms', COST_GATE_DURATION_MARGIN_MS),
                        tuple((int(spell), target) for spell, target in entry.get('after_casts', ())),
                        entry.get('after_wait_ms', 0), entry.get('resets', False),
                        bool(entry.get('talent_aura_each_arm', False)), bool(entry.get('restore_charges', False)),
                        entry.get('target_health_pct'), bool(entry.get('unset_arm', False)), entry.get('charges'),
                        int(entry.get('arm_wait_ms', 0)), entry.get('cast_power'), entry.get('removal_wait_ms'),
                        int(entry.get('after_cast_gap_ms', 0)), entry.get('forced_roll'),
                        cost_gate_cast_auras(entry), bool(entry.get('talent_cast', False)),
                        entry.get('dummy_distance'), entry.get('target_entry'),
                        tuple(int(spell) for spell in entry.get('learn', ())),
                        None if entry.get('shield_after_learn') is None
                        else shield_after_learn.parse(entry['shield_after_learn']),
                        metric_delta_strike(entry.get('strike')),
                        tuple((int(aura), int(stacks)) for aura, stacks in entry.get('strike_victim_auras', ())),
                        entry.get('caster_health_pct'), bool(entry.get('refused_with', False)),
                        cost_gate_extra_reads(entry), entry.get('only_arm'), cost_gate_priming_reads(entry),
                        cost_gate_area_dummies(entry), cost_gate_priming_arm_states(entry),
                        cost_gate_relocate_before_attempt(entry), cost_gate_rooted_dummy(entry),
                        cost_gate_force_crit(entry), cost_gate_target_auras(entry), cost_gate_location(entry),
                        cost_gate_cooldown_from_cast_end(entry), cost_gate_clear_excluding_aura(entry))


def cost_gate_force_crit(entry: dict) -> str | None:
    raw = entry.get('force_crit')
    if raw is None:
        return None
    cooldown_gate = entry.get('resource') == 'cooldown' and entry.get('after_casts') and not entry.get('resets')
    power_gate = (entry.get('resource') == 'power' and entry.get('setup_casts') and not entry.get('after_casts')
                  and not entry.get('next_arm') and not entry.get('unset_arm') and entry.get('charges') is None)
    if raw not in FORCE_CRIT_RATINGS or not (cooldown_gate or power_gate):
        raise ValueError(f'{entry["spell"]} cost_gate force_crit is one of {sorted(FORCE_CRIT_RATINGS)} on a cooldown '
                         f'gate cut by after_casts, with no reset, or on a power gate opened by setup_casts, with no '
                         f'after_casts, next, unset or charge arms, not {raw!r}')
    return raw


def cost_gate_cooldown_from_cast_end(entry: dict) -> bool:
    raw = entry.get('cooldown_from_cast_end', False)
    if type(raw) is not bool:
        raise ValueError(f'{entry["spell"]} cost_gate cooldown_from_cast_end is a boolean, not {raw!r}')
    return raw


def cost_gate_clear_excluding_aura(entry: dict) -> bool:
    raw = entry.get('clear_excluding_aura', False)
    if type(raw) is not bool:
        raise ValueError(f'{entry["spell"]} cost_gate clear_excluding_aura is a boolean, not {raw!r}')
    return raw


def cost_gate_location(entry: dict) -> dict | None:
    if entry.get('location') is None:
        return None
    from metric_delta_options import location
    return location.parse(entry['location'])


def cost_gate_target_auras(entry: dict) -> tuple[tuple[int, int], ...]:
    raw = entry.get('target_auras', ())
    if raw and entry.get('target', TARGET) != TARGET:
        raise ValueError(f'{entry["spell"]} cost_gate target_auras are set on the dummy, so they need the dummy as the '
                         f'target, not {entry.get("target")!r}')
    if (not isinstance(raw, (list, tuple))
            or any(not isinstance(item, (list, tuple)) or len(item) != 2
                   or any(type(value) is not int or value < 1 for value in item) for item in raw)):
        raise ValueError(f'{entry["spell"]} cost_gate target_auras are [aura, stacks] pairs of positive whole numbers, '
                         f'not {raw!r}')
    return tuple((aura, stacks) for aura, stacks in raw)


def cost_gate_rooted_dummy(entry: dict) -> bool:
    raw = entry.get('rooted_dummy', False)
    if type(raw) is not bool or (raw and entry.get('target', TARGET) != TARGET):
        raise ValueError(f'{entry["spell"]} cost_gate rooted_dummy is a boolean and needs the dummy as the target, '
                         f'not {raw!r} with target {entry.get("target", TARGET)!r}')
    return raw


def cost_gate_relocate_before_attempt(entry: dict) -> float | None:
    raw = entry.get('relocate_before_attempt')
    if raw is None:
        return None
    if not isinstance(raw, dict) or set(raw) != {'dx'} or isinstance(raw['dx'], bool) \
            or not isinstance(raw['dx'], (int, float)) or not 0 < abs(raw['dx']) <= RELOCATE_STEP_LIMIT_YD:
        raise ValueError(f'{entry["spell"]} cost_gate relocate_before_attempt is {{"dx": yards}}, nonzero and at most '
                         f'{RELOCATE_STEP_LIMIT_YD:g} yd (one relocate step), not {raw!r}')
    return float(raw['dx'])


def cost_gate_area_dummies(entry: dict) -> tuple[float, ...]:
    if entry.get('area_dummies') is None:
        return ()
    from metric_delta_options import area_dummies
    distances = area_dummies.parse(entry['area_dummies'])
    if entry.get('resource') != 'cooldown' or not entry.get('after_casts') or entry.get('resets') or any(
            target != TARGET for _, target in entry['after_casts']):
        raise ValueError(f'{entry["spell"]} cost_gate area_dummies needs a cooldown gate cut by after_casts at the '
                         f'dummy, with no reset')
    return distances


def cost_gate_priming_reads(entry: dict) -> tuple[tuple[int, int], ...]:
    reads = tuple((int(read['spell']), int(read['expected'])) for read in entry.get('priming_reads', ()))
    if reads and (entry.get('resource') != 'cooldown' or any(state not in (0, 1) for _, state in reads)):
        raise ValueError(f'{entry["spell"]} cost_gate priming_reads are {{spell, expected 0 or 1}} aura presence reads '
                         f'of a cooldown gate')
    return reads


COST_GATE_ARM_NAMES = ('without', 'with', 'next', 'unset', 'base', 'beyond', 'held', 'expired')


def cost_gate_priming_arm_states(entry: dict) -> tuple[tuple[int, str, int], ...]:
    found = []
    for read in entry.get('priming_reads', ()):
        states = read.get('arm_expected', {})
        if not isinstance(states, dict) or any(arm not in COST_GATE_ARM_NAMES or isinstance(state, bool)
                                               or state not in (0, 1) for arm, state in states.items()):
            raise ValueError(f'{entry["spell"]} cost_gate priming_reads arm_expected maps arm names '
                             f'{list(COST_GATE_ARM_NAMES)} to 0 or 1')
        found += [(int(read['spell']), arm, state) for arm, state in states.items()]
    return tuple(found)


def priming_voided(spec, label: str, arm: str, expectations: list) -> list:
    if not spec.priming_arm_states:
        return expectations
    void = {f'{label} priming {aura}': priming_state(spec, aura, state, arm) for aura, state in spec.priming_reads}
    return [replace(item, model={**(item.model or {}), 'priming_void': void}) for item in expectations]


def priming_state(spec, aura: int, state: int, arm: str) -> int:
    return next((arm_state for spell, name, arm_state in spec.priming_arm_states if spell == aura and name == arm),
                state)


def cost_gate_extra_reads(entry: dict) -> tuple[tuple[str, int | None, str | None, int | None], ...]:
    found = []
    after_spells = {int(spell) for spell, _ in entry.get('after_casts', ())}
    for read in entry.get('extra_reads', ()):
        metric, spell = read.get('metric'), read.get('spell')
        at, cast = read.get('at'), read.get('cast')
        if metric not in COST_GATE_EXTRA_READ_METRICS or (metric == 'power') != (spell is None) \
                or (spell is not None and type(spell) is not int):
            raise ValueError(f'{entry["spell"]} cost_gate extra_reads entries are {{metric, spell}} with a metric '
                             f'among {sorted(COST_GATE_EXTRA_READ_METRICS)} and a spell id (none for power)')
        if (at is None) != (cast is None) or (at is not None and (at not in EXTRA_READ_MOMENTS
                                                                  or cast not in after_spells)):
            raise ValueError(f'{entry["spell"]} cost_gate extra_reads "at" is one of {list(EXTRA_READ_MOMENTS)} and '
                             f'comes with a "cast" that is one of the after_casts spells')
        found.append((metric, spell, at, cast))
    return tuple(found)


def cost_gate_cast_auras(entry: dict) -> tuple[dict, ...]:
    found = tuple(entry.get('cast_auras', ()))
    for item in found:
        if not isinstance(item.get('spell'), int) or not item.get('auras') or not item.get('reason') or not all(
                isinstance(aura, int) for aura in item['auras']):
            raise ValueError(f'{entry["spell"]} cost_gate cast_auras entries are {{spell, auras, reason}} with '
                             f'integer spells and auras')
    for item in found:
        if 'stacks' in item and (type(item['stacks']) is not int or item['stacks'] < 1):
            raise ValueError(f'{entry["spell"]} cost_gate cast_auras stacks is a positive integer')
    return tuple({'spell': item['spell'], 'auras': list(item['auras']),
                  **({'stacks': item['stacks']} if 'stacks' in item else {})} for item in found)


SITE_PURCHASE_SETTLE_MS = 3000


@dataclass(frozen=True)
class PurchaseSite:
    map: int
    x: float
    y: float
    z: float
    reward: int


@dataclass(frozen=True)
class SitePurchaseSpec:
    spell: int
    name: str
    quote: str
    price: int
    sites: tuple[PurchaseSite, PurchaseSite]
    outside: PurchaseSite
    settle_ms: int = SITE_PURCHASE_SETTLE_MS


def site_purchase_label(spell: int, arm: str) -> str:
    return f'{spell} site_purchase {arm}'


def site_purchase_scenario(class_file: dict, spec: SitePurchaseSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'site_purchase', spec.quote, spec.price)
    first, second = spec.sites

    def go(site: PurchaseSite) -> list[dict]:
        return [{'action': 'teleport', 'actor': CASTER, 'map': site.map, 'x': site.x, 'y': site.y, 'z': site.z},
                {'action': 'wait', 'label': 'teleport settle', 'ms': spec.settle_ms}]

    def pay(arm: str, reward: int, copper: int = 0) -> list[dict]:
        purse = [{'action': 'money', 'actor': CASTER, 'copper': copper}] if copper else []
        return purse + [{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.spell},
                        {'action': 'cast', 'actor': CASTER, 'spell': spec.spell, 'target': CASTER},
                        {'action': 'wait', 'ms': SINGLE_TARGET_GCD_WAIT_MS},
                        measurement(site_purchase_label(spec.spell, arm), CASTER, 'knows_spell', spell=reward)]

    arms = [('outside', first.reward, NO_CAST_FAILURE), ('paid', first.reward, STATE_PRESENT),
            ('spent', second.reward, NO_CAST_FAILURE), ('topped_up', second.reward, STATE_PRESENT)]
    steps = (base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}]
             + go(spec.outside) + pay('outside', first.reward, spec.price) + go(first) + pay('paid', first.reward)
             + go(second) + pay('spent', second.reward, spec.price - 1) + pay('topped_up', second.reward, 1))
    rule = prose_rule(entry.quote, spec.spell)
    model = {'kind': 'site_purchase', 'price': spec.price, 'quote': entry.quote}
    expectations = [Expectation(site_purchase_label(spec.spell, arm), BEHAVIOUR_CAST_CONDITION, spec.spell, reward,
                                None, str(known), rule, {**model, 'arm': arm}) for arm, reward, known in arms]
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour site purchase',
        'contract': f'{spec.spell} is cast with {spec.price} copper away from any site (reward {first.reward} not '
                    f'learned), at the first site (learned), then at the second site with {spec.price - 1} copper '
                    f'added (reward {second.reward} not learned: the first payment was spent) and once more after 1 '
                    f'copper more (learned), proving the "{spec.quote}" clause.',
        'players': [player_fixture(class_file)],
        'steps': steps}
    return timed(scenario, waited_ms(steps)), expectations


def site_purchase_spec(entry: dict) -> SitePurchaseSpec:
    def site(raw: dict, reward: int) -> PurchaseSite:
        return PurchaseSite(int(raw['map']), float(raw['x']), float(raw['y']), float(raw['z']), reward)

    sites = tuple(site(raw, int(raw['reward'])) for raw in entry['sites'])
    if len(sites) != 2:
        raise ValueError(f'{entry["spell"]} site_purchase needs exactly two sites')
    return SitePurchaseSpec(entry['spell'], entry['name'], entry['quote'], int(entry['price']), sites,
                            site(entry['outside'], 0), entry.get('settle_ms', SITE_PURCHASE_SETTLE_MS))


PERIODIC_DISPEL_MARGIN_MS = 200


@dataclass(frozen=True)
class PeriodicDispelSpec:
    spell: int
    name: str
    quote: str
    debuffs: tuple[int, ...]
    period_ms: int
    margin_ms: int = PERIODIC_DISPEL_MARGIN_MS
    power: int | None = None
    label_tag: str = ''


def periodic_dispel_label(spell: int, moment: str, debuff: int | None = None, tag: str = '') -> str:
    return f'{spell} periodic_dispel' + (f' {tag}' if tag else '') + f' {moment}' + (
        f' {debuff}' if debuff is not None else '')


def periodic_dispel_scenario(class_file: dict, spec: PeriodicDispelSpec) -> tuple[dict, list[Expectation]]:
    if len(spec.debuffs) < 2:
        raise ValueError(f'{spec.spell} periodic_dispel needs at least two debuffs to count one removal per period')
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    count = len(spec.debuffs)
    entry = behaviour_entry(records, spec.spell, spec.name, 'periodic_dispel', spec.quote, 1.0)
    facts = facts_of(records, spec.spell)

    def place() -> list[dict]:
        return [{'action': 'set_aura', 'actor': CASTER, 'spell': debuff, 'stacks': 1} for debuff in spec.debuffs]

    def read(moment: str) -> list[dict]:
        return [measurement(periodic_dispel_label(spec.spell, moment, debuff, spec.label_tag), CASTER, 'aura',
                            spell=debuff) for debuff in spec.debuffs]

    moments = [('before_first', spec.period_ms - spec.margin_ms, count)]
    moments += [(f'after_{tick}', tick * spec.period_ms + spec.margin_ms, max(count - tick, 0))
                for tick in range(1, count + 1)]
    control_wait = moments[-1][1]
    steps = (base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}] + place()
             + [{'action': 'wait', 'label': 'control without the spell wait', 'ms': control_wait}] + read('control')
             + [{'action': 'set_aura', 'actor': CASTER, 'spell': debuff, 'stacks': 0} for debuff in spec.debuffs]
             + place()
             + ([{'action': 'set_power', 'actor': CASTER, 'power': facts.power_type, 'value': spec.power}]
                if spec.power is not None else cast_gate_power_step(facts))
             + required_aura_steps(facts)
             + [{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.spell},
                {'action': 'cast', 'actor': CASTER, 'spell': spec.spell, 'target': CASTER}])
    elapsed = 0
    for moment, at_ms, _ in moments:
        steps += [{'action': 'wait', 'label': f'{moment} wait', 'ms': at_ms - elapsed}] + read(moment)
        elapsed = at_ms
    rule = prose_rule(entry.quote, spec.spell)
    model = {'kind': 'periodic_dispel', 'period_ms': spec.period_ms, 'quote': entry.quote}
    expectations = [Expectation(periodic_dispel_label(spec.spell, moment, tag=spec.label_tag),
                                BEHAVIOUR_CAST_CONDITION, spec.spell, spec.spell, None, str(present), rule,
                                {**model, 'sum_labels': [periodic_dispel_label(spec.spell, moment, debuff,
                                                                               spec.label_tag)
                                                         for debuff in spec.debuffs]})
                    for moment, present in [('control', count)] + [(m, n) for m, _, n in moments]]
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour periodic dispel',
        'contract': f'{count} debuffs {list(spec.debuffs)} stay on the caster for {control_wait} ms without '
                    f'{spec.spell}; with it cast, all are present {spec.margin_ms} ms before its first period and one '
                    f'fewer is present {spec.margin_ms} ms after each period of {spec.period_ms} ms, proving the '
                    f'"{spec.quote}" clause.',
        'players': [player_fixture(class_file)],
        'steps': steps}
    return timed(scenario, waited_ms(steps)), expectations


def periodic_dispel_spec(entry: dict) -> PeriodicDispelSpec:
    return PeriodicDispelSpec(entry['spell'], entry['name'], entry['quote'], tuple(int(d) for d in entry['debuffs']),
                              int(entry['period_ms']), entry.get('margin_ms', PERIODIC_DISPEL_MARGIN_MS),
                              entry.get('power'), entry.get('label_tag', ''))


SPELL_FAILED_TARGET_AURASTATE = 111
NO_CAST_FAILURE = 0
CAST_GATE_WAIT_MS = CAST_MARGIN_MS
CAST_GATE_BYPASS_FIELDS = ('bypass_spell', 'bypass_name', 'bypass_quote')


@dataclass(frozen=True)
class CastGateSpec:
    spell: int
    name: str
    quote: str
    bypass_spell: int | None = None
    bypass_name: str | None = None
    bypass_quote: str | None = None
    dummy_distance: float | None = None


def cast_gate_label(spell: int, moment: str) -> str:
    return f'{spell} cast_gate {moment}'


def cast_gate_power_step(facts) -> list[dict]:
    if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
        return pay_power_steps(facts.power_type, facts.mana_cost)
    return []


def cast_gate_attempt(spell: int, facts, moment: str, label_spell: int | None = None) -> list[dict]:
    label = cast_gate_label(label_spell if label_spell is not None else spell, moment)
    return ([{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spell}] + cast_gate_power_step(facts)
            + required_aura_steps(facts)
            + [{'action': 'cast', 'actor': CASTER, 'spell': spell, 'target': TARGET},
               {'action': 'wait', 'ms': CAST_GATE_WAIT_MS},
               measurement(label, CASTER, 'cast_failure', spell=spell)])


def cast_gate_scenario(class_file: dict, spec: CastGateSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    gated_entry = behaviour_entry(records, spec.spell, spec.name, 'cast_gate', spec.quote, NO_CAST_FAILURE)
    bypassed = spec.bypass_spell is not None
    bypass_entry = (behaviour_entry(records, spec.bypass_spell, spec.bypass_name, 'cast_gate', spec.bypass_quote,
                                    NO_CAST_FAILURE) if bypassed else None)
    gated_facts = facts_of(records, spec.spell)
    if not gated_facts.target_aura_state:
        raise NotModelled(f'{spec.spell} has no TargetAuraState to gate on')
    blocked_label = cast_gate_label(spec.spell, 'blocked')
    allowed_label = cast_gate_label(spec.spell, 'allowed')
    bypass_steps = []
    if bypassed:
        bypass_facts = facts_of(records, spec.bypass_spell)
        bypass_steps = ([{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.bypass_spell}]
                        + cast_gate_power_step(bypass_facts)
                        + [{'action': 'cast', 'actor': CASTER, 'spell': spec.bypass_spell, 'target': CASTER},
                           {'action': 'wait', 'ms': CAST_GATE_WAIT_MS}]
                        + cast_gate_attempt(spec.spell, gated_facts, 'bypassed', label_spell=spec.bypass_spell)
                        + [{'action': 'unlearn', 'actor': CASTER, 'spell': spec.bypass_spell}])
    steps = (base_steps(class_file)
            + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}]
            + ([{'action': 'learn', 'actor': CASTER, 'spell': spec.bypass_spell}] if bypassed else [])
            + cast_gate_attempt(spec.spell, gated_facts, 'blocked')
            + bypass_steps
            + required_target_health_steps(gated_facts)
            + ([{'action': 'wait', 'label': 'Global cooldown', 'ms': GCD_WAIT_MS}]
               if gated_facts.target_aura_state in TARGET_STATE_AURAS else [])
            + cast_gate_attempt(spec.spell, gated_facts, 'allowed'))
    blocked = (f'No-combat cast-attempt check: {spec.spell} is attempted at the dummy fixture\'s default '
               f'(full) health and must be refused with SPELL_FAILED_TARGET_AURASTATE '
               f'({SPELL_FAILED_TARGET_AURASTATE}); ')
    if bypassed:
        contract = (blocked + f'{spec.bypass_spell} is then cast on the caster and the '
                    f'same attempt at the same full health '
                    f'must succeed; {spec.bypass_spell} is unlearned, the target\'s health is lowered to the DBC\'s '
                    f'own TargetAuraState fixture and the same attempt must succeed through the health gate itself.')
    else:
        contract = (blocked + 'the target\'s health is then lowered to the DBC\'s own TargetAuraState fixture and '
                    'the same attempt must succeed through the health gate itself; no bypass is declared.')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour cast gate',
        'contract': contract,
        'players': [player_fixture(class_file)],
        'creatures': [creature_fixture(class_file)],
        'steps': steps}
    if spec.dummy_distance is not None:
        distance = dummy_placement(records, spec.spell, spec.dummy_distance, None)
        scenario['creatures'] = [creature_fixture(class_file, distance)]
        scenario['contract'] += dummy_placement_text(distance)
    blocked_model = {'kind': 'cast_gate', 'quote': gated_entry.quote}
    allowed_model = {'kind': 'cast_gate', 'quote': gated_entry.quote}
    expectations = [
        Expectation(blocked_label, BEHAVIOUR_CAST_GATE, spec.spell, spec.spell, None,
                   str(SPELL_FAILED_TARGET_AURASTATE), prose_rule(gated_entry.quote, spec.spell), blocked_model),
        Expectation(allowed_label, BEHAVIOUR_CAST_GATE, spec.spell, spec.spell, None, str(NO_CAST_FAILURE),
                   prose_rule(gated_entry.quote, spec.spell), allowed_model),
    ]
    if bypassed:
        bypassed_model = {'kind': 'cast_gate', 'quote': bypass_entry.quote}
        expectations.append(Expectation(cast_gate_label(spec.bypass_spell, 'bypassed'), BEHAVIOUR_CAST_GATE,
                                        spec.bypass_spell, spec.spell, None, str(NO_CAST_FAILURE),
                                        prose_rule(bypass_entry.quote, spec.bypass_spell), bypassed_model))
    return scenario, expectations


def cast_gate_spec(entry: dict) -> CastGateSpec:
    bypass = tuple(entry.get(field) for field in CAST_GATE_BYPASS_FIELDS)
    if any(value is None for value in bypass) and any(value is not None for value in bypass):
        raise ValueError(f'{entry["spell"]} cast_gate needs all of {", ".join(CAST_GATE_BYPASS_FIELDS)} or none')
    distance = entry.get('dummy_distance')
    return CastGateSpec(entry['spell'], entry['name'], entry['quote'], *bypass,
                        None if distance is None else float(distance))


SPELL_FAILED_ONLY_OUTDOORS = 93
SPELL_FAILED_ONLY_MOUNTED = 91
SPELL_FAILED_AFFECTING_COMBAT = 1
SPELL_FAILED_NOT_IN_ARENA = 151
NOT_IN_COMBAT_ONLY_PEACEFUL = 0x10000000
NOT_IN_ARENA_OR_RATED_BATTLEGROUND = 0x10000
IGNORE_DEFAULT_ARENA_RESTRICTIONS = 0x20000
ARENA_DEFAULT_RECOVERY_MS = 600000
CAST_CONDITION_OUTDOORS = 'outdoors'
CAST_CONDITION_MOUNTED = 'mounted'
CAST_CONDITION_AVOIDED = 'avoided'
CAST_CONDITION_OUT_OF_COMBAT = 'out_of_combat'
CAST_CONDITION_NOT_IN_ARENA = 'not_in_arena'
CAST_CONDITIONS = (CAST_CONDITION_OUTDOORS, CAST_CONDITION_MOUNTED, CAST_CONDITION_AVOIDED,
                   CAST_CONDITION_OUT_OF_COMBAT, CAST_CONDITION_NOT_IN_ARENA)
WAR_GAMES_TERI_ENTRY = 9990001
WAR_GAMES_TERI = 'teri'
WAR_GAMES_RIVAL = 'rival'
WAR_GAMES_NAGRAND_OPTION = 1
WAR_GAMES_ACCEPT_OPTION = 0
WAR_GAMES_CHALLENGE_WITHIN_MS = 3000
WAR_GAMES_ENTER_WITHIN_MS = 30000
AVOIDING_ATTACKER = 'attacker'
AVOIDING_ROOT = 42716
AVOIDING_DODGE = 26669
AVOIDING_ENGAGE_MS = 2800
AVOIDING_SWINGS_MS = 6000
GENERIC_GROUND_MOUNT_SPELL = 458
OUTDOOR_LOCATION = {'map': 0, 'x': -9617.06, 'y': -288.949, 'z': 57.3053}
INDOOR_LOCATION = {'map': 0, 'x': -4840.67, 'y': -857.094, 'z': 501.997}
CAST_CONDITION_CORPSE_KEYS = frozenset({'entry', 'health', 'distance', 'kill_spell'})


@dataclass(frozen=True)
class CastConditionSpec:
    spell: int
    name: str
    quote: str
    condition: str
    blocked_result: int
    learn: tuple[int, ...] = ()
    target: str = CASTER
    corpse: tuple[int, int, float, int] | None = None
    dead_target: bool = False
    engage_after_cast: bool = False


def cast_condition_corpse(raw) -> tuple[int, int, float, int]:
    if not isinstance(raw, dict) or set(raw) != CAST_CONDITION_CORPSE_KEYS \
            or not all(type(raw[key]) is int and raw[key] > 0 for key in ('entry', 'health', 'kill_spell')) \
            or type(raw['distance']) not in (int, float) or float(raw['distance']) <= 0:
        raise ValueError(f'cast_condition corpse needs positive entry, health, distance and kill_spell, not {raw!r}')
    return raw['entry'], raw['health'], float(raw['distance']), raw['kill_spell']


def avoided_setup(spell: int) -> list[dict]:
    return [{'action': 'set_aura', 'actor': CASTER, 'spell': AVOIDING_DODGE, 'stacks': 1},
            {'action': 'attack', 'actor': CASTER, 'target': AVOIDING_ATTACKER},
            {'action': 'wait', 'label': 'engage the attacker', 'ms': AVOIDING_ENGAGE_MS},
            {'action': 'stop_attack', 'actor': CASTER},
            {'action': 'wait', 'label': 'attacker swings', 'ms': AVOIDING_SWINGS_MS},
            measurement(cast_condition_label(spell, 'dodges'), CASTER, 'melee_attacks_taken', victim_state=2)]


def cast_condition_label(spell: int, moment: str) -> str:
    return f'{spell} cast_condition {moment}'


def cast_condition_attempt(spell: int, facts, moment: str, target: str = CASTER,
                           wait_ms: int = CAST_GATE_WAIT_MS) -> list[dict]:
    label = cast_condition_label(spell, moment)
    return ([{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spell}] + cast_gate_power_step(facts)
            + [{'action': 'cast', 'actor': CASTER, 'spell': spell, 'target': target},
               {'action': 'wait', 'ms': wait_ms},
               measurement(label, CASTER, 'cast_failure', spell=spell)])


def cast_condition_scenario(class_file: dict, spec: CastConditionSpec) -> tuple[dict, list[Expectation]]:
    if spec.condition not in CAST_CONDITIONS:
        raise NotModelled(f'{spec.spell} cast_condition {spec.condition!r} is not modelled')
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'cast_condition', spec.quote, NO_CAST_FAILURE)
    facts = facts_of(records, spec.spell)
    blocked_label = cast_condition_label(spec.spell, 'blocked')
    allowed_label = cast_condition_label(spec.spell, 'allowed')
    if spec.condition == CAST_CONDITION_OUT_OF_COMBAT:
        if not int(records.field('Spell', spec.spell, 'Attributes')) & NOT_IN_COMBAT_ONLY_PEACEFUL:
            raise ValueError(f'{spec.spell} cast_condition {CAST_CONDITION_OUT_OF_COMBAT} needs '
                             f'SPELL_ATTR0_NOT_IN_COMBAT_ONLY_PEACEFUL')
        combat_allowed = cast_condition_label(spec.spell, 'combat_allowed')
        combat_blocked = cast_condition_label(spec.spell, 'combat_blocked')
        learned = list(dict.fromkeys((spec.spell, *spec.learn)))
        creatures = [creature_fixture(class_file)]
        corpse_steps = []
        corpse_note = ''
        if spec.corpse is not None:
            corpse_entry, corpse_health, corpse_distance, kill_spell = spec.corpse
            if kill_spell not in learned:
                learned.append(kill_spell)
            kill_facts = facts_of(records, kill_spell)
            creatures.append({'id': CORPSE, 'owner': CASTER, 'entry': corpse_entry, 'level': class_file['level'],
                              'health': corpse_health, 'distance': corpse_distance, 'stationary': True})
            corpse_steps = ([{'action': 'reset_cooldown', 'actor': CASTER, 'spell': kill_spell}]
                            + cast_gate_power_step(kill_facts)
                            + [{'action': 'cast', 'actor': CASTER, 'spell': kill_spell, 'target': CORPSE},
                               {'action': 'wait', 'ms': kill_facts.cast_time_ms + GCD_WAIT_MS}])
            corpse_note = (f' Creature {corpse_entry} ({corpse_health} health, {corpse_distance:g} yd) is killed by '
                           f'{kill_spell} beforehand so an enemy corpse is nearby.')
        channeled = bool(int(records.field('Spell', spec.spell, 'AttributesEx') or 0) & 0x44)
        clear_wait = (max(GCD_WAIT_MS, int(records.duration_ms(spec.spell)) + CAST_MARGIN_MS)
                      if channeled else GCD_WAIT_MS)
        cast_end_note = ''
        if spec.engage_after_cast:
            if not facts.cast_time_ms:
                raise ValueError(f'{spec.spell} cast_condition engage_after_cast needs a spell with a cast time')
            clear_wait = max(clear_wait, facts.cast_time_ms + CAST_MARGIN_MS)
            cast_end_note = (f' The allowed cast lasts {facts.cast_time_ms} ms, so the caster waits {clear_wait} ms '
                             f'after the allowed read, past the end of that cast, before it attacks.')
        steps = (base_steps(class_file)
                 + [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in learned]
                 + corpse_steps
                 + [measurement(combat_allowed, CASTER, 'combat')]
                 + required_aura_steps(facts)
                 + cast_condition_attempt(spec.spell, facts, 'allowed', target=spec.target)
                 + [{'action': 'cancel_aura', 'actor': CASTER, 'spell': spec.spell},
                    {'action': 'wait', 'ms': clear_wait},
                    {'action': 'attack', 'actor': CASTER, 'target': TARGET},
                    {'action': 'wait', 'ms': CAST_COMBAT_SETTLE_MS},
                    measurement(combat_blocked, CASTER, 'combat')]
                 + required_aura_steps(facts)
                 + cast_condition_attempt(spec.spell, facts, 'blocked', target=spec.target)
                 + [{'action': 'stop_attack', 'actor': CASTER}])
        scenario = {
            'schema': 1,
            'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour cast condition',
            'contract': (f'Out-of-combat and in-combat cast-attempt check of {spec.spell}\'s own "{spec.quote}" clause '
                         f'(SPELL_ATTR0_NOT_IN_COMBAT_ONLY_PEACEFUL): out of combat (combat 0) the spell is attempted '
                         f'on {spec.target}, expecting {NO_CAST_FAILURE} (no failure), then its aura is cancelled and '
                         f'the caster attacks the dummy (combat 1) and attempts {spec.spell} again, expecting refusal '
                         f'with code {spec.blocked_result} (SPELL_FAILED_AFFECTING_COMBAT). Each arm verifies its '
                         f'combat precondition and is unmeasured if combat state was not reached.' + corpse_note
                         + cast_end_note),
            'players': [player_fixture(class_file)],
            'creatures': creatures,
            'steps': steps}
        blocked_model = {'kind': 'cast_condition', 'quote': entry.quote, 'priming_void': {combat_blocked: 1}}
        allowed_model = {'kind': 'cast_condition', 'quote': entry.quote, 'priming_void': {combat_allowed: 0}}
        expectations = [
            Expectation(blocked_label, BEHAVIOUR_CAST_CONDITION, spec.spell, spec.spell, None,
                        str(spec.blocked_result), prose_rule(entry.quote, spec.spell), blocked_model),
            Expectation(allowed_label, BEHAVIOUR_CAST_CONDITION, spec.spell, spec.spell, None, str(NO_CAST_FAILURE),
                        prose_rule(entry.quote, spec.spell), allowed_model),
        ]
        return timed(scenario, waited_ms(steps)), expectations
    if spec.condition == CAST_CONDITION_NOT_IN_ARENA:
        attr4 = int(records.field('Spell', spec.spell, 'AttributesEx4') or 0)
        recovery_ms = facts.recast_ms
        if not (attr4 & NOT_IN_ARENA_OR_RATED_BATTLEGROUND
                or (recovery_ms >= ARENA_DEFAULT_RECOVERY_MS and not (attr4 & IGNORE_DEFAULT_ARENA_RESTRICTIONS))):
            raise ValueError(f'{spec.spell} cast_condition {CAST_CONDITION_NOT_IN_ARENA} needs '
                             f'SPELL_ATTR4_NOT_IN_ARENA_OR_RATED_BATTLEGROUND or a >= 10 min RecoveryTime')
        arena_allowed = cast_condition_label(spec.spell, 'arena_allowed')
        arena_blocked = cast_condition_label(spec.spell, 'arena_blocked')
        ally_arena_blocked = cast_condition_label(spec.spell, 'ally_arena_blocked')
        target_alive_allowed = cast_condition_label(spec.spell, 'target_alive_allowed')
        target_alive_blocked = cast_condition_label(spec.spell, 'target_alive_blocked')
        learned = list(dict.fromkeys((spec.spell, *spec.learn)))
        players = [player_fixture(class_file)]
        if spec.target == ALLY:
            players.append({**player_fixture(class_file), 'id': ALLY})
        players.append({**player_fixture(class_file), 'id': WAR_GAMES_RIVAL})
        creatures = [creature_fixture(class_file),
                     {'id': WAR_GAMES_TERI, 'owner': CASTER, 'entry': WAR_GAMES_TERI_ENTRY, 'distance': 2,
                      'faction': 35}]
        allowed_pre = ([{'action': 'die', 'actor': ALLY}] if spec.dead_target else []) + [
            measurement(arena_allowed, CASTER, 'in_arena')]
        if spec.dead_target:
            allowed_pre.append(measurement(target_alive_allowed, ALLY, 'alive'))
        revive_steps = (resurrect_response('accept the resurrection before entering the arena') if spec.dead_target
                        else [{'action': 'cancel_aura', 'actor': CASTER, 'spell': spec.spell},
                              {'action': 'wait', 'ms': GCD_WAIT_MS}])
        enter_arena = (([{'action': 'group', 'actor': CASTER, 'target': ALLY}] if spec.target == ALLY else [])
                       + [{'action': 'gossip_hello', 'actor': CASTER, 'target': WAR_GAMES_TERI},
                          {'action': 'gossip_select', 'actor': CASTER, 'option': WAR_GAMES_NAGRAND_OPTION,
                           'code_actor': WAR_GAMES_RIVAL},
                          {'action': 'assert', 'label': 'rival sees the wargame challenge',
                           'actor': WAR_GAMES_RIVAL, 'metric': 'gossip_options', 'equals': 2,
                           'within_ms': WAR_GAMES_CHALLENGE_WITHIN_MS},
                          {'action': 'gossip_select', 'actor': WAR_GAMES_RIVAL, 'option': WAR_GAMES_ACCEPT_OPTION},
                          {'action': 'assert', 'label': 'caster enters the arena', 'actor': CASTER,
                           'metric': 'in_arena', 'equals': 1, 'within_ms': WAR_GAMES_ENTER_WITHIN_MS}]
                       + ([{'action': 'assert', 'label': 'ally enters the arena', 'actor': ALLY,
                            'metric': 'in_arena', 'equals': 1, 'within_ms': WAR_GAMES_ENTER_WITHIN_MS}]
                          if spec.target == ALLY else []))
        blocked_pre = ([{'action': 'die', 'actor': ALLY}] if spec.dead_target else []) + [
            measurement(arena_blocked, CASTER, 'in_arena')]
        if spec.target == ALLY:
            blocked_pre.append(measurement(ally_arena_blocked, ALLY, 'in_arena'))
        if spec.dead_target:
            blocked_pre.append(measurement(target_alive_blocked, ALLY, 'alive'))
        steps = (base_steps(class_file)
                 + [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in learned]
                 + allowed_pre
                 + required_aura_steps(facts)
                 + cast_condition_attempt(spec.spell, facts, 'allowed', target=spec.target,
                                          wait_ms=facts.cast_time_ms + CAST_GATE_WAIT_MS)
                 + revive_steps
                 + enter_arena
                 + blocked_pre
                 + required_aura_steps(facts)
                 + cast_condition_attempt(spec.spell, facts, 'blocked', target=spec.target))
        allowed_void = {arena_allowed: 0, **({target_alive_allowed: 0} if spec.dead_target else {})}
        blocked_void = {arena_blocked: 1,
                        **({ally_arena_blocked: 1} if spec.target == ALLY else {}),
                        **({target_alive_blocked: 0} if spec.dead_target else {})}
        target_note = ' on a dead ally' if spec.dead_target else f' on {spec.target}'
        scenario = {
            'schema': 1,
            'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour cast condition',
            'contract': (f'Outside-arena and inside-arena cast-attempt check of {spec.spell}\'s own "{spec.quote}" '
                         f'clause (Spell::CheckCast SPELL_FAILED_NOT_IN_ARENA {spec.blocked_result}): outside an '
                         f'arena (in_arena 0) the spell is attempted{target_note}, expecting {NO_CAST_FAILURE} (no '
                         f'failure), then Teri Glozilk ({WAR_GAMES_TERI_ENTRY}) sends the caster'
                         f'{" and grouped ally" if spec.target == ALLY else ""} into a private Nagrand Arena War Game '
                         f'against a consenting rival (in_arena 1) and the same cast is attempted{target_note}, '
                         f'expecting refusal with code {spec.blocked_result} (SPELL_FAILED_NOT_IN_ARENA). Each arm '
                         f'verifies its arena and target preconditions and is unmeasured if they did not hold.'),
            'players': players,
            'creatures': creatures,
            'steps': steps}
        blocked_model = {'kind': 'cast_condition', 'quote': entry.quote, 'priming_void': blocked_void}
        allowed_model = {'kind': 'cast_condition', 'quote': entry.quote, 'priming_void': allowed_void}
        expectations = [
            Expectation(blocked_label, BEHAVIOUR_CAST_CONDITION, spec.spell, spec.spell, None,
                        str(spec.blocked_result), prose_rule(entry.quote, spec.spell), blocked_model),
            Expectation(allowed_label, BEHAVIOUR_CAST_CONDITION, spec.spell, spec.spell, None, str(NO_CAST_FAILURE),
                        prose_rule(entry.quote, spec.spell), allowed_model),
        ]
        return timed(scenario, waited_ms(steps) + WAR_GAMES_ENTER_WITHIN_MS), expectations
    if spec.condition == CAST_CONDITION_OUTDOORS:
        setup_blocked = [{'action': 'teleport', 'actor': CASTER, **INDOOR_LOCATION},
                         {'action': 'wait', 'ms': 2000}]
        setup_allowed = [{'action': 'teleport', 'actor': CASTER, **OUTDOOR_LOCATION},
                         {'action': 'wait', 'ms': 2000}]
        mechanism = (f'Location pair reused from the existing indoor/outdoor fixture already verified in '
                    f'scenarios/reaper-ghost-form-indoor-corpse-reclaim-6437.json: Firebrew Inn indoor at '
                    f'map {INDOOR_LOCATION["map"]} ({INDOOR_LOCATION["x"]}, {INDOOR_LOCATION["y"]}, '
                    f'{INDOOR_LOCATION["z"]}), open-world outdoor at ({OUTDOOR_LOCATION["x"]}, '
                    f'{OUTDOOR_LOCATION["y"]}, {OUTDOOR_LOCATION["z"]}).')
    elif spec.condition == CAST_CONDITION_AVOIDED:
        setup_blocked = [{'action': 'set_health', 'actor': CASTER, 'value': STRIKER_HEALTH, 'maximum': STRIKER_HEALTH},
                         {'action': 'set_aura', 'actor': CASTER, 'target': AVOIDING_ATTACKER,
                          'caster': AVOIDING_ATTACKER, 'spell': AVOIDING_ROOT, 'stacks': 1}]
        setup_allowed = avoided_setup(spec.spell)
        mechanism = (f'An aggressive, rooted attacker (creature {TAKEN_HIT_STRIKER_ENTRY}, Self Root Forever '
                     f'{AVOIDING_ROOT}) stands 3 yd in front of the caster. Blocked: no attack has been avoided yet. '
                     f'Allowed: with Evasion {AVOIDING_DODGE} on the caster, the caster engages the attacker with one '
                     f'swing interval and stops, then takes its swings for {AVOIDING_SWINGS_MS} ms; the dodges are '
                     f'read.')
    else:
        setup_blocked = [{'action': 'set_aura', 'actor': CASTER, 'spell': GENERIC_GROUND_MOUNT_SPELL, 'stacks': 0}]
        setup_allowed = [{'action': 'set_aura', 'actor': CASTER, 'spell': GENERIC_GROUND_MOUNT_SPELL, 'stacks': 1}]
        mechanism = (f'Mounted state is set directly via a fixture aura of {GENERIC_GROUND_MOUNT_SPELL} (Brown '
                    f'Horse, Spell.dbc EffectApplyAuraName[0] SPELL_AURA_MOUNTED), independent of any class '
                    f'mount ability.')
    steps = (base_steps(class_file)
            + [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in (spec.spell, *spec.learn)]
            + setup_blocked
            + cast_condition_attempt(spec.spell, facts, 'blocked')
            + setup_allowed
            + cast_condition_attempt(spec.spell, facts, 'allowed'))
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour cast condition',
        'contract': f'No-combat cast-attempt check of {spec.spell}\'s own "{spec.quote}" clause: the spell is '
                    f'attempted once with the {spec.condition} condition unmet, expecting refusal with code '
                    f'{spec.blocked_result}, then once with it met, expecting {NO_CAST_FAILURE} (no failure). '
                    + mechanism,
        'players': [player_fixture(class_file)],
        'creatures': [creature_fixture(class_file)],
        'steps': steps}
    if spec.condition == CAST_CONDITION_AVOIDED:
        scenario['creatures'].append({'id': AVOIDING_ATTACKER, 'owner': CASTER, 'entry': TAKEN_HIT_STRIKER_ENTRY,
                                      'level': class_file['level'], 'health': STRIKER_HEALTH,
                                      'distance': STRIKER_DISTANCE, 'reaction': 2, 'stationary': True})
    model = {'kind': 'cast_condition', 'quote': entry.quote}
    expectations = [
        Expectation(blocked_label, BEHAVIOUR_CAST_CONDITION, spec.spell, spec.spell, None,
                   str(spec.blocked_result), prose_rule(entry.quote, spec.spell), model),
        Expectation(allowed_label, BEHAVIOUR_CAST_CONDITION, spec.spell, spec.spell, None, str(NO_CAST_FAILURE),
                   prose_rule(entry.quote, spec.spell), model),
    ]
    return scenario, expectations


def cast_condition_spec(entry: dict) -> CastConditionSpec:
    condition = entry['condition']
    default_blocked = (SPELL_FAILED_AFFECTING_COMBAT if condition == CAST_CONDITION_OUT_OF_COMBAT
                       else SPELL_FAILED_NOT_IN_ARENA if condition == CAST_CONDITION_NOT_IN_ARENA else None)
    blocked_result = entry.get('blocked_result', default_blocked)
    if condition == CAST_CONDITION_OUT_OF_COMBAT and blocked_result != SPELL_FAILED_AFFECTING_COMBAT:
        raise ValueError(f'{entry["spell"]} cast_condition {CAST_CONDITION_OUT_OF_COMBAT} expects '
                         f'blocked_result {SPELL_FAILED_AFFECTING_COMBAT}, not {blocked_result!r}')
    if condition == CAST_CONDITION_NOT_IN_ARENA and blocked_result != SPELL_FAILED_NOT_IN_ARENA:
        raise ValueError(f'{entry["spell"]} cast_condition {CAST_CONDITION_NOT_IN_ARENA} expects '
                         f'blocked_result {SPELL_FAILED_NOT_IN_ARENA}, not {blocked_result!r}')
    if blocked_result is None:
        raise KeyError('blocked_result')
    target = entry.get('target', CASTER)
    allowed_targets = (CASTER, ALLY) if condition == CAST_CONDITION_NOT_IN_ARENA else (CASTER, TARGET)
    if target not in allowed_targets:
        raise ValueError(f'{entry["spell"]} cast_condition target must be in {allowed_targets!r}, not {target!r}')
    if target != CASTER and condition not in (CAST_CONDITION_OUT_OF_COMBAT, CAST_CONDITION_NOT_IN_ARENA):
        raise ValueError(f'{entry["spell"]} cast_condition target {target!r} is only supported for '
                         f'{CAST_CONDITION_OUT_OF_COMBAT} or {CAST_CONDITION_NOT_IN_ARENA}')
    corpse = entry.get('corpse')
    if corpse is not None:
        if condition != CAST_CONDITION_OUT_OF_COMBAT:
            raise ValueError(f'{entry["spell"]} cast_condition corpse is only supported for '
                             f'{CAST_CONDITION_OUT_OF_COMBAT}')
        corpse = cast_condition_corpse(corpse)
    raw_dead_target = entry.get('dead_target', False)
    if not isinstance(raw_dead_target, bool):
        raise ValueError(f'{entry["spell"]} cast_condition dead_target must be a boolean, not {raw_dead_target!r}')
    if raw_dead_target and (condition != CAST_CONDITION_NOT_IN_ARENA or target != ALLY):
        raise ValueError(f'{entry["spell"]} cast_condition dead_target requires condition '
                         f'{CAST_CONDITION_NOT_IN_ARENA} and target {ALLY!r}')
    engage_after_cast = entry.get('engage_after_cast', False)
    if not isinstance(engage_after_cast, bool):
        raise ValueError(f'{entry["spell"]} cast_condition engage_after_cast must be a boolean, not '
                         f'{engage_after_cast!r}')
    if engage_after_cast and condition != CAST_CONDITION_OUT_OF_COMBAT:
        raise ValueError(f'{entry["spell"]} cast_condition engage_after_cast is only supported for '
                         f'{CAST_CONDITION_OUT_OF_COMBAT}')
    return CastConditionSpec(entry['spell'], entry['name'], entry['quote'], condition,
                             blocked_result, tuple(entry.get('learn', ())), target, corpse, raw_dead_target,
                             engage_after_cast)


CAST_COMBAT_SETTLE_MS = CAST_MARGIN_MS


CAST_COMBAT_RESURRECT_RESPONSE_OPCODE = 348
CAST_COMBAT_RESURRECT_SETTLE_MS = 1000


@dataclass(frozen=True)
class CastCombatSpec:
    spell: int
    name: str
    quote: str
    cast_spell: int = 0
    resurrect: bool = False
    label_suffix: str = ''
    resurrect_amounts: bool = False

    def __post_init__(self):
        if not self.cast_spell:
            object.__setattr__(self, 'cast_spell', self.spell)
        if self.resurrect_amounts and not self.resurrect:
            raise ValueError(f'{self.spell} cast_combat reads the resurrection amounts of a resurrection only')


def cast_combat_label(spell: int, metric: str, suffix: str = '') -> str:
    return f'{spell} cast_combat {suffix} {metric}' if suffix else f'{spell} cast_combat {metric}'


def resurrect_response(label: str) -> list[dict]:
    return [{'action': 'client_packet', 'label': label, 'actor': ALLY, 'opcode': CAST_COMBAT_RESURRECT_RESPONSE_OPCODE,
             'fields': [{'actor_guid': CASTER}, {'u8': 1}], 'consumed': False},
            {'action': 'wait', 'ms': CAST_COMBAT_RESURRECT_SETTLE_MS}]


def cast_combat_scenario(class_file: dict, spec: CastCombatSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'cast_combat', spec.quote, NO_CAST_FAILURE)
    facts = facts_of(records, spec.cast_spell)
    combat_label = cast_combat_label(spec.spell, 'combat', spec.label_suffix)
    cast_label = cast_combat_label(spec.spell, 'cast_failure', spec.label_suffix)
    alive_before = cast_combat_label(spec.spell, 'alive before', spec.label_suffix)
    alive_after = cast_combat_label(spec.spell, 'alive after', spec.label_suffix)
    control = (resurrect_response('accept with no resurrection offered')
               + [measurement(alive_before, ALLY, 'alive')]) if spec.resurrect else []
    revival = (resurrect_response('accept the resurrection')
               + [measurement(alive_after, ALLY, 'alive')]) if spec.resurrect else []
    health_after = cast_combat_label(spec.spell, 'health after', spec.label_suffix)
    mana_after = cast_combat_label(spec.spell, 'mana after', spec.label_suffix)
    if spec.resurrect_amounts:
        revival += [measurement(health_after, ALLY, 'health'), measurement(mana_after, ALLY, 'power', power=0)]
    steps = (base_steps(class_file)
            + [{'action': 'learn', 'actor': CASTER, 'spell': spec.cast_spell},
               {'action': 'die', 'actor': ALLY}]
            + control
            + [
               {'action': 'attack', 'actor': CASTER, 'target': TARGET},
               {'action': 'wait', 'ms': CAST_COMBAT_SETTLE_MS},
               measurement(combat_label, CASTER, 'combat'),
               {'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.cast_spell}]
            + cast_gate_power_step(facts)
            + required_aura_steps(facts)
            + reagent_steps(records, spec.cast_spell)
            + [{'action': 'cast', 'actor': CASTER, 'spell': spec.cast_spell, 'target': ALLY},
               {'action': 'wait', 'ms': facts.cast_time_ms + CAST_GATE_WAIT_MS},
               measurement(cast_label, CASTER, 'cast_failure', spell=spec.cast_spell),
               {'action': 'stop_attack', 'actor': CASTER}]
            + revival)
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour cast combat',
        'contract': f'Combat-attempt check: the caster attacks a dummy fixture to enter real combat '
                    f'(Unit::IsInCombat(), the "combat" metric), then attempts {spec.spell} at a dead ally '
                    f'({spec.spell}\'s only effect is SPELL_EFFECT_RESURRECT, the same dead-ally fixture shape '
                    f'proven by the generic rank scenario\'s own targets_resurrect() path) while still fighting '
                    f'the dummy; cast_failure must read {NO_CAST_FAILURE} (no refusal), proving the '
                    f'"{spec.quote}" clause.'
                    + (f' The dead ally sends the resurrection response before the cast (the control: it stays '
                       f'dead) and after it (it must be alive), the stock CMSG_RESURRECT_RESPONSE '
                       f'{CAST_COMBAT_RESURRECT_RESPONSE_OPCODE}.' if spec.resurrect else ''),
        'players': [player_fixture(class_file), {**player_fixture(class_file), 'id': ALLY,
                                                 **({'allow_regeneration': False} if spec.resurrect_amounts else {})}],
        'creatures': [creature_fixture(class_file)],
        'steps': steps}
    model = {'kind': 'cast_combat', 'quote': entry.quote}
    expectations = [
        Expectation(combat_label, BEHAVIOUR_CAST_COMBAT, spec.spell, spec.spell, None, '1',
                   prose_rule(entry.quote, spec.spell), dict(model)),
        Expectation(cast_label, BEHAVIOUR_CAST_COMBAT, spec.spell, spec.spell, None, str(NO_CAST_FAILURE),
                   prose_rule(entry.quote, spec.spell), dict(model)),
    ]
    if spec.resurrect:
        expectations += [
            Expectation(alive_before, BEHAVIOUR_CAST_COMBAT, spec.spell, spec.cast_spell, None, str(STATE_ABSENT),
                        prose_rule(entry.quote, spec.spell), {**model, 'reading': 'alive', 'arm': 'control'}),
            Expectation(alive_after, BEHAVIOUR_CAST_COMBAT, spec.spell, spec.cast_spell, None, str(STATE_PRESENT),
                        prose_rule(entry.quote, spec.spell), {**model, 'reading': 'alive', 'arm': 'cast'})]
    if spec.resurrect_amounts:
        resurrect_effects = [(index, int(records.field('Spell', spec.cast_spell, f'Effect[{index}]') or 0))
                             for index in range(3)
                             if records.field('Spell', spec.cast_spell, f'Effect[{index}]') in RESURRECT_EFFECTS]
        if not resurrect_effects:
            raise ValueError(f'{spec.spell} cast_combat resurrect_amounts requires a resurrection effect')
        effect, effect_type = resurrect_effects[0]
        if effect_type != 113:
            raise ValueError(f'{spec.spell} cast_combat resurrect_amounts only supports flat SPELL_EFFECT_RESURRECT_NEW '
                             f'(113), got Effect[{effect}]={effect_type}')
        health = (int(records.field('Spell', spec.cast_spell, f'EffectBasePoints[{effect}]'))
                  + int(records.field('Spell', spec.cast_spell, f'EffectDieSides[{effect}]') or 0))
        mana = int(records.field('Spell', spec.cast_spell, f'EffectMiscValue[{effect}]'))
        scenario['contract'] += (f' After the accept the ally\'s health and mana are read (regeneration off for the '
                                 f'ally): {health} and {mana}, the effect\'s BasePoints + DieSides and MiscValue.')
        expectations += [
            Expectation(health_after, BEHAVIOUR_CAST_COMBAT, spec.spell, spec.cast_spell, None, str(health),
                        prose_rule(entry.quote, spec.spell), {**model, 'reading': 'health', 'arm': 'cast'}),
            Expectation(mana_after, BEHAVIOUR_CAST_COMBAT, spec.spell, spec.cast_spell, None, str(mana),
                        prose_rule(entry.quote, spec.spell), {**model, 'reading': 'mana', 'arm': 'cast'})]
    return scenario, expectations


def cast_combat_spec(entry: dict) -> CastCombatSpec:
    return CastCombatSpec(entry['spell'], entry['name'], entry['quote'], int(entry.get('cast_spell', 0)),
                          bool(entry.get('resurrect', False)), entry.get('label_suffix', ''),
                          bool(entry.get('resurrect_amounts', False)))


STATE_PRESENT = 1
STATE_ABSENT = 0
RESURRECT_EFFECTS = frozenset({18, 113})


@dataclass(frozen=True)
class CastStateSpec:
    spell: int
    name: str
    quote: str
    state_aura: int
    control_spell: int
    blocked_result: int | None
    kept: bool = False
    learn: tuple[int, ...] = ()


def cast_state_learn_steps(spec: CastStateSpec) -> tuple[list[dict], str]:
    steps = [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in spec.learn]
    contract = f' Precondition spells {list(spec.learn)} are learned first.' if spec.learn else ''
    return steps, contract


ALLOW_WHILE_STEALTHED_ATTRIBUTE_EX = 0x20
STEALTH_STATE_AURAS = frozenset({16, 36})


def own_state_source(records: Records, spell: int, state_aura: int, seen: frozenset = frozenset()) -> str | None:
    if spell == state_aura:
        return f'{spell} is {state_aura} itself'
    for effect in range(3):
        aura = records.field('Spell', spell, f'EffectApplyAuraName[{effect}]')
        if aura in STEALTH_STATE_AURAS:
            return f'{spell} effect {effect} applies aura {aura}'
        triggered = records.field('Spell', spell, f'EffectTriggerSpell[{effect}]')
        if (records.field('Spell', spell, f'Effect[{effect}]') in STAT_GAIN_TRIGGER_EFFECTS and triggered
                and triggered not in seen):
            found = own_state_source(records, triggered, state_aura, seen | {spell})
            if found:
                return f'{spell} effect {effect} triggers {triggered}: {found}'
    return None


def cast_state_label(spell: int, moment: str) -> str:
    return f'{spell} cast_state {moment}'


def self_cast_attempt(spell: int, facts, label: str) -> list[dict]:
    return ([{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spell}] + cast_gate_power_step(facts)
            + [{'action': 'cast', 'actor': CASTER, 'spell': spell, 'target': CASTER},
               {'action': 'wait', 'ms': CAST_GATE_WAIT_MS},
               measurement(label, CASTER, 'cast_failure', spell=spell)])


def cast_state_kept_scenario(class_file: dict, spec: CastStateSpec, records: Records,
                              entry) -> tuple[dict, list[Expectation]]:
    if records.field('Spell', spec.control_spell, 'AttributesEx') & ALLOW_WHILE_STEALTHED_ATTRIBUTE_EX:
        raise ValueError(f'{spec.spell} cast_state kept control {spec.control_spell} carries '
                         f'SPELL_ATTR1_ALLOW_WHILE_STEALTHED, so its cast cannot remove {spec.state_aura}')
    own = own_state_source(records, spec.spell, spec.state_aura)
    if own:
        raise ValueError(f'{spec.spell} cast_state kept reads {spec.state_aura} after the spell\'s own cast, but '
                         f'{own}, so the state would read present without being kept')
    labels = {moment: cast_state_label(spec.spell, moment)
              for moment in ('control', 'control_state', 'allowed', 'kept')}
    learns, learn_contract = cast_state_learn_steps(spec)
    state = {'action': 'set_aura', 'actor': CASTER, 'spell': spec.state_aura, 'stacks': 1}
    steps = (base_steps(class_file) + learns
             + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell},
                {'action': 'learn', 'actor': CASTER, 'spell': spec.control_spell}, state]
             + self_cast_attempt(spec.control_spell, facts_of(records, spec.control_spell), labels['control'])
             + [measurement(labels['control_state'], CASTER, 'aura', spell=spec.state_aura),
                {'action': 'wait', 'label': f'{spec.spell} cast_state global cooldown', 'ms': CAST_STATE_GCD_MS},
                state]
             + self_cast_attempt(spec.spell, facts_of(records, spec.spell), labels['allowed'])
             + [measurement(labels['kept'], CASTER, 'aura', spell=spec.state_aura)])
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour cast state kept',
        'contract': f'The caster holds its own {spec.state_aura}; the control spell {spec.control_spell}, without '
                    f'SPELL_ATTR1_ALLOW_WHILE_STEALTHED, is cast on the caster and must go through '
                    f'({NO_CAST_FAILURE}) and remove {spec.state_aura} (Spell::prepare removes the '
                    f'AURA_INTERRUPT_FLAG_CAST auras of a spell that breaks stealth); {spec.state_aura} is set '
                    f'again, then {spec.spell} is cast on the caster and must go through and leave {spec.state_aura} '
                    f'present, proving the "{spec.quote}" clause as a cast that keeps the state.' + learn_contract,
        'players': [player_fixture(class_file)],
        'steps': steps}
    model = {'kind': 'cast_state', 'quote': entry.quote, 'kept': True}
    rule = prose_rule(entry.quote, spec.spell)
    expected = {'control': (spec.control_spell, NO_CAST_FAILURE), 'control_state': (spec.state_aura, STATE_ABSENT),
                'allowed': (spec.spell, NO_CAST_FAILURE), 'kept': (spec.state_aura, STATE_PRESENT)}
    return scenario, [Expectation(labels[moment], BEHAVIOUR_CAST_CONDITION, spec.spell, rank, None, str(value),
                                  rule, dict(model)) for moment, (rank, value) in expected.items()]


def cast_state_scenario(class_file: dict, spec: CastStateSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'cast_state', spec.quote, NO_CAST_FAILURE)
    if spec.kept:
        return cast_state_kept_scenario(class_file, spec, records, entry)
    control_label = cast_state_label(spec.spell, 'control')
    state_label = cast_state_label(spec.spell, 'state')
    allowed_label = cast_state_label(spec.spell, 'allowed')
    learns, learn_contract = cast_state_learn_steps(spec)
    steps = (base_steps(class_file) + learns
             + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell},
                {'action': 'learn', 'actor': CASTER, 'spell': spec.control_spell},
                {'action': 'set_aura', 'actor': CASTER, 'caster': TARGET, 'spell': spec.state_aura, 'stacks': 1}]
             + self_cast_attempt(spec.control_spell, facts_of(records, spec.control_spell), control_label)
             + [measurement(state_label, CASTER, 'aura', spell=spec.state_aura)]
             + self_cast_attempt(spec.spell, facts_of(records, spec.spell), allowed_label))
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour cast state',
        'contract': f'The dummy applies {spec.state_aura} to the caster; the control spell {spec.control_spell} is '
                    f'attempted on the caster and must be refused with code {spec.blocked_result}, '
                    f'{spec.state_aura} must still be present, then {spec.spell} is attempted on the caster and '
                    f'must go through ({NO_CAST_FAILURE}), proving the "{spec.quote}" clause.' + learn_contract,
        'players': [player_fixture(class_file)],
        'creatures': [creature_fixture(class_file)],
        'steps': steps}
    model = {'kind': 'cast_state', 'quote': entry.quote}
    rule = prose_rule(entry.quote, spec.spell)
    expectations = [
        Expectation(control_label, BEHAVIOUR_CAST_CONDITION, spec.spell, spec.control_spell, None,
                    str(spec.blocked_result), rule, dict(model)),
        Expectation(state_label, BEHAVIOUR_CAST_CONDITION, spec.spell, spec.state_aura, None, str(STATE_PRESENT),
                    rule, dict(model)),
        Expectation(allowed_label, BEHAVIOUR_CAST_CONDITION, spec.spell, spec.spell, None, str(NO_CAST_FAILURE),
                    rule, dict(model)),
    ]
    return scenario, expectations


CAST_STATE_GCD_MS = 1600


def cast_state_spec(entry: dict) -> CastStateSpec:
    kept = entry.get('kept', False)
    if not isinstance(kept, bool) or kept == ('blocked_result' in entry):
        raise ValueError(f'{entry["spell"]} cast_state takes a blocked_result for a refused control, or kept: true '
                         f'for a control that removes the state, never both')
    raw_learn = entry.get('learn')
    if raw_learn is None:
        learn = ()
    else:
        if (not isinstance(raw_learn, list) or not raw_learn
                or any(type(spell) is not int or spell <= 0 for spell in raw_learn)
                or len(set(raw_learn)) != len(raw_learn)):
            raise ValueError(f'{entry["spell"]} cast_state learn must be a non-empty list of distinct positive spell '
                             f'ids, not {raw_learn!r}')
        learn = tuple(raw_learn)
    return CastStateSpec(entry['spell'], entry['name'], entry['quote'], entry['state_aura'], entry['control_spell'],
                         entry.get('blocked_result'), kept, learn)


SPELL_FAILED_CASTER_AURASTATE = 22
SPELL_AURA_MOUNTED = 78
MOUNT_BLOCK_SETTLE_MS = 2000
MOUNT_BLOCK_MOMENTS = ('blocked', 'unmounted', 'allowed', 'mounted', 'held', 'dismounted')
MOUNT_BLOCK_EXPECTED = {'blocked': SPELL_FAILED_CASTER_AURASTATE, 'unmounted': STATE_ABSENT,
                        'allowed': NO_CAST_FAILURE, 'mounted': STATE_PRESENT, 'held': STATE_PRESENT,
                        'dismounted': STATE_ABSENT}


@dataclass(frozen=True)
class MountBlockSpec:
    spell: int
    name: str
    quote: str
    mount_spell: int = GENERIC_GROUND_MOUNT_SPELL
    aura_spell: int | None = None
    blocked_result: int = SPELL_FAILED_CASTER_AURASTATE


def mount_block_label(spec: MountBlockSpec, moment: str) -> str:
    return f'{spec.spell} mount_block {spec.mount_spell} {moment}'


def mount_block_scenario(class_file: dict, spec: MountBlockSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'mount_block', spec.quote, NO_CAST_FAILURE)
    mount = facts_of(records, spec.mount_spell)
    if SPELL_AURA_MOUNTED not in mount.aura_names:
        raise ValueError(f'{spec.spell} mount_block mount {spec.mount_spell} applies no SPELL_AURA_MOUNTED')

    def label(moment: str) -> str:
        return mount_block_label(spec, moment)

    aura = spec.spell if spec.aura_spell is None else spec.aura_spell
    brand = {'action': 'set_aura', 'actor': CASTER, 'spell': aura}
    mounted_read_ms = mount.cast_time_ms + CAST_GATE_WAIT_MS
    steps = (base_steps(class_file)
             + [{'action': 'teleport', 'actor': CASTER, **OUTDOOR_LOCATION},
                {'action': 'wait', 'ms': MOUNT_BLOCK_SETTLE_MS},
                {'action': 'learn', 'actor': CASTER, 'spell': spec.mount_spell},
                {**brand, 'stacks': 1}]
             + self_cast_attempt(spec.mount_spell, mount, label('blocked'))
             + [{'action': 'wait', 'ms': mounted_read_ms},
                measurement(label('unmounted'), CASTER, 'aura', spell=spec.mount_spell),
                {**brand, 'stacks': 0}]
             + self_cast_attempt(spec.mount_spell, mount, label('allowed'))
             + [{'action': 'wait', 'ms': mounted_read_ms},
                measurement(label('mounted'), CASTER, 'aura', spell=spec.mount_spell),
                {'action': 'wait', 'ms': CAST_GATE_WAIT_MS},
                measurement(label('held'), CASTER, 'aura', spell=spec.mount_spell),
                {**brand, 'stacks': 1},
                {'action': 'wait', 'ms': CAST_GATE_WAIT_MS},
                measurement(label('dismounted'), CASTER, 'aura', spell=spec.mount_spell)])
    contract = (f'Outdoors, the caster holds {aura} (set by itself, so its apply hooks run) and casts the '
                f'mount {spec.mount_spell}: refused with code {spec.blocked_result} and not mounted. '
                f'Without {aura} the same cast goes through ({NO_CAST_FAILURE}) and mounts (the control). '
                f'The mount holds over the same wait without {aura}; then {aura} is set again on '
                f'the mounted caster, which must lose the mount, proving the '
                f'"{spec.quote}" clause.')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour mount block',
        'contract': contract,
        'players': [player_fixture(class_file)],
        'steps': steps}
    model = {'kind': 'mount_block', 'quote': entry.quote}
    rule = prose_rule(entry.quote, spec.spell)
    expected = {**MOUNT_BLOCK_EXPECTED, 'blocked': spec.blocked_result}
    expectations = [Expectation(label(moment), BEHAVIOUR_CAST_CONDITION, spec.spell, spec.mount_spell, None,
                                str(expected[moment]), rule, dict(model))
                    for moment in MOUNT_BLOCK_MOMENTS]
    return scenario, expectations


SPELL_CAST_OK = 255


def mount_block_spec(entry: dict) -> MountBlockSpec:
    if 'blocked_result' in entry and 'blocked_code' in entry:
        raise ValueError(f'{entry["spell"]} mount_block states blocked_result or blocked_code, not both')
    key = 'blocked_code' if 'blocked_code' in entry else 'blocked_result'
    blocked = entry.get(key, SPELL_FAILED_CASTER_AURASTATE)
    if isinstance(blocked, bool) or not isinstance(blocked, int) or blocked <= 0 or blocked == SPELL_CAST_OK:
        raise ValueError(f'{entry["spell"]} mount_block {key} is a positive SpellCastResult code other than '
                         f'SPELL_CAST_OK {SPELL_CAST_OK}, not {blocked!r}')
    return MountBlockSpec(entry['spell'], entry['name'], entry['quote'],
                          int(entry.get('mount_spell', GENERIC_GROUND_MOUNT_SPELL)),
                          None if entry.get('aura_spell') is None else int(entry['aura_spell']), blocked)


FLEE_BLOCK_ENGAGE_MS = 1000
FLEE_BLOCK_HEALTH = 1000000
FLEE_BLOCK_REACTION_DEFENSIVE = 1
FLEE_BLOCK_BRANDED = 'flee_branded'
FLEE_BLOCK_CONTROL = 'flee_control'


@dataclass(frozen=True)
class FleeBlockSpec:
    spell: int
    name: str
    quote: str
    creature_entry: int
    flee_health_pct: int
    reads: int
    read_interval_ms: int
    aura_spell: int | None = None


def flee_block_label(spec: FleeBlockSpec, moment: str) -> str:
    return f'{spec.spell} flee_block {spec.creature_entry} {moment}'


def flee_block_scenario(class_file: dict, spec: FleeBlockSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'flee_block', spec.quote, STATE_ABSENT)
    if not 1 <= spec.flee_health_pct <= 99 or spec.reads < 1 or spec.read_interval_ms < 1:
        raise ValueError(f'{spec.spell} flee_block needs flee_health_pct 1..99, reads and read_interval_ms above 0')

    def label(moment: str) -> str:
        return flee_block_label(spec, moment)

    def provoked(creature: str, arm: str) -> list[dict]:
        reads = []
        for read in range(1, spec.reads + 1):
            reads += [{'action': 'wait', 'ms': spec.read_interval_ms},
                      measurement(label(f'{arm} read {read}'), creature, 'moving')]
        return ([{'action': 'attack', 'actor': CASTER, 'target': creature},
                 {'action': 'wait', 'label': f'{arm} engage', 'ms': FLEE_BLOCK_ENGAGE_MS},
                 {'action': 'stop_attack', 'actor': CASTER},
                 {'action': 'set_health_pct', 'actor': CASTER, 'target': creature, 'pct': spec.flee_health_pct}]
                + reads)

    def read_labels(arm: str) -> list[str]:
        return [label(f'{arm} read {read}') for read in range(1, spec.reads + 1)]

    aura = spec.spell if spec.aura_spell is None else spec.aura_spell
    brand = facts_of(records, spec.spell)
    creatures = [{'id': creature, 'owner': CASTER, 'entry': spec.creature_entry, 'level': class_file['level'],
                  'health': FLEE_BLOCK_HEALTH, 'reaction': FLEE_BLOCK_REACTION_DEFENSIVE}
                 for creature in (FLEE_BLOCK_BRANDED, FLEE_BLOCK_CONTROL)]
    steps = (base_steps(class_file)
             + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell},
                {'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.spell}]
             + cast_gate_power_step(brand) + required_aura_steps(brand)
             + [{'action': 'cast', 'actor': CASTER, 'spell': spec.spell, 'target': FLEE_BLOCK_BRANDED},
                {'action': 'wait', 'ms': CAST_GATE_WAIT_MS},
                measurement(label('cast'), CASTER, 'cast_failure', spell=spec.spell),
                measurement(label('branded'), FLEE_BLOCK_BRANDED, 'aura', spell=aura)]
             + provoked(FLEE_BLOCK_BRANDED, 'branded')
             + [measurement(label('held'), FLEE_BLOCK_BRANDED, 'aura', spell=aura)]
             + provoked(FLEE_BLOCK_CONTROL, 'control'))
    aura_note = '' if spec.aura_spell is None else f' (aura {aura})'
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour flee block',
        'contract': f'Two defensive {spec.creature_entry} creatures, whose SmartAI flees for assistance at low '
                    f'health, stand by the caster. The caster casts {spec.spell} at the first (cast and aura{aura_note} read), '
                    f'attacks it for {FLEE_BLOCK_ENGAGE_MS} ms so it fights back, stops, and brings it to '
                    f'{spec.flee_health_pct}% health; its movement is read {spec.reads} times '
                    f'{spec.read_interval_ms} ms apart and must never read moving, and the brand must still be up '
                    f'after the reads. The second creature, without the brand, goes through the same steps and must '
                    f'read moving at least once (the control), proving the "{spec.quote}" clause.',
        'players': [player_fixture(class_file)],
        'creatures': creatures,
        'steps': steps}
    model = {'kind': 'flee_block', 'quote': entry.quote}
    rule = prose_rule(entry.quote, spec.spell)
    expectations = [
        Expectation(label('cast'), BEHAVIOUR_CAST_CONDITION, spec.spell, spec.spell, None, str(NO_CAST_FAILURE),
                    rule, dict(model)),
        Expectation(label('branded'), BEHAVIOUR_CAST_CONDITION, spec.spell, aura, None, str(STATE_PRESENT),
                    rule, dict(model)),
        Expectation(label('blocked'), BEHAVIOUR_CAST_CONDITION, spec.spell, spec.creature_entry, None,
                    str(STATE_ABSENT), rule, {**model, 'sum_labels': read_labels('branded')}),
        Expectation(label('held'), BEHAVIOUR_CAST_CONDITION, spec.spell, aura, None, str(STATE_PRESENT),
                    rule, dict(model)),
        Expectation(label('control'), BEHAVIOUR_CAST_CONDITION, spec.spell, spec.creature_entry, None,
                    str(STATE_PRESENT), rule, {**model, 'sum_labels': read_labels('control'), 'at_least': True})]
    return scenario, expectations


def flee_block_spec(entry: dict) -> FleeBlockSpec:
    return FleeBlockSpec(entry['spell'], entry['name'], entry['quote'], int(entry['creature_entry']),
                         int(entry['flee_health_pct']), int(entry['reads']), int(entry['read_interval_ms']),
                         None if entry.get('aura_spell') is None else int(entry['aura_spell']))


IMMUNITY_CASTS = 3
IMMUNITY_CAST_WAIT_MS = CAST_MARGIN_MS


@dataclass(frozen=True)
class ImmunityEffect:
    spell: int
    words: str
    lands: bool = False


@dataclass(frozen=True)
class ImmunitySpec:
    spell: int
    name: str
    quote: str
    effects: tuple[ImmunityEffect, ...]
    target: str = CASTER
    remove_control: bool = False
    aura: int | None = None
    caster_auras: tuple[int, ...] = ()
    dummy_distance: float | None = None
    variant: str | None = None
    cast_target: str | None = None
    expired_extra_ms: int = 0


def immunity_label(spec: ImmunitySpec, subject: int, moment: str) -> str:
    if spec.variant:
        return f'{spec.spell} immunity {spec.variant} {subject} {moment}'
    return f'{spec.spell} immunity {subject} {moment}'


def dummy_casts_at_caster(spell: int, subject: str = CASTER) -> list[dict]:
    return [step for _ in range(IMMUNITY_CASTS)
            for step in ({'action': 'cast', 'actor': TARGET, 'spell': spell, 'target': subject},
                         {'action': 'wait', 'ms': IMMUNITY_CAST_WAIT_MS})]


def immunity_duration_ms(records: Records, spell: int) -> int:
    try:
        return int(records.duration_ms(spell))
    except Unreadable:
        return 0


def immunity_scenario(class_file: dict, spec: ImmunitySpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'immunity', spec.quote, STATE_ABSENT)
    for effect in spec.effects:
        if effect.words not in entry.quote and not effect.lands:
            raise ValueError(f'{spec.spell} immunity quote {entry.quote!r} does not name {effect.words!r}')
    if spec.target not in (CASTER, ALLY):
        raise ValueError(f'{spec.spell} immunity target {spec.target!r} is the caster or the grouped ally')
    subject = spec.target
    who = 'the caster' if subject == CASTER else 'the grouped ally'
    if spec.cast_target is not None and (spec.cast_target != TARGET or subject != CASTER or spec.aura is None):
        raise ValueError(f'{spec.spell} immunity cast_target is the dummy only, for an aura the cast puts on the '
                         f'caster')
    applied_label = immunity_label(spec, spec.spell, 'applied')
    steps = (base_steps(class_file) + ally_group_steps({subject})
             + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}])
    for effect in spec.effects:
        steps += [{'action': 'set_aura', 'actor': subject, 'caster': TARGET, 'spell': effect.spell, 'stacks': 1},
                  measurement(immunity_label(spec, effect.spell, 'without'), subject, 'aura', spell=effect.spell),
                  {'action': 'set_aura', 'actor': subject, 'caster': TARGET, 'spell': effect.spell, 'stacks': 0}]
    carrier = spec.spell if spec.aura is None else spec.aura
    cast = self_cast_attempt(spec.spell, facts_of(records, spec.spell), immunity_label(spec, spec.spell, 'cast'))
    steps += [{'action': 'set_aura', 'actor': subject, 'spell': aura, 'stacks': 1} for aura in spec.caster_auras]
    steps += [{**step, 'target': spec.cast_target or subject} if step['action'] == 'cast' else step for step in cast]
    if spec.aura is not None and spec.cast_target is None:
        steps.append({'action': 'wait', 'label': f'{spec.aura} applied settle', 'ms': CAST_MARGIN_MS})
    steps.append(measurement(applied_label, subject, 'aura', spell=carrier))
    for effect in spec.effects:
        steps += dummy_casts_at_caster(effect.spell, subject)
        steps.append(measurement(immunity_label(spec, effect.spell, 'with'), subject, 'aura', spell=effect.spell))
        if effect.lands:
            steps.append({'action': 'set_aura', 'actor': subject, 'caster': TARGET, 'spell': effect.spell,
                          'stacks': 0})
    duration_ms = immunity_duration_ms(records, spec.spell)
    if (duration_ms > 0) == spec.remove_control:
        raise ValueError(f'{spec.spell} immunity ends its aura by expiry only with a finite duration and by removal '
                         f'only with a permanent one, not {duration_ms} ms with remove_control {spec.remove_control}')
    with_arm_ms = len(spec.effects) * IMMUNITY_CASTS * IMMUNITY_CAST_WAIT_MS
    if spec.cast_target is not None:
        carrier_ms = immunity_duration_ms(records, spec.aura)
        if CAST_GATE_WAIT_MS + with_arm_ms > carrier_ms:
            raise NotModelled(f'{spec.spell} immunity casts at the caster for {CAST_GATE_WAIT_MS + with_arm_ms} ms, '
                              f'beyond the {carrier_ms} ms of {spec.aura}')
    expired_label = immunity_label(spec, spec.spell, 'expired')
    if spec.expired_extra_ms < 0 or (spec.expired_extra_ms and (spec.remove_control or spec.aura is None)):
        raise ValueError(f'{spec.spell} immunity expired_extra_ms waits a non-negative time past the expiry of a '
                         f'carrier aura other than the spell, which an expiry ends')
    end_steps = ([{'action': 'set_aura', 'actor': subject, 'spell': spec.spell, 'stacks': 0},
                  {'action': 'wait', 'ms': CAST_MARGIN_MS}] if spec.remove_control else
                 [{'action': 'wait', 'ms': max(CAST_MARGIN_MS, duration_ms + CAST_MARGIN_MS - with_arm_ms)
                   + spec.expired_extra_ms}])
    steps += end_steps + [measurement(expired_label, subject, 'aura', spell=carrier)]
    for effect in spec.effects:
        if effect.lands:
            continue
        steps += dummy_casts_at_caster(effect.spell, subject)
        steps += [measurement(immunity_label(spec, effect.spell, 'control'), subject, 'aura', spell=effect.spell),
                  {'action': 'set_aura', 'actor': subject, 'caster': TARGET, 'spell': effect.spell, 'stacks': 0}]
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour immunity',
        'contract': f'Each named effect ({", ".join(f"{e.words} {e.spell}" for e in spec.effects)}) is applied to '
                    f'{who} by the dummy and must be present; {spec.spell} is then cast on {who}, and the '
                    f'dummy casts each effect at {who} {IMMUNITY_CASTS} times: none may be present. Once '
                    f'{spec.spell} has expired ({duration_ms} ms), the same casts from the same dummy must land, '
                    f'the control that the cast route lands at all, proving the "{spec.quote}" clause.',
        'players': [player_fixture(class_file)] + ally_players(class_file, {subject}),
        'creatures': [creature_fixture(class_file) if spec.dummy_distance is None
                      else creature_fixture(class_file, spec.dummy_distance)],
        'steps': steps}
    landing = [effect for effect in spec.effects if effect.lands]
    if landing:
        scenario['contract'] += (f' The effects outside the clause ({", ".join(f"{e.words} {e.spell}" for e in landing)}) '
                                 f'are the landing control: they must be present after the same casts while '
                                 f'{spec.spell} is active.')
    if spec.cast_target is not None:
        scenario['contract'] += (f' {spec.spell} is cast at the dummy, an enemy target, and puts {spec.aura} on the '
                                 f'caster, which is the aura read.')
    if spec.dummy_distance is not None:
        scenario['contract'] += (f' The dummy stands {spec.dummy_distance:g} yd from the caster, inside its combat '
                                 f'reach, so it still sees a stealthed target.')
    if spec.expired_extra_ms:
        scenario['contract'] += (f' The expired reading waits {spec.expired_extra_ms} ms past the expiry of '
                                 f'{spec.spell}, the stated linger of the carrier aura {spec.aura}.')
    rule = prose_rule(entry.quote, spec.spell)
    expectations = [Expectation(immunity_label(spec, spec.spell, 'cast'), BEHAVIOUR_IMMUNITY, spec.spell, spec.spell,
                                None, str(NO_CAST_FAILURE), rule, {'kind': 'immunity', 'quote': entry.quote}),
                    Expectation(applied_label, BEHAVIOUR_IMMUNITY, spec.spell, spec.spell, None, str(STATE_PRESENT),
                                rule, {'kind': 'immunity', 'quote': entry.quote})]
    for effect in spec.effects:
        model = {'kind': 'immunity', 'quote': entry.quote, 'words': effect.words}
        expectations += [
            Expectation(immunity_label(spec, effect.spell, 'without'), BEHAVIOUR_IMMUNITY, spec.spell, effect.spell,
                        None, str(STATE_PRESENT), rule, dict(model)),
            Expectation(immunity_label(spec, effect.spell, 'with'), BEHAVIOUR_IMMUNITY, spec.spell, effect.spell,
                        None, str(STATE_PRESENT if effect.lands else STATE_ABSENT), rule, dict(model))]
        if not effect.lands:
            expectations.append(
                Expectation(immunity_label(spec, effect.spell, 'control'), BEHAVIOUR_IMMUNITY, spec.spell,
                            effect.spell, None, str(STATE_PRESENT), rule, dict(model)))
    expectations.append(Expectation(expired_label, BEHAVIOUR_IMMUNITY, spec.spell, spec.spell, None,
                                    str(STATE_ABSENT), rule, {'kind': 'immunity', 'quote': entry.quote}))
    return scenario, expectations


def immunity_spec(entry: dict) -> ImmunitySpec:
    return ImmunitySpec(entry['spell'], entry['name'], entry['quote'],
                        tuple(ImmunityEffect(effect['spell'], effect['words'], bool(effect.get('lands', False)))
                              for effect in entry['effects']),
                        entry.get('target', CASTER), entry.get('remove_control', False), entry.get('aura'),
                        tuple(int(aura) for aura in entry.get('caster_auras', ())), entry.get('dummy_distance'),
                        entry.get('variant'), entry.get('cast_target'), int(entry.get('expired_extra_ms', 0)))


SPELL_EFFECT_THREAT = 63
THREAT_SLOPE_WAIT_MS = CAST_MARGIN_MS


@dataclass(frozen=True)
class ThreatSlopeSpec:
    spell: int
    name: str
    quote: str
    hit_spell: int
    expected_slope: float
    flat_spells: tuple[int, ...] = ()
    flat: float = 0.0
    learn: tuple[int, ...] = ()
    label_suffix: str = ''
    settle_ms: int = 0
    unlanded: tuple[int, ...] = ()
    setup_casts: tuple[int, ...] = ()


def threat_slope_setup_steps(records: Records, spec: ThreatSlopeSpec) -> tuple[list[dict], list[str]]:
    steps, labels = [], []
    for spell in spec.setup_casts:
        setup_facts = facts_of(records, spell)
        label = threat_slope_label(spec, f'{spell}_aura', 'before')
        labels.append(label)
        steps += ([{'action': 'learn', 'actor': CASTER, 'spell': spell}]
                  if spell not in spec.learn and spell != spec.hit_spell else [])
        steps += ([{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spell}]
                  + cast_gate_power_step(setup_facts) + required_aura_steps(setup_facts)
                  + [{'action': 'cast', 'actor': CASTER, 'spell': spell, 'target': CASTER},
                     {'action': 'wait', 'label': f'{spell} setup cast', 'ms': setup_facts.cast_time_ms + GCD_WAIT_MS},
                     measurement(label, CASTER, 'aura', spell=spell)])
    return steps, labels


def threat_slope_label(spec: ThreatSlopeSpec, metric: str, moment: str) -> str:
    suffix = f' {spec.label_suffix}' if spec.label_suffix else ''
    return f'{spec.spell} threat_slope {spec.hit_spell}{suffix} {metric} {moment}'


def flat_threat(records: Records, spell_id: int) -> float:
    flat = 0.0
    for effect in range(3):
        if records.field('Spell', spell_id, f'Effect[{effect}]') == SPELL_EFFECT_THREAT:
            flat += records.single_value(spell_id, effect)
    return flat


def threat_slope_scenario(class_file: dict, spec: ThreatSlopeSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'threat_slope', spec.quote, spec.expected_slope)
    facts = facts_of(records, spec.hit_spell)
    labels = {key: threat_slope_label(spec, *key.split(' ')) for key in
              ('health before', 'health after', 'threat after', 'cast_failure after')}
    if spec.settle_ms < 0 or (spec.unlanded and not spec.settle_ms):
        raise ValueError(f'{spec.spell} threat_slope settle_ms {spec.settle_ms} must be positive to hold unlanded '
                         f'spells and is never negative')
    unlanded_labels = {spell: threat_slope_label(spec, f'{spell}_damage_count', 'after') for spell in spec.unlanded}
    if any(type(spell) is not int or spell < 1 for spell in spec.setup_casts):
        raise ValueError(f'{spec.spell} threat_slope setup_casts {list(spec.setup_casts)!r} are spell ids')
    setup_steps, setup_labels = threat_slope_setup_steps(records, spec)
    steps = (base_steps(class_file)
             + [{'action': 'learn', 'actor': CASTER, 'spell': spec.hit_spell}]
             + [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in spec.learn]
             + setup_steps
             + [measurement(labels['health before'], TARGET, 'health'),
                {'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.hit_spell}]
             + cast_gate_power_step(facts) + required_aura_steps(facts)
             + [{'action': 'cast', 'actor': CASTER, 'spell': spec.hit_spell, 'target': TARGET},
                {'action': 'wait', 'ms': facts.cast_time_ms + THREAT_SLOPE_WAIT_MS + spec.settle_ms},
                measurement(labels['cast_failure after'], CASTER, 'cast_failure', spell=spec.hit_spell),
                measurement(labels['health after'], TARGET, 'health'),
                measurement(labels['threat after'], TARGET, 'threat', target=CASTER)]
             + [measurement(unlanded_labels[spell], CASTER, 'spell_damage_count', spell=spell, target=TARGET)
                for spell in spec.unlanded])
    flat = (flat_threat(records, spec.hit_spell) + sum(flat_threat(records, spell) for spell in spec.flat_spells)
            + spec.flat)
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour threat slope',
        'contract': f'{spec.hit_spell} is cast once at a fresh dummy; the dummy\'s threat on the caster less the flat '
                    f'{flat:g} of its SPELL_EFFECT_THREAT effects'
                    + (f' and those of {", ".join(str(spell) for spell in spec.flat_spells)}, which it triggers on '
                       f'the dummy' if spec.flat_spells else '')
                    + f', divided by the health it lost, must equal '
                    f'{spec.expected_slope:g}, proving the "{spec.quote}" clause.'
                    + (f' The read comes {spec.settle_ms} ms later than the cast time and margin, after the delayed '
                       f'hit.' if spec.settle_ms else '')
                    + (f' {", ".join(str(spell) for spell in spec.unlanded)} must not have damaged the dummy by the '
                       f'threat read, else the trial is void.' if spec.unlanded else '')
                    + (f' Before the hit, {list(spec.setup_casts)} are cast for real on the caster and their auras '
                       f'read on it; an absent aura makes the trial void.' if spec.setup_casts else ''),
        'players': [player_fixture(class_file)],
        'creatures': [creature_fixture(class_file)],
        'steps': steps}
    model = {'kind': 'threat_slope', 'quote': entry.quote, 'flat': flat, 'expected': spec.expected_slope,
             'health_before_label': labels['health before'], 'health_after_label': labels['health after'],
             'threat_label': labels['threat after'], 'cast_label': labels['cast_failure after']}
    if spec.unlanded:
        model['unlanded_labels'] = [unlanded_labels[spell] for spell in spec.unlanded]
    if setup_labels:
        model['setup_aura_labels'] = setup_labels
    suffix = f' {spec.label_suffix}' if spec.label_suffix else ''
    expectation = Expectation(f'{spec.spell} behaviour_threat_slope {spec.hit_spell}{suffix}', BEHAVIOUR_THREAT_SLOPE,
                              spec.spell, spec.hit_spell, None, f'{spec.expected_slope:g}',
                              prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def threat_slope_spec(entry: dict) -> ThreatSlopeSpec:
    return ThreatSlopeSpec(entry['spell'], entry['name'], entry['quote'], entry['hit_spell'],
                           float(entry['expected_slope']), tuple(int(spell) for spell in entry.get('flat_spells', ())),
                           float(entry.get('flat', 0.0)), tuple(int(spell) for spell in entry.get('learn', ())),
                           entry.get('label_suffix', ''), int(entry.get('settle_ms', 0)),
                           tuple(int(spell) for spell in entry.get('unlanded', ())),
                           tuple(entry.get('setup_casts', ())))


EVENT_DELAY_TRIALS = 3
EVENT_DELAY_WAIT_MS = 3000


@dataclass(frozen=True)
class EventDelaySpec:
    spell: int
    name: str
    quote: str
    expected_ms: float
    observe_spell: int
    trials: int = EVENT_DELAY_TRIALS
    wait_ms: int = EVENT_DELAY_WAIT_MS
    caster_auras: tuple[int, ...] = ()


def event_delay_label(spec: EventDelaySpec, trial: int, reading: str) -> str:
    return f'{spec.spell} event_delay {trial} {reading}'


def event_delay_scenario(class_file: dict, spec: EventDelaySpec) -> tuple[dict, list[Expectation]]:
    if spec.trials < 1:
        raise ValueError(f'{spec.spell} event_delay needs at least one trial')
    if spec.observe_spell == spec.spell:
        raise ValueError(f'{spec.spell} event_delay observes its own cast; it times a different, delayed spell')
    if spec.wait_ms <= spec.expected_ms:
        raise ValueError(f'{spec.spell} event_delay waits {spec.wait_ms} ms per cast, not past the stated '
                         f'{spec.expected_ms:g} ms')
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'event_delay', spec.quote, spec.expected_ms)
    facts = facts_of(records, spec.spell)
    stamp = {'stream': 'spell_damage', 'spell': spec.observe_spell, 'target': TARGET}
    steps = base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}]
    reads = []
    for trial in range(1, spec.trials + 1):
        labels = {reading: event_delay_label(spec, trial, reading) for reading in ('since_cast', 'since_hit_cast',
                                                                                   'hits')}
        reads.append(labels)
        steps += ([{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.spell}]
                  + cast_gate_power_step(facts) + required_aura_steps(facts)
                  + [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': 1} for aura in spec.caster_auras]
                  + [{'action': 'cast', 'actor': CASTER, 'spell': spec.spell, 'target': TARGET},
                     {'action': 'wait', 'ms': facts.cast_time_ms + spec.wait_ms},
                     measurement(labels['since_cast'], CASTER, 'event_first_ms', **stamp, since_spell=spec.spell),
                     measurement(labels['since_hit_cast'], CASTER, 'event_first_ms', **stamp,
                                 since_spell=spec.observe_spell),
                     measurement(labels['hits'], CASTER, 'spell_damage_count', spell=spec.observe_spell,
                                 target=TARGET)])
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour event delay',
        'contract': f'{spec.trials} casts of {spec.spell} at the dummy, {spec.wait_ms} ms apart; after each, the first '
                    f'damage of {spec.observe_spell} is stamped twice: from the cast packet of {spec.spell} and from '
                    f'the cast packet of {spec.observe_spell} itself (its own cast-to-hit time, such as a missile\'s '
                    f'travel). Their difference is the time from the cast to the delayed cast, and must land within '
                    f'the tolerance of the stated {spec.expected_ms:g} ms.',
        'players': [player_fixture(class_file)],
        'creatures': [creature_fixture(class_file)],
        'steps': steps}
    model = {'kind': 'event_delay', 'quote': entry.quote, 'expected_ms': spec.expected_ms, 'reads': reads,
             'observe_spell': spec.observe_spell}
    if spec.caster_auras:
        scenario['contract'] += f' Before each cast the caster carries {list(spec.caster_auras)}.'
        model['caster_auras'] = list(spec.caster_auras)
    expectation = Expectation(f'{spec.spell} {BEHAVIOUR_EVENT_DELAY}', BEHAVIOUR_EVENT_DELAY, spec.spell,
                              spec.observe_spell, None, f'{spec.expected_ms:g}', prose_rule(entry.quote, spec.spell),
                              model)
    return scenario, [expectation]


def event_delay_spec(entry: dict) -> EventDelaySpec:
    return EventDelaySpec(entry['spell'], entry['name'], entry['quote'], float(entry['expected_ms']),
                          entry['observe_spell'], entry.get('trials', EVENT_DELAY_TRIALS),
                          entry.get('wait_ms', EVENT_DELAY_WAIT_MS),
                          tuple(int(aura) for aura in entry.get('caster_auras', ())))


PROC_RESET_TRIALS = 100
PROC_RESET_BASELINE_TRIALS = 20
PROC_RESET_MIN_EVENTS = 3
PROC_RESET_READINGS = ('cooldown', 'power', 'procs')
SPELL_AURA_ADD_PCT_MODIFIER = 108
COST_MODIFIER_AURAS = frozenset({107, SPELL_AURA_ADD_PCT_MODIFIER})
SPELLMOD_COST = 14


@dataclass(frozen=True)
class ProcResetSpec:
    spell: int
    name: str
    quote: str
    reset_spell: int
    marker_spell: int
    trials: int = PROC_RESET_TRIALS
    baseline_trials: int = PROC_RESET_BASELINE_TRIALS
    min_events: int = PROC_RESET_MIN_EVENTS


def proc_reset_label(spec: ProcResetSpec, phase: str, trial: int, reading: str) -> str:
    return f'{spec.spell} proc_reset {phase} {trial} {reading}'


def next_cast_cost(records: Records, marker: int, cost: int) -> float | None:
    modifiers = [(records.field('Spell', marker, f'EffectApplyAuraName[{effect}]'),
                  records.field('Spell', marker, f'EffectBasePoints[{effect}]') + 1) for effect in range(3)
                 if records.field('Spell', marker, f'EffectMiscValue[{effect}]') == SPELLMOD_COST
                 and records.field('Spell', marker, f'EffectApplyAuraName[{effect}]') in COST_MODIFIER_AURAS]
    if len(modifiers) != 1 or modifiers[0][0] != SPELL_AURA_ADD_PCT_MODIFIER:
        return None
    return cost * (100 + modifiers[0][1]) / 100


def proc_reset_scenario(class_file: dict, spec: ProcResetSpec) -> tuple[dict, list[Expectation]]:
    if min(spec.trials, spec.baseline_trials) < 1:
        raise ValueError(f'{spec.spell} proc_reset needs trials with and without the passive')
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'proc_reset', spec.quote, 0)
    facts = facts_of(records, spec.reset_spell)
    if facts.recast_ms <= 0:
        raise NotModelled(f'{spec.reset_spell} has no cooldown to reset')
    if facts.mana_cost <= 0 or facts.mana_cost_percentage or facts.mana_cost_per_level:
        raise NotModelled(f'{spec.reset_spell} has no plain power cost to read')
    level = 2 * facts.mana_cost
    interval = cast_interval(class_file, spec.reset_spell)
    if interval >= facts.recast_ms:
        raise NotModelled(f'{spec.reset_spell} recovers in {facts.recast_ms} ms, within the {interval} ms between '
                          f'its trials')
    reduced = next_cast_cost(records, spec.marker_spell, facts.mana_cost)
    if reduced is None:
        raise NotModelled(f'{spec.marker_spell} carries no single SPELLMOD_COST percent modifier, so the cost of the '
                          f'cast after a proc has no stated value')
    steps = base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spec.reset_spell}]
    phases = {}
    for phase, trials in (('without', spec.baseline_trials), ('with', spec.trials)):
        if phase == 'with':
            steps.append({'action': 'learn', 'actor': CASTER, 'spell': spec.spell})
        start = proc_reset_label(spec, phase, 0, 'procs')
        steps.append(measurement(start, CASTER, 'spell_cast_count', spell=spec.marker_spell))
        reads = []
        for trial in range(1, trials + 1):
            labels = {reading: proc_reset_label(spec, phase, trial, reading) for reading in PROC_RESET_READINGS}
            reads.append(labels)
            steps += ([{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.reset_spell},
                       {'action': 'set_power', 'actor': CASTER, 'power': facts.power_type, 'value': level}]
                      + required_aura_steps(facts)
                      + [{'action': 'cast', 'actor': CASTER, 'spell': spec.reset_spell, 'target': TARGET},
                         {'action': 'wait', 'ms': interval},
                         measurement(labels['cooldown'], CASTER, 'cooldown_ms', spell=spec.reset_spell),
                         measurement(labels['power'], CASTER, 'power', power=facts.power_type),
                         measurement(labels['procs'], CASTER, 'spell_cast_count', spell=spec.marker_spell)])
        phases[phase] = {'start': start, 'reads': reads}
    players = [{**player_fixture(class_file), 'allow_regeneration': False}]
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour proc reset',
        'contract': f'{spec.baseline_trials} casts of {spec.reset_spell} without {spec.spell}, then {spec.trials} '
                    f'with it, each from a reset cooldown and {level} power: after each cast its cooldown, the power '
                    f'left and the casts of {spec.marker_spell}, the spell each proc casts, are read. A trial whose '
                    f'proc fired must read no cooldown, a trial without one the cooldown still running, and the cast '
                    f'after a proc must cost {reduced if reduced is not None else facts.mana_cost:g} instead of '
                    f'{facts.mana_cost}, proving the "{spec.quote}" clause.',
        'players': players,
        'creatures': [creature_fixture(class_file)],
        'steps': steps}
    model = {'kind': 'proc_reset', 'quote': entry.quote, 'phases': phases, 'power_level': level,
             'cost': facts.mana_cost, 'reduced_cost': reduced, 'min_events': spec.min_events,
             'marker_spell': spec.marker_spell, 'reset_spell': spec.reset_spell}
    expectation = Expectation(f'{spec.spell} {BEHAVIOUR_PROC_RESET}', BEHAVIOUR_PROC_RESET, spec.spell,
                              spec.reset_spell, None, '0', prose_rule(entry.quote, spec.spell), model)
    return timed(scenario, waited_ms(steps)), [expectation]


def proc_reset_spec(entry: dict) -> ProcResetSpec:
    return ProcResetSpec(entry['spell'], entry['name'], entry['quote'], entry['reset_spell'], entry['marker_spell'],
                         entry.get('trials', PROC_RESET_TRIALS),
                         entry.get('baseline_trials', PROC_RESET_BASELINE_TRIALS),
                         entry.get('min_events', PROC_RESET_MIN_EVENTS))


AGGRO_SETTLE_MS = 300
AGGRO_REDIRECT_REACTION = 1


@dataclass(frozen=True)
class AggroTarget:
    distance: float
    expected_redirect: bool


@dataclass(frozen=True)
class AggroRedirectSpec:
    spell: int
    name: str
    quote: str
    targets: tuple[AggroTarget, ...]
    self_cast: bool = False
    label_suffix: str = ''
    rooted: bool = False
    geometry: bool = False
    target: str | None = None
    cast_power: int | None = None
    max_redirected: int | None = None
    taunt_aura: int | None = None
    duration_ms: int | None = None


AGGRO_REDIRECT_ROOT = 42716
AGGRO_REDIRECT_DUMMY_GEOMETRY = ('combat_reach', 'position_z')
AGGRO_REDIRECT_CASTER_GEOMETRY = ('combat_reach', 'position_z', 'run_speed_rate')
AGGRO_REDIRECT_PLACEMENT_YD = 0.25
AGGRO_REDIRECT_MIN_TAUNT_DURATION_MS = 2000
AGGRO_REDIRECT_STEP_BUDGET_MS = 5


def aggro_redirect_label(spell: int, index: int, moment: str, suffix: str = '') -> str:
    return f'{spell} aggro_redirect {suffix + " " if suffix else ""}{dummy_id(index)} {moment}'


def aggro_redirect_caster_label(spell: int, metric: str, suffix: str) -> str:
    return f'{spell} aggro_redirect {suffix + " " if suffix else ""}{CASTER} {metric}'


def aggro_redirect_cap_label(spell: int, suffix: str = '') -> str:
    return f'{spell} aggro_redirect {suffix + " " if suffix else ""}cap'


def aggro_redirect_time_label(spell: int, moment: str, suffix: str = '') -> str:
    return f'{spell} aggro_redirect {suffix + " " if suffix else ""}{moment} time'


def aggro_redirect_scenario(class_file: dict, spec: AggroRedirectSpec) -> tuple[dict, list[Expectation]]:
    if spec.geometry and not spec.rooted:
        raise ValueError(f'{spec.spell} aggro_redirect reads geometry on rooted dummies only')
    if spec.target is not None and spec.target != ALLY:
        raise ValueError(f'{spec.spell} aggro_redirect target must be {ALLY!r}, not {spec.target!r}')
    if spec.target == ALLY and spec.self_cast:
        raise ValueError(f'{spec.spell} aggro_redirect cannot combine target={ALLY!r} with self_cast')
    if spec.cast_power is not None and (type(spec.cast_power) is not int or spec.cast_power < 0):
        raise ValueError(f'{spec.spell} aggro_redirect cast_power must be a non-negative int, not {spec.cast_power!r}')
    if spec.max_redirected is not None and (type(spec.max_redirected) is not int
                                            or not 1 <= spec.max_redirected < len(spec.targets)):
        raise ValueError(f'{spec.spell} aggro_redirect max_redirected must be an int in 1..{len(spec.targets) - 1}, '
                         f'not {spec.max_redirected!r}')
    if spec.taunt_aura is not None and (type(spec.taunt_aura) is not int or spec.taunt_aura < 1):
        raise ValueError(f'{spec.spell} aggro_redirect taunt_aura must be a positive int, not {spec.taunt_aura!r}')
    if spec.duration_ms is not None:
        if spec.taunt_aura is None:
            raise ValueError(f'{spec.spell} aggro_redirect duration_ms requires taunt_aura')
        if type(spec.duration_ms) is not int or spec.duration_ms < AGGRO_REDIRECT_MIN_TAUNT_DURATION_MS:
            raise ValueError(f'{spec.spell} aggro_redirect duration_ms must be an int >= '
                             f'{AGGRO_REDIRECT_MIN_TAUNT_DURATION_MS}, not {spec.duration_ms!r}')
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'aggro_redirect', spec.quote, 1)
    facts = facts_of(records, spec.spell)
    duration_ms = None
    margin_ms = None
    if spec.taunt_aura is not None:
        if spec.duration_ms is not None:
            duration_ms = spec.duration_ms
        else:
            didx = int(records.field('Spell', spec.taunt_aura, 'DurationIndex') or 0)
            duration_ms = int(records.field('SpellDuration', didx, 'Duration') or 0) if didx else 0
        if duration_ms < AGGRO_REDIRECT_MIN_TAUNT_DURATION_MS:
            raise ValueError(f'{spec.spell} aggro_redirect taunt_aura {spec.taunt_aura} resolved '
                             f'duration {duration_ms} ms; must be >= {AGGRO_REDIRECT_MIN_TAUNT_DURATION_MS} ms')
        margin_ms = max(80, int(duration_ms * 0.04))
        probe_steps = 4 + (4 if spec.max_redirected is not None else 3) * len(spec.targets)
        overhead_ms = probe_steps * AGGRO_REDIRECT_STEP_BUDGET_MS
        if margin_ms + overhead_ms >= duration_ms // 10:
            raise ValueError(f'{spec.spell} aggro_redirect duration_ms ({duration_ms}) leaves too little headroom '
                             f'inside ±10% for margin ({margin_ms} ms) and {probe_steps} probe steps '
                             f'(budget {overhead_ms} ms)')
        if duration_ms - margin_ms <= CAST_GATE_WAIT_MS:
            raise ValueError(f'{spec.spell} aggro_redirect duration_ms ({duration_ms}) minus margin ({margin_ms}) '
                             f'must exceed post-cast wait ({CAST_GATE_WAIT_MS} ms)')
    creatures = [{**dummy_fixture(index, class_file, target.distance), 'reaction': AGGRO_REDIRECT_REACTION}
                for index, target in enumerate(spec.targets)]
    swing_ms = swing_interval(class_file)
    engage_steps = [{'action': 'set_aura', 'actor': CASTER, 'target': dummy_id(index), 'caster': dummy_id(index),
                     'spell': AGGRO_REDIRECT_ROOT, 'stacks': 1}
                    for index in range(len(spec.targets))] if spec.rooted else []
    ally_offset = 0.0
    for index, target in enumerate(spec.targets):
        engage_steps += [
            {'action': 'relocate', 'actor': ALLY, 'dx': target.distance - ally_offset},
            {'action': 'attack', 'actor': ALLY, 'target': dummy_id(index)},
            {'action': 'wait', 'ms': swing_ms + AGGRO_SETTLE_MS},
            {'action': 'stop_attack', 'actor': ALLY},
            measurement(aggro_redirect_label(spec.spell, index, 'before', spec.label_suffix), dummy_id(index),
                        'victim', target=ALLY),
        ]
        ally_offset = target.distance
    distance_reads = [measurement(aggro_redirect_label(spec.spell, index, 'distance', spec.label_suffix),
                                  dummy_id(index), 'distance_2d', target=CASTER)
                      for index in range(len(spec.targets))] if spec.rooted else []
    if spec.geometry:
        distance_reads += [measurement(aggro_redirect_label(spec.spell, index, metric, spec.label_suffix),
                                       dummy_id(index), metric)
                           for index in range(len(spec.targets)) for metric in AGGRO_REDIRECT_DUMMY_GEOMETRY]
        distance_reads += [measurement(aggro_redirect_caster_label(spec.spell, metric, spec.label_suffix), CASTER,
                                       metric)
                           for metric in AGGRO_REDIRECT_CASTER_GEOMETRY]
    cast_step = {'action': 'cast', 'actor': CASTER, 'spell': spec.spell}
    if spec.target == ALLY:
        cast_step['target'] = ALLY
    elif not spec.self_cast:
        cast_step['target'] = dummy_id(0)
    group_steps = [{'action': 'group', 'actor': CASTER, 'target': ALLY}] if spec.target == ALLY else []
    power_steps = ([{'action': 'set_power', 'actor': CASTER, 'power': facts.power_type, 'value': spec.cast_power}]
                   if spec.cast_power is not None else cast_gate_power_step(facts))
    cast_time_steps = ([measurement(aggro_redirect_time_label(spec.spell, 'cast', spec.label_suffix),
                                    CASTER, 'game_time_ms')]
                       if spec.taunt_aura is not None else [])
    cast_after_time_steps = ([measurement(aggro_redirect_time_label(spec.spell, 'cast_after', spec.label_suffix),
                                          CASTER, 'game_time_ms')]
                             if spec.taunt_aura is not None else [])
    steps = (base_steps(class_file)
            + group_steps
            + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}]
            + engage_steps
            + [{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.spell}]
            + power_steps
            + required_aura_steps(facts)
            + distance_reads
            + cast_time_steps
            + [cast_step]
            + cast_after_time_steps
            + [{'action': 'wait', 'ms': facts.cast_time_ms + CAST_GATE_WAIT_MS}])
    for index in range(len(spec.targets)):
        steps.append(measurement(aggro_redirect_label(spec.spell, index, 'after', spec.label_suffix),
                                 dummy_id(index), 'victim', target=CASTER))
        if spec.max_redirected is not None:
            steps.append(measurement(aggro_redirect_label(spec.spell, index, 'after_ally', spec.label_suffix),
                                     dummy_id(index), 'victim', target=ALLY))
    if spec.taunt_aura is not None:
        assert duration_ms is not None and margin_ms is not None
        steps.append({'action': 'wait', 'label': 'before taunt expiry',
                      'ms': duration_ms - margin_ms - CAST_GATE_WAIT_MS})
        steps.append(measurement(aggro_redirect_time_label(spec.spell, 'before_expiry', spec.label_suffix),
                                 CASTER, 'game_time_ms'))
        for index in range(len(spec.targets)):
            steps.append(measurement(aggro_redirect_label(spec.spell, index, 'before_expiry_aura', spec.label_suffix),
                                     dummy_id(index), 'aura', spell=spec.taunt_aura))
        steps.append({'action': 'wait', 'label': 'after taunt expiry', 'ms': 2 * margin_ms})
        for index in range(len(spec.targets)):
            steps.append(measurement(aggro_redirect_label(spec.spell, index, 'after_expiry_aura', spec.label_suffix),
                                     dummy_id(index), 'aura', spell=spec.taunt_aura))
        steps.append(measurement(aggro_redirect_time_label(spec.spell, 'after_expiry', spec.label_suffix),
                                 CASTER, 'game_time_ms'))
    cast_target_text = (f'at grouped {ALLY}' if spec.target == ALLY else
                        'at self' if spec.self_cast else f'at {dummy_id(0)}')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour aggro redirect',
        'contract': f'Each listed dummy fixture is spawned with reaction {AGGRO_REDIRECT_REACTION} '
                    f'(REACT_DEFENSIVE): CreatureAI::UpdateVictim (CreatureAI.cpp) calls AttackStop() on every AI '
                    f'tick for a REACT_PASSIVE creature that already has a victim, which is why every other '
                    f'fixture in this harness (REACT_PASSIVE by default) can never sustain real combat, '
                    f'confirmed empirically before this fix (two independent gameplay runs, one via a forced '
                    f'Unit::Attack and one via a real player swing, both showed Unit::GetVictim() revert to null '
                    f'within the first AI tick while REACT_PASSIVE); REACT_DEFENSIVE keeps the dummy from '
                    f'auto-aggroing on sight (no proactive engagement) while still letting UpdateVictim\'s own '
                    f'threat-based SelectVictim path run once it is actually attacked. {ALLY} is relocated next '
                    f'to each dummy in turn (the fixtures are stationary, so this keeps the melee swing below in '
                    f'range without moving the dummy itself off the distance its own Absolution-radius clause is '
                    f'judged against) and real-attacks it for one swing interval (existing "attack" action), '
                    f'generating real threat so the dummy\'s own retaliation sets Unit::GetVictim() to {ALLY} '
                    f'with a non-empty threat list, the precondition Spell::EffectTaunt itself requires; the '
                    f'"before" reading on each dummy asserts that precondition. {spec.spell} is then cast '
                    f'{cast_target_text}; the "after" reading on each dummy '
                    f'checks whether its own victim switched to {CASTER}, proving "{spec.quote}" per dummy.',
        'players': [player_fixture(class_file), {**player_fixture(class_file), 'id': ALLY}],
        'creatures': creatures,
        'steps': steps}
    if spec.rooted:
        scenario['contract'] += (f' Every dummy is rooted (Self Root Forever {AGGRO_REDIRECT_ROOT}), and its distance '
                                 f'to the caster is read right before the cast: within {AGGRO_REDIRECT_PLACEMENT_YD:g} '
                                 f'yd of its placed distance.')
    if spec.geometry:
        scenario['contract'] += (f' The combat reach and height of every dummy, and the combat reach, height and run '
                                 f'speed rate of {CASTER}, are read with the distances, as information.')
    if spec.max_redirected is not None:
        scenario['contract'] += (f' Target cap proof: of {len(spec.targets)} engaged dummies, exactly '
                                 f'{spec.max_redirected} must switch to {CASTER} and '
                                 f'{len(spec.targets) - spec.max_redirected} must remain on {ALLY}.')
    if spec.taunt_aura is not None:
        assert duration_ms is not None and margin_ms is not None
        scenario['contract'] += (f' Taunt duration proof: aura {spec.taunt_aura} ({duration_ms} ms) is read at '
                                 f'{duration_ms - margin_ms} ms (still active) and {duration_ms + margin_ms} ms '
                                 f'(expired) against game_time stamps.')
    model = {'kind': 'aggro_redirect', 'quote': entry.quote}
    expectations = []
    if spec.max_redirected is not None:
        cap_model = {
            **model,
            'before_labels': [aggro_redirect_label(spec.spell, index, 'before', spec.label_suffix)
                              for index in range(len(spec.targets))],
            'after_labels': [aggro_redirect_label(spec.spell, index, 'after', spec.label_suffix)
                             for index in range(len(spec.targets))],
            'after_ally_labels': [aggro_redirect_label(spec.spell, index, 'after_ally', spec.label_suffix)
                                  for index in range(len(spec.targets))],
            'max_redirected': spec.max_redirected,
            'total_targets': len(spec.targets),
        }
        if spec.rooted:
            cap_model['placements'] = [
                {'distance_label': aggro_redirect_label(spec.spell, index, 'distance', spec.label_suffix),
                 'distance': target.distance, 'placement_yd': AGGRO_REDIRECT_PLACEMENT_YD}
                for index, target in enumerate(spec.targets)]
        if spec.taunt_aura is not None:
            cap_model['taunt_duration'] = {
                'aura': spec.taunt_aura, 'duration_ms': duration_ms, 'cast_time_ms': facts.cast_time_ms,
                'cast_time_label': aggro_redirect_time_label(spec.spell, 'cast', spec.label_suffix),
                'cast_after_time_label': aggro_redirect_time_label(spec.spell, 'cast_after', spec.label_suffix),
                'before_time_label': aggro_redirect_time_label(spec.spell, 'before_expiry', spec.label_suffix),
                'after_time_label': aggro_redirect_time_label(spec.spell, 'after_expiry', spec.label_suffix),
                'before_aura_labels': [aggro_redirect_label(spec.spell, index, 'before_expiry_aura', spec.label_suffix)
                                       for index in range(len(spec.targets))],
                'after_aura_labels': [aggro_redirect_label(spec.spell, index, 'after_expiry_aura', spec.label_suffix)
                                      for index in range(len(spec.targets))],
            }
        expectations.append(Expectation(aggro_redirect_cap_label(spec.spell, spec.label_suffix),
                                        BEHAVIOUR_AGGRO_REDIRECT, spec.spell, spec.spell, None,
                                        str(spec.max_redirected), prose_rule(entry.quote, spec.spell), cap_model))
    else:
        for index, target in enumerate(spec.targets):
            expected = '1' if target.expected_redirect else '0'
            placement = ({'distance_label': aggro_redirect_label(spec.spell, index, 'distance', spec.label_suffix),
                          'distance': target.distance, 'placement_yd': AGGRO_REDIRECT_PLACEMENT_YD}
                         if spec.rooted else {})
            taunt = ({'taunt_duration': {
                'aura': spec.taunt_aura, 'duration_ms': duration_ms, 'cast_time_ms': facts.cast_time_ms,
                'cast_time_label': aggro_redirect_time_label(spec.spell, 'cast', spec.label_suffix),
                'cast_after_time_label': aggro_redirect_time_label(spec.spell, 'cast_after', spec.label_suffix),
                'before_time_label': aggro_redirect_time_label(spec.spell, 'before_expiry', spec.label_suffix),
                'after_time_label': aggro_redirect_time_label(spec.spell, 'after_expiry', spec.label_suffix),
                'before_aura_label': aggro_redirect_label(spec.spell, index, 'before_expiry_aura', spec.label_suffix),
                'after_aura_label': aggro_redirect_label(spec.spell, index, 'after_expiry_aura', spec.label_suffix),
            }} if spec.taunt_aura is not None else {})
            expectations.append(Expectation(aggro_redirect_label(spec.spell, index, 'after', spec.label_suffix),
                                            BEHAVIOUR_AGGRO_REDIRECT, spec.spell, spec.spell, None, expected,
                                            prose_rule(entry.quote, spec.spell), {**model, **placement, **taunt}))
    if spec.taunt_aura is not None or spec.max_redirected is not None:
        timed(scenario, waited_ms(steps))
    return scenario, expectations


def aggro_redirect_spec(entry: dict) -> AggroRedirectSpec:
    max_redirected = entry.get('max_redirected')
    targets = tuple(
        AggroTarget(raw['distance'], raw.get('expected_redirect', True) if max_redirected is not None
                    else raw['expected_redirect'])
        for raw in entry['targets']
    )
    return AggroRedirectSpec(entry['spell'], entry['name'], entry['quote'], targets, entry.get('self_cast', False),
                             entry.get('label_suffix', ''), bool(entry.get('rooted', False)),
                             bool(entry.get('geometry', False)), entry.get('target'), entry.get('cast_power'),
                             max_redirected, entry.get('taunt_aura'), entry.get('duration_ms'))


@dataclass(frozen=True)
class MountGrantSpec:
    spell: int
    name: str
    grant_quote: str
    persist_quote: str
    mount_display_id: int
    persist_spell: int


def mount_grant_label(spec: MountGrantSpec, actor: str, moment: str) -> str:
    return f'{spec.spell} mount_grant {actor} {moment}'


def mount_grant_scenario(class_file: dict, spec: MountGrantSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    grant_entry = behaviour_entry(records, spec.spell, spec.name, 'mount_grant', spec.grant_quote,
                                  spec.mount_display_id)
    persist_entry = behaviour_entry(records, spec.spell, spec.name, 'mount_grant', spec.persist_quote,
                                    spec.mount_display_id)
    facts = facts_of(records, spec.spell)
    persist_facts = facts_of(records, spec.persist_spell)
    caster_granted_label = mount_grant_label(spec, CASTER, 'granted')
    ally_granted_label = mount_grant_label(spec, ALLY, 'granted')
    caster_persisted_label = mount_grant_label(spec, CASTER, 'persisted')
    ally_persisted_label = mount_grant_label(spec, ALLY, 'persisted')
    grant_steps = ([{'action': 'group', 'actor': CASTER, 'target': ALLY},
                    {'action': 'learn', 'actor': CASTER, 'spell': spec.spell},
                    {'action': 'learn', 'actor': CASTER, 'spell': spec.persist_spell},
                    {'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.spell}]
                  + cast_gate_power_step(facts)
                  + required_aura_steps(facts)
                  + [{'action': 'cast', 'actor': CASTER, 'spell': spec.spell},
                     {'action': 'wait', 'ms': CAST_MARGIN_MS},
                     measurement(caster_granted_label, CASTER, 'mount_display_id'),
                     measurement(ally_granted_label, ALLY, 'mount_display_id')])
    persist_steps = ([{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.persist_spell}]
                     + cast_gate_power_step(persist_facts)
                     + required_aura_steps(persist_facts)
                     + [{'action': 'cast', 'actor': CASTER, 'spell': spec.persist_spell, 'target': CASTER},
                        {'action': 'wait', 'ms': persist_facts.cast_time_ms + CAST_MARGIN_MS},
                        measurement(caster_persisted_label, CASTER, 'mount_display_id'),
                        measurement(ally_persisted_label, ALLY, 'mount_display_id')])
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour mount grant',
        'contract': f'No-combat check: {spec.spell} is cast once with the caster grouped with an ally in range; '
                    f'both actors\' mount_display_id (Unit::GetMountID()) must read {spec.mount_display_id} '
                    f'(the display id the spell\'s own 527272/Mount() chain applies). The caster then casts the '
                    f'unrelated {spec.persist_spell} while still mounted on the steed; both actors\' '
                    f'mount_display_id must still read {spec.mount_display_id} afterwards, proving the cast did '
                    f'not dismount either of them.',
        'players': [player_fixture(class_file), {**player_fixture(class_file), 'id': ALLY}],
        'steps': base_steps(class_file) + grant_steps + persist_steps}
    grant_model = {'kind': 'mount_grant', 'caster_label': caster_granted_label, 'ally_label': ally_granted_label,
                  'expected': spec.mount_display_id, 'moment': 'granted', 'quote': grant_entry.quote}
    persist_model = {'kind': 'mount_grant', 'caster_label': caster_persisted_label,
                     'ally_label': ally_persisted_label, 'expected': spec.mount_display_id, 'moment': 'persisted',
                     'quote': persist_entry.quote}
    expectations = [
        Expectation(f'{spec.spell} behaviour_mount_grant granted', BEHAVIOUR_MOUNT_GRANT, spec.spell, spec.spell,
                   None, str(spec.mount_display_id), prose_rule(grant_entry.quote, spec.spell), grant_model),
        Expectation(f'{spec.spell} behaviour_mount_grant persisted', BEHAVIOUR_MOUNT_GRANT, spec.spell,
                   spec.persist_spell, None, str(spec.mount_display_id),
                   prose_rule(persist_entry.quote, spec.spell), persist_model),
    ]
    return scenario, expectations


def mount_grant_spec(entry: dict) -> MountGrantSpec:
    return MountGrantSpec(entry['spell'], entry['name'], entry['grant_quote'], entry['persist_quote'],
                          entry['mount_display_id'], entry['persist_spell'])


INTERNAL_COOLDOWN_SETTLE_MS = 200


@dataclass(frozen=True)
class InternalCooldownSpec:
    spell: int
    name: str
    quote: str
    window_ms: float
    trigger_spell: int
    observe_spell: int
    item: int
    item_spell: int
    allowed_wait_ms: int
    caster_health_pct: int = 50
    target: str = CASTER


def internal_cooldown_label(spec: InternalCooldownSpec, moment: str) -> str:
    return f'{spec.spell} internal_cooldown {moment}'


def internal_cooldown_scenario(class_file: dict, spec: InternalCooldownSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'internal_cooldown', spec.quote, spec.window_ms)
    facts = facts_of(records, spec.trigger_spell)

    def cast_trigger_steps() -> list[dict]:
        steps = [fixture_health_step(spec.target, spec.caster_health_pct),
                 {'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.trigger_spell}]
        steps += required_aura_steps(facts)
        if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
            steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
        steps.append({'action': 'cast', 'actor': CASTER, 'spell': spec.trigger_spell, 'target': spec.target})
        return steps

    first_label = internal_cooldown_label(spec, 'first')
    blocked_label = internal_cooldown_label(spec, 'blocked')
    allowed_label = internal_cooldown_label(spec, 'allowed')

    def observe(label: str) -> dict:
        return measurement(label, CASTER, 'spell_cast_count', spell=spec.observe_spell)
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour internal cooldown',
        'contract': f'Window check: {spec.trigger_spell} is cast once, then item {spec.item} (own spell has '
                    f'StartRecoveryTime 0, so it shares no global cooldown with {spec.trigger_spell}) heals the '
                    f'same caster again well inside {spec.window_ms:g} ms of the first heal; {spec.observe_spell} '
                    f'spell_cast_count must stay unchanged across that second heal. After waiting '
                    f'{spec.allowed_wait_ms} ms past the window, {spec.trigger_spell} is cast again and '
                    f'{spec.observe_spell} spell_cast_count must then increase by exactly one.',
        'players': [player_fixture(class_file)],
        'steps': base_steps(class_file) +
                 [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell},
                  {'action': 'learn', 'actor': CASTER, 'spell': spec.trigger_spell},
                  {'action': 'add_item', 'actor': CASTER, 'item': spec.item}] +
                 cast_trigger_steps() +
                 [{'action': 'wait', 'ms': INTERNAL_COOLDOWN_SETTLE_MS}, observe(first_label),
                  fixture_health_step(spec.target, spec.caster_health_pct),
                  {'action': 'use_item', 'actor': CASTER, 'item': spec.item, 'spell': spec.item_spell},
                  {'action': 'wait', 'ms': INTERNAL_COOLDOWN_SETTLE_MS}, observe(blocked_label),
                  {'action': 'wait', 'ms': spec.allowed_wait_ms}] +
                 cast_trigger_steps() +
                 [{'action': 'wait', 'ms': INTERNAL_COOLDOWN_SETTLE_MS}, observe(allowed_label)]}
    if spec.target == TARGET:
        scenario['creatures'] = [creature_fixture(class_file)]
    label = f'{spec.spell} behaviour_internal_cooldown'
    model = {'kind': 'internal_cooldown', 'first_label': first_label, 'blocked_label': blocked_label,
             'allowed_label': allowed_label, 'window_ms': spec.window_ms, 'quote': entry.quote}
    expectation = Expectation(label, BEHAVIOUR_INTERNAL_COOLDOWN, spec.spell, spec.trigger_spell, None,
                              str(spec.window_ms), prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def internal_cooldown_spec(entry: dict) -> InternalCooldownSpec:
    return InternalCooldownSpec(entry['spell'], entry['name'], entry['quote'], entry['window_ms'],
                                entry['trigger_spell'], entry['observe_spell'], entry['item'], entry['item_spell'],
                                entry['allowed_wait_ms'], entry.get('caster_health_pct', 50),
                                entry.get('target', CASTER))


MECHANIC_DR_RESET_MS = 15000
MECHANIC_GAP_MARGIN_MS = 2000
MECHANIC_LAND_ATTEMPTS = 3
MECHANIC_RETRY_WAIT_MS = 500
DURATION_RATIO_DISCRIMINATED = 0.10


@dataclass(frozen=True)
class MechanicDurationSpec:
    spell: int
    name: str
    quote: str
    expected_ratio: float
    vehicle_spell: int
    striker_entry: int = 36
    attempts: int = MECHANIC_LAND_ATTEMPTS
    margin_ms: int | None = None
    striker_melee_hit_bonus: bool = False
    variant: str | None = None


def duration_ratio_label(spec: MechanicDurationSpec) -> str:
    return f'{spec.spell} behaviour_duration_ratio' + (f' {spec.variant}' if spec.variant else '')


def mechanic_duration_label(spec: MechanicDurationSpec, moment: str) -> str:
    return f'{spec.spell} {spec.vehicle_spell} duration {moment}'


def mechanic_duration_time_label(label: str, moment: str) -> str:
    return f'{label} {moment} time'


def mechanic_duration_scenario(class_file: dict, spec: MechanicDurationSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'ratio', spec.quote, spec.expected_ratio)
    striker = {'id': STRIKER, 'owner': CASTER, 'entry': spec.striker_entry, 'level': class_file['level'],
              'health': STRIKER_HEALTH, 'distance': STRIKER_DISTANCE, 'reaction': 1, 'spell_hit_bonus': 100,
              **({'melee_hit_bonus': 100} if spec.striker_melee_hit_bonus else {})}
    before_label = mechanic_duration_label(spec, BEFORE)
    after_label = mechanic_duration_label(spec, AFTER)
    unreduced_ms = records.duration_ms(spec.vehicle_spell)
    gap_ms = int(unreduced_ms) + MECHANIC_DR_RESET_MS + MECHANIC_GAP_MARGIN_MS

    def phase(label: str) -> list[dict]:
        steps = [{'action': 'set_combat_avoidance', 'actor': CASTER, 'dodge': 0, 'parry': 0}]
        for attempt in range(spec.attempts):
            steps.append({'action': 'cast', 'actor': STRIKER, 'spell': spec.vehicle_spell, 'target': CASTER})
            if attempt < spec.attempts - 1:
                steps.append({'action': 'wait', 'label': f'{spec.spell} {label} land attempt {attempt + 1}',
                             'ms': MECHANIC_RETRY_WAIT_MS})
        timed = spec.margin_ms is not None
        if timed:
            steps.append(measurement(mechanic_duration_time_label(label, 'cast'), CASTER, 'game_time_ms'))
        steps.append({'action': 'wait', 'label': f'{spec.spell} {label} settle', 'ms': CAST_MARGIN_MS})
        steps.append(measurement(label, CASTER, 'aura_duration_ms', spell=spec.vehicle_spell))
        if timed:
            steps.append(measurement(mechanic_duration_time_label(label, 'read'), CASTER, 'game_time_ms'))
        return steps

    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour duration ratio',
        'contract': f'The caster\'s dodge and parry chance are forced to 0 (set_combat_avoidance, a Player-only '
                    f'fixture overriding Player::m_realDodge/m_realParry directly, the same fields '
                    f'Unit::MeleeSpellHitResult reads via GetUnitDodgeChance/GetUnitParryChance) before a striker '
                    f'(creature entry {spec.striker_entry}, spell_hit_bonus forced to 100) casts '
                    f'{spec.vehicle_spell} directly at the caster up to {spec.attempts} times '
                    f'(DmgClass SPELL_DAMAGE_CLASS_MELEE: spell_hit_bonus only removes the miss roll, not the '
                    f'separate dodge/parry roll of the melee combat table, so without this override a single cast '
                    f'could still land on no one; the retries stay as a safety margin, no longer load-bearing); '
                    f'{spec.vehicle_spell} does not stack and refreshes to its full duration on every landed '
                    f'cast, so whichever of the attempts lands last is what the final read reflects, with '
                    f'{MECHANIC_RETRY_WAIT_MS} ms between attempts), once before {spec.name} is learned and once '
                    f'after, reading the applied aura\'s aura_duration_ms each time (the live, decrementing '
                    f'remaining duration, consistent across both reads since each is taken after the same '
                    f'{CAST_MARGIN_MS} ms settle wait from the last attempt, with the judge\'s own margin sized '
                    f'on that settle window to absorb the ms-level jitter of exactly when each cast\'s effect '
                    f'actually lands), with a {gap_ms} ms gap between the two phases so the {spec.vehicle_spell} '
                    f'aura has fully expired and a {MECHANIC_DR_RESET_MS} ms margin has passed, a conservative '
                    f'allowance against this vehicle possibly carrying its own stock diminishing-returns '
                    f'reduction against a non-player caster (SpellMgr.cpp), which is not assumed to apply (each '
                    f'vehicle\'s actual diminishing-returns group must be checked on its own, not inferred from '
                    f'its mechanic alone) but costs nothing if it does not, so neither reading risks being '
                    f'itself diminished.',
        'players': [player_fixture(class_file)],
        'creatures': [striker],
        'steps': base_steps(class_file) + phase(before_label) +
                 [{'action': 'wait', 'label': f'{spec.spell} let the vehicle aura and its DR window expire',
                  'ms': gap_ms},
                 {'action': 'learn', 'actor': CASTER, 'spell': spec.spell}] + phase(after_label)}
    if spec.margin_ms is not None:
        scenario['contract'] += (f' Each phase reads the game time after its last cast and after its read. The '
                                 f'expected delta is the full {int(unreduced_ms)} ms DBC duration of '
                                 f'{spec.vehicle_spell} times (ratio - 1); the trial is void unless the before read '
                                 f'plus its elapsed time equals that full duration and both reads share one landing '
                                 f'offset, each within the margin of {spec.margin_ms} ms plus the run\'s tick '
                                 f'overshoot, and unmeasured unless that margin stays below '
                                 f'{DURATION_RATIO_DISCRIMINATED:.0%} of the expected delta.')
    label = duration_ratio_label(spec)
    model = {'kind': 'duration_ratio', 'before_label': before_label, 'after_label': after_label,
             'expected': spec.expected_ratio, 'quote': entry.quote, 'target_name': spec.name,
             'vehicle_spell': spec.vehicle_spell,
             **({'margin_ms': spec.margin_ms, 'full_duration_ms': int(unreduced_ms),
                 'times': {moment: [mechanic_duration_time_label(mechanic_duration_label(spec, moment), part)
                                    for part in ('cast', 'read')] for moment in (BEFORE, AFTER)}}
                if spec.margin_ms is not None else {})}
    expectation = Expectation(label, BEHAVIOUR_DURATION_RATIO, spec.spell, spec.vehicle_spell, None,
                              str(spec.expected_ratio), prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def mechanic_duration_spec(entry: dict) -> MechanicDurationSpec:
    if type(entry.get('striker_melee_hit_bonus', False)) is not bool:
        raise ValueError(f'{entry["spell"]} duration_ratio striker_melee_hit_bonus is a boolean')
    if entry.get('variant') is not None and (not isinstance(entry['variant'], str) or not entry['variant']):
        raise ValueError(f'{entry["spell"]} duration_ratio variant is a non-empty string')
    spec = MechanicDurationSpec(entry['spell'], entry['name'], entry['quote'], entry['expected_ratio'],
                                entry['vehicle_spell'], entry.get('striker_entry', 36),
                                entry.get('attempts', MECHANIC_LAND_ATTEMPTS), entry.get('margin_ms'),
                                entry.get('striker_melee_hit_bonus', False), entry.get('variant'))
    if type(spec.attempts) is not int or not 1 <= spec.attempts <= MECHANIC_LAND_ATTEMPTS \
            or spec.margin_ms is not None and (type(spec.margin_ms) is not int or spec.margin_ms < 0):
        raise ValueError(f'{spec.spell} duration_ratio lands its vehicle 1 to {MECHANIC_LAND_ATTEMPTS} times and '
                         f'states a margin_ms of 0 or more, not {spec.attempts!r} and {spec.margin_ms!r}')
    return spec


DEFAULT_DURATION_REFRESH_DECAY_MS = 4000
DEFAULT_DURATION_REFRESH_MARGIN_MS = 500


@dataclass(frozen=True)
class DurationRefreshSpec:
    spell: int
    name: str
    quote: str
    target_aura: int
    gating_aura: int
    gating_stacks: int
    apply_spell: int
    breaker_spell: int
    decay_ms: int = DEFAULT_DURATION_REFRESH_DECAY_MS
    refresh_margin_ms: int = DEFAULT_DURATION_REFRESH_MARGIN_MS


def duration_refresh_label(spec: DurationRefreshSpec, phase: str, moment: str) -> str:
    return f'{spec.target_aura} duration {phase} {moment}'


def duration_refresh_phase_steps(spec: DurationRefreshSpec, facts_apply, facts_breaker, phase: str) -> list[dict]:
    before_label = duration_refresh_label(spec, phase, BEFORE)
    after_label = duration_refresh_label(spec, phase, AFTER)
    return [
        {'action': 'set_aura', 'actor': CASTER, 'spell': spec.gating_aura, 'stacks': 1},
        *pay_power_steps(facts_apply.power_type, facts_apply.mana_cost),
        {'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.apply_spell},
        {'action': 'cast', 'actor': CASTER, 'spell': spec.apply_spell, 'target': TARGET},
        {'action': 'wait', 'label': f'{phase} decay', 'ms': spec.decay_ms},
        measurement(before_label, TARGET, 'aura_duration_ms', spell=spec.target_aura, caster=CASTER),
        {'action': 'set_aura', 'actor': CASTER, 'spell': spec.gating_aura, 'stacks': spec.gating_stacks},
        *pay_power_steps(facts_breaker.power_type, facts_breaker.mana_cost),
        {'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.breaker_spell},
        {'action': 'cast', 'actor': CASTER, 'spell': spec.breaker_spell, 'target': TARGET},
        measurement(after_label, TARGET, 'aura_duration_ms', spell=spec.target_aura, caster=CASTER),
    ]


def duration_refresh_scenario(class_file: dict, spec: DurationRefreshSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    full_duration_ms = records.duration_ms(spec.target_aura)
    entry = behaviour_entry(records, spec.spell, spec.name, 'duration_refresh', spec.quote, full_duration_ms)
    class_file = armed_for(class_file, records, spec.breaker_spell)
    facts_apply = facts_of(records, spec.apply_spell)
    facts_breaker = facts_of(records, spec.breaker_spell)
    target = creature_fixture(class_file)
    without_before = duration_refresh_label(spec, 'without', BEFORE)
    without_after = duration_refresh_label(spec, 'without', AFTER)
    with_before = duration_refresh_label(spec, 'with', BEFORE)
    with_after = duration_refresh_label(spec, 'with', AFTER)
    steps = base_steps(class_file) + [
        {'action': 'learn', 'actor': CASTER, 'spell': spec.apply_spell},
        {'action': 'learn', 'actor': CASTER, 'spell': spec.breaker_spell},
    ]
    steps += duration_refresh_phase_steps(spec, facts_apply, facts_breaker, 'without')
    steps.append({'action': 'learn', 'actor': CASTER, 'spell': spec.spell})
    steps += duration_refresh_phase_steps(spec, facts_apply, facts_breaker, 'with')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour duration refresh',
        'contract': f'No-combat with/without check: {spec.apply_spell} is cast on the target, left to decay '
                    f'{spec.decay_ms} ms, then {spec.breaker_spell} is cast at {spec.gating_stacks} stacks of '
                    f'{spec.gating_aura}; {spec.target_aura}\'s aura_duration_ms is read before and after the '
                    f'breaker cast, once before {spec.name} is learned (must keep decaying, no refresh) and once '
                    f'after (must return to within {spec.refresh_margin_ms} ms of its own {full_duration_ms:g} ms '
                    f'full duration, read from SpellDuration.dbc).',
        'players': [player_fixture(class_file)],
        'creatures': [target],
        'steps': steps}
    label = f'{spec.spell} behaviour_duration_refresh'
    model = {'kind': 'duration_refresh', 'without_before_label': without_before, 'without_after_label': without_after,
             'with_before_label': with_before, 'with_after_label': with_after, 'full_duration_ms': full_duration_ms,
             'refresh_margin_ms': spec.refresh_margin_ms, 'quote': entry.quote}
    expectation = Expectation(label, BEHAVIOUR_DURATION_REFRESH, spec.spell, spec.target_aura, None,
                              str(full_duration_ms), prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def duration_refresh_spec(entry: dict) -> DurationRefreshSpec:
    return DurationRefreshSpec(entry['spell'], entry['name'], entry['quote'], entry['target_aura'],
                               entry['gating_aura'], entry['gating_stacks'], entry['apply_spell'],
                               entry['breaker_spell'], entry.get('decay_ms', DEFAULT_DURATION_REFRESH_DECAY_MS),
                               entry.get('refresh_margin_ms', DEFAULT_DURATION_REFRESH_MARGIN_MS))


CHARGE_RECHARGE_TARGETS = frozenset({CASTER, TARGET, ALLY})
DEFAULT_CHARGE_RECHARGE_TOLERANCE = 0.05
RUN_DEFAULT_TIMEOUT_MS = 90000


@dataclass(frozen=True)
class ChargeRechargeSpec:
    spell: int
    name: str
    quote: str
    max_charges: int
    recharge_ms: int
    target: str = CASTER
    tolerance: float = DEFAULT_CHARGE_RECHARGE_TOLERANCE
    dummy_distance: float | None = None
    charge_at_cast_end: bool = False
    setup_casts: tuple[int, ...] = ()
    cancel_auras: tuple[int, ...] = ()
    unlearn: tuple[int, ...] = ()
    location: dict | None = None
    phase_auras: tuple[tuple[int, int, str, str], ...] = ()


def kind_location(entry: dict) -> dict | None:
    from metric_delta_options import location
    return None if entry.get(location.NAME) is None else location.parse(entry[location.NAME])


def located(scenario: dict, place: dict | None):
    if place is None:
        return
    scenario['location'] = dict(place)
    scenario['contract'] += (f' The scenario starts on map {place["map"]} at ({place["x"]:g}, {place["y"]:g}, '
                             f'{place["z"]:g}).')


def charge_recharge_label(spec: ChargeRechargeSpec, moment: str) -> str:
    return f'{spec.spell} spell_charges {moment}'


def charge_recharge_setup_steps(records: Records, spec: ChargeRechargeSpec) -> tuple[list[dict], list[str]]:
    steps, labels = [], []
    for spell in spec.setup_casts:
        setup_facts = facts_of(records, spell)
        label = f'{spec.spell} charge_recharge setup {spell} aura'
        labels.append(label)
        steps += [{'action': 'learn', 'actor': CASTER, 'spell': spell}] if spell != spec.spell else []
        steps += ([{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spell}]
                  + cast_gate_power_step(setup_facts) + required_aura_steps(setup_facts)
                  + [{'action': 'cast', 'actor': CASTER, 'spell': spell, 'target': CASTER},
                     {'action': 'wait', 'label': f'{spell} setup cast', 'ms': setup_facts.cast_time_ms + GCD_WAIT_MS},
                     measurement(label, CASTER, 'aura', spell=spell)])
    return steps, labels


def charge_recharge_cancel_steps(spec: ChargeRechargeSpec, moment: str) -> tuple[list[dict], list[str]]:
    steps, labels = [], []
    for aura in spec.cancel_auras:
        label = f'{spec.spell} charge_recharge cancel {aura} {moment}'
        labels.append(label)
        steps += [{'action': 'cancel_aura', 'actor': CASTER, 'spell': aura},
                  measurement(label, CASTER, 'aura', spell=aura)]
    return steps, labels


def charge_recharge_scenario(class_file: dict, spec: ChargeRechargeSpec) -> tuple[dict, list[Expectation]]:
    if spec.target not in CHARGE_RECHARGE_TARGETS:
        raise NotModelled(f'charge recharge target {spec.target!r} is not one of {sorted(CHARGE_RECHARGE_TARGETS)}')
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'charge_recharge', spec.quote, float(spec.max_charges))
    facts = facts_of(records, spec.spell)
    interval_ms = cast_interval(class_file, spec.spell)
    if spec.dummy_distance is not None and spec.target != TARGET:
        raise ValueError(f'{spec.spell} charge_recharge places a dummy distance only for a dummy target')
    placement = None if spec.dummy_distance is None else dummy_placement(records, spec.spell, spec.dummy_distance,
                                                                         None)
    returns = placement is not None and closes_distance(facts)
    if returns and placement > RELOCATE_STEP_LIMIT_YD:
        raise ValueError(f'{spec.spell} charge_recharge returns the caster {placement:g} yd after each charge, more '
                         f'than the {RELOCATE_STEP_LIMIT_YD:g} yd a relocate step moves')
    for field, spells in (('setup_casts', spec.setup_casts), ('cancel_auras', spec.cancel_auras),
                          ('unlearn', spec.unlearn)):
        if any(type(spell) is not int or spell < 1 for spell in spells) or len(set(spells)) != len(spells):
            raise ValueError(f'{spec.spell} charge_recharge {field} {list(spells)!r} are distinct spell ids')
    if spec.spell in spec.unlearn or set(spec.unlearn) & set(spec.setup_casts):
        raise ValueError(f'{spec.spell} charge_recharge unlearn {list(spec.unlearn)!r} keeps the charged spell and its '
                         f'setup casts')
    setup_steps, setup_labels = charge_recharge_setup_steps(records, spec)
    cancel_labels: list[str] = []

    def attempt_steps(first: bool = False, moment: str = '') -> list[dict]:
        steps = [{'action': 'relocate', 'actor': CASTER, 'dx': CHARGE_OFFSET_YD}] \
            if spec.target == ALLY and closes_distance(facts) else []
        if not first:
            cancels, labels = charge_recharge_cancel_steps(spec, moment)
            steps += cancels
            cancel_labels.extend(labels)
        if returns and not first:
            steps.append({'action': 'relocate', 'actor': CASTER, 'dx': -placement})
        if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
            steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
        steps += required_aura_steps(facts)
        steps += [phase_aura_step(aura) for aura in spec.phase_auras]
        cast = {'action': 'cast', 'actor': CASTER, 'spell': spec.spell}
        if spec.target != CASTER:
            cast['target'] = spec.target
        steps.append(cast)
        steps.append({'action': 'wait', 'ms': interval_ms})
        return steps

    initial_label = charge_recharge_label(spec, 'initial')
    attempt_labels = [charge_recharge_label(spec, f'after_attempt_{i}') for i in range(1, spec.max_charges + 1)]
    overcast_label = charge_recharge_label(spec, 'after_overcast')
    cast_failure_label = f'{spec.spell} cast_failure overcast'
    before_recharge_label = charge_recharge_label(spec, 'before_recharge')
    after_recharge_label = charge_recharge_label(spec, 'after_recharge')

    if spec.charge_at_cast_end and facts.cast_time_ms <= 0:
        raise ValueError(f'{spec.spell} charge_recharge charge_at_cast_end shifts the recharge clock by the cast time, '
                         f'but the spell is instant')
    consumed_after_ms = facts.cast_time_ms if spec.charge_at_cast_end else 0
    elapsed_since_first_charge_consumed_ms = (spec.max_charges + 1) * interval_ms - consumed_after_ms
    target_before_ms = spec.recharge_ms * (1.0 - spec.tolerance)
    target_after_ms = spec.recharge_ms * (1.0 + spec.tolerance)
    if elapsed_since_first_charge_consumed_ms >= target_before_ms:
        raise NotModelled(f'{spec.spell} spends {elapsed_since_first_charge_consumed_ms} ms casting its '
                          f'{spec.max_charges} charges and one over-cast attempt, which already reaches the '
                          f'{spec.tolerance:g} tolerance lower bound of its {spec.recharge_ms} ms recharge window')
    early_wait_ms = round(target_before_ms - elapsed_since_first_charge_consumed_ms)
    late_wait_ms = round(target_after_ms - elapsed_since_first_charge_consumed_ms) - early_wait_ms

    steps = [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}]
    steps += [{'action': 'unlearn', 'actor': CASTER, 'spell': spell} for spell in spec.unlearn]
    if spec.target == ALLY:
        steps.append({'action': 'group', 'actor': CASTER, 'target': ALLY})
    steps += setup_steps
    steps.append(measurement(initial_label, CASTER, 'spell_charges', spell=spec.spell))
    for index, label in enumerate(attempt_labels):
        steps += attempt_steps(index == 0, f'before_attempt_{index + 1}')
        steps.append(measurement(label, CASTER, 'spell_charges', spell=spec.spell))
    steps += attempt_steps(moment='before_overcast')
    steps.append(measurement(overcast_label, CASTER, 'spell_charges', spell=spec.spell))
    steps.append(measurement(cast_failure_label, CASTER, 'cast_failure', spell=spec.spell))
    steps.append({'action': 'wait', 'label': 'up to the recharge window', 'ms': early_wait_ms})
    steps.append(measurement(before_recharge_label, CASTER, 'spell_charges', spell=spec.spell))
    steps.append({'action': 'wait', 'label': 'through the recharge window', 'ms': late_wait_ms})
    steps.append(measurement(after_recharge_label, CASTER, 'spell_charges', spell=spec.spell))

    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour charge recharge',
        'contract': f'Spends all {spec.max_charges} native charges of {spec.spell} one cast at a time, confirms an '
                    f'over-cast attempt beyond the last charge is refused rather than granting a fourth, then '
                    f'brackets the {spec.recharge_ms} ms recharge window at +-{spec.tolerance * 100:g}% to prove '
                    f'one charge returns neither early nor late.',
        'players': [player_fixture(class_file)],
        'steps': base_steps(class_file) + steps}
    if spec.target == ALLY:
        scenario['players'].append({**player_fixture(class_file), 'id': ALLY})
    elif spec.target == TARGET:
        scenario['creatures'] = [creature_fixture(class_file) if placement is None
                                 else creature_fixture(class_file, placement)]
        if placement is not None:
            scenario['contract'] += dummy_placement_text(placement)
        if returns:
            scenario['contract'] += (f' {spec.spell} closes the distance, so the caster steps {placement:g} yd back '
                                     f'from the dummy before every cast after the first.')
    if consumed_after_ms:
        scenario['contract'] += (f' A charge is spent when the cast ends, so the recharge window is timed from '
                                 f'{consumed_after_ms} ms (the {spec.spell} cast time, SpellCastTimes.dbc) after the '
                                 f'first cast starts.')
    if spec.setup_casts:
        scenario['contract'] += (f' Before the first charge, {list(spec.setup_casts)} are cast for real on the caster '
                                 f'and their auras read on it; an absent aura makes the verdict unmeasured.')
    if spec.cancel_auras:
        scenario['contract'] += (f' Before every cast after the first, the caster cancels {list(spec.cancel_auras)} '
                                 f'and reads them gone; an aura still present makes the verdict unmeasured.')
    if spec.unlearn:
        scenario['contract'] += (f' The caster unlearns {list(spec.unlearn)} right after learning {spec.spell}, so '
                                 f'their modifiers leave the cast and recharge timing.')
    if spec.phase_auras:
        auras = [list(aura) for aura in spec.phase_auras]
        scenario['contract'] += (f' Right before every cast the harness sets the auras {auras} '
                                 f'([spell, stacks, on, by]), so a cast that needs them, such as a dispel of the '
                                 f'dummy\'s beneficial magic, is refused only for want of a charge.')
    located(scenario, spec.location)
    if waited_ms(scenario['steps']) >= RUN_DEFAULT_TIMEOUT_MS:
        timed(scenario, waited_ms(scenario['steps']))

    label = f'{spec.spell} behaviour_charge_recharge'
    model = {'kind': 'charge_recharge', 'initial_label': initial_label, 'attempt_labels': attempt_labels,
             'overcast_label': overcast_label, 'cast_failure_label': cast_failure_label,
             'before_recharge_label': before_recharge_label, 'after_recharge_label': after_recharge_label,
             'max_charges': spec.max_charges, 'recharge_ms': spec.recharge_ms, 'tolerance': spec.tolerance,
             'quote': entry.quote}
    if consumed_after_ms:
        model['consumed_after_ms'] = consumed_after_ms
    if setup_labels:
        model['setup_aura_labels'] = setup_labels
    if cancel_labels:
        model['cancel_aura_labels'] = cancel_labels
    expectation = Expectation(label, BEHAVIOUR_CHARGE_RECHARGE, spec.spell, spec.spell, None,
                              f'{spec.max_charges} charges, {spec.recharge_ms} ms recharge',
                              prose_rule(entry.quote, spec.spell), model)
    return scenario, [expectation]


def charge_recharge_spec(entry: dict) -> ChargeRechargeSpec:
    return ChargeRechargeSpec(entry['spell'], entry['name'], entry['quote'], entry['max_charges'],
                              entry['recharge_ms'], entry.get('target', CASTER),
                              entry.get('tolerance', DEFAULT_CHARGE_RECHARGE_TOLERANCE),
                              None if entry.get('dummy_distance') is None else float(entry['dummy_distance']),
                              charge_at_cast_end(entry), tuple(entry.get('setup_casts', ())),
                              tuple(entry.get('cancel_auras', ())), tuple(entry.get('unlearn', ())),
                              kind_location(entry), tuple(phase_aura(raw) for raw in entry.get('phase_auras', ())))


def charge_at_cast_end(entry: dict) -> bool:
    raw = entry.get('charge_at_cast_end', False)
    if not isinstance(raw, bool):
        raise ValueError(f'{entry["spell"]} charge_recharge charge_at_cast_end is true or false, not {raw!r}')
    return raw


HIT_RATIO_TRIALS = 60
HIT_RATIO_MINIMUM_SHARE = 0.5
HIT_RATIO_PILOT_TRIALS = 20
HIT_RATIO_ARMS = ('control', 'treatment')
HIT_RATIO_HEALTH_SETTLE_MS = 500


@dataclass(frozen=True)
class HitArm:
    auras: tuple[tuple[int, int], ...] = ()
    casts: tuple[int, ...] = ()
    learn: tuple[int, ...] = ()
    target_health_pct: int | None = None
    aura_amounts: tuple[tuple[int, int, int], ...] = ()
    target_aura_amounts: tuple[tuple[int, int, int], ...] = ()
    cast_routes: tuple[tuple[int, str, int | None], ...] = ()
    casts_wait_ms: int = 0
    auras_after_required: tuple[tuple[int, int], ...] = ()
    caster_health_pct: int | None = None
    owned_auras: tuple[tuple[int, int, int], ...] = ()
    gate: hit_ratio_owned.Gate | None = None
    retire: hit_ratio_owned.Retire | None = None
    cast_power: int | None = None
    target_auras: tuple[tuple[int, int], ...] = ()


HIT_ARM_FIELDS = frozenset({'auras', 'casts', 'learn', 'target_health_pct', 'aura_amounts', 'target_aura_amounts',
                            'casts_wait_ms', 'auras_after_required', 'caster_health_pct', hit_ratio_owned.AURAS,
                            hit_ratio_owned.GATE, hit_ratio_owned.RETIRE, 'cast_power', 'target_auras'})
HIT_ARM_ENTRY_HEALTH_KEYS = ('caster_health', 'caster_health_pct')
HIT_ARM_MAX_CASTS_WAIT_MS = 30000


HIT_ARM_CAST_KEYS = {'spell', 'target', 'power'}


def hit_arm_casts(raw: list) -> tuple[tuple[int, ...], tuple[tuple[int, str, int | None], ...]]:
    if all(not isinstance(item, dict) for item in raw):
        return tuple(int(spell) for spell in raw), ()
    routes = []
    for item in raw:
        item = item if isinstance(item, dict) else {'spell': item}
        unknown = set(item) - HIT_ARM_CAST_KEYS
        power = item.get('power')
        if unknown or 'spell' not in item or not isinstance(item.get('target', TARGET), str) or \
                (power is not None and (type(power) is not int or power < 0)):
            raise ValueError(f'a hit_ratio arm cast is a spell id or {{spell, target?, power?}} with a unit id target '
                             f'and a power of at least 0, not {item!r}')
        routes.append((int(item['spell']), item.get('target', TARGET), power))
    return tuple(spell for spell, _, _ in routes), tuple(routes)


def hit_arm_cast_steps(records: 'Records', arm: HitArm) -> list[dict]:
    if not arm.cast_routes:
        return [step for cast in arm.casts for step in hit_ratio_cast(records, cast, after_required=arm)]
    return [step for spell, target, power in arm.cast_routes
            for step in hit_ratio_cast(records, spell, CASTER, target, power, after_required=arm)]


def hit_arm_route_contract(spec) -> str:
    routed = {name: getattr(spec, name).cast_routes for name in HIT_RATIO_ARMS}
    if not any(routed.values()):
        return ''
    text = '; '.join(f'{name} casts ' + ', '.join(
        f'{spell} at {target}' + (f' with its power set to {power}' if power is not None else '')
        for spell, target, power in routes) for name, routes in routed.items() if routes)
    return f'; the arm casts are made by the caster at their stated targets ({text})'


@dataclass(frozen=True)
class HitRatioSpec:
    spell: int
    name: str
    quote: str
    expected: float
    observe_spell: int
    control: HitArm
    treatment: HitArm
    learn: tuple[int, ...] = ()
    trials: int = HIT_RATIO_TRIALS
    critical: bool | None = None
    force_crit: str | None = None
    target_health_pct: int | None = None
    label_suffix: str = ''
    metric: str = 'spell_damage_total'
    caster: str = CASTER
    target: str = TARGET
    fixture: tuple[tuple[str, int], ...] = ()
    warmup: tuple[int, ...] = ()
    off_hand_item: int | None = None
    swing_hand: int | None = None
    cast_spell: int | None = None
    cast_wait_ms: int = 0
    cast_power: int | None = None
    level: int | None = None
    target_entry: int | None = None
    refresh: bool = False
    expected_token: str = ''
    scale_auras: tuple[tuple[int, int], ...] = ()
    parts: int = 1
    rate: str = ''
    rate_spell: int | None = None
    expected_points: float | None = None
    ally_distance: float | None = None
    stated: tuple[float, tuple[float, ...]] | None = None
    stated_truncated: bool = False
    cast_unit_auras: tuple[tuple[int, int], ...] = ()
    target_auras: tuple[tuple[int, int], ...] = ()
    stated_band: bool = False
    clear_observed: bool = False
    dummy_distance: float | None = None
    control_residual: float | None = None
    versus: hit_ratio_versus.Versus | None = None
    caster_entry: int | None = None
    owned_auras: tuple[tuple[int, int, int], ...] = ()
    band_points: float | None = None
    void_on_cast_failure: bool = False
    warmup_power: int | None = None
    avoided_grant: hit_ratio_avoided.AvoidedGrant | None = None
    treatment_amounts: tuple[tuple[int, int, int], ...] = ()
    mean_ratio: dict | None = None
    second_hit_expected: float | None = None
    read_target: str | None = None
    stat_slope: dict | None = None
    restore_charges: bool = False
    relocate_before_cast: float | None = None
    stated_additive: bool = False
    swing_cast: int | None = None
    clear_target_diminishing: bool = False
    armor_probe_spell: int | None = None


ENGINE_AMOUNT_EPSILON = 1e-6


def engine_amount(amount: float) -> int:
    return int(amount + math.copysign(ENGINE_AMOUNT_EPSILON, amount))


def stated_ratio(bonus: float, parts: tuple[float, ...], truncated: bool = False, additive: bool = False) -> float:
    if additive:
        if truncated:
            return ((1 + sum(engine_amount(part * (1 + bonus / 100)) for part in parts) / 100)
                    / (1 + sum(parts) / 100))
        return (1 + sum(part * (1 + bonus / 100) for part in parts) / 100) / (1 + sum(parts) / 100)
    if truncated:
        return (math.prod(1 + engine_amount(part * (1 + bonus / 100)) / 100 for part in parts)
                / math.prod(1 + part / 100 for part in parts))
    return math.prod(1 + part * (1 + bonus / 100) / 100 for part in parts) / math.prod(1 + part / 100 for part in parts)


HIT_RATIO_METRICS = {'spell_damage_total': 'spell_damage_count', 'spell_heal_total': 'spell_heal_count',
                     'melee_damage_total': 'melee_damage_count', 'spell_energize_total': 'spell_energize_count'}
HIT_RATIO_WORDS = {'spell_damage_total': 'damage', 'spell_heal_total': 'heal', 'melee_damage_total': 'melee damage',
                   'spell_energize_total': 'energize'}
ENERGIZE_METRIC = 'spell_energize_total'
SWING_METRIC = 'melee_damage_total'
SWING_HANDS = frozenset({MAIN_HAND, 1})
SWING_SETTLE_MS = 100
HIT_RATIO_FIXTURE_STATS = frozenset({'attack_power', 'ranged_attack_power', 'spell_power', 'spell_hit_rating',
                                     'melee_hit_rating', 'ranged_hit_rating'})
HIT_RATIO_RATES = ('critical', 'proc', 'landed')
WEAPON_FORCE_CRIT = 'weapon'
HIT_RATIO_FORCE_CRIT_FIELDS = {**{name: (field,) for name, field in FORCE_CRIT_RATINGS.items()},
                               WEAPON_FORCE_CRIT: (FORCE_CRIT_RATINGS['melee'], FORCE_CRIT_RATINGS['ranged'])}
LANDED_COUNT_METRIC = 'spell_go_count'
SPELL_EFFECT_CHARGE = 96


def hit_ratio_fixture(raw: dict) -> tuple[tuple[str, int], ...]:
    unknown = set(raw) - HIT_RATIO_FIXTURE_STATS
    if unknown:
        raise ValueError(f'hit_ratio fixture fields {sorted(unknown)} are not {sorted(HIT_RATIO_FIXTURE_STATS)}')
    return tuple(sorted((name, int(value)) for name, value in raw.items()))


def hit_arm(raw: dict) -> HitArm:
    unknown = set(raw) - HIT_ARM_FIELDS
    if unknown:
        raise ValueError(f'hit_ratio arm fields {sorted(unknown)} are not {sorted(HIT_ARM_FIELDS)}')
    health = raw.get('target_health_pct')
    if health is not None and not 0 < int(health) < 100:
        raise ValueError(f'hit_ratio arm target health percent {health} must lie between 0 and 100')
    caster_health = raw.get('caster_health_pct')
    if caster_health is not None and (type(caster_health) is not int or not 0 < caster_health < 100):
        raise ValueError(f'hit_ratio arm caster_health_pct {caster_health!r} is a whole percent between 0 and 100')
    auras = tuple((int(spell), int(stacks)) for spell, stacks in raw.get('auras', ()))
    amounts = tuple((int(spell), int(effect), int(amount)) for spell, effect, amount in raw.get('aura_amounts', ()))
    if any(spell not in dict(auras) or not 0 <= effect < 3 for spell, effect, _ in amounts):
        raise ValueError(f'hit_ratio arm aura_amounts {list(amounts)} set an effect 0-2 of one of the arm\'s auras')
    target_amounts = tuple((int(spell), int(effect), int(amount))
                           for spell, effect, amount in raw.get('target_aura_amounts', ()))
    if any(not 0 <= effect < 3 for _, effect, _ in target_amounts) or \
            len({spell for spell, _, _ in target_amounts}) != len(target_amounts):
        raise ValueError(f'hit_ratio arm target_aura_amounts {list(target_amounts)} set one effect 0-2 of distinct '
                         f'auras')
    target_auras = tuple((int(spell), int(stacks)) for spell, stacks in raw.get('target_auras', ()))
    if any(spell < 1 or not 0 < stacks < 256 for spell, stacks in target_auras) \
            or len({spell for spell, _ in target_auras}) != len(target_auras):
        raise ValueError(f'hit_ratio arm target_auras {list(target_auras)} are [spell, stacks] of distinct spells with '
                         f'1 to 255 stacks')
    casts, routes = hit_arm_casts(list(raw.get('casts', ())))
    lead = raw.get('casts_wait_ms', 0)
    if type(lead) is not int or not 0 <= lead <= HIT_ARM_MAX_CASTS_WAIT_MS:
        raise ValueError(f'hit_ratio arm casts_wait_ms {lead!r} is a whole number of 0 to '
                         f'{HIT_ARM_MAX_CASTS_WAIT_MS} ms after the auras and casts of its arm')
    after = tuple((int(spell), int(stacks)) for spell, stacks in raw.get('auras_after_required', ()))
    if any(spell < 1 or stacks < 0 for spell, stacks in after) or len({spell for spell, _ in after}) != len(after):
        raise ValueError(f'hit_ratio arm auras_after_required {list(after)} are [spell, stacks] of distinct spells')
    power = raw.get('cast_power')
    if power is not None and (type(power) is not int or power < 0):
        raise ValueError(f'hit_ratio arm cast_power {power!r} is a whole power of at least 0')
    return HitArm(auras, casts, tuple(int(spell) for spell in raw.get('learn', ())),
                  None if health is None else int(health), amounts, target_amounts, routes, lead, after,
                  caster_health, hit_ratio_owned.parse_auras(raw.get(hit_ratio_owned.AURAS)),
                  hit_ratio_owned.parse_gate(raw.get(hit_ratio_owned.GATE)),
                  hit_ratio_owned.parse_retire(raw.get(hit_ratio_owned.RETIRE)), power, target_auras)


def checked_arm_leads(records: Records, spec: HitRatioSpec, observed: tuple[int, ...], swinging: bool) -> None:
    for name in HIT_RATIO_ARMS:
        arm = getattr(spec, name)
        if not (arm.casts_wait_ms or arm.auras_after_required):
            continue
        if swinging:
            raise ValueError(f'{spec.spell} hit_ratio {name} arm casts_wait_ms and auras_after_required precede an '
                             f'observed cast, not a swing')
        gated = [spell for spell in (*arm.casts, *observed) if facts_of(records, spell).caster_aura_spell]
        if arm.auras_after_required and not gated:
            raise ValueError(f'{spec.spell} hit_ratio {name} arm auras_after_required follow the required-aura steps '
                             f'of a cast, but no cast of the trial has a CasterAuraSpell')


def arm_lead_contract(records: Records, spec: HitRatioSpec, observed: tuple[int, ...]) -> str:
    parts = []
    for name in HIT_RATIO_ARMS:
        arm = getattr(spec, name)
        if arm.casts_wait_ms:
            after = f'its casts {list(arm.casts)}' if arm.casts else 'its auras'
            parts.append(f'the {name} arm waits {arm.casts_wait_ms} ms after {after} before the observed cast of '
                         f'every trial')
        if arm.auras_after_required:
            gated = [spell for spell in dict.fromkeys((*arm.casts, *observed))
                     if facts_of(records, spell).caster_aura_spell]
            parts.append(f'the {name} arm sets the auras {[list(aura) for aura in arm.auras_after_required]} after '
                         f'the required-aura step of {gated} (CasterAuraSpell '
                         f'{[facts_of(records, spell).caster_aura_spell for spell in gated]}) in every trial')
    return '; ' + '; '.join(parts) if parts else ''


def hit_ratio_label(spell: int, suffix: str = '') -> str:
    return f'{spell} {BEHAVIOUR_HIT_RATIO}' + (f' {suffix}' if suffix else '')


def hit_ratio_entry_label(entry: dict) -> str:
    return hit_ratio_label(entry['spell'], entry.get('label_suffix', ''))


def hit_ratio_reads(spec: HitRatioSpec, arm: str) -> list[tuple[str, str]]:
    base = f'{hit_ratio_label(spec.spell, spec.label_suffix)} {arm}'
    return [(f'{base} {mark} total', f'{base} {mark} count') for mark in ('start', *range(1, spec.trials + 1))]


def hit_ratio_second_reads(spec: HitRatioSpec, arm: str) -> list[tuple[str, str]]:
    base = f'{hit_ratio_label(spec.spell, spec.label_suffix)} {arm} second'
    return [(f'{base} {mark} total', f'{base} {mark} count') for mark in range(1, spec.trials + 1)]


def hit_ratio_target_armor_label(spec: HitRatioSpec, arm: str) -> str:
    return f'{hit_ratio_label(spec.spell, spec.label_suffix)} {arm} target armor'


def hit_ratio_armor_probe_label(spec: HitRatioSpec, arm: str) -> str:
    return f'{hit_ratio_target_armor_label(spec, arm)} armor_reduced_damage'


def hit_ratio_armor_reads(spec: HitRatioSpec, arm: str) -> list[dict]:
    if not hit_ratio_target_amounts(spec):
        return []
    probe = ([measurement(hit_ratio_armor_probe_label(spec, arm), CASTER, 'armor_reduced_damage',
                          spell=spec.armor_probe_spell, target=spec.target)]
             if spec.armor_probe_spell is not None else [])
    return [measurement(hit_ratio_target_armor_label(spec, arm), spec.target, 'armor')] + probe


def hit_ratio_target_amount_steps(spec: HitRatioSpec, arm: HitArm) -> list[dict]:
    return [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': 1, 'target': spec.target,
             'caster': CASTER, 'effect': effect, 'amount': amount}
            for spell, effect, amount in arm.target_aura_amounts]


def hit_ratio_arm_target_aura_steps(spec: HitRatioSpec, arm: HitArm) -> list[dict]:
    return [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks, 'target': spec.target,
             'caster': CASTER} for spell, stacks in arm.target_auras]


def hit_ratio_arm_target_auras(spec: HitRatioSpec) -> bool:
    return any(getattr(spec, name).target_auras for name in HIT_RATIO_ARMS)


def hit_ratio_target_amounts(spec: HitRatioSpec) -> bool:
    return any(getattr(spec, name).target_aura_amounts for name in HIT_RATIO_ARMS)


def hit_ratio_scale_label(spec: HitRatioSpec, arm: str, spell: int, effect: int) -> str:
    return f'{hit_ratio_label(spec.spell, spec.label_suffix)} {arm} scale {spell} e{effect}'


def hit_ratio_cast(records: Records, spell: int, actor: str = CASTER, target: str = TARGET,
                   power: int | None = None, *, after_required: HitArm | None = None,
                   preceding: list[dict] | None = None, restore_charges: bool = False) -> list[dict]:
    facts = facts_of(records, spell)
    steps = [{'action': 'restore_charges', 'actor': actor, 'spell': spell}] if restore_charges else []
    if power is not None:
        steps.append({'action': 'set_power', 'actor': actor, 'power': facts.power_type, 'value': power})
    elif facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
        steps.extend(pay_power_steps(facts.power_type, facts.mana_cost, actor))
    steps.append({'action': 'reset_cooldown', 'actor': actor, 'spell': spell})
    kept = [*preceding, *steps] if preceding is not None and actor == CASTER else None
    required = [{**step, 'actor': actor} for step in required_aura_steps(facts, kept)]
    steps += required
    if required and after_required is not None:
        steps += [{'action': 'set_aura', 'actor': actor, 'spell': aura, 'stacks': stacks}
                  for aura, stacks in after_required.auras_after_required]
    steps.append({'action': 'cast', 'actor': actor, 'spell': spell, 'target': target})
    steps.append({'action': 'wait', 'ms': max(GCD_WAIT_MS, facts.cast_time_ms + GCD_WAIT_MS)})
    return steps


def arm_cast_power(spec: HitRatioSpec, arm: HitArm) -> int | None:
    return spec.cast_power if arm.cast_power is None else arm.cast_power


def hit_ratio_steps(records: Records, spec: HitRatioSpec, swing_ms: int = 0) -> list[dict]:
    fields = (hit_ratio_swing_cast.fields(spec, TARGET) if spec.swing_cast is not None
              else {'hand': spec.swing_hand, 'glancing': False} if spec.swing_hand is not None
              else {'spell': spec.observe_spell} if spec.metric == ENERGIZE_METRIC
              else {'spell': spec.observe_spell, 'target': spec.read_target or spec.target})
    if spec.critical is not None:
        fields['critical'] = spec.critical
    if spec.caster_entry is not None:
        fields['caster_entry'] = spec.caster_entry
    total_metric, count_metric = spec.metric, HIT_RATIO_METRICS[spec.metric]
    event_fields = fields
    count_fields = fields
    if spec.rate:
        total_metric = count_metric
        fields = {key: value for key, value in fields.items() if key != 'critical'}
        event_fields = ({**fields, 'critical': True} if spec.rate == 'critical'
                        else fields if spec.rate == 'landed' else {**fields, 'spell': spec.rate_spell})
        count_fields = fields
        if spec.rate == 'landed':
            count_metric, count_fields = LANDED_COUNT_METRIC, {'spell': spec.observe_spell}

    def reads(labels: tuple[str, str]) -> list[dict]:
        cleared = ([{'action': 'set_aura', 'actor': CASTER, 'spell': spec.observe_spell, 'stacks': 0,
                     'target': spec.target, 'caster': spec.caster}] if spec.clear_observed else [])
        return cleared + [measurement(labels[0], spec.caster, total_metric, **event_fields),
                          measurement(labels[1], spec.caster, count_metric, **count_fields)]

    steps = []
    healed = []
    if spec.target_health_pct is not None:
        if not 0 < spec.target_health_pct < 100:
            raise ValueError(f'target health percent {spec.target_health_pct} must lie between 0 and 100')
        if spec.target == TARGET:
            steps += [{'action': 'set_health_pct', 'actor': CASTER, 'target': TARGET, 'pct': spec.target_health_pct},
                      {'action': 'wait', 'ms': HIT_RATIO_HEALTH_SETTLE_MS}]
        else:
            healed = [fixture_health_step(spec.target, spec.target_health_pct)]
    versus_prefix = hit_ratio_label(spec.spell, spec.label_suffix)
    if spec.versus is not None:
        steps += hit_ratio_versus.warmup_steps(spec.versus)
    if spec.avoided_grant is not None:
        steps += hit_ratio_avoided.engage_steps(spec.spell, spec.avoided_grant)
    for name in HIT_RATIO_ARMS:
        arm = getattr(spec, name)
        marks = hit_ratio_reads(spec, name)
        steps += [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in arm.learn]
        if spec.swing_hand is not None:
            swing_target = TARGET if spec.versus is None else hit_ratio_versus.target_of(name)
            steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks}
                      for spell, stacks in arm.auras]
            for spell in spec.warmup:
                steps += hit_ratio_cast(records, spell)
            steps += reads(marks[0])
            steps += [measurement(hit_ratio_scale_label(spec, name, spell, effect), CASTER, 'aura_amount', spell=spell,
                                  effect=effect) for spell, effect in spec.scale_auras]
            for trial in range(1, spec.trials + 1):
                if spec.refresh:
                    steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks}
                              for spell, stacks in arm.auras]
                steps += hit_ratio_arm_target_aura_steps(spec, arm)
                steps += hit_ratio_target_amount_steps(spec, arm)
                steps += hit_arm_cast_steps(records, arm)
                if spec.versus is not None:
                    steps += hit_ratio_versus.trial_steps(spec.versus, versus_prefix, name, trial)
                if spec.swing_cast is not None:
                    steps += hit_ratio_cast(records, spec.swing_cast, CASTER, swing_target, spec.cast_power)
                steps += [{'action': 'attack', 'actor': CASTER, 'target': swing_target},
                          {'action': 'wait', 'label': f'{name} swing {trial}', 'ms': swing_ms},
                          {'action': 'stop_attack', 'actor': CASTER},
                          {'action': 'wait', 'label': f'{name} swing {trial} settle', 'ms': SWING_SETTLE_MS}]
                steps += reads(marks[trial])
            steps += hit_ratio_armor_reads(spec, name)
            steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': 0} for spell, _ in arm.auras]
            steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': 0, 'target': spec.target,
                       'caster': CASTER} for spell, _, _ in arm.target_aura_amounts]
            steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': 0, 'target': spec.target,
                       'caster': CASTER} for spell, _ in arm.target_auras]
            steps += [{'action': 'unlearn', 'actor': CASTER, 'spell': spell} for spell in arm.learn]
            if spec.versus is not None and name == HIT_RATIO_ARMS[-1]:
                steps += hit_ratio_versus.dummy_steps(versus_prefix)
            continue
        steps += hit_ratio_owned.retire_steps(records, arm, name, versus_prefix, hit_ratio_cast)
        if spec.warmup:
            steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks}
                      for spell, stacks in arm.auras]
            for spell in spec.warmup:
                steps += healed + hit_ratio_cast(records, spell, spec.caster, spec.target, spec.warmup_power)
        steps += hit_ratio_owned.gate_steps(records, arm, name, versus_prefix, hit_ratio_cast)
        steps += reads(marks[0])
        for trial in range(1, spec.trials + 1):
            if arm.caster_health_pct is not None:
                steps.append(fixture_health_step(CASTER, arm.caster_health_pct))
            steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks}
                      for spell, stacks in arm.auras]
            steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': dict(arm.auras)[spell],
                       'effect': effect, 'amount': amount} for spell, effect, amount in arm.aura_amounts]
            steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks,
                       **({'target': spec.caster} if spec.caster != CASTER else {})}
                      for spell, stacks in spec.cast_unit_auras]
            steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks, 'owned_entry': entry}
                      for spell, stacks, entry in spec.owned_auras]
            steps += hit_ratio_owned.aura_steps(arm)
            steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks, 'target': spec.target,
                       'caster': CASTER} for spell, stacks in spec.target_auras]
            steps += hit_ratio_arm_target_aura_steps(spec, arm)
            steps += hit_ratio_target_amount_steps(spec, arm)
            if spec.clear_target_diminishing:
                steps.append({'action': 'clear_diminishing', 'actor': CASTER, 'target': spec.target})
            steps += hit_arm_cast_steps(records, arm)
            if arm.casts_wait_ms:
                steps.append({'action': 'wait', 'label': f'{name} trial {trial} lead', 'ms': arm.casts_wait_ms})
            if arm.target_health_pct is not None:
                steps += [{'action': 'set_health', 'actor': TARGET,
                           'value': arm.target_health_pct * DUMMY_HEALTH // 100},
                          {'action': 'wait', 'ms': HIT_RATIO_HEALTH_SETTLE_MS}]
            if spec.avoided_grant is not None:
                steps += hit_ratio_avoided.trial_steps(spec.spell, spec.avoided_grant, versus_prefix, name, trial)
            if name == 'treatment':
                steps += [measurement(hit_ratio_amounts.label(versus_prefix, spell, effect, trial), spec.caster,
                                      'aura_amount', spell=spell, effect=effect)
                          for spell, effect, _ in spec.treatment_amounts]
            if spec.stat_slope is not None:
                for read in hit_ratio_stat_slope.reads(spec.stat_slope):
                    metric, read_fields = hit_ratio_stat_slope.read_step(
                        spec.stat_slope, read, spec.observe_spell, spec.target,
                        int(records.field('Spell', spec.observe_spell, 'DmgClass')))
                    steps.append(measurement(hit_ratio_stat_slope.label(versus_prefix, name, read, trial),
                                             hit_ratio_stat_slope.read_actor(read, CASTER, spec.target),
                                             metric, **read_fields))
            if spec.relocate_before_cast is not None:
                steps.append({'action': 'relocate', 'actor': CASTER, 'dx': spec.relocate_before_cast})
            steps += healed + hit_ratio_cast(records, spec.cast_spell or spec.observe_spell, spec.caster, spec.target,
                                             arm_cast_power(spec, arm), after_required=arm, preceding=steps,
                                             restore_charges=spec.restore_charges)
            arms = {arm_name: getattr(spec, arm_name) for arm_name in HIT_RATIO_ARMS}
            steps += hit_ratio_owned.trial_gate_steps(arms, arm, name, versus_prefix, trial, reads)
            if spec.cast_wait_ms:
                steps.append({'action': 'wait', 'label': f'{name} trial {trial} hits', 'ms': spec.cast_wait_ms})
            if trial == spec.trials and not spec.clear_observed and spec.second_hit_expected is None:
                steps.append({'action': 'wait', 'label': f'{name} drain', 'ms': DRAIN_MS})
            steps += reads(marks[trial])
            if spec.second_hit_expected is not None:
                second_marks = hit_ratio_second_reads(spec, name)
                steps += healed + hit_ratio_cast(records, spec.observe_spell, spec.caster, spec.target,
                                                 arm_cast_power(spec, arm), after_required=arm,
                                                 restore_charges=spec.restore_charges)
                if spec.cast_wait_ms:
                    steps.append({'action': 'wait', 'label': f'{name} trial {trial} second hits',
                                  'ms': spec.cast_wait_ms})
                if trial == spec.trials and not spec.clear_observed:
                    steps.append({'action': 'wait', 'label': f'{name} drain', 'ms': DRAIN_MS})
                steps += reads(second_marks[trial - 1])
        steps += hit_ratio_armor_reads(spec, name)
        steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': 0} for spell, _ in arm.auras]
        steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': 0, 'target': spec.target,
                   'caster': CASTER} for spell, _, _ in arm.target_aura_amounts]
        steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': 0, 'target': spec.target,
                   'caster': CASTER} for spell, _ in arm.target_auras]
        steps += [{'action': 'unlearn', 'actor': CASTER, 'spell': spell} for spell in arm.learn]
    return steps


def waited_ms(steps: list[dict]) -> int:
    return sum(step.get('ms', 0) for step in steps if step['action'] == 'wait')


def hit_ratio_trial_limit(class_file: dict, spec: HitRatioSpec, swing_ms: int = 0) -> int:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    one_steps = hit_ratio_steps(records, replace(spec, trials=1), swing_ms)
    two_steps = hit_ratio_steps(records, replace(spec, trials=2), swing_ms)
    one, two = waited_ms(one_steps), waited_ms(two_steps)
    per_trial = two - one
    limit = max(1, (MAX_SCENARIO_MS - TIMEOUT_MARGIN_MS - (one - per_trial)) // per_trial)
    lasting = hit_ratio_owned.lasting_limit(spec.spell, {name: getattr(spec, name) for name in HIT_RATIO_ARMS},
                                            hit_ratio_label(spec.spell, spec.label_suffix), one_steps, two_steps)
    return limit if lasting is None else max(1, min(limit, lasting))


def hit_ratio_level_value(records: Records, class_file: dict, spec: HitRatioSpec) -> float:
    skills = {line: SKILL_PER_LEVEL * class_file['level'] for line in class_file.get('skill_lines', [])}
    values = set()
    for stat in (0.0, 100.0):
        caster = CasterStats(class_file['level'], stat, stat, {school: stat for school in range(7)},
                             {index: stat for index in range(5)}, skills, race=class_file['race'],
                             class_id=class_file['class_id'])
        readout = Tooltip(records, spec.spell, caster).read(records.field('Spell', spec.spell, 'Description[enUS]'))
        values |= {value.value for value in readout.values if value.text == spec.expected_token}
    if len(values) != 1:
        raise NotModelled(f'{spec.spell} hit_ratio expected_token {spec.expected_token!r} reads {sorted(values)}, not '
                          f'one value at level {class_file["level"]} whatever the stats')
    return values.pop()


def hit_ratio_scenario(class_file: dict, spec: HitRatioSpec) -> tuple[dict, list[Expectation]]:
    if spec.trials < 1:
        raise ValueError(f'{spec.spell} hit_ratio needs at least one trial')
    if spec.level is not None:
        if not 0 < spec.level <= class_file['level']:
            raise ValueError(f'{spec.spell} hit_ratio level {spec.level} lies above the class level '
                             f'{class_file["level"]} or below 1')
        class_file = {**class_file, 'level': spec.level}
    if spec.parts < 1:
        raise ValueError(f'{spec.spell} hit_ratio needs at least one part')
    if spec.rate and (spec.rate not in HIT_RATIO_RATES or spec.expected_points is None or spec.expected_token
                      or (spec.rate == 'proc') != (spec.rate_spell is not None) or spec.critical is not None):
        raise ValueError(f'{spec.spell} hit_ratio rate {spec.rate!r} is one of {HIT_RATIO_RATES}, states '
                         f'expected_points, no expected_token or critical filter, and a rate_spell exactly for proc')
    if spec.rate == 'landed' and (spec.metric != 'spell_damage_total' or spec.swing_hand is not None
                                  or spec.cast_spell is not None or spec.caster != CASTER):
        raise ValueError(f'{spec.spell} hit_ratio rate landed reads the damage hits of the observed spell cast by '
                         f'the caster over its cast count, with no swings or other cast spell')
    if spec.warmup_power is not None and (not spec.warmup or spec.warmup_power < 1):
        raise ValueError(f'{spec.spell} hit_ratio warmup_power sets a positive power before each warmup cast')
    if spec.restore_charges and (spec.swing_hand is not None or spec.caster != CASTER):
        raise ValueError(f'{spec.spell} hit_ratio restore_charges restores the player\'s charges of its trial cast, '
                         f'with no swings')
    if spec.relocate_before_cast is not None and (spec.swing_hand is not None or spec.caster != CASTER
                                                  or spec.target != TARGET or spec.second_hit_expected is not None):
        raise ValueError(f'{spec.spell} hit_ratio relocate_before_cast moves the player before each observed cast at '
                         f'the dummy, with no swings and no second cast')
    if spec.clear_target_diminishing and (spec.swing_hand is not None or spec.target == spec.caster):
        raise ValueError(f'{spec.spell} hit_ratio clear_target_diminishing clears the diminishing returns of the '
                         f'cast target before each trial\'s casts, which needs a cast target other than the casting '
                         f'unit and no swings')
    if (spec.expected_token or spec.scale_auras) and spec.swing_hand is None:
        raise ValueError(f'{spec.spell} hit_ratio judges a flat expected_token on swings only')
    if spec.scale_auras and not spec.expected_token:
        raise ValueError(f'{spec.spell} hit_ratio scale_auras scale a flat expected_token')
    if spec.control == spec.treatment and spec.versus is None:
        raise ValueError(f'{spec.spell} hit_ratio arms are identical; the contrast would measure nothing')
    if spec.versus is not None and (spec.swing_hand != MAIN_HAND or spec.expected_token or spec.rate
                                    or spec.stated or spec.target_entry is not None):
        raise ValueError(f'{spec.spell} hit_ratio {hit_ratio_versus.NAME} judges main-hand swings, without an '
                         f'expected_token, rate, stated parts or target_entry')
    hit_ratio_avoided.check(spec)
    if spec.stat_slope is not None:
        hit_ratio_stat_slope.check(spec.spell, spec.stat_slope, spec.expected, {
            'swing_hand': spec.swing_hand is not None, 'rate': bool(spec.rate), 'versus': spec.versus is not None,
            'expected_token': bool(spec.expected_token), 'stated': spec.stated is not None,
            'mean_ratio': spec.mean_ratio is not None, 'second_hit_expected': spec.second_hit_expected is not None,
            'control_residual': spec.control_residual is not None, 'band_points': spec.band_points is not None,
            'caster': spec.caster != CASTER})
        slope_records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
        hit_ratio_stat_slope.check_damage_class(spec.spell, spec.stat_slope, spec.observe_spell,
                                                int(slope_records.field('Spell', spec.observe_spell, 'DmgClass')))
        hit_ratio_stat_slope.check_armor(spec.spell, spec.stat_slope, spec.observe_spell,
                                         int(slope_records.field('Spell', spec.observe_spell, 'SchoolMask')))
        if hit_ratio_stat_slope.spell_path(spec.stat_slope):
            effect = spec.stat_slope[hit_ratio_stat_slope.DONE_EFFECT]
            hit_ratio_stat_slope.check_done_effect(
                spec.spell, spec.stat_slope, spec.observe_spell,
                int(slope_records.field('Spell', spec.observe_spell, f'Effect[{effect}]')))
    if spec.mean_ratio is not None and (spec.swing_hand is not None or spec.rate or spec.versus is not None
                                        or spec.expected_token or spec.stated is not None):
        raise ValueError(f'{spec.spell} hit_ratio {hit_ratio_mean_ratio.NAME} compares plain per-hit means: no swings, '
                         f'rate, versus, expected_token or stated parts')
    if spec.treatment_amounts and (spec.swing_hand is not None or spec.rate):
        raise ValueError(f'{spec.spell} hit_ratio {hit_ratio_amounts.NAME} reads the caster\'s aura amounts before '
                         f'each treatment observed cast, with no swings or rate')
    if spec.force_crit is not None and spec.force_crit not in HIT_RATIO_FORCE_CRIT_FIELDS:
        raise ValueError(f'{spec.spell} force_crit {spec.force_crit!r} is not one of '
                         f'{sorted(HIT_RATIO_FORCE_CRIT_FIELDS)}')
    if spec.metric not in HIT_RATIO_METRICS:
        raise ValueError(f'{spec.spell} hit_ratio metric {spec.metric!r} is not one of {sorted(HIT_RATIO_METRICS)}')
    if spec.metric == ENERGIZE_METRIC and (spec.critical is not None or spec.force_crit is not None
                                           or spec.rate == 'critical'):
        raise ValueError(f'{spec.spell} hit_ratio reads energizes, which carry no critical flag')
    swinging = spec.swing_hand is not None
    swing_metric = SWING_METRIC if spec.swing_cast is None else hit_ratio_swing_cast.METRIC
    if swinging != (spec.metric == swing_metric) or (swinging and spec.swing_hand not in SWING_HANDS):
        raise ValueError(f'{spec.spell} hit_ratio reads {swing_metric} exactly when it sets a swing_hand of '
                         f'{sorted(SWING_HANDS)}, here metric {spec.metric!r} and swing_hand {spec.swing_hand!r}')
    arm_health = any(getattr(spec, name).target_health_pct is not None for name in HIT_RATIO_ARMS)
    if arm_health and (swinging or spec.target != TARGET or spec.target_health_pct is not None):
        raise ValueError(f'{spec.spell} hit_ratio arm target health holds the dummy, without swings or a scenario '
                         f'target health')
    if swinging and (spec.caster != CASTER or spec.target != TARGET or spec.target_health_pct):
        raise ValueError(f'{spec.spell} hit_ratio swings at the dummy from the caster, with no target health')
    caster_healths = [getattr(spec, name).caster_health_pct for name in HIT_RATIO_ARMS]
    if any(health is not None for health in caster_healths) and (
            None in caster_healths or swinging or spec.caster != CASTER
            or (spec.target == CASTER and spec.target_health_pct is not None)):
        raise ValueError(f'{spec.spell} hit_ratio arm caster_health_pct sets the casting player\'s health in both arms '
                         f'before every trial, without swings, another casting unit or a target health on the caster')
    if swinging and spec.swing_hand and spec.off_hand_item is None:
        raise ValueError(f'{spec.spell} hit_ratio reads off-hand swings without an off_hand_item')
    if (spec.cast_spell is None and spec.cast_wait_ms and swinging) or (spec.cast_spell is not None and swinging) or \
            spec.cast_spell == spec.observe_spell or spec.cast_wait_ms < 0:
        raise ValueError(f'{spec.spell} hit_ratio casts {spec.cast_spell} to read the hits of another spell, with a '
                         f'non-negative cast_wait_ms and no swings')
    if spec.second_hit_expected is not None and (
            swinging or spec.rate or spec.expected_token or spec.versus is not None or spec.cast_spell is not None
            or spec.clear_observed or spec.second_hit_expected <= 0):
        raise ValueError(f'{spec.spell} hit_ratio second_hit_expected {spec.second_hit_expected!r} needs a positive '
                         f'ratio on a plain observed-spell cast, without swings, rate, expected_token, versus, '
                         f'cast_spell or clear_observed')
    if spec.cast_unit_auras and swinging:
        raise ValueError(f'{spec.spell} hit_ratio cast_unit_auras hold a fixture on a casting unit, not a swing')
    if spec.read_target is not None and (spec.read_target != CASTER or spec.metric != 'spell_heal_total'
                                         or spec.caster != CASTER or spec.target == CASTER or spec.rate
                                         or spec.caster_entry is not None):
        raise ValueError(f'{spec.spell} hit_ratio read_target {spec.read_target!r} reads the heals the caster\'s own '
                         f'casts at another target give the caster, so it is "{CASTER}" with spell_heal_total, the '
                         f'caster as reader and cast unit, no rate and no caster_entry')
    if hit_ratio_target_amounts(spec) and (spec.target == CASTER or (swinging and spec.versus is not None)):
        raise ValueError(f'{spec.spell} hit_ratio target_aura_amounts set an arm fixture on the cast or swing target, '
                         f'not on the caster or a versus pair')
    if spec.armor_probe_spell is not None and not hit_ratio_target_amounts(spec):
        raise ValueError(f'{spec.spell} hit_ratio armor_probe_spell reads the armor the caster meets on an arm '
                         f'target_aura_amounts fixture, which no arm sets')
    if spec.target_auras and (swinging or spec.target == CASTER):
        raise ValueError(f'{spec.spell} hit_ratio target_auras hold a fixture on the cast target, not on the caster '
                         f'or a swing')
    if hit_ratio_arm_target_auras(spec) and (spec.target == CASTER or (swinging and spec.versus is not None)):
        raise ValueError(f'{spec.spell} hit_ratio arm target_auras set an arm fixture on the cast or swing target, '
                         f'not on the caster or a versus pair')
    if spec.clear_observed and (swinging or spec.target == spec.caster or spec.rate):
        raise ValueError(f'{spec.spell} hit_ratio clear_observed removes the observed spell\'s aura from the cast '
                         f'target before each read, which needs a cast target other than the caster and no swings '
                         f'or rate')
    if spec.caster_entry is not None and (swinging or spec.rate or spec.metric != 'spell_damage_total' or
                                          spec.caster != CASTER):
        raise ValueError(f'{spec.spell} hit_ratio caster_entry reads the spell damage of the caster\'s owned creature '
                         f'of that entry, which needs spell_damage_total, the caster as reader, and no swings or rate')
    hit_ratio_owned.check(spec.spell, {name: getattr(spec, name) for name in HIT_RATIO_ARMS}, spec.caster_entry,
                          swinging, spec.second_hit_expected is not None, spec.warmup)
    if spec.owned_auras and (spec.caster_entry is None or any(
            spell < 1 or stacks < 1 or entry != spec.caster_entry for spell, stacks, entry in spec.owned_auras)):
        raise ValueError(f'{spec.spell} hit_ratio owned_auras [spell, stacks, entry] hold a fixture on the owned '
                         f'creature whose hits are read, so each names the caster_entry with a spell and stacks')
    exclusion = None if spec.control_residual is None else {'residual': spec.control_residual}
    control_excluded.check(spec.spell, (spec.expected - 1) * 100, exclusion,
                           not (spec.rate or spec.expected_token or spec.stated))
    if spec.ally_distance is not None and (ALLY not in (spec.caster, spec.target) or spec.ally_distance < 0):
        raise ValueError(f'{spec.spell} hit_ratio groups the ally at {spec.ally_distance} yd, which needs the ally as '
                         f'its caster or target and a distance not below 0')
    routed_units = {CASTER, TARGET} | ({ALLY} if ALLY in (spec.caster, spec.target) else set())
    unrouted = sorted({target for name in HIT_RATIO_ARMS for _, target, _ in getattr(spec, name).cast_routes}
                      - routed_units)
    if unrouted:
        raise ValueError(f'{spec.spell} hit_ratio arm casts target {unrouted}, not a unit of its scenario '
                         f'{sorted(routed_units)}')
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    hit_ratio_swing_cast.check(records, spec)
    if spec.relocate_before_cast is not None:
        cast_spell = spec.cast_spell or spec.observe_spell
        if not any(records.field('Spell', cast_spell, f'Effect[{effect}]') == SPELL_EFFECT_CHARGE
                   for effect in range(3)):
            raise ValueError(f'{spec.spell} hit_ratio relocate_before_cast requires SPELL_EFFECT_CHARGE on '
                             f'{cast_spell} to return the caster to the dummy')
    if spec.armor_probe_spell is not None and records.field('Spell', spec.armor_probe_spell, 'SchoolMask') != 1:
        raise ValueError(f'{spec.spell} hit_ratio armor_probe_spell {spec.armor_probe_spell} is not a physical spell')
    entry = behaviour_entry(records, spec.spell, spec.name, 'hit_ratio', spec.quote, spec.expected)
    checked_arm_leads(records, spec, () if swinging else (spec.cast_spell or spec.observe_spell,), swinging)
    if spec.off_hand_item is not None:
        off_hand = off_hand_weapon(class_file, spec.off_hand_item)
        one_handed = one_hand_main(class_file)
        if one_handed is None:
            raise NotModelled(f'{spec.spell} hit_ratio dual wields, which needs a one-handed main-hand weapon in '
                              f'the class file')
        class_file = one_handed
        equip = off_hand_steps(spec.off_hand_item, tuple(off_hand.get('grants', ())))
    else:
        off_hand, equip = None, []
        if not swinging:
            class_file = armed_for(class_file, records, spec.cast_spell or spec.observe_spell)
    swing_ms = (off_hand['speed_ms'] if spec.swing_hand else swing_interval(class_file)) if swinging else 0
    learned = (*spec.learn, *spec.control.casts, *spec.treatment.casts, *spec.warmup,
               *(() if spec.swing_cast is None else (spec.swing_cast,)))
    observed = [] if swinging else [{'action': 'learn', 'actor': spec.caster,
                                     'spell': spec.cast_spell or spec.observe_spell}]
    grouped = ([] if spec.ally_distance is None else [{'action': 'group', 'actor': CASTER, 'target': ALLY}]
               + relocate_steps(ALLY, spec.ally_distance))
    steps = (equip + observed +
             [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in dict.fromkeys(learned)
              if swinging or spell != (spec.cast_spell or spec.observe_spell) or spec.caster != CASTER] +
             grouped + hit_ratio_steps(records, spec, swing_ms))
    waited = waited_ms(steps)
    if waited + TIMEOUT_MARGIN_MS > MAX_SCENARIO_MS:
        raise NotModelled(f'{spec.spell} hit_ratio waits {waited} ms over {spec.trials} trials, beyond one '
                          f'scenario\'s {MAX_SCENARIO_MS} ms; at most '
                          f'{hit_ratio_trial_limit(class_file, spec, swing_ms)} trials fit')
    player = {**player_fixture(class_file), **dict(spec.fixture)}
    if spec.force_crit is not None:
        player.update({field: FORCED_CRIT_RATING for field in HIT_RATIO_FORCE_CRIT_FIELDS[spec.force_crit]})
    critical = '' if spec.critical is None else f', counting only hits with critical={spec.critical}'
    if spec.force_crit == WEAPON_FORCE_CRIT:
        critical += (f' (melee_crit_rating and ranged_crit_rating {FORCED_CRIT_RATING}: a damage class 2 or 3 spell '
                     f'rolls the crit of its attack type, Unit::SpellDoneCritChance)')
    suffix = f' {spec.label_suffix}' if spec.label_suffix else ''
    ally = {**player_fixture(class_file), 'id': ALLY, **(dict(spec.fixture) if spec.caster == ALLY else {})}
    players = [player] + ([ally] if ALLY in (spec.caster, spec.target) else [])
    distance = dummy_placement(records, spec.spell, spec.dummy_distance,
                               None if swinging or spec.target != TARGET else spec.cast_spell or spec.observe_spell)
    observed_text = (f'{spec.trials} {"off-hand" if spec.swing_hand else "main-hand"} swing intervals of '
                     f'{swing_ms} ms at {spec.target}' if swinging
                     else f'{spec.trials} casts of {spec.cast_spell}, each followed by {spec.cast_wait_ms} ms for the '
                          f'hits of {spec.observe_spell}, by {spec.caster} at {spec.target}' if spec.cast_spell
                     else f'{spec.trials} casts of {spec.observe_spell} by {spec.caster} at {spec.target}'
                          + (f', each followed by {spec.cast_wait_ms} ms for its periodic hits' if spec.cast_wait_ms
                             else ''))
    wielded = f', off-hand item {spec.off_hand_item} equipped' if spec.off_hand_item is not None else ''
    if spec.ally_distance is not None:
        wielded += f', the ally grouped with the caster and {spec.ally_distance:g} yd away'
    if spec.control.learn or spec.treatment.learn:
        wielded += (f', the spells {list(spec.control.learn)} / {list(spec.treatment.learn)} learned for their own arm '
                    f'only')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour hit ratio{suffix}',
        'contract': f'{observed_text} per arm{wielded}, '
                    f'control first, with the '
                    f'arm\'s auras {list(spec.control.auras)} / {list(spec.treatment.auras)} set and its casts '
                    f'{list(spec.control.casts)} / {list(spec.treatment.casts)} made before every observed cast, '
                    f'the cumulative {HIT_RATIO_WORDS[spec.metric]} and hit count read after every trial{critical}; '
                    + (f'the per-hit mean '
                       f'of the treatment arm over the control arm must give the stated bonus of '
                       f'{(spec.expected - 1) * 100:+g}%' if spec.versus is None and spec.stat_slope is None
                       else 'the per-hit difference of the treatment arm over the control arm is judged against the '
                            'modelled versus difference' if spec.versus is not None
                       else 'the per-hit difference of the treatment arm over the control arm is judged against the '
                            'stat slope'),
        'players': players,
        'creatures': ([{**creature_fixture(class_file, distance),
                        **({'entry': spec.target_entry} if spec.target_entry is not None else {})}]
                      if spec.versus is None else
                      hit_ratio_versus.creatures(creature_fixture(class_file, distance), spec.versus,
                                                 class_file['level']))
                     + ([] if spec.avoided_grant is None else
                        hit_ratio_avoided.creatures(class_file, spec.spell, spec.avoided_grant)),
        'steps': base_steps(class_file) + steps,
        'timeout_ms': waited + TIMEOUT_MARGIN_MS}
    if distance != DUMMY_DISTANCE:
        scenario['contract'] += f'; the dummy stands {distance:g} yd from the caster'
    scenario['contract'] += hit_arm_route_contract(spec)
    if spec.control.cast_power is not None:
        scenario['contract'] += (f'; the caster\'s power is set to {spec.control.cast_power} / '
                                 f'{spec.treatment.cast_power} before every control / treatment observed cast')
    if spec.control.caster_health_pct is not None:
        scenario['contract'] += (f'; the caster is set to {spec.control.caster_health_pct}% / '
                                 f'{spec.treatment.caster_health_pct}% of a {FIXTURE_MAX_HEALTH} health maximum at '
                                 f'the start of every control / treatment trial, before the arm\'s auras')
    if not swinging:
        scenario['contract'] += arm_lead_contract(records, spec, (spec.cast_spell or spec.observe_spell,))
    if spec.restore_charges:
        scenario['contract'] += restore_charges_contract(spec.cast_spell or spec.observe_spell)
    if spec.clear_target_diminishing:
        scenario['contract'] += (f'; at the start of every trial of both arms, after the arm\'s auras and before its '
                                 f'casts, the diminishing returns of {spec.target} are cleared (the harness '
                                 f'clear_diminishing step), so each control effect cast at it lands at its full '
                                 f'duration instead of a diminished one or immunity')
    if spec.relocate_before_cast is not None:
        scenario['contract'] += (f'; right before every observed cast of {spec.cast_spell or spec.observe_spell} the '
                                 f'caster is moved {spec.relocate_before_cast:g} yd along x from where it stands, '
                                 f'facing unchanged (the dummy stands on +x), so a charge among the earlier casts does '
                                 f'not leave the caster too close for the next one')
    if spec.expected_token:
        delta = hit_ratio_level_value(records, class_file, spec)
        scenario['contract'] += (f'; the treatment arm\'s non-critical, non-glancing swings must exceed the control '
                                 f'arm\'s by the {spec.expected_token} of {delta:g} the tooltip reads at level '
                                 f'{class_file["level"]}'
                                 + (f', times 1 + each percent of the auras {list(spec.scale_auras)} read on the '
                                    f'caster' if spec.scale_auras else ''))
    model = {'kind': 'hit_ratio', 'reads': {name: hit_ratio_reads(spec, name) for name in HIT_RATIO_ARMS},
             'expected': spec.expected, 'expected_bonus': (spec.expected - 1) * 100, 'trials': spec.trials,
             'trial_limit': hit_ratio_trial_limit(class_file, spec, swing_ms),
             'minimum_hits': max(1, int(spec.trials * HIT_RATIO_MINIMUM_SHARE)),
             'metric': spec.metric,
             'quote': entry.quote}
    if spec.expected_token:
        model['expected_delta'] = delta
    if spec.band_points is not None:
        model['band_points'] = spec.band_points
    if spec.swing_cast is not None:
        model[hit_ratio_swing_cast.NAME] = spec.swing_cast
        scenario['contract'] += hit_ratio_swing_cast.contract(spec.swing_cast, TARGET)
    if spec.void_on_cast_failure or spec.swing_cast is not None:
        model[hit_ratio_void.NAME] = True
        scenario['contract'] += hit_ratio_void.CONTRACT
    if spec.treatment_amounts:
        model[hit_ratio_amounts.NAME] = hit_ratio_amounts.model(spec.treatment_amounts,
                                                                hit_ratio_label(spec.spell, spec.label_suffix),
                                                                spec.trials)
        scenario['contract'] += hit_ratio_amounts.contract(spec.treatment_amounts, spec.caster)
    if spec.stat_slope is not None:
        observed_class = int(records.field('Spell', spec.observe_spell, 'DmgClass'))
        model[hit_ratio_stat_slope.NAME] = hit_ratio_stat_slope.model(spec.stat_slope,
                                                                      hit_ratio_label(spec.spell, spec.label_suffix),
                                                                      spec.trials, observed_class,
                                                                      int(class_file['level']))
        scenario['contract'] += hit_ratio_stat_slope.contract(spec.stat_slope, CASTER, observed_class)
    if spec.avoided_grant is not None:
        model[hit_ratio_avoided.NAME] = hit_ratio_avoided.model(spec.avoided_grant,
                                                                hit_ratio_label(spec.spell, spec.label_suffix),
                                                                spec.trials)
        scenario['contract'] += hit_ratio_avoided.contract(spec.spell, spec.avoided_grant)
    if spec.versus is not None:
        mask = hit_ratio_versus.versus_mask(records, spec.versus)
        model[hit_ratio_versus.NAME] = hit_ratio_versus.model(spec.versus, mask, hit_ratio_label(spec.spell,
                                                                                                 spec.label_suffix),
                                                              spec.trials, class_file['weapon']['speed_ms'],
                                                              class_file['level'])
        scenario['contract'] += hit_ratio_versus.contract(spec.versus, mask, spec.trials)
    if spec.rate:
        model.update({'expected_delta': float(spec.expected_points), 'rate': spec.rate})
        scenario['contract'] += (f'; the arms\' {spec.rate} rate in percent per {HIT_RATIO_WORDS[spec.metric]} '
                                 f'event must differ by the stated {spec.expected_points:g} points')
        if spec.rate == 'landed':
            scenario['contract'] = scenario['contract'].replace(
                f'per {HIT_RATIO_WORDS[spec.metric]} event', f'per cast of {spec.observe_spell} (its damage hits over '
                f'its {LANDED_COUNT_METRIC})')
    if spec.warmup_power is not None:
        scenario['contract'] += (f'; the power is set to {spec.warmup_power} before every warmup cast '
                                 f'{list(spec.warmup)}')
    if spec.target_auras:
        scenario['contract'] += (f'; the fixture auras {list(spec.target_auras)} are set on the {spec.target} by the '
                                 f'caster before every observed cast')
    if hit_ratio_arm_target_auras(spec):
        pairs = [[list(aura) for aura in getattr(spec, name).target_auras] for name in HIT_RATIO_ARMS]
        scenario['contract'] += (f'; the arm fixture auras [spell, stacks] {pairs[0]} / {pairs[1]} are set on the '
                                 f'{spec.target} by the caster before every '
                                 f'{"swing" if swinging else "observed cast"} of that arm only and removed after the '
                                 f'arm')
    if hit_ratio_target_amounts(spec):
        control, treatment = spec.control.target_aura_amounts, spec.treatment.target_aura_amounts
        scenario['contract'] += (f'; the arm fixture auras [spell, effect, amount] {list(control)} / {list(treatment)} '
                                 f'are set on the {spec.target} by the caster with that effect amount before every '
                                 f'{"swing" if swinging else "observed cast"} and removed after the arm, and the '
                                 f'{spec.target}\'s armor is read '
                                 f'at the end of each arm')
        model['target_armor_reads'] = {name: hit_ratio_target_armor_label(spec, name) for name in HIT_RATIO_ARMS}
    if spec.armor_probe_spell is not None:
        scenario['contract'] += (f'; with the arm auras still held, armor_reduced_damage of '
                                 f'{spec.armor_probe_spell} from the caster at the {spec.target} (per 1000) is read '
                                 f'at the end of each arm, the armor as the caster meets it (diagnostic)')
        model['target_armor_probe_reads'] = {name: hit_ratio_armor_probe_label(spec, name)
                                             for name in HIT_RATIO_ARMS}
    if spec.clear_observed:
        scenario['contract'] += (f'; the {spec.caster}\'s {spec.observe_spell} aura is removed from the {spec.target} '
                                 f'before every read, so no periodic hit lands between a trial\'s total and count')
    if spec.caster_entry is not None:
        scenario['contract'] += f'; the hits read are those of the caster\'s owned creature of entry {spec.caster_entry}'
    if spec.read_target is not None:
        scenario['contract'] += (f'; the {spec.observe_spell} heals read are those landing on the {spec.read_target}, '
                                 f'not on the {spec.target} the casts go to')
    scenario['contract'] += hit_ratio_owned.contract({name: getattr(spec, name) for name in HIT_RATIO_ARMS})
    gate_pairs = hit_ratio_owned.pairs({name: getattr(spec, name) for name in HIT_RATIO_ARMS},
                                       hit_ratio_label(spec.spell, spec.label_suffix),
                                       {name: hit_ratio_reads(spec, name) for name in HIT_RATIO_ARMS}, spec.trials)
    if gate_pairs is not None:
        model['gate_pairs'] = gate_pairs
    if spec.owned_auras:
        fixtures = [list(aura) for aura in spec.owned_auras]
        scenario['contract'] += (f'; the precondition fixture auras [spell, stacks, entry] {fixtures} '
                                 f'are set on that owned creature (harness set_aura by owned_entry) before every '
                                 f'observed cast of both arms')
    if spec.parts > 1:
        model['parts'] = spec.parts
        scenario['contract'] += f'; one of {spec.parts} identical parts whose trials are pooled'
    if spec.stated is not None:
        bonus, parts = spec.stated
        ratio = stated_ratio(bonus, parts, spec.stated_truncated, spec.stated_additive)
        if abs(ratio - spec.expected) > 5e-4:
            raise ValueError(f'{spec.spell} hit_ratio expected {spec.expected} is not the ratio '
                             f'{ratio:.5g} that a {bonus:g}% bonus on the parts {list(parts)} '
                             f'gives' + (' with int32 amounts' if spec.stated_truncated else ''))
        model['stated'] = {'bonus': bonus, 'parts': list(parts)}
        if spec.stated_truncated:
            model['stated']['truncated'] = True
        if spec.stated_additive:
            model['stated']['additive'] = True
        if spec.stated_band:
            if not spec.stated_truncated or len(parts) != 1:
                raise ValueError(f'{spec.spell} hit_ratio stated band judges one truncated part')
            model['stated']['band'] = True
    if exclusion is not None:
        model[control_excluded.NAME] = exclusion
        scenario['contract'] += control_excluded.contract((spec.expected - 1) * 100, exclusion)
    if spec.scale_auras:
        model['scale_reads'] = {name: [hit_ratio_scale_label(spec, name, spell, effect)
                                       for spell, effect in spec.scale_auras] for name in HIT_RATIO_ARMS}
    if spec.second_hit_expected is not None:
        first_pairs, second_pairs = {}, {}
        for name in HIT_RATIO_ARMS:
            marks = [list(pair) for pair in hit_ratio_reads(spec, name)]
            seconds = [list(pair) for pair in hit_ratio_second_reads(spec, name)]
            first_pairs[name] = [[marks[0] if index == 0 else seconds[index - 1], marks[index + 1]]
                                 for index in range(spec.trials)]
            second_pairs[name] = [[marks[index + 1], seconds[index]] for index in range(spec.trials)]
        model['second_hit'] = {'expected': spec.second_hit_expected,
                               'expected_bonus': (spec.second_hit_expected - 1) * 100,
                               'first_pairs': first_pairs, 'second_pairs': second_pairs}
        scenario['contract'] += (f'; each trial casts {spec.observe_spell} a second time without reapplying the '
                                 f'arm casts and judges the second hit against '
                                 f'{(spec.second_hit_expected - 1) * 100:+g}%')
    expectation = Expectation(hit_ratio_label(spec.spell, spec.label_suffix), BEHAVIOUR_HIT_RATIO, spec.spell,
                              spec.swing_cast or spec.observe_spell, None, str(spec.expected),
                              prose_rule(entry.quote, spec.spell), model)
    if spec.mean_ratio is None:
        return scenario, [expectation]
    option = spec.mean_ratio
    partner = next((item for item in class_file.get('behaviours', []) if item.get('kind') == 'hit_ratio'
                    and hit_ratio_entry_label(item) == option['of']), None)
    own_entry = next((item for item in class_file.get('behaviours', []) if item.get('kind') == 'hit_ratio'
                      and hit_ratio_entry_label(item) == expectation.label), None)
    hit_ratio_mean_ratio.check_partner(spec.spell, expectation.label, option, partner, spec.metric, spec.critical,
                                       spec.observe_spell, own_entry)
    scenario['contract'] += hit_ratio_mean_ratio.contract(option)
    ratio = Expectation(hit_ratio_mean_ratio.label(expectation.label), BEHAVIOUR_HIT_RATIO, spec.spell,
                        spec.observe_spell, None, str(option['expected']), prose_rule(entry.quote, spec.spell),
                        hit_ratio_mean_ratio.model(option, hit_ratio_reads(spec, option['arm']), spec.parts,
                                                   model['minimum_hits'], spec.metric))
    return scenario, [expectation, ratio]


def hit_ratio_streamed(class_file: dict, entry: dict) -> tuple[dict, list[Expectation]]:
    from kinds.stack_chance_rate import (crossing_steps, isolation_bounds, isolation_of, placement_steps,
                                         stream_base_steps, stream_scenario, streams_of, triggered_spells)
    from procs import streamed_steps
    spec = hit_ratio_spec(entry)
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    cast = spec.cast_spell or spec.observe_spell
    distance = dummy_placement(records, spec.spell, spec.dummy_distance, cast)
    isolation = isolation_of(entry, 'hit_ratio', distance)
    if not spec.rate or spec.swing_hand is not None or spec.caster != CASTER or spec.target != TARGET \
            or spec.ally_distance is not None or spec.versus is not None or spec.caster_entry is not None \
            or spec.owned_auras or spec.target_entry is not None or spec.level is not None:
        raise ValueError(f'{spec.spell} hit_ratio streams read a rate of the caster\'s own casts at its own dummy: '
                         f'no swings, ally, versus, owned creature, target entry or level')
    streams = streams_of(isolation)
    count = isolation.streams
    scenario, (expectation,) = hit_ratio_scenario(class_file, replace(spec, trials=math.ceil(spec.trials / count)))
    armed = armed_for(class_file, records, cast)
    base = base_steps(armed)
    if scenario['steps'][:len(base)] != base:
        raise ValueError(f'{spec.spell} hit_ratio streams expect the scenario to open with the base steps')
    body = scenario['steps'][len(base):]

    def mark(text: str) -> str:
        return f'{hit_ratio_label(spec.spell, spec.label_suffix)} {text}'

    damage = tuple(dict.fromkeys(spell for used in (cast, spec.observe_spell, *spec.control.casts,
                                                    *spec.treatment.casts)
                                 for spell in (used, *triggered_spells(records, used))))
    isolation_steps = placement_steps(isolation, streams, mark)
    crossing = crossing_steps(isolation, streams, mark, damage, ())
    scenario['steps'] = stream_base_steps(armed, streams) + isolation_steps + streamed_steps(body, streams) + crossing
    scenario = stream_scenario(scenario, isolation, streams)
    per_stream = math.ceil(spec.trials / count)
    scenario['contract'] += (f'; each stream makes {per_stream} trials per arm, {per_stream * count} in all, and the '
                             f'reads of the streams are summed per label before the unchanged hit ratio judge')
    model = expectation.model
    model.update(trials=per_stream * count, minimum_hits=max(1, int(per_stream * count * HIT_RATIO_MINIMUM_SHARE)),
                 trial_limit=model['trial_limit'] * count, streams=count,
                 stream_suffixes=[stream.suffix for stream in streams],
                 summed_labels=list(dict.fromkeys(step['label'] for step in body if step['action'] == 'assert')),
                 isolation=isolation_bounds(isolation_steps + crossing))
    return scenario, [expectation]


def restore_charges_contract(*spells: int) -> str:
    return (f'; the native charges of {", ".join(str(spell) for spell in spells)} are restored before every trial '
            f'cast (restore_charges), so a trial waits for the global cooldown, not for a recharge')


def hit_ratio_restore_charges(entry: dict) -> bool:
    restore = entry.get('restore_charges', False)
    if type(restore) is not bool:
        raise ValueError(f'{entry["spell"]} {entry.get("kind", "hit_ratio")} restore_charges is true or false, '
                         f'not {restore!r}')
    return restore


def hit_ratio_spec(entry: dict) -> HitRatioSpec:
    observe = entry.get('observe_spell', 0) if entry.get('swing_hand') is not None else entry['observe_spell']
    phase_health = [key for key in HIT_ARM_ENTRY_HEALTH_KEYS if key in entry]
    if phase_health and any('caster_health_pct' in entry.get(name, {}) for name in HIT_RATIO_ARMS):
        raise ValueError(f'{entry["spell"]} hit_ratio arm caster_health_pct cannot share its entry with the phase '
                         f'key {phase_health[0]}')
    arm_power = [name for name in HIT_RATIO_ARMS if 'cast_power' in entry.get(name, {})]
    if arm_power and (len(arm_power) != len(HIT_RATIO_ARMS) or 'cast_power' in entry
                      or entry.get('swing_hand') is not None):
        raise ValueError(f'{entry["spell"]} hit_ratio arm cast_power is set in both arms, without the entry '
                         f'cast_power, for an observed cast')
    return HitRatioSpec(entry['spell'], entry['name'], entry['quote'], entry['expected'], observe,
                        hit_arm(entry.get('control', {})), hit_arm(entry.get('treatment', {})),
                        tuple(entry.get('learn', ())), entry.get('trials', HIT_RATIO_TRIALS), entry.get('critical'),
                        entry.get('force_crit'), entry.get('target_health_pct'), entry.get('label_suffix', ''),
                        entry.get('metric', 'spell_damage_total'), entry.get('caster', CASTER),
                        entry.get('target', TARGET), hit_ratio_fixture(entry.get('fixture', {})),
                        tuple(int(spell) for spell in entry.get('warmup', ())), entry.get('off_hand_item'),
                        entry.get('swing_hand'), entry.get('cast_spell'), int(entry.get('cast_wait_ms', 0)),
                        entry.get('cast_power'), entry.get('level'), entry.get('target_entry'),
                        bool(entry.get('refresh', False)), entry.get('expected_token', ''),
                        tuple((int(spell), int(effect)) for spell, effect in entry.get('scale_auras', ())),
                        int(entry.get('parts', 1)), entry.get('rate', ''), entry.get('rate_spell'),
                        entry.get('expected_points'), entry.get('ally_distance'),
                        None if entry.get('stated') is None else
                        (float(entry['stated']['bonus']), tuple(float(part) for part in entry['stated']['parts'])),
                        bool((entry.get('stated') or {}).get('truncated', False)),
                        tuple((int(spell), int(stacks)) for spell, stacks in entry.get('cast_unit_auras', ())),
                        tuple((int(spell), int(stacks)) for spell, stacks in entry.get('target_auras', ())),
                        bool((entry.get('stated') or {}).get('band', False)),
                        bool(entry.get('clear_observed', False)), entry.get('dummy_distance'),
                        (control_excluded.parse(entry.get(control_excluded.NAME)) or {}).get('residual'),
                        hit_ratio_versus.parse(entry.get(hit_ratio_versus.NAME)), entry.get('caster_entry'),
                        tuple((int(spell), int(stacks), int(owned))
                              for spell, stacks, owned in entry.get('owned_auras', ())),
                        hit_ratio_band_points(entry), hit_ratio_void.parse(entry.get(hit_ratio_void.NAME)),
                        entry.get('warmup_power'), hit_ratio_avoided.parse(entry.get(hit_ratio_avoided.NAME)),
                        hit_ratio_amounts.parse(entry.get(hit_ratio_amounts.NAME)),
                        hit_ratio_mean_ratio.parse(entry.get(hit_ratio_mean_ratio.NAME)),
                        None if entry.get('second_hit_expected') is None else float(entry['second_hit_expected']),
                        entry.get('read_target'), hit_ratio_stat_slope.parse(entry.get(hit_ratio_stat_slope.NAME)),
                        hit_ratio_restore_charges(entry), hit_ratio_relocate_before_cast(entry),
                        bool((entry.get('stated') or {}).get('additive', False)),
                        swing_cast=hit_ratio_swing_cast.parse(entry),
                        clear_target_diminishing=hit_ratio_clear_target_diminishing(entry),
                        armor_probe_spell=hit_ratio_armor_probe(entry))


def hit_ratio_clear_target_diminishing(entry: dict) -> bool:
    clear = entry.get('clear_target_diminishing', False)
    if type(clear) is not bool:
        raise ValueError(f'{entry["spell"]} {entry.get("kind", "hit_ratio")} clear_target_diminishing is true or '
                         f'false, not {clear!r}')
    return clear


def hit_ratio_armor_probe(entry: dict) -> int | None:
    spell = entry.get('armor_probe_spell')
    if spell is None:
        return None
    if type(spell) is not int or spell <= 0:
        raise ValueError(f'{entry["spell"]} hit_ratio armor_probe_spell is a spell id, not {spell!r}')
    return spell


def hit_ratio_relocate_before_cast(entry: dict) -> float | None:
    raw = entry.get('relocate_before_cast')
    if raw is None:
        return None
    if not isinstance(raw, dict) or set(raw) != {'dx'} or isinstance(raw['dx'], bool) \
            or not isinstance(raw['dx'], (int, float)) or not 0 < abs(raw['dx']) <= RELOCATE_STEP_LIMIT_YD:
        raise ValueError(f'{entry["spell"]} hit_ratio relocate_before_cast is {{"dx": yards}}, nonzero and at most '
                         f'{RELOCATE_STEP_LIMIT_YD:g} yd (one relocate step), not {raw!r}')
    return float(raw['dx'])


def hit_ratio_band_points(entry: dict) -> float | None:
    points = entry.get('band_points')
    if points is None:
        return None
    if type(points) not in (int, float) or not 0 < points < POINT_BAND:
        raise ValueError(f'{entry["spell"]} hit_ratio band_points {points!r} is a number of points above 0 and below '
                         f'the {POINT_BAND:g}-point band it narrows')
    return float(points)


CRIT_RATE_TRIALS = 300
CRIT_RATE_READS = ('hits', 'crits')


def crit_rate_reads(spec: HitRatioSpec, arm: str) -> dict[str, dict[str, str]]:
    base = f'{spec.spell} {BEHAVIOUR_CRIT_RATE}' + (f' {spec.label_suffix}' if spec.label_suffix else '')
    return {mark: {read: f'{base} {arm} {mark} {read}' for read in CRIT_RATE_READS} for mark in ('start', 'end')}


def crit_rate_knows_label(spec: HitRatioSpec, arm: str, spell: int) -> str:
    return f'{spec.spell} {BEHAVIOUR_CRIT_RATE}' + (f' {spec.label_suffix}' if spec.label_suffix else '') + \
        f' {arm} knows {spell}'


@dataclass(frozen=True)
class CritRateArm:
    observe_spell: int | None = None
    wait_ms: int = 0
    refresh: bool = False
    cast_spell: int | None = None
    target_entry: int | None = None


CRIT_RATE_ARM_FIELDS = {'observe_spell', 'wait_ms', 'refresh', 'cast_spell', 'target_entry'}


def crit_rate_arm_overrides(entry: dict) -> tuple[dict, dict[str, CritRateArm]]:
    common, arms = dict(entry), {}
    for name in HIT_RATIO_ARMS:
        raw = dict(entry.get(name, {}))
        own = {field: raw.pop(field) for field in CRIT_RATE_ARM_FIELDS & set(raw)}
        observe, wait = own.get('observe_spell'), own.get('wait_ms', 0)
        if observe is not None and (type(observe) is not int or observe <= 0):
            raise ValueError(f'{entry["spell"]} crit_rate {name} observe_spell {observe!r} must be a spell id')
        if type(wait) is not int or not 0 <= wait <= CRIT_RATE_MAX_WAIT_MS:
            raise ValueError(f'{entry["spell"]} crit_rate {name} wait_ms {wait!r} must lie between 0 and '
                             f'{CRIT_RATE_MAX_WAIT_MS}')
        refresh = own.get('refresh', False)
        if type(refresh) is not bool or (refresh and not raw.get('auras')):
            raise ValueError(f'{entry["spell"]} crit_rate {name} refresh is true or false and needs the arm\'s auras')
        for field in ('cast_spell', 'target_entry'):
            if field in own and (type(own[field]) is not int or own[field] <= 0):
                raise ValueError(f'{entry["spell"]} crit_rate {name} {field} {own[field]!r} must be a positive id')
        if name in entry:
            common[name] = raw
        arms[name] = CritRateArm(observe, wait, refresh, own.get('cast_spell'), own.get('target_entry'))
    return common, arms


CRIT_RATE_MAX_WAIT_MS = 30000


def crit_rate_scenario(class_file: dict, spec: HitRatioSpec,
                       overrides: dict[str, CritRateArm] | None = None,
                       treatment_share: float | None = None) -> tuple[dict, list[Expectation]]:
    overrides = overrides or {}
    if spec.clear_target_diminishing:
        raise ValueError(f'{spec.spell} crit_rate does not take clear_target_diminishing, a hit_ratio option')
    if treatment_share is not None and (isinstance(treatment_share, bool) or
                                        not 0 < treatment_share <= 100 or treatment_share != spec.expected):
        raise ValueError(f'{spec.spell} crit_rate treatment_share {treatment_share!r} must lie in (0, 100] and equal '
                         f'its expected {spec.expected:g}')
    observed = {name: overrides.get(name, CritRateArm()).observe_spell or spec.observe_spell
                for name in HIT_RATIO_ARMS}
    waits = {name: overrides.get(name, CritRateArm()).wait_ms for name in HIT_RATIO_ARMS}
    refreshed = {name: overrides.get(name, CritRateArm()).refresh for name in HIT_RATIO_ARMS}
    arm_casts = {name: overrides.get(name, CritRateArm()).cast_spell for name in HIT_RATIO_ARMS}
    entries = {name: overrides.get(name, CritRateArm()).target_entry for name in HIT_RATIO_ARMS}
    targets = {name: spec.target if entries[name] is None else f'{spec.target}_{entries[name]}'
               for name in HIT_RATIO_ARMS}
    same_routes = arm_casts['control'] == arm_casts['treatment'] and entries['control'] == entries['treatment']
    if spec.trials < 1 or (spec.control == spec.treatment and observed['control'] == observed['treatment']
                           and same_routes):
        raise ValueError(f'{spec.spell} crit_rate needs trials and two different arms')
    for name, arm_cast in arm_casts.items():
        if arm_cast is not None and arm_cast == observed[name]:
            raise ValueError(f'{spec.spell} crit_rate {name} cast_spell {arm_cast} is a spell other than the arm\'s '
                             f'observed spell, whose hits it starts')
    if spec.parts < 1:
        raise ValueError(f'{spec.spell} crit_rate needs at least one part')
    if spec.control.cast_routes or spec.treatment.cast_routes:
        raise ValueError(f'{spec.spell} crit_rate casts its arm spells at the dummy, with no stated cast target')
    if spec.force_crit is not None or spec.critical is not None or spec.swing_hand is not None:
        raise ValueError(f'{spec.spell} crit_rate counts every landed hit of its own casts, with no forced crit, '
                         f'crit filter or swing')
    if spec.cast_spell is not None and (type(spec.cast_spell) is not int or spec.cast_spell <= 0
                                        or spec.cast_spell in observed.values()):
        raise ValueError(f'{spec.spell} crit_rate cast_spell {spec.cast_spell!r} is a spell id other than the '
                         f'observed spells {sorted(set(observed.values()))}, whose hits it starts')
    if spec.cast_wait_ms:
        raise ValueError(f'{spec.spell} crit_rate waits after each cast through the arms\' wait_ms, not cast_wait_ms')
    if spec.read_target is not None:
        raise ValueError(f'{spec.spell} crit_rate reads the hits of its casts on their own target, with no read_target')
    if spec.restore_charges and spec.caster != CASTER:
        raise ValueError(f'{spec.spell} crit_rate restore_charges restores the player\'s charges of its trial cast')
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'crit_rate', spec.quote, spec.expected)
    cast = {name: arm_casts[name] or spec.cast_spell or observed[name] for name in HIT_RATIO_ARMS}
    arm_cast_spells = any(arm_cast is not None for arm_cast in arm_casts.values())
    for name in HIT_RATIO_ARMS:
        checked_arm_leads(records, replace(spec, **{other: HitArm() for other in HIT_RATIO_ARMS if other != name}),
                          (cast[name],), False)
    armed = cast.values() if arm_cast_spells else (spec.observe_spell, *observed.values()) \
        if spec.cast_spell is None else (spec.cast_spell,)
    for spell in dict.fromkeys(armed):
        class_file = armed_for(class_file, records, spell)
    extra_observed = tuple(spell for spell in observed.values() if spell != spec.observe_spell)
    learned = (*spec.learn, *spec.control.casts, *spec.treatment.casts)
    first = tuple(dict.fromkeys(cast.values())) if arm_cast_spells else \
        tuple(dict.fromkeys((spec.observe_spell, *extra_observed))) if spec.cast_spell is None else (spec.cast_spell,)
    steps = [{'action': 'learn', 'actor': spec.caster, 'spell': spell} for spell in first]
    steps += [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in dict.fromkeys(learned)
              if spell not in first or spec.caster != CASTER]
    reads = {}
    arm_learned = tuple(dict.fromkeys((*spec.control.learn, *spec.treatment.learn)))
    knows = {}
    held_state = []
    for name in HIT_RATIO_ARMS:
        arm = getattr(spec, name)
        marks = reads[name] = crit_rate_reads(spec, name)
        fields = {'spell': observed[name], 'target': targets[name]}

        def read(mark: str) -> list[dict]:
            return [measurement(marks[mark]['hits'], spec.caster, 'spell_damage_count', **fields),
                    measurement(marks[mark]['crits'], spec.caster, 'spell_damage_count', **fields, critical=True)]

        steps += [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in arm.learn]
        state_steps = required_target_health_steps(facts_of(records, cast[name]), targets[name])
        if state_steps and state_steps != held_state:
            if held_state:
                raise ValueError(f'{spec.spell} crit_rate arms observe spells with different TargetAuraState '
                                 f'fixtures; set_health_pct cannot raise the dummy\'s health between arms')
            steps += state_steps
            held_state = state_steps
        for spell in arm_learned:
            label = knows.setdefault(name, {})[str(spell)] = crit_rate_knows_label(spec, name, spell)
            steps.append(measurement(label, CASTER, 'knows_spell', spell=spell))
        steps += read('start')
        for _ in range(spec.trials):
            if refreshed[name]:
                steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': 0}
                          for spell, _ in arm.auras]
            steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks}
                      for spell, stacks in arm.auras]
            steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks,
                       'target': targets[name], 'caster': CASTER} for spell, stacks in spec.target_auras]
            for lead in arm.casts:
                steps += hit_ratio_cast(records, lead, after_required=arm)
            if arm.casts_wait_ms:
                steps.append({'action': 'wait', 'label': f'{name} lead', 'ms': arm.casts_wait_ms})
            steps += hit_ratio_cast(records, cast[name], spec.caster, targets[name], spec.cast_power,
                                    after_required=arm, preceding=steps, restore_charges=spec.restore_charges)
            if waits[name]:
                steps.append({'action': 'wait', 'label': f'{name} ticks', 'ms': waits[name]})
        steps.append({'action': 'wait', 'label': f'{name} drain', 'ms': DRAIN_MS})
        steps += read('end')
        steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': 0} for spell, _ in arm.auras]
        steps += [{'action': 'unlearn', 'actor': CASTER, 'spell': spell} for spell in arm.learn]
    player = {**player_fixture(class_file), **dict(spec.fixture)}
    suffix = f' {spec.label_suffix}' if spec.label_suffix else ''
    judged = (f'the treatment\'s critical share alone is judged against the stated {treatment_share:g}% (99% '
              f'Wilson lower bound at or above {treatment_share - bonus_band(treatment_share):g}%), the control\'s '
              f'share as the contrast below it' if treatment_share is not None else
              f'the treatment\'s critical share must exceed the control\'s by {spec.expected:g} points')
    distance = None if spec.dummy_distance is None else dummy_placement(records, spec.spell, spec.dummy_distance, None)
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour crit rate{suffix}',
        'contract': f'{spec.trials} casts of {spec.cast_spell or spec.observe_spell} by {spec.caster} at {spec.target} '
                    f'per arm, control first, the arm\'s auras {list(spec.control.auras)} / '
                    f'{list(spec.treatment.auras)} set before every cast; the landed hits and the critical ones are '
                    f'counted at the start and the end of each arm; {judged}'
                    + crit_rate_arm_contract(observed, waits, spec.observe_spell, refreshed)
                    + crit_rate_learn_contract(spec, distance)
                    + crit_rate_target_state_contract(records, spec, cast)
                    + crit_rate_cast_spell_contract(spec)
                    + crit_rate_arm_route_contract(arm_casts, observed, entries, targets)
                    + (restore_charges_contract(*dict.fromkeys(cast.values())) if spec.restore_charges else '')
                    + ''.join(arm_lead_contract(records, replace(spec, **{other: HitArm() for other in HIT_RATIO_ARMS
                                                                         if other != name}), (cast[name],))
                              for name in HIT_RATIO_ARMS),
        'players': [player],
        'creatures': [creature_fixture(class_file) if distance is None else creature_fixture(class_file, distance)],
        'steps': base_steps(class_file) + steps}
    for entry_id in dict.fromkeys(entry_id for entry_id in entries.values() if entry_id is not None):
        scenario['creatures'].append({**scenario['creatures'][0], 'id': f'{spec.target}_{entry_id}',
                                      'entry': entry_id})
    model = {'kind': 'crit_rate', 'reads': reads, 'expected': spec.expected, 'trials': spec.trials,
             'minimum_hits': max(1, int(spec.trials * HIT_RATIO_MINIMUM_SHARE)), 'quote': entry.quote}
    if treatment_share is not None:
        model['treatment_share'] = treatment_share
    if knows:
        model['knows'] = {name: knows[name] for name in HIT_RATIO_ARMS}
        model['learned'] = {name: [str(spell) for spell in getattr(spec, name).learn] for name in HIT_RATIO_ARMS}
    if any(spell != spec.observe_spell for spell in observed.values()):
        model['observed'] = dict(observed)
    if spec.cast_spell is not None:
        model['cast_spell'] = spec.cast_spell
    if arm_cast_spells:
        model['cast_spells'] = dict(cast)
    if any(entry_id is not None for entry_id in entries.values()):
        model['target_entries'] = {name: entries[name] or DUMMY_ENTRY for name in HIT_RATIO_ARMS}
    if spec.parts > 1:
        model['parts'] = spec.parts
        scenario['contract'] += (f'; one of {spec.parts} identical parts whose landed and critical hits are summed '
                                 f'per arm before the judge')
    expectation = Expectation(f'{spec.spell} {BEHAVIOUR_CRIT_RATE}' + suffix, BEHAVIOUR_CRIT_RATE, spec.spell,
                              spec.observe_spell, None, str(spec.expected), prose_rule(entry.quote, spec.spell),
                              model)
    return timed(scenario, waited_ms(steps), MAX_ACCELERATED_SCENARIO_MS), [expectation]


def crit_rate_learn_contract(spec: HitRatioSpec, distance: float | None) -> str:
    parts = [f'the {name} arm learns {list(getattr(spec, name).learn)} at its start and unlearns them at its end'
             for name in HIT_RATIO_ARMS if getattr(spec, name).learn]
    if spec.control.learn or spec.treatment.learn:
        parts.append('knows_spell of every arm-learned spell is read at each arm\'s start')
    if spec.cast_power is not None:
        parts.append(f'the caster\'s power is set to {spec.cast_power} before every cast')
    if distance is not None:
        parts.append(f'the dummy stands {distance:g} yd from the caster')
    return '; ' + '; '.join(parts) if parts else ''


def crit_rate_cast_spell_contract(spec: HitRatioSpec) -> str:
    if spec.cast_spell is None:
        return (f'; the fixture auras {list(spec.target_auras)} are set on the {spec.target} by the caster before '
                f'every cast of the observed spell' if spec.target_auras else '')
    text = (f'; every arm casts {spec.cast_spell} and counts the hits of its observed spell that the cast starts, '
            f'on the {spec.target}')
    if spec.target_auras:
        text += (f'; the fixture auras {list(spec.target_auras)} are set on the {spec.target} by the caster before '
                 f'every cast')
    return text


def crit_rate_arm_route_contract(arm_casts: dict[str, int | None], observed: dict[str, int],
                                 entries: dict[str, int | None], targets: dict[str, str]) -> str:
    parts = [f'the {name} arm casts {spell} and counts the hits of {observed[name]} it starts'
             for name, spell in arm_casts.items() if spell is not None]
    parts += [f'the {name} arm casts at and reads its hits on {targets[name]}, a second creature of entry {entry} '
              f'beside the dummy (entry {DUMMY_ENTRY})' for name, entry in entries.items() if entry is not None]
    return '; ' + '; '.join(parts) if parts else ''


def crit_rate_target_state_contract(records: Records, spec: HitRatioSpec, cast: dict[str, int]) -> str:
    stated = next(((name, spell) for name, spell in cast.items() if facts_of(records, spell).target_aura_state),
                  None)
    if stated is None:
        return ''
    name, spell = stated
    return (f'; the {spec.target} is brought to the fixture of {spell}\'s own TargetAuraState '
            f'{facts_of(records, spell).target_aura_state} once, at the start of the {name} arm, and is not set again '
            f'(set_health_pct cannot raise health)')


def crit_rate_arm_contract(observed: dict[str, int], waits: dict[str, int], common: int,
                           refreshed: dict[str, bool] | None = None) -> str:
    parts = [f'the {name} arm counts {spell}' for name, spell in observed.items() if spell != common]
    parts += [f'the {name} arm waits {wait} ms after each cast' for name, wait in waits.items() if wait]
    parts += [f'the {name} arm removes its auras before setting them for every cast, because set_aura keeps the '
              f'remaining duration of an aura that exists and gives one without a duration only 60 s once'
              for name, refresh in (refreshed or {}).items() if refresh]
    return '; ' + '; '.join(parts) if parts else ''


TAKEN_HIT_TRIALS = 10
TAKEN_HIT_STRIKE_WAIT_MS = 300
TAKEN_HIT_SETTLE_MS = 500
TAKEN_HIT_OPENING_SETTLE_MS = 1500
TAKEN_HIT_DEBT_MARGIN_MS = 500
TAKEN_HIT_STRIKER_ENTRY = 36
TAKEN_HIT_MINIMUM_SHARE = 0.5
TAKEN_HIT_JUDGES = ('damage_ratio', 'absorb', 'resist_rate', 'counts')
TAKEN_HIT_ABSORBS = ('none', 'formula', 'share', 'capped_share')
TAKEN_HIT_KEYS = ('damage', 'count', 'absorb', 'logs')
TAKEN_HIT_REDUCTIONS = ('none', 'formula')
TAKEN_HIT_RETURNED_KEYS = ('returned', 'returned count', 'returned logs', 'returned absorb', 'returned resist')
TAKEN_HIT_CONTROL_ARM = 'control'
TAKEN_HIT_PVP_LOCATION = {'map': 0, 'x': -9617.06, 'y': -288.949, 'z': 57.3053, 'o': 0}


@dataclass(frozen=True)
class TakenArm:
    name: str
    auras: tuple[tuple[int, int], ...] = ()
    casts: tuple[tuple[int, str], ...] = ()
    after_casts: tuple[tuple[int, str], ...] = ()
    absorb: str = 'none'
    share_pct: int = 0
    debt_removed_pct: int | None = None
    strikes: int | None = None
    opening_casts: tuple[tuple[int, str], ...] = ()
    select: str | None = None
    select_settle_ms: int = 0
    checks: tuple[tuple[tuple[str, object], ...], ...] = ()
    reduction: str = 'none'
    returned_pct: int | None = None
    refresh: bool = False
    learn: tuple[int, ...] = ()
    unlearn: tuple[int, ...] = ()
    transfer_pct: int | None = None
    striker_casts: tuple[int, ...] = ()
    opening_settle_ms: int | None = None
    prime_gap_ms: int | None = None
    cap_pct: int = 0
    counts: tuple[tuple[str, int], ...] = ()
    require: tuple[tuple[str, int], ...] = ()
    bands: tuple[tuple[str, float, float], ...] = ()
    sum_bands: tuple[tuple[str, float, float], ...] = ()


TAKEN_HIT_AURA_CASTERS = (TARGET,)


def taken_aura_step(aura: tuple, stacks: int) -> dict:
    return {'action': 'set_aura', 'actor': CASTER, 'spell': aura[0], 'stacks': stacks,
            **({'caster': aura[2]} if len(aura) > 2 else {})}


def taken_aura_casters(spec) -> set[str]:
    return {aura[2] for arm in spec.arms for aura in arm.auras if len(aura) > 2}


def taken_striker_casts(spec) -> tuple[int, ...]:
    return tuple(dict.fromkeys(spell for arm in spec.arms for spell in arm.striker_casts))


@dataclass(frozen=True)
class AbsorbTerm:
    coefficient: float
    reads: tuple[tuple[str, tuple[tuple[str, int], ...]], ...]


@dataclass(frozen=True)
class TakenHitSpec:
    spell: int
    name: str
    quote: str
    judge: str
    strike_spell: int
    arms: tuple[TakenArm, ...]
    expected: float = 1.0
    striker_entry: int = TAKEN_HIT_STRIKER_ENTRY
    strikes: int = 1
    trials: int = TAKEN_HIT_TRIALS
    caster_health_pct: int | None = None
    caster_max_health: int | None = None
    absorb_constant: float = 0.0
    absorb_terms: tuple[AbsorbTerm, ...] = ()
    debt_spell: int = 0
    learn: tuple[int, ...] = ()
    label_suffix: str = ''
    debt_ends: bool = False
    targets: tuple[tuple[str, float], ...] = ()
    cast_power: int | None = None
    settle_ms: int = TAKEN_HIT_SETTLE_MS
    striker_race: int = 0
    returned_spell: int = 0
    expected_points: float | None = None
    ally_health_pct: int | None = None
    health_loss: bool = False
    critical: bool = False
    striker_force_crit: str | None = None
    struck: str = CASTER
    transfer_spell: int = 0
    caster_health_from_pct: int | None = None
    striker_spell_hit: bool = False
    striker_untriggered: bool = False
    count_reads: tuple[tuple[str, tuple[tuple[str, object], ...]], ...] = ()
    count_total: tuple[str, ...] = ()
    rising: tuple[str, ...] = ()
    equal: tuple[tuple[str, str], ...] = ()
    ratio_band_points: float | None = None
    striker_distance: float | None = None


TAKEN_HIT_STRUCK = (CASTER, ALLY)
TAKEN_HIT_HEALTH_SETTLE_MS = 1000
TAKEN_HIT_TRANSFER_KEYS = ('transfer', 'transfer absorb', 'transfer count')


TAKEN_HIT_STRIKER_DISTANCE_RANGE = (3.0, 40.0)


def taken_hit_striker_distance(entry: dict) -> float | None:
    raw = entry.get('striker_distance')
    if raw is None:
        return None
    low, high = TAKEN_HIT_STRIKER_DISTANCE_RANGE
    if type(raw) not in (int, float) or not low <= raw <= high or entry.get('striker_race'):
        raise ValueError(f'{entry["spell"]} taken_hit striker_distance is the creature striker\'s distance in '
                         f'yards, {low:g} to {high:g}, not {raw!r}, and never with striker_race')
    return float(raw)


def ally_cast_targets(spec: TakenHitSpec) -> bool:
    return any(target == ALLY for arm in spec.arms for _, target in (*arm.opening_casts, *arm.casts, *arm.after_casts))


def ally_players(class_file: dict, targets) -> list[dict]:
    return [{**player_fixture(class_file), 'id': ALLY}] if ALLY in targets else []


def ally_group_steps(targets) -> list[dict]:
    return [{'action': 'group', 'actor': CASTER, 'target': ALLY}] if ALLY in targets else []


def taken_hit_cast(records: Records, spec: TakenHitSpec, spell: int, target: str,
                   power: int | None = None) -> list[dict]:
    health = ([fixture_health_step(ALLY, spec.ally_health_pct)]
              if target == ALLY and spec.ally_health_pct is not None else [])
    return health + hit_ratio_cast(records, spell, CASTER, target, power)


def taken_hit_label(spec: TakenHitSpec) -> str:
    check = BEHAVIOUR_HIT_RATIO if spec.judge == 'damage_ratio' else BEHAVIOUR_TAKEN_HIT
    return f'{spec.spell} {check}' + (f' {spec.label_suffix}' if spec.label_suffix else '')


def taken_arm_strikes(spec: TakenHitSpec, arm: TakenArm) -> int:
    return spec.strikes if arm.strikes is None else arm.strikes


def taken_hit_mark(spec: TakenHitSpec, arm: str, mark, key: str) -> str:
    return f'{taken_hit_label(spec)} {arm} {mark} {key}'


def taken_hit_reads(spec: TakenHitSpec, arm: str, mark, debt: bool) -> list[dict]:
    strike = {'spell': spec.strike_spell, 'caster': STRIKER, 'target': spec.struck}
    noncritical = {**strike, 'critical': spec.critical} if spec.judge == 'damage_ratio' else strike
    steps = [measurement(taken_hit_mark(spec, arm, mark, 'damage'), CASTER, 'spell_damage_total', **noncritical),
             measurement(taken_hit_mark(spec, arm, mark, 'count'), CASTER, 'spell_damage_count', **noncritical),
             measurement(taken_hit_mark(spec, arm, mark, 'absorb'), CASTER, 'spell_absorb_total', **strike),
             measurement(taken_hit_mark(spec, arm, mark, 'logs'), CASTER, 'spell_log_count', **strike)]
    if debt:
        steps.append(measurement(taken_hit_mark(spec, arm, mark, 'paid'), CASTER, 'spell_damage_total',
                                 spell=spec.debt_spell, target=CASTER))
    if spec.returned_spell:
        returned = {'spell': spec.returned_spell, 'caster': CASTER, 'target': STRIKER}
        steps += [measurement(taken_hit_mark(spec, arm, mark, 'returned'), CASTER, 'spell_damage_total',
                              **returned, critical=False),
                  measurement(taken_hit_mark(spec, arm, mark, 'returned count'), CASTER, 'spell_damage_count',
                              **returned, critical=False),
                  measurement(taken_hit_mark(spec, arm, mark, 'returned logs'), CASTER, 'spell_log_count',
                              **returned),
                  measurement(taken_hit_mark(spec, arm, mark, 'returned absorb'), CASTER, 'spell_absorb_total',
                              **returned, critical=False),
                  measurement(taken_hit_mark(spec, arm, mark, 'returned resist'), CASTER, 'spell_resist_total',
                              **returned, critical=False)]
    if spec.transfer_spell:
        transfer = {'spell': spec.transfer_spell, 'caster': STRIKER, 'target': CASTER}
        steps += [measurement(taken_hit_mark(spec, arm, mark, 'transfer'), CASTER, 'spell_damage_total', **transfer),
                  measurement(taken_hit_mark(spec, arm, mark, 'transfer absorb'), CASTER, 'spell_absorb_total',
                              **transfer),
                  measurement(taken_hit_mark(spec, arm, mark, 'transfer count'), CASTER, 'spell_log_count',
                              **transfer)]
    for name, fields in spec.count_reads:
        named = dict(fields)
        steps.append(measurement(taken_hit_mark(spec, arm, mark, name), named.get('actor', CASTER), named['metric'],
                                 **{key: value for key, value in named.items()
                                    if key not in ('metric', 'actor', 'state')}))
    return steps


def taken_hit_debt_reads(spec: TakenHitSpec, arm: str, trial: int, moment: str) -> list[dict]:
    return [measurement(taken_hit_mark(spec, arm, trial, f'paid {moment}'), CASTER, 'spell_damage_total',
                        spell=spec.debt_spell, target=CASTER),
            measurement(taken_hit_mark(spec, arm, trial, f'payments {moment}'), CASTER, 'spell_damage_count',
                        spell=spec.debt_spell, target=CASTER),
            measurement(taken_hit_mark(spec, arm, trial, f'debt {moment}'), CASTER, 'aura', spell=spec.debt_spell)]


def taken_hit_term_label(spec: TakenHitSpec, arm: str, term: int, read: int) -> str:
    return taken_hit_mark(spec, arm, 'term', f'{term} {read}')


def taken_rate_label(spec: TakenHitSpec, arm: str, trial: int) -> str:
    return taken_hit_mark(spec, arm, trial, 'applied')


def taken_strike_step(spec: TakenHitSpec, target: str) -> dict:
    return {'action': 'cast', 'actor': STRIKER, 'spell': spec.strike_spell, 'target': target,
            **({'triggered': False} if spec.striker_untriggered else {})}


def taken_prime_steps(spec: TakenHitSpec, arm: TakenArm, trial: int) -> list[dict]:
    if arm.prime_gap_ms is None:
        return []
    return [taken_strike_step(spec, CASTER),
            {'action': 'wait', 'label': f'{arm.name} prime {trial}', 'ms': arm.prime_gap_ms},
            {'action': 'set_aura', 'actor': CASTER, 'spell': spec.strike_spell, 'stacks': 0}]


def taken_rate_arm_steps(spec: TakenHitSpec, arm: TakenArm) -> list[dict]:
    auras = [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks} for spell, stacks in arm.auras]
    removals = [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': 0} for spell, _ in arm.auras]
    steps = []
    for trial in range(1, spec.trials + 1):
        steps += (removals if arm.refresh else []) + auras
        steps += taken_prime_steps(spec, arm, trial)
        steps += [taken_strike_step(spec, CASTER),
                  {'action': 'wait', 'label': f'{arm.name} strike {trial}', 'ms': TAKEN_HIT_STRIKE_WAIT_MS},
                  measurement(taken_rate_label(spec, arm.name, trial), CASTER, 'aura', spell=spec.strike_spell),
                  {'action': 'set_aura', 'actor': CASTER, 'spell': spec.strike_spell, 'stacks': 0}]
    return steps + removals


def taken_hit_arm_steps(records: Records, spec: TakenHitSpec, arm: TakenArm) -> list[dict]:
    if spec.judge == 'resist_rate':
        return taken_rate_arm_steps(spec, arm)
    debt = arm.debt_removed_pct is not None
    auras = [taken_aura_step(aura, aura[1]) for aura in arm.auras]
    health = []
    if spec.caster_health_pct is not None:
        maximum = spec.caster_max_health or FIXTURE_MAX_HEALTH
        health = [{'action': 'set_health', 'actor': CASTER, 'value': spec.caster_health_pct * maximum // 100,
                   'maximum': maximum}]
    if spec.struck == ALLY:
        health.append(fixture_health_step(ALLY, 100))
    opening_health = health
    if spec.caster_health_from_pct is not None:
        maximum = spec.caster_max_health or FIXTURE_MAX_HEALTH
        opening_health = [
            {'action': 'set_health', 'actor': CASTER, 'value': spec.caster_health_from_pct * maximum // 100,
             'maximum': maximum},
            {'action': 'wait', 'label': f'{arm.name} health from settle', 'ms': TAKEN_HIT_HEALTH_SETTLE_MS},
            *health,
            {'action': 'wait', 'label': f'{arm.name} health settle', 'ms': TAKEN_HIT_HEALTH_SETTLE_MS}]
    steps = ([{'action': 'unlearn', 'actor': CASTER, 'spell': spell} for spell in arm.unlearn]
             + [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in arm.learn] + auras
             + opening_health)
    for spell in arm.striker_casts:
        steps += [{'action': 'cast', 'actor': STRIKER, 'spell': spell, 'target': spec.struck},
                  {'action': 'wait', 'label': f'{arm.name} striker cast {spell}', 'ms': TAKEN_HIT_STRIKE_WAIT_MS}]
    for spell, target in arm.opening_casts:
        steps += taken_hit_cast(records, spec, spell, target)
    if arm.opening_casts or arm.striker_casts:
        steps.append({'action': 'wait', 'label': f'{arm.name} opening settle',
                      'ms': TAKEN_HIT_OPENING_SETTLE_MS if arm.opening_settle_ms is None else arm.opening_settle_ms})
    if arm.select:
        steps += [{'action': 'select', 'actor': CASTER, 'target': arm.select},
                  {'action': 'wait', 'label': f'{arm.name} select settle', 'ms': arm.select_settle_ms}]
    for index, check in enumerate(arm.checks):
        steps.append({'action': 'assert', 'label': taken_hit_mark(spec, arm.name, 'check', str(index)),
                      'actor': CASTER, **dict(check)})
    if 'formula' in (arm.absorb, arm.reduction):
        for term_index, term in enumerate(spec.absorb_terms):
            for read_index, (metric, fields) in enumerate(term.reads):
                steps.append(measurement(taken_hit_term_label(spec, arm.name, term_index, read_index), CASTER,
                                         metric, **dict(fields)))
    steps += taken_hit_reads(spec, arm.name, 'start', debt)
    removals = [taken_aura_step(aura, 0) for aura in arm.auras]
    for trial in range(1, spec.trials + 1):
        steps += (removals if arm.refresh else []) + auras + health
        for spell, target in arm.casts:
            steps += taken_hit_cast(records, spec, spell, target, spec.cast_power)
        for _ in range(taken_arm_strikes(spec, arm)):
            steps += [taken_strike_step(spec, spec.struck),
                      {'action': 'wait', 'label': f'{arm.name} strike {trial}', 'ms': TAKEN_HIT_STRIKE_WAIT_MS}]
        after = []
        for spell, target in arm.after_casts:
            after += taken_hit_cast(records, spec, spell, target)
        steps += after
        if debt:
            early = int(records.duration_ms(spec.debt_spell)) - TAKEN_HIT_DEBT_MARGIN_MS - \
                TAKEN_HIT_STRIKE_WAIT_MS - waited_ms(after)
            if early <= 0:
                raise NotModelled(f'{spec.spell} taken_hit after-casts outlast the debt {spec.debt_spell}')
            steps.append({'action': 'wait', 'label': f'{arm.name} debt {trial} early', 'ms': early})
            steps += taken_hit_debt_reads(spec, arm.name, trial, 'early')
            steps.append({'action': 'wait', 'label': f'{arm.name} debt {trial} late',
                          'ms': 2 * TAKEN_HIT_DEBT_MARGIN_MS})
            steps += taken_hit_debt_reads(spec, arm.name, trial, 'late')
        else:
            steps.append({'action': 'wait', 'label': f'{arm.name} settle {trial}', 'ms': spec.settle_ms})
        steps += taken_hit_reads(spec, arm.name, trial, debt)
        if spec.health_loss:
            steps.append(measurement(taken_hit_mark(spec, arm.name, trial, 'health'), CASTER, 'health'))
    steps += removals
    steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': 0} for spell in arm.striker_casts]
    return steps


def taken_striker_validate(spec: TakenHitSpec):
    for arm in spec.arms:
        casters = {aura[2] for aura in arm.auras if len(aura) > 2}
        if any(len(aura) not in (2, 3) for aura in arm.auras) or not casters <= set(TAKEN_HIT_AURA_CASTERS):
            raise ValueError(f'{spec.spell} taken_hit arm {arm.name} auras are [spell, stacks] or [spell, stacks, '
                             f'caster] with a caster among {TAKEN_HIT_AURA_CASTERS}')
        if arm.opening_settle_ms is not None and (arm.opening_settle_ms < 0 or not (arm.opening_casts
                                                                                    or arm.striker_casts)):
            raise ValueError(f'{spec.spell} taken_hit arm {arm.name} opening_settle_ms is a wait of at least 0 ms '
                             f'after its opening or striker casts')
        if arm.striker_casts and (spec.striker_race or spec.judge == 'resist_rate'
                                  or set(arm.striker_casts) & {spec.strike_spell}):
            raise ValueError(f'{spec.spell} taken_hit arm {arm.name} striker_casts need a creature striker, a damage '
                             f'or absorb judge, and spells other than the strike')
    if taken_aura_casters(spec) and spec.judge == 'resist_rate':
        raise ValueError(f'{spec.spell} taken_hit resist_rate arms set their auras without a caster')


def taken_hit_struck_validate(spec: TakenHitSpec):
    if spec.struck not in TAKEN_HIT_STRUCK:
        raise ValueError(f'{spec.spell} taken_hit struck {spec.struck!r} is not one of {TAKEN_HIT_STRUCK}')
    if spec.struck == ALLY and (spec.judge not in ('absorb', 'damage_ratio') or spec.striker_race or spec.debt_spell
                                or spec.returned_spell or spec.caster_health_pct is not None or spec.health_loss):
        raise ValueError(f'{spec.spell} taken_hit strikes an ally only for an absorb or damage_ratio judge of a '
                         f'creature striker, with no debt, returned hit, caster health or health loss')
    transferring = [arm.name for arm in spec.arms if arm.transfer_pct is not None]
    if bool(spec.transfer_spell) != bool(transferring) or (transferring and spec.struck != ALLY) or any(
            not 0 <= arm.transfer_pct <= 100 for arm in spec.arms if arm.transfer_pct is not None):
        raise ValueError(f'{spec.spell} taken_hit transfer_spell and the arms\' transfer_pct (0 to 100) go together, '
                         f'for a strike at the ally')


def taken_hit_validate(spec: TakenHitSpec):
    if spec.judge not in TAKEN_HIT_JUDGES:
        raise ValueError(f'{spec.spell} taken_hit judge {spec.judge!r} is not one of {TAKEN_HIT_JUDGES}')
    if spec.trials < 1 or spec.strikes < 1:
        raise ValueError(f'{spec.spell} taken_hit needs at least one trial and one strike')
    if spec.health_loss and (spec.judge != 'damage_ratio' or spec.caster_health_pct is None
                             or any(taken_arm_strikes(spec, arm) != 1 or arm.casts or arm.after_casts
                                    for arm in spec.arms)):
        raise ValueError(f'{spec.spell} reads the health lost to one strike per trial of a damage_ratio entry, '
                         f'from the caster health it sets before every trial, with no cast inside a trial')
    if spec.ally_health_pct is not None and (not ally_cast_targets(spec) or not 0 < spec.ally_health_pct < 100):
        raise ValueError(f'{spec.spell} taken_hit ally health {spec.ally_health_pct} needs a cast at the ally and a '
                         f'percent between 0 and 100')
    names = [arm.name for arm in spec.arms]
    if len(set(names)) != len(names) or len(names) < 2:
        raise ValueError(f'{spec.spell} taken_hit needs at least two distinct arms, here {names}')
    if len({(arm.auras, arm.opening_casts, arm.casts, arm.after_casts, arm.select, arm.learn, arm.unlearn,
             arm.striker_casts, arm.prime_gap_ms, arm.strikes) for arm in spec.arms}) != len(spec.arms):
        raise ValueError(f'{spec.spell} taken_hit arms are identical; the contrast would measure nothing')
    if spec.judge == 'damage_ratio' and names != list(HIT_RATIO_ARMS):
        raise ValueError(f'{spec.spell} taken_hit damage_ratio compares exactly the arms {HIT_RATIO_ARMS}')
    if spec.ratio_band_points is not None and spec.judge != 'damage_ratio':
        raise ValueError(f'{spec.spell} taken_hit ratio_band_points narrows the band of a damage_ratio judge only')
    if spec.critical and (spec.judge != 'damage_ratio' or spec.health_loss):
        raise ValueError(f'{spec.spell} taken_hit reads critical strikes for a damage_ratio judge of the damage logs '
                         f'only')
    if spec.striker_force_crit is not None and (spec.striker_force_crit not in FORCE_CRIT_RATINGS
                                                or spec.striker_force_crit == RANGED_FORCE_CRIT
                                                or not spec.striker_race
                                                or not (spec.critical or spec.judge == 'counts')):
        raise ValueError(f'{spec.spell} taken_hit forces the crits of a player striker only, for a critical read')
    for arm in spec.arms:
        if set(arm.learn) & set(arm.unlearn) or set(arm.learn + arm.unlearn) & set(spec.learn):
            raise ValueError(f'{spec.spell} taken_hit arm {arm.name} learns and unlearns distinct spells the entry '
                             f'does not learn for every arm')
    for arm in spec.arms:
        if arm.absorb not in TAKEN_HIT_ABSORBS:
            raise ValueError(f'{spec.spell} taken_hit arm {arm.name} absorb {arm.absorb!r} is not one of '
                             f'{TAKEN_HIT_ABSORBS}')
        if arm.strikes is not None and arm.strikes < (0 if spec.judge == 'counts' else 1):
            raise ValueError(f'{spec.spell} taken_hit arm {arm.name} needs at least one strike, or none for the '
                             f'counts judge')
        if arm.absorb == 'share' and (taken_arm_strikes(spec, arm) != 1 or not 0 < arm.share_pct <= 100):
            raise ValueError(f'{spec.spell} taken_hit arm {arm.name} judges a share of one strike per trial')
        if arm.absorb == 'formula' and not spec.absorb_terms:
            raise ValueError(f'{spec.spell} taken_hit arm {arm.name} judges a formula without absorb_terms')
        if arm.debt_removed_pct is not None and (not spec.debt_spell or not 0 <= arm.debt_removed_pct <= 100):
            raise ValueError(f'{spec.spell} taken_hit arm {arm.name} judges a debt without a debt_spell')
    if spec.debt_ends and all(arm.debt_removed_pct is None for arm in spec.arms):
        raise ValueError(f'{spec.spell} taken_hit judges when a debt ends without an arm that reads one')
    if spec.caster_health_pct is not None and not 0 < spec.caster_health_pct <= 100:
        raise ValueError(f'{spec.spell} taken_hit caster health {spec.caster_health_pct} is not a percent')
    if spec.caster_health_from_pct is not None and (spec.caster_health_pct is None
                                                    or not 0 < spec.caster_health_from_pct <= 100
                                                    or spec.caster_health_from_pct == spec.caster_health_pct):
        raise ValueError(f'{spec.spell} taken_hit caster_health_from_pct is a percent other than caster_health_pct, '
                         f'which it needs')
    fixtures = [name for name, _ in spec.targets]
    if len(set(fixtures)) != len(fixtures) or {STRIKER, TARGET, CASTER} & set(fixtures):
        raise ValueError(f'{spec.spell} taken_hit targets {fixtures} must be distinct new fixture ids')
    for arm in spec.arms:
        if arm.select is not None and arm.select not in fixtures:
            raise ValueError(f'{spec.spell} taken_hit arm {arm.name} selects {arm.select!r}, not one of its targets')
        if arm.select is None and arm.select_settle_ms:
            raise ValueError(f'{spec.spell} taken_hit arm {arm.name} settles after a selection it does not make')
        for check in arm.checks:
            named = dict(check)
            if 'metric' not in named or not {'equals', 'min', 'max'} & set(named):
                raise ValueError(f'{spec.spell} taken_hit arm {arm.name} check {named} needs a metric and a bound')
    if spec.settle_ms < 0 or spec.striker_race < 0:
        raise ValueError(f'{spec.spell} taken_hit settle_ms and striker_race are not negative')
    for arm in spec.arms:
        if arm.reduction not in TAKEN_HIT_REDUCTIONS:
            raise ValueError(f'{spec.spell} taken_hit arm {arm.name} reduction {arm.reduction!r} is not one of '
                             f'{TAKEN_HIT_REDUCTIONS}')
        if arm.reduction == 'formula' and (arm.absorb == 'formula' or not spec.absorb_terms or spec.judge != 'absorb'
                                           or TAKEN_HIT_CONTROL_ARM not in names
                                           or arm.name == TAKEN_HIT_CONTROL_ARM):
            raise ValueError(f'{spec.spell} taken_hit arm {arm.name} judges a reduction formula against the '
                             f'{TAKEN_HIT_CONTROL_ARM} arm with absorb_terms, the absorb judge and no absorb formula')
        if (arm.returned_pct is None) != (not spec.returned_spell) or not 0 <= (arm.returned_pct or 0) <= 100:
            raise ValueError(f'{spec.spell} taken_hit arm {arm.name} states a returned percent exactly when the '
                             f'entry names a returned_spell')
    if (spec.judge == 'resist_rate') != (spec.expected_points is not None) or (
            spec.judge == 'resist_rate' and (names != list(HIT_RATIO_ARMS) or spec.debt_spell or spec.returned_spell
                                             or spec.absorb_terms or spec.caster_health_pct is not None)):
        raise ValueError(f'{spec.spell} taken_hit resist_rate states expected_points, compares exactly the arms '
                         f'{HIT_RATIO_ARMS} and reads no debt, return, absorb or health')
    if spec.returned_spell and (spec.judge != 'absorb' or all(arm.returned_pct == 0 for arm in spec.arms)):
        raise ValueError(f'{spec.spell} taken_hit returned_spell needs the absorb judge and an arm that returns')
    taken_extension_validate(spec)


def taken_extension_validate(spec: TakenHitSpec):
    for arm in spec.arms:
        if arm.prime_gap_ms is not None and (spec.judge != 'resist_rate' or arm.prime_gap_ms <= 0):
            raise ValueError(f'{spec.spell} taken_hit arm {arm.name} primes its strike only for a resist_rate judge, '
                             f'with a positive gap')
        if (arm.absorb == 'capped_share') != (arm.cap_pct != 0) or arm.absorb == 'capped_share' and (
                spec.judge != 'absorb' or taken_arm_strikes(spec, arm) != 1 or not 0 < arm.share_pct <= 100
                or not 0 < arm.cap_pct or spec.caster_health_pct != 100 or spec.caster_max_health is None):
            raise ValueError(f'{spec.spell} taken_hit arm {arm.name} capped_share and cap_pct go together, for the '
                             f'absorb judge of one strike per trial, a share of 1 to 100 and a caster held at 100% of '
                             f'a stated caster_max_health')
    names = [name for name, _ in spec.count_reads]
    counting = spec.judge == 'counts'
    if counting != bool(spec.count_reads) or counting != bool(spec.count_total) or len(set(names)) != len(names):
        raise ValueError(f'{spec.spell} taken_hit count_reads (distinct names) and count_total go with the counts '
                         f'judge')
    for name, fields in spec.count_reads:
        named = dict(fields)
        if not name or name in (*TAKEN_HIT_KEYS, 'paid', *TAKEN_HIT_RETURNED_KEYS, *TAKEN_HIT_TRANSFER_KEYS) or \
                'metric' not in named:
            raise ValueError(f'{spec.spell} taken_hit count read {name!r} needs a new name and a metric')
    stated = set(spec.count_total) | set(spec.rising) | {name for pair in spec.equal for name in pair}
    stated |= {name for arm in spec.arms for name, _ in (*arm.counts, *arm.require)}
    stated |= {name for arm in spec.arms for name, _, _ in (*arm.bands, *arm.sum_bands)}
    if any(not counting or low > high or name in dict(arm.counts) or name in dict(arm.require)
           for arm in spec.arms for name, low, high in (*arm.bands, *arm.sum_bands)):
        raise ValueError(f'{spec.spell} taken_hit arm bands and sum_bands go with the counts judge, as a low edge not '
                         f'above its high edge, on a read the arm does not count exactly')
    states = {name for name, fields in spec.count_reads if dict(fields).get('state')}
    if any(name in states for arm in spec.arms for name, _, _ in arm.sum_bands):
        raise ValueError(f'{spec.spell} taken_hit arm sum_bands sum count reads, not the state reads {sorted(states)}')
    if any(name not in states for arm in spec.arms for name, _ in arm.require) or states & set(spec.count_total):
        raise ValueError(f'{spec.spell} taken_hit arm requirements name state reads, which count_total leaves out')
    if not stated <= set(names) or any(len(set(pair)) != 2 for pair in spec.equal) or (
            counting and (spec.debt_spell or spec.returned_spell or spec.transfer_spell or spec.absorb_terms
                          or spec.health_loss or not all(arm.counts for arm in spec.arms))) or (
            not counting and (spec.rising or spec.equal or any(arm.counts for arm in spec.arms))):
        raise ValueError(f'{spec.spell} taken_hit counts names only its count_reads, gives every arm its counts and '
                         f'reads no debt, return, transfer, absorb formula or health loss')
    if spec.striker_untriggered and spec.striker_race or spec.striker_spell_hit and spec.striker_race:
        raise ValueError(f'{spec.spell} taken_hit striker_spell_hit and striker_untriggered are fixtures of a '
                         f'creature striker')


def taken_hit_strike_base(records: Records, spec: TakenHitSpec) -> int:
    effects = [records.field('Spell', spec.strike_spell, f'Effect[{index}]') for index in range(3)]
    sides = records.field('Spell', spec.strike_spell, 'EffectDieSides[0]')
    if (effects != [SCHOOL_DAMAGE, 0, 0] or sides > 1
            or records.field('Spell', spec.strike_spell, 'EffectRealPointsPerLevel[0]')):
        raise NotModelled(f'{spec.spell} taken_hit reduction needs a strike {spec.strike_spell} of one fixed '
                          f'school damage effect')
    return int(records.field('Spell', spec.strike_spell, 'EffectBasePoints[0]')) + int(sides)


def taken_hit_scenario(class_file: dict, spec: TakenHitSpec) -> tuple[dict, list[Expectation]]:
    taken_hit_validate(spec)
    taken_hit_struck_validate(spec)
    taken_striker_validate(spec)
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'taken_hit', spec.quote, spec.expected)
    learned = dict.fromkeys((*spec.learn, *(spell for arm in spec.arms
                                            for spell, _ in (*arm.opening_casts, *arm.casts, *arm.after_casts))))
    targets = {target for arm in spec.arms for _, target in (*arm.opening_casts, *arm.casts, *arm.after_casts)}
    targets |= ({spec.struck} - {CASTER}) | taken_aura_casters(spec)
    steps = [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in learned] + ally_group_steps(targets)
    if spec.striker_race:
        steps += [{'action': 'pvp', 'actor': CASTER, 'enabled': True},
                  {'action': 'pvp', 'actor': STRIKER, 'enabled': True},
                  {'action': 'learn', 'actor': STRIKER, 'spell': spec.strike_spell}]
    for arm in spec.arms:
        steps += taken_hit_arm_steps(records, spec, arm)
    waited = waited_ms(steps)
    if waited + TIMEOUT_MARGIN_MS > MAX_SCENARIO_MS:
        raise NotModelled(f'{spec.spell} taken_hit waits {waited} ms, beyond one scenario\'s {MAX_SCENARIO_MS} ms')
    striker = {'id': STRIKER, 'owner': CASTER, 'entry': spec.striker_entry, 'level': class_file['level'],
               'health': STRIKER_HEALTH, 'distance': spec.striker_distance or STRIKER_DISTANCE, 'stationary': True,
               **({'spell_hit_bonus': 100} if taken_striker_casts(spec) or spec.striker_spell_hit else {})}
    creatures = ([] if spec.striker_race else [striker]) + ([creature_fixture(class_file)] if TARGET in targets else [])
    creatures += [{**creature_fixture(class_file), 'id': name, 'distance': distance} for name, distance in spec.targets]
    players = [player_fixture(class_file)] + ally_players(class_file, targets)
    if spec.striker_race:
        players.append({**player_fixture(class_file), 'id': STRIKER, 'race': spec.striker_race,
                        **({FORCE_CRIT_RATINGS[spec.striker_force_crit]: FORCED_CRIT_RATING}
                           if spec.striker_force_crit else {})})
    health = (f', the caster held at {spec.caster_health_pct}% of {spec.caster_max_health or FIXTURE_MAX_HEALTH} '
              f'health before every trial' if spec.caster_health_pct is not None else '')
    if spec.caster_health_from_pct is not None:
        players[0] = {**players[0], 'allow_regeneration': False}
        health += (f', each arm entering it from {spec.caster_health_from_pct}% with {TAKEN_HIT_HEALTH_SETTLE_MS} ms '
                   f'settles and no health regeneration')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour taken hit'
                + (f' {spec.label_suffix}' if spec.label_suffix else ''),
        'contract': (f'A PvP-flagged player striker of race {spec.striker_race} (level {class_file["level"]}), '
                     f'hostile to the PvP-flagged caster, casts ' if spec.striker_race else
                     f'A passive, stationary striker (creature entry {spec.striker_entry}, level '
                     f'{class_file["level"]}) casts ')
                    + f'{spec.strike_spell} at the {"ally" if spec.struck == ALLY else "caster"} {spec.strikes} '
                    f'time(s) per trial, {spec.trials} trials per '
                    f'arm {[arm.name for arm in spec.arms]}{health}; each arm sets its auras and makes its casts '
                    f'before every strike and its after-casts after it; the damage and the absorbed amount of '
                    f'every strike are read from the spell damage logs the caster receives'
                    + (f', and the {spec.debt_spell} damage the caster pays is read just before and just after '
                       f'that debt\'s duration' if spec.debt_spell else '')
                    + (f', and the {spec.returned_spell} damage the caster deals back to the striker is read after '
                       f'each strike' if spec.returned_spell else ''),
        'players': players,
        'creatures': creatures,
        'steps': base_steps(class_file) + steps,
        'timeout_ms': waited + TIMEOUT_MARGIN_MS}
    if spec.striker_race:
        scenario['location'] = dict(TAKEN_HIT_PVP_LOCATION)
    if spec.striker_distance is not None:
        scenario['contract'] += f'; the creature striker stands {spec.striker_distance:g} yd from the caster'
    if spec.struck == ALLY:
        scenario['contract'] += taken_hit_ally_contract(spec)
    scenario['contract'] += taken_striker_contract(spec)
    if spec.count_reads:
        scenario['contract'] += taken_counts_contract(spec)
    for arm in spec.arms:
        changes = ([f'unlearns {list(arm.unlearn)}'] if arm.unlearn else []) + (
            [f'learns {list(arm.learn)}'] if arm.learn else [])
        if changes:
            scenario['contract'] += f'; the {arm.name} arm first {" and ".join(changes)} on the caster'
    if spec.critical:
        scenario['contract'] += ('; only the critical strikes are compared' + (
            f', the striker holding {FORCED_CRIT_RATING} {FORCE_CRIT_RATINGS[spec.striker_force_crit]}'
            if spec.striker_force_crit else ''))
    label = taken_hit_label(spec)
    if spec.judge == 'resist_rate':
        model = {'kind': 'taken_rate', 'reads': {arm.name: [taken_rate_label(spec, arm.name, trial)
                                                            for trial in range(1, spec.trials + 1)]
                                                 for arm in spec.arms},
                 'expected_points': float(spec.expected_points), 'trials': spec.trials, 'quote': entry.quote}
        scenario['contract'] += (f'; each trial reads whether {spec.strike_spell} took hold on the caster and removes '
                                 f'it, and the treatment arm must resist it {spec.expected_points:g} points more often')
        return scenario, [Expectation(label, BEHAVIOUR_TAKEN_HIT, spec.spell, spec.strike_spell, None,
                                      str(spec.expected_points), prose_rule(entry.quote, spec.spell), model)]
    if spec.judge == 'damage_ratio':
        reads = {arm.name: [(taken_hit_mark(spec, arm.name, mark, 'damage'),
                             taken_hit_mark(spec, arm.name, mark, 'count'))
                            for mark in ('start', *range(1, spec.trials + 1))] for arm in spec.arms}
        model = {'kind': 'hit_ratio', 'reads': reads, 'expected': spec.expected,
                 'expected_bonus': (spec.expected - 1) * 100, 'trials': spec.trials, 'trial_limit': spec.trials,
                 'minimum_hits': max(1, int(spec.trials * TAKEN_HIT_MINIMUM_SHARE)), 'metric': 'spell_damage_total',
                 'quote': entry.quote}
        if spec.ratio_band_points is not None:
            model['band_points'] = spec.ratio_band_points
        if spec.health_loss:
            model['health_set'] = spec.caster_health_pct * (spec.caster_max_health or FIXTURE_MAX_HEALTH) // 100
            model['health_reads'] = {arm.name: [taken_hit_mark(spec, arm.name, trial, 'health')
                                                for trial in range(1, spec.trials + 1)] for arm in spec.arms}
            model['metric'] = 'health'
        return scenario, [Expectation(label, BEHAVIOUR_HIT_RATIO, spec.spell, spec.strike_spell, None,
                                      str(spec.expected), prose_rule(entry.quote, spec.spell), model)]
    if spec.judge == 'counts':
        return scenario, [taken_counts_expectation(spec, entry, label)]
    arms = []
    for arm in spec.arms:
        debt = arm.debt_removed_pct is not None
        keys = (*TAKEN_HIT_KEYS, *(('paid',) if debt else ()),
                *(TAKEN_HIT_RETURNED_KEYS if spec.returned_spell else ()),
                *(TAKEN_HIT_TRANSFER_KEYS if spec.transfer_spell else ()))
        marks = {str(mark): {key: taken_hit_mark(spec, arm.name, mark, key) for key in keys}
                 for mark in ('start', *range(1, spec.trials + 1))}
        for trial in range(1, spec.trials + 1):
            if debt:
                for moment in ('early', 'late'):
                    marks[str(trial)][f'paid {moment}'] = taken_hit_mark(spec, arm.name, trial, f'paid {moment}')
                    marks[str(trial)][f'debt {moment}'] = taken_hit_mark(spec, arm.name, trial, f'debt {moment}')
        terms = ([[taken_hit_term_label(spec, arm.name, term_index, read_index)
                   for read_index in range(len(term.reads))]
                  for term_index, term in enumerate(spec.absorb_terms)]
                 if 'formula' in (arm.absorb, arm.reduction) else [])
        arms.append({'name': arm.name, 'absorb': arm.absorb, 'share_pct': arm.share_pct,
                     'debt_removed_pct': arm.debt_removed_pct, 'strikes': taken_arm_strikes(spec, arm),
                     'marks': marks, 'terms': terms,
                     **({'reduction': arm.reduction} if arm.reduction != 'none' else {}),
                     **({'returned_pct': arm.returned_pct} if arm.returned_pct is not None else {}),
                     **({'transfer_pct': arm.transfer_pct} if arm.transfer_pct is not None else {}),
                     **({'cap': arm.cap_pct * (spec.caster_max_health or FIXTURE_MAX_HEALTH) // 100}
                        if arm.absorb == 'capped_share' else {})})
    model = {'kind': 'taken_hit', 'arms': arms, 'trials': spec.trials,
             'minimum_trials': max(1, int(spec.trials * TAKEN_HIT_MINIMUM_SHARE)),
             'absorb_constant': spec.absorb_constant, 'debt_ends': spec.debt_ends,
             'absorb_coefficients': [term.coefficient for term in spec.absorb_terms], 'quote': entry.quote}
    if any(arm.reduction != 'none' for arm in spec.arms):
        model['strike_base'] = taken_hit_strike_base(records, spec)
    return scenario, [Expectation(label, BEHAVIOUR_TAKEN_HIT, spec.spell, spec.strike_spell, None, '0',
                                  prose_rule(entry.quote, spec.spell), model)]


def taken_striker_contract(spec: TakenHitSpec) -> str:
    text = ''
    if taken_striker_casts(spec) or spec.striker_spell_hit:
        text += '; the striker holds a spell hit bonus of 100'
    if spec.striker_untriggered:
        text += '; the striker casts each strike untriggered'
    for arm in spec.arms:
        if arm.prime_gap_ms is not None:
            text += (f'; in the {arm.name} arm each trial first casts a priming {spec.strike_spell} at the caster, '
                     f'waits {arm.prime_gap_ms} ms and removes it before the judged strike')
        if arm.absorb == 'capped_share':
            maximum = spec.caster_max_health or FIXTURE_MAX_HEALTH
            text += (f'; the {arm.name} arm absorbs {arm.share_pct}% of each strike until its absorbed total reaches '
                     f'{arm.cap_pct * maximum // 100} ({arm.cap_pct}% of {maximum} maximum health), then only what is '
                     f'left of it')
    for arm in spec.arms:
        if arm.striker_casts:
            settle = TAKEN_HIT_OPENING_SETTLE_MS if arm.opening_settle_ms is None else arm.opening_settle_ms
            text += (f'; at the start of the {arm.name} arm the striker casts {list(arm.striker_casts)} at the '
                     f'{"ally" if spec.struck == ALLY else "caster"}, {TAKEN_HIT_STRIKE_WAIT_MS} ms apart, '
                     f'{settle} ms before the first trial, and they are removed at the arm\'s end')
        attributed = [f'{aura[0]} by the {aura[2]}' for aura in arm.auras if len(aura) > 2]
        if attributed:
            text += f'; the {arm.name} arm\'s auras {attributed} are set with that caster'
    return text


def taken_counts_expectation(spec: TakenHitSpec, entry, label: str) -> Expectation:
    names = [name for name, _ in spec.count_reads]
    arms = [{'name': arm.name, 'strikes': taken_arm_strikes(spec, arm), 'counts': dict(arm.counts),
             **({'require': dict(arm.require)} if arm.require else {}),
             **({'bands': {name: [low, high] for name, low, high in arm.bands}} if arm.bands else {}),
             **({'sum_bands': {name: [low, high] for name, low, high in arm.sum_bands}} if arm.sum_bands else {}),
             'marks': {str(mark): {name: taken_hit_mark(spec, arm.name, mark, name) for name in names}
                       for mark in ('start', *range(1, spec.trials + 1))}} for arm in spec.arms]
    model = {'kind': 'taken_counts', 'arms': arms, 'trials': spec.trials,
             'minimum_trials': max(1, int(spec.trials * TAKEN_HIT_MINIMUM_SHARE)), 'total': list(spec.count_total),
             'rising': list(spec.rising), 'equal': [list(pair) for pair in spec.equal],
             'states': [name for name, fields in spec.count_reads if dict(fields).get('state')], 'quote': entry.quote}
    return Expectation(label, BEHAVIOUR_TAKEN_HIT, spec.spell, spec.strike_spell, None, '0',
                       prose_rule(entry.quote, spec.spell), model)


def taken_counts_contract(spec: TakenHitSpec) -> str:
    reads = ', '.join(f'{name} ({dict(fields)["metric"]} of {dict(fields).get("spell")})'
                      for name, fields in spec.count_reads)
    text = (f'; the counts {reads} are read before the first trial and after each one; a trial is judged when '
            f'{" + ".join(spec.count_total)} reaches its strikes, at least '
            f'{max(1, int(spec.trials * TAKEN_HIT_MINIMUM_SHARE))} judged trials per arm, and each judged trial must '
            f'read exactly ' + '; '.join(f'{arm.name} {dict(arm.counts)}' for arm in spec.arms))
    states = [name for name, fields in spec.count_reads if dict(fields).get('state')]
    if states:
        text += (f'; {", ".join(states)} are states read after each trial, not counts, and a trial whose state '
                 f'differs from its arm\'s requirement ' + '; '.join(f'{arm.name} {dict(arm.require)}'
                                                                     for arm in spec.arms if arm.require)
                 + ' is void')
    if any(arm.bands for arm in spec.arms):
        text += '; each judged trial must also read ' + '; '.join(
            f'{arm.name} ' + ', '.join(f'{name} {low:g} to {high:g}' for name, low, high in arm.bands)
            for arm in spec.arms if arm.bands)
    if any(arm.sum_bands for arm in spec.arms):
        text += '; the sum over the judged trials of each arm must also read ' + '; '.join(
            f'{arm.name} ' + ', '.join(f'{name} {low:g} to {high:g}' for name, low, high in arm.sum_bands)
            for arm in spec.arms if arm.sum_bands)
    if spec.rising:
        text += f'; every judged {", ".join(spec.rising)} rises strictly from arm to arm in the listed order'
    if spec.equal:
        text += '; ' + ', '.join(f'{a} equals {b}' for a, b in spec.equal) + ' in every judged trial'
    return text


def taken_hit_ally_contract(spec: TakenHitSpec) -> str:
    return (f'; the ally is grouped with the caster and held at {FIXTURE_MAX_HEALTH} health before every trial, and '
            f'the damage and absorbed amount of each strike are read from the logs of {spec.strike_spell} on the ally'
            + (f'; the {spec.transfer_spell} damage and absorbed amount the caster takes from the striker are read '
               f'after each strike and must add up to the stated share of that strike' if spec.transfer_spell else ''))


def taken_arm(raw: dict) -> TakenArm:
    unknown = set(raw) - {'name', 'auras', 'casts', 'after_casts', 'absorb', 'share_pct', 'debt_removed_pct',
                          'strikes', 'opening_casts', 'select', 'select_settle_ms', 'checks', 'reduction',
                          'returned_pct', 'refresh', 'learn', 'unlearn', 'transfer_pct', 'striker_casts',
                          'opening_settle_ms', 'prime_gap_ms', 'cap_pct', 'counts', 'require', 'bands',
                          'sum_bands'}
    if unknown:
        raise ValueError(f'taken_hit arm fields {sorted(unknown)} are not known')
    return TakenArm(raw['name'], tuple((int(aura[0]), int(aura[1]), *(str(by) for by in aura[2:]))
                                       for aura in raw.get('auras', ())),
                    tuple((int(spell), str(target)) for spell, target in raw.get('casts', ())),
                    tuple((int(spell), str(target)) for spell, target in raw.get('after_casts', ())),
                    raw.get('absorb', 'none'), int(raw.get('share_pct', 0)), raw.get('debt_removed_pct'),
                    raw.get('strikes'),
                    tuple((int(spell), str(target)) for spell, target in raw.get('opening_casts', ())),
                    raw.get('select'), int(raw.get('select_settle_ms', 0)),
                    tuple(tuple(sorted(check.items())) for check in raw.get('checks', ())),
                    raw.get('reduction', 'none'), raw.get('returned_pct'), bool(raw.get('refresh', False)),
                    tuple(int(spell) for spell in raw.get('learn', ())),
                    tuple(int(spell) for spell in raw.get('unlearn', ())), raw.get('transfer_pct'),
                    tuple(int(spell) for spell in raw.get('striker_casts', ())),
                    None if raw.get('opening_settle_ms') is None else int(raw['opening_settle_ms']),
                    None if raw.get('prime_gap_ms') is None else int(raw['prime_gap_ms']), int(raw.get('cap_pct', 0)),
                    tuple((str(name), int(count)) for name, count in raw.get('counts', {}).items()),
                    tuple((str(name), int(value)) for name, value in raw.get('require', {}).items()),
                    tuple((str(name), float(low), float(high)) for name, (low, high) in raw.get('bands', {}).items()),
                    tuple((str(name), float(low), float(high))
                          for name, (low, high) in raw.get('sum_bands', {}).items()))


def absorb_term(raw: dict) -> AbsorbTerm:
    return AbsorbTerm(float(raw['coefficient']),
                      tuple((read['metric'], tuple(sorted((key, int(value)) for key, value in read.items()
                                                          if key != 'metric'))) for read in raw['reads']))


def taken_hit_spec(entry: dict) -> TakenHitSpec:
    return TakenHitSpec(entry['spell'], entry['name'], entry['quote'], entry['judge'], entry['strike_spell'],
                        tuple(taken_arm(arm) for arm in entry['arms']), entry.get('expected', 1.0),
                        entry.get('striker_entry', TAKEN_HIT_STRIKER_ENTRY), entry.get('strikes', 1),
                        entry.get('trials', TAKEN_HIT_TRIALS), entry.get('caster_health_pct'),
                        entry.get('caster_max_health'), float(entry.get('absorb_constant', 0.0)),
                        tuple(absorb_term(term) for term in entry.get('absorb_terms', ())),
                        entry.get('debt_spell', 0), tuple(entry.get('learn', ())), entry.get('label_suffix', ''),
                        entry.get('debt_ends', False),
                        tuple((str(name), float(distance)) for name, distance in entry.get('targets', ())),
                        entry.get('cast_power'), entry.get('settle_ms', TAKEN_HIT_SETTLE_MS),
                        entry.get('striker_race', 0), entry.get('returned_spell', 0), entry.get('expected_points'),
                        entry.get('ally_health_pct'), entry.get('health_loss', False),
                        bool(entry.get('critical', False)), entry.get('striker_force_crit'),
                        entry.get('struck', CASTER), entry.get('transfer_spell', 0),
                        entry.get('caster_health_from_pct'), bool(entry.get('striker_spell_hit', False)),
                        bool(entry.get('striker_untriggered', False)),
                        tuple((str(name), tuple(sorted(fields.items())))
                              for name, fields in entry.get('count_reads', {}).items()),
                        tuple(str(name) for name in entry.get('count_total', ())),
                        tuple(str(name) for name in entry.get('rising', ())),
                        tuple((str(a), str(b)) for a, b in entry.get('equal', ())),
                        taken_ratio_band_points(entry), taken_hit_striker_distance(entry))


def taken_ratio_band_points(entry: dict) -> float | None:
    points = entry.get('ratio_band_points')
    if points is None:
        return None
    if type(points) not in (int, float) or not 0 < points < POINT_BAND:
        raise ValueError(f'{entry["spell"]} taken_hit ratio_band_points {points!r} is a number of points above 0 and '
                         f'below the {POINT_BAND:g}-point band it narrows')
    return float(points)


THREAT_REDIRECT_SWINGS = 3
THREAT_REDIRECT_SETTLE_MS = 3500
THREAT_REDIRECT_PHASES = ('control', 'treatment')
THREAT_REDIRECT_TO_CASTER = 'to_caster'
THREAT_REDIRECT_TO_TARGET = 'to_target'
THREAT_REDIRECT_DIRECTIONS = (THREAT_REDIRECT_TO_CASTER, THREAT_REDIRECT_TO_TARGET)


@dataclass(frozen=True)
class ThreatRedirectSpec:
    spell: int
    name: str
    quote: str
    swings: int = THREAT_REDIRECT_SWINGS
    settle_ms: int = THREAT_REDIRECT_SETTLE_MS
    direction: str = THREAT_REDIRECT_TO_CASTER


def threat_redirect_label(spec: ThreatRedirectSpec, phase: str, moment: str, holder: str) -> str:
    return f'{spec.spell} {BEHAVIOUR_THREAT_REDIRECT} {phase} {moment} {holder}'


def threat_redirect_reads(spec: ThreatRedirectSpec, phase: str, moment: str) -> list[dict]:
    return [measurement(threat_redirect_label(spec, phase, moment, holder), TARGET, 'threat', target=holder)
            for holder in (ALLY, CASTER)]


def threat_redirect_scenario(class_file: dict, spec: ThreatRedirectSpec) -> tuple[dict, list[Expectation]]:
    if spec.swings < 1:
        raise ValueError(f'{spec.spell} threat_redirect needs at least one swing')
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'threat_redirect', spec.quote, 1)
    facts = facts_of(records, spec.spell)
    dummy = {**creature_fixture(class_file), 'reaction': AGGRO_REDIRECT_REACTION}
    swing_ms = swing_interval(class_file)
    to_target = spec.direction == THREAT_REDIRECT_TO_TARGET
    attacker, receiver = (CASTER, ALLY) if to_target else (ALLY, CASTER)

    def swings(phase: str) -> list[dict]:
        return (threat_redirect_reads(spec, phase, BEFORE) +
                [{'action': 'attack', 'actor': attacker, 'target': TARGET},
                 {'action': 'wait', 'label': f'{phase} swings', 'ms': spec.swings * swing_ms + AGGRO_SETTLE_MS},
                 {'action': 'stop_attack', 'actor': attacker},
                 {'action': 'wait', 'label': f'{phase} settle', 'ms': AGGRO_SETTLE_MS}] +
                threat_redirect_reads(spec, phase, AFTER))

    cast = {'action': 'cast', 'actor': CASTER, 'spell': spec.spell, **({'target': ALLY} if to_target else {})}
    steps = (base_steps(class_file) +
             [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell},
              {'action': 'group', 'actor': CASTER, 'target': ALLY}] +
             relocate_steps(attacker, dummy['distance']) + swings('control') +
             [{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.spell}] + cast_gate_power_step(facts) +
             required_aura_steps(facts) +
             [cast,
              {'action': 'wait', 'label': 'redirect settle', 'ms': facts.cast_time_ms + spec.settle_ms}] +
             swings('treatment'))
    contract = (f'{ALLY}, grouped with the caster, melee-attacks a REACT_DEFENSIVE dummy for {spec.swings} swing '
                f'intervals before and after the caster casts {spec.spell} at itself, {spec.settle_ms} ms '
                f'before the second attack; the dummy\'s threat on {ALLY} and on the caster is read before and '
                f'after each attack: without {spec.spell} the threat {ALLY} generates is its own, with it the '
                f'whole of it goes to the caster')
    if to_target:
        contract = (f'The caster, grouped with {ALLY}, melee-attacks a REACT_DEFENSIVE dummy for {spec.swings} swing '
                    f'intervals before and after it casts {spec.spell} at {ALLY}, {spec.settle_ms} ms before the '
                    f'second attack; the dummy\'s threat on the caster and on {ALLY} is read before and after each '
                    f'attack: without {spec.spell} the threat the caster generates is its own, with it the whole '
                    f'of it goes to {ALLY}, the targeted party member, and none to the caster')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour threat redirect',
        'contract': contract,
        'players': [player_fixture(class_file), {**player_fixture(class_file), 'id': ALLY}],
        'creatures': [dummy],
        'steps': steps}
    model = {'kind': 'threat_redirect', 'quote': entry.quote,
             'reads': {phase: {moment: {holder: threat_redirect_label(spec, phase, moment, holder)
                                        for holder in (ALLY, CASTER)} for moment in (BEFORE, AFTER)}
                       for phase in THREAT_REDIRECT_PHASES}}
    if to_target:
        model['redirect'] = {'attacker': attacker, 'receiver': receiver}
    return scenario, [Expectation(f'{spec.spell} {BEHAVIOUR_THREAT_REDIRECT}', BEHAVIOUR_THREAT_REDIRECT, spec.spell,
                                  spec.spell, None, '1', prose_rule(entry.quote, spec.spell), model)]


def threat_redirect_spec(entry: dict) -> ThreatRedirectSpec:
    direction = entry.get('direction', THREAT_REDIRECT_TO_CASTER)
    if direction not in THREAT_REDIRECT_DIRECTIONS:
        raise ValueError(f'{entry["spell"]} threat_redirect direction is one of {list(THREAT_REDIRECT_DIRECTIONS)}, '
                         f'not {direction!r}')
    return ThreatRedirectSpec(entry['spell'], entry['name'], entry['quote'],
                              entry.get('swings', THREAT_REDIRECT_SWINGS),
                              entry.get('settle_ms', THREAT_REDIRECT_SETTLE_MS), direction)


SCRIPT_HIT_SETTLE_MS = 500
SCRIPT_HIT_STACKS_WITHIN_MS = 9000
SCRIPT_HIT_POSITION_TOLERANCE_YD = 0.5
SCRIPT_HIT_POSITION_WITHIN_MS = 2000
SCRIPT_HIT_RECEIVERS = (TARGET, STRIKER, CASTER)
SCRIPT_HIT_STATED_HANDS = frozenset({'off'})


@dataclass(frozen=True)
class ScriptHitSpec:
    spell: int
    name: str
    quote: str
    hit_spell: int
    trials: int
    minimum_hits: int
    casts: tuple[tuple[int, str], ...] = ()
    strike_spell: int = 0
    striker_entry: int = TAKEN_HIT_STRIKER_ENTRY
    caster_auras: tuple[tuple[int, int], ...] = ()
    caster_health_pct: int | None = None
    settle_ms: int = SCRIPT_HIT_SETTLE_MS
    learn: tuple[int, ...] = ()
    receiver: str = TARGET
    control_casts: tuple[tuple[int, str], ...] | None = None
    value_spell: int | None = None
    value_effect: int = 0
    model_auras: tuple[int, ...] = ()
    unresisted: bool = False
    stat_auras: tuple[tuple[int, int], ...] = ()
    label_suffix: str = ''
    caster_entry: int | None = None
    hit_effect: int | None = None
    minion_model_auras: tuple[int, ...] = ()
    cast_power: int | None = None
    multiplier: float = 1.0
    strike_owned_entry: int | None = None
    receiver_auras: tuple[tuple[int, int], ...] = ()
    receiver_auras_after_casts: bool = False
    dummy_distance: float | None = None
    contract_note: str = ''
    weapon_only: bool = False
    normalized_value: bool = False
    effective_school: bool = False
    normalized_percent: bool = False
    value_rolls: bool = False
    strikes_per_cast: int | None = None
    caster_avoidance: tuple[float, float] | None = None
    receiver_aura_removals: tuple[tuple[int, int], ...] = ()
    no_wait_after_casts: bool = False
    stacks_read_before_removal: tuple[int, int] | None = None
    trial_position: tuple[int, float, float, float, float] | None = None
    level_points: bool = False
    hand: str | None = None
    target_entry: int | None = None
    creature_cast: bool = False
    setup_casts: tuple[tuple[int, str], ...] = ()
    creature_weapon: script_hit_creature.CreatureWeaponEntry | None = None
    value_overrides: bool = False


def script_hit_label(spec: ScriptHitSpec) -> str:
    return f'{spec.spell} script_hit {spec.hit_spell}' + (f' {spec.label_suffix}' if spec.label_suffix else '')


def script_hit_validate(spec: ScriptHitSpec):
    if spec.hit_spell == spec.spell:
        raise ValueError(f'{spec.spell} script_hit measures another spell than the one whose tooltip states it')
    if spec.trials < 1 or not 1 <= spec.minimum_hits:
        raise ValueError(f'{spec.spell} script_hit needs at least one trial and one hit')
    if not spec.casts and not spec.strike_spell and spec.caster_avoidance is None:
        raise ValueError(f'{spec.spell} script_hit needs a cast, a strike or a melee striker to set off the script')
    if spec.caster_avoidance is not None and (spec.strike_spell or spec.strike_owned_entry is not None):
        raise ValueError(f'{spec.spell} script_hit caster_avoidance sets a melee striker in place of strike_spell')
    if spec.receiver not in SCRIPT_HIT_RECEIVERS:
        raise ValueError(f'{spec.spell} script_hit receiver {spec.receiver!r} is not one of {SCRIPT_HIT_RECEIVERS}')
    if spec.receiver == STRIKER and not spec.strike_spell and spec.caster_avoidance is None:
        raise ValueError(f'{spec.spell} script_hit is received by a striker that never strikes')
    if spec.caster_health_pct is not None and not 0 < spec.caster_health_pct <= 100:
        raise ValueError(f'{spec.spell} script_hit caster health {spec.caster_health_pct} is not a percent')
    cast = {spell for spell, _ in spec.casts}
    if any(aura not in cast for aura in spec.model_auras):
        raise ValueError(f'{spec.spell} script_hit models auras {list(spec.model_auras)} that its casts do not apply')
    if spec.minion_model_auras and not spec.caster_entry:
        raise ValueError(f'{spec.spell} script_hit models minion auras {list(spec.minion_model_auras)} without a '
                         f'minion caster_entry')
    if spec.creature_cast and (not spec.caster_entry or spec.multiplier != 1.0):
        raise ValueError(f'{spec.spell} script_hit creature_cast reads the hits of a caster_entry creature and takes '
                         f'no multiplier')
    if spec.strike_owned_entry is not None and (not spec.strike_spell or spec.strike_owned_entry < 1):
        raise ValueError(f'{spec.spell} script_hit strike_owned_entry needs a strike_spell and a positive entry')
    if (spec.control_casts is not None and tuple(spec.control_casts) == tuple(spec.casts)
            and spec.strike_owned_entry is None):
        raise ValueError(f'{spec.spell} script_hit control_casts repeat the casts; the arms would differ in nothing')
    if spec.multiplier <= 0:
        raise ValueError(f'{spec.spell} script_hit multiplier {spec.multiplier} is not a positive factor')
    if spec.effective_school and not spec.normalized_value:
        raise ValueError(f'{spec.spell} script_hit effective_school is a part of normalized_value')
    if spec.value_overrides and (spec.value_spell is None or not spec.normalized_value):
        raise ValueError(f'{spec.spell} script_hit value_overrides reads the points of a value_spell, for a '
                         f'normalized_value hit only: the rolled values of any other hit read the raw base points')
    if spec.normalized_percent and not spec.weapon_only:
        raise ValueError(f'{spec.spell} script_hit normalized_percent is a part of weapon_only')
    if spec.hand is not None and (spec.hand not in SCRIPT_HIT_STATED_HANDS or not spec.normalized_percent):
        raise ValueError(f'{spec.spell} script_hit hand is one of {sorted(SCRIPT_HIT_STATED_HANDS)}, the hand the '
                         f'tooltip states, for a normalized_percent hit only, not {spec.hand!r}')
    if spec.strikes_per_cast is not None and (type(spec.strikes_per_cast) is not int or spec.strikes_per_cast < 1
                                             or not spec.caster_entry or not spec.casts or spec.strike_spell):
        raise ValueError(f'{spec.spell} script_hit counts strikes per cast as a positive integer, for a minion '
                         f'caster_entry whose last cast sets off the strikes, without a strike_spell')
    if spec.receiver_aura_removals or spec.no_wait_after_casts or spec.stacks_read_before_removal:
        if spec.receiver != TARGET or not spec.receiver_aura_removals or not spec.casts:
            raise ValueError(f'{spec.spell} script_hit receiver_aura_removals need casts and the dummy receiver')
        if any(delay < 0 for _, delay in spec.receiver_aura_removals):
            raise ValueError(f'{spec.spell} script_hit receiver_aura_removals delays are not negative')
        if spec.receiver_auras:
            raise ValueError(f'{spec.spell} script_hit receiver_aura_removals do not combine with receiver_auras')
        if spec.stacks_read_before_removal and spec.stacks_read_before_removal[1] < 1:
            raise ValueError(f'{spec.spell} script_hit stacks_read_before_removal expects at least one stack')
    if (spec.receiver_auras or spec.receiver_auras_after_casts) and (
            spec.receiver != TARGET or not spec.receiver_auras or any(stacks < 1 for _, stacks in spec.receiver_auras)):
        raise ValueError(f'{spec.spell} script_hit receiver_auras hold at least one stack on the dummy receiver, and '
                         f'their timing needs them')
    if spec.trial_position is not None and (spec.receiver != TARGET or not spec.casts):
        raise ValueError(f'{spec.spell} script_hit trial_position restores a caster that casts at the dummy receiver')
    if spec.target_entry is not None and (type(spec.target_entry) is not int or spec.target_entry < 1
                                          or spec.receiver != TARGET):
        raise ValueError(f'{spec.spell} script_hit target_entry {spec.target_entry!r} replaces the creature entry of '
                         f'the dummy receiver with a positive entry')


def script_hit_clean_start(spec: ScriptHitSpec, trial: int) -> list[dict]:
    label = f'{script_hit_label(spec)} SETUP clean {trial}'
    return [{'action': 'assert', 'label': f'{label} {spell}', 'actor': TARGET, 'metric': 'aura', 'spell': spell,
             'equals': 0} for spell, _ in spec.receiver_aura_removals] + \
        [{'action': 'assert', 'label': f'{label} {spec.stacks_read_before_removal[0]}', 'actor': TARGET,
          'metric': 'aura_stacks', 'spell': spec.stacks_read_before_removal[0], 'equals': 0}]


def script_hit_location(spec: ScriptHitSpec) -> dict:
    map_id, x, y, z, orientation = spec.trial_position
    return {'map': map_id, 'x': x, 'y': y, 'z': z, 'o': orientation}


def script_hit_relocate(spec: ScriptHitSpec, arm: str, trial: int) -> list[dict]:
    if spec.trial_position is None:
        return []
    location = script_hit_location(spec)
    label = f'{script_hit_label(spec)} SETUP position {arm} {trial}'
    return [{'action': 'teleport', 'actor': CASTER, **location}] + \
        [{'action': 'assert', 'label': f'{label} {axis}', 'actor': CASTER, 'metric': f'position_{axis}',
          'min': location[axis] - SCRIPT_HIT_POSITION_TOLERANCE_YD,
          'max': location[axis] + SCRIPT_HIT_POSITION_TOLERANCE_YD, 'within_ms': SCRIPT_HIT_POSITION_WITHIN_MS}
         for axis in ('x', 'y')] + \
        [measurement(f'{script_hit_label(spec)} dummy position {arm} {trial} {axis}', TARGET, f'position_{axis}')
         for axis in ('x', 'y')]


def script_hit_trial(records: Records, spec: ScriptHitSpec, arm: str, trial: int) -> list[dict]:
    steps = script_hit_relocate(spec, arm, trial)
    steps += script_hit_clean_start(spec, trial) if spec.stacks_read_before_removal and arm == 'treatment' else []
    steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks}
              for spell, stacks in spec.caster_auras]
    if spec.caster_avoidance is not None:
        dodge, parry = spec.caster_avoidance
        steps.append({'action': 'set_combat_avoidance', 'actor': CASTER, 'dodge': dodge, 'parry': parry})
    if spec.caster_health_pct is not None:
        steps.append({'action': 'set_health', 'actor': CASTER,
                      'value': spec.caster_health_pct * FIXTURE_MAX_HEALTH // 100, 'maximum': FIXTURE_MAX_HEALTH})
    held = [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks, 'target': spec.receiver}
            for spell, stacks in spec.receiver_auras]
    if not spec.receiver_auras_after_casts:
        steps += held
    casts = spec.control_casts if arm == 'control' and spec.control_casts is not None else spec.casts
    counted = spec.strikes_per_cast is not None and arm == 'treatment'
    for index, (spell, target) in enumerate(casts):
        if counted and index == len(casts) - 1:
            steps.append(script_hit_strike_read(spec, trial, BEFORE))
        cast_steps = hit_ratio_cast(records, spell, CASTER, target, spec.cast_power)
        if spec.no_wait_after_casts and index == len(casts) - 1:
            cast_steps = cast_steps[:-1]
        steps += cast_steps
    if spec.receiver_auras_after_casts:
        steps += held
    if spec.receiver_aura_removals:
        gated = bool(spec.stacks_read_before_removal) and arm == 'treatment'
        if gated:
            read_spell, read_stacks = spec.stacks_read_before_removal
            steps.append({'action': 'assert', 'label': f'{script_hit_label(spec)} SETUP stacks {trial}',
                          'actor': TARGET, 'metric': 'aura_stacks', 'spell': read_spell, 'equals': read_stacks,
                          'within_ms': SCRIPT_HIT_STACKS_WITHIN_MS})
        for spell, delay in spec.receiver_aura_removals:
            if delay:
                steps.append({'action': 'wait', 'label': f'{arm} before removing {spell} {trial}', 'ms': delay})
            if gated:
                steps.append({'action': 'assert', 'label': f'{script_hit_label(spec)} SETUP {spell} present {trial}',
                              'actor': TARGET, 'metric': 'aura', 'spell': spell, 'equals': 1})
            steps.append({'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': 0, 'target': spec.receiver})
    if spec.strike_spell and spec.strike_owned_entry is None:
        steps += [{'action': 'cast', 'actor': STRIKER, 'spell': spec.strike_spell, 'target': CASTER},
                  {'action': 'wait', 'label': f'{arm} strike {trial}', 'ms': TAKEN_HIT_STRIKE_WAIT_MS}]
    elif spec.strike_spell and arm != 'control':
        steps += [{'action': 'wait', 'label': f'{arm} before strike {trial}', 'ms': spec.settle_ms},
                  {'action': 'cast', 'actor': STRIKER, 'spell': spec.strike_spell, 'target_owner': CASTER,
                   'target_owned_entry': spec.strike_owned_entry},
                  {'action': 'wait', 'label': f'{arm} strike {trial}', 'ms': TAKEN_HIT_STRIKE_WAIT_MS}]
    elif spec.strike_spell:
        steps.append({'action': 'wait', 'label': f'{arm} before strike {trial}', 'ms': spec.settle_ms})
    steps.append({'action': 'wait', 'label': f'{arm} settle {trial}', 'ms': spec.settle_ms})
    return steps + ([script_hit_strike_read(spec, trial, AFTER)] if counted else [])


def script_hit_engage(spec: ScriptHitSpec) -> list[dict]:
    if spec.caster_avoidance is None:
        return []
    dodge, parry = spec.caster_avoidance
    return [{'action': 'set_combat_avoidance', 'actor': CASTER, 'dodge': dodge, 'parry': parry},
            {'action': 'attack', 'actor': CASTER, 'target': STRIKER},
            {'action': 'wait', 'label': f'{script_hit_label(spec)} engage', 'ms': AVOIDING_ENGAGE_MS},
            {'action': 'stop_attack', 'actor': CASTER},
            {'action': 'snapshot', 'actor': CASTER, 'metric': 'melee_attack_count',
             'save_as': script_hit_engage_snapshot(spec)}]


def script_hit_engage_snapshot(spec: ScriptHitSpec) -> str:
    return f'hit_{spec.spell}_{spec.hit_spell}_engaged'


def script_hit_engage_guard(spec: ScriptHitSpec) -> list[dict]:
    if spec.caster_avoidance is None:
        return []
    return [{'action': 'assert', 'label': f'{script_hit_label(spec)} SETUP own swings', 'actor': CASTER,
             'metric': 'melee_attack_count', 'equals': 0, 'relative_to': script_hit_engage_snapshot(spec)}]


def script_hit_strike_label(spec: ScriptHitSpec, trial: int, moment: str) -> str:
    return f'{script_hit_label(spec)} strikes {trial} {moment}'


def script_hit_strike_read(spec: ScriptHitSpec, trial: int, moment: str) -> dict:
    return measurement(script_hit_strike_label(spec, trial, moment), CASTER, 'owned_creature_spell_cast_count',
                       spell=spec.hit_spell, entry=spec.caster_entry)


def script_hit_strikes_record(spec: ScriptHitSpec, label: str) -> dict:
    return {'per_cast': spec.strikes_per_cast,
            'trials': [[script_hit_strike_label(spec, trial, BEFORE), script_hit_strike_label(spec, trial, AFTER)]
                       for trial in range(1, spec.trials + 1)],
            'landed': f'{label} landed', 'critical': f'{label} critical_hits'}


def script_hit_scenario(class_file: dict, spec: ScriptHitSpec) -> tuple[dict, list[Expectation]]:
    script_hit_validate(spec)
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'script_hit', spec.quote, 1)
    try:
        model = reference_script_hit_model(class_file, spec.spell, spec.hit_spell, spec.value_spell, spec.value_effect,
                                           (*spec.model_auras, *spec.minion_model_auras), spec.unresisted,
                                           spec.hit_effect, spec.weapon_only, spec.normalized_value,
                                           spec.effective_school, spec.normalized_percent, spec.value_rolls,
                                           spec.level_points, () if spec.caster_entry else spec.model_auras,
                                           hand=spec.hand, known_auras=not spec.creature_cast,
                                           creature=spec.creature_weapon.weapon if spec.creature_weapon else None,
                                           value_overrides=spec.value_overrides)
    except Unmodelled as error:
        raise NotModelled(f'{spec.spell} script_hit {spec.hit_spell}: {error.reason}') from error
    label = script_hit_label(spec)
    school_mask = records.field('Spell', spec.hit_spell, 'SchoolMask')
    heal = model.kind in HEAL_KINDS
    if spec.receiver == CASTER and not heal:
        raise ValueError(f'{spec.spell} script_hit reads a hit on the caster only for a heal')
    family = 'spell_heal' if heal else 'spell_damage'
    unblocked = {} if heal else {'blocked': False}
    receiver = {'target': spec.receiver, **({'caster_entry': spec.caster_entry} if spec.caster_entry else {})}
    labels = {'total': f'{label} total', 'count': f'{label} count'}
    reads = []
    if not heal:
        reads = [measurement(ARMOR_LABEL, spec.receiver, 'armor'),
                 measurement(VIEW_LEVEL_LABEL, CASTER, 'view_level', target=spec.receiver)]
        labels.update({'armor': ARMOR_LABEL, 'view_level': VIEW_LEVEL_LABEL})
        for school in magic_schools(school_mask):
            reads.append(measurement(resistance_label(school), spec.receiver, 'resistance', school=school))
            labels[f'resistance {school}'] = resistance_label(school)
    control_label = f'{label} control count'
    learned = dict.fromkeys((*spec.learn, *(spell for spell, _ in spec.setup_casts),
                             *(spell for spell, _ in spec.casts),
                             *(spell for spell, _ in spec.control_casts or ()),
                             *((spec.spell,) if spec.control_casts is not None else ())))
    steps = [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in learned] + reads
    for spell, target in spec.setup_casts:
        steps += hit_ratio_cast(records, spell, CASTER, target, spec.cast_power)
    steps += script_hit_engage(spec)
    for trial in range(1, spec.trials + 1):
        steps += script_hit_trial(records, spec, 'control', trial)
    steps += [{'action': 'wait', 'label': 'control drain', 'ms': DRAIN_MS},
              measurement(control_label, CASTER, f'{family}_count', spell=spec.hit_spell, **receiver)]
    if spec.stacks_read_before_removal:
        steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': 0, 'target': spec.receiver}
                  for spell, _ in spec.receiver_aura_removals]
    steps.append({'action': 'learn', 'actor': CASTER, 'spell': spec.spell})
    for trial in range(1, spec.trials + 1):
        steps += script_hit_trial(records, spec, 'treatment', trial)
    steps.append({'action': 'wait', 'label': 'drain', 'ms': DRAIN_MS})
    steps += script_hit_engage_guard(spec)
    for part in ('total', 'count'):
        steps.append(measurement(labels[part], CASTER, f'{family}_{part}', spell=spec.hit_spell, **receiver,
                                 critical=False, **unblocked))
    steps.append(measurement(f'{label} critical_hits', CASTER, f'{family}_count', spell=spec.hit_spell, **receiver,
                             critical=True))
    if spec.strikes_per_cast is not None:
        steps.append(measurement(f'{label} landed', CASTER, f'{family}_count', spell=spec.hit_spell, **receiver))
    steps += script_hit_creature.reads(spec.creature_weapon, label)
    steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': 0} for spell, _ in spec.caster_auras]
    steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': 0, 'target': spec.receiver}
              for spell, _ in spec.receiver_auras]
    waited = waited_ms(steps)
    if waited + TIMEOUT_MARGIN_MS > MAX_ACCELERATED_SCENARIO_MS:
        raise NotModelled(f'{spec.spell} script_hit waits {waited} ms, beyond the accelerated cap '
                          f'{MAX_ACCELERATED_SCENARIO_MS} ms')
    dummy_cast = next((spell for spell, target in spec.casts if target == TARGET), None)
    distance = dummy_placement(records, spec.spell, spec.dummy_distance, dummy_cast)
    creatures = ([creature_fixture(class_file, distance)] if spec.receiver == TARGET
                 or any(target == TARGET for _, target in spec.casts) else [])
    if spec.target_entry is not None:
        creatures[0]['entry'] = spec.target_entry
    if spec.strike_spell:
        creatures.append({'id': STRIKER, 'owner': CASTER, 'entry': spec.striker_entry, 'level': class_file['level'],
                          'health': STRIKER_HEALTH, 'distance': STRIKER_DISTANCE, 'stationary': True})
    if spec.caster_avoidance is not None:
        creatures.append({'id': STRIKER, 'owner': CASTER, 'entry': spec.striker_entry, 'level': class_file['level'],
                          'health': STRIKER_HEALTH, 'distance': STRIKER_DISTANCE, 'reaction': 2,
                          'stationary': True})
    setup = ([f'casts {[spell for spell, _ in spec.casts]}'] if spec.casts else []) + \
        ([f'a passive, stationary striker (creature entry {spec.striker_entry}) casts {spec.strike_spell} at the '
          f'caster'] if spec.strike_spell and spec.strike_owned_entry is None else []) + \
        ([f'a passive, stationary striker (creature entry {spec.striker_entry}) casts {spec.strike_spell} at the '
          f'caster\'s creature {spec.strike_owned_entry} in the treatment arm only'] if spec.strike_owned_entry
         is not None else []) + \
        ([f'has its dodge and parry set to {spec.caster_avoidance[0]:g}% and {spec.caster_avoidance[1]:g}% '
          f'(set_combat_avoidance) while a hostile, stationary melee striker (creature entry {spec.striker_entry}) '
          f'swings at it, engaged once by the caster\'s auto attack for {AVOIDING_ENGAGE_MS} ms before the control '
          f'trials; the caster\'s own melee swings after that engage must be 0, otherwise the run fails before '
          f'its reads'] if spec.caster_avoidance is not None else [])
    if spec.control_casts is None:
        control_text, control_rule = f'without {spec.spell} known', f'without {spec.spell}'
    else:
        control_text = (f'with {spec.spell} known that make the casts {[spell for spell, _ in spec.control_casts]} '
                        f'instead')
        control_rule = f'with the casts {[spell for spell, _ in spec.control_casts]} instead'
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour script hit {spec.hit_spell}',
        'contract': f'Each trial the caster {" and ".join(setup)}, {spec.trials} trials {control_text} '
                    f'(the control, which must count no {spec.hit_spell} hit) and {spec.trials} with it; the mean '
                    f'non-critical {spec.hit_spell} hit on {spec.receiver} is judged against the {spec.spell} '
                    f'tooltip read with the measured stats, its known modifiers and mitigation.'
                    + (f' {[spell for spell, _ in spec.stat_auras]} are set on the caster before its stats are '
                       f'measured.' if spec.stat_auras else '')
                    + (f' After the casts of every trial of both arms the harness removes the auras '
                       f'{[spell for spell, _ in spec.receiver_aura_removals]} from the {spec.receiver} '
                       f'(delays {[delay for _, delay in spec.receiver_aura_removals]} ms)'
                       + (f'; in the treatment arm it removes them once more before {spec.spell} is learned, every '
                          f'trial starts only if they are absent and {spec.stacks_read_before_removal[0]} holds no '
                          f'stack on the {spec.receiver}, and each removal follows a read that the aura is present '
                          f'and that {spec.stacks_read_before_removal[0]} holds '
                          f'{spec.stacks_read_before_removal[1]} stacks; a trial that breaks one of these voids the '
                          f'arm' if spec.stacks_read_before_removal else '') + '.'
                       if spec.receiver_aura_removals else '')
                    + (f' The auras {list(spec.receiver_auras)} are set on the {spec.receiver} in every trial of both '
                       f'arms, {"after the casts" if spec.receiver_auras_after_casts else "before the casts"}.'
                       if spec.receiver_auras else '')
                    + (dummy_placement_text(distance) if creatures else '')
                    + (f' The dummy is creature entry {spec.target_entry}.' if spec.target_entry is not None else '')
                    + (f' {spec.contract_note}' if spec.contract_note else '')
                    + (f' Before the control arm the caster casts {[spell for spell, _ in spec.setup_casts]} once.'
                       if spec.setup_casts else '')
                    + (f' Each treatment trial reads the {spec.hit_spell} casts of its creature {spec.caster_entry} '
                       f'before its last cast and after its settle, which must differ by {spec.strikes_per_cast}; the '
                       f'{spec.hit_spell} hits of any outcome are counted as landed.'
                       if spec.strikes_per_cast is not None else '')
                    + (f' The caster starts at map {spec.trial_position[0]} {list(spec.trial_position[1:4])} facing '
                       f'{spec.trial_position[4]:g}, and every trial of both arms first teleports it back there and '
                       f'reads its position within {SCRIPT_HIT_POSITION_TOLERANCE_YD:g} yd and the dummy\'s position '
                       f'before the trial\'s auras and casts; a trial whose caster is not back voids the run.'
                       if spec.trial_position is not None else ''),
        'players': [player_fixture(class_file)],
        'creatures': creatures,
        'steps': [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks}
                  for spell, stacks in spec.stat_auras] + base_steps(class_file) + steps,
        'timeout_ms': waited + TIMEOUT_MARGIN_MS}
    if spec.trial_position is not None:
        scenario['location'] = script_hit_location(spec)
    rule = f'{model.kind} hit of script-cast spell {spec.hit_spell} read from the {spec.spell} tooltip, ' \
           f'integer steps modelled; control arm {control_rule}; {prose_rule(entry.quote, spec.spell)}' + \
           (f'; the tooltip value times {spec.multiplier:g}' if spec.multiplier != 1.0 else '') + \
           ('; the points carry their per-level term at the caster level (SpellEffectInfo::CalcValue)'
            if spec.level_points else '') + \
           ('; a creature-cast hit: the class known auras are left out of the model, they modify only the damage '
            'the player is credited with' if spec.creature_cast else '') + \
           script_hit_creature.rule(spec.creature_weapon)
    record = {**model_record(model, school_mask, None, labels, spec.minimum_hits), 'hit_spell': spec.hit_spell,
              'tooltip_spell': spec.spell, 'control_label': control_label, 'gate_multiplier': spec.multiplier,
              'part': 0,
              'parts': 1, 'part_casts': spec.trials}
    if spec.control_casts is not None:
        record['control_text'] = control_rule
    if spec.value_spell is not None:
        record.update({'value_spell': spec.value_spell, 'value_effect': spec.value_effect})
    if spec.model_auras or spec.minion_model_auras:
        record['model_auras'] = [*spec.model_auras, *spec.minion_model_auras]
    taken = sorted({modifier.spell_id for modifier in model.modifiers if modifier.applies_to == DAMAGE_TAKEN})
    if taken:
        record['taken_auras'] = taken
    if spec.unresisted:
        record['unresisted'] = True
    if spec.hit_effect is not None:
        record['hit_effect'] = spec.hit_effect
    if spec.weapon_only:
        record['weapon_only'] = True
    if spec.normalized_value:
        record['normalized_value'] = True
    if spec.value_overrides:
        record['value_overrides'] = True
    if spec.effective_school:
        record['effective_school'] = True
    if spec.normalized_percent:
        record['normalized_percent'] = True
    if spec.hand is not None:
        record['hand'] = spec.hand
    if spec.value_rolls:
        record['value_rolls'] = True
    if spec.level_points:
        record['level_points'] = True
    if spec.creature_cast:
        record['creature_cast'] = True
    if spec.creature_weapon is not None:
        record[CREATURE_WEAPON] = script_hit_creature.record(spec.creature_weapon, label)
    if spec.target_entry is not None:
        record['target_entry'] = spec.target_entry
    if spec.strikes_per_cast is not None:
        record['strikes'] = script_hit_strikes_record(spec, label)
    return scenario, [Expectation(label, 'hit_mean', spec.spell, spec.hit_spell, 0, ' | '.join(model.displayed), rule,
                                  record)]


def script_hit_spec(entry: dict) -> ScriptHitSpec:
    for flag in ('weapon_only', 'normalized_value', 'effective_school', 'normalized_percent', 'value_rolls',
                 'level_points', 'creature_cast', 'value_overrides'):
        if type(entry.get(flag, False)) is not bool:
            raise ValueError(f'{entry["spell"]} script_hit {flag} is a boolean, not {entry[flag]!r}')
    return ScriptHitSpec(entry['spell'], entry['name'], entry['quote'], entry['hit_spell'], entry['trials'],
                         entry['minimum_hits'],
                         tuple((int(spell), str(target)) for spell, target in entry.get('casts', ())),
                         entry.get('strike_spell', 0), entry.get('striker_entry', TAKEN_HIT_STRIKER_ENTRY),
                         tuple((int(spell), int(stacks)) for spell, stacks in entry.get('caster_auras', ())),
                         entry.get('caster_health_pct'), entry.get('settle_ms', SCRIPT_HIT_SETTLE_MS),
                         tuple(entry.get('learn', ())), entry.get('receiver', TARGET),
                         None if 'control_casts' not in entry
                         else tuple((int(spell), str(target)) for spell, target in entry['control_casts']),
                         entry.get('value_spell'), int(entry.get('value_effect', 0)),
                         tuple(int(spell) for spell in entry.get('model_auras', ())),
                         bool(entry.get('unresisted', False)),
                         tuple((int(spell), int(stacks)) for spell, stacks in entry.get('stat_auras', ())),
                         entry.get('label_suffix', ''), entry.get('caster_entry'), entry.get('hit_effect'),
                         tuple(int(spell) for spell in entry.get('minion_model_auras', ())),
                         entry.get('cast_power'), float(entry.get('multiplier', 1.0)),
                         entry.get('strike_owned_entry'),
                         tuple((int(spell), int(stacks)) for spell, stacks in entry.get('receiver_auras', ())),
                         bool(entry.get('receiver_auras_after_casts', False)), entry.get('dummy_distance'),
                         entry.get('contract_note', ''), entry.get('weapon_only', False) is True,
                         entry.get('normalized_value', False) is True,
                         entry.get('effective_school', False) is True,
                         entry.get('normalized_percent', False) is True,
                         entry.get('value_rolls', False) is True, entry.get('strikes_per_cast'),
                         script_hit_avoidance(entry),
                         tuple((int(spell), int(delay)) for spell, delay in entry.get('receiver_aura_removals', ())),
                         entry.get('no_wait_after_casts', False) is True,
                         None if 'stacks_read_before_removal' not in entry
                         else tuple(int(value) for value in entry['stacks_read_before_removal']),
                         script_hit_trial_position(entry),
                         entry.get('level_points', False) is True, entry.get('hand'), entry.get('target_entry'),
                         entry.get('creature_cast', False) is True, script_hit_creature.setup_casts(entry),
                         script_hit_creature.parse(entry), entry.get('value_overrides', False) is True)


def script_hit_trial_position(entry: dict) -> tuple[int, float, float, float, float] | None:
    if 'trial_position' not in entry:
        return None
    position = entry['trial_position']
    if (type(position) is not dict or not {'map', 'x', 'y', 'z'} <= set(position) <= {'map', 'x', 'y', 'z', 'o'}
            or type(position['map']) is not int
            or any(type(position.get(axis, 0.0)) not in (int, float) for axis in ('x', 'y', 'z', 'o'))):
        raise ValueError(f'{entry["spell"]} script_hit trial_position is {{"map": id, "x", "y", "z": yards, '
                         f'optional "o": radians}}, not {position!r}')
    return (position['map'], float(position['x']), float(position['y']), float(position['z']),
            float(position.get('o', 0.0)))


def script_hit_avoidance(entry: dict) -> tuple[float, float] | None:
    try:
        return taken_outcome_avoidance(entry.get('caster_avoidance'))
    except ValueError:
        raise ValueError(f'{entry["spell"]} script_hit caster_avoidance is {{"dodge": percent, "parry": percent}}, '
                         f'not {entry["caster_avoidance"]!r}') from None


TAKEN_OUTCOME_ATTACKERS = 8
TAKEN_OUTCOME_REFRESH_MS = 4000
TAKEN_OUTCOME_ENGAGE_MS = 3000
TAKEN_OUTCOME_HEALTH = 1_000_000
TAKEN_OUTCOME_ARMS = ('control', 'treatment')
TAKEN_OUTCOME_MAX_STATE = 8
TAKEN_OUTCOME_SWING_MARGIN_MS = 300


@dataclass(frozen=True)
class TakenOutcomeSpec:
    spell: int
    name: str
    quote: str
    victim_state: int
    aura: int
    stacks: int
    expected_points: float
    arm_ms: int
    attackers: int = TAKEN_OUTCOME_ATTACKERS
    attacker_entry: int = DUMMY_ENTRY
    attacker_auras: tuple[int, ...] = ()
    refresh_ms: int = TAKEN_OUTCOME_REFRESH_MS
    learn: tuple[int, ...] = ()
    state_metric: str = ''
    arm_casts: tuple[tuple[str, int, str, int], ...] = ()
    caster_avoidance: tuple[float, float] | None = None
    label_suffix: str = ''
    one_swing: bool = False
    refresh_keeps_aura: bool = False


TAKEN_OUTCOME_ATTACKER_SWING_MS = 2000
TAKEN_OUTCOME_ABOVE_CONTROL = 'above_control'
TAKEN_OUTCOME_CAST_SETTLE_MS = 200


def taken_outcome_label(spec: TakenOutcomeSpec) -> str:
    return f'{spec.spell} {BEHAVIOUR_TAKEN_OUTCOME} {spec.aura}' + (f' {spec.label_suffix}' if spec.label_suffix else '')


def taken_outcome_attacker(index: int) -> str:
    return f'attacker{index + 1}'


def taken_outcome_reads(spec: TakenOutcomeSpec, arm: str, moment: str) -> list[dict]:
    label = taken_outcome_label(spec)
    return [measurement(f'{label} {arm} {moment} swings', CASTER, 'melee_attacks_taken'),
            measurement(f'{label} {arm} {moment} outcomes', CASTER, 'melee_attacks_taken',
                        victim_state=spec.victim_state)]


def taken_outcome_validate(spec: TakenOutcomeSpec):
    if not 0 <= spec.victim_state <= TAKEN_OUTCOME_MAX_STATE:
        raise ValueError(f'{spec.spell} taken_outcome victim_state {spec.victim_state} is not a VictimState')
    if not 1 <= spec.attackers <= TAKEN_OUTCOME_ATTACKERS:
        raise ValueError(f'{spec.spell} taken_outcome needs 1 to {TAKEN_OUTCOME_ATTACKERS} attackers')
    if spec.stacks < 1 or spec.arm_ms < spec.refresh_ms or spec.refresh_ms <= 0:
        raise ValueError(f'{spec.spell} taken_outcome needs a stacked aura and arms of whole refresh cycles')
    if spec.one_swing and (spec.arm_casts or spec.refresh_ms >= TAKEN_OUTCOME_ATTACKER_SWING_MS or
                           spec.stacks != 1 or not spec.attackers):
        raise ValueError(f'{spec.spell} taken_outcome one_swing needs stacks 1, no arm_casts and a refresh_ms below '
                         f'the {TAKEN_OUTCOME_ATTACKER_SWING_MS} ms attacker swing interval')
    if spec.refresh_keeps_aura and not spec.one_swing:
        raise ValueError(f'{spec.spell} taken_outcome refresh_keeps_aura needs one_swing')


def taken_outcome_cast_validate(spec: TakenOutcomeSpec):
    if not spec.arm_casts:
        if spec.caster_avoidance is not None:
            raise ValueError(f'{spec.spell} taken_outcome caster_avoidance needs arm_casts')
        return
    targets = {CASTER, TARGET, *(taken_outcome_attacker(index) for index in range(spec.attackers))}
    if tuple(arm for arm, _, _, _ in spec.arm_casts) != TAKEN_OUTCOME_ARMS or \
            len({spell for _, spell, _, _ in spec.arm_casts}) != 2 or spec.stacks != 1 or \
            spec.caster_avoidance is None or not all(target in targets for _, _, target, _ in spec.arm_casts) or \
            spec.expected_points < bonus_band(0) or \
            not all(TAKEN_OUTCOME_CAST_SETTLE_MS < cycle <= spec.arm_ms for _, _, _, cycle in spec.arm_casts):
        raise ValueError(f'{spec.spell} taken_outcome arm_casts names one different spell for control and treatment, '
                         f'each cast at the caster, the dummy or one of its attackers every cycle of more than '
                         f'{TAKEN_OUTCOME_CAST_SETTLE_MS} ms, with stacks 1, a caster_avoidance and a floor of at least '
                         f'{bonus_band(0):g} points')


def taken_outcome_cast_arm(records: Records, spec: TakenOutcomeSpec, arm: str, spell: int,
                           target: str, cycle_ms: int) -> list[dict]:
    dodge, parry = spec.caster_avoidance
    label = taken_outcome_label(spec)
    steps = []
    for cycle in range(spec.arm_ms // cycle_ms):
        steps += [{'action': 'set_combat_avoidance', 'actor': CASTER, 'dodge': dodge, 'parry': parry},
                  {'action': 'set_health', 'actor': CASTER, 'value': TAKEN_OUTCOME_HEALTH,
                   'maximum': TAKEN_OUTCOME_HEALTH}]
        steps += [step for step in hit_ratio_cast(records, spell, CASTER, target) if step['action'] != 'wait']
        steps.append({'action': 'wait', 'label': f'{arm} cast {cycle + 1}', 'ms': TAKEN_OUTCOME_CAST_SETTLE_MS})
        if cycle == 0:
            steps += taken_outcome_reads(spec, arm, 'start')
        steps += [{'action': 'wait', 'label': f'{arm} swings {cycle + 1}',
                   'ms': cycle_ms - TAKEN_OUTCOME_CAST_SETTLE_MS},
                  measurement(f'{label} {arm} casting {cycle + 1}', CASTER, 'casting')]
    return steps + taken_outcome_reads(spec, arm, 'end')


def taken_outcome_scenario(class_file: dict, spec: TakenOutcomeSpec) -> tuple[dict, list[Expectation]]:
    taken_outcome_validate(spec)
    taken_outcome_cast_validate(spec)
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'taken_outcome', spec.quote, spec.expected_points)
    for _, spell, _, _ in spec.arm_casts:
        class_file = armed_for(class_file, records, spell)
    attackers = [taken_outcome_attacker(index) for index in range(spec.attackers)]
    health = {'action': 'set_health', 'actor': CASTER, 'value': TAKEN_OUTCOME_HEALTH, 'maximum': TAKEN_OUTCOME_HEALTH}
    steps = [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in spec.learn] + [health]
    swing_ms = swing_interval(class_file) + TAKEN_OUTCOME_SWING_MARGIN_MS
    for attacker in attackers:
        steps += [{'action': 'set_aura', 'actor': CASTER, 'target': attacker, 'caster': attacker, 'spell': aura,
                   'stacks': 1} for aura in spec.attacker_auras]
        steps += [{'action': 'attack', 'actor': CASTER, 'target': attacker},
                  {'action': 'wait', 'label': f'engage {attacker}', 'ms': swing_ms}, health]
    steps += [{'action': 'stop_attack', 'actor': CASTER},
              {'action': 'wait', 'label': 'engage', 'ms': TAKEN_OUTCOME_ENGAGE_MS}]
    cycles = spec.arm_ms // spec.refresh_ms
    for arm, spell, target, cycle_ms in spec.arm_casts:
        steps += taken_outcome_cast_arm(records, spec, arm, spell, target, cycle_ms)
    for arm in TAKEN_OUTCOME_ARMS if not spec.arm_casts else ():
        kept = spec.refresh_keeps_aura and arm == 'treatment'
        if not kept:
            steps += taken_outcome_reads(spec, arm, 'start')
        aura = ([{'action': 'set_aura', 'actor': CASTER, 'spell': spec.aura, 'stacks': 0},
                 {'action': 'set_aura', 'actor': CASTER, 'spell': spec.aura, 'stacks': spec.stacks}]
                if arm == 'treatment' and not spec.one_swing else [])
        if spec.one_swing and arm == 'treatment':
            aura = [{'action': 'set_aura', 'actor': CASTER, 'target': attacker, 'caster': attacker,
                     'spell': spec.aura, 'stacks': stacks} for attacker in attackers
                    for stacks in ((1,) if kept else (0, 1))]
        for cycle in range(cycles):
            first_reads = taken_outcome_reads(spec, arm, 'start') if kept and cycle == 0 else []
            steps += aura + first_reads + [health, {'action': 'wait', 'label': f'{arm} swings {cycle + 1}',
                                                    'ms': spec.refresh_ms}]
            if spec.state_metric and cycle == 0:
                steps.append(measurement(f'{taken_outcome_label(spec)} {arm} {spec.state_metric}', CASTER,
                                         spec.state_metric))
        steps += taken_outcome_reads(spec, arm, 'end')
    if not spec.arm_casts and not spec.one_swing:
        steps.append({'action': 'set_aura', 'actor': CASTER, 'spell': spec.aura, 'stacks': 0})
    waited = waited_ms(steps)
    if waited + TIMEOUT_MARGIN_MS > MAX_ACCELERATED_SCENARIO_MS:
        raise NotModelled(f'{spec.spell} taken_outcome waits {waited} ms, beyond the accelerated cap '
                          f'{MAX_ACCELERATED_SCENARIO_MS} ms')
    creatures = [{'id': attacker, 'owner': CASTER, 'entry': spec.attacker_entry, 'level': class_file['level'],
                  'health': STRIKER_HEALTH, 'distance': STRIKER_DISTANCE, 'reaction': 2, 'stationary': True}
                 for attacker in attackers]
    dummy_casts = [spell for _, spell, target, _ in spec.arm_casts if target == TARGET]
    if dummy_casts:
        creatures.append(creature_fixture(class_file, dummy_placement(records, spec.spell, None, dummy_casts[0])))
    hasted = f' each carrying {list(spec.attacker_auras)}' if spec.attacker_auras else ''
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour taken outcome {spec.aura}'
                + (f' {spec.label_suffix}' if spec.label_suffix else ''),
        'contract': f'{spec.attackers} aggressive, stationary attackers (creature entry {spec.attacker_entry}, level '
                    f'{class_file["level"]}){hasted} melee the caster in front of it; the melee packets the caster '
                    f'receives are counted with and without victim state {spec.victim_state}, {spec.arm_ms} ms '
                    f'without {spec.aura} (the control) and {spec.arm_ms} ms with {spec.aura} '
                    + (f'set on every attacker that lacks it every {spec.refresh_ms} ms, never removed, the counts '
                       f'starting after the first application' if spec.refresh_keeps_aura else
                       f'removed and set again at {spec.stacks} stacks every {spec.refresh_ms} ms')
                    + ' (set_aura keeps the duration of an aura it finds); the outcome rates are compared. The '
                    f'caster engages each attacker with one swing interval of auto attack, then stops'
                    + (f'; it knows {list(spec.learn)} in both arms' if spec.learn else '') + '.'
                    if not spec.arm_casts else taken_outcome_cast_contract(class_file, spec),
        'players': [player_fixture(class_file)],
        'creatures': creatures,
        'steps': base_steps(class_file) + steps,
        'timeout_ms': waited + TIMEOUT_MARGIN_MS}
    label = taken_outcome_label(spec)
    reads = {arm: {f'{moment} {key}': f'{label} {arm} {moment} {key}' for moment in ('start', 'end')
                   for key in ('swings', 'outcomes')} for arm in TAKEN_OUTCOME_ARMS}
    if spec.state_metric:
        model_states = {arm: f'{label} {arm} {spec.state_metric}' for arm in TAKEN_OUTCOME_ARMS}
    else:
        model_states = {}
    model = {'kind': 'taken_outcome', 'reads': reads, 'states': model_states, 'expected_points': spec.expected_points,
             'victim_state': spec.victim_state, 'stacks': spec.stacks, 'quote': entry.quote}
    if spec.arm_casts:
        model['judge'] = TAKEN_OUTCOME_ABOVE_CONTROL
        model['arm_casts'] = {arm: [spell, target] for arm, spell, target, _ in spec.arm_casts}
        model['casting'] = {arm: [f'{label} {arm} casting {cycle + 1}' for cycle in range(spec.arm_ms // cycle_ms)]
                            for arm, _, _, cycle_ms in spec.arm_casts}
    return scenario, [Expectation(label, BEHAVIOUR_TAKEN_OUTCOME, spec.spell, spec.aura, None,
                                  str(spec.expected_points), prose_rule(entry.quote, spec.spell), model)]


def taken_outcome_cast_contract(class_file: dict, spec: TakenOutcomeSpec) -> str:
    casts = {arm: f'{spell} at {"itself" if target == CASTER else target} every {cycle_ms} ms'
             for arm, spell, target, cycle_ms in spec.arm_casts}
    dodge, parry = spec.caster_avoidance
    return (f'{spec.attackers} aggressive, stationary attackers (creature entry {spec.attacker_entry}, level '
            f'{class_file["level"]}) melee the caster in front of it after one engaging swing each. In each arm the '
            f'caster\'s dodge and parry chances are set to {dodge:g}% and {parry:g}% (set_combat_avoidance, a named '
            f'precondition fixture of both arms) and the caster casts {casts["control"]} (control) or '
            f'{casts["treatment"]} (treatment) for {spec.arm_ms} ms each; the counts '
            f'start {TAKEN_OUTCOME_CAST_SETTLE_MS} ms after the arm\'s first cast, and `casting` must read 1 at the '
            f'end of every cycle. The melee packets the caster receives are counted with and without victim state '
            f'{spec.victim_state}; the treatment share must lie above the control share (99% Newcombe difference '
            f'interval at or above {spec.expected_points:g} points; an interval below it alerts)'
            + (f'; it knows {list(spec.learn)} in both arms' if spec.learn else '') + '.')


def taken_outcome_avoidance(raw) -> tuple[float, float] | None:
    if raw is None:
        return None
    if not isinstance(raw, dict) or set(raw) != {'dodge', 'parry'} or not all(
            not isinstance(value, bool) and isinstance(value, (int, float)) and 0 <= value <= 100
            for value in raw.values()):
        raise ValueError(f'taken_outcome caster_avoidance is {{"dodge": percent, "parry": percent}}, not {raw!r}')
    return float(raw['dodge']), float(raw['parry'])


def taken_outcome_arm_casts(raw, refresh_ms: int) -> tuple[tuple[str, int, str, int], ...]:
    if raw is None:
        return ()
    if not isinstance(raw, dict) or set(raw) != set(TAKEN_OUTCOME_ARMS) or not all(
            isinstance(cast, list) and len(cast) in (2, 3) and type(cast[0]) is int and cast[0] > 0 and
            isinstance(cast[1], str) and all(type(cycle) is int for cycle in cast[2:]) for cast in raw.values()):
        raise ValueError(f'taken_outcome arm_casts is {{"control": [spell, target, cycle ms], "treatment": [...]}}, '
                         f'the cycle optional, not {raw!r}')
    return tuple((arm, raw[arm][0], raw[arm][1], raw[arm][2] if len(raw[arm]) == 3 else refresh_ms)
                 for arm in TAKEN_OUTCOME_ARMS)


def taken_outcome_spec(entry: dict) -> TakenOutcomeSpec:
    return TakenOutcomeSpec(entry['spell'], entry['name'], entry['quote'], entry['victim_state'], entry['aura'],
                            entry['stacks'], float(entry['expected_points']), entry['arm_ms'],
                            entry.get('attackers', TAKEN_OUTCOME_ATTACKERS),
                            entry.get('attacker_entry', DUMMY_ENTRY), tuple(entry.get('attacker_auras', ())),
                            entry.get('refresh_ms', TAKEN_OUTCOME_REFRESH_MS), tuple(entry.get('learn', ())),
                            entry.get('state_metric', ''),
                            taken_outcome_arm_casts(entry.get('arm_casts'),
                                                    entry.get('refresh_ms', TAKEN_OUTCOME_REFRESH_MS)),
                            taken_outcome_avoidance(entry.get('caster_avoidance')), entry.get('label_suffix', ''),
                            entry.get('one_swing', False) is True, entry.get('refresh_keeps_aura', False) is True)


CHARM_READ_MS = 500
CHARM_CLEANUP_MS = 15000
CHARM_SPELL_HIT_BONUS = 100.0
CHARM_FACTION_SNAPSHOT = 'faction_before_charm'


@dataclass(frozen=True)
class CharmImmunitySpec:
    spell: int
    name: str
    quote: str
    charm_spell: int
    words: str = 'charm'


def charm_immunity_label(spec: CharmImmunitySpec, arm: str) -> str:
    return f'{spec.spell} charm_immunity {spec.charm_spell} {arm}'


def charm_cleanup_steps(spec: CharmImmunitySpec, arm: str) -> list[dict]:
    def held(label: str, actor: str, metric: str, equals: int, **fields) -> dict:
        return {'action': 'assert', 'label': f'{spec.spell} {arm} CLEANUP: {label}', 'actor': actor,
                'metric': metric, **fields, 'equals': equals, 'within_ms': CHARM_CLEANUP_MS}

    return [{'action': 'set_aura', 'actor': CASTER, 'caster': TARGET, 'spell': spec.charm_spell, 'stacks': 0},
            held('no charm aura', CASTER, 'aura', 0, spell=spec.charm_spell),
            held('no charmer', CASTER, 'charmed', 0),
            held('control back', CASTER, 'controls_self', 1),
            held('faction back', CASTER, 'faction', 0, relative_to=CHARM_FACTION_SNAPSHOT),
            held('dummy attacks nobody', TARGET, 'victim', 0, target=CASTER),
            measurement(f'{spec.spell} {arm} dummy combat', TARGET, 'combat')]


def charm_immunity_scenario(class_file: dict, spec: CharmImmunitySpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'charm_immunity', spec.quote, STATE_ABSENT)
    if spec.words not in entry.quote:
        raise ValueError(f'{spec.spell} charm_immunity quote {entry.quote!r} does not name {spec.words!r}')

    def charm(arm: str) -> list[dict]:
        return [{'action': 'cast', 'actor': TARGET, 'spell': spec.charm_spell, 'target': CASTER},
                {'action': 'wait', 'label': f'{arm} charm', 'ms': CHARM_READ_MS},
                measurement(charm_immunity_label(spec, arm), CASTER, 'aura', spell=spec.charm_spell)]

    applied_label = charm_immunity_label(spec, 'applied')
    steps = (base_steps(class_file)
             + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell},
                {'action': 'snapshot', 'actor': CASTER, 'metric': 'faction', 'save_as': CHARM_FACTION_SNAPSHOT}]
             + charm('without') + charm_cleanup_steps(spec, 'without')
             + self_cast_attempt(spec.spell, facts_of(records, spec.spell), charm_immunity_label(spec, 'cast'))
             + [measurement(applied_label, CASTER, 'aura', spell=spec.spell)]
             + charm('with') + charm_cleanup_steps(spec, 'with'))
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour charm immunity',
        'contract': f'The dummy casts {spec.charm_spell} at the caster without {spec.spell} (the control) and again '
                    f'with {spec.spell} up; each time the charm aura is read {CHARM_READ_MS} ms after the cast, '
                    f'inside the charm, and the charm is then removed; after each arm the scenario asserts no charm '
                    f'aura, no charmer, the caster\'s own control and faction back and a dummy that attacks nobody, '
                    f'and fails otherwise; the dummy\'s combat state is read, not asserted, because a passive '
                    f'creature keeps a PvE combat reference (CreatureAI::UpdateVictim).',
        'players': [player_fixture(class_file)],
        'creatures': [{**creature_fixture(class_file), 'spell_hit_bonus': CHARM_SPELL_HIT_BONUS}],
        'steps': steps}
    waited = waited_ms(steps)
    cleanup_asserts = sum(step.get('within_ms') == CHARM_CLEANUP_MS for step in steps)
    scenario['timeout_ms'] = waited + cleanup_asserts * CHARM_CLEANUP_MS + TIMEOUT_MARGIN_MS
    rule = prose_rule(entry.quote, spec.spell)
    model = {'kind': 'charm_immunity', 'quote': entry.quote}
    return scenario, [
        Expectation(charm_immunity_label(spec, 'without'), BEHAVIOUR_IMMUNITY, spec.spell, spec.charm_spell, None,
                    str(STATE_PRESENT), rule, model),
        Expectation(charm_immunity_label(spec, 'cast'), BEHAVIOUR_IMMUNITY, spec.spell, spec.spell, None,
                    str(NO_CAST_FAILURE), rule, model),
        Expectation(applied_label, BEHAVIOUR_IMMUNITY, spec.spell, spec.spell, None, str(STATE_PRESENT), rule,
                    model),
        Expectation(charm_immunity_label(spec, 'with'), BEHAVIOUR_IMMUNITY, spec.spell, spec.charm_spell, None,
                    str(STATE_ABSENT), rule, model)]


def charm_immunity_spec(entry: dict) -> CharmImmunitySpec:
    return CharmImmunitySpec(entry['spell'], entry['name'], entry['quote'], entry['charm_spell'],
                             entry.get('words', 'charm'))


def sized_behaviour(entry: dict, trials: dict[str, int | dict] | None) -> dict:
    if not trials or entry.get('kind') != 'hit_ratio':
        return entry
    label = hit_ratio_entry_label(entry)
    if label not in trials:
        return entry
    size = trials[label]
    return {**entry, **size} if isinstance(size, dict) else {**entry, 'trials': size}


def hit_ratio_entry_trial_limit(class_file: dict, entry: dict) -> int:
    _, (expectation, *_) = behaviour_scenario(class_file, {**entry, 'trials': 1, 'parts': 1})
    return int(expectation.model['trial_limit'])


def generated_trial_ceiling(class_file: dict, entry: dict) -> int | None:
    limit = hit_ratio_entry_trial_limit(class_file, entry)
    return limit if entry.get('trials', HIT_RATIO_TRIALS) > limit else None


def pooled_pilot_size(class_file: dict, entry: dict, trials: int) -> int | dict:
    limit = hit_ratio_entry_trial_limit(class_file, entry)
    if trials <= limit:
        return trials
    parts = math.ceil(trials / limit)
    return {'trials': math.ceil(trials / parts), 'parts': parts}


DETECTION_WAIT_MS = 1500
DETECTION_DISTANCE_YD = 10.0
DETECTION_METRIC = 'can_detect'
DETECTION_MOMENTS = ('shown', 'hidden', 'revealed', 'unrevealed')
DETECTION_PREDICATE = 'predicate'
DETECTION_CLIENT = 'client'
DETECTION_CLIENT_METRIC = 'nearby_creature_at_client'
DETECTION_STEP_YD = 3.0
DETECTION_STEP_WAIT_MS = 1000


@dataclass(frozen=True)
class DetectionSpec:
    spell: int
    name: str
    quote: str
    reveal_aura: int
    hide_auras: tuple[tuple[int, str], ...]
    distance: float = DETECTION_DISTANCE_YD
    wait_ms: int = DETECTION_WAIT_MS
    read: str = DETECTION_PREDICATE
    step_yd: float = DETECTION_STEP_YD
    step_wait_ms: int = DETECTION_STEP_WAIT_MS


def detection_label(spec: DetectionSpec, name: str, moment: str) -> str:
    reading = ' client' if spec.read == DETECTION_CLIENT else ''
    return f'{spec.spell} behaviour_detection{reading} {name} {moment}'


def detection_metric(spec: DetectionSpec) -> str:
    return DETECTION_CLIENT_METRIC if spec.read == DETECTION_CLIENT else DETECTION_METRIC


def detection_scenario(class_file: dict, spec: DetectionSpec) -> tuple[dict, list[Expectation]]:
    if not spec.hide_auras or len({name for _, name in spec.hide_auras}) != len(spec.hide_auras):
        raise ValueError(f'{spec.spell} detection needs hide auras with distinct names')
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'detection', spec.quote, 1.0)
    dummy = {**creature_fixture(class_file), 'distance': spec.distance}

    def read(name: str, moment: str) -> list[dict]:
        settle = [{'action': 'wait', 'label': f'{name} {moment} settle', 'ms': spec.wait_ms}]
        if spec.read != DETECTION_CLIENT:
            return settle + [measurement(detection_label(spec, name, moment), CASTER, DETECTION_METRIC,
                                         target=TARGET)]
        steps = [{'action': 'relocate', 'actor': CASTER, 'dy': spec.step_yd},
                 {'action': 'wait', 'label': f'{name} {moment} step out', 'ms': spec.step_wait_ms},
                 {'action': 'relocate', 'actor': CASTER, 'dy': -spec.step_yd},
                 {'action': 'wait', 'label': f'{name} {moment} step back', 'ms': spec.step_wait_ms}]
        return settle + steps + [measurement(detection_label(spec, name, moment), CASTER, DETECTION_CLIENT_METRIC,
                                             entry=dummy['entry'])]

    def aura(spell: int, stacks: int, caster: str | None = None) -> dict:
        return {'action': 'set_aura', 'actor': CASTER, 'target': TARGET, 'spell': spell, 'stacks': stacks,
                **({'caster': caster} if caster else {})}

    steps = base_steps(class_file)
    expectations = []
    for hide, name in spec.hide_auras:
        steps += (read(name, 'shown') + [aura(hide, 1)] + read(name, 'hidden')
                  + [aura(spec.reveal_aura, 1, CASTER)] + read(name, 'revealed')
                  + [aura(spec.reveal_aura, 0, CASTER)] + read(name, 'unrevealed') + [aura(hide, 0)])
        for before, after, before_expected, expected in (('shown', 'hidden', 1.0, 0.0),
                                                         ('hidden', 'revealed', 0.0, 1.0),
                                                         ('revealed', 'unrevealed', 1.0, 0.0)):
            model = {'kind': 'metric_delta', 'before_label': detection_label(spec, name, before),
                     'after_label': detection_label(spec, name, after), 'expected': expected,
                     'before_expected': before_expected, 'metric': detection_metric(spec), 'quote': entry.quote}
            expectations.append(Expectation(detection_label(spec, name, after), BEHAVIOUR_METRIC_DELTA, spec.spell,
                                            spec.reveal_aura, None, f'{expected:g}',
                                            prose_rule(entry.quote, spec.spell), model))
    if spec.read == DETECTION_CLIENT:
        title = f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour detection client'
        contract = (f'The caster has a dummy {spec.distance:g} yd away in its client-visible set; for each of '
                    f'{list(spec.hide_auras)} the dummy leaves that set once hidden by that aura, returns once '
                    f'{spec.reveal_aura} is set on it with the caster as its caster, and leaves it once that is '
                    f'removed; before each read the caster steps {spec.step_yd:g} yd aside and back, '
                    f'{spec.step_wait_ms} ms apart, so the server runs its own visibility update.')
    else:
        title = f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour detection'
        contract = (f'The caster can detect a dummy {spec.distance:g} yd away (Unit::CanSeeOrDetect); for each of '
                    f'{list(spec.hide_auras)} it is hidden by that aura (not detected), then {spec.reveal_aura} is set '
                    f'on it with the caster as its caster (detected again), then removed (hidden again); each read '
                    f'follows {spec.wait_ms} ms.')
    scenario = {
        'schema': 1,
        'name': title,
        'contract': contract,
        'players': [player_fixture(class_file)],
        'creatures': [dummy],
        'steps': steps}
    return scenario, expectations


def detection_spec(entry: dict) -> DetectionSpec:
    return DetectionSpec(entry['spell'], entry['name'], entry['quote'], int(entry['reveal_aura']),
                         tuple((int(spell), str(name)) for spell, name in entry['hide_auras']),
                         float(entry.get('distance', DETECTION_DISTANCE_YD)),
                         int(entry.get('wait_ms', DETECTION_WAIT_MS)),
                         detection_read(entry.get('read', DETECTION_PREDICATE), entry['spell']),
                         float(entry.get('step_yd', DETECTION_STEP_YD)),
                         int(entry.get('step_wait_ms', DETECTION_STEP_WAIT_MS)))


def detection_read(read: str, spell: int) -> str:
    if read not in (DETECTION_PREDICATE, DETECTION_CLIENT):
        raise ValueError(f'{spell} detection read {read!r} is neither {DETECTION_PREDICATE!r} nor '
                         f'{DETECTION_CLIENT!r}')
    return read


SOURCE_STACK_WAIT_MS = 1500
SOURCE_STACK_ARMS = ('none', 'one', 'two')


@dataclass(frozen=True)
class SourceStackSpec:
    spell: int
    name: str
    quote: str
    metrics: tuple[str, ...]
    caster_auras: tuple[int, ...] = ()
    wait_ms: int = SOURCE_STACK_WAIT_MS


def source_stack_label(spec: SourceStackSpec, metric: str, arm: str) -> str:
    return f'{spec.spell} behaviour_source_stack {metric} {arm}'


def source_stack_scenario(class_file: dict, spec: SourceStackSpec) -> tuple[dict, list[Expectation]]:
    if not spec.metrics:
        raise ValueError(f'{spec.spell} source_stack reads at least one stat')
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'source_stack', spec.quote, 1.0)
    facts = facts_of(records, spec.spell)

    def cast(actor: str) -> list[dict]:
        return ([{'action': 'set_aura', 'actor': actor, 'spell': aura, 'stacks': 1} for aura in spec.caster_auras]
                + [{'action': 'reset_cooldown', 'actor': actor, 'spell': spec.spell}]
                + [{**step, 'actor': actor} for step in required_aura_steps(facts)]
                + [{'action': 'cast', 'actor': actor, 'spell': spec.spell, 'target': actor},
                   {'action': 'wait', 'label': f'{actor} {spec.spell} settle', 'ms': spec.wait_ms}])

    def reads(arm: str) -> list[dict]:
        return ([measurement(source_stack_label(spec, metric, arm), CASTER, metric) for metric in spec.metrics]
                + [measurement(source_stack_label(spec, f'aura {source}', arm), CASTER, 'aura', spell=spec.spell,
                               caster=source) for source in (CASTER, ALLY)])

    second = {'cast failure': measurement(source_stack_label(spec, 'ally cast failure', 'two'), ALLY, 'cast_failure',
                                          spell=spec.spell),
              'own copy': measurement(source_stack_label(spec, 'ally carries ally', 'two'), ALLY, 'aura',
                                      spell=spec.spell, caster=ALLY)}
    steps = (base_steps(class_file)
             + [{'action': 'learn', 'actor': actor, 'spell': spec.spell} for actor in (CASTER, ALLY)]
             + [{'action': 'group', 'actor': CASTER, 'target': ALLY}]
             + [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': 1} for aura in spec.caster_auras]
             + [{'action': 'wait', 'label': 'mounted settle', 'ms': spec.wait_ms}]
             + reads('none') + cast(CASTER) + reads('one') + cast(ALLY) + reads('two') + list(second.values()))
    model = {'kind': 'source_stack', 'metrics': list(spec.metrics), 'quote': entry.quote,
             'reads': {metric: {arm: source_stack_label(spec, metric, arm) for arm in SOURCE_STACK_ARMS}
                       for metric in spec.metrics},
             'sources': {arm: [source_stack_label(spec, f'aura {source}', arm) for source in (CASTER, ALLY)]
                         for arm in SOURCE_STACK_ARMS},
             'second_source': {key: step['label'] for key, step in second.items()}}
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour source stack',
        'contract': f'The caster and a grouped {ALLY}, both carrying {list(spec.caster_auras)}, each cast '
                    f'{spec.spell}; {list(spec.metrics)} are read on the caster with no source, with its own and '
                    f'with both, and each stat with both sources must read the one-source value; the ally\'s cast '
                    f'failure and its own copy are read after its cast.',
        'players': [player_fixture(class_file), {**player_fixture(class_file), 'id': ALLY}],
        'steps': steps}
    return scenario, [Expectation(f'{spec.spell} behaviour_source_stack', BEHAVIOUR_SOURCE_STACK, spec.spell,
                                  spec.spell, None, 'one source', prose_rule(entry.quote, spec.spell), model)]


def source_stack_spec(entry: dict) -> SourceStackSpec:
    return SourceStackSpec(entry['spell'], entry['name'], entry['quote'], tuple(entry['metrics']),
                           tuple(int(aura) for aura in entry.get('caster_auras', ())),
                           int(entry.get('wait_ms', SOURCE_STACK_WAIT_MS)))


STAT_GAIN_SETTLE_MS = 200
STAT_GAIN_WAIT_MS = 500
STAT_GAIN_RETURN = 'return'


@dataclass(frozen=True)
class StatGainArm:
    name: str
    learn: tuple[int, ...] = ()
    auras: tuple[tuple[int, int], ...] = ()
    gain: float | None = None


@dataclass(frozen=True)
class StatGainSpec:
    spell: int
    name: str
    quote: str
    cast_spell: int
    metric: str
    arms: tuple[StatGainArm, ...]
    terms: tuple[AbsorbTerm, ...]
    cast_target: str = CASTER
    fields: tuple[tuple[str, int], ...] = ()
    clear_auras: tuple[int, ...] = ()
    target_health_pct: int | None = None
    label_suffix: str = ''
    wait_ms: int = STAT_GAIN_WAIT_MS
    attribute_stat: bool = False


def stat_gain_label(spec: StatGainSpec) -> str:
    return f'{spec.spell} {BEHAVIOUR_METRIC_DELTA}' + (f' {spec.label_suffix}' if spec.label_suffix else '')


def stat_gain_mark(spec: StatGainSpec, arm: str, key: str) -> str:
    return f'{stat_gain_label(spec)} {arm} {key}'


STAT_GAIN_AURA_EFFECTS = frozenset({6, 35, 65, 119, 128, 129, 143})
STAT_GAIN_TRIGGER_EFFECTS = frozenset({64, 142})
STAT_GAIN_ATTRIBUTION = 'attribution'
STAT_GAIN_STAT_READ = 'Unit::GetStat(stat), the client field UNIT_FIELD_STAT0 + stat that Player::UpdateStats stores'
STAT_GAIN_READS = {
    'armor': 'Unit::GetArmor, the client field UNIT_FIELD_RESISTANCES + 0',
    'attack_power': 'Unit::GetTotalAttackPowerValue(BASE_ATTACK), from the client fields UNIT_FIELD_ATTACK_POWER, '
                    'UNIT_FIELD_ATTACK_POWER_MODS and UNIT_FIELD_ATTACK_POWER_MULTIPLIER',
    'spell_power': 'Unit::SpellBaseDamageBonusDone(school mask), the function the engine calls at use time; '
                   'in the source, Player::UpdateSpellDamageAndHealingBonus (StatSystem.cpp:282-291) copies it to '
                   'PLAYER_FIELD_MOD_DAMAGE_DONE_POS + school, a field this run does not read',
}


def applies_aura(records: Records, spell: int) -> bool:
    return any(effect in STAT_GAIN_AURA_EFFECTS for effect in facts_of(records, spell).effects)


def cast_auras(records: Records, spell: int) -> list[int]:
    found = [spell] if applies_aura(records, spell) else []
    for effect, kind in enumerate(facts_of(records, spell).effects):
        triggered = records.field('Spell', spell, f'EffectTriggerSpell[{effect}]')
        if kind in STAT_GAIN_TRIGGER_EFFECTS and triggered and applies_aura(records, triggered):
            found.append(triggered)
    return found


def stat_gain_withheld_arm(spec: StatGainSpec) -> str | None:
    if (spec.spell in spec.arms[0].learn or spec.arms[0].gain is None
            or not any(spec.spell in arm.learn for arm in spec.arms[1:])):
        return None
    return spec.arms[0].name


def stat_gain_attribution(records: Records, spec: StatGainSpec) -> dict | None:
    own_cast = spec.cast_spell == spec.spell and spec.spell in spec.clear_auras
    withheld = stat_gain_withheld_arm(spec)
    read = STAT_GAIN_READS.get(spec.metric) or (STAT_GAIN_STAT_READ if spec.attribute_stat else None)
    if not spec.clear_auras or not (own_cast or withheld) or read is None:
        return None
    candidates = list(dict.fromkeys([*spec.clear_auras, *cast_auras(records, spec.cast_spell)]))
    return {'spell': spec.spell, 'auras': list(spec.clear_auras), 'candidates': candidates, 'withheld_arm': withheld,
            'read': read}


def target_aura_steps(spec: StatGainSpec, spells, stacks: int = 0) -> list[dict]:
    return [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks,
             **({'target': spec.cast_target} if spec.cast_target != CASTER else {})} for spell in spells]


def stat_gain_aura_reads(spec: StatGainSpec, arm: str, candidates: list[int], moment: str) -> tuple[list, dict]:
    labels = [[aura, stat_gain_mark(spec, arm, f'aura {aura} {moment}')] for aura in candidates]
    count = stat_gain_mark(spec, arm, f'auras {moment}')
    casts = stat_gain_mark(spec, arm, f'casts {moment}')
    steps = [measurement(label, spec.cast_target, 'aura', spell=aura) for aura, label in labels]
    steps += [measurement(count, spec.cast_target, 'applied_aura_count'),
              measurement(casts, CASTER, 'spell_cast_count', spell=spec.cast_spell)]
    return steps, {'auras': labels, 'count': count, 'casts': casts}


def stat_gain_validate(spec: StatGainSpec):
    names = [arm.name for arm in spec.arms]
    if len(names) < 2 or len(set(names)) != len(names):
        raise ValueError(f'{spec.spell} stat_gain needs at least two distinct arms, here {names}')
    if spec.cast_target not in (CASTER, ALLY):
        raise ValueError(f'{spec.spell} stat_gain casts at the caster or the ally, not {spec.cast_target!r}')
    if not spec.terms and any(arm.gain is None for arm in spec.arms):
        raise ValueError(f'{spec.spell} stat_gain judges an arm by a formula without terms')
    if not any(arm.gain is None for arm in spec.arms):
        raise ValueError(f'{spec.spell} stat_gain needs an arm judged by the formula')
    if spec.target_health_pct is not None and spec.cast_target != ALLY:
        raise ValueError(f'{spec.spell} stat_gain sets the health of an ally it does not cast at')
    if spec.attribute_stat and spec.metric != 'stat':
        raise ValueError(f'{spec.spell} stat_gain attributes a stat read only for the stat metric')


def stat_gain_scenario(class_file: dict, spec: StatGainSpec) -> tuple[dict, list[Expectation]]:
    stat_gain_validate(spec)
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'stat_gain', spec.quote, 0.0)
    facts = facts_of(records, spec.cast_spell)
    attribution = stat_gain_attribution(records, spec)
    steps = (base_steps(class_file) + ally_group_steps({spec.cast_target})
             + [{'action': 'learn', 'actor': CASTER, 'spell': spec.cast_spell}])
    arms = []
    for arm in spec.arms:
        steps += [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in arm.learn]
        steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks}
                  for spell, stacks in arm.auras]
        steps += target_aura_steps(spec, spec.clear_auras)
        steps.append({'action': 'wait', 'label': f'{arm.name} settle', 'ms': STAT_GAIN_SETTLE_MS})
        terms = []
        for term_index, term in enumerate(spec.terms):
            labels = []
            for read_index, (metric, fields) in enumerate(term.reads):
                label = stat_gain_mark(spec, arm.name, f'term {term_index} {read_index}')
                steps.append(measurement(label, CASTER, metric, **dict(fields)))
                labels.append(label)
            terms.append(labels)
        before, after = stat_gain_mark(spec, arm.name, BEFORE), stat_gain_mark(spec, arm.name, AFTER)
        reads = {}
        if attribution:
            aura_steps, reads[BEFORE] = stat_gain_aura_reads(spec, arm.name, attribution['candidates'], BEFORE)
            steps += aura_steps
        steps.append(measurement(before, spec.cast_target, spec.metric, **dict(spec.fields)))
        if spec.target_health_pct is not None:
            steps.append(fixture_health_step(spec.cast_target, spec.target_health_pct))
        steps += ([{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.cast_spell}]
                  + cast_gate_power_step(facts) + required_aura_steps(facts)
                  + [{'action': 'cast', 'actor': CASTER, 'spell': spec.cast_spell, 'target': spec.cast_target},
                     {'action': 'wait', 'label': f'{arm.name} cast wait', 'ms': facts.cast_time_ms + spec.wait_ms},
                     measurement(after, spec.cast_target, spec.metric, **dict(spec.fields))])
        if attribution:
            aura_steps, reads[AFTER] = stat_gain_aura_reads(spec, arm.name, attribution['candidates'], AFTER)
            reads[STAT_GAIN_RETURN] = stat_gain_mark(spec, arm.name, STAT_GAIN_RETURN)
            steps += (aura_steps + target_aura_steps(spec, spec.clear_auras)
                      + [{'action': 'wait', 'label': f'{arm.name} return', 'ms': STAT_GAIN_SETTLE_MS},
                         measurement(reads[STAT_GAIN_RETURN], spec.cast_target, spec.metric, **dict(spec.fields))])
        steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': 0} for spell, _ in arm.auras]
        arms.append({'name': arm.name, 'before': before, 'after': after, 'gain': arm.gain, 'terms': terms,
                     **({STAT_GAIN_ATTRIBUTION: reads} if attribution else {})})
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour stat gain'
                + (f' {spec.label_suffix}' if spec.label_suffix else ''),
        'contract': f'Each arm {[arm.name for arm in spec.arms]} learns its spells, sets its auras on the caster, '
                    f'reads the caster\'s stats the formula names, then the {spec.metric} of the '
                    f'{spec.cast_target} right before and right after a real cast of {spec.cast_spell} at it; the '
                    f'gain is judged exactly against the arm\'s stated gain, or within the truncation of the '
                    f'formula on the stats read.'
                    + (f' Around each cast it reads the auras {attribution["candidates"]} and the aura count of the '
                       f'{spec.cast_target} and the caster\'s casts of {spec.cast_spell}, then removes '
                       f'{attribution["auras"]} and reads the {spec.metric} again.'
                       if attribution else ''),
        'players': [player_fixture(class_file)] + ally_players(class_file, {spec.cast_target}),
        'steps': steps}
    model = {'kind': 'stat_gain', 'arms': arms, 'coefficients': [term.coefficient for term in spec.terms],
             'metric': spec.metric, 'quote': entry.quote,
             **({STAT_GAIN_ATTRIBUTION: attribution} if attribution else {})}
    return scenario, [Expectation(stat_gain_label(spec), BEHAVIOUR_METRIC_DELTA, spec.spell, spec.cast_spell, None,
                                  '0', prose_rule(entry.quote, spec.spell), model)]


def stat_gain_spec(entry: dict) -> StatGainSpec:
    arms = []
    for raw in entry['arms']:
        unknown = set(raw) - {'name', 'learn', 'auras', 'gain'}
        if unknown:
            raise ValueError(f'stat_gain arm fields {sorted(unknown)} are not known')
        arms.append(StatGainArm(raw['name'], tuple(raw.get('learn', ())),
                                tuple((int(spell), int(stacks)) for spell, stacks in raw.get('auras', ())),
                                raw.get('gain')))
    return StatGainSpec(entry['spell'], entry['name'], entry['quote'], entry['cast_spell'], entry['metric'],
                        tuple(arms), tuple(absorb_term(term) for term in entry.get('terms', ())),
                        entry.get('cast_target', CASTER), tuple(sorted(entry.get('fields', {}).items())),
                        tuple(entry.get('clear_auras', ())), entry.get('target_health_pct'),
                        entry.get('label_suffix', ''), entry.get('wait_ms', STAT_GAIN_WAIT_MS),
                        entry.get('attribute_stat', False))


FALL_DAMAGE_AURA_SETTLE_MS = 1500
FALL_DAMAGE_SETTLE_MS = 500
FALL_DAMAGE_ARMS = ('without', 'with')


@dataclass(frozen=True)
class FallDamageSpec:
    spell: int
    name: str
    quote: str
    cast_spell: int
    height: float
    receiver: str = ALLY
    label_suffix: str = ''


def fall_damage_label(spec: FallDamageSpec, arm: str, moment: str) -> str:
    suffix = f' {spec.label_suffix}' if spec.label_suffix else ''
    return f'{spec.spell} {BEHAVIOUR_FALL_DAMAGE}{suffix} {arm} {moment}'


def fall_damage_scenario(class_file: dict, spec: FallDamageSpec) -> tuple[dict, list[Expectation]]:
    if spec.receiver not in (CASTER, ALLY):
        raise ValueError(f'{spec.spell} fall_damage lands the caster or the ally, not {spec.receiver!r}')
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'fall_damage', spec.quote, spec.height)
    facts = facts_of(records, spec.cast_spell)

    def landing(arm: str) -> list[dict]:
        return [fixture_health_step(spec.receiver, 100),
                {'action': 'wait', 'ms': FALL_DAMAGE_SETTLE_MS},
                measurement(fall_damage_label(spec, arm, BEFORE), spec.receiver, 'health'),
                {'action': 'fall', 'label': f'{arm} landing', 'actor': spec.receiver, 'height': spec.height},
                measurement(fall_damage_label(spec, arm, AFTER), spec.receiver, 'health')]

    aura_label = fall_damage_label(spec, 'with', 'aura')
    group = [{'action': 'group', 'actor': CASTER, 'target': ALLY}] if spec.receiver == ALLY else []
    if facts.passive:
        steps = (base_steps(class_file) + group
                 + landing('without')
                 + [{'action': 'learn', 'actor': CASTER, 'spell': spec.cast_spell},
                    {'action': 'wait', 'ms': FALL_DAMAGE_AURA_SETTLE_MS},
                    measurement(aura_label, spec.receiver, 'aura', spell=spec.cast_spell)]
                 + landing('with'))
        delivery = f'learning passive {spec.cast_spell} puts its aura on it'
    else:
        steps = (base_steps(class_file) + group
                 + [{'action': 'learn', 'actor': CASTER, 'spell': spec.cast_spell}]
                 + landing('without')
                 + cast_gate_power_step(facts) + required_aura_steps(facts)
                 + [{'action': 'cast', 'actor': CASTER, 'spell': spec.cast_spell, 'target': CASTER},
                    {'action': 'wait', 'ms': FALL_DAMAGE_AURA_SETTLE_MS},
                    measurement(aura_label, spec.receiver, 'aura', spell=spec.cast_spell)]
                 + landing('with'))
        delivery = f'a real cast of {spec.cast_spell} puts its aura on it'
    players = [player_fixture(class_file)] + ([{**player_fixture(class_file), 'id': ALLY}]
                                              if spec.receiver == ALLY else [])
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour fall damage'
                + (f' {spec.label_suffix}' if spec.label_suffix else ''),
        'contract': f'The {spec.receiver} lands from {spec.height:g} yd at {FIXTURE_MAX_HEALTH} maximum health, '
                    f'once before and once after {delivery}. The landing '
                    f'is harness-simulated: the fall action feeds the server\'s own landing handler '
                    f'(Player::HandleFall) a MovementInfo, as a client MSG_MOVE_FALL_LAND would. The health lost with '
                    f'the aura must be below the health lost without it, proving the "{spec.quote}" clause.',
        'players': players,
        'creatures': [creature_fixture(class_file)],
        'steps': steps}
    model = {'kind': 'fall_damage', 'height': spec.height, 'quote': entry.quote,
             'arms': {arm: [fall_damage_label(spec, arm, BEFORE), fall_damage_label(spec, arm, AFTER)]
                      for arm in FALL_DAMAGE_ARMS}}
    rule = prose_rule(entry.quote, spec.spell)
    return scenario, [
        Expectation(fall_damage_label(spec, 'with', 'reduced'), BEHAVIOUR_FALL_DAMAGE, spec.spell, spec.cast_spell,
                    None, 'below the health lost without the aura', rule, model),
        Expectation(aura_label, BEHAVIOUR_CAST_CONDITION, spec.spell, spec.cast_spell, None, str(STATE_PRESENT),
                    rule, {'kind': 'fall_damage', 'reading': 'aura'})]


def fall_damage_spec(entry: dict) -> FallDamageSpec:
    return FallDamageSpec(entry['spell'], entry['name'], entry['quote'], int(entry['cast_spell']),
                          float(entry['height']), entry.get('receiver', ALLY), entry.get('label_suffix', ''))


def behaviour_scenario(class_file: dict, entry: dict) -> tuple[dict, list[Expectation]]:
    module = kind_module(entry['kind'])
    if module:
        return module.scenario(class_file, entry)
    if entry['kind'] == 'fall_damage':
        return fall_damage_scenario(class_file, fall_damage_spec(entry))
    if entry['kind'] == 'school_lockout':
        from expiry import school_lockout_scenario
        return school_lockout_scenario(class_file, entry)
    if entry['kind'] == 'count':
        return target_count_scenario(class_file, target_count_spec(entry))
    if entry['kind'] == 'fixed_count':
        return fixed_target_count_scenario(class_file, fixed_target_count_spec(entry))
    if entry['kind'] == 'party_stat_ratio':
        return party_stat_ratio_scenario(class_file, party_stat_ratio_spec(entry))
    if entry['kind'] == 'ally_heal_breadth':
        return ally_heal_breadth_scenario(class_file, ally_heal_breadth_spec(entry))
    if entry['kind'] == 'ratio':
        return healing_ratio_scenario(class_file, healing_ratio_spec(entry))
    if entry['kind'] == 'leech_ratio':
        return leech_ratio_scenario(class_file, leech_ratio_spec(entry))
    if entry['kind'] == 'cast_leech_ratio':
        return cast_leech_ratio_scenario(class_file, cast_leech_ratio_spec(entry))
    if entry['kind'] == 'stat_gain':
        return stat_gain_scenario(class_file, stat_gain_spec(entry))
    if entry['kind'] == 'cast_stat_ratio':
        return cast_stat_ratio_scenario(class_file, cast_stat_ratio_spec(entry))
    if entry['kind'] == 'spread':
        return aura_spread_scenario(class_file, aura_spread_spec(entry))
    if entry['kind'] == 'trigger':
        return shield_break_trigger_scenario(class_file, shield_break_trigger_spec(entry))
    if entry['kind'] == 'metric_delta':
        return metric_delta_scenario(class_file, metric_delta_spec(entry))
    if entry['kind'] == 'aura_metric_delta':
        return aura_metric_delta_scenario(class_file, aura_metric_delta_spec(entry))
    if entry['kind'] == 'cast_applies_aura':
        return cast_applies_aura_scenario(class_file, cast_applies_aura_spec(entry))
    if entry['kind'] == 'health_ratio':
        return health_threshold_ratio_scenario(class_file, health_ratio_spec(entry))
    if entry['kind'] == 'duration':
        return duration_scenario(class_file, duration_spec(entry))
    if entry['kind'] == 'duration_ratio':
        return mechanic_duration_scenario(class_file, mechanic_duration_spec(entry))
    if entry['kind'] == 'duration_refresh':
        return duration_refresh_scenario(class_file, duration_refresh_spec(entry))
    if entry['kind'] == 'amount_delta':
        return amount_delta_scenario(class_file, amount_delta_spec(entry))
    if entry['kind'] == 'crit_guarantee':
        return crit_guarantee_scenario(class_file, crit_guarantee_spec(entry))
    if entry['kind'] == 'aura_grant':
        return aura_grant_scenario(class_file, aura_grant_spec(entry))
    if entry['kind'] == 'oath_consumption':
        return oath_consumption_scenario(class_file, oath_consumption_spec(entry))
    if entry['kind'] == 'oath_consumption_removal':
        return oath_consumption_removal_scenario(class_file, oath_consumption_removal_spec(entry))
    if entry['kind'] == 'internal_cooldown_gate':
        return icd_gate_scenario(class_file, icd_gate_spec(entry))
    if entry['kind'] == 'exclusivity':
        return exclusivity_chain_scenario(class_file, exclusivity_chain_spec(entry))
    if entry['kind'] == 'group_stack_cap':
        return group_stack_cap_scenario(class_file, group_stack_cap_spec(entry))
    if entry['kind'] == 'single_target':
        return single_target_scenario(class_file, single_target_spec(entry))
    if entry['kind'] == 'crit_magnitude':
        return crit_magnitude_scenario(class_file, crit_magnitude_spec(entry))
    if entry['kind'] == 'charge_recharge':
        return charge_recharge_scenario(class_file, charge_recharge_spec(entry))
    if entry['kind'] == 'cast_gate':
        return cast_gate_scenario(class_file, cast_gate_spec(entry))
    if entry['kind'] == 'cast_condition':
        return cast_condition_scenario(class_file, cast_condition_spec(entry))
    if entry['kind'] == 'mount_grant':
        return mount_grant_scenario(class_file, mount_grant_spec(entry))
    if entry['kind'] == 'internal_cooldown':
        return internal_cooldown_scenario(class_file, internal_cooldown_spec(entry))
    if entry['kind'] == 'cast_combat':
        return cast_combat_scenario(class_file, cast_combat_spec(entry))
    if entry['kind'] == 'cast_state':
        return cast_state_scenario(class_file, cast_state_spec(entry))
    if entry['kind'] == 'mount_block':
        return mount_block_scenario(class_file, mount_block_spec(entry))
    if entry['kind'] == 'flee_block':
        return flee_block_scenario(class_file, flee_block_spec(entry))
    if entry['kind'] == 'immunity':
        return immunity_scenario(class_file, immunity_spec(entry))
    if entry['kind'] == 'threat_slope':
        return threat_slope_scenario(class_file, threat_slope_spec(entry))
    if entry['kind'] == 'event_delay':
        return event_delay_scenario(class_file, event_delay_spec(entry))
    if entry['kind'] == 'proc_reset':
        return proc_reset_scenario(class_file, proc_reset_spec(entry))
    if entry['kind'] == 'aggro_redirect':
        return aggro_redirect_scenario(class_file, aggro_redirect_spec(entry))
    if entry['kind'] == 'dispel_removal':
        return dispel_removal_scenario(class_file, dispel_removal_spec(entry))
    if entry['kind'] == 'amount_match':
        return amount_match_scenario(class_file, amount_match_spec(entry))
    if entry['kind'] == 'aura_presence':
        return aura_presence_scenario(class_file, aura_presence_spec(entry))
    if entry['kind'] == 'heal_block':
        return heal_block_scenario(class_file, heal_block_spec(entry))
    if entry['kind'] == 'threat_tick_ratio':
        return threat_tick_ratio_scenario(class_file, threat_tick_ratio_spec(entry))
    if entry['kind'] == 'group_target':
        return group_target_scenario(class_file, group_target_spec(entry))
    if entry['kind'] == 'cost_gate':
        return cost_gate_scenario(class_file, cost_gate_spec(entry))
    if entry['kind'] == 'site_purchase':
        return site_purchase_scenario(class_file, site_purchase_spec(entry))
    if entry['kind'] == 'periodic_dispel':
        if 'party_pulse' in entry:
            from periodic_dispel_party import party_pulse_scenario
            return party_pulse_scenario(class_file, entry)
        return periodic_dispel_scenario(class_file, periodic_dispel_spec(entry))
    if entry['kind'] == 'absorb_pierce_ratio':
        return absorb_pierce_ratio_scenario(class_file, absorb_pierce_ratio_spec(entry))
    if entry['kind'] == 'hit_ratio':
        if entry.get('streams', 1) != 1 or 'isolation' in entry:
            return hit_ratio_streamed(class_file, entry)
        return hit_ratio_scenario(class_file, hit_ratio_spec(entry))
    if entry['kind'] == 'crit_rate':
        common, arms = crit_rate_arm_overrides(entry)
        return crit_rate_scenario(class_file, hit_ratio_spec({'trials': CRIT_RATE_TRIALS, **common}), arms,
                                  common.get('treatment_share'))
    if entry['kind'] == 'taken_hit':
        return taken_hit_scenario(class_file, taken_hit_spec(entry))
    if entry['kind'] == 'threat_redirect':
        return threat_redirect_scenario(class_file, threat_redirect_spec(entry))
    if entry['kind'] == 'dispel_count':
        return dispel_count_scenario(class_file, dispel_count_spec(entry))
    if entry['kind'] == 'script_hit':
        return script_hit_scenario(class_file, script_hit_spec(entry))
    if entry['kind'] == 'taken_outcome':
        return taken_outcome_scenario(class_file, taken_outcome_spec(entry))
    if entry['kind'] == 'charm_immunity':
        return charm_immunity_scenario(class_file, charm_immunity_spec(entry))
    if entry['kind'] == 'detection':
        return detection_scenario(class_file, detection_spec(entry))
    if entry['kind'] == 'source_stack':
        return source_stack_scenario(class_file, source_stack_spec(entry))
    raise NotModelled(f'behaviour kind {entry["kind"]!r} has no scenario builder')


DISPEL_COUNT_TARGET = ALLY
DISPEL_COUNT_TARGETS = (ALLY, TARGET)
DISPEL_COUNT_TRIALS = 3
DISPEL_COUNT_WAIT_MS = 800
SPELL_EFFECT_DISPEL = 38
PARTY_OR_RAID_TARGETS = frozenset({4, 20, 33, 34, 35, 37, 56, 57, 58, 61})


@dataclass(frozen=True)
class DispelCountArm:
    name: str
    auras: tuple[tuple[int, int], ...]
    expected: tuple[tuple[int, int], ...]
    learns: tuple[int, ...] = ()
    cast: bool = True


@dataclass(frozen=True)
class DispelCountSpec:
    spell: int
    name: str
    quote: str
    cast_spell: int
    debuffs: tuple[tuple[int, tuple[int, ...]], ...]
    arms: tuple[DispelCountArm, ...]
    trials: int = DISPEL_COUNT_TRIALS
    wait_ms: int = DISPEL_COUNT_WAIT_MS
    label_suffix: str = ''
    group: bool | None = None
    matched_wait: bool = False
    target: str = DISPEL_COUNT_TARGET
    location: dict | None = None


def dispel_count_check(spec: DispelCountSpec) -> str:
    return f'{spec.spell} {BEHAVIOUR_DISPEL_COUNT}' + (f' {spec.label_suffix}' if spec.label_suffix else '')


def dispel_count_read_label(spec: DispelCountSpec, arm: str, trial: int, debuff: int, moment: str) -> str:
    return f'{dispel_count_check(spec)} {arm} {trial} {debuff} {moment}'


def dispel_count_label(spec: DispelCountSpec, arm: str, dispel_type: int) -> str:
    return f'{dispel_count_check(spec)} {arm} {DISPEL_TYPE_NAMES[dispel_type]}'


def dispel_reaches_group_only(records: Records, spell: int) -> bool:
    return any(records.field('Spell', spell, f'Effect[{effect}]') == SPELL_EFFECT_DISPEL
               and {records.field('Spell', spell, f'EffectImplicitTarget{side}[{effect}]') for side in 'AB'}
               & PARTY_OR_RAID_TARGETS for effect in range(3))


def dispel_count_grouped(records: Records, spec: DispelCountSpec) -> bool:
    if spec.target != DISPEL_COUNT_TARGET:
        if spec.group:
            raise ValueError(f'{spec.spell} dispel_count group needs the ally as the target, not {spec.target!r}')
        return False
    if spec.group is False and dispel_reaches_group_only(records, spec.cast_spell):
        raise ValueError(f'{spec.spell} dispel_count group is false, but {spec.cast_spell} dispels party or raid '
                         f'members only')
    return bool(spec.group) or dispel_reaches_group_only(records, spec.cast_spell)


def dispel_count_cast_steps(records: Records, spec: DispelCountSpec) -> list[dict]:
    return hit_ratio_cast(records, spec.cast_spell, CASTER, spec.target)


def dispel_count_wait_ms(records: Records, spec: DispelCountSpec, arm: DispelCountArm) -> int:
    if arm.cast or not spec.matched_wait:
        return spec.wait_ms
    return waited_ms(dispel_count_cast_steps(records, spec)) + spec.wait_ms


def dispel_count_window_ms(records: Records, spec: DispelCountSpec, arm: DispelCountArm) -> int:
    cast_ms = waited_ms(dispel_count_cast_steps(records, spec)) if arm.cast else 0
    return cast_ms + dispel_count_wait_ms(records, spec, arm)


def debuff_duration_ms(records: Records, debuff: int) -> float | None:
    try:
        return records.duration_ms(debuff)
    except Unreadable:
        index = records.field('Spell', debuff, 'DurationIndex')
        if index == 0 or records.field('SpellDuration', index, 'Duration') < 0:
            return None
        raise ValueError(f'dispel_count debuff {debuff} has a duration the tool cannot read')


def dispel_count_validate(records: Records, spec: DispelCountSpec):
    names = [arm.name for arm in spec.arms]
    if len(set(names)) != len(names) or len(names) < 2:
        raise ValueError(f'{spec.spell} dispel_count needs at least two distinct arms, here {names}')
    if not any(not arm.auras and not arm.learns or not arm.cast for arm in spec.arms):
        raise ValueError(f'{spec.spell} dispel_count needs a control arm without auras or learns, or without the '
                         f'cast')
    for arm in spec.arms:
        if not arm.cast and any(count for _, count in arm.expected):
            raise ValueError(f'{spec.spell} dispel_count arm {arm.name} does not cast, so it expects no removal')
    types = [dispel_type for dispel_type, _ in spec.debuffs]
    for dispel_type, debuffs in spec.debuffs:
        if dispel_type not in DISPEL_TYPE_NAMES or not debuffs:
            raise ValueError(f'{spec.spell} dispel_count type {dispel_type} needs a known dispel type and debuffs')
        for debuff in debuffs:
            if records.field('Spell', debuff, 'Dispel') != dispel_type:
                raise ValueError(f'{spec.spell} dispel_count debuff {debuff} is not of dispel type {dispel_type}')
    for arm in spec.arms:
        if sorted(dispel_type for dispel_type, _ in arm.expected) != sorted(types):
            raise ValueError(f'{spec.spell} dispel_count arm {arm.name} must state a count for every dispel type')
        for dispel_type, count in arm.expected:
            if not 0 <= count <= len(dict(spec.debuffs)[dispel_type]):
                raise ValueError(f'{spec.spell} dispel_count arm {arm.name} expects {count} of type {dispel_type}, '
                                 f'more than the {len(dict(spec.debuffs)[dispel_type])} debuffs it carries')
    window = max(dispel_count_window_ms(records, spec, arm) for arm in spec.arms) + CAST_MARGIN_MS
    for _, debuffs in spec.debuffs:
        for debuff in debuffs:
            duration = debuff_duration_ms(records, debuff)
            if duration is not None and duration <= window:
                raise ValueError(f'{spec.spell} dispel_count debuff {debuff} lasts {duration:g} ms, not longer than '
                                 f'the {window} ms read window, so it would expire without a dispel')


def dispel_count_scenario(class_file: dict, spec: DispelCountSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    dispel_count_validate(records, spec)
    grouped = dispel_count_grouped(records, spec)
    entry = behaviour_entry(records, spec.spell, spec.name, 'dispel_count', spec.quote, 0.0)
    debuffs = [debuff for _, group in spec.debuffs for debuff in group]
    holder = spec.target
    on_ally = holder == DISPEL_COUNT_TARGET

    def held_aura(debuff: int, stacks: int) -> dict:
        if on_ally:
            return {'action': 'set_aura', 'actor': DISPEL_COUNT_TARGET, 'spell': debuff, 'stacks': stacks}
        return {'action': 'set_aura', 'actor': CASTER, 'target': holder, 'spell': debuff, 'stacks': stacks}

    steps = [{'action': 'learn', 'actor': CASTER, 'spell': spec.cast_spell}]
    if grouped:
        steps.append({'action': 'group', 'actor': CASTER, 'target': DISPEL_COUNT_TARGET})
    for arm in spec.arms:
        steps += [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in arm.learns]
        steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks}
                  for spell, stacks in arm.auras]
        for trial in range(1, spec.trials + 1):
            steps += [held_aura(debuff, 1) for debuff in debuffs]
            steps += [measurement(dispel_count_read_label(spec, arm.name, trial, debuff, BEFORE), holder,
                                  'aura', spell=debuff) for debuff in debuffs]
            if arm.cast:
                steps += dispel_count_cast_steps(records, spec)
            steps.append({'action': 'wait', 'ms': dispel_count_wait_ms(records, spec, arm)})
            steps += [measurement(dispel_count_read_label(spec, arm.name, trial, debuff, AFTER), holder,
                                  'aura', spell=debuff) for debuff in debuffs]
            steps += [held_aura(debuff, 0) for debuff in debuffs]
        steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': 0} for spell, _ in arm.auras]
        steps += [{'action': 'unlearn', 'actor': CASTER, 'spell': spell} for spell in arm.learns]
    waited = waited_ms(steps)
    arm_notes = ''.join(
        (f' Arm {arm.name} learns {list(arm.learns)} first and unlearns them after.' if arm.learns else '')
        + (f' Arm {arm.name} does not cast: it waits and reads the same way, so it expects no removal.'
           if not arm.cast else '') for arm in spec.arms)
    if grouped:
        arm_notes += (f' The ally is grouped with the caster first: {spec.cast_spell} dispels party or raid members '
                      f'only.')
    if spec.matched_wait:
        arm_notes += ' A no-cast arm waits as long as a cast arm, the cast\'s own waits included.'
    contract = (f'The ally carries {[list(group) for _, group in spec.debuffs]} (dispel types '
                f'{[dispel_type for dispel_type, _ in spec.debuffs]}); the caster casts {spec.cast_spell} on it '
                f'{spec.trials} times per arm {[arm.name for arm in spec.arms]}, each arm setting its auras first; '
                f'each debuff is read before and {spec.wait_ms} ms after every cast, and the removals are counted '
                f'per dispel type.')
    if not on_ally:
        contract = (f'The {holder} carries its own beneficial auras {[list(group) for _, group in spec.debuffs]} '
                    f'(dispel types {[dispel_type for dispel_type, _ in spec.debuffs]}); the caster casts '
                    f'{spec.cast_spell} at it {spec.trials} times per arm {[arm.name for arm in spec.arms]}, each arm '
                    f'setting its auras first; each aura is read on the {holder} before and {spec.wait_ms} ms after '
                    f'every cast, and the auras it lost are counted per dispel type.')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour dispel count'
                + (f' {spec.label_suffix}' if spec.label_suffix else ''),
        'contract': contract + arm_notes,
        'players': [player_fixture(class_file), {**player_fixture(class_file), 'id': DISPEL_COUNT_TARGET}],
        'steps': base_steps(class_file) + steps,
        'timeout_ms': waited + TIMEOUT_MARGIN_MS}
    if not on_ally:
        scenario['players'] = [player_fixture(class_file)]
        scenario['creatures'] = [creature_fixture(class_file)]
    located(scenario, spec.location)
    expectations = []
    for arm in spec.arms:
        for dispel_type, count in arm.expected:
            group = dict(spec.debuffs)[dispel_type]
            reads = [[[dispel_count_read_label(spec, arm.name, trial, debuff, BEFORE),
                       dispel_count_read_label(spec, arm.name, trial, debuff, AFTER)] for debuff in group]
                     for trial in range(1, spec.trials + 1)]
            model = {'kind': 'dispel_count', 'arm': arm.name, 'dispel_type': dispel_type, 'reads': reads,
                     'expected': count, 'quote': entry.quote, **({} if arm.cast else {'cast': False}),
                     **({} if on_ally else {'holder': holder})}
            expectations.append(Expectation(dispel_count_label(spec, arm.name, dispel_type), BEHAVIOUR_DISPEL_COUNT,
                                            spec.spell, spec.cast_spell, None, str(count),
                                            prose_rule(entry.quote, spec.spell), model))
    return scenario, expectations


def dispel_count_spec(entry: dict) -> DispelCountSpec:
    arms = tuple(DispelCountArm(arm['name'], tuple((int(spell), int(stacks)) for spell, stacks in arm.get('auras', ())),
                                tuple((int(kind), int(count)) for kind, count in arm['expected']),
                                tuple(int(spell) for spell in arm.get('learns', ())), arm.get('cast', True))
                 for arm in entry['arms'])
    if any(type(arm.cast) is not bool for arm in arms):
        raise ValueError(f'{entry["spell"]} dispel_count arm cast is true or false')
    for key in ('group', 'matched_wait'):
        if key in entry and type(entry[key]) is not bool:
            raise ValueError(f'{entry["spell"]} dispel_count {key} is true or false')
    debuffs = tuple((int(kind), tuple(int(debuff) for debuff in group)) for kind, group in entry['debuffs'])
    target = entry.get('target', DISPEL_COUNT_TARGET)
    if target not in DISPEL_COUNT_TARGETS:
        raise ValueError(f'{entry["spell"]} dispel_count target is one of {list(DISPEL_COUNT_TARGETS)}, not {target!r}')
    return DispelCountSpec(entry['spell'], entry['name'], entry['quote'], entry['cast_spell'], debuffs, arms,
                           entry.get('trials', DISPEL_COUNT_TRIALS), entry.get('wait_ms', DISPEL_COUNT_WAIT_MS),
                           entry.get('label_suffix', ''), entry.get('group'), entry.get('matched_wait', False),
                           target, kind_location(entry))


def behaviour_entries(class_file: dict, spell_ids: list[int] | None) -> list[dict]:
    entries = class_file.get('behaviours', [])
    if spell_ids is None:
        return entries
    chosen = [entry for entry in entries if entry['spell'] in spell_ids]
    unknown = set(spell_ids) - {entry['spell'] for entry in chosen}
    if unknown:
        raise ValueError(f'Spells {sorted(unknown)} are not {class_file["name"]} behaviour entries')
    return chosen
