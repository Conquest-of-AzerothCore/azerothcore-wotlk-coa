from dataclasses import dataclass, replace
import math
from pathlib import Path

from behaviours import BEHAVIOUR_METRIC_DELTA, behaviour_entry, prose_rule, reagent_steps, waited_ms
from compare import Run, Verdict, missing_measurement
from hits import MAX_SCENARIO_MS, timed
from profile import CASTER, DBC_DIR, base_steps, measurement, player_fixture
from tooltip import Records
from values import Expectation, dataset, facts_of, required_aura_steps

KIND = 'portal_teleport'
ORDER = 65
METRIC = 'nearby_gameobject_count'
METRIC_EVIDENCE = {METRIC: 'event', 'map_id': 'state', 'position_y': 'state'}
STATE_PROMISES = {'map_id': r'teleport\w*|return\w*'}
MEMBER, OUTSIDER = 'member', 'outsider'
DEFAULT_LOCATION = {'map': 0, 'x': -9458.0, 'y': 42.0, 'z': 55.5}
DEFAULT_DESTINATION_TOLERANCE_YD = 10.0
START_TOLERANCE_YD = 10.0
MIN_SAME_MAP_DISTANCE_YD = 50.0
DEFAULT_TELEPORT_WAIT_MS = 6000
DEFAULT_CAST_MARGIN_MS = 1000
DEFAULT_DURATION_TOLERANCE_MS = 5000
DURATION_ROUNDING_MS = 1000
DEFAULT_EXPIRY_MARGIN_MS = 3000
MIN_WAIT_MS = 100
FIELDS = frozenset({
    'spell', 'name', 'kind', 'variant', 'label_suffix', 'quote', 'portal_entry', 'destination', 'location',
    'destination_tolerance_yd', 'duration_ms', 'duration_tolerance_ms', 'check_expiry', 'expiry_margin_ms',
    'cast_wait_ms', 'teleport_wait_ms', 'cast_power', 'party_only', 'observe_source',
})


@dataclass(frozen=True)
class StartLocation:
    map_id: int
    x: float
    y: float
    z: float

    def as_dict(self) -> dict:
        return {'map': self.map_id, 'x': self.x, 'y': self.y, 'z': self.z}


@dataclass(frozen=True)
class Destination:
    map_id: int
    x: float
    y: float


@dataclass(frozen=True)
class PortalTeleportSpec:
    spell: int
    name: str
    quote: str
    portal_entry: int
    destination: Destination
    location: StartLocation
    destination_tolerance_yd: float = DEFAULT_DESTINATION_TOLERANCE_YD
    duration_ms: int | None = None
    duration_specified: bool = False
    duration_tolerance_ms: int | None = None
    check_expiry: bool = False
    expiry_margin_ms: int = DEFAULT_EXPIRY_MARGIN_MS
    cast_wait_ms: int | None = None
    teleport_wait_ms: int = DEFAULT_TELEPORT_WAIT_MS
    cast_power: int | None = None
    party_only: bool = True
    label_suffix: str = KIND


def positive_int(value, field_name: str, spell: int) -> int:
    if type(value) is not int or value < 1:
        raise ValueError(f'{spell} {KIND} {field_name} must be a positive int, not {value!r}')
    return value


def parse_start_location(raw: dict, spell: int) -> StartLocation:
    if not isinstance(raw, dict) or set(raw) != {'map', 'x', 'y', 'z'}:
        raise ValueError(f'{spell} {KIND} location must have keys map, x, y, z, not {raw!r}')
    map_id = raw['map']
    if type(map_id) is not int or map_id < 0:
        raise ValueError(f'{spell} {KIND} location.map must be a non-negative int, not {map_id!r}')
    coords = []
    for axis in ('x', 'y', 'z'):
        value = raw[axis]
        if type(value) not in (int, float) or not math.isfinite(value):
            raise ValueError(f'{spell} {KIND} location.{axis} must be a finite number, not {value!r}')
        coords.append(float(value))
    return StartLocation(map_id, coords[0], coords[1], coords[2])


def parse_destination(raw: dict, spell: int) -> Destination:
    if not isinstance(raw, dict) or set(raw) != {'map', 'x', 'y'}:
        raise ValueError(f'{spell} {KIND} destination must have keys map, x, y, not {raw!r}')
    map_id = raw['map']
    if type(map_id) is not int or map_id < 0:
        raise ValueError(f'{spell} {KIND} destination.map must be a non-negative int, not {map_id!r}')
    coords = []
    for axis in ('x', 'y'):
        value = raw[axis]
        if type(value) not in (int, float) or not math.isfinite(value):
            raise ValueError(f'{spell} {KIND} destination.{axis} must be a finite number, not {value!r}')
        coords.append(float(value))
    return Destination(map_id, coords[0], coords[1])


def portal_teleport_spec(entry: dict) -> PortalTeleportSpec:
    unknown = set(entry) - FIELDS
    if unknown:
        raise ValueError(f'{entry.get("spell")} {KIND} unknown fields {sorted(unknown)}')
    spell = positive_int(entry['spell'], 'spell', int(entry['spell']) if isinstance(entry.get('spell'), int) else 0)
    portal_entry = positive_int(entry['portal_entry'], 'portal_entry', spell)
    destination = parse_destination(entry['destination'], spell)
    location = parse_start_location(entry.get('location', DEFAULT_LOCATION), spell)
    dest_tol = entry.get('destination_tolerance_yd', DEFAULT_DESTINATION_TOLERANCE_YD)
    if type(dest_tol) not in (int, float) or not math.isfinite(dest_tol) or float(dest_tol) <= 0:
        raise ValueError(f'{spell} {KIND} destination_tolerance_yd must be positive, not {dest_tol!r}')
    dest_tol = float(dest_tol)
    if location.map_id == destination.map_id:
        dist = math.hypot(destination.x - location.x, destination.y - location.y)
        if dist < max(MIN_SAME_MAP_DISTANCE_YD, dest_tol + START_TOLERANCE_YD):
            raise ValueError(f'{spell} {KIND} same-map destination is only {dist:g} yd from start location')
    duration_specified = 'duration_ms' in entry
    duration_ms = entry.get('duration_ms')
    if duration_ms is not None:
        duration_ms = positive_int(duration_ms, 'duration_ms', spell)
    duration_tol = entry.get('duration_tolerance_ms')
    if duration_tol is not None and (type(duration_tol) is not int or duration_tol < 0):
        raise ValueError(f'{spell} {KIND} duration_tolerance_ms must be a non-negative int, not {duration_tol!r}')
    if duration_ms is not None and duration_tol is not None and duration_tol * 10 >= duration_ms:
        raise ValueError(f'{spell} {KIND} duration_tolerance_ms ({duration_tol}) must be strictly below 10% of '
                         f'duration_ms ({duration_ms})')
    check_expiry = entry.get('check_expiry', False)
    if type(check_expiry) is not bool:
        raise ValueError(f'{spell} {KIND} check_expiry must be boolean, not {check_expiry!r}')
    if check_expiry and duration_specified and duration_ms is None:
        raise ValueError(f'{spell} {KIND} check_expiry requires a positive duration_ms')
    expiry_margin_ms = entry.get('expiry_margin_ms', DEFAULT_EXPIRY_MARGIN_MS)
    if type(expiry_margin_ms) is not int or expiry_margin_ms < 500:
        raise ValueError(f'{spell} {KIND} expiry_margin_ms must be an int >= 500, not {expiry_margin_ms!r}')
    cast_wait_ms = entry.get('cast_wait_ms')
    if cast_wait_ms is not None and (type(cast_wait_ms) is not int or cast_wait_ms < MIN_WAIT_MS):
        raise ValueError(f'{spell} {KIND} cast_wait_ms must be an int >= {MIN_WAIT_MS}, not {cast_wait_ms!r}')
    teleport_wait_ms = entry.get('teleport_wait_ms', DEFAULT_TELEPORT_WAIT_MS)
    if type(teleport_wait_ms) is not int or teleport_wait_ms < MIN_WAIT_MS:
        raise ValueError(f'{spell} {KIND} teleport_wait_ms must be an int >= {MIN_WAIT_MS}, not {teleport_wait_ms!r}')
    cast_power = entry.get('cast_power')
    if cast_power is not None and (type(cast_power) is not int or cast_power < 0):
        raise ValueError(f'{spell} {KIND} cast_power must be a non-negative int, not {cast_power!r}')
    party_only = entry.get('party_only', True)
    if type(party_only) is not bool:
        raise ValueError(f'{spell} {KIND} party_only must be boolean, not {party_only!r}')
    label_suffix = entry.get('label_suffix', KIND)
    if not isinstance(label_suffix, str) or not label_suffix.strip() or label_suffix != label_suffix.strip():
        raise ValueError(f'{spell} {KIND} label_suffix must be a non-empty trimmed string, not {label_suffix!r}')
    return PortalTeleportSpec(spell, entry['name'], entry['quote'], portal_entry, destination, location, dest_tol,
                              duration_ms, duration_specified, duration_tol, check_expiry, expiry_margin_ms,
                              cast_wait_ms, teleport_wait_ms, cast_power, party_only, label_suffix)


def mark(spec: PortalTeleportSpec, read: str) -> str:
    return f'{spec.spell} {BEHAVIOUR_METRIC_DELTA} {spec.label_suffix} {read}'


def spell_duration_ms(records: Records, spell: int) -> int | None:
    index = int(records.field('Spell', spell, 'DurationIndex') or 0)
    if not index:
        return None
    duration = int(records.field('SpellDuration', index, 'Duration') or 0)
    return duration if duration > 0 else None


def portal_teleport_scenario(class_file: dict, spec: PortalTeleportSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, KIND, spec.quote, 1.0)
    facts = facts_of(records, spec.spell)
    duration_ms = spec.duration_ms if spec.duration_specified else spell_duration_ms(records, spec.spell)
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
        click_window_ms = cast_margin_ms + (spec.teleport_wait_ms if spec.party_only else 0)
        if duration_ms <= click_window_ms:
            raise ValueError(f'{spec.spell} {KIND} duration_ms ({duration_ms}) must exceed pre-member click window '
                             f'({click_window_ms} ms)')
        high_ms = min(duration_ms, duration_ms - cast_margin_ms + DURATION_ROUNDING_MS)
    reads = {
        'pre_nearby_go': mark(spec, 'pre nearby go'),
        'pre_owned_go': mark(spec, 'pre owned go'),
        'pre_caster_map': mark(spec, 'pre caster map'),
        'pre_caster_x': mark(spec, 'pre caster x'),
        'pre_caster_y': mark(spec, 'pre caster y'),
        'pre_member_map': mark(spec, 'pre member map'),
        'pre_member_x': mark(spec, 'pre member x'),
        'pre_member_y': mark(spec, 'pre member y'),
        'cast_failure': mark(spec, 'cast failure'),
        'nearby_go': mark(spec, 'nearby go'),
        'owned_go': mark(spec, 'owned go'),
        'member_map': mark(spec, 'member map'),
        'member_x': mark(spec, 'member x'),
        'member_y': mark(spec, 'member y'),
        'caster_map': mark(spec, 'caster map'),
        'caster_x': mark(spec, 'caster x'),
        'caster_y': mark(spec, 'caster y'),
    }
    if duration_ms is not None:
        reads['remaining_ms'] = mark(spec, 'remaining ms')
    if spec.party_only:
        reads.update({
            'pre_outsider_map': mark(spec, 'pre outsider map'),
            'pre_outsider_x': mark(spec, 'pre outsider x'),
            'pre_outsider_y': mark(spec, 'pre outsider y'),
            'outsider_map': mark(spec, 'outsider map'),
            'outsider_x': mark(spec, 'outsider x'),
            'outsider_y': mark(spec, 'outsider y'),
        })
    if spec.check_expiry:
        reads['expired_owned_go'] = mark(spec, 'expired owned go')
        reads['expired_nearby_go'] = mark(spec, 'expired nearby go')
    power_steps = ([{'action': 'set_power', 'actor': CASTER, 'power': facts.power_type, 'value': spec.cast_power}]
                   if spec.cast_power is not None else [])
    steps = (base_steps(class_file)
             + [{'action': 'group', 'actor': CASTER, 'target': MEMBER},
                {'action': 'learn', 'actor': CASTER, 'spell': spec.spell},
                measurement(reads['pre_nearby_go'], MEMBER, METRIC, entry=spec.portal_entry),
                measurement(reads['pre_owned_go'], CASTER, 'owned_gameobject_count', entry=spec.portal_entry),
                measurement(reads['pre_caster_map'], CASTER, 'map_id'),
                measurement(reads['pre_caster_x'], CASTER, 'position_x'),
                measurement(reads['pre_caster_y'], CASTER, 'position_y'),
                measurement(reads['pre_member_map'], MEMBER, 'map_id'),
                measurement(reads['pre_member_x'], MEMBER, 'position_x'),
                measurement(reads['pre_member_y'], MEMBER, 'position_y')])
    if spec.party_only:
        steps += [measurement(reads['pre_outsider_map'], OUTSIDER, 'map_id'),
                  measurement(reads['pre_outsider_x'], OUTSIDER, 'position_x'),
                  measurement(reads['pre_outsider_y'], OUTSIDER, 'position_y')]
    steps += (power_steps + required_aura_steps(facts) + reagent_steps(records, spec.spell)
              + [{'action': 'cast', 'actor': CASTER, 'spell': spec.spell},
                 {'action': 'wait', 'label': f'{KIND} portal cast', 'ms': cast_wait_ms},
                 measurement(reads['cast_failure'], CASTER, 'cast_failure', spell=spec.spell),
                 measurement(reads['nearby_go'], MEMBER, METRIC, entry=spec.portal_entry),
                 measurement(reads['owned_go'], CASTER, 'owned_gameobject_count', entry=spec.portal_entry)])
    if duration_ms is not None:
        steps.append(measurement(reads['remaining_ms'], CASTER, 'gameobject_remaining_ms', entry=spec.portal_entry))
    elapsed_after_spawn = 0
    if spec.party_only:
        steps += [{'action': 'use_nearby_gameobject', 'actor': OUTSIDER, 'entry': spec.portal_entry, 'owner': CASTER},
                  {'action': 'wait', 'label': f'{KIND} outsider refusal', 'ms': spec.teleport_wait_ms},
                  measurement(reads['outsider_map'], OUTSIDER, 'map_id'),
                  measurement(reads['outsider_x'], OUTSIDER, 'position_x'),
                  measurement(reads['outsider_y'], OUTSIDER, 'position_y')]
        elapsed_after_spawn += spec.teleport_wait_ms
    steps += [{'action': 'use_nearby_gameobject', 'actor': MEMBER, 'entry': spec.portal_entry, 'owner': CASTER},
              {'action': 'wait', 'label': f'{KIND} member transfer', 'ms': spec.teleport_wait_ms},
              measurement(reads['member_map'], MEMBER, 'map_id'),
              measurement(reads['member_x'], MEMBER, 'position_x'),
              measurement(reads['member_y'], MEMBER, 'position_y'),
              measurement(reads['caster_map'], CASTER, 'map_id'),
              measurement(reads['caster_x'], CASTER, 'position_x'),
              measurement(reads['caster_y'], CASTER, 'position_y')]
    elapsed_after_spawn += spec.teleport_wait_ms
    if spec.check_expiry:
        assert duration_ms is not None
        expiry_wait_ms = max(1000, duration_ms + spec.expiry_margin_ms - elapsed_after_spawn)
        steps += [{'action': 'wait', 'label': f'{KIND} portal expiry', 'ms': expiry_wait_ms},
                  measurement(reads['expired_owned_go'], CASTER, 'owned_gameobject_count', entry=spec.portal_entry),
                  measurement(reads['expired_nearby_go'], CASTER, METRIC, entry=spec.portal_entry)]
    players = [player_fixture(class_file), {**player_fixture(class_file), 'id': MEMBER}]
    if spec.party_only:
        players.append({**player_fixture(class_file), 'id': OUTSIDER})
    outsider_text = (f' Ungrouped {OUTSIDER} tries portal {spec.portal_entry} first and must remain at the start '
                     f'location.' if spec.party_only else '')
    duration_text = (f' Remaining lifetime (gameobject_remaining_ms) must lie in '
                     f'[{duration_ms - duration_tol}, {high_ms}] ms.'
                     if duration_ms is not None and duration_tol is not None and high_ms is not None else '')
    expiry_text = (f' After {duration_ms} ms + {spec.expiry_margin_ms} ms margin, the portal must despawn to 0.'
                   if spec.check_expiry else '')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour portal teleport',
        'location': spec.location.as_dict(),
        'contract': (f'Portal teleport proof for {spec.spell} (gameobject {spec.portal_entry}): {CASTER} and grouped '
                     f'{MEMBER}' + (f' plus ungrouped {OUTSIDER}' if spec.party_only else '')
                     + f' start at {spec.location.as_dict()}. Pre-cast controls verify 0 portal objects and start '
                     f'positions. {CASTER} casts {spec.spell} (wait {cast_wait_ms} ms); cast_failure == 0, '
                     f'nearby_gameobject_count == 1, owned_gameobject_count == 1.{duration_text}{outsider_text} '
                     f'Grouped {MEMBER} clicks portal {spec.portal_entry} and must arrive at map '
                     f'{spec.destination.map_id} ({spec.destination.x:g}, {spec.destination.y:g}) within '
                     f'{spec.destination_tolerance_yd:g} yd while {CASTER} remains at the start location '
                     f'{spec.location.as_dict()}.{expiry_text}'),
        'players': players,
        'steps': steps,
    }
    model = {
        'kind': KIND, 'metric': METRIC, 'quote': entry.quote, 'spell': spec.spell, 'portal_entry': spec.portal_entry,
        'location': spec.location.as_dict(),
        'destination': {'map': spec.destination.map_id, 'x': spec.destination.x, 'y': spec.destination.y},
        'destination_tolerance_yd': spec.destination_tolerance_yd, 'duration_ms': duration_ms,
        'duration_tolerance_ms': duration_tol, 'cast_margin_ms': cast_margin_ms, 'check_expiry': spec.check_expiry,
        'party_only': spec.party_only, 'reads': reads,
    }
    expectation = Expectation(mark(spec, '').rstrip(), BEHAVIOUR_METRIC_DELTA, spec.spell, spec.spell, None, '1',
                              prose_rule(entry.quote, spec.spell), model)
    return timed(scenario, waited_ms(steps), MAX_SCENARIO_MS), [expectation]


def near_point(x: float, y: float, target_x: float, target_y: float, tolerance: float) -> tuple[bool, float]:
    dist = math.hypot(x - target_x, y - target_y)
    return dist <= tolerance, dist


def portal_teleport_verdict(base: Verdict, run: Run, model: dict) -> Verdict:
    reads = model['reads']
    val = run.values
    start = model['location']
    dest = model['destination']
    dest_tol = float(model['destination_tolerance_yd'])

    def require_present(*keys: str) -> str | None:
        return next((reads[key] for key in keys if val.get(reads[key]) is None), None)

    pre_keys = ['pre_nearby_go', 'pre_owned_go', 'pre_caster_map', 'pre_caster_x', 'pre_caster_y',
                'pre_member_map', 'pre_member_x', 'pre_member_y']
    if model['party_only']:
        pre_keys += ['pre_outsider_map', 'pre_outsider_x', 'pre_outsider_y']
    missing = require_present(*pre_keys, 'cast_failure', 'nearby_go', 'owned_go')
    if missing is not None:
        return replace(base, status='unmeasured', explanation=missing_measurement(run, missing))
    if val[reads['pre_nearby_go']] != 0 or val[reads['pre_owned_go']] != 0:
        return replace(base, status='unmeasured', detail={'metric': METRIC},
                       explanation=f'pre-cast portal baseline not clean: nearby={val[reads["pre_nearby_go"]]:g}, '
                                   f'owned={val[reads["pre_owned_go"]]:g}')
    caster_at_start, caster_start_d = near_point(val[reads['pre_caster_x']], val[reads['pre_caster_y']],
                                                 start['x'], start['y'], START_TOLERANCE_YD)
    member_at_start, member_start_d = near_point(val[reads['pre_member_x']], val[reads['pre_member_y']],
                                                 start['x'], start['y'], START_TOLERANCE_YD)
    if val[reads['pre_caster_map']] != start['map'] or not caster_at_start \
            or val[reads['pre_member_map']] != start['map'] or not member_at_start:
        return replace(base, status='unmeasured', detail={'metric': METRIC},
                       explanation=f'start position baseline off: caster map={val[reads["pre_caster_map"]]:g} '
                                   f'(dist={caster_start_d:.1f} yd), member map={val[reads["pre_member_map"]]:g} '
                                   f'(dist={member_start_d:.1f} yd)')
    if model['party_only']:
        outsider_at_start, outsider_start_d = near_point(val[reads['pre_outsider_x']], val[reads['pre_outsider_y']],
                                                         start['x'], start['y'], START_TOLERANCE_YD)
        if val[reads['pre_outsider_map']] != start['map'] or not outsider_at_start:
            return replace(base, status='unmeasured', detail={'metric': METRIC},
                           explanation=f'outsider start baseline off: map={val[reads["pre_outsider_map"]]:g}, '
                                       f'dist={outsider_start_d:.1f} yd')
    cast_failure = val[reads['cast_failure']]
    if cast_failure != 0:
        return replace(base, status='alert', measured=0.0, expected=1.0,
                       detail={'metric': METRIC, 'cast_failure': cast_failure},
                       explanation=f'portal cast {model["spell"]} failed with cast_failure={cast_failure:g}')
    nearby_go, owned_go = val[reads['nearby_go']], val[reads['owned_go']]
    if nearby_go != 1 or owned_go != 1:
        return replace(base, status='alert', measured=nearby_go, expected=1.0,
                       detail={'metric': METRIC, 'nearby_go': nearby_go, 'owned_go': owned_go},
                       explanation=f'{model["spell"]} placed nearby={nearby_go:g}, owned={owned_go:g} of portal '
                                   f'{model["portal_entry"]}, expected 1 and 1')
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
                           explanation=f'portal {model["portal_entry"]} remaining_ms={remaining_ms:g} outside '
                                       f'[{low_ms}, {high_ms}] ms')
    if model['party_only']:
        missing = require_present('outsider_map', 'outsider_x', 'outsider_y')
        if missing is not None:
            return replace(base, status='unmeasured', explanation=missing_measurement(run, missing))
        outsider_kept, outsider_dist = near_point(val[reads['outsider_x']], val[reads['outsider_y']],
                                                  start['x'], start['y'], START_TOLERANCE_YD)
        if val[reads['outsider_map']] != start['map'] or not outsider_kept:
            return replace(base, status='alert', measured=0.0, expected=1.0,
                           detail={'metric': METRIC, 'outsider_map': val[reads['outsider_map']],
                                   'outsider_dist': outsider_dist},
                           explanation=f'ungrouped {OUTSIDER} was wrongly moved by portal {model["portal_entry"]} '
                                       f'(map={val[reads["outsider_map"]]:g}, dist={outsider_dist:.1f} yd from start)')
    missing = require_present('member_map', 'member_x', 'member_y', 'caster_map', 'caster_x', 'caster_y')
    if missing is not None:
        return replace(base, status='unmeasured', explanation=missing_measurement(run, missing))
    member_map = val[reads['member_map']]
    member_x, member_y = val[reads['member_x']], val[reads['member_y']]
    arrived, dest_dist = near_point(member_x, member_y, dest['x'], dest['y'], dest_tol)
    if member_map != dest['map'] or not arrived:
        return replace(base, status='alert', measured=0.0, expected=1.0,
                       detail={'metric': METRIC, 'member_map': member_map, 'member_x': member_x, 'member_y': member_y,
                               'dest_dist': dest_dist},
                       explanation=f'grouped {MEMBER} ended at map {member_map:g} ({member_x:.1f}, {member_y:.1f}), '
                                   f'{dest_dist:.1f} yd from expected map {dest["map"]} '
                                   f'({dest["x"]:g}, {dest["y"]:g}) (tolerance {dest_tol:g} yd)')
    caster_kept, caster_dist = near_point(val[reads['caster_x']], val[reads['caster_y']],
                                          start['x'], start['y'], START_TOLERANCE_YD)
    if val[reads['caster_map']] != start['map'] or not caster_kept:
        return replace(base, status='alert', measured=0.0, expected=1.0,
                       detail={'metric': METRIC, 'caster_map': val[reads['caster_map']],
                               'caster_dist': caster_dist},
                       explanation=f'{CASTER} left start location (map={val[reads["caster_map"]]:g}, '
                                   f'dist={caster_dist:.1f} yd from start)')
    detail = {'metric': METRIC, 'nearby_go': nearby_go, 'owned_go': owned_go, 'member_map': member_map,
              'member_x': member_x, 'member_y': member_y, 'dest_dist': dest_dist}
    if remaining_ms is not None:
        detail['remaining_ms'] = remaining_ms
    if model['check_expiry']:
        missing = require_present('expired_owned_go', 'expired_nearby_go')
        if missing is not None:
            return replace(base, status='unmeasured', explanation=missing_measurement(run, missing))
        exp_owned, exp_nearby = val[reads['expired_owned_go']], val[reads['expired_nearby_go']]
        detail.update({'expired_owned_go': exp_owned, 'expired_nearby_go': exp_nearby})
        if exp_owned != 0 or exp_nearby != 0:
            return replace(base, status='alert', measured=exp_owned, expected=0.0, detail=detail,
                           explanation=f'portal {model["portal_entry"]} still present after {model["duration_ms"]} ms '
                                       f'(owned={exp_owned:g}, nearby={exp_nearby:g})')
    parts = [f'portal {model["portal_entry"]} placed (0->1)']
    if remaining_ms is not None:
        parts.append(f'remaining {remaining_ms:g} ms')
    if model['party_only']:
        parts.append(f'ungrouped {OUTSIDER} refused')
    parts.append(f'grouped {MEMBER} arrived at map {dest["map"]} ({member_x:.1f}, {member_y:.1f}, '
                 f'{dest_dist:.1f} yd off)')
    if model['check_expiry']:
        parts.append('despawned after duration')
    return replace(base, status='ok', measured=1.0, expected=1.0, low=1.0, high=1.0, detail=detail,
                   explanation='; '.join(parts))


def scenario(class_file: dict, entry: dict) -> tuple[dict, list[Expectation]]:
    return portal_teleport_scenario(class_file, portal_teleport_spec(entry))


def label(entry: dict) -> list[str]:
    return [f"{entry['spell']} {BEHAVIOUR_METRIC_DELTA} {entry.get('label_suffix', KIND)}"]


JUDGES = {BEHAVIOUR_METRIC_DELTA: portal_teleport_verdict}
