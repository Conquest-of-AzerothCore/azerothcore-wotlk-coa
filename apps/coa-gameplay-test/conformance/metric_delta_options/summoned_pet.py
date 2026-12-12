from dataclasses import dataclass, replace

NAME = 'summoned_pet'
ORDER = 47
DEFAULT_SUMMON_WAIT_MS = 5000
DEFAULT_SETTLE_MS = 1000
MIN_SUMMON_WAIT_MS = 1000
MAX_SUMMON_WAIT_MS = 60000
MAX_SETTLE_MS = 10000
MIN_ATTACK_MS = 100
MAX_ATTACK_MS = 30000
PASSIVE = 0
MIN_UNTIL_AURA_MS = 1000
MAX_UNTIL_AURA_MS = 90000
UNTIL_AURA_KEYS = frozenset({'spell', 'timeout_ms'})
UNTIL_AURA_SETTLE_MS = 500
KEYS = frozenset({'spell', 'entry', 'summon_wait_ms', 'settle_ms', 'pet_stance', 'pet_autocast', 'pet_attack_ms',
                  'pet_attack_in_before', 'pet_auras', 'attack_until_aura', 'pet_health'})
PHASES = ('before', 'after')


@dataclass(frozen=True)
class SummonedPet:
    spell: int
    entry: int
    pet_stance: int
    summon_wait_ms: int = DEFAULT_SUMMON_WAIT_MS
    settle_ms: int = DEFAULT_SETTLE_MS
    pet_autocast: tuple[tuple[int, bool], ...] = ()
    pet_attack_ms: int | None = None
    pet_attack_in_before: bool = True
    pet_auras: tuple[tuple[int, int], ...] = ()
    attack_until_aura: tuple[int, int] | None = None
    pet_health: tuple[int, int | None] | None = None


def int_in(value, low: int, high: int, field_name: str) -> int:
    if type(value) is not int or not low <= value <= high:
        raise ValueError(f'{NAME} {field_name} must be an int in {low}..{high}, not {value!r}')
    return value


def parse_autocast(raw) -> tuple[tuple[int, bool], ...]:
    if raw is None:
        return ()
    if not isinstance(raw, list) or not raw or not all(
            isinstance(item, list) and len(item) == 2 and type(item[0]) is int and item[0] > 0
            and type(item[1]) is bool for item in raw) or len({item[0] for item in raw}) != len(raw):
        raise ValueError(f'{NAME} pet_autocast must be a non-empty list of [spell > 0, bool] with distinct spells, '
                         f'not {raw!r}')
    return tuple((item[0], item[1]) for item in raw)


def parse_pet_auras(raw) -> tuple[tuple[int, int], ...]:
    if raw is None:
        return ()
    if not isinstance(raw, list) or not raw or not all(
            isinstance(item, list) and len(item) == 2 and type(item[0]) is int and item[0] > 0
            and type(item[1]) is int and 1 <= item[1] <= 255 for item in raw) \
            or len({item[0] for item in raw}) != len(raw):
        raise ValueError(f'{NAME} pet_auras must be a non-empty list of [spell > 0, stacks 1..255] with distinct '
                         f'spells, not {raw!r}')
    return tuple((item[0], item[1]) for item in raw)


def parse_until_aura(raw) -> tuple[int, int] | None:
    if raw is None:
        return None
    if not isinstance(raw, dict) or set(raw) != UNTIL_AURA_KEYS:
        raise ValueError(f'{NAME} attack_until_aura must be an object with spell and timeout_ms, not {raw!r}')
    return (int_in(raw['spell'], 1, 2**31 - 1, 'attack_until_aura spell'),
            int_in(raw['timeout_ms'], MIN_UNTIL_AURA_MS, MAX_UNTIL_AURA_MS, 'attack_until_aura timeout_ms'))


def parse(raw) -> SummonedPet:
    from metric_delta_options.tamed_pet import parse_pet_health
    if not isinstance(raw, dict) or not {'spell', 'entry', 'pet_stance'} <= set(raw) <= KEYS:
        raise ValueError(f'{NAME} must be an object with spell, entry and pet_stance and keys in {sorted(KEYS)}, not '
                         f'{raw!r}')
    attack_ms = raw.get('pet_attack_ms')
    if attack_ms is not None:
        attack_ms = int_in(attack_ms, MIN_ATTACK_MS, MAX_ATTACK_MS, 'pet_attack_ms')
    until_aura = parse_until_aura(raw.get('attack_until_aura'))
    in_before = raw.get('pet_attack_in_before', until_aura is None)
    if type(in_before) is not bool:
        raise ValueError(f'{NAME} pet_attack_in_before must be boolean, not {in_before!r}')
    if until_aura is not None and (in_before or attack_ms is not None):
        raise ValueError(f'{NAME} attack_until_aura sends the pet in the treatment phase only and replaces '
                         f'pet_attack_ms, so it takes neither pet_attack_ms nor pet_attack_in_before true')
    return SummonedPet(int_in(raw['spell'], 1, 2**31 - 1, 'spell'), int_in(raw['entry'], 1, 2**31 - 1, 'entry'),
                       int_in(raw['pet_stance'], 0, 2, 'pet_stance'),
                       int_in(raw.get('summon_wait_ms', DEFAULT_SUMMON_WAIT_MS), MIN_SUMMON_WAIT_MS,
                              MAX_SUMMON_WAIT_MS, 'summon_wait_ms'),
                       int_in(raw.get('settle_ms', DEFAULT_SETTLE_MS), 0, MAX_SETTLE_MS, 'settle_ms'),
                       parse_autocast(raw.get('pet_autocast')), attack_ms, in_before,
                       parse_pet_auras(raw.get('pet_auras')), until_aura, parse_pet_health(raw.get('pet_health')))


def check(spec, pet: SummonedPet | None):
    if pet is None:
        return
    from metric_delta_options.tamed_pet import before_casts_trigger, has_dummy
    if dict(spec.options).get('tamed_pet') is not None:
        raise ValueError(f'{spec.spell} {NAME} cannot combine with tamed_pet: a player holds one pet')
    if pet.spell in spec.setup_casts or (spec.gate_cast and (spec.gate_spell or spec.spell) == pet.spell):
        raise ValueError(f'{spec.spell} {NAME} summons {pet.spell} once before the phases, so no setup or gate cast '
                         f'repeats it')
    if not has_dummy(spec):
        raise ValueError(f'{spec.spell} {NAME} sends the pet at the dummy, which needs the dummy in its scenario')
    if spec.attack_swings and pet.pet_attack_ms is not None:
        raise ValueError(f'{spec.spell} {NAME} attacks for the swing window under attack_swings, without '
                         f'pet_attack_ms')
    if pet.attack_until_aura is not None and spec.attack_swings:
        raise ValueError(f'{spec.spell} {NAME} attack_until_aura is read before a trigger cast, not under '
                         f'attack_swings')
    if not spec.attack_swings and pet.pet_attack_ms is None and pet.attack_until_aura is None:
        raise ValueError(f'{spec.spell} {NAME} needs pet_attack_ms after a trigger cast')
    if not spec.attack_swings and pet.attack_until_aura is None and pet.pet_attack_in_before \
            and not before_casts_trigger(spec):
        raise ValueError(f'{spec.spell} {NAME} pet_attack_in_before is true but the before phase does not cast the '
                         f'trigger; set pet_attack_in_before to false')


def ready_label(spec) -> str:
    return f'{spec.spell} {NAME} ready'


def engaged_label(spec, after: bool) -> str:
    return f'{spec.spell} {NAME} engaged {PHASES[after]}'


def aura_label(spec) -> str:
    return f'{spec.spell} {NAME} aura on the caster'


def health_steps(pet: SummonedPet) -> list[dict]:
    from profile import CASTER
    if pet.pet_health is None:
        return []
    value, maximum = pet.pet_health
    return [{'action': 'set_health', 'actor': CASTER, 'value': value, 'pet': True,
             **({'maximum': maximum} if maximum is not None else {})}]


def engage_steps(spec, pet: SummonedPet, after: bool) -> list[dict]:
    from behaviours import TARGET
    from profile import CASTER, measurement
    return [{'action': 'pet_stance', 'actor': CASTER, 'stance': pet.pet_stance},
            {'action': 'attack', 'actor': CASTER, 'target': TARGET, 'pet': True},
            measurement(engaged_label(spec, after), CASTER, 'pet_entry')]


def engages(spec, pet: SummonedPet, after: bool) -> bool:
    if pet.attack_until_aura is not None:
        return after
    return after or spec.attack_swings or pet.pet_attack_in_before


def phase_steps(spec, pet: SummonedPet, after: bool) -> list[dict]:
    from profile import CASTER
    if pet.attack_until_aura is None or not after:
        return health_steps(pet)
    aura, timeout_ms = pet.attack_until_aura
    return health_steps(pet) + engage_steps(spec, pet, after) + [
        {'action': 'assert', 'label': aura_label(spec), 'actor': CASTER, 'metric': 'aura', 'spell': aura,
         'min': 1, 'within_ms': timeout_ms},
        {'action': 'pet_stance', 'actor': CASTER, 'stance': PASSIVE},
        {'action': 'wait', 'label': 'let the passive pet stop swinging', 'ms': UNTIL_AURA_SETTLE_MS}]


def after_trigger_steps(spec, pet: SummonedPet, after: bool) -> list[dict]:
    from metric_delta_options.after_trigger_casts import pet_window_steps
    from profile import CASTER
    if spec.attack_swings or pet.attack_until_aura is not None or not engages(spec, pet, after):
        return []
    window, waited = pet_window_steps(dict(spec.options).get('after_trigger_casts'), after)
    return engage_steps(spec, pet, after) + window + [
        {'action': 'wait', 'label': 'summoned pet attacks target', 'ms': pet.pet_attack_ms - waited},
        {'action': 'pet_stance', 'actor': CASTER, 'stance': PASSIVE}]


def attack_phase_steps(spec, pet: SummonedPet, after: bool) -> list[dict]:
    return health_steps(pet) + engage_steps(spec, pet, after)


def summon_steps(class_file: dict, spec, pet: SummonedPet) -> list[dict]:
    from pathlib import Path
    from behaviours import gate_cast_steps
    from values import dataset
    from profile import CASTER, DBC_DIR
    from tooltip import Records
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    steps = [{'action': 'learn', 'actor': CASTER, 'spell': pet.spell}] + gate_cast_steps(records, pet.spell)
    steps.append({'action': 'assert', 'label': ready_label(spec), 'actor': CASTER, 'metric': 'pet_entry',
                  'equals': pet.entry, 'within_ms': pet.summon_wait_ms})
    if pet.settle_ms:
        steps.append({'action': 'wait', 'label': 'let the summoned pet settle', 'ms': pet.settle_ms})
    steps.append({'action': 'pet_stance', 'actor': CASTER, 'stance': PASSIVE})
    return (steps + [{'action': 'pet_autocast', 'actor': CASTER, 'spell': spell, 'enabled': enabled}
                     for spell, enabled in pet.pet_autocast]
            + [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks, 'pet': True}
               for spell, stacks in pet.pet_auras])


def fixtures(class_file: dict, spec, pet: SummonedPet, scenario: dict):
    from behaviours import METRIC_DELTA_UNTIMED_WAIT_MS
    from hits import MAX_ACCELERATED_SCENARIO_MS, timed
    from profile import CASTER, base_steps
    steps = list(scenario['steps'])
    at = len(base_steps(class_file))
    while at < len(steps) and steps[at]['action'] == 'learn':
        at += 1
    steps[at:at] = summon_steps(class_file, spec, pet)
    if spec.attack_swings:
        stopped = []
        for step in steps:
            stopped.append(step)
            if step.get('action') == 'stop_attack' and step.get('actor') == CASTER:
                stopped.append({'action': 'pet_stance', 'actor': CASTER, 'stance': PASSIVE})
        steps = stopped
    scenario['steps'] = steps
    total_wait = sum(step.get('ms', 0) for step in steps if step['action'] == 'wait') + sum(
        step.get('within_ms', 0) for step in steps if step['action'] == 'assert')
    if 'timeout_ms' in scenario or total_wait > METRIC_DELTA_UNTIMED_WAIT_MS:
        timed(scenario, total_wait, MAX_ACCELERATED_SCENARIO_MS)
    window = 'for the swing window' if spec.attack_swings else f'for {pet.pet_attack_ms} ms after the trigger'
    phases = 'both phases' if spec.attack_swings or pet.pet_attack_in_before else 'the treatment phase'
    after_window = ', its presence read there, and set passive again after.'
    if pet.attack_until_aura is not None:
        aura, timeout_ms = pet.attack_until_aura
        window = (f'until the caster holds aura {aura} (asserted within {timeout_ms} ms, a run that never gets it '
                  f'fails), then set passive and left {UNTIL_AURA_SETTLE_MS} ms, all before the trigger cast')
        after_window = ', its presence read when it is sent.'
    autocast = (f', its autocast set to {[list(item) for item in pet.pet_autocast]}' if pet.pet_autocast else '')
    autocast += (f', the auras {[list(item) for item in pet.pet_auras]} (spell, stacks) set on it'
                 if pet.pet_auras else '')
    health = ''
    if pet.pet_health is not None:
        maximum = f' of a maximum set to {pet.pet_health[1]}' if pet.pet_health[1] is not None else ''
        health = (f' At the start of each phase, before the trigger, the pet\'s health is set to {pet.pet_health[0]}'
                  f'{maximum} (set_health with pet).')
    scenario['contract'] += (f' The pet {pet.entry} is summoned once by a real cast of {pet.spell} after the learns '
                             f'and verified (pet_entry == {pet.entry}) before the phases, then set passive'
                             f'{autocast}; in {phases} the same pet takes stance {pet.pet_stance} and is sent at the '
                             f'dummy (pet attack) {window}{after_window}'
                             f'{health}')


def model(spec, pet: SummonedPet) -> dict:
    return {NAME: {'entry': pet.entry, 'ready_label': ready_label(spec),
                   'engaged_labels': [engaged_label(spec, after) for after in (False, True)
                                      if engages(spec, pet, after)],
                   **({'pet_auras': [list(item) for item in pet.pet_auras]} if pet.pet_auras else {}),
                   **({'attack_until_aura': {'spell': pet.attack_until_aura[0], 'timeout_ms': pet.attack_until_aura[1],
                                             'label': aura_label(spec)}} if pet.attack_until_aura else {}),
                   **({'pet_health': list(item for item in pet.pet_health if item is not None)}
                      if pet.pet_health is not None else {})}}


def verdict(verdict, run, pet: dict):
    reads = {label: run.values.get(label) for label in (pet['ready_label'], *pet['engaged_labels'])}
    missing = [f'{label} read {value}' for label, value in reads.items() if value != pet['entry']]
    if missing:
        return replace(verdict, status='unmeasured',
                       explanation=f'{verdict.explanation}; {NAME} precondition failed: {"; ".join(missing)} '
                                   f'(expected {pet["entry"]})')
    until = pet.get('attack_until_aura')
    if until is not None and not (run.values.get(until['label']) or 0) >= 1:
        return replace(verdict, status='unmeasured',
                       explanation=f'{verdict.explanation}; {NAME} precondition failed: aura {until["spell"]} was '
                                   f'not on the caster within {until["timeout_ms"]} ms of the pet attack')
    return verdict
