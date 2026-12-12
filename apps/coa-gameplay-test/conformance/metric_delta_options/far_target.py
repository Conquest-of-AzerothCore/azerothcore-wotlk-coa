from dataclasses import dataclass
import math

NAME = 'far_target'
ORDER = 32
FAR = 'far'
MAX_OFFSET_YD = 100.0
MOVE_LIMIT_YD = 20.0
REACH_YD = 5.0
MAX_REACH_YD = 40.0


@dataclass(frozen=True)
class FarTarget:
    dx: float
    moves: tuple[float, ...]
    entry: int | None = None
    reach: float | None = None

    @property
    def end_gap(self) -> float:
        return abs(self.dx - sum(self.moves))


def finite_yards(value) -> bool:
    return not isinstance(value, bool) and isinstance(value, (int, float)) and math.isfinite(value)


def parse(raw) -> FarTarget:
    if not isinstance(raw, dict) or not {'dx', 'moves'} <= set(raw) <= {'dx', 'moves', 'entry', 'reach'}:
        raise ValueError(f'far_target is {{"dx": yards, "moves": [yards, ...], "entry"?: creature entry, '
                         f'"reach"?: yards}}, not {raw!r}')
    dx, moves, entry, reach = raw['dx'], raw['moves'], raw.get('entry'), raw.get('reach')
    if not finite_yards(dx) or not 0 < abs(dx) <= MAX_OFFSET_YD:
        raise ValueError(f'far_target dx is nonzero and at most {MAX_OFFSET_YD:g} yd, not {dx!r}')
    if not isinstance(moves, list) or not moves or any(
            not finite_yards(move) or not 0 < abs(move) <= MOVE_LIMIT_YD or (move > 0) != (dx > 0) for move in moves):
        raise ValueError(f'far_target moves are relocate steps of at most {MOVE_LIMIT_YD:g} yd each, toward dx, '
                         f'not {moves!r}')
    if entry is not None and (type(entry) is not int or entry < 1):
        raise ValueError(f'far_target entry is a positive creature entry, not {entry!r}')
    if reach is not None and (not finite_yards(reach) or not REACH_YD < reach <= MAX_REACH_YD):
        raise ValueError(f'far_target reach is over {REACH_YD:g} and at most {MAX_REACH_YD:g} yd, not {reach!r}')
    far = FarTarget(float(dx), tuple(float(move) for move in moves), entry,
                    None if reach is None else float(reach))
    limit = REACH_YD if far.reach is None else far.reach
    if far.end_gap > limit:
        raise ValueError(f'far_target moves end {far.end_gap:g} yd from the far creature, over {limit:g} yd')
    return far


def check(spec, far):
    if far is None:
        return
    from behaviours import TARGET
    if spec.target != TARGET or spec.attack_swings or spec.trigger_item is not None:
        raise ValueError(f'{spec.spell} far_target turns a trigger cast at the dummy toward the far creature')


def is_trigger_cast(spec, step: dict) -> bool:
    from profile import CASTER
    return step.get('action') == 'cast' and step.get('actor') == CASTER and step.get('spell') == spec.trigger_spell


def fixtures(class_file: dict, spec, far: FarTarget, scenario: dict):
    from hits import creature_fixture
    from profile import CASTER
    casts = [index for index, step in enumerate(scenario['steps']) if is_trigger_cast(spec, step)]
    if len(casts) != 1:
        raise ValueError(f'{spec.spell} far_target needs exactly one cast of {spec.trigger_spell}, the caster moving '
                         f'once, not {len(casts)}')
    steps = []
    for index, step in enumerate(scenario['steps']):
        if index == casts[0]:
            steps += [{'action': 'relocate', 'actor': CASTER, 'dx': move} for move in far.moves]
            step = {**step, 'target': FAR}
        steps.append(step)
    scenario['steps'] = steps
    creature = {key: value for key, value in creature_fixture(class_file).items() if key != 'distance'}
    creature.update({'id': FAR, 'dx': far.dx, 'dy': 0})
    if far.entry is not None:
        creature['entry'] = far.entry
    scenario.setdefault('creatures', []).append(creature)
    moves = ', '.join(f'{move:g}' for move in far.moves)
    scenario['contract'] += (f' A second stationary creature, the far one (entry {creature["entry"]}), stands '
                             f'{far.dx:g} yd along x from the caster; right before the one cast of '
                             f'{spec.trigger_spell} the caster moves {moves} yd along x (relocate steps of at most '
                             f'{MOVE_LIMIT_YD:g} yd, {far.end_gap:g} yd short of the far creature\'s offset), and that '
                             f'cast targets the far creature instead of the dummy.')


def model(spec, far: FarTarget) -> dict:
    return {NAME: {'dx': far.dx, 'moves': list(far.moves), **({'entry': far.entry} if far.entry is not None else {}),
                   **({'reach': far.reach} if far.reach is not None else {})}}
