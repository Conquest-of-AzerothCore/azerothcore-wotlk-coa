from dataclasses import dataclass, replace
from pathlib import Path

from behaviours import BEHAVIOUR_METRIC_DELTA, behaviour_entry, cleaned_tooltip, prose_rule, reagent_steps, waited_ms
from compare import Run, Verdict, missing_measurement
from hits import MAX_ACCELERATED_SCENARIO_MS, timed
from metric_delta_options.tamed_pet import (DEFAULT_ENTRY, DEFAULT_LEVEL, DEFAULT_SETTLE_MS, DEFAULT_SPECIALIZATION,
                                            DEFAULT_TAME_SPELL, DEFAULT_TAME_WAIT_MS, MAX_DISTANCE, MAX_SETTLE_MS,
                                            MAX_SPECIALIZATION, MAX_TAME_WAIT_MS, SWITCH_COPPER)
from profile import CASTER, DBC_DIR, base_steps, measurement, player_fixture
from tooltip import Records
from values import Expectation, dataset, facts_of, required_aura_steps

KIND = 'spirit_stable'
ORDER = 66
METRIC = 'stable_result'
METRIC_EVIDENCE = {METRIC: 'event', 'stabled_pet_count': 'state'}
STATE_PROMISES = {'stabled_pet_count': r'stabl\w*'}
FIRST_BEAST, SECOND_BEAST, STABLE_MASTER = 'first_beast', 'second_beast', 'stable_master'
OPCODE_STABLE_PET = 624
OPCODE_BUY_STABLE_SLOT = 626
OPCODE_STABLE_SWAP_PET = 629
STABLE_ERR_STABLE = 6
STABLE_SUCCESS_UNSTABLE = 9
STABLE_SUCCESS_BUY_SLOT = 10
DEFAULT_FIRST_ENTRY, DEFAULT_FIRST_LEVEL = DEFAULT_ENTRY, DEFAULT_LEVEL
DEFAULT_SECOND_ENTRY, DEFAULT_SECOND_LEVEL = 299, 1
DEFAULT_BEAST_HEALTH = 100000
DEFAULT_DISTANCE = 5.0
DEFAULT_STABLE_MASTER_ENTRY = 6749
DEFAULT_STABLE_MASTER_FACTION = 35
DEFAULT_SLOT_COPPER = 100000
DEFAULT_DB_WAIT_MS = 5000
DEFAULT_CAST_MARGIN_MS = 300
DEFAULT_SWAP_WAIT_MS = 500
DEFAULT_DURATION_TOLERANCE_MS = 900
DURATION_ROUNDING_MS = 200
DEFAULT_EXPIRY_MARGIN_MS = 1000
MIN_WAIT_MS = 100
FIELDS = frozenset({
    'spell', 'name', 'kind', 'variant', 'label_suffix', 'quote', 'quote_spell', 'active_spell',
    'first_entry', 'first_level', 'second_entry', 'second_level', 'health', 'distance',
    'tame_spell', 'specialization', 'tame_wait_ms', 'settle_ms', 'stable_master_entry',
    'stable_master_faction', 'slot_copper', 'db_wait_ms', 'cast_wait_ms', 'swap_wait_ms',
    'cast_power', 'duration_ms', 'duration_tolerance_ms', 'check_expiry', 'expiry_margin_ms', 'observe_source',
})


@dataclass(frozen=True)
class SpiritStableSpec:
    spell: int
    name: str
    quote: str
    quote_spell: int | None = None
    active_spell: int | None = None
    first_entry: int = DEFAULT_FIRST_ENTRY
    first_level: int = DEFAULT_FIRST_LEVEL
    second_entry: int = DEFAULT_SECOND_ENTRY
    second_level: int = DEFAULT_SECOND_LEVEL
    health: int = DEFAULT_BEAST_HEALTH
    distance: float = DEFAULT_DISTANCE
    tame_spell: int = DEFAULT_TAME_SPELL
    specialization: int | None = DEFAULT_SPECIALIZATION
    tame_wait_ms: int = DEFAULT_TAME_WAIT_MS
    settle_ms: int = DEFAULT_SETTLE_MS
    stable_master_entry: int = DEFAULT_STABLE_MASTER_ENTRY
    stable_master_faction: int = DEFAULT_STABLE_MASTER_FACTION
    slot_copper: int = DEFAULT_SLOT_COPPER
    db_wait_ms: int = DEFAULT_DB_WAIT_MS
    cast_wait_ms: int | None = None
    swap_wait_ms: int = DEFAULT_SWAP_WAIT_MS
    cast_power: int | None = None
    duration_ms: int | None = None
    duration_specified: bool = False
    duration_tolerance_ms: int | None = None
    check_expiry: bool = False
    expiry_margin_ms: int = DEFAULT_EXPIRY_MARGIN_MS
    label_suffix: str = KIND


def int_in(value, low: int, high: int, field_name: str, spell: int) -> int:
    if type(value) is not int or not low <= value <= high:
        raise ValueError(f'{spell} {KIND} {field_name} must be an int in {low}..{high}, not {value!r}')
    return value


def spirit_stable_spec(entry: dict) -> SpiritStableSpec:
    unknown = set(entry) - FIELDS
    if unknown:
        raise ValueError(f'{entry.get("spell")} {KIND} unknown fields {sorted(unknown)}')
    raw_spell = entry.get('spell')
    spell = int_in(raw_spell, 1, 2**31 - 1, 'spell', raw_spell if type(raw_spell) is int else 0)
    quote_spell = entry.get('quote_spell')
    if quote_spell is not None:
        quote_spell = int_in(quote_spell, 1, 2**31 - 1, 'quote_spell', spell)
    active_spell = entry.get('active_spell')
    if active_spell is not None:
        active_spell = int_in(active_spell, 1, 2**31 - 1, 'active_spell', spell)
    first_entry = int_in(entry.get('first_entry', DEFAULT_FIRST_ENTRY), 1, 2**31 - 1, 'first_entry', spell)
    first_level = int_in(entry.get('first_level', DEFAULT_FIRST_LEVEL), 1, 80, 'first_level', spell)
    second_entry = int_in(entry.get('second_entry', DEFAULT_SECOND_ENTRY), 1, 2**31 - 1, 'second_entry', spell)
    second_level = int_in(entry.get('second_level', DEFAULT_SECOND_LEVEL), 1, 80, 'second_level', spell)
    if first_entry == second_entry:
        raise ValueError(f'{spell} {KIND} first_entry and second_entry must differ, both are {first_entry}')
    health = int_in(entry.get('health', DEFAULT_BEAST_HEALTH), 1, 2**31 - 1, 'health', spell)
    distance = entry.get('distance', DEFAULT_DISTANCE)
    if type(distance) not in (int, float) or not 0 < float(distance) <= MAX_DISTANCE:
        raise ValueError(f'{spell} {KIND} distance must be in (0, {MAX_DISTANCE:g}], not {distance!r}')
    tame_spell = int_in(entry.get('tame_spell', DEFAULT_TAME_SPELL), 1, 2**31 - 1, 'tame_spell', spell)
    specialization = entry.get('specialization', DEFAULT_SPECIALIZATION)
    if specialization is not None:
        specialization = int_in(specialization, 1, MAX_SPECIALIZATION, 'specialization', spell)
    tame_wait_ms = int_in(entry.get('tame_wait_ms', DEFAULT_TAME_WAIT_MS), 1000, MAX_TAME_WAIT_MS,
                          'tame_wait_ms', spell)
    settle_ms = int_in(entry.get('settle_ms', DEFAULT_SETTLE_MS), 0, MAX_SETTLE_MS, 'settle_ms', spell)
    stable_master_entry = int_in(entry.get('stable_master_entry', DEFAULT_STABLE_MASTER_ENTRY), 1, 2**31 - 1,
                                 'stable_master_entry', spell)
    stable_master_faction = int_in(entry.get('stable_master_faction', DEFAULT_STABLE_MASTER_FACTION), 1, 2**31 - 1,
                                   'stable_master_faction', spell)
    slot_copper = int_in(entry.get('slot_copper', DEFAULT_SLOT_COPPER), 500, 2**31 - 1, 'slot_copper', spell)
    db_wait_ms = int_in(entry.get('db_wait_ms', DEFAULT_DB_WAIT_MS), 500, 30000, 'db_wait_ms', spell)
    cast_wait_ms = entry.get('cast_wait_ms')
    if cast_wait_ms is not None:
        cast_wait_ms = int_in(cast_wait_ms, MIN_WAIT_MS, 60000, 'cast_wait_ms', spell)
    swap_wait_ms = int_in(entry.get('swap_wait_ms', DEFAULT_SWAP_WAIT_MS), MIN_WAIT_MS, 10000, 'swap_wait_ms', spell)
    cast_power = entry.get('cast_power')
    if cast_power is not None:
        cast_power = int_in(cast_power, 0, 2**31 - 1, 'cast_power', spell)
    duration_specified = 'duration_ms' in entry
    duration_ms = entry.get('duration_ms')
    if duration_ms is not None:
        duration_ms = int_in(duration_ms, 1000, 3600000, 'duration_ms', spell)
    duration_tol = entry.get('duration_tolerance_ms')
    if duration_tol is not None:
        duration_tol = int_in(duration_tol, 0, 3600000, 'duration_tolerance_ms', spell)
    if duration_ms is not None and duration_tol is not None and duration_tol * 10 >= duration_ms:
        raise ValueError(f'{spell} {KIND} duration_tolerance_ms ({duration_tol}) must be strictly below 10% of '
                         f'duration_ms ({duration_ms})')
    check_expiry = entry.get('check_expiry', False)
    if type(check_expiry) is not bool:
        raise ValueError(f'{spell} {KIND} check_expiry must be boolean, not {check_expiry!r}')
    if check_expiry and duration_specified and duration_ms is None:
        raise ValueError(f'{spell} {KIND} check_expiry requires a positive duration_ms')
    expiry_margin_ms = int_in(entry.get('expiry_margin_ms', DEFAULT_EXPIRY_MARGIN_MS), 500, 30000,
                              'expiry_margin_ms', spell)
    label_suffix = entry.get('label_suffix', KIND)
    if not isinstance(label_suffix, str) or not label_suffix.strip() or label_suffix != label_suffix.strip():
        raise ValueError(f'{spell} {KIND} label_suffix must be a non-empty trimmed string, not {label_suffix!r}')
    return SpiritStableSpec(spell, entry['name'], entry['quote'], quote_spell, active_spell, first_entry, first_level,
                            second_entry, second_level, health, float(distance), tame_spell, specialization,
                            tame_wait_ms, settle_ms, stable_master_entry, stable_master_faction, slot_copper,
                            db_wait_ms, cast_wait_ms, swap_wait_ms, cast_power, duration_ms, duration_specified,
                            duration_tol, check_expiry, expiry_margin_ms, label_suffix)


def mark(spec: SpiritStableSpec, read: str) -> str:
    return f'{spec.spell} {BEHAVIOUR_METRIC_DELTA} {spec.label_suffix} {read}'


def spell_duration_ms(records: Records, spell: int) -> int | None:
    index = int(records.field('Spell', spell, 'DurationIndex') or 0)
    if not index:
        return None
    duration = int(records.field('SpellDuration', index, 'Duration') or 0)
    return duration if duration > 0 else None


def spirit_stable_scenario(class_file: dict, spec: SpiritStableSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    quoted = spec.spell
    if spec.quote_spell is not None and spec.quote_spell != spec.spell:
        if f'@s:{spec.quote_spell}:' not in cleaned_tooltip(records, spec.spell):
            raise ValueError(f'{spec.spell} {KIND} quotes {spec.quote_spell}, whose tooltip the {spec.spell} '
                             f'tooltip does not embed (@s:{spec.quote_spell}:N@)')
        quoted = spec.quote_spell
    entry = behaviour_entry(records, quoted, spec.name, KIND, spec.quote, 1.0)
    active_spell = spec.active_spell if spec.active_spell is not None else spec.spell
    facts = facts_of(records, active_spell)
    if facts.passive:
        raise ValueError(f'{spec.spell} {KIND} active_spell {active_spell} is passive; pass the active stable spell')
    duration_ms = spec.duration_ms if spec.duration_specified else spell_duration_ms(records, active_spell)
    if spec.check_expiry and duration_ms is None:
        raise ValueError(f'{spec.spell} {KIND} check_expiry requires a positive DBC or explicit duration_ms')
    cast_wait_ms = (spec.cast_wait_ms if spec.cast_wait_ms is not None
                    else facts.cast_time_ms + DEFAULT_CAST_MARGIN_MS)
    if cast_wait_ms < facts.cast_time_ms:
        raise ValueError(f'{spec.spell} {KIND} cast_wait_ms ({cast_wait_ms}) is below cast time '
                         f'({facts.cast_time_ms})')
    cast_margin_ms = cast_wait_ms - facts.cast_time_ms
    duration_tol = None
    high_ms = None
    if duration_ms is not None:
        duration_tol = (spec.duration_tolerance_ms if spec.duration_tolerance_ms is not None
                        else min(DEFAULT_DURATION_TOLERANCE_MS, (duration_ms - 1) // 10))
        if duration_tol * 10 >= duration_ms:
            raise ValueError(f'{spec.spell} {KIND} duration_tolerance_ms ({duration_tol}) must be strictly below '
                             f'10% of duration_ms ({duration_ms})')
        if cast_margin_ms + DURATION_ROUNDING_MS > duration_tol:
            raise ValueError(f'{spec.spell} {KIND} cast_wait_ms margin ({cast_margin_ms} ms) plus '
                             f'{DURATION_ROUNDING_MS} ms rounding exceeds duration_tolerance_ms ({duration_tol} ms)')
        if duration_ms <= cast_margin_ms + spec.swap_wait_ms:
            raise ValueError(f'{spec.spell} {KIND} duration_ms ({duration_ms}) must exceed cast margin plus swap wait '
                             f'({cast_margin_ms + spec.swap_wait_ms} ms)')
        high_ms = min(duration_ms, duration_ms - cast_margin_ms + DURATION_ROUNDING_MS)
    reads = {
        'first_tamed': mark(spec, 'first tamed'),
        'slot_bought': mark(spec, 'slot bought'),
        'first_stabled_count': mark(spec, 'first stabled count'),
        'first_stabled_pet': mark(spec, 'first stabled pet'),
        'first_stabled_row': mark(spec, 'first stabled row'),
        'second_tamed': mark(spec, 'second tamed'),
        'pre_pet_entry': mark(spec, 'pre pet entry'),
        'pre_stabled_count': mark(spec, 'pre stabled count'),
        'pre_aura': mark(spec, 'pre aura'),
        'control_result': mark(spec, 'control result'),
        'control_pet_entry': mark(spec, 'control pet entry'),
        'control_stabled_count': mark(spec, 'control stabled count'),
        'cast_failure': mark(spec, 'cast failure'),
        'active_aura': mark(spec, 'active aura'),
        'swap_result': mark(spec, 'swap result'),
        'swapped_pet_entry': mark(spec, 'swapped pet entry'),
        'swapped_stabled_count': mark(spec, 'swapped stabled count'),
    }
    if duration_ms is not None:
        reads['remaining_ms'] = mark(spec, 'remaining ms')
    if spec.check_expiry:
        reads['expired_aura'] = mark(spec, 'expired aura')
        reads['expired_result'] = mark(spec, 'expired result')
        reads['expired_pet_entry'] = mark(spec, 'expired pet entry')
    steps = list(base_steps(class_file))
    if spec.specialization is not None:
        steps += [{'action': 'money', 'actor': CASTER, 'copper': SWITCH_COPPER},
                  {'action': 'specialization', 'actor': CASTER, 'id': spec.specialization}]
    learn_spells = [spec.tame_spell]
    if spec.spell != active_spell:
        learn_spells.append(spec.spell)
    if active_spell not in learn_spells:
        learn_spells.append(active_spell)
    steps += [{'action': 'learn', 'actor': CASTER, 'spell': sid} for sid in learn_spells]
    steps += [
        {'action': 'cast', 'label': f'tame beast {spec.first_entry}', 'actor': CASTER,
         'spell': spec.tame_spell, 'target': FIRST_BEAST},
        {'action': 'assert', 'label': reads['first_tamed'], 'actor': CASTER, 'metric': 'pet_entry',
         'equals': spec.first_entry, 'within_ms': spec.tame_wait_ms},
    ]
    if spec.settle_ms:
        steps.append({'action': 'wait', 'label': f'{KIND} first tame settle', 'ms': spec.settle_ms})
    steps += [
        {'action': 'set_money', 'actor': CASTER, 'value': spec.slot_copper},
        {'action': 'client_packet', 'label': f'{KIND} buy stable slot', 'actor': CASTER,
         'opcode': OPCODE_BUY_STABLE_SLOT, 'fields': [{'actor_guid': STABLE_MASTER}], 'consumed': False},
        {'action': 'assert', 'label': reads['slot_bought'], 'actor': CASTER, 'metric': METRIC,
         'equals': STABLE_SUCCESS_BUY_SLOT},
        {'action': 'client_packet', 'label': f'{KIND} stable first beast', 'actor': CASTER,
         'opcode': OPCODE_STABLE_PET, 'fields': [{'actor_guid': STABLE_MASTER}], 'consumed': False},
        {'action': 'assert', 'label': reads['first_stabled_count'], 'actor': CASTER, 'metric': 'stabled_pet_count',
         'equals': 1},
        {'action': 'assert', 'label': reads['first_stabled_pet'], 'actor': CASTER, 'metric': 'pet_entry',
         'equals': 0},
        {'action': 'assert', 'label': reads['first_stabled_row'], 'actor': CASTER, 'metric': 'pet_rows',
         'slot': 1, 'equals': 1, 'within_ms': spec.db_wait_ms},
        {'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.tame_spell},
        {'action': 'cast', 'label': f'tame beast {spec.second_entry}', 'actor': CASTER,
         'spell': spec.tame_spell, 'target': SECOND_BEAST},
        {'action': 'assert', 'label': reads['second_tamed'], 'actor': CASTER, 'metric': 'pet_entry',
         'equals': spec.second_entry, 'within_ms': spec.tame_wait_ms},
    ]
    if spec.settle_ms:
        steps.append({'action': 'wait', 'label': f'{KIND} second tame settle', 'ms': spec.settle_ms})
    steps += [
        measurement(reads['pre_pet_entry'], CASTER, 'pet_entry'),
        measurement(reads['pre_stabled_count'], CASTER, 'stabled_pet_count'),
        measurement(reads['pre_aura'], CASTER, 'aura', spell=active_spell),
        {'action': 'client_packet', 'label': f'{KIND} swap without aura', 'actor': CASTER,
         'opcode': OPCODE_STABLE_SWAP_PET, 'fields': [{'actor_guid': CASTER}, {'stabled_pet': 0}], 'consumed': False},
        {'action': 'wait', 'label': f'{KIND} control swap wait', 'ms': spec.swap_wait_ms},
        measurement(reads['control_result'], CASTER, METRIC),
        measurement(reads['control_pet_entry'], CASTER, 'pet_entry'),
        measurement(reads['control_stabled_count'], CASTER, 'stabled_pet_count'),
    ]
    power_steps = ([{'action': 'set_power', 'actor': CASTER, 'power': facts.power_type, 'value': spec.cast_power}]
                   if spec.cast_power is not None else [])
    steps += (power_steps + required_aura_steps(facts) + reagent_steps(records, active_spell)
              + [{'action': 'reset_cooldown', 'actor': CASTER, 'spell': active_spell},
                 {'action': 'cast', 'actor': CASTER, 'spell': active_spell},
                 {'action': 'wait', 'label': f'{KIND} active cast', 'ms': cast_wait_ms},
                 measurement(reads['cast_failure'], CASTER, 'cast_failure', spell=active_spell),
                 measurement(reads['active_aura'], CASTER, 'aura', spell=active_spell)])
    if duration_ms is not None:
        steps.append(measurement(reads['remaining_ms'], CASTER, 'aura_duration_ms', spell=active_spell))
    steps += [
        {'action': 'client_packet', 'label': f'{KIND} swap with aura', 'actor': CASTER,
         'opcode': OPCODE_STABLE_SWAP_PET, 'fields': [{'actor_guid': CASTER}, {'stabled_pet': 0}], 'consumed': False},
        {'action': 'wait', 'label': f'{KIND} active swap wait', 'ms': spec.swap_wait_ms},
        measurement(reads['swap_result'], CASTER, METRIC),
        measurement(reads['swapped_pet_entry'], CASTER, 'pet_entry'),
        measurement(reads['swapped_stabled_count'], CASTER, 'stabled_pet_count'),
    ]
    if spec.check_expiry:
        assert duration_ms is not None
        expiry_wait_ms = max(1000, duration_ms + spec.expiry_margin_ms - cast_margin_ms - spec.swap_wait_ms)
        steps += [
            {'action': 'wait', 'label': f'{KIND} aura expiry', 'ms': expiry_wait_ms},
            measurement(reads['expired_aura'], CASTER, 'aura', spell=active_spell),
            {'action': 'client_packet', 'label': f'{KIND} swap after expiry', 'actor': CASTER,
             'opcode': OPCODE_STABLE_SWAP_PET, 'fields': [{'actor_guid': CASTER}, {'stabled_pet': 0}],
             'consumed': False},
            {'action': 'wait', 'label': f'{KIND} expired swap wait', 'ms': spec.swap_wait_ms},
            measurement(reads['expired_result'], CASTER, METRIC),
            measurement(reads['expired_pet_entry'], CASTER, 'pet_entry'),
        ]
    creatures = [
        {'id': FIRST_BEAST, 'owner': CASTER, 'entry': spec.first_entry, 'level': spec.first_level,
         'health': spec.health, 'distance': spec.distance},
        {'id': SECOND_BEAST, 'owner': CASTER, 'entry': spec.second_entry, 'level': spec.second_level,
         'health': spec.health, 'distance': spec.distance},
        {'id': STABLE_MASTER, 'owner': CASTER, 'entry': spec.stable_master_entry,
         'faction': spec.stable_master_faction, 'distance': spec.distance},
    ]
    duration_text = (f' Remaining aura duration must lie in [{duration_ms - duration_tol}, {high_ms}] ms.'
                     if duration_ms is not None and duration_tol is not None and high_ms is not None else '')
    expiry_text = (f' After {duration_ms} ms + {spec.expiry_margin_ms} ms margin, the aura expires (0) and a '
                   f'self-GUID swap is refused again ({STABLE_ERR_STABLE}) leaving {spec.first_entry} active.'
                   if spec.check_expiry else '')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour spirit stable',
        'contract': (f'Spirit stable proof for {spec.spell} (active spell {active_spell}): {CASTER} tames beast '
                     f'{spec.first_entry}, buys a stable slot and stables it via {STABLE_MASTER} (saved to slot 1), '
                     f'then tames distinct beast {spec.second_entry}. Negative control: without {active_spell} '
                     f'active, CMSG_STABLE_SWAP_PET ({OPCODE_STABLE_SWAP_PET}) with caster GUID is refused '
                     f'(stable_result == {STABLE_ERR_STABLE}, pet_entry stays {spec.second_entry}). Treatment: '
                     f'{CASTER} casts {active_spell}; cast_failure == 0, aura == 1.{duration_text} Self-GUID '
                     f'CMSG_STABLE_SWAP_PET succeeds (stable_result == {STABLE_SUCCESS_UNSTABLE}, pet_entry becomes '
                     f'{spec.first_entry}, stabled_pet_count stays 1).{expiry_text}'),
        'players': [player_fixture(class_file)],
        'creatures': creatures,
        'steps': steps,
    }
    model = {
        'kind': KIND, 'metric': METRIC, 'quote': entry.quote, 'spell': spec.spell, 'active_spell': active_spell,
        'first_entry': spec.first_entry, 'second_entry': spec.second_entry, 'duration_ms': duration_ms,
        'duration_tolerance_ms': duration_tol, 'cast_margin_ms': cast_margin_ms, 'check_expiry': spec.check_expiry,
        'reads': reads,
    }
    expectation = Expectation(mark(spec, '').rstrip(), BEHAVIOUR_METRIC_DELTA, spec.spell, active_spell, None, '1',
                              prose_rule(entry.quote, spec.spell), model)
    total_wait = waited_ms(steps) + sum(step.get('within_ms', 0) for step in steps if step['action'] == 'assert')
    return timed(scenario, total_wait, MAX_ACCELERATED_SCENARIO_MS), [expectation]


def spirit_stable_verdict(base: Verdict, run: Run, model: dict) -> Verdict:
    reads = model['reads']
    val = run.values
    first_entry = model['first_entry']
    second_entry = model['second_entry']

    def require_present(*keys: str) -> str | None:
        return next((reads[key] for key in keys if val.get(reads[key]) is None), None)

    missing = require_present('pre_pet_entry', 'pre_stabled_count', 'pre_aura', 'control_result',
                              'control_pet_entry', 'control_stabled_count', 'cast_failure', 'active_aura',
                              'swap_result', 'swapped_pet_entry', 'swapped_stabled_count')
    if missing is not None:
        return replace(base, status='unmeasured', explanation=missing_measurement(run, missing))
    if val[reads['pre_pet_entry']] != second_entry or val[reads['pre_stabled_count']] != 1 \
            or val[reads['pre_aura']] != 0:
        return replace(base, status='unmeasured', detail={'metric': METRIC},
                       explanation=f'pre-control baseline not clean: pet_entry={val[reads["pre_pet_entry"]]:g} '
                                   f'(expected {second_entry}), stabled={val[reads["pre_stabled_count"]]:g}, '
                                   f'aura={val[reads["pre_aura"]]:g}')
    ctrl_result = val[reads['control_result']]
    ctrl_pet = val[reads['control_pet_entry']]
    ctrl_stabled = val[reads['control_stabled_count']]
    if ctrl_result != STABLE_ERR_STABLE or ctrl_pet != second_entry or ctrl_stabled != 1:
        return replace(base, status='alert', measured=ctrl_result, expected=float(STABLE_ERR_STABLE),
                       detail={'metric': METRIC, 'control_result': ctrl_result, 'control_pet_entry': ctrl_pet,
                               'control_stabled_count': ctrl_stabled},
                       explanation=f'without {model["active_spell"]}, self-GUID swap returned result={ctrl_result:g} '
                                   f'(expected {STABLE_ERR_STABLE}), pet_entry={ctrl_pet:g} (expected {second_entry}), '
                                   f'stabled={ctrl_stabled:g}')
    cast_failure = val[reads['cast_failure']]
    if cast_failure != 0:
        return replace(base, status='alert', measured=0.0, expected=1.0,
                       detail={'metric': METRIC, 'cast_failure': cast_failure},
                       explanation=f'spirit stable cast {model["active_spell"]} failed with '
                                   f'cast_failure={cast_failure:g}')
    active_aura = val[reads['active_aura']]
    if active_aura != 1:
        return replace(base, status='alert', measured=active_aura, expected=1.0,
                       detail={'metric': METRIC, 'active_aura': active_aura},
                       explanation=f'{model["active_spell"]} aura read {active_aura:g} after cast (expected 1)')
    remaining_ms = None
    if model['duration_ms'] is not None:
        missing = require_present('remaining_ms')
        if missing is not None:
            return replace(base, status='unmeasured', explanation=missing_measurement(run, missing))
        remaining_ms = val[reads['remaining_ms']]
        low_ms = model['duration_ms'] - model['duration_tolerance_ms']
        high_ms = min(model['duration_ms'],
                      model['duration_ms'] - model.get('cast_margin_ms', 0) + DURATION_ROUNDING_MS)
        if not low_ms <= remaining_ms <= high_ms:
            return replace(base, status='alert', measured=remaining_ms, expected=float(model['duration_ms']),
                           low=float(low_ms), high=float(high_ms),
                           detail={'metric': METRIC, 'remaining_ms': remaining_ms},
                           explanation=f'{model["active_spell"]} remaining_ms={remaining_ms:g} outside '
                                       f'[{low_ms}, {high_ms}] ms')
    swap_result = val[reads['swap_result']]
    swapped_pet = val[reads['swapped_pet_entry']]
    swapped_stabled = val[reads['swapped_stabled_count']]
    if swap_result != STABLE_SUCCESS_UNSTABLE or swapped_pet != first_entry or swapped_stabled != 1:
        return replace(base, status='alert', measured=swap_result, expected=float(STABLE_SUCCESS_UNSTABLE),
                       detail={'metric': METRIC, 'swap_result': swap_result, 'swapped_pet_entry': swapped_pet,
                               'swapped_stabled_count': swapped_stabled},
                       explanation=f'with {model["active_spell"]}, self-GUID swap returned result={swap_result:g} '
                                   f'(expected {STABLE_SUCCESS_UNSTABLE}), pet_entry={swapped_pet:g} (expected '
                                   f'{first_entry}), stabled={swapped_stabled:g}')
    detail = {'metric': METRIC, 'control_result': ctrl_result, 'swap_result': swap_result,
              'swapped_pet_entry': swapped_pet, 'swapped_stabled_count': swapped_stabled}
    if remaining_ms is not None:
        detail['remaining_ms'] = remaining_ms
    if model['check_expiry']:
        missing = require_present('expired_aura', 'expired_result', 'expired_pet_entry')
        if missing is not None:
            return replace(base, status='unmeasured', explanation=missing_measurement(run, missing))
        exp_aura = val[reads['expired_aura']]
        exp_result = val[reads['expired_result']]
        exp_pet = val[reads['expired_pet_entry']]
        detail.update({'expired_aura': exp_aura, 'expired_result': exp_result, 'expired_pet_entry': exp_pet})
        if exp_aura != 0 or exp_result != STABLE_ERR_STABLE or exp_pet != first_entry:
            return replace(base, status='alert', measured=exp_result, expected=float(STABLE_ERR_STABLE),
                           detail=detail,
                           explanation=f'after {model["duration_ms"]} ms expiry, aura={exp_aura:g} (expected 0), '
                                       f'swap result={exp_result:g} (expected {STABLE_ERR_STABLE}), '
                                       f'pet_entry={exp_pet:g} (expected {first_entry})')
    parts = [f'control swap refused ({STABLE_ERR_STABLE}, kept {second_entry})',
             f'{model["active_spell"]} swapped active pet {second_entry}->{first_entry} ({STABLE_SUCCESS_UNSTABLE})']
    if remaining_ms is not None:
        parts.append(f'remaining {remaining_ms:g} ms')
    if model['check_expiry']:
        parts.append(f'expired and refused again ({STABLE_ERR_STABLE})')
    return replace(base, status='ok', measured=1.0, expected=1.0, low=1.0, high=1.0, detail=detail,
                   explanation='; '.join(parts))


def scenario(class_file: dict, entry: dict) -> tuple[dict, list[Expectation]]:
    return spirit_stable_scenario(class_file, spirit_stable_spec(entry))


def label(entry: dict) -> list[str]:
    return [f"{entry['spell']} {BEHAVIOUR_METRIC_DELTA} {entry.get('label_suffix', KIND)}"]


JUDGES = {BEHAVIOUR_METRIC_DELTA: spirit_stable_verdict}
