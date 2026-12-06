from dataclasses import dataclass
from math import isfinite
import re

NAME = 'bind_owned'
ORDER = 95
ID_PATTERN = re.compile(r'^owned_[a-z][a-z0-9_]{0,30}$')
DEFAULT_RADIUS_YD = 60.0
MAX_RADIUS_YD = 200.0
DEFAULT_SUMMON_WAIT_MS = 1500
MAX_SUMMON_WAIT_MS = 10000
KEYS = frozenset({'entry', 'as', 'radius', 'summon', 'summon_wait_ms'})
UNIT_KEYS = ('actor', 'target')


@dataclass(frozen=True)
class BoundOwned:
    entry: int
    unit: str
    radius: float = DEFAULT_RADIUS_YD
    summon: int | None = None
    summon_wait_ms: int = DEFAULT_SUMMON_WAIT_MS


def parse(raw) -> BoundOwned:
    if not isinstance(raw, dict) or not {'entry', 'as'} <= set(raw) <= KEYS:
        raise ValueError(f'{NAME} is {{"entry": id, "as": "owned_<name>", optional "radius", "summon" and '
                         f'"summon_wait_ms"}}, not {raw!r}')
    entry, unit, radius = raw['entry'], raw['as'], raw.get('radius', DEFAULT_RADIUS_YD)
    if type(entry) is not int or entry < 1:
        raise ValueError(f'{NAME} entry is a positive creature entry, not {entry!r}')
    if not isinstance(unit, str) or not ID_PATTERN.match(unit):
        raise ValueError(f'{NAME} as is an id matching {ID_PATTERN.pattern}, not {unit!r}')
    if isinstance(radius, bool) or not isinstance(radius, (int, float)) or not isfinite(radius) \
            or not 0 < radius <= MAX_RADIUS_YD:
        raise ValueError(f'{NAME} radius is in (0, {MAX_RADIUS_YD:g}] yd, not {radius!r}')
    summon, wait = raw.get('summon'), raw.get('summon_wait_ms', DEFAULT_SUMMON_WAIT_MS)
    if summon is not None and (type(summon) is not int or summon < 1):
        raise ValueError(f'{NAME} summon is the spell that summons the creature, not {summon!r}')
    if type(wait) is not int or not 0 < wait <= MAX_SUMMON_WAIT_MS or ('summon_wait_ms' in raw and summon is None):
        raise ValueError(f'{NAME} summon_wait_ms is a wait in (0, {MAX_SUMMON_WAIT_MS}] ms after a summon, not '
                         f'{wait!r}')
    return BoundOwned(entry, unit, float(radius), summon, wait)


def check(spec, bound: BoundOwned | None):
    if bound is None:
        return
    if bound.unit not in (spec.measure_actor, spec.fields.get('target')):
        raise ValueError(f'{spec.spell} {NAME} {bound.unit} is read by the entry: measure_actor or fields target')


def references(step: dict, unit: str) -> bool:
    return any(step.get(key) == unit for key in UNIT_KEYS)


def fixtures(class_file: dict, spec, bound: BoundOwned, scenario: dict):
    from profile import CASTER
    steps = scenario['steps']
    first = next(index for index, step in enumerate(steps) if references(step, bound.unit))
    bind = {'action': 'bind_nearby', 'actor': CASTER, 'as': bound.unit, 'entry': bound.entry}
    if bound.radius != DEFAULT_RADIUS_YD:
        bind['radius'] = bound.radius
    summon = [] if bound.summon is None else [
        {'action': 'learn', 'actor': CASTER, 'spell': bound.summon},
        {'action': 'reset_cooldown', 'actor': CASTER, 'spell': bound.summon},
        {'action': 'cast', 'actor': CASTER, 'spell': bound.summon, 'target': CASTER},
        {'action': 'wait', 'label': f'let {bound.summon} summon {bound.entry}', 'ms': bound.summon_wait_ms}]
    scenario['steps'] = steps[:first] + summon + [bind] + steps[first:]
    if bound.summon is not None:
        scenario['contract'] += (f' Before that read the caster casts {bound.summon} once, for real, and waits '
                                 f'{bound.summon_wait_ms} ms for the creature.')
    scenario['contract'] += (f' Right before its first read, the caster\'s creature {bound.entry} (the nearest living '
                             f'one within {bound.radius:g} yd, the harness bind_nearby step) is named {bound.unit}, '
                             f'so unit reads (aura presence and stacks) are taken on it.')
