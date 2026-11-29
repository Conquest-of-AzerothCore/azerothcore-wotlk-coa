NAME = 'after_setup_auras'
ORDER = 28
UNITS = ('caster', 'dummy')
KEYS = {'index', 'auras'}


def parse(raw) -> tuple[int, tuple[tuple[int, int, str, str], ...]]:
    auras = raw.get('auras') if isinstance(raw, dict) else None
    if not isinstance(raw, dict) or set(raw) != KEYS or type(raw['index']) is not int or raw['index'] < 0 \
            or not isinstance(auras, list) or not auras or any(
                not isinstance(aura, list) or len(aura) != 4 or type(aura[0]) is not int or aura[0] < 1
                or type(aura[1]) is not int or aura[1] < 1 or aura[2] not in UNITS or aura[3] not in UNITS
                for aura in auras):
        raise ValueError(f'after_setup_auras is {{"index": a setup cast index from 0, "auras": a non-empty list of '
                         f'[spell, stacks from 1, on, by] with on and by one of {UNITS}}}, not {raw!r}')
    if len({(aura[0], aura[2]) for aura in auras}) != len(auras):
        raise ValueError(f'after_setup_auras names a spell twice on one unit: {raw!r}')
    return raw['index'], tuple((aura[0], aura[1], aura[2], aura[3]) for aura in auras)


def check(spec, value):
    if value is None:
        return
    if not spec.setup_casts or spec.attack_swings or value[0] >= len(spec.setup_casts):
        raise ValueError(f'{spec.spell} after_setup_auras sets its auras after setup cast {value[0]} of a cast phase, '
                         f'which needs that many setup_casts and no attack_swings')


def setup_cast_steps(spec, value, index: int, after: bool) -> list[dict]:
    from behaviours import phase_aura_step
    at, auras = value
    return [phase_aura_step(aura) for aura in auras] if index == at else []


def fixtures(class_file: dict, spec, value, scenario: dict):
    at, auras = value
    scenario['contract'] += (f' Right after setup cast {at} ({spec.setup_casts[at]}) of each phase that makes the '
                             f'setup casts, a fixture sets '
                             + ', '.join(f'aura {spell} on the {on} by the {by} to {stacks} stacks'
                                         for spell, stacks, on, by in auras)
                             + ' (an aura the setup cast applied keeps its caster and duration).')


def model(spec, value) -> dict:
    at, auras = value
    return {NAME: {'index': at, 'auras': [list(aura) for aura in auras]}}
