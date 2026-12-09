from dataclasses import dataclass

AURAS = 'owned_auras'
GATE = 'gate'
RETIRE = 'retire'
RETIRE_KEYS = frozenset({'casts', 'entry', 'within_ms'})
EACH_TRIAL = 'each_trial_settle_ms'
LASTS = 'lasts_ms'
GATE_KEYS = frozenset({'casts', 'aura', 'entry', 'within_ms', EACH_TRIAL, LASTS})
MAX_GATE_MS = 30000
MAX_LASTS_MS = 600000


@dataclass(frozen=True)
class Gate:
    casts: tuple[int, ...]
    aura: int
    entry: int
    within_ms: int
    each_trial_settle_ms: int | None = None
    lasts_ms: int | None = None


@dataclass(frozen=True)
class Retire:
    casts: tuple[int, ...]
    entry: int
    within_ms: int


def whole(value, low: int) -> bool:
    return type(value) is int and value >= low


def parse_auras(raw) -> tuple[tuple[int, int, int], ...]:
    if raw is None:
        return ()
    if not isinstance(raw, list) or not raw or any(
            not isinstance(item, list) or len(item) != 3 or not whole(item[0], 1) or not whole(item[1], 0)
            or not whole(item[2], 1) for item in raw):
        raise ValueError(f'a hit_ratio arm {AURAS} is a list of [spell, stacks (0 removes it), entry] whole numbers, '
                         f'not {raw!r}')
    return tuple(tuple(item) for item in raw)


def parse_gate(raw) -> Gate | None:
    if raw is None:
        return None
    if not isinstance(raw, dict) or set(raw) - GATE_KEYS or not {'aura', 'entry', 'within_ms'} <= set(raw) \
            or not whole(raw['aura'], 1) or not whole(raw['entry'], 1) \
            or not whole(raw['within_ms'], 1) or raw['within_ms'] > MAX_GATE_MS \
            or not isinstance(raw.get('casts', []), list) \
            or any(not whole(spell, 1) for spell in raw.get('casts', [])) \
            or (EACH_TRIAL in raw and (raw.get('casts') or not whole(raw[EACH_TRIAL], 1)
                                       or raw[EACH_TRIAL] > MAX_GATE_MS)) \
            or (LASTS in raw and (EACH_TRIAL in raw or not whole(raw[LASTS], 1) or raw[LASTS] > MAX_LASTS_MS)):
        raise ValueError(f'a hit_ratio arm {GATE} is {{"casts": [spell, ...], "aura", "entry", "within_ms" up to '
                         f'{MAX_GATE_MS}, "{LASTS}" up to {MAX_LASTS_MS}}} once before the first read, or {{"aura", '
                         f'"entry", "within_ms", "{EACH_TRIAL}"}} in every trial, not {raw!r}')
    return Gate(tuple(raw.get('casts', [])), raw['aura'], raw['entry'], raw['within_ms'], raw.get(EACH_TRIAL),
                raw.get(LASTS))


def parse_retire(raw) -> Retire | None:
    if raw is None:
        return None
    if not isinstance(raw, dict) or set(raw) != RETIRE_KEYS or not isinstance(raw['casts'], list) \
            or not raw['casts'] or any(not whole(spell, 1) for spell in raw['casts']) \
            or not whole(raw['entry'], 1) or not whole(raw['within_ms'], 1) or raw['within_ms'] > MAX_GATE_MS:
        raise ValueError(f'a hit_ratio arm {RETIRE} is {{"casts": [spell, ...], "entry", "within_ms" up to '
                         f'{MAX_GATE_MS}}}, not {raw!r}')
    return Retire(tuple(raw['casts']), raw['entry'], raw['within_ms'])


def each_trial(arms: dict) -> int | None:
    found = {arm.gate.each_trial_settle_ms for arm in arms.values() if arm.gate and arm.gate.each_trial_settle_ms}
    return found.pop() if found else None


def check(spell: int, arms: dict, caster_entry: int | None, swinging: bool, second_hit: bool = False,
          warmup: tuple[int, ...] = ()):
    retiring = [name for name, arm in arms.items() if arm.retire]
    if retiring and (retiring[0] == next(iter(arms)) or not warmup or swinging
                     or any(arms[name].retire.entry != caster_entry for name in retiring)):
        raise ValueError(f'{spell} hit_ratio {RETIRE} removes the caster_entry creature an earlier arm built, before '
                         f'a later arm\'s warmup builds it again, without swings')
    settles = {arm.gate.each_trial_settle_ms for arm in arms.values() if arm.gate}
    if each_trial(arms) is not None and (len(settles - {None}) != 1 or None in settles or second_hit):
        raise ValueError(f'{spell} hit_ratio {EACH_TRIAL} gates every trial of one arm with one settle and no second '
                         f'hit read')
    for name, arm in arms.items():
        if not (arm.owned_auras or arm.gate):
            continue
        entries = {entry for _, _, entry in arm.owned_auras} | ({arm.gate.entry} if arm.gate else set())
        if caster_entry is None or swinging or entries != {caster_entry}:
            raise ValueError(f'{spell} hit_ratio {name} arm {AURAS} and {GATE} name the caster_entry creature whose '
                             f'hits are read, without swings')


def label(prefix: str, arm: str) -> str:
    return f'{prefix} {arm} gate'


def gate_read(arm, name: str, prefix: str, trial: int | None = None) -> dict:
    from profile import CASTER, measurement
    mark = label(prefix, name) if trial is None else f'{label(prefix, name)} {trial}'
    read = measurement(mark, CASTER, 'owned_creature_count', entry=arm.gate.entry, spell=arm.gate.aura)
    return {**read, 'min': 1, 'within_ms': arm.gate.within_ms}


def window_ms(steps: list[dict], start: str, end: str) -> int:
    labels = [step.get('label') for step in steps]
    return sum(step.get('ms', 0) for step in steps[labels.index(start):labels.index(end)] if step['action'] == 'wait')


def lasting_limit(spell: int, arms: dict, prefix: str, one: list[dict], two: list[dict]) -> int | None:
    limits = []
    for name, arm in arms.items():
        if arm.gate is None or arm.gate.lasts_ms is None:
            continue
        first = window_ms(one, label(prefix, name), f'{prefix} {name} 1 total')
        per_trial = window_ms(two, label(prefix, name), f'{prefix} {name} 2 total') - first
        if first > arm.gate.lasts_ms:
            raise ValueError(f'{spell} hit_ratio {name} arm needs {first} ms from its gate to its first trial read, '
                             f'longer than the gated aura\'s {LASTS} {arm.gate.lasts_ms}')
        limits.append(1 + (arm.gate.lasts_ms - first) // per_trial)
    return min(limits) if limits else None


def mid_mark(prefix: str, name: str, trial: int) -> tuple[str, str]:
    return f'{prefix} {name} gated {trial} total', f'{prefix} {name} gated {trial} count'


def trial_gate_steps(arms: dict, arm, name: str, prefix: str, trial: int, reads) -> list[dict]:
    settle = each_trial(arms)
    if settle is None:
        return []
    steps = [{'action': 'wait', 'label': f'{name} trial {trial} gate settle', 'ms': settle}]
    if arm.gate is not None:
        steps.append(gate_read(arm, name, prefix, trial))
    return steps + reads(mid_mark(prefix, name, trial))


def pairs(arms: dict, prefix: str, marks: dict, trials: int) -> dict | None:
    if each_trial(arms) is None:
        return None
    return {name: [[list(mid_mark(prefix, name, trial)), list(marks[name][trial])] for trial in range(1, trials + 1)]
            for name in arms}


def gate_steps(records, arm, name: str, prefix: str, cast) -> list[dict]:
    if arm.gate is None or arm.gate.each_trial_settle_ms is not None:
        return []
    return [step for spell in arm.gate.casts for step in cast(records, spell)] + [gate_read(arm, name, prefix)]


def retire_steps(records, arm, name: str, prefix: str, cast) -> list[dict]:
    from profile import CASTER, measurement
    if arm.retire is None:
        return []
    read = measurement(f'{prefix} {name} retired', CASTER, 'owned_creature_count', entry=arm.retire.entry)
    return [step for spell in arm.retire.casts for step in cast(records, spell)] + \
        [{**read, 'min': 0, 'max': 0, 'within_ms': arm.retire.within_ms}]


def aura_steps(arm) -> list[dict]:
    from profile import CASTER
    return [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks, 'owned_entry': entry}
            for spell, stacks, entry in arm.owned_auras]


def contract(arms: dict) -> str:
    parts = []
    for name, arm in arms.items():
        if arm.retire:
            parts.append(f'the {name} arm first casts {list(arm.retire.casts)} and asserts that no owned creature '
                         f'{arm.retire.entry} remains within {arm.retire.within_ms} ms, so its warmup builds a new one '
                         f'(the scenario fails otherwise)')
        if arm.owned_auras:
            parts.append(f'the {name} arm alone sets {[list(aura) for aura in arm.owned_auras]} [spell, stacks, entry] '
                         f'on that owned creature before every observed cast (0 stacks removes the aura)')
        if arm.gate and arm.gate.each_trial_settle_ms is not None:
            parts.append(f'every trial waits {arm.gate.each_trial_settle_ms} ms after its observed cast; the {name} '
                         f'arm then asserts that its owned creature {arm.gate.entry} holds {arm.gate.aura} within '
                         f'{arm.gate.within_ms} ms, and both arms read their hits there: each trial counts only the '
                         f'hits between that read and its end read')
        elif arm.gate:
            parts.append(f'the {name} arm casts {list(arm.gate.casts)} once and then asserts that its owned creature '
                         f'{arm.gate.entry} holds {arm.gate.aura} within {arm.gate.within_ms} ms before its first '
                         f'read, so no counted hit precedes the aura (the scenario fails otherwise)')
            if arm.gate.lasts_ms is not None:
                parts.append(f'the aura stands {arm.gate.lasts_ms} ms after the {name} gate, so the trials per arm '
                             f'are capped at the number whose waits from the gate to the last read fit in it')
    return ''.join(f'; {part}' for part in parts)
