import math
from dataclasses import dataclass, replace
from pathlib import Path

from behaviours import BEHAVIOUR_METRIC_DELTA, behaviour_entry, prose_rule, waited_ms
from compare import Run, Verdict, missing_measurement
from hits import timed
from profile import CASTER, DBC_DIR, base_steps, measurement, player_fixture
from tooltip import Records
from values import Expectation, GCD_WAIT_MS, dataset, facts_of, required_aura_steps

KIND = 'spawn_front'
ORDER = 69
METRIC = 'spawn_front_bearing'
FRONT_ARC_DEG = 180.0
RELOCATE_RADIUS_YD = 20.0
MARKS = ('control count', 'count', 'origin x', 'origin y', 'origin o', 'spawn x', 'spawn y')


@dataclass(frozen=True)
class SpawnFrontSpec:
    spell: int
    name: str
    quote: str
    trigger_spell: int
    entry: int
    min_distance: float
    read_ms: int
    cast_power: int | None = None
    label_suffix: str = 'front'


def spawn_front_spec(entry: dict) -> SpawnFrontSpec:
    allowed = {'spell', 'name', 'quote', 'kind', 'variant', 'label_suffix', 'trigger_spell', 'entry', 'min_distance',
               'read_ms', 'cast_power', 'observe_source'}
    if set(entry) - allowed:
        raise ValueError(f'{entry["spell"]} {KIND} has unknown fields {sorted(set(entry) - allowed)}')
    spec = SpawnFrontSpec(int(entry['spell']), entry['name'], entry['quote'], int(entry['trigger_spell']),
                          int(entry['entry']), float(entry['min_distance']), int(entry['read_ms']),
                          entry.get('cast_power'), entry.get('label_suffix', 'front'))
    if spec.min_distance <= 0 or spec.read_ms < 1:
        raise ValueError(f'{spec.spell} {KIND} needs a positive min_distance and read_ms')
    return spec


def front_mark(spec: SpawnFrontSpec, mark: str) -> str:
    return f'{spec.spell} {BEHAVIOUR_METRIC_DELTA} {spec.label_suffix} {mark}'


def spawn_front_scenario(class_file: dict, spec: SpawnFrontSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, KIND, spec.quote, FRONT_ARC_DEG / 2)
    facts = facts_of(records, spec.trigger_spell)
    power = spec.cast_power if spec.cast_power is not None else facts.mana_cost
    powered = [{'action': 'set_power', 'actor': CASTER, 'power': facts.power_type, 'value': power}] if power else []
    count = {'entry': spec.entry}
    steps = (base_steps(class_file)
             + [{'action': 'learn', 'actor': CASTER, 'spell': spec.trigger_spell},
                measurement(front_mark(spec, 'control count'), CASTER, 'nearby_creature_count', **count),
                measurement(front_mark(spec, 'origin x'), CASTER, 'position_x'),
                measurement(front_mark(spec, 'origin y'), CASTER, 'position_y'),
                measurement(front_mark(spec, 'origin o'), CASTER, 'position_o')]
             + powered
             + required_aura_steps(facts)
             + [{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.trigger_spell},
                {'action': 'cast', 'actor': CASTER, 'spell': spec.trigger_spell, 'target': CASTER},
                {'action': 'wait', 'label': 'spawn', 'ms': max(spec.read_ms, GCD_WAIT_MS)},
                measurement(front_mark(spec, 'count'), CASTER, 'nearby_creature_count', **count),
                {'action': 'relocate_to_creature', 'actor': CASTER, 'entry': spec.entry,
                 'radius': RELOCATE_RADIUS_YD},
                measurement(front_mark(spec, 'spawn x'), CASTER, 'position_x'),
                measurement(front_mark(spec, 'spawn y'), CASTER, 'position_y')])
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour spawn front {spec.label_suffix}',
        'contract': (f'No creature {spec.entry} lives within 60 yd before the cast (control). The caster reads its '
                     f'position and facing, casts {spec.trigger_spell} at itself (its CasterAuraSpell set first, as '
                     f'for any cast), reads exactly one live creature '
                     f'{spec.entry}, then is moved onto it (relocate_to_creature) and reads its position again: the '
                     f'creature must stand at least {spec.min_distance:g} yd from the casting spot within '
                     f'{FRONT_ARC_DEG / 2:g} degrees of the caster\'s facing.'),
        'players': [player_fixture(class_file)],
        'creatures': [],
        'steps': steps}
    model = {'kind': KIND, 'metric': METRIC, 'quote': entry.quote, 'min_distance': spec.min_distance,
             'half_arc_deg': FRONT_ARC_DEG / 2, 'reads': {mark: front_mark(spec, mark) for mark in MARKS}}
    expectation = Expectation(front_mark(spec, '').rstrip(), BEHAVIOUR_METRIC_DELTA, spec.spell, spec.trigger_spell,
                              None, f'within {FRONT_ARC_DEG / 2:g} degrees', prose_rule(entry.quote, spec.spell), model)
    return timed(scenario, waited_ms(steps)), [expectation]


def bearing_deg(dx: float, dy: float, facing: float) -> float:
    angle = math.atan2(dy, dx) - facing
    return math.degrees(math.atan2(math.sin(angle), math.cos(angle)))


def spawn_front_verdict(base: Verdict, run: Run, model: dict) -> Verdict:
    reads = model['reads']
    values = {mark: run.values.get(label) for mark, label in reads.items()}
    for mark in MARKS:
        if values[mark] is None or values[mark] != values[mark]:
            return replace(base, explanation=missing_measurement(run, reads[mark]))
    if values['control count'] != 0:
        return replace(base, status='alert', explanation=f'{values["control count"]:g} creatures lived before the cast')
    if values['count'] != 1:
        status = 'unmeasured' if values['count'] == 0 else 'alert'
        return replace(base, status=status, explanation=f'{values["count"]:g} creatures after the cast, not one')
    dx, dy = values['spawn x'] - values['origin x'], values['spawn y'] - values['origin y']
    distance = math.hypot(dx, dy)
    bearing = bearing_deg(dx, dy, values['origin o'])
    half = float(model['half_arc_deg'])
    status = 'ok' if distance >= float(model['min_distance']) and abs(bearing) < half else 'alert'
    return replace(base, status=status, measured=abs(bearing), expected=0.0, low=0.0, high=half,
                   detail={'distance_yd': distance, 'bearing_deg': bearing},
                   explanation=f'no creature before the cast; after it one creature {distance:.3f} yd from the casting '
                               f'spot at {bearing:.2f} degrees from the facing (front: under {half:g} degrees and at '
                               f'least {float(model["min_distance"]):g} yd): {status}')


def scenario(class_file: dict, entry: dict) -> tuple[dict, list[Expectation]]:
    return spawn_front_scenario(class_file, spawn_front_spec(entry))


def label(entry: dict) -> list[str]:
    return [f"{entry['spell']} behaviour_metric_delta {entry.get('label_suffix', 'front')}"]


JUDGES = {BEHAVIOUR_METRIC_DELTA: spawn_front_verdict}
METRIC_EVIDENCE = {METRIC: 'event'}
