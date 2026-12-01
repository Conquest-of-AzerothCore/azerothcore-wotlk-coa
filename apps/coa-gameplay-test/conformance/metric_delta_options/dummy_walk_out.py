from dataclasses import dataclass
import math

NAME = 'dummy_walk_out'
ORDER = 30
MAX_STEP_YD = 100.0
METRIC = 'distance_2d'


@dataclass(frozen=True)
class WalkOut:
    dx: float
    dy: float
    walk_ms: int


def offset(raw, key: str) -> float:
    value = raw.get(key, 0)
    if isinstance(value, bool) or not isinstance(value, (int, float)) or not math.isfinite(value) \
            or abs(value) > MAX_STEP_YD:
        raise ValueError(f'dummy_walk_out {key} is a number of yards within {MAX_STEP_YD:g}, not {value!r}')
    return float(value)


def parse(raw) -> WalkOut:
    if not isinstance(raw, dict) or not {'dx', 'walk_ms'} <= set(raw) <= {'dx', 'dy', 'walk_ms'} \
            or type(raw['walk_ms']) is not int or raw['walk_ms'] < 1:
        raise ValueError(f'dummy_walk_out is {{"dx": yards, "dy"?: yards, "walk_ms": ms from 1}}, not {raw!r}')
    walk = WalkOut(offset(raw, 'dx'), offset(raw, 'dy'), raw['walk_ms'])
    if math.hypot(walk.dx, walk.dy) == 0:
        raise ValueError(f'dummy_walk_out moves the dummy somewhere, not {raw!r}')
    return walk


def check(spec, walk):
    if walk is None:
        return
    from behaviours import TARGET
    from profile import CASTER
    uncast_before = spec.trigger_only_after or (spec.gate_timing == 'between' and not spec.cast_in_before)
    if spec.attack_swings or spec.setup_only_after or not uncast_before:
        raise ValueError(f'{spec.spell} dummy_walk_out needs a before phase without the trigger (cast_in_before false '
                         f'or trigger_only_after), no setup_only_after and no attack_swings')
    if spec.metric != METRIC or spec.measure_actor != CASTER or spec.fields != {'target': TARGET}:
        raise ValueError(f'{spec.spell} dummy_walk_out reads {METRIC} from the caster to the dummy (fields '
                         f'{{"target": "dummy"}})')


def move(walk: WalkOut, sign: int, label: str) -> list[dict]:
    from behaviours import TARGET
    return [{'action': 'move_point', 'label': label, 'actor': TARGET, 'dx': sign * walk.dx,
             **({'dy': sign * walk.dy} if walk.dy else {})},
            {'action': 'wait', 'label': f'{label}: walk', 'ms': walk.walk_ms}]


def phase_steps(spec, walk: WalkOut, after: bool) -> list[dict]:
    if after:
        return move(walk, -1, 'the dummy walks back to its start')
    return move(walk, 1, 'the dummy walks out (control)')


def after_trigger_steps(spec, walk: WalkOut, after: bool) -> list[dict]:
    return move(walk, 1, 'the dummy walks out') if after else []


def fixtures(class_file: dict, spec, walk: WalkOut, scenario: dict):
    from behaviours import TARGET
    dummy = next(creature for creature in scenario['creatures'] if creature['id'] == TARGET)
    dummy['stationary'] = False
    scenario['contract'] += (f' The dummy is movable (not stationary, passive). In the before phase, which casts no '
                             f'trigger, it runs ({walk.dx:g}, {walk.dy:g}) yd from where it stands (move_point) and '
                             f'the reading follows {walk.walk_ms} ms later; the after phase runs it back first, casts '
                             f'the trigger, then runs it out by the same offset, {walk.walk_ms} ms before the wait.')


def model(spec, walk: WalkOut) -> dict:
    return {NAME: {'dx': walk.dx, 'dy': walk.dy, 'walk_ms': walk.walk_ms}}
