from dataclasses import dataclass, replace
import math
from pathlib import Path
import struct

from behaviours import BEHAVIOUR_METRIC_DELTA, CONDITION_CONTRAST, LEARNED_CONTRAST, METRIC_DELTA_MAX_DUMMY_DISTANCE, \
    behaviour_entry, prose_rule, waited_ms
from compare import (CONTRAST, FLOAT_EPSILON, Verdict, Run, describe_failures, failure_reasons, missing_measurement,
                     rate_judgement)
from hits import MAX_ACCELERATED_SCENARIO_MS, creature_fixture, timed
from kinds.stack_chance_rate import (CONTROL_MINIMUM_TRIALS, DUMMY_DISTANCE, PILOT_TRIALS, SCHEMA_ONE_PLAYERS,
                                     STATUS_ORDER, STREAM_COPIED_ACTIONS, STREAM_TOLERANCE_YD, STREAM_UNIT_REACH_YD,
                                     Isolation, Stream, arm_trials_needed, bounded, control_reading, crossing_steps,
                                     each_stream, interval_name, isolation_bounds, isolation_of, isolation_reading,
                                     minimum_wait_ms, on_stream, placement_steps, relocation, stream_base_steps,
                                     stream_scenario, stream_spacing, streams_of, treatment_reading, triggered_spells,
                                     ward_hit_steps, ward_placement_steps)
from procs import Z_99, rate_band
from profile import CASTER, DBC_DIR, base_steps, measurement, player_fixture
from tooltip import Records
from values import ALLY, MAX_SCENARIO_STEPS, TARGET, Expectation, armed_for, dataset, facts_of, fixture_health_step

KIND = 'flat_chance_rate'
ORDER = 46
METRIC = 'flat_chance_rate'
UNLEARNED = 'unlearned'
TREATMENT = 'treatment'
TRIGGER, SETUP, START, END, WAIT, CHARGES = 'trigger', 'setup', 'start', 'end', 'wait', 'charges'
ALLY_ATTACK = 'ally_attack'
TOKENS = (TRIGGER, SETUP, START, END, WAIT, CHARGES, ALLY_ATTACK)
CREATURE_MELEE_METRICS = ('pet_melee_hits', 'pet_melee_swings')
TRIAL_METRICS = ('spell_damage_count', 'spell_heal_count', 'spell_cast_count', 'owned_creature_spell_cast_count',
                 *CREATURE_MELEE_METRICS)
CHARGE_METRIC = 'spell_charges'
CRITICAL_TRIAL_METRICS = ('spell_damage_count', 'spell_heal_count')
CERTAIN = 1.0
AURA_STACKS = 'aura_stacks'
AURA_EVENTS = ('aura', AURA_STACKS)
EVENT_METRICS = ('spell_cast_count', 'owned_creature_summon_count', 'owned_creature_spell_cast_count',
                 'spell_cooldown_modify_count', 'spell_energize_count', CHARGE_METRIC, *AURA_EVENTS)
MISS_PROBABILITY = 0.001
CHARGE_LINK = ('SpellCharges', (2, 8), struct.Struct('<2I'))
CHARGE_CATEGORY = ('SpellChargesCategory', (3, 12), struct.Struct('<3I'))
OWNED_METRICS = ('owned_creature_spell_cast_count', *CREATURE_MELEE_METRICS)
ENTRY_ONLY_METRICS = ('owned_creature_summon_count', *CREATURE_MELEE_METRICS)
SUMMED_TRIAL_METRIC = 'spell_damage_count'
READ_KEYS = frozenset({'metric', 'spell', 'entry', 'target', 'periodic', 'critical', 'also_spells', 'actor', 'reset'})
READ_ACTORS = (CASTER, ALLY)
ALLY_TRIAL_METRICS = ('melee_damage_count',)
UNGROUPED = 'ungrouped'
SETUP_KEYS = frozenset({'spell', 'target', 'power', 'every', 'auras', 'stop_aura', 'restore_charges', 'verify_aura'})
TARGETS = (TARGET, CASTER)
SPARE = 'spare'
SPARE_KEYS = frozenset({'gap_yd', 'radius_yd', 'source'})
MAX_CREATURES = 16
EDGES = ('start trials', 'start events', 'end trials', 'end events')
RATING_FIXTURES = ('spell_hit_rating', 'spell_crit_rating', 'melee_crit_rating', 'ranged_crit_rating',
                   'ranged_hit_rating', 'melee_hit_rating', 'expertise_rating')
MAX_COMBAT_RATING = 24
ATTEMPT_AURA_KEYS = {'spell', 'stacks', 'source', 'effect', 'amount'}
ATTACK_HANDS = (0, 1, 2)
OUT_OF_COMBAT = 'out_of_combat'
LEAVE_COMBAT_COMMAND = '.combatstop'
COMMAND_SECURITY = 2


@dataclass(frozen=True)
class Read:
    metric: str
    spell: int | None
    entry: int | None
    target: str | None
    periodic: bool | None
    also_spells: tuple[int, ...] = ()
    critical: bool | None = None
    actor: str = CASTER
    reset: int | None = None


@dataclass(frozen=True)
class Setup:
    spell: int
    target: str
    power: int | None
    every: int
    auras: tuple['AttemptAura', ...] = ()
    stop_aura: bool = False
    restore_charges: bool = False
    verify_aura: bool = False


@dataclass(frozen=True)
class Step:
    token: str
    wait_ms: int


@dataclass(frozen=True)
class ChargeSlots:
    spell: int
    spend: int
    power: int | None
    target_auras: tuple[tuple[int, int], ...] = ()
    own_trials: bool = False


@dataclass(frozen=True)
class RatingBonus:
    rating: int
    expected_pct: float
    tolerance: float


@dataclass(frozen=True)
class AttemptAura:
    spell: int
    stacks: int
    source: str
    effect: int | None = None
    amount: int | None = None


@dataclass(frozen=True)
class AttackTime:
    hand: int
    expected_ms: float
    tolerance_ms: float


@dataclass(frozen=True)
class Ally:
    source: str


@dataclass(frozen=True)
class Spare:
    gap_yd: float
    radius_yd: float
    source: str


@dataclass(frozen=True)
class FlatChanceSpec:
    spell: int
    name: str
    quote: str
    chance_pct: float
    talents: tuple[int, ...]
    learn: tuple[int, ...]
    trigger_spell: int
    trigger_target: str
    cast_power: int | None
    caster_health_pct: int | None
    attempt_auras: tuple[AttemptAura, ...]
    stop_trigger_aura: bool
    setup: Setup | None
    unlearned_setup: Setup | None
    unlearned_entry: int | None
    layout: tuple[Step, ...]
    trial: Read
    event: Read
    events_per_proc: int
    cycles: int
    unlearned_cycles: int
    trials_per_cycle: float
    parts: int
    pilot: bool
    label_suffix: str
    dummy_distance: float | None
    isolation: Isolation = Isolation(1, DUMMY_DISTANCE, 0.0, '', ())
    player_ratings: tuple[tuple[str, int], ...] = ()
    rating_bonus: RatingBonus | None = None
    attack_time: AttackTime | None = None
    out_of_combat_control: bool = False
    charge_slots: ChargeSlots | None = None
    bonus_pct: float | None = None
    ally: Ally | None = None
    amount_only: bool = False
    spare: Spare | None = None


def attempt_auras_of(entry: dict) -> tuple[AttemptAura, ...]:
    auras = []
    for raw in entry.get('attempt_auras', ()):
        if not isinstance(raw, dict) or set(raw) - ATTEMPT_AURA_KEYS or ('effect' in raw) != ('amount' in raw) or (
                'effect' in raw and (raw['effect'] not in (0, 1, 2) or type(raw['amount']) is not int)):
            raise ValueError(f'{entry["spell"]} {KIND} attempt_auras item {{spell, stacks, source}} takes an effect '
                             f'0..2 and a whole amount together or neither, not {raw!r}')
        auras.append(AttemptAura(int(raw['spell']), int(raw['stacks']), raw['source'], raw.get('effect'),
                                 raw.get('amount')))
    return tuple(auras)


def attack_time_of(entry: dict) -> AttackTime | None:
    raw = entry.get('attack_time')
    if raw is None:
        return None
    if not isinstance(raw, dict) or set(raw) != {'hand', 'expected_ms', 'tolerance_ms'} or \
            raw['hand'] not in ATTACK_HANDS or float(raw['expected_ms']) <= 0 or float(raw['tolerance_ms']) <= 0:
        raise ValueError(f'{entry["spell"]} {KIND} attack_time is {{"hand": {ATTACK_HANDS}, "expected_ms": n > 0, '
                         f'"tolerance_ms": n > 0}}, not {raw!r}')
    return AttackTime(raw['hand'], float(raw['expected_ms']), float(raw['tolerance_ms']))


def attempt_aura_step(aura: AttemptAura) -> dict:
    step = {'action': 'set_aura', 'actor': CASTER, 'spell': aura.spell, 'stacks': aura.stacks}
    if aura.effect is not None:
        step.update(effect=aura.effect, amount=aura.amount)
    return step


def attempt_aura_text(aura: AttemptAura, role: str = 'trigger cast') -> str:
    amount = f' with effect {aura.effect} amount {aura.amount}' if aura.effect is not None else ''
    return (f'{aura.spell} ({aura.stacks} stack){amount} set by harness set_aura before every {role}: '
            f'{aura.source}')


def attack_time_mark(spec: 'FlatChanceSpec', stream: Stream) -> str:
    return chance_mark(spec, f'attack time{stream.suffix}')


def charge_pool_mark(spec: 'FlatChanceSpec', stream: Stream) -> str:
    return chance_mark(spec, f'charge pool{stream.suffix}')


def setup_aura_mark(spec: 'FlatChanceSpec', role: str, index: int, stream: Stream) -> str:
    return chance_mark(spec, f'{role} c{index}{stream.suffix} setup aura')


def player_ratings_of(entry: dict) -> tuple[tuple[str, int], ...]:
    raw = entry.get('player_ratings', {})
    if not isinstance(raw, dict) or set(raw) - set(RATING_FIXTURES) or any(
            type(value) is not int or value < 0 for value in raw.values()):
        raise ValueError(f'{entry["spell"]} {KIND} player_ratings maps {RATING_FIXTURES} to non-negative integers, '
                         f'not {raw!r}')
    return tuple(sorted(raw.items()))


def rating_bonus_of(entry: dict) -> RatingBonus | None:
    raw = entry.get('rating_bonus')
    if raw is None:
        return None
    if not isinstance(raw, dict) or set(raw) != {'rating', 'expected_pct', 'tolerance'} or \
            type(raw['rating']) is not int or not 0 <= raw['rating'] <= MAX_COMBAT_RATING or \
            float(raw['tolerance']) <= 0:
        raise ValueError(f'{entry["spell"]} {KIND} rating_bonus is {{"rating": 0..{MAX_COMBAT_RATING}, '
                         f'"expected_pct": n, "tolerance": n > 0}}, not {raw!r}')
    return RatingBonus(raw['rating'], float(raw['expected_pct']), float(raw['tolerance']))


def read_of(entry: dict, allowed: tuple[str, ...], role: str, spell: int) -> Read:
    if not isinstance(entry, dict) or set(entry) - READ_KEYS or 'metric' not in entry:
        raise ValueError(f'{spell} {KIND} {role} keys must lie in {sorted(READ_KEYS)}, not {entry!r}')
    metric = entry['metric']
    actor = entry.get('actor', CASTER)
    if actor not in READ_ACTORS:
        raise ValueError(f'{spell} {KIND} {role} actor {actor!r} is not one of {READ_ACTORS}')
    if actor == ALLY and role == 'trial':
        allowed = allowed + ALLY_TRIAL_METRICS
    if metric not in allowed:
        raise ValueError(f'{spell} {KIND} {role} metric {metric!r} is not one of {allowed}')
    if actor == ALLY and metric in ('aura', CHARGE_METRIC):
        raise ValueError(f'{spell} {KIND} {role} metric {metric} is read on the caster or the dummy, not the ally')
    if metric in ALLY_TRIAL_METRICS:
        if set(entry) - {'metric', 'actor'}:
            raise ValueError(f'{spell} {KIND} {role} metric {metric} counts every damaging melee swing of the ally '
                             f'and takes no other key, not {entry!r}')
        return Read(metric, None, None, None, None, actor=actor)
    target = entry.get('target')
    if target is not None and target not in TARGETS and not (target == SPARE and role == 'event' and metric == 'aura'):
        raise ValueError(f'{spell} {KIND} {role} target {target!r} is not one of {TARGETS} (an aura event may read '
                         f'the {SPARE})')
    read = Read(metric, int(entry['spell']) if entry.get('spell') is not None else None,
                int(entry['entry']) if entry.get('entry') is not None else None, target,
                bool(entry['periodic']) if entry.get('periodic') is not None else None)
    if metric in ENTRY_ONLY_METRICS and (read.entry is None or read.spell is not None):
        raise ValueError(f'{spell} {KIND} {role} metric {metric} counts the events of one creature entry and names no '
                         f'spell')
    if metric not in ENTRY_ONLY_METRICS and read.spell is None:
        raise ValueError(f'{spell} {KIND} {role} metric {metric} needs its spell')
    if metric in OWNED_METRICS and read.entry is None:
        raise ValueError(f'{spell} {KIND} {role} metric {metric} needs the owned creature entry')
    if read.entry is not None and metric not in OWNED_METRICS and metric not in ENTRY_ONLY_METRICS:
        raise ValueError(f'{spell} {KIND} {role} metric {metric} does not take a creature entry')
    if metric == CHARGE_METRIC and read.target is not None:
        raise ValueError(f'{spell} {KIND} {role} metric {metric} reads caster charges and takes no target')
    if read.periodic is not None and metric != 'spell_damage_count':
        raise ValueError(f'{spell} {KIND} {role} filters periodic events of spell_damage_count only')
    if 'critical' in entry:
        if role != 'trial' or metric not in CRITICAL_TRIAL_METRICS or type(entry['critical']) is not bool:
            raise ValueError(f'{spell} {KIND} {role} critical is a boolean filter of a {CRITICAL_TRIAL_METRICS} '
                             f'trial read, not {entry["critical"]!r}')
        read = replace(read, critical=entry['critical'])
    if 'reset' in entry:
        reset = entry['reset']
        if role != 'event' or metric != AURA_STACKS or type(reset) is not int or reset < 0:
            raise ValueError(f'{spell} {KIND} {role} reset is the whole stack count an {AURA_STACKS} event aura is '
                             f'set to before each start read, not {reset!r}')
        read = replace(read, reset=reset)
    if actor != CASTER:
        read = replace(read, actor=actor)
    if 'also_spells' in entry:
        return replace(read, also_spells=also_spells_of(entry['also_spells'], read, role, spell))
    return read


def ally_of(entry: dict) -> Ally | None:
    raw = entry.get('ally')
    if raw is None:
        return None
    if not isinstance(raw, dict) or set(raw) != {'source'} or not str(raw['source']).strip():
        raise ValueError(f'{entry["spell"]} {KIND} ally is {{"source": text}}, why the trials are an ally\'s, '
                         f'not {raw!r}')
    return Ally(str(raw['source']))


def spare_of(entry: dict) -> Spare | None:
    raw = entry.get('spare')
    if raw is None:
        return None
    if not isinstance(raw, dict) or set(raw) != SPARE_KEYS or not str(raw['source']).strip() or not all(
            type(raw[key]) in (int, float) for key in ('gap_yd', 'radius_yd')) or not 0 < raw['gap_yd'] < raw[
            'radius_yd']:
        raise ValueError(f'{entry["spell"]} {KIND} spare is {{"gap_yd": g, "radius_yd": r, "source": text}} with '
                         f'0 < g < r, the spare creature\'s distance from its dummy inside the cited radius, not '
                         f'{raw!r}')
    return Spare(float(raw['gap_yd']), float(raw['radius_yd']), str(raw['source']))


def spare_id(stream: Stream) -> str:
    return SPARE if stream.index == 0 else f'{SPARE}{stream.index}'


def check_spare(spec: 'FlatChanceSpec'):
    spell, reads_spare = spec.spell, spec.event.target == SPARE
    if spec.spare is None:
        if reads_spare:
            raise ValueError(f'{spell} {KIND} reads its event on the {SPARE} without the spare option')
        return
    if not reads_spare or spec.event.metric != 'aura':
        raise ValueError(f'{spell} {KIND} spare is read by an aura event with target {SPARE!r}')
    if spec.ally is not None:
        raise ValueError(f'{spell} {KIND} spare takes no ally')
    streams = spec.isolation.streams
    if 2 * streams > MAX_CREATURES:
        raise ValueError(f'{spell} {KIND} spare doubles the {streams} dummies past {MAX_CREATURES} creatures')
    if streams > 1 and stream_spacing(streams) - spec.spare.gap_yd <= (spec.isolation.reach_yd
                                                                       + 2 * STREAM_UNIT_REACH_YD):
        raise ValueError(f'{spell} {KIND} spare stands {stream_spacing(streams) - spec.spare.gap_yd:.2f} yd from the '
                         f'next dummy, not beyond the {spec.isolation.reach_yd:g} yd reach plus two '
                         f'{STREAM_UNIT_REACH_YD:g} yd combat reaches')


def spare_distance(spec: 'FlatChanceSpec', dummy_distance: float) -> float:
    if spec.isolation.streams == 1:
        return abs(dummy_distance - spec.spare.gap_yd)
    return math.hypot(spec.spare.gap_yd, spec.isolation.offset_yd)


def spare_steps(spec: 'FlatChanceSpec', streams: list[Stream], dummy_distance: float) -> list[dict]:
    distance = spare_distance(spec, dummy_distance)
    return [bounded(chance_mark(spec, f'isolation s{stream.index} caster to spare distance'), stream.caster,
                    'distance', round(distance - STREAM_TOLERANCE_YD, 3), round(distance + STREAM_TOLERANCE_YD, 3),
                    target=spare_id(stream)) for stream in streams]


def spare_clear_steps(spec: 'FlatChanceSpec', streams: list[Stream]) -> list[dict]:
    return [{'action': 'set_aura', 'actor': stream.caster, 'spell': spec.event.spell, 'stacks': 0,
             'target': spare_id(stream)} for stream in streams]


def spare_crossing_steps(spec: 'FlatChanceSpec', streams: list[Stream], damage: tuple[int, ...]) -> list[dict]:
    return [bounded(chance_mark(spec, f'isolation s{owner.index} spare {spell} from s{other.index}'), owner.caster,
                    'spell_damage_count', 0, 0, spell=spell, caster=other.caster, target=spare_id(owner))
            for owner in streams for other in streams if other is not owner for spell in damage]


def ally_id(stream: Stream) -> str:
    return ALLY if stream.index == 0 else f'{ALLY}{stream.index}'


def on_ally_stream(step: dict, stream: Stream) -> dict:
    moved = on_stream(step, stream)
    for key in ('actor', 'target', 'caster'):
        if step.get(key) == ALLY:
            moved[key] = ally_id(stream)
    return moved


def check_ally(spec: 'FlatChanceSpec'):
    spell, tokens = spec.spell, [step.token for step in spec.layout]
    allied = (spec.trial.actor == ALLY, ALLY_ATTACK in tokens)
    if spec.ally is None:
        if any(allied) or spec.event.actor == ALLY:
            raise ValueError(f'{spell} {KIND} reads or swings an ally without the ally option')
        return
    if not all(allied):
        raise ValueError(f'{spell} {KIND} ally needs the ally\'s trial read and an {ALLY_ATTACK} layout step')
    if spec.talents or spec.out_of_combat_control:
        raise ValueError(f'{spell} {KIND} ally contrasts the ally outside and inside the caster\'s group, so it '
                         f'learns no talents between the arms and takes no out_of_combat_control')
    if spec.charge_slots is not None or spec.rating_bonus is not None or spec.trial.also_spells:
        raise ValueError(f'{spell} {KIND} ally takes no charge_slots, rating_bonus or also_spells')
    if spec.isolation.streams == 1:
        raise ValueError(f'{spell} {KIND} ally stands at its caster\'s stream placement, so it runs streams')


def also_spells_of(raw, read: Read, role: str, spell: int) -> tuple[int, ...]:
    if (role != 'trial' or read.metric != SUMMED_TRIAL_METRIC or not isinstance(raw, list) or not raw
            or any(type(item) is not int or item < 1 for item in raw) or len(set(raw)) != len(raw)
            or read.spell in raw):
        raise ValueError(f'{spell} {KIND} {role} also_spells is a list of other distinct spell ids summed into a '
                         f'{SUMMED_TRIAL_METRIC} trial read, not {raw!r}')
    return tuple(raw)


def also_label(label: str, spell: int) -> str:
    return f'{label} {spell}'


def also_key(edge: str) -> str:
    return f'{edge} also trials'


def charge_slots_of(entry: dict) -> ChargeSlots | None:
    raw = entry.get('charge_slots')
    if raw is None:
        return None
    auras = raw.get('target_auras', [])
    if set(raw) - {'spell', 'spend', 'power', 'target_auras', 'own_trials'} or type(raw.get('own_trials', False)) \
            is not bool or any(
            type(raw.get(key)) is not int or raw[key] < 1 for key in ('spell', 'spend')) or (
            raw.get('power') is not None and (type(raw['power']) is not int or raw['power'] < 0)) or (
            not isinstance(auras, list) or any(not isinstance(item, list) or len(item) != 2
                                               or any(type(value) is not int or value < 1 for value in item)
                                               for item in auras)):
        raise ValueError(f'{entry["spell"]} {KIND} charge_slots is {{"spell", "spend" (positive), "power" (optional), '
                         f'"target_auras" (optional [[aura, stacks], ...]), "own_trials" (optional boolean)}}, not '
                         f'{raw!r}')
    return ChargeSlots(raw['spell'], raw['spend'], raw.get('power'), tuple((aura, stacks) for aura, stacks in auras),
                       raw.get('own_trials', False))


def own_trials(spec) -> bool:
    return spec.charge_slots is not None and spec.charge_slots.own_trials


def pool_charges(spec) -> bool:
    return spec.charge_slots is None and spec.event.metric == CHARGE_METRIC


def charge_record(records: Records, spell: int) -> tuple[int, int]:
    category = next((link[1] for link in records.raw_records(*CHARGE_LINK) if link[0] == spell), None)
    row = next((row for row in records.raw_records(*CHARGE_CATEGORY) if row[0] == category), None)
    if row is None:
        raise ValueError(f'{spell} has no SpellCharges row: charge_slots needs a spell with native charges')
    return row[1], row[2]


def setup_of(entry: dict | None) -> Setup | None:
    if entry is None:
        return None
    if not isinstance(entry, dict) or set(entry) - SETUP_KEYS or 'spell' not in entry:
        raise ValueError(f'setup keys must lie in {sorted(SETUP_KEYS)} with spell, not {entry!r}')
    auras = attempt_auras_of({'spell': entry['spell'], 'attempt_auras': entry.get('auras', ())})
    stop_aura = entry.get('stop_aura', False)
    restore_charges = entry.get('restore_charges', False)
    verify_aura = entry.get('verify_aura', False)
    if type(stop_aura) is not bool or type(restore_charges) is not bool or type(verify_aura) is not bool:
        raise ValueError(f'setup {entry!r} stop_aura, restore_charges and verify_aura must be booleans')
    setup = Setup(int(entry['spell']), entry.get('target', CASTER),
                  int(entry['power']) if entry.get('power') is not None else None, int(entry.get('every', 1)),
                  auras, stop_aura, restore_charges, verify_aura)
    if setup.target not in TARGETS or setup.every < 1:
        raise ValueError(f'setup {entry!r} needs a target of {TARGETS} and a positive every')
    if (setup.stop_aura or setup.restore_charges or setup.verify_aura) and setup.every != 1:
        raise ValueError(f'setup {entry!r} stop_aura, restore_charges and verify_aura require every == 1')
    return setup


def layout_of(entry: dict, has_setup: bool) -> tuple[Step, ...]:
    raw = entry.get('layout') or ([{'do': SETUP, 'wait_ms': int(entry['setup_wait_ms'])}] if has_setup else []) + [
        {'do': TRIGGER, 'wait_ms': int(entry['cast_wait_ms'])}]
    layout = tuple(Step(item['do'], int(item.get('wait_ms', item.get('ms', 0)))) for item in raw)
    tokens = [step.token for step in layout]
    spends_are_trials = (entry.get('charge_slots') or {}).get('own_trials') is True
    if any(token not in TOKENS for token in tokens) or (TRIGGER in tokens) == spends_are_trials:
        raise ValueError(f'{entry["spell"]} {KIND} layout {tokens} needs only {TOKENS} and a trigger, except with '
                         f'charge_slots own_trials, whose spends are the trials and which takes no trigger')
    if (SETUP in tokens) != has_setup or tokens.count(SETUP) > 1:
        raise ValueError(f'{entry["spell"]} {KIND} layout {tokens} and its setup disagree')
    if tokens.count(START) != tokens.count(END) or tokens.count(START) > 1 or (
            START in tokens and tokens.index(START) > tokens.index(END)):
        raise ValueError(f'{entry["spell"]} {KIND} layout {tokens} needs one start read before one end read or none')
    if any(step.wait_ms < 0 for step in layout):
        raise ValueError(f'{entry["spell"]} {KIND} layout {tokens} has a negative wait')
    return layout


def flat_chance_spec(entry: dict) -> FlatChanceSpec:
    spell = int(entry['spell'])
    setup = setup_of(entry.get('setup'))
    unlearned = entry.get('unlearned', {})
    spec = FlatChanceSpec(
        spell, entry['name'], entry['quote'], float(entry['chance_pct']),
        tuple(int(talent) for talent in entry.get('talents', (spell,))),
        tuple(int(item) for item in entry.get('learn', ())), int(entry['trigger_spell']),
        entry.get('trigger_target', TARGET), int(entry['cast_power']) if entry.get('cast_power') is not None else None,
        int(entry['caster_health_pct']) if entry.get('caster_health_pct') is not None else None,
        attempt_auras_of(entry),
        bool(entry.get('stop_trigger_aura', False)), setup, setup_of(unlearned.get('setup')),
        int(unlearned['entry']) if unlearned.get('entry') is not None else None, layout_of(entry, setup is not None),
        read_of(entry['trial'], TRIAL_METRICS, 'trial', spell), read_of(entry['event'], EVENT_METRICS, 'event', spell),
        int(entry.get('events_per_proc', 1)), int(entry['cycles']), int(entry['unlearned_cycles']),
        float(entry['trials_per_cycle']), int(entry.get('parts', 1)), bool(entry.get('pilot', False)),
        entry.get('label_suffix', 'flat_chance'),
        float(entry['dummy_distance']) if entry.get('dummy_distance') is not None else None,
        player_ratings=player_ratings_of(entry), rating_bonus=rating_bonus_of(entry), attack_time=attack_time_of(entry),
        out_of_combat_control=entry.get('out_of_combat_control', False), charge_slots=charge_slots_of(entry),
        bonus_pct=bonus_pct_of(entry), ally=ally_of(entry), amount_only=entry.get('amount_only', False),
        spare=spare_of(entry))
    spec = replace(spec, isolation=isolation_of(entry, KIND, spec.dummy_distance))
    check_ally(spec)
    check_spare(spec)
    if spec.rating_bonus is not None and spec.isolation.streams > 1:
        raise ValueError(f'{spell} {KIND} reads a rating bonus on the first caster only, so it runs one stream')
    streams = spec.isolation.streams
    chance = spec.chance_pct / 100
    if type(spec.out_of_combat_control) is not bool:
        raise ValueError(f'{spell} {KIND} out_of_combat_control is a boolean, not {spec.out_of_combat_control!r}')
    if type(spec.amount_only) is not bool:
        raise ValueError(f'{spell} {KIND} amount_only is a boolean, not {spec.amount_only!r}')
    if spec.amount_only and (spec.event.metric != AURA_STACKS or spec.trials_per_cycle != 1 or spec.pilot
                             or spec.bonus_pct is not None or spec.chance_pct >= 100):
        raise ValueError(f'{spell} {KIND} amount_only judges the gain of an {AURA_STACKS} event per trial: it takes '
                         f'that event, one trial per cycle, a chance below 100% and no pilot')
    if not 0 < chance <= CERTAIN or spec.events_per_proc < 1 or spec.trials_per_cycle <= 0:
        raise ValueError(f'{spell} {KIND} needs a chance up to 100%, a positive events_per_proc and trials_per_cycle')
    if (chance == CERTAIN) != (spec.bonus_pct is not None):
        raise ValueError(f'{spell} {KIND} takes bonus_pct, the stated bonus whose band bounds a certain chance, '
                         f'exactly when chance_pct is 100')
    if spec.trigger_target not in TARGETS:
        raise ValueError(f'{spell} {KIND} trigger target {spec.trigger_target!r} is not one of {TARGETS}')
    if any(talent in spec.learn for talent in spec.talents):
        raise ValueError(f'{spell} {KIND} learns its talents only between the unlearned and treatment arms')
    if spec.caster_health_pct is not None and not 0 < spec.caster_health_pct < 100:
        raise ValueError(f'{spell} {KIND} holds the caster at {spec.caster_health_pct}%, outside (0, 100)')
    if spec.stop_trigger_aura and spec.trigger_target != TARGET:
        raise ValueError(f'{spell} {KIND} removes the trigger aura from the dummy only')
    if spec.dummy_distance is not None and not 0 < spec.dummy_distance <= METRIC_DELTA_MAX_DUMMY_DISTANCE:
        raise ValueError(f'{spell} {KIND} places the dummy {spec.dummy_distance:g} yd away, outside (0, '
                         f'{METRIC_DELTA_MAX_DUMMY_DISTANCE}] yd')
    tokens = [step.token for step in spec.layout]
    charged = spec.charge_slots is not None
    if (charged and spec.event.metric != CHARGE_METRIC) or charged != (CHARGES in tokens):
        raise ValueError(f'{spell} {KIND} takes charge_slots exactly with one {CHARGES!r} layout step and '
                         f'{CHARGE_METRIC} events')
    if charged and (tokens.count(CHARGES) > 1 or START not in tokens
                    or (tokens.index(CHARGES) < tokens.index(START)) == own_trials(spec)
                    or spec.event.spell != spec.charge_slots.spell or spec.event.target is not None
                    or spec.trials_per_cycle > spec.charge_slots.spend):
        raise ValueError(f'{spell} {KIND} charge_slots spends {spec.charge_slots.spend} charge(s) of the event spell '
                         f'once per cycle before its start read (after it with own_trials), at least '
                         f'trials_per_cycle')
    if spec.trial.also_spells and spec.charge_slots is not None:
        raise ValueError(f'{spell} {KIND} sums also_spells into the trials, which charge_slots compare with the open '
                         f'slots of one trial spell')
    if spec.rating_bonus is not None and not spec.player_ratings:
        raise ValueError(f'{spell} {KIND} reads a rating bonus without a player_ratings fixture')
    if (spec.unlearned_setup is not None or spec.unlearned_entry is not None) and spec.setup is None:
        raise ValueError(f'{spell} {KIND} overrides the unlearned setup of an entry with no setup')
    planned = spec.cycles * spec.trials_per_cycle * spec.parts * streams
    needed = treatment_trials_needed(spec)
    if planned < needed:
        raise ValueError(f'{spell} {KIND} plans {planned:g} trials over {spec.parts} part(s) and {streams} '
                         f'stream(s), fewer than the {needed} flip-proof trials the band of {spec.chance_pct:g}% needs')
    if spec.unlearned_cycles * spec.trials_per_cycle * spec.parts * streams < control_trials_needed(spec):
        raise ValueError(f'{spell} {KIND} unlearned arm plans fewer than {control_trials_needed(spec)} trials')
    if spec.event.metric in AURA_EVENTS and not per_cycle(spec):
        raise ValueError(f'{spell} {KIND} aura events are read per cycle: include start and end in layout')
    if pool_charges(spec) and not per_cycle(spec):
        raise ValueError(f'{spell} {KIND} spell_charges events are read per cycle: include start and end in layout')
    if any(ward.spells for ward in spec.isolation.wards) and not per_cycle(spec):
        if spec.setup is None or spec.unlearned_entry is not None:
            raise ValueError(f'{spell} {KIND} reads ward hits only at a cycle end read or before a setup recast '
                             f'of the same ward entry')
    return spec


def bonus_pct_of(entry: dict) -> float | None:
    raw = entry.get('bonus_pct')
    if raw is None:
        return None
    if type(raw) not in (int, float) or not 0 < raw <= 100:
        raise ValueError(f'{entry["spell"]} {KIND} bonus_pct is the stated percent bonus in (0, 100], not {raw!r}')
    return float(raw)


def certain_band(spec: FlatChanceSpec) -> float | None:
    return None if spec.bonus_pct is None else rate_band(spec.bonus_pct / 100)


def certain_trials_needed(band: float) -> int:
    return math.ceil(Z_99 ** 2 * (1 - band) / band - FLOAT_EPSILON)


def miss_proof_trials(chance: float) -> int:
    return math.ceil(math.log(MISS_PROBABILITY) / math.log(1 - chance) - FLOAT_EPSILON)


def control_trials_needed(spec: FlatChanceSpec) -> int:
    return miss_proof_trials(spec.chance_pct / 100) if spec.amount_only else CONTROL_MINIMUM_TRIALS


def treatment_trials_needed(spec: FlatChanceSpec) -> int:
    if spec.pilot:
        return PILOT_TRIALS
    if spec.amount_only:
        return miss_proof_trials(spec.chance_pct / 100)
    band = certain_band(spec)
    if band is not None:
        return certain_trials_needed(band)
    return arm_trials_needed(spec.chance_pct / 100, 1, spec.parts)


def certain_reading(arm: dict, events: float, trials: float) -> tuple[str, float | None, float | None, str]:
    band = float(arm['certain_band'])
    status, low, high, why = rate_judgement(events, trials, arm['minimum'], CERTAIN)
    if low is not None and events < trials:
        status, why = 'alert', f'{why}: {trials - events:g} trial(s) without their event, where every trial has one'
    elif low is not None and low < CERTAIN - band - FLOAT_EPSILON:
        status, why = 'measured', f'{why} not inside the band [{CERTAIN - band:.4f}, {CERTAIN:.4f}]'
    elif low is not None:
        why = f'{why} inside the band [{CERTAIN - band:.4f}, {CERTAIN:.4f}]'
    return status, low, high, (f'{arm["name"]}: {events:g} events in {trials:g} trials against a certain chance '
                               f'(pooled over the parts), {why}')


def chance_mark(spec: FlatChanceSpec, mark: str) -> str:
    return f'{spec.spell} {BEHAVIOUR_METRIC_DELTA} {spec.label_suffix} {mark}'.rstrip()


def read_step(label: str, read: Read, entry: int | None, stream: Stream) -> dict:
    if read.target == SPARE:
        return measurement(label, spare_id(stream), read.metric, spell=read.spell, caster=stream.caster)
    if read.metric in AURA_EVENTS:
        actor = read.target or CASTER
        fields = {'spell': read.spell}
        if actor != CASTER:
            fields['caster'] = CASTER
        return on_stream(measurement(label, actor, read.metric, **fields), stream)
    fields = {}
    if read.spell is not None:
        fields['spell'] = read.spell
    if read.entry is not None:
        fields['entry'] = read.entry if entry is None or read.metric not in OWNED_METRICS else entry
    if read.target is not None:
        fields['target'] = read.target
    if read.periodic is not None:
        fields['periodic'] = read.periodic
    if read.critical is not None:
        fields['critical'] = read.critical
    return on_ally_stream(measurement(label, read.actor, read.metric, **fields), stream)


def reset_step(read: Read) -> dict:
    step = {'action': 'set_aura', 'actor': CASTER, 'spell': read.spell, 'stacks': read.reset}
    if read.target not in (None, CASTER):
        step.update(target=read.target, caster=CASTER)
    return step


def stack_cap(records: Records, spec: FlatChanceSpec) -> int:
    cap = int(records.field('Spell', spec.event.spell, 'StackAmount'))
    if cap < 2 or (spec.event.reset is not None
                   and spec.event.reset + spec.events_per_proc * math.ceil(spec.trials_per_cycle) >= cap):
        raise ValueError(f'{spec.spell} {KIND} {AURA_STACKS} event {spec.event.spell} stacks to {cap}: a gain of '
                         f'{spec.events_per_proc} from the reset {spec.event.reset} must stay below that cap')
    return cap


def costed(records: Records, spell: int) -> bool:
    facts = facts_of(records, spell)
    return facts.mana_cost > 0 or facts.mana_cost_percentage > 0 or facts.mana_cost_per_level > 0


def cast_steps(records: Records, spell: int, target: str, power: int | None) -> list[dict]:
    facts = facts_of(records, spell)
    steps = []
    if costed(records, spell):
        steps.append({'action': 'set_power', 'actor': CASTER, 'power': facts.power_type, 'value': power})
    if facts.recast_ms:
        steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': spell})
    return steps + [{'action': 'cast', 'actor': CASTER, 'spell': spell, 'target': target}]


def check_power(records: Records, spec: FlatChanceSpec, spell: int, power: int | None, role: str):
    if costed(records, spell) and power is None:
        raise ValueError(f'{spec.spell} {KIND} {role} {spell} costs power: name its power')


def check_spacing(records: Records, spec: FlatChanceSpec, setup: Setup | None):
    casts = []
    for step in spec.layout:
        if step.token == TRIGGER:
            casts.append((spec.trigger_spell, step.wait_ms))
        elif step.token == SETUP and setup is not None:
            casts.append((setup.spell, step.wait_ms))
        elif casts:
            casts[-1] = (casts[-1][0], casts[-1][1] + step.wait_ms)
    for spell, waited in casts:
        if waited < minimum_wait_ms(records, spell):
            raise ValueError(f'{spec.spell} {KIND} waits {waited} ms after {spell}, less than its '
                             f'{minimum_wait_ms(records, spell)} ms cast and global cooldown')


def check_charge_window(records: Records, spec: FlatChanceSpec) -> tuple[int, int]:
    maximum, recovery_ms = charge_record(records, spec.charge_slots.spell)
    if spec.charge_slots.spend > maximum:
        raise ValueError(f'{spec.spell} {KIND} spends {spec.charge_slots.spend} of the {maximum} charges of '
                         f'{spec.charge_slots.spell}')
    tokens = [step.token for step in spec.layout]
    window = spec.charge_slots.spend * minimum_wait_ms(records, spec.charge_slots.spell) + sum(
        step.wait_ms for step in spec.layout[tokens.index(CHARGES):tokens.index(END)])
    if window >= recovery_ms:
        raise ValueError(f'{spec.spell} {KIND} waits {window} ms from the spent charge to its end read, not below the '
                         f'{recovery_ms} ms charge recovery of {spec.charge_slots.spell}: a natural recovery would '
                         f'count as an event')
    return maximum, recovery_ms


def charge_steps(records: Records, slots: ChargeSlots, wait_ms: int) -> list[dict]:
    facts = facts_of(records, slots.spell)
    spend = [{'action': 'set_power', 'actor': CASTER, 'power': facts.power_type, 'value': slots.power}] \
        if slots.power is not None else []
    spend += [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': stacks, 'target': TARGET,
               'caster': CASTER} for aura, stacks in slots.target_auras]
    spend += [{'action': 'cast', 'actor': CASTER, 'spell': slots.spell, 'target': TARGET},
              {'action': 'wait', 'label': 'charge', 'ms': minimum_wait_ms(records, slots.spell)}]
    return (([] if slots.own_trials else [restore_step(slots)]) + spend * slots.spend
            + [{'action': 'wait', 'label': 'charges', 'ms': wait_ms}])


def restore_step(slots: ChargeSlots) -> dict:
    return {'action': 'restore_charges', 'actor': CASTER, 'spell': slots.spell}


def leave_combat_steps(spec: FlatChanceSpec, index: int) -> list[dict]:
    return [{'action': 'command', 'actor': CASTER, 'command': LEAVE_COMBAT_COMMAND},
            {'action': 'assert', 'label': chance_mark(spec, f'{UNLEARNED} c{index} out of combat'), 'actor': CASTER,
             'metric': 'combat', 'equals': 0}]


def cycle_steps(records: Records, spec: FlatChanceSpec, setup: Setup | None, index: int, reads,
                streams: list[Stream], wards, out_of_combat: bool = False, verify_setup=None) -> list[dict]:
    steps = []
    for step in spec.layout:
        if step.token == SETUP:
            if setup is not None and index % setup.every == 0:
                steps += wards.before_setup(index)
                one = ([{'action': 'restore_charges', 'actor': CASTER, 'spell': setup.spell}]
                       if setup.restore_charges else [])
                one += [attempt_aura_step(aura) for aura in setup.auras]
                one += cast_steps(records, setup.spell, setup.target, setup.power)
                steps += each_stream(one, streams)
                steps.append({'action': 'wait', 'label': 'setup', 'ms': step.wait_ms})
                if setup.verify_aura and verify_setup is not None:
                    steps += verify_setup(index)
            continue
        if step.token == TRIGGER:
            one = leave_combat_steps(spec, index) if out_of_combat else []
            one += [fixture_health_step(CASTER, spec.caster_health_pct)] if spec.caster_health_pct is not None else []
            one += [attempt_aura_step(aura) for aura in spec.attempt_auras]
            one += cast_steps(records, spec.trigger_spell, spec.trigger_target, spec.cast_power)
            one.append({'action': 'wait', 'label': 'cast', 'ms': step.wait_ms})
            if spec.stop_trigger_aura:
                one.append({'action': 'set_aura', 'actor': CASTER, 'spell': spec.trigger_spell, 'stacks': 0,
                            'target': TARGET})
            steps += each_stream(one, streams)
            continue
        if step.token in (START, END):
            if step.token == START and own_trials(spec):
                steps += each_stream([restore_step(spec.charge_slots)], streams)
            steps += reads(index, step.token)
            continue
        if step.token == CHARGES:
            steps += each_stream(charge_steps(records, spec.charge_slots, step.wait_ms), streams)
            continue
        if step.token == ALLY_ATTACK:
            steps += [{'action': 'attack', 'actor': ally_id(stream), 'target': stream.dummy} for stream in streams]
            steps.append({'action': 'wait', 'label': 'ally attack', 'ms': step.wait_ms})
            steps += [{'action': 'stop_attack', 'actor': ally_id(stream)} for stream in streams]
            continue
        steps.append({'action': 'wait', 'label': 'cycle', 'ms': step.wait_ms})
    if setup is not None and setup.stop_aura:
        clear = {'action': 'set_aura', 'actor': CASTER, 'spell': setup.spell, 'stacks': 0}
        if setup.target != CASTER:
            clear['target'] = setup.target
        steps += each_stream([clear], streams)
    if spec.spare is not None:
        steps += spare_clear_steps(spec, streams)
    return steps + wards.after_cycle(index)


def ally_setup_steps(armed: dict, spec: FlatChanceSpec, streams: list[Stream]) -> list[dict]:
    copies = [step for step in base_steps(armed) if step['action'] in STREAM_COPIED_ACTIONS]
    steps = [{**step, 'actor': ally_id(stream)} for stream in streams for step in copies]
    spacing, offset = stream_spacing(spec.isolation.streams), spec.isolation.offset_yd
    for stream in streams:
        steps += relocation(ally_id(stream), 'dx', stream.index * spacing)
        steps += relocation(ally_id(stream), 'dy', -offset)
    for stream in streams:
        steps.append(bounded(chance_mark(spec, f'isolation s{stream.index} ally to dummy distance'), ally_id(stream),
                             'distance', round(offset - STREAM_TOLERANCE_YD, 3),
                             round(offset + STREAM_TOLERANCE_YD, 3), target=stream.dummy))
        steps.append(bounded(chance_mark(spec, f'isolation s{stream.index} ally to caster distance'),
                             ally_id(stream), 'distance', 0, STREAM_TOLERANCE_YD, target=stream.caster))
    return steps


def ally_group_steps(streams: list[Stream]) -> list[dict]:
    return [{'action': 'group', 'actor': stream.caster, 'target': ally_id(stream)} for stream in streams]


def ally_crossing_steps(spec: FlatChanceSpec, streams: list[Stream], damage: tuple[int, ...]) -> list[dict]:
    return [bounded(chance_mark(spec, f'isolation s{owner.index} dummy {spell} from s{other.index} ally'), owner.caster,
                    'spell_damage_count', 0, 0, spell=spell, caster=ally_id(other), target=owner.dummy)
            for owner in streams for other in streams if other is not owner for spell in damage]


def ally_contract(spec: FlatChanceSpec, streams: list[Stream]) -> str:
    named = ', '.join(ally_id(stream) for stream in streams[:2])
    return (f'; ally: every stream adds an ally player of the same class, race, level and weapons ({named}, ...), '
            f'moved onto its own caster\'s place '
            f'(asserted within {STREAM_TOLERANCE_YD:g} yd of the caster and {spec.isolation.offset_yd:g} yd from '
            f'the own dummy); each {ALLY_ATTACK} step has every ally auto attack its own dummy for its wait and stop; '
            f'the trials and the events marked ally are that ally\'s reads; the control arm keeps every ally '
            f'outside any group and each ally joins its own caster\'s group between the arms (harness group), so the '
            f'contrast is ungrouped against grouped; no ally damage of the trigger spells on another stream\'s dummy; '
            f'why: {spec.ally.source}')


def per_cycle(spec: FlatChanceSpec) -> bool:
    return any(step.token == START for step in spec.layout)


class WardChecks:
    def __init__(self, spec: FlatChanceSpec, role: str, streams: list[Stream], cast: dict):
        self.spec, self.role, self.streams, self.cast = spec, role, streams, cast
        self.entry = spec.unlearned_entry if role == UNLEARNED else None

    def mark(self, text: str) -> str:
        return chance_mark(self.spec, text)

    def entry_of(self, ward) -> int:
        return self.entry if self.entry is not None else ward.entries[0]

    def hits(self, tag: str) -> list[dict]:
        return ward_hit_steps(self.spec.isolation, self.streams, self.mark, tag, self.entry_of)

    def before_setup(self, index: int) -> list[dict]:
        steps = self.hits(f'{self.role} c{index} before setup') if self.cast['ward'] and not per_cycle(
            self.spec) else []
        self.cast['ward'] = True
        return steps

    def placement(self, index: int) -> list[dict]:
        return ward_placement_steps(self.spec.isolation, self.streams, self.mark, f'{self.role} c{index}')

    def after_cycle(self, index: int) -> list[dict]:
        return [] if per_cycle(self.spec) else self.placement(index)


def arm_plan(records: Records, spec: FlatChanceSpec, role: str, cycles: int, streams: list[Stream],
             cast: dict) -> tuple[list[dict], list[dict], list[str]]:
    setup = spec.unlearned_setup or spec.setup if role == UNLEARNED else spec.setup
    wards = WardChecks(spec, role, streams, cast)
    segments, steps, setup_auras = [], [], []

    def reads(index: int | None, edge: str) -> list[dict]:
        out = []
        for position, stream in enumerate(streams):
            name = (role if index is None else f'{role} c{index}') + stream.suffix
            segment = {f'{edge} trials': chance_mark(spec, f'{name} {edge} trials'),
                       f'{edge} events': chance_mark(spec, f'{name} {edge} events')}
            added = [also_label(segment[f'{edge} trials'], spell) for spell in spec.trial.also_spells]
            if added:
                segment[also_key(edge)] = added
            if edge == START:
                segments.append(segment)
            else:
                segments[position - len(streams)].update(segment)
            if edge == START and spec.event.reset is not None:
                out.append(on_stream(reset_step(spec.event), stream))
            out += ([read_step(segment[f'{edge} trials'], spec.trial, wards.entry, stream)]
                    + [read_step(label, replace(spec.trial, spell=spell), wards.entry, stream)
                       for label, spell in zip(added, spec.trial.also_spells)]
                    + [read_step(segment[f'{edge} events'], spec.event, wards.entry, stream)])
        if edge == END and index is not None:
            out += wards.hits(f'{role} c{index}') + wards.placement(index)
        return out

    def verify_setup(index: int) -> list[dict]:
        out = []
        fields = {'spell': setup.spell}
        if setup.target != CASTER:
            fields['caster'] = CASTER
        for stream in streams:
            label = setup_aura_mark(spec, role, index, stream)
            setup_auras.append(label)
            out.append(on_stream(measurement(label, setup.target, 'aura', **fields), stream))
        return out

    if not per_cycle(spec):
        steps += reads(None, START)
    for index in range(cycles):
        steps += cycle_steps(records, spec, setup, index, reads if per_cycle(spec) else None, streams, wards,
                             role == UNLEARNED and spec.out_of_combat_control, verify_setup)
    if not per_cycle(spec):
        steps += reads(None, END)
    return steps, segments, setup_auras


def flat_chance_scenario(class_file: dict, spec: FlatChanceSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, KIND, spec.quote, spec.chance_pct)
    check_power(records, spec, spec.trigger_spell, spec.cast_power, 'trigger')
    for setup in (spec.setup, spec.unlearned_setup):
        if setup is not None:
            check_power(records, spec, setup.spell, setup.power, 'setup')
            check_spacing(records, spec, setup)
    check_spacing(records, spec, None)
    charge_window = check_charge_window(records, spec) if spec.charge_slots is not None else None
    cap = stack_cap(records, spec) if spec.event.metric == AURA_STACKS else None
    armed = armed_for(class_file, records, spec.trigger_spell)
    streams = streams_of(spec.isolation)
    chance = spec.chance_pct / 100
    needed = treatment_trials_needed(spec)
    steps = stream_base_steps(armed, streams) + each_stream(
        [{'action': 'learn', 'actor': CASTER, 'spell': spell}
         for spell in dict.fromkeys((spec.trigger_spell, *spec.learn,
                                     *((spec.charge_slots.spell,) if spec.charge_slots is not None else ())))],
        streams)
    if pool_charges(spec):
        steps += each_stream([{'action': 'restore_charges', 'actor': CASTER, 'spell': spec.event.spell}], streams)
        steps += [on_stream(measurement(charge_pool_mark(spec, stream), CASTER, CHARGE_METRIC,
                                        spell=spec.event.spell), stream) for stream in streams]
    if spec.rating_bonus is not None:
        steps.append(measurement(chance_mark(spec, 'rating bonus'), CASTER, 'combat_rating_bonus',
                                 rating=spec.rating_bonus.rating))
    steps += placement_steps(spec.isolation, streams, lambda text: chance_mark(spec, text))
    dummy = creature_fixture(armed)
    if spec.dummy_distance is not None:
        dummy['distance'] = spec.dummy_distance
    if spec.spare is not None:
        steps += spare_steps(spec, streams, dummy['distance'])
    if spec.ally is not None:
        steps += ally_setup_steps(armed, spec, streams)
    cast = {'ward': False}
    unlearned_steps, unlearned_segments, unlearned_setup_auras = arm_plan(
        records, spec, UNLEARNED, spec.unlearned_cycles, streams, cast)
    treatment_steps, treatment_segments, treatment_setup_auras = arm_plan(
        records, spec, TREATMENT, spec.cycles, streams, cast)
    talent_steps = each_stream([{'action': 'learn', 'actor': CASTER, 'spell': talent} for talent in spec.talents],
                               streams)
    if spec.ally is not None:
        talent_steps += ally_group_steps(streams)
    if spec.out_of_combat_control:
        steps += talent_steps + unlearned_steps
    else:
        steps += unlearned_steps + talent_steps
    steps += treatment_steps
    if spec.attack_time is not None:
        steps += [on_stream(measurement(attack_time_mark(spec, stream), CASTER, 'attack_time_ms',
                                        hand=spec.attack_time.hand), stream) for stream in streams]
    if cast['ward'] and not per_cycle(spec):
        steps += WardChecks(spec, TREATMENT, streams, cast).hits('end')
    healing = spec.trial.metric == 'spell_heal_count'
    damage = () if healing else tuple(dict.fromkeys(
        (spec.trigger_spell, *triggered_spells(records, spec.trigger_spell),
         *((spec.trial.spell, *spec.trial.also_spells) if spec.trial.metric == 'spell_damage_count' else ()))))
    steps += crossing_steps(spec.isolation, streams, lambda text: chance_mark(spec, text), damage,
                            (spec.trial.spell,) if healing else ())
    if spec.ally is not None:
        steps += ally_crossing_steps(spec, streams, damage)
    if spec.spare is not None and spec.isolation.streams > 1:
        steps += spare_crossing_steps(spec, streams, damage)
    if len(steps) > MAX_SCENARIO_STEPS:
        raise ValueError(f'{spec.spell} {KIND} needs {len(steps)} steps, more than {MAX_SCENARIO_STEPS}: split the '
                         f'cycles over more parts')
    control = OUT_OF_COMBAT if spec.out_of_combat_control else UNGROUPED if spec.ally is not None else UNLEARNED
    arms = [{'name': control, 'role': UNLEARNED, 'minimum': control_trials_needed(spec), 'expected': 0.0,
             'segments': unlearned_segments,
             **({'setup_auras': unlearned_setup_auras} if unlearned_setup_auras else {})},
            {'name': TREATMENT, 'role': TREATMENT, 'minimum': needed, 'expected': chance,
             'segments': treatment_segments,
             **({'setup_auras': treatment_setup_auras} if treatment_setup_auras else {})}]
    if certain_band(spec) is not None:
        arms[1]['certain_band'] = certain_band(spec)
    setup_auras = spec.setup.auras if spec.setup is not None else ()
    stop_setup = spec.setup is not None and spec.setup.stop_aura
    restore_setup = spec.setup is not None and spec.setup.restore_charges
    verify_setup = spec.setup is not None and spec.setup.verify_aura
    fixtures = '; '.join([attempt_aura_text(aura) for aura in spec.attempt_auras]
                         + [attempt_aura_text(aura, 'setup cast') for aura in setup_auras]
                         + ([f'the caster held at {spec.caster_health_pct}% of the 10000 health fixture before every '
                             f'trigger cast'] if spec.caster_health_pct is not None else [])
                         + ([f'{spec.trigger_spell} removed from the dummy after each cast wait (harness set_aura 0)']
                            if spec.stop_trigger_aura else [])
                         + ([f'{spec.setup.spell} charges restored before each setup cast (harness restore_charges)']
                            if restore_setup else [])
                         + ([f'{spec.setup.spell} aura verified present on {spec.setup.target} after each setup cast']
                            if verify_setup else [])
                         + ([f'{spec.setup.spell} removed from the {spec.setup.target} after each cycle '
                             f'(harness set_aura 0)'] if stop_setup else [])
                         + ([f'player ratings {dict(spec.player_ratings)} on the caster for both arms']
                            if spec.player_ratings else []))
    event_id = spec.event.spell or spec.event.entry
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour flat chance rate',
        'contract': (f'{spec.trigger_spell} is cast at the {spec.trigger_target} in cycles '
                     f'{[step.token for step in spec.layout]}; {spec.unlearned_cycles} cycles before '
                     f'{list(spec.talents)} are learned (the unlearned control: no event) and {spec.cycles} after; a '
                     f'trial is a {spec.trial.metric} of {spec.trial.spell}'
                     + (f' or of {list(spec.trial.also_spells)} (summed trial read: a chained hit of these spells '
                        f'rolls the chance again, so the events are judged over every landed hit)'
                        if spec.trial.also_spells else '')
                     + (f' (critical hits only)' if spec.trial.critical else
                        f' (non-critical hits only)' if spec.trial.critical is False else '')
                     + f', an event a {spec.event.metric} of '
                     f'{event_id} ({spec.events_per_proc} per proc), and the rate must '
                     f'hold {spec.chance_pct:g}% in a {interval_name(spec.parts)} inside its G-19 band'
                     + (f'; fixtures: {fixtures}' if fixtures else '')
                     + (f'; a certain chance: every trial must produce its event (one trial without it alerts), '
                        f'judged on the pooled trials of every part, whose Wilson 99% lower bound must reach '
                        f'{1 - certain_band(spec):.4f}, the G-19 band of the stated +{spec.bonus_pct:g}%, so the '
                        f'treatment arm needs at least {needed} trials' if spec.bonus_pct is not None else '')),
        'players': [{**player_fixture(armed), **dict(spec.player_ratings)}],
        'creatures': [dummy],
        'steps': steps}
    scenario = stream_scenario(scenario, spec.isolation, streams, grouped_between_arms=spec.ally is not None)
    if spec.ally is not None:
        caster = scenario['players'][0]
        scenario['players'] += [{**caster, 'id': ally_id(stream)} for stream in streams]
        if len(scenario['players']) > SCHEMA_ONE_PLAYERS:
            scenario['schema'] = 2
        scenario['contract'] += ally_contract(spec, streams)
    if spec.spare is not None:
        scenario['creatures'] += [{**{key: value for key, value in creature.items() if key != 'distance'},
                                   'id': spare_id(stream), 'dx': round(creature['distance'] - spec.spare.gap_yd, 3),
                                   'dy': 0} for stream, creature in zip(streams, list(scenario['creatures']))]
        scenario['contract'] += (f'; spare: every stream adds a {SPARE} creature, a copy of its dummy '
                                 f'{spec.spare.gap_yd:g} yd from it along -x on the dummy line (inside the '
                                 f'{spec.spare.radius_yd:g} yd radius: {spec.spare.source}), its distance from its '
                                 f'caster asserted; the event is the aura {spec.event.spell} of the caster on the '
                                 f'{SPARE}, read at each cycle start and end, and removed from the {SPARE} at the end '
                                 f'of each cycle (harness set_aura 0)'
                                 + ('; no damage of the trigger spells from one stream on another stream\'s '
                                    f'{SPARE}' if spec.isolation.streams > 1 else ''))
    if spec.out_of_combat_control:
        scenario['players'] = [{**player, 'security': COMMAND_SECURITY} for player in scenario['players']]
        scenario['contract'] += (f'; out_of_combat_control: {list(spec.talents)} are learned before the control '
                                 f'arm instead, and every control trigger cast follows a player '
                                 f'{LEAVE_COMBAT_COMMAND} (Player::CombatStop and RemoveMeFromThreatLists, the caster '
                                 f'at security {COMMAND_SECURITY}) and an assert that the caster is out of combat '
                                 f'(the scenario fails otherwise), so the control holds the talent with the caster '
                                 f'out of combat before each cast (no event)')
    model = {'kind': KIND, 'metric': METRIC, 'evidence_metric': METRIC, 'quote': entry.quote,
             'chance_pct': spec.chance_pct, 'events_per_proc': spec.events_per_proc, 'fixtures': fixtures,
             'trial': spec.trial.metric, 'event': spec.event.metric, 'arms': arms}
    if pool_charges(spec):
        model['charge_pool'] = {'spell': spec.event.spell,
                                'labels': [charge_pool_mark(spec, stream) for stream in streams]}
        scenario['contract'] += (f'; spell_charges pool of {spec.event.spell} is read on every stream after '
                                 f'restore_charges and every segment must start below pool and not drop')
    if spec.rating_bonus is not None:
        model['rating_bonus'] = {'label': chance_mark(spec, 'rating bonus'), 'rating': spec.rating_bonus.rating,
                                 'expected_pct': spec.rating_bonus.expected_pct,
                                 'tolerance': spec.rating_bonus.tolerance}
        scenario['contract'] += (f'; the bonus of combat rating {spec.rating_bonus.rating} is read once per part and '
                                 f'must be {spec.rating_bonus.expected_pct:g} points within '
                                 f'{spec.rating_bonus.tolerance:g}, else the part is not the stated arm')
    if spec.attack_time is not None:
        model['attack_time'] = {'labels': [attack_time_mark(spec, stream) for stream in streams],
                                'hand': spec.attack_time.hand, 'expected_ms': spec.attack_time.expected_ms,
                                'tolerance_ms': spec.attack_time.tolerance_ms}
        scenario['contract'] += (f'; the caster\'s attack time of hand {spec.attack_time.hand} is read at the end of '
                                 f'the treatment arm and must be {spec.attack_time.expected_ms:g} ms within '
                                 f'{spec.attack_time.tolerance_ms:g}, else the part is not the stated arm')
    if spec.trial.also_spells:
        model['trial_spells'] = [spec.trial.spell, *spec.trial.also_spells]
    if cap is not None:
        model['gain'] = {'aura': spec.event.spell, 'amount': spec.events_per_proc, 'cap': cap}
        reset = (f'set to {spec.event.reset} stacks (harness set_aura) right before each start read'
                 if spec.event.reset is not None else 'not reset between cycles')
        scenario['contract'] += (f'; {AURA_STACKS} event: the stacks of {spec.event.spell} are {reset} and read at '
                                 f'each cycle start and end; every gain is exactly {spec.events_per_proc} stacks, so '
                                 f'a segment whose stacks rise by other than a whole number of '
                                 f'{spec.events_per_proc}-stack gains, or by more gains than trials, alerts; a '
                                 f'segment whose stacks fall or end at the cap {cap} is unmeasured')
    if spec.amount_only:
        model['amount_only'] = True
        scenario['contract'] += (f'; amount_only: the rate is not judged here; each arm needs '
                                 f'{miss_proof_trials(chance)} trials, the count at which the stated '
                                 f'{spec.chance_pct:g}% leaves no gain with probability below {MISS_PROBABILITY:g}: a '
                                 f'gain without the talent alerts, and no gain with it alerts')
    if spec.isolation.streams > 1:
        model.update(streams=spec.isolation.streams, isolation=isolation_bounds(steps))
    if spec.out_of_combat_control:
        model['control'] = OUT_OF_COMBAT
    if spec.ally is not None:
        model['control'] = UNGROUPED
    if spec.spare is not None:
        model['spare'] = {'gap_yd': spec.spare.gap_yd, 'radius_yd': spec.spare.radius_yd}
    if charge_window is not None:
        maximum, recovery_ms = charge_window
        model['charges'] = {'spell': spec.charge_slots.spell, 'maximum': maximum, 'spend': spec.charge_slots.spend}
        if own_trials(spec):
            model['charges']['own_trials'] = True
            scenario['contract'] += (f'; own_trials: each cycle restores the charges before its start read, so the '
                                     f'{spec.charge_slots.spend} spending cast(s) of {spec.charge_slots.spell} fall '
                                     f'inside the window and their own hits are the trials (each opens the slot its '
                                     f'own hit may refill); the restored charges are the end read less the start read '
                                     f'({maximum}) plus the {spec.charge_slots.spend} spent')
        scenario['contract'] += (f'; an event is a restored charge of {spec.charge_slots.spell} ({maximum} charges, '
                                 f'{recovery_ms} ms recovery, SpellCharges and SpellChargesCategory): each cycle '
                                 f'restores its charges, spends {spec.charge_slots.spend} with real casts and reads '
                                 f'{CHARGE_METRIC} at its start and end, within the recovery; a start read off '
                                 f'{maximum - (0 if own_trials(spec) else spec.charge_slots.spend)}, a refused '
                                 f'spending cast (a native cast failure of {spec.charge_slots.spell} in the result) '
                                 f'or more trials than open slots in a cycle make the part unmeasured, more '
                                 f'restores than trials alert')
        if spec.charge_slots.target_auras:
            scenario['contract'] += (f'; before each spending cast the caster sets '
                                     f'{[list(aura) for aura in spec.charge_slots.target_auras]} (spell, stacks) on '
                                     f'the dummy, a state the spending cast needs on its target')
    expectation = Expectation(chance_mark(spec, ''), BEHAVIOUR_METRIC_DELTA, spec.spell, spec.trigger_spell, None,
                              f'{spec.chance_pct:g}% per trial', prose_rule(entry.quote, spec.spell), model)
    return timed(scenario, waited_ms(steps), MAX_ACCELERATED_SCENARIO_MS), [expectation]


def charge_pool_reading(runs: list[Run], pool: dict) -> float | str:
    expected = None
    for run in runs:
        for label in pool['labels']:
            value = run.values.get(label)
            if value is None:
                return missing_measurement(run, label)
            if value < 1:
                return f'spell {pool["spell"]} charge pool read {value:g} ("{label}"), expected at least 1'
            if expected is None:
                expected = float(value)
            elif float(value) != expected:
                return f'spell {pool["spell"]} charge pool read {value:g} ("{label}"), expected {expected:g}'
    if expected is None:
        return f'spell {pool["spell"]} charge pool has no reading'
    return expected


def setup_aura_reading(runs: list[Run], arm: dict) -> str | None:
    for run in runs:
        for label in arm.get('setup_auras', ()):
            value = run.values.get(label)
            if value is None:
                return missing_measurement(run, label)
            if value != 1:
                return f'{arm["name"]}: setup aura read {value:g} (expected 1) in "{label}"'
    return None


def arm_counts(runs: list[Run], arm: dict, per_proc: int, event: str = '',
               charge_pool: float | None = None, spent: int = 0,
               cap: int | None = None) -> list[tuple[float, float]] | tuple[str, str]:
    parts = []
    for run in runs:
        events = trials = 0.0
        for segment in arm['segments']:
            values = {edge: run.values.get(segment[edge]) for edge in EDGES}
            missing = next((edge for edge, value in values.items() if value is None), None)
            if missing:
                return 'unmeasured', missing_measurement(run, segment[missing])
            dt = values['end trials'] - values['start trials']
            de = values['end events'] - values['start events'] + spent
            if event == 'aura':
                if values['start events'] != 0:
                    return 'unmeasured', (f'{arm["name"]}: aura event already present at start '
                                          f'({values["start events"]:g}) in "{segment["start events"]}"')
                if de < 0:
                    return 'unmeasured', (f'{arm["name"]}: aura event fell between reads '
                                          f'({values["start events"]:g} to {values["end events"]:g}) in '
                                          f'"{segment["end events"]}"')
            elif event == AURA_STACKS:
                if de < 0:
                    return 'unmeasured', (f'{arm["name"]}: the event aura stacks fell between reads '
                                          f'({values["start events"]:g} to {values["end events"]:g}) in '
                                          f'"{segment["end events"]}"')
                if cap is not None and values['end events'] >= cap:
                    return 'unmeasured', (f'{arm["name"]}: the event aura reached its cap {cap} in '
                                          f'"{segment["end events"]}", so a gain may be cut')
                if de % per_proc:
                    return 'alert', (f'{arm["name"]}: the event aura stacks rose by {de:g} in '
                                     f'"{segment["end events"]}", not a whole number of {per_proc}-stack gains')
            elif event == CHARGE_METRIC and charge_pool is not None:
                if values['start events'] >= charge_pool:
                    return 'unmeasured', (f'{arm["name"]}: spell charges not spent before trigger '
                                          f'({values["start events"]:g}/{charge_pool}) in "{segment["start events"]}"')
                if de < 0:
                    return 'alert', (f'{arm["name"]}: spell charges fell from {values["start events"]:g} to '
                                     f'{values["end events"]:g} in "{segment["end events"]}"')
            elif de < 0:
                return 'alert', f'{arm["name"]}: a count fell between its reads'
            for start, end in zip(segment.get(also_key('start'), ()), segment.get(also_key('end'), ())):
                added = {label: run.values.get(label) for label in (start, end)}
                missing = next((label for label, value in added.items() if value is None), None)
                if missing:
                    return 'unmeasured', missing_measurement(run, missing)
                dt += added[end] - added[start]
            if dt < 0:
                return 'alert', f'{arm["name"]}: a count fell between its reads'
            if event == AURA_STACKS and de > per_proc * dt:
                return 'alert', (f'{arm["name"]}: the event aura stacks rose by {de:g} over {dt:g} trial(s) in '
                                 f'"{segment["end events"]}", more than one {per_proc}-stack gain per trial')
            trials += dt
            events += de
        parts.append((events / per_proc, trials))
    return parts


def charge_reading(runs: list[Run], model: dict) -> tuple[str, str] | None:
    charges = model.get('charges')
    if charges is None:
        return None
    spent = charges['spend'] if charges.get('own_trials') else 0
    opened = charges['maximum'] - charges['spend'] + spent
    for run in runs:
        refused = failure_reasons(run, charges['spell'])
        if refused:
            return 'unmeasured', (f'{len(refused)} spending cast(s) of {charges["spell"]} refused '
                                  f'({describe_failures(refused)}): a refused spend keeps a charge that the end read '
                                  f'counts as restored')
        for arm in model['arms']:
            for segment in arm['segments']:
                values = {edge: run.values.get(segment[edge]) for edge in EDGES}
                if any(value is None for value in values.values()):
                    continue
                trials = values['end trials'] - values['start trials']
                restored = values['end events'] - values['start events'] + spent
                if values['start events'] != opened:
                    left = 'restored before the spends' if spent else 'left after the spent charges'
                    return 'unmeasured', (f'{segment["start events"]} reads {values["start events"]:g} charges, not '
                                          f'the {opened:g} {left}')
                if trials > charges['spend']:
                    return 'unmeasured', (f'{segment["end trials"]}: {trials:g} trials over {charges["spend"]} open '
                                          f'charge slot(s) (capping risk)')
                if restored > trials:
                    return 'alert', (f'{segment["end events"]}: {restored:g} charges restored over {trials:g} trials '
                                     f'(a natural recovery or another restore leaked into the window)')
    return None


def rating_bonus_reading(runs: list[Run], bonus: dict) -> str | None:
    values = [run.values.get(bonus['label']) for run in runs]
    missing = next((run for run, value in zip(runs, values) if value is None), None)
    if missing is not None:
        return missing_measurement(missing, bonus['label'])
    off = [value for value in values if abs(value - bonus['expected_pct']) > bonus['tolerance']]
    if off:
        return (f'the combat rating {bonus["rating"]} fixture gives a bonus of {off[0]:g} points, not the stated '
                f'{bonus["expected_pct"]:g} within {bonus["tolerance"]:g}, so the part is not the stated arm')
    return None


def attack_time_reading(runs: list[Run], attack_time: dict) -> str | None:
    for run in runs:
        for label in attack_time['labels']:
            value = run.values.get(label)
            if value is None:
                return missing_measurement(run, label)
            if abs(value - attack_time['expected_ms']) > attack_time['tolerance_ms']:
                return (f'the attack time of hand {attack_time["hand"]} reads {value:g} ms ("{label}"), not the stated '
                        f'{attack_time["expected_ms"]:g} within {attack_time["tolerance_ms"]:g}, so the part is not '
                        f'the stated arm')
    return None


def gain_reading(arm: dict, gains: float, trials: float, amount: int) -> tuple[str, str]:
    if trials < arm['minimum']:
        return 'insufficient_trials', f'{arm["name"]}: {trials:g} trials, fewer than the {arm["minimum"]} it needs'
    if not gains:
        return 'alert', (f'{arm["name"]}: no {amount}-stack gain in {trials:g} trials, where the stated chance '
                         f'leaves none with probability below {MISS_PROBABILITY:g}')
    return 'ok', (f'{arm["name"]}: {gains:g} gains of exactly {amount} stacks in {trials:g} trials, each segment a '
                  f'whole number of gains and at most one per trial')


def flat_chance_judgement(base: Verdict, runs: list[Run], model: dict) -> Verdict:
    isolation = isolation_reading(runs, model.get('isolation', []))
    if isolation:
        return replace(base, status=isolation[0], explanation=isolation[1])
    charged = charge_reading(runs, model)
    if charged:
        return replace(base, status=charged[0], explanation=charged[1])
    if model.get('rating_bonus') is not None:
        off = rating_bonus_reading(runs, model['rating_bonus'])
        if off is not None:
            return replace(base, status='unmeasured', explanation=off)
    if model.get('attack_time') is not None:
        off = attack_time_reading(runs, model['attack_time'])
        if off is not None:
            return replace(base, status='unmeasured', explanation=off)
    pool = None
    if model.get('charge_pool') is not None:
        pool = charge_pool_reading(runs, model['charge_pool'])
        if isinstance(pool, str):
            return replace(base, status='unmeasured', explanation=pool)
    detail, controls_held, deciding = [], True, {}
    for arm in model['arms']:
        setup_off = setup_aura_reading(runs, arm)
        if setup_off is not None:
            return replace(base, status='unmeasured', explanation=setup_off)
        charges = model.get('charges') or {}
        parts = arm_counts(runs, arm, int(model['events_per_proc']), model.get('event', ''), pool,
                           int(charges['spend']) if charges.get('own_trials') else 0,
                           (model.get('gain') or {}).get('cap'))
        if isinstance(parts, tuple):
            return replace(base, status=parts[0], explanation=parts[1])
        events, trials = sum(count for count, _ in parts), sum(count for _, count in parts)
        reading = {'arm': arm['name'], 'trials': trials, 'procs': events}
        if arm['role'] == UNLEARNED:
            status, why = control_reading(arm, trials, events)
            controls_held = status == 'ok'
        elif model.get('amount_only'):
            status, why = gain_reading(arm, events, trials, int(model['events_per_proc']))
            reading.update(expected=float(model['events_per_proc']), low=None, high=None,
                           measured=float(model['events_per_proc']) if events else None)
            deciding = reading
        else:
            certain = arm.get('certain_band') is not None
            status, low, high, why = (certain_reading(arm, events, trials) if certain
                                      else treatment_reading(arm, parts, events, trials))
            band = arm['certain_band'] if certain else rate_band(arm['expected'])
            reading.update(expected=arm['expected'], band=band, low=low, high=high,
                           measured=events / trials if trials > 0 else None)
            deciding = reading
        reading.update(status=status, reason=why)
        detail.append(reading)
    status = min((item['status'] for item in detail), key=STATUS_ORDER.index)
    held = CONDITION_CONTRAST if model.get('control') in (OUT_OF_COMBAT, UNGROUPED) else LEARNED_CONTRAST
    contrast = {CONTRAST: held} if controls_held else {}
    notes = '; '.join(item['reason'] for item in detail)
    fixtures = f'fixtures: {model["fixtures"]}; ' if model.get('fixtures') else ''
    if model.get('attack_time') is not None:
        held = model['attack_time']
        notes += (f'; attack time of hand {held["hand"]} held at {held["expected_ms"]:g} ms within '
                  f'{held["tolerance_ms"]:g} in every part')
    return replace(base, status=status, measured=deciding.get('measured'), expected=deciding.get('expected'),
                   low=deciding.get('low'), high=deciding.get('high'),
                   detail={'arms': detail, 'parts': len(runs), **contrast}, explanation=f'{fixtures}{notes}')


def flat_chance_verdict(base: Verdict, run: Run, model: dict) -> Verdict:
    return flat_chance_judgement(base, [run], model)


def scenario(class_file: dict, entry: dict) -> tuple[dict, list[Expectation]]:
    return flat_chance_scenario(class_file, flat_chance_spec(entry))


def label(entry: dict) -> list[str]:
    return [f"{entry['spell']} behaviour_metric_delta {entry.get('label_suffix', 'flat_chance')}"]


JUDGES = {BEHAVIOUR_METRIC_DELTA: flat_chance_verdict}
POOLED_JUDGE = flat_chance_judgement
METRIC_EVIDENCE = {METRIC: 'event'}
