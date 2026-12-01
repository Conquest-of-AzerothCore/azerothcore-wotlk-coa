from dataclasses import dataclass, replace
import math
from pathlib import Path

from behaviours import BEHAVIOUR_METRIC_DELTA, behaviour_entry, prose_rule, waited_ms
from compare import Run, Verdict, missing_measurement
from hits import creature_fixture, timed
from profile import CASTER, DBC_DIR, base_steps, measurement, player_fixture
from tooltip import Records
from values import GCD_WAIT_MS, TARGET, Expectation, dataset, facts_of, pay_power_steps, required_aura_steps

KIND = 'spawn_placement'
ORDER = 61
COUNT_METRIC = 'owned_creature_summon_count'
CONTROL = 'control'
NO_XP = 'no_xp'
TREATMENT = 'treatment'
CONTROL_UNIT = 'spawn_control'
NO_XP_UNIT = 'spawn_no_xp'
ARM_OFFSET_YD = 12.0
CRITTER_TYPE = 8
CASTER_MARGIN_YD = 3.0
DISTANCE_EPSILON_YD = 1e-3
MAX_COPIES = 16
TRIGGER_TARGETS = (TARGET, CASTER)
CENTRES = (TARGET, CASTER)
FIELDS = frozenset({
    'spell', 'name', 'kind', 'variant', 'label_suffix', 'quote', 'trigger_spell', 'trigger_target', 'talent',
    'learn', 'entry', 'copies', 'radius_spell', 'radius_effect', 'victim', 'kill', 'no_xp_entry', 'dummy_distance',
    'read_ms', 'cast_power', 'weapon_set', 'observe_source', 'centre'})


@dataclass(frozen=True)
class SpawnPlacementSpec:
    spell: int
    name: str
    quote: str
    trigger_spell: int
    trigger_target: str
    talent: int | None
    learn: tuple[int, ...]
    entry: int
    copies: tuple[int, int]
    radius_spell: int | None
    radius_effect: int
    victim: bool
    kill: bool
    no_xp_entry: int | None
    dummy_distance: float
    read_ms: int
    cast_power: int | None
    label_suffix: str
    centre: str = TARGET


def copy_range(value) -> tuple[int, int]:
    if type(value) is int:
        return value, value
    if (isinstance(value, list) and len(value) == 2 and all(type(bound) is int for bound in value)
            and value[0] <= value[1]):
        return value[0], value[1]
    raise ValueError(f'{KIND} copies must be a count or a [low, high] range, not {value!r}')


def spawn_placement_spec(entry: dict) -> SpawnPlacementSpec:
    unknown = set(entry) - FIELDS
    if unknown:
        raise ValueError(f'{entry["spell"]} {KIND} has unknown fields {sorted(unknown)}')
    no_xp = entry.get('no_xp_entry')
    spec = SpawnPlacementSpec(
        int(entry['spell']), entry['name'], entry['quote'], int(entry['trigger_spell']),
        entry.get('trigger_target', TARGET), entry.get('talent'), tuple(entry.get('learn', ())), int(entry['entry']),
        copy_range(entry['copies']), entry.get('radius_spell'), int(entry.get('radius_effect', 0)),
        bool(entry.get('victim', False)), bool(entry.get('kill', False)), None if no_xp is None else int(no_xp),
        float(entry['dummy_distance']), int(entry['read_ms']), entry.get('cast_power'),
        entry.get('label_suffix', 'placement'), entry.get('centre', TARGET))
    if spec.centre not in CENTRES:
        raise ValueError(f'{spec.spell} {KIND} judges the radius around the dummy or the caster, not {spec.centre!r}')
    if spec.centre == CASTER and (spec.radius_spell is None or spec.kill or spec.victim):
        raise ValueError(f'{spec.spell} {KIND} centre caster judges a placement radius around the caster, without '
                         f'kill or victim arms')
    if spec.trigger_target not in TRIGGER_TARGETS:
        raise ValueError(f'{spec.spell} {KIND} casts at the dummy or the caster, not {spec.trigger_target!r}')
    if not 1 <= spec.copies[0] <= spec.copies[1] <= MAX_COPIES:
        raise ValueError(f'{spec.spell} {KIND} needs between 1 and {MAX_COPIES} copies')
    if spec.radius_spell is None and not spec.victim:
        raise ValueError(f'{spec.spell} {KIND} judges a placement radius, a victim, or both')
    if spec.kill and spec.talent is None:
        raise ValueError(f'{spec.spell} {KIND} kill arms need the talent that the kill triggers')
    if spec.no_xp_entry is not None and not spec.kill:
        raise ValueError(f'{spec.spell} {KIND} no_xp_entry is a kill arm')
    if spec.kill and spec.trigger_target != TARGET:
        raise ValueError(f'{spec.spell} {KIND} kills the creature the trigger is cast at')
    if spec.read_ms <= 0:
        raise ValueError(f'{spec.spell} {KIND} reads after a positive wait')
    return spec


def grey_level_of(level: int) -> int:
    if level <= 5:
        return 0
    if level <= 39:
        return level - 5 - level // 10
    if level <= 59:
        return level - 1 - level // 5
    return level - 9


def mark(spec: SpawnPlacementSpec, text: str) -> str:
    return f'{spec.spell} {BEHAVIOUR_METRIC_DELTA} {spec.label_suffix} {text}'


def arm_units(spec: SpawnPlacementSpec) -> dict[str, str]:
    units = {CONTROL: CONTROL_UNIT if spec.kill else TARGET, TREATMENT: TARGET}
    if spec.no_xp_entry is not None:
        units[NO_XP] = NO_XP_UNIT
    return units


def creatures_of(class_file: dict, spec: SpawnPlacementSpec) -> list[dict]:
    dummy = creature_fixture(class_file, spec.dummy_distance)
    creatures = [dummy]
    if spec.kill:
        creatures.append({**{key: value for key, value in dummy.items() if key != 'distance'}, 'id': CONTROL_UNIT,
                          'dx': spec.dummy_distance, 'dy': ARM_OFFSET_YD})
    if spec.no_xp_entry is not None:
        creatures.append({**{key: value for key, value in dummy.items() if key != 'distance'}, 'id': NO_XP_UNIT,
                          'dx': spec.dummy_distance, 'dy': -ARM_OFFSET_YD, 'entry': spec.no_xp_entry})
    return creatures


def spawn_placement_scenario(class_file: dict, spec: SpawnPlacementSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, KIND, spec.quote, float(spec.copies[1]))
    facts = facts_of(records, spec.trigger_spell)
    radius = None if spec.radius_spell is None else records.radius(int(spec.radius_spell), spec.radius_effect)
    if radius is not None:
        if spec.trigger_target != TARGET and spec.centre != CASTER:
            raise ValueError(f'{spec.spell} {KIND} judges a placement only around a dummy the trigger is cast at')
        if spec.copies[0] != spec.copies[1]:
            raise ValueError(f'{spec.spell} {KIND} places an exact count of copies, not a range')
        if spec.dummy_distance <= radius + CASTER_MARGIN_YD:
            raise ValueError(f'{spec.spell} {KIND} needs the dummy beyond {radius:g} + {CASTER_MARGIN_YD:g} yd, so a '
                             f'spawn at the caster falls outside the radius')
    units = arm_units(spec)
    reads: dict[str, str] = {}

    def read(key: str, actor: str, metric: str, **fields) -> dict:
        reads[key] = mark(spec, key)
        return measurement(reads[key], actor, metric, **fields)

    def cast_steps(arm: str) -> list[dict]:
        unit = units[arm]
        steps = [read(f'{arm} spawns before', CASTER, COUNT_METRIC, entry=spec.entry)]
        if arm == CONTROL and spec.talent is None:
            return steps
        if spec.cast_power is not None:
            steps.append({'action': 'set_power', 'actor': CASTER, 'power': facts.power_type,
                          'value': spec.cast_power})
        elif facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
            steps.extend(pay_power_steps(facts.power_type, facts.mana_cost))
        steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.trigger_spell})
        steps += required_aura_steps(facts)
        if spec.kill:
            steps.append({'action': 'set_health', 'actor': unit, 'value': 1})
        steps.append({'action': 'cast', 'actor': CASTER, 'spell': spec.trigger_spell,
                      'target': unit if spec.trigger_target == TARGET else CASTER})
        return steps

    def arm_steps(arm: str) -> list[dict]:
        unit = units[arm]
        steps = cast_steps(arm)
        cast = arm != CONTROL or spec.talent is not None
        steps.append({'action': 'wait', 'label': f'{arm} read', 'ms': facts.cast_time_ms + spec.read_ms})
        if cast:
            steps.append(read(f'{arm} cast failure', CASTER, 'cast_failure', spell=spec.trigger_spell))
        steps.append(read(f'{arm} spawns after', CASTER, COUNT_METRIC, entry=spec.entry))
        if spec.kill:
            steps.append(read(f'{arm} alive', unit, 'alive'))
        if arm == TREATMENT:
            steps.append(read('live', CASTER, 'owned_creature_count', entry=spec.entry))
            if radius is not None:
                for index in range(spec.copies[0]):
                    steps += [read(f'copy {index} x', CASTER, 'owned_creature_copy_x', entry=spec.entry, index=index),
                              read(f'copy {index} y', CASTER, 'owned_creature_copy_y', entry=spec.entry, index=index)]
                centre = CASTER if spec.centre == CASTER else unit
                steps += [read('target x', centre, 'position_x'), read('target y', centre, 'position_y'),
                          read('caster distance', CASTER, 'distance_2d', target=unit)]
            if spec.victim:
                steps.append(read('attacking', CASTER, 'owned_creature_count', entry=spec.entry, target=unit))
        steps.append({'action': 'wait', 'label': f'{arm} global cooldown', 'ms': GCD_WAIT_MS})
        return steps

    steps = base_steps(class_file)
    steps += [{'action': 'learn', 'actor': CASTER, 'spell': spell}
              for spell in dict.fromkeys((*spec.learn, spec.trigger_spell))]
    if spec.kill:
        steps += [read(f'{arm} reward level', CASTER, 'view_level', target=unit) for arm, unit in units.items()
                  if arm != NO_XP]
        if NO_XP in units:
            steps.append(read(f'{NO_XP} creature type', units[NO_XP], 'creature_type'))
    steps += arm_steps(CONTROL)
    if spec.talent is not None:
        steps.append({'action': 'learn', 'actor': CASTER, 'spell': int(spec.talent)})
    if NO_XP in units:
        steps += arm_steps(NO_XP)
    steps += arm_steps(TREATMENT)
    arms = [arm for arm in (CONTROL, NO_XP, TREATMENT) if f'{arm} spawns before' in reads]
    grey_cap = grey_level_of(int(class_file['level']))
    control_text = (f'{spec.trigger_spell} cast at a creature before {spec.talent} is learned'
                    if spec.talent is not None else f'no cast of {spec.trigger_spell}')
    contract = (f'Control: {control_text}; no creature {spec.entry} is summoned. '
                + (f'No-experience arm: {spec.talent} learned, a creature {spec.no_xp_entry} (a critter, no '
                   f'experience) killed by {spec.trigger_spell}: no spawn. ' if NO_XP in units else '')
                + f'Treatment: {spec.trigger_spell} cast at the dummy {spec.dummy_distance:g} yd away'
                + (' to kill it' if spec.kill else '') + f'; {spec.copies[0]}'
                + (f' to {spec.copies[1]}' if spec.copies[1] != spec.copies[0] else '')
                + f' creatures {spec.entry} are summoned and live {spec.read_ms} ms after the cast'
                + (f', each within {radius:g} yd of the {"caster" if spec.centre == CASTER else "dummy"} (SpellRadius '
                   f'of {spec.radius_spell} effect {spec.radius_effect})' if radius is not None else '')
                + (f'; the dummy stands beyond {radius:g} + {CASTER_MARGIN_YD:g} yd, so a spawn at the dummy lies '
                   f'outside the radius' if spec.centre == CASTER else '')
                + (', each attacking the dummy' if spec.victim else '') + '.')
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour spawn placement '
                f'{spec.label_suffix}',
        'contract': contract,
        'players': [player_fixture(class_file)],
        'creatures': creatures_of(class_file, spec),
        'steps': steps}
    model = {'kind': KIND, 'metric': COUNT_METRIC, 'quote': entry.quote, 'copies': list(spec.copies),
             'radius': radius, 'victim': spec.victim, 'kill': spec.kill, 'grey_cap': grey_cap, 'arms': arms,
             'units': units, 'reads': reads}
    if spec.centre == CASTER:
        model['centre'] = CASTER
    expectation = Expectation(mark(spec, '').rstrip(), BEHAVIOUR_METRIC_DELTA, spec.spell, spec.trigger_spell, None,
                              str(spec.copies[0]) if spec.copies[0] == spec.copies[1]
                              else f'{spec.copies[0]}-{spec.copies[1]}',
                              prose_rule(entry.quote, spec.spell), model)
    return timed(scenario, waited_ms(steps)), [expectation]


def finite(value: float | None) -> bool:
    return value is not None and not math.isnan(value)


def spawn_placement_verdict(base: Verdict, run: Run, model: dict) -> Verdict:
    reads = model['reads']
    for key, label in reads.items():
        if run.values.get(label) is None:
            return replace(base, status='unmeasured', explanation=missing_measurement(run, label))
    value = {key: run.values.get(label) for key, label in reads.items()}
    refused = [arm for arm in model['arms'] if value.get(f'{arm} cast failure', 0)]
    if refused:
        return replace(base, status='unmeasured', explanation=f'the {", ".join(refused)} cast was refused')
    if model['kill']:
        alive = [arm for arm in model['arms'] if value.get(f'{arm} alive', 0)]
        if alive:
            return replace(base, status='unmeasured', explanation=f'the {", ".join(alive)} creature survived the cast')
        if NO_XP in model['arms'] and value[f'{NO_XP} creature type'] != CRITTER_TYPE:
            return replace(base, status='unmeasured',
                           explanation=f'the no-experience creature is of type {value[f"{NO_XP} creature type"]:g}, '
                                       f'not a critter ({CRITTER_TYPE})')
        cap = model['grey_cap']
        levels = {arm: value[f'{arm} reward level'] for arm in model['arms'] if arm != NO_XP}
        wrong = [arm for arm, level in levels.items() if level <= cap]
        if wrong:
            return replace(base, status='unmeasured',
                           explanation=f'reward levels {levels} against the grey level {cap}: the '
                                       f'{", ".join(wrong)} creature is on the wrong side of it')
    spawns = {arm: value[f'{arm} spawns after'] - value[f'{arm} spawns before'] for arm in model['arms']}
    detail = {'spawns': spawns}
    contrasts = [arm for arm in model['arms'] if arm != TREATMENT and spawns[arm] != 0]
    if contrasts:
        return replace(base, status='alert', detail=detail,
                       explanation=f'spawns {spawns}: the {", ".join(contrasts)} arm summoned without its cause')
    low, high = model['copies']
    count = spawns[TREATMENT]
    if not low <= count <= high:
        return replace(base, status='alert', measured=count, expected=float(high), low=float(low), high=float(high),
                       detail=detail,
                       explanation=f'the treatment summoned {count:g} creatures against {low} to {high}')
    live = value['live']
    if live != count:
        return replace(base, status='alert', measured=count, detail={**detail, 'live': live},
                       explanation=f'{count:g} creatures summoned but {live:g} alive at the read')
    copies = [(value.get(f'copy {index} x'), value.get(f'copy {index} y')) for index in range(int(count))]
    explanation = [f'no spawn in the {" and ".join(arm for arm in model["arms"] if arm != TREATMENT)} arm',
                   f'{count:g} summoned and alive']
    measured = count
    if model['radius'] is not None:
        radius = float(model['radius'])
        caster = value['caster distance']
        if caster <= radius + CASTER_MARGIN_YD:
            return replace(base, status='unmeasured', detail=detail,
                           explanation=f'the caster stands {caster:g} yd from the dummy, inside the '
                                       f'{radius:g} + {CASTER_MARGIN_YD:g} yd the placement needs')
        if not all(finite(x) and finite(y) for x, y in copies):
            return replace(base, status='unmeasured', detail=detail, explanation='a live copy has no position read')
        distances = [math.hypot(x - value['target x'], y - value['target y']) for x, y in copies]
        detail['distances'] = distances
        measured = max(distances)
        centre = 'caster' if model.get('centre') == CASTER else 'dummy'
        if measured > radius + DISTANCE_EPSILON_YD:
            return replace(base, status='alert', measured=measured, expected=radius, low=0.0, high=radius,
                           detail=detail,
                           explanation=f'a copy stands {measured:g} yd from the {centre}, beyond {radius:g} yd')
        explanation.append(f'each within {radius:g} yd of the {centre} (farthest {measured:g} yd, caster '
                           f'{caster:g} yd from the dummy)' if centre == 'caster' else
                           f'each within {radius:g} yd of the dummy (farthest {measured:g} yd, caster '
                           f'{caster:g} yd away)')
    if model['victim']:
        attacking = value['attacking']
        detail['attacking'] = attacking
        if attacking != live:
            return replace(base, status='alert', measured=attacking, expected=float(live), detail=detail,
                           explanation=f'{attacking:g} of {live:g} live copies attack the dummy')
        explanation.append('every copy attacking the dummy')
    return replace(base, status='ok', measured=measured,
                   expected=model['radius'] if model['radius'] is not None else float(count),
                   low=0.0 if model['radius'] is not None else float(low),
                   high=model['radius'] if model['radius'] is not None else float(high),
                   detail=detail, explanation='; '.join(explanation))


def scenario(class_file: dict, entry: dict) -> tuple[dict, list[Expectation]]:
    return spawn_placement_scenario(class_file, spawn_placement_spec(entry))


def label(entry: dict) -> list[str]:
    return [f"{entry['spell']} {BEHAVIOUR_METRIC_DELTA} {entry.get('label_suffix', 'placement')}"]


JUDGES = {BEHAVIOUR_METRIC_DELTA: spawn_placement_verdict}
