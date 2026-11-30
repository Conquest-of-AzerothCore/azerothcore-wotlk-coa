from dataclasses import dataclass
import math

NAME = 'lurker'
ORDER = 31
LURKER = 'lurker'
METRIC = 'can_detect'
OBSERVERS = ('caster', 'lurker')
MAX_DISTANCE_YD = 100.0


@dataclass(frozen=True)
class Lurker:
    distance: float
    auras: tuple[tuple[int, int], ...]
    observer: str
    entry: int | None = None


def parse(raw) -> Lurker:
    keys = {'distance', 'auras', 'observer', 'entry'}
    if not isinstance(raw, dict) or not {'distance', 'observer'} <= set(raw) <= keys:
        raise ValueError(f'lurker is {{"distance": yards, "observer": one of {OBSERVERS}, "auras"?: [[spell, stacks]], '
                         f'"entry"?: creature entry}}, not {raw!r}')
    distance, auras, entry = raw['distance'], raw.get('auras', []), raw.get('entry')
    if isinstance(distance, bool) or not isinstance(distance, (int, float)) or not math.isfinite(distance) \
            or not 0 < distance <= MAX_DISTANCE_YD:
        raise ValueError(f'lurker distance is above 0 and at most {MAX_DISTANCE_YD:g} yd, not {distance!r}')
    if raw['observer'] not in OBSERVERS:
        raise ValueError(f'lurker observer is one of {OBSERVERS}, not {raw["observer"]!r}')
    if not isinstance(auras, list) or any(
            not isinstance(aura, list) or len(aura) != 2 or any(type(value) is not int or value < 1 for value in aura)
            for aura in auras):
        raise ValueError(f'lurker auras are [spell, stacks] pairs of positive whole numbers, not {auras!r}')
    if entry is not None and (type(entry) is not int or entry < 1):
        raise ValueError(f'lurker entry is a positive creature entry, not {entry!r}')
    return Lurker(float(distance), tuple((spell, stacks) for spell, stacks in auras), raw['observer'], entry)


def check(spec, lurker):
    if lurker is None:
        return
    from profile import CASTER
    observer, target = (CASTER, LURKER) if lurker.observer == CASTER else (LURKER, CASTER)
    if spec.metric != METRIC or spec.measure_actor != observer or spec.fields != {'target': target}:
        raise ValueError(f'{spec.spell} lurker with observer {lurker.observer} reads {METRIC} of the {observer} on the '
                         f'{target} (measure_actor {observer!r}, fields {{"target": {target!r}}})')
    if spec.attack_swings:
        raise ValueError(f'{spec.spell} lurker reads around a cast trigger, not attack_swings')


def phase_steps(spec, lurker: Lurker, after: bool) -> list[dict]:
    from profile import CASTER
    return [{'action': 'set_aura', 'actor': CASTER, 'target': LURKER, 'spell': spell, 'stacks': stacks}
            for spell, stacks in lurker.auras]


def fixtures(class_file: dict, spec, lurker: Lurker, scenario: dict):
    from hits import creature_fixture
    creature = {**creature_fixture(class_file, lurker.distance), 'id': LURKER}
    if lurker.entry is not None:
        creature['entry'] = lurker.entry
    if lurker.observer == LURKER:
        creature['face_caster'] = True
    scenario.setdefault('creatures', []).append(creature)
    watched = ('the caster detects the lurker' if lurker.observer != LURKER
               else 'the lurker, facing the caster, detects the caster')
    scenario['contract'] += (f' A second stationary creature, the lurker (entry {creature["entry"]}), stands '
                             f'{lurker.distance:g} yd along x from the caster'
                             + (f' and sets {[list(aura) for aura in lurker.auras]} (spell, stacks) on itself at the '
                                f'start of each phase' if lurker.auras else '')
                             + f'; each reading is whether {watched} (Unit::CanSeeOrDetect). Inside the observer\'s '
                               f'combat reach anything is seen (WorldObject::CanDetectStealthOf), so the lurker stands '
                               f'beyond it.')


def model(spec, lurker: Lurker) -> dict:
    return {NAME: {'distance': lurker.distance, 'auras': [list(aura) for aura in lurker.auras],
                   'observer': lurker.observer, **({'entry': lurker.entry} if lurker.entry is not None else {})}}
