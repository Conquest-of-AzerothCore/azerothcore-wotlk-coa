NAME = 'after_setup_owned_auras'
ORDER = 29
KEYS = {'index', 'entry', 'auras'}
MAX_STACKS = 255


def parse(raw) -> tuple[int, int, tuple[tuple[int, int], ...]]:
    auras = raw.get('auras') if isinstance(raw, dict) else None
    if not isinstance(raw, dict) or set(raw) != KEYS or type(raw['index']) is not int or raw['index'] < 0 \
            or type(raw['entry']) is not int or raw['entry'] < 1 or not isinstance(auras, list) or not auras or any(
                not isinstance(aura, list) or len(aura) != 2 or type(aura[0]) is not int or aura[0] < 1
                or type(aura[1]) is not int or not 1 <= aura[1] <= MAX_STACKS for aura in auras):
        raise ValueError(f'{NAME} is {{"index": a setup cast index from 0, "entry": a creature entry, "auras": a '
                         f'non-empty list of [spell, stacks from 1 to {MAX_STACKS}]}}, not {raw!r}')
    if len({aura[0] for aura in auras}) != len(auras):
        raise ValueError(f'{NAME} names a spell twice: {raw!r}')
    return raw['index'], raw['entry'], tuple((aura[0], aura[1]) for aura in auras)


def check(spec, value):
    if value is None:
        return
    if not spec.setup_casts or spec.attack_swings or value[0] >= len(spec.setup_casts):
        raise ValueError(f'{spec.spell} {NAME} sets its auras after setup cast {value[0]} of a cast phase, which '
                         f'needs that many setup_casts and no attack_swings')


def setup_cast_steps(spec, value, index: int, after: bool) -> list[dict]:
    from profile import CASTER
    at, entry, auras = value
    return [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks, 'owned_entry': entry}
            for spell, stacks in auras] if index == at else []


def fixtures(class_file: dict, spec, value, scenario: dict):
    at, entry, auras = value
    scenario['contract'] += (f' Right after setup cast {at} ({spec.setup_casts[at]}) of each phase that makes the '
                             f'setup casts, a fixture sets '
                             + ', '.join(f'aura {spell} to {stacks} stacks' for spell, stacks in auras)
                             + f' on the caster\'s own creature {entry} that the setup cast summoned (the harness '
                               f'set_aura step with owned_entry).')


def model(spec, value) -> dict:
    at, entry, auras = value
    return {NAME: {'index': at, 'entry': entry, 'auras': [list(aura) for aura in auras]}}
