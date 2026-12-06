from dataclasses import dataclass
import math
from pathlib import Path
import re

NAME = 'after_trigger_casts'
ORDER = 28
UNITS = ('caster', 'dummy')
ALLY = 'ally'
FURTHER_ALLIES = tuple(f'ally{index}' for index in range(2, 17))
TARGETS = (*UNITS, ALLY, *FURTHER_ALLIES)
ALLY_OPTIONS = ('ally_arm', 'grouped_ally')
PET_OPTIONS = ('summoned_pet', 'tamed_pet')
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
    pet: bool = False
    in_pet_window: bool = False
    charm: bool = False


def parse(raw) -> tuple[AfterTriggerCast, ...]:
    if not isinstance(raw, list) or not raw:
        raise ValueError(f'after_trigger_casts is a non-empty list of casts, not {raw!r}')
    casts = []
    for item in raw:
        if not isinstance(item, dict) or not {'spell', 'delay_ms'} <= set(item) \
                or set(item) - {'spell', 'target', 'destination_unit', 'delay_ms', 'in_before', 'reset_cooldown',
                                'relocate_dx', 'set_power', 'target_owned_entry', 'pet', 'in_pet_window', 'charm'} \
                or type(item['spell']) is not int or item['spell'] < 1 \
                or type(item['delay_ms']) is not int or item['delay_ms'] < 0 \
                or item.get('target', 'caster') not in TARGETS \
                or item.get('destination_unit', 'caster') not in UNITS \
                or type(item.get('in_before', False)) is not bool \
                or type(item.get('reset_cooldown', True)) is not bool \
                or type(item.get('pet', False)) is not bool or type(item.get('in_pet_window', False)) is not bool \
                or type(item.get('charm', False)) is not bool:
            raise ValueError(f'after_trigger_casts item is {{"spell": id, "delay_ms": n, optional "target" of '
                             f'{TARGETS} and "destination_unit" of {UNITS}, optional booleans "in_before", '
                             f'"reset_cooldown", "pet", "in_pet_window" and "charm"}}, not {item!r}')
        pet = pet_cast(item)
        charm = charm_cast(item)
        casts.append(AfterTriggerCast(item['spell'], item.get('target', 'caster'), item.get('destination_unit'),
                                      item['delay_ms'], item.get('in_before', False),
                                      item.get('reset_cooldown', not (pet or charm)), relocate_dx(item),
                                      set_power(item), target_owned_entry(item), pet, in_pet_window(item), charm))
    return tuple(casts)


def pet_cast(item: dict) -> bool:
    if not item.get('pet', False):
        return False
    if item.get('target') != 'dummy' or set(item) & {'destination_unit', 'reset_cooldown', 'relocate_dx',
                                                     'set_power', 'target_owned_entry'}:
        raise ValueError(f'after_trigger_casts pet is a cast by the pet at the dummy, with target "dummy" and '
                         f'without destination_unit, reset_cooldown, relocate_dx, set_power or target_owned_entry, '
                         f'not {item!r}')
    return True


def charm_cast(item: dict) -> bool:
    if not item.get('charm', False):
        return False
    if set(item) - {'spell', 'delay_ms', 'charm', 'in_before'}:
        raise ValueError(f'after_trigger_casts charm is a cast by the caster\'s charmed unit at itself, with only '
                         f'spell, delay_ms and in_before, not {item!r}')
    return True


def in_pet_window(item: dict) -> bool:
    if not item.get('in_pet_window', False):
        return False
    if set(item) & {'relocate_dx', 'set_power'}:
        raise ValueError(f'after_trigger_casts in_pet_window casts inside the pet attack window without relocate_dx '
                         f'or set_power, not {item!r}')
    return True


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
    further = sorted(units & set(FURTHER_ALLIES))
    arm = dict(spec.options).get('ally_arm') if further else None
    if further and (arm is None or set(further) - set(arm.ally_ids)):
        raise ValueError(f'{spec.spell} after_trigger_casts casts at {further}, which are only allies of its ally_arm')
    if any(cast.pet for cast in casts) and not any(dict(spec.options).get(name) is not None for name in PET_OPTIONS):
        raise ValueError(f'{spec.spell} after_trigger_casts pet casts need {" or ".join(PET_OPTIONS)}')
    window = [cast for cast in casts if cast.in_pet_window]
    if window:
        pet = dict(spec.options).get('summoned_pet')
        if pet is None or pet.pet_attack_ms is None:
            raise ValueError(f'{spec.spell} after_trigger_casts in_pet_window needs summoned_pet with pet_attack_ms')
        if any(cast.in_before for cast in window) and not pet.pet_attack_in_before:
            raise ValueError(f'{spec.spell} after_trigger_casts in_pet_window with in_before needs '
                             f'pet_attack_in_before, so the control phase has the same window')
        if sum(cast.delay_ms for cast in window) >= pet.pet_attack_ms:
            raise ValueError(f'{spec.spell} after_trigger_casts in_pet_window delays add up to the '
                             f'{pet.pet_attack_ms} ms pet attack window or more')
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


def cast_steps(cast: AfterTriggerCast) -> list[dict]:
    from profile import CASTER
    if cast.charm:
        return [{'action': 'wait', 'label': f'before the cast of {cast.spell}', 'ms': cast.delay_ms},
                {'action': 'cast_charm', 'label': cast_label(cast), 'actor': CASTER, 'spell': cast.spell}]
    if cast.pet:
        return [{'action': 'wait', 'label': f'before the cast of {cast.spell}', 'ms': cast.delay_ms},
                {'action': 'cast_charm', 'label': cast_label(cast), 'actor': CASTER, 'spell': cast.spell,
                 'pet': True, 'target': cast.target}]
    steps = [{'action': 'wait', 'label': f'before the cast of {cast.spell}', 'ms': cast.delay_ms}]
    if cast.reset_cooldown:
        steps.append({'action': 'reset_cooldown', 'actor': CASTER, 'spell': cast.spell})
    step = {'action': 'cast', 'label': cast_label(cast), 'actor': CASTER, 'spell': cast.spell}
    if cast.target_owned_entry is None:
        step['target'] = cast.target
    else:
        step['target_owned_entry'] = cast.target_owned_entry
    if cast.destination_unit is not None:
        step['destination_unit'] = cast.destination_unit
    return steps + [step]


def pet_window_steps(casts: tuple[AfterTriggerCast, ...] | None, after: bool) -> tuple[list[dict], int]:
    window = [cast for cast in casts or () if cast.in_pet_window and (after or cast.in_before)]
    return [step for cast in window for step in cast_steps(cast)], sum(cast.delay_ms for cast in window)


def after_trigger_steps(spec, casts: tuple[AfterTriggerCast, ...], after: bool) -> list[dict]:
    from profile import CASTER
    steps = []
    for cast in casts:
        if not after and not cast.in_before:
            continue
        if cast.in_pet_window:
            continue
        if cast.pet or cast.charm:
            steps += cast_steps(cast)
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
        if cast.pet or cast.charm:
            continue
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
    described = '; '.join(f'{cast.spell}{" by the pet" if cast.pet else ""}'
                          + (' by the charmed unit at itself' if cast.charm else f' at {target_text(cast)}')
                          + (f' with the {cast.destination_unit}\'s position as its destination'
                             if cast.destination_unit else '') + f' {cast.delay_ms} ms after the previous step'
                          + moved_text(cast) for cast in casts)
    trigger_text = (f'{spec.attack_swings} auto-attack swing interval(s)' if spec.attack_swings
                    else f'the cast of {spec.trigger_spell}')
    scenario['contract'] += pet_text(casts)
    if not any(cast.in_before or not cast.reset_cooldown for cast in casts):
        scenario['contract'] += (f' In the treatment phase only, after {trigger_text} the caster '
                                 f'casts {described}, each a real cast with its cooldown reset.')
        return
    phases = '; '.join(f'{cast.spell}: ' + ('both phases' if cast.in_before else 'the treatment phase only')
                       + (', its cooldown reset first' if cast.reset_cooldown else ', its cooldown left running')
                       for cast in casts)
    scenario['contract'] += (f' After {trigger_text} the caster casts {described}, each a real '
                             f'cast ({phases}).{returned_text(casts)}')


def pet_text(casts: tuple[AfterTriggerCast, ...]) -> str:
    pet = [cast.spell for cast in casts if cast.pet]
    window = [cast.spell for cast in casts if cast.in_pet_window]
    text = (f' {pet} are cast by the pet (a pet cast request, CMSG_PET_CAST_SPELL), never by the caster, with no '
            f'cooldown reset.' if pet else '')
    charm = [cast.spell for cast in casts if cast.charm]
    if charm:
        text += (f' {charm} are cast by the unit the caster controls (the harness cast_charm, a pet cast request '
                 f'CMSG_PET_CAST_SPELL from the charmed unit), never by the caster, with no cooldown reset.')
    if window:
        text += (f' {window} are made inside the pet attack window: after the pet is sent at the dummy, each delay '
                 f'counts from the previous step and the window keeps its length.')
    return text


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
