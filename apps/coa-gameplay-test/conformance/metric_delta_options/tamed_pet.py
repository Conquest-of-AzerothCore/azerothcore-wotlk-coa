from dataclasses import dataclass, replace

NAME = 'tamed_pet'
ORDER = 46
SPIRIT = 'spirit'
DEFAULT_ENTRY = 1188
DEFAULT_LEVEL = 19
DEFAULT_HEALTH = 100000
DEFAULT_DISTANCE = 5.0
DEFAULT_TAME_SPELL = 574301
DEFAULT_SPECIALIZATION = 59
DEFAULT_DISMISS_SPELL = 574303
DEFAULT_TAME_WAIT_MS = 24000
DEFAULT_DISMISS_WAIT_MS = 5000
DEFAULT_SETTLE_MS = 2000
SWITCH_COPPER = 1000000
MAX_SPECIALIZATION = 0xFFFF
MAX_TAME_WAIT_MS = 60000
MAX_DISMISS_WAIT_MS = 30000
MAX_SETTLE_MS = 10000
MAX_ATTACK_MS = 30000
MIN_ATTACK_MS = 100
MAX_DISTANCE = 100.0
MAX_POWER = 6
INITIAL_STATES = ('alive', 'dismissed', 'dead')
PET_AURA_CASTERS = ('pet', 'caster')
PET_CAST_TARGETS = ('dummy', 'caster')
KEYS = frozenset({
    'entry', 'level', 'health', 'distance', 'tame_spell', 'specialization', 'tame_wait_ms', 'settle_ms',
    'initial_state', 'dismiss_spell', 'dismiss_wait_ms', 'pet_stance', 'pet_autocast', 'pet_auras',
    'after_pet_auras', 'pet_power', 'pet_health', 'target_pet', 'pet_attack_ms', 'pet_attack_in_before',
    'pet_casts', 'unlearn_after_tame',
})
METRIC_EVIDENCE = {
    **dict.fromkeys(('pet_entry', 'pet_aura_stacks', 'pet_health', 'pet_melee_swings', 'pet_melee_damage'), 'event'),
    **dict.fromkeys(('pet_aura_amount', 'pet_aura_duration_ms'), 'readback'),
    **dict.fromkeys(('pet_power', 'pet_max_power', 'pet_max_health', 'pet_attack_power', 'pet_attack_time_ms',
                     'pet_run_speed_rate', 'pet_free_talent_points', 'pet_distance', 'pet_stat'), 'state'),
}
STATE_PROMISES = {
    'pet_power': r'mana|energy|rage|focus|runic power|\bcosts?',
    'pet_max_power': r'mana|energy|rage|focus|runic power',
    'pet_max_health': r'(?:maximum )?health',
    'pet_attack_power': r'attack power',
    'pet_attack_time_ms': r'haste|attack speed',
    'pet_run_speed_rate': r'movement speed|run speed|slow\w*',
    'pet_free_talent_points': r'talent\w*',
    'pet_distance': r'dash\w*|rush\w*|distance|range|toward\w*|charg\w*',
    'pet_stat': r'stamina|strength|agility|intellect|spirit',
}


@dataclass(frozen=True)
class PetCast:
    spell: int
    delay_ms: int
    target: str = 'dummy'
    in_before: bool = False


@dataclass(frozen=True)
class TamedPet:
    entry: int = DEFAULT_ENTRY
    level: int = DEFAULT_LEVEL
    health: int = DEFAULT_HEALTH
    distance: float = DEFAULT_DISTANCE
    tame_spell: int = DEFAULT_TAME_SPELL
    specialization: int | None = DEFAULT_SPECIALIZATION
    tame_wait_ms: int = DEFAULT_TAME_WAIT_MS
    settle_ms: int = DEFAULT_SETTLE_MS
    initial_state: str = 'alive'
    dismiss_spell: int = DEFAULT_DISMISS_SPELL
    dismiss_wait_ms: int = DEFAULT_DISMISS_WAIT_MS
    pet_stance: int | None = None
    pet_autocast: tuple[tuple[int, bool], ...] = ()
    pet_auras: tuple[tuple[int, int, str], ...] = ()
    after_pet_auras: tuple[tuple[int, int, str], ...] = ()
    pet_power: tuple[int, int] | None = None
    pet_health: tuple[int, int | None] | None = None
    target_pet: bool = False
    pet_attack_ms: int | None = None
    pet_attack_in_before: bool = True
    pet_casts: tuple[PetCast, ...] = ()
    unlearn_after_tame: tuple[int, ...] = ()


def int_in(value, low: int, high: int, field_name: str) -> int:
    if type(value) is not int or not low <= value <= high:
        raise ValueError(f'{NAME} {field_name} must be an int in {low}..{high}, not {value!r}')
    return value


def parse_pet_auras(raw, field_name: str) -> tuple[tuple[int, int, str], ...]:
    if raw is None:
        return ()
    if not isinstance(raw, list) or not raw:
        raise ValueError(f'{NAME} {field_name} must be a non-empty list of [spell, stacks[, caster]], not {raw!r}')
    parsed = []
    for item in raw:
        if not isinstance(item, list) or len(item) not in (2, 3) or type(item[0]) is not int or item[0] < 1 \
                or type(item[1]) is not int or not 0 <= item[1] <= 255:
            raise ValueError(f'{NAME} {field_name} item must be [spell > 0, stacks 0..255[, "pet"|"caster"]], '
                             f'not {item!r}')
        caster = item[2] if len(item) == 3 else 'pet'
        if caster not in PET_AURA_CASTERS:
            raise ValueError(f'{NAME} {field_name} caster must be one of {PET_AURA_CASTERS}, not {caster!r}')
        parsed.append((item[0], item[1], caster))
    return tuple(parsed)


def parse_pet_autocast(raw) -> tuple[tuple[int, bool], ...]:
    if raw is None:
        return ()
    if not isinstance(raw, list) or not raw:
        raise ValueError(f'{NAME} pet_autocast must be a non-empty list of [spell, enabled], not {raw!r}')
    parsed = []
    seen = set()
    for item in raw:
        if not isinstance(item, list) or len(item) != 2 or type(item[0]) is not int or item[0] < 1 \
                or type(item[1]) is not bool:
            raise ValueError(f'{NAME} pet_autocast item must be [spell > 0, bool], not {item!r}')
        if item[0] in seen:
            raise ValueError(f'{NAME} pet_autocast names spell {item[0]} twice')
        seen.add(item[0])
        parsed.append((item[0], item[1]))
    return tuple(parsed)


def parse_pet_power(raw) -> tuple[int, int] | None:
    if raw is None:
        return None
    if not isinstance(raw, list) or len(raw) != 2 or type(raw[0]) is not int or not 0 <= raw[0] <= MAX_POWER \
            or type(raw[1]) is not int or raw[1] < 0:
        raise ValueError(f'{NAME} pet_power must be [power 0..{MAX_POWER}, value >= 0], not {raw!r}')
    return raw[0], raw[1]


def parse_pet_health(raw) -> tuple[int, int | None] | None:
    if raw is None:
        return None
    if not isinstance(raw, list) or len(raw) not in (1, 2) or any(type(item) is not int or item < 1 for item in raw):
        raise ValueError(f'{NAME} pet_health must be [value] or [value, maximum] with positive ints, not {raw!r}')
    if len(raw) == 2 and raw[0] > raw[1]:
        raise ValueError(f'{NAME} pet_health value {raw[0]} exceeds maximum {raw[1]}')
    return (raw[0], raw[1]) if len(raw) == 2 else (raw[0], None)


def parse_pet_casts(raw) -> tuple[PetCast, ...]:
    if raw is None:
        return ()
    if not isinstance(raw, list) or not raw:
        raise ValueError(f'{NAME} pet_casts must be a non-empty list of casts, not {raw!r}')
    parsed = []
    allowed = {'spell', 'delay_ms', 'target', 'in_before'}
    for item in raw:
        if not isinstance(item, dict) or not {'spell', 'delay_ms'} <= set(item) <= allowed \
                or type(item['spell']) is not int or item['spell'] < 1 \
                or type(item['delay_ms']) is not int or item['delay_ms'] < 0 \
                or item.get('target', 'dummy') not in PET_CAST_TARGETS \
                or type(item.get('in_before', False)) is not bool:
            raise ValueError(f'{NAME} pet_casts item must be {{"spell": id, "delay_ms": n, optional "target" in '
                             f'{PET_CAST_TARGETS}, optional "in_before": bool}}, not {item!r}')
        parsed.append(PetCast(item['spell'], item['delay_ms'], item.get('target', 'dummy'),
                              item.get('in_before', False)))
    return tuple(parsed)


def parse_unlearn_after_tame(raw) -> tuple[int, ...]:
    if raw is None:
        return ()
    if not isinstance(raw, list) or not raw or not all(type(spell) is int and spell > 0 for spell in raw) \
            or len(set(raw)) != len(raw):
        raise ValueError(f'{NAME} unlearn_after_tame must be a non-empty list of distinct spell ids, not {raw!r}')
    return tuple(raw)


def parse(raw) -> TamedPet:
    if not isinstance(raw, dict) or not set(raw) <= KEYS:
        raise ValueError(f'{NAME} must be an object with keys in {sorted(KEYS)}, not {raw!r}')
    entry = int_in(raw.get('entry', DEFAULT_ENTRY), 1, 2**31 - 1, 'entry')
    level = int_in(raw.get('level', DEFAULT_LEVEL), 1, 80, 'level')
    health = int_in(raw.get('health', DEFAULT_HEALTH), 1, 2**31 - 1, 'health')
    distance = raw.get('distance', DEFAULT_DISTANCE)
    if type(distance) not in (int, float) or not 0 < float(distance) <= MAX_DISTANCE:
        raise ValueError(f'{NAME} distance must be in (0, {MAX_DISTANCE:g}], not {distance!r}')
    tame_spell = int_in(raw.get('tame_spell', DEFAULT_TAME_SPELL), 1, 2**31 - 1, 'tame_spell')
    specialization = raw.get('specialization', DEFAULT_SPECIALIZATION)
    if specialization is not None:
        specialization = int_in(specialization, 1, MAX_SPECIALIZATION, 'specialization')
    tame_wait_ms = int_in(raw.get('tame_wait_ms', DEFAULT_TAME_WAIT_MS), 1000, MAX_TAME_WAIT_MS, 'tame_wait_ms')
    settle_ms = int_in(raw.get('settle_ms', DEFAULT_SETTLE_MS), 0, MAX_SETTLE_MS, 'settle_ms')
    initial_state = raw.get('initial_state', 'alive')
    if initial_state not in INITIAL_STATES:
        raise ValueError(f'{NAME} initial_state must be one of {INITIAL_STATES}, not {initial_state!r}')
    if ('dismiss_spell' in raw or 'dismiss_wait_ms' in raw) and initial_state != 'dismissed':
        raise ValueError(f'{NAME} dismiss_spell and dismiss_wait_ms require initial_state="dismissed"')
    dismiss_spell = int_in(raw.get('dismiss_spell', DEFAULT_DISMISS_SPELL), 1, 2**31 - 1, 'dismiss_spell')
    dismiss_wait_ms = int_in(raw.get('dismiss_wait_ms', DEFAULT_DISMISS_WAIT_MS), 1000, MAX_DISMISS_WAIT_MS,
                             'dismiss_wait_ms')
    pet_stance = raw.get('pet_stance')
    if pet_stance is not None:
        pet_stance = int_in(pet_stance, 0, 2, 'pet_stance')
    pet_autocast = parse_pet_autocast(raw.get('pet_autocast'))
    pet_auras = parse_pet_auras(raw.get('pet_auras'), 'pet_auras')
    after_pet_auras = parse_pet_auras(raw.get('after_pet_auras'), 'after_pet_auras')
    pet_power = parse_pet_power(raw.get('pet_power'))
    pet_health = parse_pet_health(raw.get('pet_health'))
    target_pet = raw.get('target_pet', False)
    if type(target_pet) is not bool:
        raise ValueError(f'{NAME} target_pet must be boolean, not {target_pet!r}')
    pet_attack_ms = raw.get('pet_attack_ms')
    if pet_attack_ms is not None:
        pet_attack_ms = int_in(pet_attack_ms, MIN_ATTACK_MS, MAX_ATTACK_MS, 'pet_attack_ms')
    if 'pet_attack_in_before' in raw and pet_attack_ms is None:
        raise ValueError(f'{NAME} pet_attack_in_before requires pet_attack_ms')
    pet_attack_in_before = raw.get('pet_attack_in_before', True)
    if type(pet_attack_in_before) is not bool:
        raise ValueError(f'{NAME} pet_attack_in_before must be boolean, not {pet_attack_in_before!r}')
    pet_casts = parse_pet_casts(raw.get('pet_casts'))
    unlearn_after_tame = parse_unlearn_after_tame(raw.get('unlearn_after_tame'))
    if initial_state != 'alive' and any((pet_stance is not None, pet_autocast, pet_auras, after_pet_auras,
                                         pet_power is not None, pet_health is not None, target_pet,
                                         pet_attack_ms is not None, pet_casts)):
        raise ValueError(f'{NAME} pet state/command options require initial_state="alive"')
    return TamedPet(entry, level, health, float(distance), tame_spell, specialization, tame_wait_ms, settle_ms,
                    initial_state, dismiss_spell, dismiss_wait_ms, pet_stance, pet_autocast, pet_auras,
                    after_pet_auras, pet_power, pet_health, target_pet, pet_attack_ms, pet_attack_in_before,
                    pet_casts, unlearn_after_tame)


def has_dummy(spec) -> bool:
    from behaviours import TARGET
    return bool(spec.select_dummy or TARGET in (spec.target, spec.measure_actor, spec.fields.get('target'))
                or any(TARGET in aura[2:] for aura in (*spec.phase_auras, *spec.after_auras)))


def before_casts_trigger(spec) -> bool:
    if spec.attack_swings:
        return True
    if spec.setup_only_after:
        return spec.trigger_item is None
    if spec.gate_timing == 'start':
        return not spec.trigger_only_after
    return spec.cast_in_before and not spec.trigger_only_after


def check(spec, pet: TamedPet | None):
    if pet is None:
        return
    from behaviours import TARGET
    from profile import CASTER
    options = dict(spec.options)
    if 'specialization' in options:
        raise ValueError(f'{spec.spell} {NAME} cannot combine with the separate specialization option because '
                         f'switching specialization in the before phase removes the tamed pet; configure '
                         f'tamed_pet.specialization instead')
    if 'pet_armor_arms' in options:
        raise ValueError(f'{spec.spell} {NAME} cannot combine with pet_armor_arms')
    if pet.target_pet and (spec.target != CASTER or spec.trigger_item is not None or spec.attack_swings):
        raise ValueError(f'{spec.spell} {NAME} target_pet rewrites a cast trigger with default target caster, '
                         f'no trigger_item and no attack_swings')
    if pet.pet_attack_ms is not None:
        if not has_dummy(spec):
            raise ValueError(f'{spec.spell} {NAME} pet_attack_ms needs the dummy in its scenario')
        if not spec.attack_swings and pet.pet_attack_in_before and not before_casts_trigger(spec):
            raise ValueError(f'{spec.spell} {NAME} pet_attack_in_before is true but the before phase does not cast '
                             f'the trigger; set pet_attack_in_before to false')
    if pet.pet_casts:
        if spec.attack_swings:
            raise ValueError(f'{spec.spell} {NAME} pet_casts follows a trigger cast, not attack_swings')
        if any(cast.target == TARGET for cast in pet.pet_casts) and not has_dummy(spec):
            raise ValueError(f'{spec.spell} {NAME} pet_casts targets dummy without the dummy in its scenario')
        if any(cast.in_before for cast in pet.pet_casts) and not before_casts_trigger(spec):
            raise ValueError(f'{spec.spell} {NAME} pet_casts repeats in before only when before casts the trigger')


def ready_label(spec) -> str:
    return f'{spec.spell} {NAME} ready'


def state_label(spec, pet: TamedPet) -> str | None:
    if pet.initial_state == 'dismissed':
        return f'{spec.spell} {NAME} dismissed'
    if pet.initial_state == 'dead':
        return f'{spec.spell} {NAME} dead'
    return None


def pet_aura_step(aura: tuple[int, int, str]) -> dict:
    from profile import CASTER
    spell, stacks, by = aura
    return {'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks, 'pet': True,
            **({'caster': CASTER} if by == CASTER else {})}


def phase_steps(spec, pet: TamedPet, after: bool) -> list[dict]:
    from profile import CASTER
    steps = []
    if pet.pet_attack_ms is not None and pet.pet_stance is not None and pet.pet_stance != 0:
        steps.append({'action': 'pet_stance', 'actor': CASTER, 'stance': pet.pet_stance})
    steps += [pet_aura_step(aura) for aura in (*(pet.after_pet_auras if after else ()), *pet.pet_auras)]
    if pet.pet_power is not None:
        steps.append({'action': 'set_power', 'actor': CASTER, 'power': pet.pet_power[0],
                      'value': pet.pet_power[1], 'pet': True})
    if pet.pet_health is not None:
        health = {'action': 'set_health', 'actor': CASTER, 'value': pet.pet_health[0], 'pet': True}
        if pet.pet_health[1] is not None:
            health['maximum'] = pet.pet_health[1]
        steps.append(health)
    return steps


def after_trigger_steps(spec, pet: TamedPet, after: bool) -> list[dict]:
    from behaviours import TARGET
    from profile import CASTER
    steps = []
    for cast in pet.pet_casts:
        if not after and not cast.in_before:
            continue
        if cast.delay_ms:
            steps.append({'action': 'wait', 'label': f'before pet cast {cast.spell}', 'ms': cast.delay_ms})
        steps.append({'action': 'cast_charm', 'actor': CASTER, 'spell': cast.spell, 'pet': True,
                      'target': cast.target})
    if pet.pet_attack_ms is not None and not spec.attack_swings and (after or pet.pet_attack_in_before):
        steps += [{'action': 'attack', 'actor': CASTER, 'target': TARGET, 'pet': True},
                  {'action': 'wait', 'label': 'pet attacks target', 'ms': pet.pet_attack_ms},
                  {'action': 'pet_stance', 'actor': CASTER, 'stance': 0}]
    return steps


def attack_phase_steps(spec, pet: TamedPet, after: bool) -> list[dict]:
    from behaviours import TARGET
    from profile import CASTER
    steps = phase_steps(spec, pet, after)
    if pet.pet_attack_ms is not None and (after or pet.pet_attack_in_before):
        steps.append({'action': 'attack', 'actor': CASTER, 'target': TARGET, 'pet': True})
    return steps


def tame_setup_steps(spec, pet: TamedPet) -> list[dict]:
    from profile import CASTER, measurement
    steps = []
    if pet.specialization is not None:
        steps += [{'action': 'money', 'actor': CASTER, 'copper': SWITCH_COPPER},
                  {'action': 'specialization', 'actor': CASTER, 'id': pet.specialization}]
    steps += [{'action': 'learn', 'actor': CASTER, 'spell': pet.tame_spell},
              {'action': 'cast', 'label': f'tame beast {pet.entry}', 'actor': CASTER, 'spell': pet.tame_spell,
               'target': SPIRIT},
              {'action': 'assert', 'label': ready_label(spec), 'actor': CASTER, 'metric': 'pet_entry',
               'equals': pet.entry, 'within_ms': pet.tame_wait_ms}]
    if pet.settle_ms:
        steps.append({'action': 'wait', 'label': 'let tamed pet settle', 'ms': pet.settle_ms})
    if pet.initial_state == 'dismissed':
        steps += [{'action': 'learn', 'actor': CASTER, 'spell': pet.dismiss_spell},
                  {'action': 'cast', 'label': f'dismiss pet {pet.entry}', 'actor': CASTER,
                   'spell': pet.dismiss_spell, 'target': CASTER},
                  {'action': 'assert', 'label': state_label(spec, pet), 'actor': CASTER, 'metric': 'pet_entry',
                   'equals': 0, 'within_ms': pet.dismiss_wait_ms}]
        if pet.settle_ms:
            steps.append({'action': 'wait', 'label': 'let dismissed pet settle', 'ms': pet.settle_ms})
    elif pet.initial_state == 'dead':
        steps.append({'action': 'die', 'actor': CASTER, 'pet': True})
        if pet.settle_ms:
            steps.append({'action': 'wait', 'label': 'let dead pet settle', 'ms': pet.settle_ms})
        steps.append(measurement(state_label(spec, pet), CASTER, 'pet_health'))
    else:
        stance = 0 if pet.pet_stance is None and pet.pet_attack_ms is not None else pet.pet_stance
        if stance is not None:
            steps.append({'action': 'pet_stance', 'actor': CASTER, 'stance': stance})
        for spell, enabled in pet.pet_autocast:
            steps.append({'action': 'pet_autocast', 'actor': CASTER, 'spell': spell, 'enabled': enabled})
    for spell in pet.unlearn_after_tame:
        steps.append({'action': 'unlearn', 'actor': CASTER, 'spell': spell})
    return steps


def fixtures(class_file: dict, spec, pet: TamedPet, scenario: dict):
    from behaviours import METRIC_DELTA_UNTIMED_WAIT_MS
    from hits import MAX_ACCELERATED_SCENARIO_MS, timed
    from profile import CASTER, base_steps
    scenario.setdefault('creatures', []).append(
        {'id': SPIRIT, 'owner': CASTER, 'entry': pet.entry, 'level': pet.level, 'health': pet.health,
         'distance': pet.distance})
    settled = len(base_steps(class_file))
    steps = list(scenario['steps'])
    if pet.target_pet:
        rewritten = []
        for step in steps:
            if step.get('action') == 'cast' and step.get('actor') == CASTER and step.get('spell') == spec.trigger_spell:
                updated = {key: value for key, value in step.items() if key != 'target'}
                updated['target_pet'] = True
                rewritten.append(updated)
            else:
                rewritten.append(step)
        steps = rewritten
    steps[settled:settled] = tame_setup_steps(spec, pet)
    if pet.pet_attack_ms is not None and spec.attack_swings:
        stopped = []
        for step in steps:
            stopped.append(step)
            if step.get('action') == 'stop_attack' and step.get('actor') == CASTER:
                stopped.append({'action': 'pet_stance', 'actor': CASTER, 'stance': 0})
        steps = stopped
    scenario['steps'] = steps
    total_wait = sum(step.get('ms', 0) for step in steps if step['action'] == 'wait') + sum(
        step.get('within_ms', 0) for step in steps if step['action'] == 'assert')
    if 'timeout_ms' in scenario or total_wait > METRIC_DELTA_UNTIMED_WAIT_MS:
        timed(scenario, total_wait, MAX_ACCELERATED_SCENARIO_MS)
    spec_note = f' after switching to specialization {pet.specialization}' if pet.specialization is not None else ''
    state_note = (f' Then dismissed via {pet.dismiss_spell} and confirmed absent.'
                  if pet.initial_state == 'dismissed' else
                  ' Then killed via pet death fixture and confirmed at 0 health.'
                  if pet.initial_state == 'dead' else '')
    scenario['contract'] += (f' Tamed beast {pet.entry} (level {pet.level}, distance {pet.distance:g} yd) is tamed '
                             f'via {pet.tame_spell}{spec_note} and verified active (pet_entry == {pet.entry}) before '
                             f'the phases.{state_note}')


def model(spec, pet: TamedPet) -> dict:
    info = {'entry': pet.entry, 'ready_label': ready_label(spec), 'initial_state': pet.initial_state}
    label = state_label(spec, pet)
    if label is not None:
        info['state_label'] = label
    return {NAME: info}


def verdict(verdict, run, pet: dict):
    ready = run.values.get(pet['ready_label'])
    if ready != pet['entry']:
        return replace(verdict, status='unmeasured',
                       explanation=f'{verdict.explanation}; tamed_pet precondition failed: '
                                   f'{pet["ready_label"]} read {ready} (expected {pet["entry"]})')
    initial_state = pet.get('initial_state', 'alive')
    if initial_state in ('dismissed', 'dead'):
        state = run.values.get(pet['state_label'])
        if state != 0:
            return replace(verdict, status='unmeasured',
                           explanation=f'{verdict.explanation}; tamed_pet {initial_state} precondition failed: '
                                       f'{pet["state_label"]} read {state} (expected 0)')
    return verdict
