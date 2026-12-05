from dataclasses import dataclass
import math
from pathlib import Path
import re

NAME = 'after_trigger_casts'
ORDER = 28
UNITS = ('caster', 'dummy')
ALLY = 'ally'
TARGETS = (*UNITS, ALLY)
ALLY_OPTIONS = ('ally_arm', 'grouped_ally')
MAX_RELOCATE_YD = 20
POSITION_METRICS = frozenset({'distance_2d', 'point_distance_2d', 'nearest_creature_distance', 'moving',
                              'run_speed_rate', 'rooted'})
POSITION_CLAIM = re.compile(r'\brange\b|distance|\byards?\b|\byd\b|position|\bmov(?:e|es|ed|ing|ement)\b|'
                            r'teleport|\bcharge|\bleap|behind|in front|facing', re.IGNORECASE)


@dataclass(frozen=True)
class AfterTriggerCast:
    spell: int
    target: str
    destination_unit: str | None
    delay_ms: int
    in_before: bool = False
    reset_cooldown: bool = True
    relocate_dx: float | None = None
    set_power: tuple[int, int] | None = None
    target_owned_entry: int | None = None


def parse(raw) -> tuple[AfterTriggerCast, ...]:
    if not isinstance(raw, list) or not raw:
        raise ValueError(f'after_trigger_casts is a non-empty list of casts, not {raw!r}')
    casts = []
    for item in raw:
        if not isinstance(item, dict) or not {'spell', 'delay_ms'} <= set(item) \
                or set(item) - {'spell', 'target', 'destination_unit', 'delay_ms', 'in_before', 'reset_cooldown',
                                'relocate_dx', 'set_power', 'target_owned_entry'} \
                or type(item['spell']) is not int or item['spell'] < 1 \
                or type(item['delay_ms']) is not int or item['delay_ms'] < 0 \
                or item.get('target', 'caster') not in TARGETS \
                or item.get('destination_unit', 'caster') not in UNITS \
                or type(item.get('in_before', False)) is not bool \
                or type(item.get('reset_cooldown', True)) is not bool:
            raise ValueError(f'after_trigger_casts item is {{"spell": id, "delay_ms": n, optional "target" of '
                             f'{TARGETS} and "destination_unit" of {UNITS}, optional booleans "in_before" and '
                             f'"reset_cooldown"}}, not {item!r}')
        casts.append(AfterTriggerCast(item['spell'], item.get('target', 'caster'), item.get('destination_unit'),
                                      item['delay_ms'], item.get('in_before', False),
                                      item.get('reset_cooldown', True), relocate_dx(item), set_power(item),
                                      target_owned_entry(item)))
    return tuple(casts)


def target_owned_entry(item: dict) -> int | None:
    if 'target_owned_entry' not in item:
        return None
    raw = item['target_owned_entry']
    if type(raw) is not int or raw < 1 or {'target', 'destination_unit'} & set(item):
        raise ValueError(f'after_trigger_casts target_owned_entry is the entry of a creature the caster owns, without '
                         f'target or destination_unit, not {item!r}')
    return raw


def relocate_dx(item: dict) -> float | None:
    raw = item.get('relocate_dx')
    if raw is None:
        return None
    if isinstance(raw, bool) or not isinstance(raw, (int, float)) or not math.isfinite(raw) \
            or not 0 < abs(raw) <= MAX_RELOCATE_YD:
        raise ValueError(f'after_trigger_casts relocate_dx is a nonzero number of yards of at most '
                         f'{MAX_RELOCATE_YD}, not {raw!r}')
    return float(raw)


def set_power(item: dict) -> tuple[int, int] | None:
    raw = item.get('set_power')
    if raw is None:
        return None
    if not isinstance(raw, dict) or set(raw) != {'power', 'value'} \
            or any(type(raw[key]) is not int or raw[key] < 0 for key in raw):
        raise ValueError(f'after_trigger_casts set_power is {{"power": type, "value": n}}, not {raw!r}')
    return raw['power'], raw['value']


def check(spec, casts):
    if casts is None:
        return
    from behaviours import TARGET
    units = {unit for cast in casts for unit in (cast.target, cast.destination_unit) if unit is not None}
    if TARGET in units and TARGET not in (spec.target, spec.measure_actor, spec.fields.get('target')):
        raise ValueError(f'{spec.spell} after_trigger_casts names the dummy without the dummy in its scenario')
    if ALLY in units and not any(name in dict(spec.options) for name in ALLY_OPTIONS):
        raise ValueError(f'{spec.spell} after_trigger_casts casts at the ally only with {" or ".join(ALLY_OPTIONS)}')
    if any(cast.in_before for cast in casts) and not spec.attack_swings and (not spec.cast_in_before
                                                                             or spec.trigger_only_after):
        raise ValueError(f'{spec.spell} after_trigger_casts repeats a cast in the control phase only when that phase '
                         f'casts the trigger')
    from metric_delta_options.refill_power_after_setup_casts import RESOURCE_CLAIM, RESOURCE_METRICS
    if any(cast.set_power for cast in casts) and (spec.metric in RESOURCE_METRICS or RESOURCE_CLAIM.search(spec.quote)):
        raise ValueError(f'{spec.spell} after_trigger_casts set_power is refused for a claim about mana, cost or a '
                         f'resource: the fixture would feed the measured thing')
    moved = [cast for cast in casts if cast.relocate_dx is not None]
    if moved and (spec.metric in POSITION_METRICS or POSITION_CLAIM.search(spec.quote)):
        raise ValueError(f'{spec.spell} after_trigger_casts relocate_dx is refused for a claim about range, distance, '
                         f'position or movement: the fixture would feed the measured thing')
    if any((cast.relocate_dx is not None or cast.set_power is not None) and not cast.in_before for cast in casts):
        raise ValueError(f'{spec.spell} after_trigger_casts relocate_dx and set_power need in_before: the control '
                         f'phase must make the same cast with the same position and power')
    if abs(sum(cast.relocate_dx for cast in moved)) > MAX_RELOCATE_YD:
        raise ValueError(f'{spec.spell} after_trigger_casts moves the caster more than {MAX_RELOCATE_YD} yd in all, '
                         f'beyond the one relocate step that takes it back')


def cast_label(cast: AfterTriggerCast) -> str:
    return f'after the trigger, cast {cast.spell}'


def after_trigger_steps(spec, casts: tuple[AfterTriggerCast, ...], after: bool) -> list[dict]:
    from profile import CASTER
    steps = []
    for cast in casts:
        if not after and not cast.in_before:
            continue
        step = {'action': 'cast', 'label': cast_label(cast), 'actor': CASTER, 'spell': cast.spell}
        if cast.target_owned_entry is None:
            step['target'] = cast.target
        else:
            step['target_owned_entry'] = cast.target_owned_entry
        if cast.destination_unit is not None:
            step['destination_unit'] = cast.destination_unit
        steps.append({'action': 'wait', 'label': f'before the cast of {cast.spell}', 'ms': cast.delay_ms})
        if cast.relocate_dx is not None:
            steps.append({'action': 'relocate', 'actor': CASTER, 'dx': cast.relocate_dx})
        if cast.set_power is not None:
            steps.append({'action': 'set_power', 'actor': CASTER, 'power': cast.set_power[0],
                          'value': cast.set_power[1]})
        if cast.reset_cooldown:
            steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': cast.spell})
        steps.append(step)
    moved = sum(cast.relocate_dx for cast in casts if cast.relocate_dx is not None and (after or cast.in_before))
    if moved:
        steps.append({'action': 'relocate', 'label': 'back to the trigger position', 'actor': CASTER, 'dx': -moved})
    return steps


def fixtures(class_file: dict, spec, casts: tuple[AfterTriggerCast, ...], scenario: dict):
    from profile import CASTER, DBC_DIR
    from tooltip import Records
    from values import dataset, facts_of, required_aura_steps
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    prep = {}
    for cast in casts:
        facts = facts_of(records, cast.spell)
        power = ([{'action': 'set_power', 'actor': CASTER, 'power': facts.power_type, 'value': spec.cast_power}]
                 if spec.attack_swings and spec.cast_power is not None else [])
        prep[cast_label(cast)] = power + required_aura_steps(facts)
    steps = []
    for step in scenario['steps']:
        if step.get('action') == 'cast' and step.get('label') in prep:
            steps += prep[step['label']]
        steps.append(step)
    scenario['steps'] = steps
    described = '; '.join(f'{cast.spell} at {target_text(cast)}'
                          + (f' with the {cast.destination_unit}\'s position as its destination'
                             if cast.destination_unit else '') + f' {cast.delay_ms} ms after the previous step'
                          + moved_text(cast) for cast in casts)
    trigger_text = (f'{spec.attack_swings} auto-attack swing interval(s)' if spec.attack_swings
                    else f'the cast of {spec.trigger_spell}')
    if not any(cast.in_before or not cast.reset_cooldown for cast in casts):
        scenario['contract'] += (f' In the treatment phase only, after {trigger_text} the caster '
                                 f'casts {described}, each a real cast with its cooldown reset.')
        return
    phases = '; '.join(f'{cast.spell}: ' + ('both phases' if cast.in_before else 'the treatment phase only')
                       + (', its cooldown reset first' if cast.reset_cooldown else ', its cooldown left running')
                       for cast in casts)
    scenario['contract'] += (f' After {trigger_text} the caster casts {described}, each a real '
                             f'cast ({phases}).{returned_text(casts)}')


def target_text(cast: AfterTriggerCast) -> str:
    if cast.target_owned_entry is None:
        return f'the {cast.target}'
    return f'its own creature {cast.target_owned_entry} (the harness target_owned_entry)'


def moved_text(cast: AfterTriggerCast) -> str:
    parts = []
    if cast.relocate_dx is not None:
        parts.append(f'a move of the caster {cast.relocate_dx:+g} yd along x, the harness relocate step')
    if cast.set_power is not None:
        parts.append(f'its power {cast.set_power[0]} set to {cast.set_power[1]}, a precondition fixture')
    return f' (first {" and ".join(parts)})' if parts else ''


def returned_text(casts: tuple[AfterTriggerCast, ...]) -> str:
    moved = sum(cast.relocate_dx for cast in casts if cast.relocate_dx is not None)
    return (f' After the last of these casts the caster is moved {-moved:+g} yd along x, back to where it cast the '
            f'trigger, so both phases cast it from the same place.' if moved else '')
