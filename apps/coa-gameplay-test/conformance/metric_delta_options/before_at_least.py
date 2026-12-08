from math import isfinite

NAME = 'before_at_least'
ORDER = 15


def parse(raw) -> float:
    if isinstance(raw, bool) or not isinstance(raw, (int, float)) or not isfinite(raw):
        raise ValueError(f'{NAME} is a number, the least before reading, not {raw!r}')
    return float(raw)


def check(spec, value: float | None):
    if value is None:
        return
    if spec.expected_gain is not None or spec.expected_ratio is not None or spec.before_expected is None \
            or spec.before_expected < value:
        raise ValueError(f'{spec.spell} {NAME} is a floor at or below before_expected, without an expected gain or '
                         f'ratio, which already judge the before reading as a floor')


def model(spec, value: float) -> dict:
    return {NAME: value}


def fixtures(class_file: dict, spec, value: float, scenario: dict):
    scenario['contract'] += (f' The before reading is judged as a floor: at least {value:g}, since its exact value is '
                             f'not stated.')
