NAME = 'airborne_before_reading'
ORDER = 16
FLAG = 'falling'
MAXIMUM_MS = 10000


def parse(raw) -> tuple[int, int]:
    if not isinstance(raw, dict) or set(raw) != {'airborne_ms', 'landed_ms'} or not all(
            type(raw[key]) is int and 0 < raw[key] <= MAXIMUM_MS for key in raw):
        raise ValueError(f'airborne_before_reading is {{"airborne_ms": 1..{MAXIMUM_MS}, "landed_ms": '
                         f'1..{MAXIMUM_MS}}}, not {raw!r}')
    return raw['airborne_ms'], raw['landed_ms']


def check(spec, value):
    from profile import CASTER
    if value is not None and (spec.measure_actor != CASTER or spec.attack_swings
                              or spec.expiry_wait_ms is not None):
        raise ValueError(f'{spec.spell} airborne_before_reading frames the before and after readings of the caster\'s '
                         f'own scenario: no attack swings and no expiry reading')


def fixtures(class_file: dict, spec, value: tuple[int, int], scenario: dict):
    from behaviours import metric_delta_label
    from hits import MAX_ACCELERATED_SCENARIO_MS, timed
    from profile import CASTER
    airborne_ms, landed_ms = value
    reads = {metric_delta_label(spec, moment) for moment in ('before', 'after')}
    steps, framed = [], 0
    for step in scenario['steps']:
        if step.get('label') in reads:
            steps += [{'action': 'set_moving', 'actor': CASTER, 'enabled': True, 'flag': FLAG},
                      {'action': 'wait', 'label': 'airborne', 'ms': airborne_ms},
                      {'action': 'set_moving', 'actor': CASTER, 'enabled': False, 'flag': FLAG},
                      {'action': 'wait', 'label': 'landed', 'ms': landed_ms}]
            framed += 1
        steps.append(step)
    if framed != 2:
        raise ValueError(f'{spec.spell} airborne_before_reading finds {framed} judged readings, not a before and an '
                         f'after one')
    scenario['steps'] = steps
    scenario['contract'] += (f' Right before each judged reading the caster holds the native {FLAG} movement flag for '
                             f'{airborne_ms} ms (harness set_moving, a precondition fixture: the socketless harness '
                             f'session sends no client fall), clears it and waits {landed_ms} ms, so a server check of '
                             f'the flag sees the caster airborne and then landed in both phases.')
    scenario.pop('timeout_ms', None)
    timed(scenario, sum(step['ms'] for step in scenario['steps'] if step['action'] == 'wait'),
          MAX_ACCELERATED_SCENARIO_MS)


def model(spec, value: tuple[int, int]) -> dict:
    return {NAME: {'airborne_ms': value[0], 'landed_ms': value[1]}}
