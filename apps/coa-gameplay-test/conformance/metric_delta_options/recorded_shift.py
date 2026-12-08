NAME = 'recorded_shift'
ORDER = 27
MAX_SHIFT_YD = 20
KEYS = {'index', 'dx', 'health', 'mana'}
MANA = 0


def whole(value) -> bool:
    return type(value) is int


def parse(raw) -> dict:
    if not isinstance(raw, dict) or not {'index', 'dx'} <= set(raw) <= KEYS:
        raise ValueError(f'{NAME} is {{"index": a setup cast index from 0, "dx": yards, "health"?: points, '
                         f'"mana"?: points}}, not {raw!r}')
    index, dx = raw['index'], raw['dx']
    if not whole(index) or index < 0:
        raise ValueError(f'{NAME} index is a setup cast index from 0, not {index!r}')
    if isinstance(dx, bool) or not isinstance(dx, (int, float)) or not 0 < abs(dx) <= MAX_SHIFT_YD:
        raise ValueError(f'{NAME} dx is nonzero and at most {MAX_SHIFT_YD} yd, not {dx!r}')
    health, mana = raw.get('health'), raw.get('mana')
    if health is not None and (not whole(health) or health < 1):
        raise ValueError(f'{NAME} health is a whole number of points from 1, not {health!r}')
    if mana is not None and (not whole(mana) or mana < 0):
        raise ValueError(f'{NAME} mana is a whole number of points from 0, not {mana!r}')
    return {'index': index, 'dx': float(dx), **({'health': health} if health is not None else {}),
            **({'mana': mana} if mana is not None else {})}


def check(spec, value):
    if value is None:
        return
    if (not spec.setup_in_before or spec.cast_in_before or value['index'] >= len(spec.setup_casts)
            or spec.attack_swings or spec.gate_timing != 'between' or spec.setup_only_after):
        raise ValueError(f'{spec.spell} {NAME} shifts the caster around setup cast {value["index"]} in both phases: '
                         f'setup_in_before, cast_in_before false, that many setup_casts, gate_timing between and no '
                         f'swings')
    if 'health' in value and (spec.caster_health is None or value['health'] > spec.caster_health[1]
                              or value['health'] == spec.caster_health[0]):
        raise ValueError(f'{spec.spell} {NAME} presets the health away from the caster_health the setup cast '
                         f'records, within its maximum')
    if 'mana' in value and (spec.cast_power is None or spec.phase_power is not None):
        raise ValueError(f'{spec.spell} {NAME} presets the mana after a setup cast made at the entry\'s cast_power')


def phase_steps(spec, value: dict, after: bool) -> list[dict]:
    from profile import CASTER
    return [{'action': 'relocate', 'actor': CASTER, 'dx': value['dx']}]


def setup_cast_steps(spec, value: dict, index: int, after: bool) -> list[dict]:
    from profile import CASTER
    if index != value['index']:
        return []
    return ([{'action': 'relocate', 'actor': CASTER, 'dx': -value['dx']}]
            + ([{'action': 'set_health', 'actor': CASTER, 'value': value['health']}] if 'health' in value else [])
            + ([{'action': 'set_power', 'actor': CASTER, 'power': MANA, 'value': value['mana']}]
               if 'mana' in value else []))


def fixtures(class_file: dict, spec, value: dict, scenario: dict):
    presets = [f'its {name} is set to {value[name]}' for name in ('health', 'mana') if name in value]
    scenario['contract'] += (f' Each phase starts by moving the caster {value["dx"]:g} yd along x, so setup cast '
                             f'{value["index"]} ({spec.setup_casts[value["index"]]}) is made there; right after it '
                             f'the caster moves back to where the phase started'
                             + (f' and {" and ".join(presets)}' if presets else '')
                             + ', in both phases, so the treatment cast is the only difference between them.')


def model(spec, value: dict) -> dict:
    return {NAME: dict(value)}
