import math
from dataclasses import dataclass, replace
from pathlib import Path

from behaviours import BEHAVIOUR_METRIC_DELTA, behaviour_entry, prose_rule, waited_ms
from bonus import bonus_band
from hits import timed
from profile import CASTER, DBC_DIR, base_steps, measurement, player_fixture
from tooltip import Records, Unreadable
from values import Expectation, dataset

KIND = 'owned_spawn_pickup'
ORDER = 65

ALLY = 'ally'
METRIC = 'owned_spawn_pickup_consumption'
MEASURES = ('heal', 'speed')
SPELL_EFFECT_SUMMON = 28
SPELL_EFFECT_TRIGGER_SPELL = 64
SPELL_EFFECT_HEAL_PCT = 136
SPELL_AURA_PERIODIC_TRIGGER_SPELL = 23
SPELL_AURA_MOD_INCREASE_SPEED = 31
EFFECTS = range(3)
AXES = ('x', 'y')
STATIONARY_TOLERANCE_YD = 0.01
MINIMUM_MARGIN_YD = 0.25
MAXIMUM_EDGE_OFFSET_YD = 5.0
SPAWN_SETTLE_MS = 50
POLL_MS = 25
POLL_MARGIN_MS = 200
CONTROL_PERIODS = 3
READ_SETTLE_MS = 200
CASTER_BEARING = math.pi
ALLY_BEARING = 0.0
HEAL_TOLERANCE = 1.0
SPEED_TOLERANCE = 0.001
BASE_RUN_SPEED_RATE = 1.0


@dataclass(frozen=True)
class OwnedSpawnPickupSpec:
    spell: int
    name: str
    quote: str
    measure: str
    owner_aura: int
    spawn_spell: int
    entry: int
    periodic_spell: int
    inside_yd: float
    beyond_yd: float
    caster_yd: float
    reach_sum: float
    reach_source: str
    label_suffix: str
    ally_grouped: bool = True


@dataclass(frozen=True)
class PickupChain:
    lifetime_ms: float
    period_ms: float
    trigger_spell: int
    radius: float
    pickup_spell: int
    heal_pct: float
    speed_pct: float
    duration_ms: float


def owned_spawn_pickup_spec(entry: dict) -> OwnedSpawnPickupSpec:
    spec = OwnedSpawnPickupSpec(int(entry['spell']), entry['name'], entry['quote'], entry['measure'],
                                int(entry['owner_aura']), int(entry['spawn_spell']), int(entry['entry']),
                                int(entry['periodic_spell']), float(entry['inside_yd']), float(entry['beyond_yd']),
                                float(entry['caster_yd']), float(entry['reach_sum']), str(entry['reach_source']),
                                entry.get('label_suffix', f'pickup_{entry["measure"]}'),
                                entry.get('ally_grouped', True))
    if type(spec.ally_grouped) is not bool:
        raise ValueError(f'{spec.spell} owned_spawn_pickup ally_grouped is true or false')
    if spec.measure not in MEASURES:
        raise ValueError(f'{spec.spell} owned_spawn_pickup measure is one of {MEASURES}, not {spec.measure!r}')
    if not spec.reach_source or spec.reach_sum <= 0:
        raise ValueError(f'{spec.spell} owned_spawn_pickup states the sum of both combat reaches and its source')
    return spec


def effect_where(records: Records, spell: int, field: str, value: int) -> int:
    found = [effect for effect in EFFECTS if records.field('Spell', spell, f'{field}[{effect}]') == value]
    if len(found) != 1:
        raise ValueError(f'{spell} has {len(found)} effects with {field} {value}, not one')
    return found[0]


def pickup_chain(records: Records, spec: OwnedSpawnPickupSpec) -> PickupChain:
    summon = effect_where(records, spec.spawn_spell, 'Effect', SPELL_EFFECT_SUMMON)
    if records.field('Spell', spec.spawn_spell, f'EffectMiscValue[{summon}]') != spec.entry:
        raise ValueError(f'{spec.spawn_spell} does not summon creature {spec.entry}')
    periodic = effect_where(records, spec.periodic_spell, 'EffectApplyAuraName', SPELL_AURA_PERIODIC_TRIGGER_SPELL)
    trigger_spell = records.field('Spell', spec.periodic_spell, f'EffectTriggerSpell[{periodic}]')
    trigger = effect_where(records, trigger_spell, 'Effect', SPELL_EFFECT_TRIGGER_SPELL)
    pickup_spell = records.field('Spell', trigger_spell, f'EffectTriggerSpell[{trigger}]')
    heal = effect_where(records, pickup_spell, 'Effect', SPELL_EFFECT_HEAL_PCT)
    speed = effect_where(records, pickup_spell, 'EffectApplyAuraName', SPELL_AURA_MOD_INCREASE_SPEED)
    try:
        return PickupChain(records.duration_ms(spec.spawn_spell), records.amplitude_ms(spec.periodic_spell, periodic),
                           trigger_spell, records.radius(trigger_spell, trigger), pickup_spell,
                           float(records.field('Spell', pickup_spell, f'EffectBasePoints[{heal}]') + 1),
                           float(records.field('Spell', pickup_spell, f'EffectBasePoints[{speed}]') + 1),
                           records.duration_ms(pickup_spell))
    except Unreadable as error:
        raise ValueError(f'{spec.spell} owned_spawn_pickup cannot read its pickup chain: {error}') from error


def edge_offset(spec: OwnedSpawnPickupSpec, chain: PickupChain, distance: float) -> float:
    offset = distance - chain.radius - spec.reach_sum
    if not -MAXIMUM_EDGE_OFFSET_YD <= offset <= MAXIMUM_EDGE_OFFSET_YD:
        raise ValueError(f'{spec.spell} owned_spawn_pickup places a unit {distance:g} yd from the creature with an '
                         f'edge offset of {offset:g} yd, outside the harness bounds of {MAXIMUM_EDGE_OFFSET_YD:g}')
    return offset


def validate_layout(spec: OwnedSpawnPickupSpec, chain: PickupChain) -> None:
    if not 0 < spec.inside_yd <= chain.radius - MINIMUM_MARGIN_YD:
        raise ValueError(f'{spec.spell} owned_spawn_pickup places the ally inside the {chain.radius:g} yd pickup '
                         f'radius by at least {MINIMUM_MARGIN_YD:g} yd')
    if min(spec.beyond_yd, spec.caster_yd) < chain.radius + MINIMUM_MARGIN_YD:
        raise ValueError(f'{spec.spell} owned_spawn_pickup keeps the beyond ally and the caster at least '
                         f'{MINIMUM_MARGIN_YD:g} yd beyond the {chain.radius:g} yd pickup radius')


def read_label(spec: OwnedSpawnPickupSpec, read: str) -> str:
    return f'{spec.spell} {spec.label_suffix} {read}'


def poll_count(chain: PickupChain) -> int:
    return math.ceil((chain.period_ms + POLL_MARGIN_MS) / POLL_MS) + 1


def place(spec: OwnedSpawnPickupSpec, chain: PickupChain, actor: str, distance: float, bearing: float) -> dict:
    return {'action': 'relocate', 'actor': actor, 'around_owner': CASTER, 'around_entry': spec.entry,
            'radius': chain.radius, 'edge_offset': edge_offset(spec, chain, distance), 'bearing': bearing}


def distance_steps(spec: OwnedSpawnPickupSpec, moment: str) -> list[dict]:
    return ([measurement(read_label(spec, f'{moment} {unit} distance'), CASTER, 'owned_creature_distance_2d',
                         entry=spec.entry, target=unit) for unit in (CASTER, ALLY)]
            + [measurement(read_label(spec, f'{moment} creature {axis}'), CASTER, f'owned_creature_position_{axis}',
                           entry=spec.entry) for axis in AXES])


def position_steps(spec: OwnedSpawnPickupSpec, moment: str) -> list[dict]:
    return [measurement(read_label(spec, f'{moment} ally {axis}'), ALLY, f'position_{axis}') for axis in AXES]


def owned_spawn_pickup_scenario(class_file: dict, spec: OwnedSpawnPickupSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    chain = pickup_chain(records, spec)
    validate_layout(spec, chain)
    expected = chain.heal_pct if spec.measure == 'heal' else chain.speed_pct
    entry = behaviour_entry(records, spec.spell, spec.name, KIND, spec.quote, expected)
    count = {'entry': spec.entry}
    pickup = {'spell': chain.pickup_spell}
    polls = poll_count(chain)
    steps = (base_steps(class_file)
             + ([{'action': 'group', 'actor': CASTER, 'target': ALLY}] if spec.ally_grouped else [])
             + [{'action': 'learn', 'actor': CASTER, 'spell': spec.owner_aura},
                {'action': 'learn', 'actor': CASTER, 'spell': spec.spawn_spell},
                {'action': 'cast', 'actor': CASTER, 'spell': spec.spawn_spell, 'target': CASTER},
                {'action': 'wait', 'label': f'{KIND} spawn settle', 'ms': SPAWN_SETTLE_MS},
                place(spec, chain, CASTER, spec.caster_yd, CASTER_BEARING),
                place(spec, chain, ALLY, spec.beyond_yd, ALLY_BEARING),
                measurement(read_label(spec, 'spawn count'), CASTER, 'owned_creature_count', **count),
                measurement(read_label(spec, 'control owner aura'), CASTER, 'aura', spell=spec.owner_aura),
                measurement(read_label(spec, 'control speed before'), ALLY, 'run_speed_rate')]
             + distance_steps(spec, 'control start')
             + [{'action': 'wait', 'label': f'{KIND} control window',
                 'ms': int(CONTROL_PERIODS * chain.period_ms + POLL_MARGIN_MS)}]
             + distance_steps(spec, 'control end')
             + [measurement(read_label(spec, 'control count'), CASTER, 'owned_creature_count', **count),
                measurement(read_label(spec, 'control aura'), ALLY, 'aura', **pickup),
                measurement(read_label(spec, 'control heal'), ALLY, 'spell_heal_total', **pickup,
                            caster_entry=spec.entry, target=ALLY),
                measurement(read_label(spec, 'placed at'), CASTER, 'game_time_ms'),
                place(spec, chain, ALLY, spec.inside_yd, ALLY_BEARING)]
             + position_steps(spec, 'treatment start'))
    marks = []
    for index in range(polls):
        marks.append([read_label(spec, f'poll {index} {read}') for read in ('at', 'count', 'duration')])
        steps += [measurement(marks[-1][0], CASTER, 'game_time_ms'),
                  measurement(marks[-1][1], CASTER, 'owned_creature_count', **count),
                  measurement(marks[-1][2], ALLY, 'aura_duration_ms', **pickup),
                  {'action': 'wait', 'label': f'{KIND} pickup poll', 'ms': POLL_MS}]
    steps += [{'action': 'wait', 'label': f'{KIND} read settle', 'ms': READ_SETTLE_MS},
              measurement(read_label(spec, 'treatment aura'), ALLY, 'aura', **pickup),
              measurement(read_label(spec, 'treatment heal'), ALLY, 'spell_heal_total', **pickup,
                          caster_entry=spec.entry, target=ALLY),
              measurement(read_label(spec, 'treatment max health'), ALLY, 'max_health'),
              measurement(read_label(spec, 'treatment speed'), ALLY, 'run_speed_rate'),
              measurement(read_label(spec, 'treatment owner aura'), CASTER, 'aura', spell=spec.owner_aura)]
    waited = waited_ms(steps) - waited_ms(base_steps(class_file))
    if waited >= chain.lifetime_ms:
        raise ValueError(f'{spec.spell} owned_spawn_pickup waits {waited} ms after the spawn, past the creature\'s '
                         f'{chain.lifetime_ms:g} ms lifetime')
    measured_text = (f'the pickup heal ({chain.pickup_spell} SPELL_EFFECT_HEAL_PCT {chain.heal_pct:g}% of the '
                     f'ally\'s maximum health, its spell_heal_total from creature {spec.entry})'
                     if spec.measure == 'heal' else
                     f'the ally\'s run speed rate ({chain.pickup_spell} SPELL_AURA_MOD_INCREASE_SPEED '
                     f'{chain.speed_pct:g}%) and its aura duration ({chain.duration_ms:g} ms, bracketed by the '
                     f'remaining duration at the first poll after the pickup)')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour owned spawn pickup '
                f'{spec.measure}',
        'contract': (f'The caster holds {spec.owner_aura} and casts {spec.spawn_spell}, which summons its owned '
                     f'creature {spec.entry} for {chain.lifetime_ms:g} ms; the creature\'s {spec.periodic_spell} '
                     f'triggers {chain.trigger_spell} every {chain.period_ms:g} ms, a search of '
                     f'{chain.radius:g} yd (SpellRadius.dbc) around it for one grouped, assistable ally that '
                     f'receives {chain.pickup_spell}. An ally player '
                     + ('grouped with the caster' if spec.ally_grouped else
                        'left out of the caster\'s group (the mutant: the script keeps raid members only)')
                     + f' is placed at the '
                     f'creature\'s height {spec.beyond_yd:g} yd from it and the caster {spec.caster_yd:g} yd from it '
                     f'(the harness adds both combat reaches, stated as {spec.reach_sum:g} yd: {spec.reach_source}); '
                     f'over {CONTROL_PERIODS} periods the creature must stay and the ally get nothing. The same '
                     f'ally is then placed {spec.inside_yd:g} yd from it: within {polls} polls every {POLL_MS} ms '
                     f'the creature must be consumed and {chain.pickup_spell} applied to the ally. The 2D '
                     f'distances are read in the control arm, and the inside distance is taken from the ally\'s '
                     f'position after its placement and the creature\'s position read at the end of the control '
                     f'(it must not move), because the pickup can land before a later read; the game time is read '
                     f'just before the inside placement, so a pickup before the first poll is bracketed from the '
                     f'placement; {spec.owner_aura} is '
                     f'read on the caster in both '
                     f'arms. Judged: {measured_text}.'),
        'players': [player_fixture(class_file), {**player_fixture(class_file), 'id': ALLY}],
        'steps': steps}
    model = {'kind': KIND, 'metric': METRIC, 'quote': entry.quote, 'measure': spec.measure,
             'radius': chain.radius, 'heal_pct': chain.heal_pct, 'speed_pct': chain.speed_pct,
             'duration_ms': chain.duration_ms,
             'distances': {moment: {unit: read_label(spec, f'{moment} {unit} distance') for unit in (CASTER, ALLY)}
                           for moment in ('control start', 'control end')},
             'creature': {moment: {axis: read_label(spec, f'{moment} creature {axis}') for axis in AXES}
                          for moment in ('control start', 'control end')},
             'inside': {axis: read_label(spec, f'treatment start ally {axis}') for axis in AXES},
             'reads': {read: read_label(spec, read)
                       for read in ('spawn count', 'control owner aura', 'control speed before', 'control count',
                                    'placed at',
                                    'control aura', 'control heal', 'treatment aura', 'treatment heal',
                                    'treatment max health', 'treatment speed', 'treatment owner aura')},
             'polls': marks}
    displayed = f'{expected:g}'
    expectation = Expectation(f'{spec.spell} {BEHAVIOUR_METRIC_DELTA} {spec.label_suffix}', BEHAVIOUR_METRIC_DELTA,
                              spec.spell, chain.pickup_spell, None, displayed, prose_rule(entry.quote, spec.spell),
                              model)
    return timed(scenario, waited_ms(steps)), [expectation]


def layout_fault(model: dict, values: dict) -> str | None:
    radius = float(model['radius'])
    for moment, units in model['distances'].items():
        for unit, label in units.items():
            if values[label] < radius + MINIMUM_MARGIN_YD:
                return (f'the {unit} stood {values[label]:.2f} yd from the creature at the {moment} read, not '
                        f'{MINIMUM_MARGIN_YD:g} yd beyond the {radius:g} yd radius')
    start, end = ([values[model['creature'][moment][axis]] for axis in AXES] for moment in model['creature'])
    if math.dist(start, end) > STATIONARY_TOLERANCE_YD:
        return f'the creature moved {math.dist(start, end):.3f} yd during the control window'
    inside = math.dist(end, [values[model['inside'][axis]] for axis in AXES])
    if inside > radius - MINIMUM_MARGIN_YD:
        return (f'the ally stood {inside:.2f} yd from the creature after the inside placement, not '
                f'{MINIMUM_MARGIN_YD:g} yd inside the {radius:g} yd radius')
    return None


def pickup_poll(model: dict, values: dict) -> tuple[int, float, float] | str:
    marks = model['polls']
    counts = [values[count] for _, count, _ in marks]
    placed_at = values[model['reads']['placed at']]
    gone = next((index for index, value in enumerate(counts) if value == 0), None)
    if gone is None:
        return 'alert', (f'the creature was not consumed within {len(marks)} polls '
                         f'({values[marks[-1][0]] - placed_at:g} ms) with the ally inside the radius')
    if any(value != 0 for value in counts[gone:]) or any(value != 1 for value in counts[:gone]):
        return 'unmeasured', f'the polled creature count is not one then none: {counts}'
    return gone, placed_at if gone == 0 else values[marks[gone - 1][0]], values[marks[gone][0]]


def owned_spawn_pickup_verdict(base, run, model: dict):
    from compare import missing_measurement
    labels = [*model['reads'].values(), *(label for units in model['distances'].values() for label in units.values()),
              *(label for axes in model['creature'].values() for label in axes.values()), *model['inside'].values(),
              *(label for marks in model['polls'] for label in marks)]
    missing = next((label for label in labels if run.values.get(label) is None), None)
    if missing is not None:
        return replace(base, explanation=missing_measurement(run, missing))
    values = {label: float(run.values[label]) for label in labels}
    read = {name: values[label] for name, label in model['reads'].items()}
    if read['spawn count'] != 1:
        return replace(base, status='unmeasured', explanation=f'{read["spawn count"]:g} creatures after the '
                                                              f'placements, not one')
    if read['control owner aura'] != 1 or read['treatment owner aura'] != 1:
        return replace(base, status='unmeasured', explanation='the caster did not hold the owner aura in both arms')
    fault = layout_fault(model, values)
    if fault is not None:
        return replace(base, status='unmeasured', explanation=f'layout not held: {fault}')
    if read['control aura'] != 0 or read['control heal'] != 0:
        return replace(base, status='alert', explanation=f'the ally beyond the {model["radius"]:g} yd radius picked '
                                                         f'the creature up (aura {read["control aura"]:g}, heal '
                                                         f'{read["control heal"]:g})')
    if read['control count'] != 1:
        return replace(base, status='unmeasured', explanation=f'the creature was gone after the control window '
                                                              f'({read["control count"]:g}) with nobody picking it up')
    poll = pickup_poll(model, values)
    if isinstance(poll[0], str):
        return replace(base, status=poll[0], explanation=poll[1])
    gone, before_at, after_at = poll
    remaining = values[model['polls'][gone][2]]
    if read['treatment aura'] != 1 or remaining <= 0:
        return replace(base, status='alert', explanation='the creature was consumed but the ally holds no pickup aura')
    pickup_text = (f'the ally beyond the {model["radius"]:g} yd radius got nothing and the creature stayed; placed '
                   f'inside, it '
                   f'consumed the creature in ({before_at - read["placed at"]:g}, '
                   f'{after_at - read["placed at"]:g}] ms after the placement')
    if model['measure'] == 'heal':
        return heal_verdict(base, read, model, pickup_text)
    return speed_verdict(base, read, model, pickup_text, remaining, after_at - before_at)


def heal_verdict(base, read: dict, model: dict, pickup_text: str):
    expected = math.floor(read['treatment max health'] * model['heal_pct'] / 100)
    healed = read['treatment heal']
    status = 'ok' if abs(healed - expected) <= HEAL_TOLERANCE else 'alert'
    return replace(base, status=status, measured=healed, expected=expected, low=expected - HEAL_TOLERANCE,
                   high=expected + HEAL_TOLERANCE,
                   explanation=f'{pickup_text}; it was healed {healed:g} against {model["heal_pct"]:g}% of its '
                               f'{read["treatment max health"]:g} maximum health, {expected:g}')


def speed_verdict(base, read: dict, model: dict, pickup_text: str, remaining: float, bracket: float):
    before, after = read['control speed before'], read['treatment speed']
    if abs(before - BASE_RUN_SPEED_RATE) > SPEED_TOLERANCE:
        return replace(base, status='unmeasured', explanation=f'the ally ran at {before:g} before the pickup, not '
                                                              f'{BASE_RUN_SPEED_RATE:g}')
    expected_rate = BASE_RUN_SPEED_RATE + model['speed_pct'] / 100
    duration, band = float(model['duration_ms']), bonus_band(float(model['duration_ms']))
    lowest, highest = remaining, remaining + bracket
    if abs(after - expected_rate) > SPEED_TOLERANCE:
        status, reason = 'alert', f'the run speed rate is {after:g}, not {expected_rate:g}'
    elif lowest >= duration - band and highest <= duration + band:
        status, reason = 'ok', 'the rate matches and the whole bracketed duration lies inside the band'
    elif highest < duration - band or lowest > duration + band:
        status, reason = 'alert', 'the whole bracketed duration lies outside the band'
    else:
        status, reason = 'measured', 'the bracketed duration crosses a band edge'
    return replace(base, status=status, measured=after, expected=expected_rate, low=expected_rate - SPEED_TOLERANCE,
                   high=expected_rate + SPEED_TOLERANCE, detail={'duration_ms': [lowest, highest]},
                   explanation=f'{pickup_text}; its run speed rate went from {before:g} to {after:g} (expected '
                               f'{expected_rate:g}) and the aura lasts {lowest:g} to {highest:g} ms against '
                               f'{duration:g} ms, band {duration - band:g} to {duration + band:g}: {reason}')


def scenario(class_file: dict, entry: dict) -> tuple[dict, list[Expectation]]:
    return owned_spawn_pickup_scenario(class_file, owned_spawn_pickup_spec(entry))


def label(entry: dict) -> list[str]:
    return [f"{entry['spell']} {BEHAVIOUR_METRIC_DELTA} {entry.get('label_suffix', 'pickup_' + entry['measure'])}"]


JUDGES = {BEHAVIOUR_METRIC_DELTA: owned_spawn_pickup_verdict}


METRIC_EVIDENCE = {METRIC: 'event'}
