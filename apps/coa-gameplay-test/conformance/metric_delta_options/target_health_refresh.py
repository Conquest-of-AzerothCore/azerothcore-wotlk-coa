from dataclasses import dataclass

NAME = 'target_health_refresh'
ORDER = 14
MIN_INTERVAL_MS = 1000
MAX_COUNT = 10


@dataclass(frozen=True)
class TargetHealthRefresh:
    every_ms: int
    count: int
    pct: int


def parse(raw) -> TargetHealthRefresh:
    if not isinstance(raw, dict) or set(raw) != {'every_ms', 'count', 'pct'} \
            or any(type(raw[key]) is not int for key in raw):
        raise ValueError(f'target_health_refresh is {{"every_ms", "count", "pct"}} integers, not {raw!r}')
    value = TargetHealthRefresh(raw['every_ms'], raw['count'], raw['pct'])
    if value.every_ms < MIN_INTERVAL_MS or not 1 <= value.count <= MAX_COUNT or not 1 <= value.pct <= 100:
        raise ValueError(f'target_health_refresh needs every_ms of at least {MIN_INTERVAL_MS}, a count of 1 to '
                         f'{MAX_COUNT} and a pct of 1 to 100, not {raw!r}')
    return value


def check(spec, value):
    from values import TARGET
    if value is not None and (spec.target != TARGET or spec.attack_swings):
        raise ValueError(f'{spec.spell} target_health_refresh restores the health of the dummy the trigger is cast '
                         f'at, without attack swings')


def after_trigger_steps(spec, value: TargetHealthRefresh, after: bool) -> list[dict]:
    from values import DUMMY_HEALTH, TARGET
    steps = []
    for index in range(value.count):
        steps += [{'action': 'wait', 'label': f'health refresh {index + 1} of {value.count}', 'ms': value.every_ms},
                  {'action': 'set_health', 'actor': TARGET, 'value': value.pct * DUMMY_HEALTH // 100}]
    return steps


def fixtures(class_file: dict, spec, value: TargetHealthRefresh, scenario: dict):
    scenario['contract'] += (f' After each cast of {spec.trigger_spell} the dummy\'s health is set to '
                             f'{value.pct}% of its maximum {value.count} times, {value.every_ms} ms apart (a precondition fixture '
                             f'that keeps the target alive through a long reading); the reading follows the last '
                             f'refresh by wait_ms.')


def model(spec, value: TargetHealthRefresh) -> dict:
    return {NAME: {'every_ms': value.every_ms, 'count': value.count, 'pct': value.pct}}
