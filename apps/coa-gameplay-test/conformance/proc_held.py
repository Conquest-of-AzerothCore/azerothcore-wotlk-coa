import math

from profile import CASTER
from values import TARGET
from proc_critical import SUPPRESSED_AMOUNT, SUPPRESSED_EFFECTS, SUPPRESSOR, suppression_steps

HELD_CASTS = 'held_casts'
UNCRITICAL_SWINGS = 'uncritical_swings'
MODIFIER_CASTS = 'modifier_casts'
SUPPRESSION_REFRESH_MS = 6000
MODIFIER_MARGIN_MS = 1500


def held_casts(entry: dict) -> list[dict]:
    raw = entry.get(HELD_CASTS)
    if raw is None:
        return []
    if entry['trigger']['action'] != 'attack' or not isinstance(raw, list) or not raw:
        raise ValueError(f'Proc {entry["aura"]} {HELD_CASTS} is a non-empty list on an attack trigger')
    for item in raw:
        if not isinstance(item, dict) or set(item) != {'spell', 'power', 'source'} or type(item['spell']) is not int \
                or type(item['power']) is not int or item['power'] < 0 or not str(item['source']).strip():
            raise ValueError(f'Proc {entry["aura"]} {HELD_CASTS} item {item!r} is {{"spell", "power", "source"}}')
        if item['spell'] == entry['aura']:
            raise ValueError(f'Proc {entry["aura"]} {HELD_CASTS} cannot hold the proc aura itself')
    return raw


def uncritical(entry: dict) -> bool:
    raw = entry.get(UNCRITICAL_SWINGS)
    if raw is None:
        return False
    if entry['trigger']['action'] != 'attack' or entry.get('most_procs_per_trigger') is not None \
            or not isinstance(raw, dict) or set(raw) != {'source'} or not str(raw['source']).strip():
        raise ValueError(f'Proc {entry["aura"]} {UNCRITICAL_SWINGS} is {{"source": text}} on an attack trigger without '
                         f'most_procs_per_trigger')
    return True


def real_cast_steps(class_file: dict, entry: dict, spell: int, power: int, label: str) -> list[dict]:
    from hits import records_of
    from values import CAST_MARGIN_MS, facts_of, required_aura_steps
    records = records_of(class_file)
    facts = facts_of(records, spell)
    if facts.passive:
        raise ValueError(f'Proc {entry["aura"]} {label} {spell} is passive; it needs a cast')
    wait = max(facts.cast_time_ms, records.field('Spell', spell, 'StartRecoveryTime')) + CAST_MARGIN_MS
    return ([{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spell},
             {'action': 'set_power', 'actor': CASTER, 'power': facts.power_type, 'value': power}]
            + required_aura_steps(facts)
            + [{'action': 'cast', 'actor': CASTER, 'spell': spell, 'target': CASTER},
               {'action': 'wait', 'label': f'{label} {spell}', 'ms': wait}])


def held_cast_steps(class_file: dict, entry: dict) -> list[dict]:
    steps = []
    for item in held_casts(entry):
        steps += ([{'action': 'learn', 'actor': CASTER, 'spell': item['spell']}]
                  + real_cast_steps(class_file, entry, item['spell'], item['power'], 'held cast'))
    return steps


def held_cast_ms(class_file: dict, entry: dict) -> int:
    return sum(step['ms'] for step in held_cast_steps(class_file, entry) if step['action'] == 'wait')


def held_guard_steps(entry: dict, moment: str) -> list[dict]:
    return [{'action': 'assert', 'label': f'{entry["aura"]} SETUP: held cast {item["spell"]} on the caster {moment}',
             'actor': CASTER, 'metric': 'aura_stacks', 'spell': item['spell'], 'caster': CASTER, 'min': 1}
            for item in held_casts(entry)]


def swing_wait_steps(entry: dict, label: str, ms: int) -> list[dict]:
    if not uncritical(entry):
        return [{'action': 'attack', 'actor': CASTER, 'target': TARGET}, {'action': 'wait', 'label': label, 'ms': ms},
                {'action': 'stop_attack', 'actor': CASTER}]
    steps = []
    left = ms
    while left > 0:
        chunk = min(left, SUPPRESSION_REFRESH_MS)
        steps += (suppression_steps() + [{'action': 'attack', 'actor': CASTER, 'target': TARGET},
                                         {'action': 'wait', 'label': label, 'ms': chunk},
                                         {'action': 'stop_attack', 'actor': CASTER}])
        left -= chunk
    return steps


def uncritical_guard_steps(entry: dict, hand: dict, moment: str) -> list[dict]:
    if not uncritical(entry):
        return []
    return [{'action': 'assert', 'label': f'{entry["aura"]} SETUP: no critical landed swing {moment}',
             'actor': CASTER, 'metric': 'melee_damage_count', **hand, 'critical': True, 'max': 0},
            {'action': 'set_aura', 'actor': CASTER, 'spell': SUPPRESSOR, 'stacks': 0}]


def swing_block(entry: dict, label: str, ms: int, hand: dict, moment: str, drain: list[dict]) -> list[dict]:
    if not held_casts(entry) and not uncritical(entry):
        return ([{'action': 'attack', 'actor': CASTER, 'target': TARGET}, {'action': 'wait', 'label': label, 'ms': ms},
                 {'action': 'stop_attack', 'actor': CASTER}] + drain)
    return (swing_wait_steps(entry, label, ms) + drain + held_guard_steps(entry, moment)
            + uncritical_guard_steps(entry, hand, moment))


def modifier_cast(entry: dict) -> int | None:
    raw = entry.get(MODIFIER_CASTS)
    if raw is None:
        return None
    from procs import chance_modifiers
    if entry['trigger']['action'] != 'cast' or entry.get('critical_trials') is not None \
            or not isinstance(raw, dict) or set(raw) != {'spell', 'power', 'source'} \
            or raw['spell'] not in [spell for spell, _ in chance_modifiers(entry)] or type(raw['power']) is not int \
            or raw['power'] < 0 or not str(raw['source']).strip():
        raise ValueError(f'Proc {entry["aura"]} {MODIFIER_CASTS} is {{"spell", "power", "source"}} naming one of its '
                         f'chance_modifiers, on a cast trigger')
    return raw['spell']


def modifier_plan(class_file: dict, entry: dict, attempt_ms: int) -> tuple[int, int, int]:
    from hits import records_of
    from values import facts_of
    spell = modifier_cast(entry)
    records = records_of(class_file)
    facts = facts_of(records, spell)
    duration = records.field('SpellDuration', records.field('Spell', spell, 'DurationIndex'), 'Duration')
    if facts.passive or duration <= 0:
        raise ValueError(f'Proc {entry["aura"]} {MODIFIER_CASTS} {spell} must be an active spell with a duration')
    wait = real_cast_steps(class_file, entry, spell, 0, MODIFIER_CASTS)[-1]['ms']
    block = (duration - MODIFIER_MARGIN_MS - wait) // attempt_ms
    if block < 1:
        raise ValueError(f'Proc {entry["aura"]} {MODIFIER_CASTS} {spell} lasts {duration} ms, too short for one '
                         f'attempt of {attempt_ms} ms after its cast')
    return spell, wait, block


def modifier_steps(class_file: dict, entry: dict, attempt_ms: int, attempt: int, last: bool) -> list[dict]:
    if modifier_cast(entry) is None:
        return []
    spell, _, block = modifier_plan(class_file, entry, attempt_ms)
    guard = {'action': 'assert', 'label': f'{entry["aura"]} SETUP: modifier {spell} held through attempt {attempt}',
             'actor': CASTER, 'metric': 'aura_stacks', 'spell': spell, 'caster': CASTER, 'min': 1}
    if last:
        return [guard]
    if (attempt - 1) % block:
        return []
    cast = real_cast_steps(class_file, entry, spell, entry[MODIFIER_CASTS]['power'], 'modifier cast')
    return ([{**guard, 'label': f'{entry["aura"]} SETUP: modifier {spell} held through attempt {attempt - 1}'}]
            if attempt > 1 else []) + cast


def modifier_ms(class_file: dict, entry: dict, attempt_ms: int, attempts: int) -> int:
    if modifier_cast(entry) is None:
        return 0
    _, wait, block = modifier_plan(class_file, entry, attempt_ms)
    return math.ceil(attempts / block) * wait


def rule(entry: dict) -> str:
    text = ''
    for item in held_casts(entry):
        text += (f'; {item["spell"]} is cast for real on the caster before the swings and read held after them '
                 f'(assert): {item["source"]}')
    if uncritical(entry):
        text += (f'; crits removed: {SUPPRESSOR} with effects {list(SUPPRESSED_EFFECTS)} at {SUPPRESSED_AMOUNT}% is '
                 f'set before the swings and every {SUPPRESSION_REFRESH_MS} ms of swinging, and no critical landed '
                 f'swing is asserted after them: {entry[UNCRITICAL_SWINGS]["source"]}')
    spell = modifier_cast(entry)
    if spell is not None:
        text += (f'; chance modifier {spell} is cast for real on the caster (cooldown reset) before every block of '
                 f'attempts that its duration covers and read held after each block (assert): '
                 f'{entry[MODIFIER_CASTS]["source"]}')
    return text
