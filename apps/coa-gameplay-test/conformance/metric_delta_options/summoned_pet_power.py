from profile import CASTER

NAME = 'summoned_pet_power'
ORDER = 28
MAX_POWER = 6


def parse(raw) -> dict:
    if not isinstance(raw, dict) or set(raw) != {'power', 'value'} or any(
            isinstance(raw[key], bool) or not isinstance(raw[key], int) for key in raw) \
            or not 0 <= raw['power'] <= MAX_POWER or raw['value'] < 0:
        raise ValueError(f'summoned_pet_power is {{"power": 0 to {MAX_POWER}, "value": a non-negative whole number}}, '
                         f'not {raw!r}')
    return raw


def check(spec, value):
    if value is None:
        return
    if not spec.setup_casts:
        raise ValueError(f'{spec.spell} summoned_pet_power sets the power of the pet that a setup cast summons, which '
                         f'needs setup_casts')
    if dict(spec.options).get('tamed_pet') is not None:
        raise ValueError(f'{spec.spell} summoned_pet_power is for a summoned pet; a tamed pet sets its own power')


def setup_cast_steps(spec, value: dict, index: int, after: bool) -> list[dict]:
    if index != len(spec.setup_casts) - 1:
        return []
    return [{'action': 'set_power', 'actor': CASTER, 'pet': True, 'power': value['power'], 'value': value['value']}]


def fixtures(class_file: dict, spec, value: dict, scenario: dict):
    scenario['contract'] += (f' After the last setup cast of each phase the current pet\'s power {value["power"]} is '
                             f'set to {value["value"]} (harness set_power on the pet, which fails the run without a '
                             f'current pet), before the trigger and the read.')


def model(spec, value: dict) -> dict:
    return {NAME: value}
