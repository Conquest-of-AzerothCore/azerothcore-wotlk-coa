from dataclasses import replace

NAME = 'monotone'
ORDER = 11
EXPIRE_WAIT_LABEL = 'let the first effect fully expire'
EXPIRE_WAIT_LABELS = (EXPIRE_WAIT_LABEL, 'let the first phase fully expire')
SERIES = ('levels', 'waits')


def parse(raw) -> dict:
    series = next((key for key in SERIES if isinstance(raw, dict) and key in raw), None)
    if series is None or set(raw) != {series, 'cumulative'} or not isinstance(raw['cumulative'], bool) \
            or not isinstance(raw[series], list) or not raw[series] \
            or not all(isinstance(level, int) and not isinstance(level, bool) for level in raw[series]):
        raise ValueError(f'monotone is {{"levels": [power, ...], "cumulative": true|false}} or {{"waits": [ms, ...], '
                         f'"cumulative": true|false}}, not {raw!r}')
    return {series: tuple(raw[series]), 'cumulative': raw['cumulative']}


def check(spec, monotone):
    if monotone is None:
        return
    if 'waits' in monotone:
        check_waits(spec, monotone['waits'])
        return
    if spec.phase_power is None:
        raise ValueError(f'{spec.spell} monotone raises the phase power, so it needs phase_power')
    _, control, first = spec.phase_power
    powers = (control, first, *monotone['levels'])
    if any(low >= high for low, high in zip(powers, powers[1:])):
        raise ValueError(f'{spec.spell} monotone levels {list(powers)} must rise strictly from the control')
    if spec.expiry_wait_ms is not None or spec.attack_swings or spec.gate_timing != 'between':
        raise ValueError(f'{spec.spell} monotone repeats the plain treatment phase only')


def check_waits(spec, waits: tuple[int, ...]):
    if len(spec.setup_casts) != 1 or spec.setup_wait_ms <= 0:
        raise ValueError(f'{spec.spell} monotone waits lengthen the wait after its one setup cast, so it needs one '
                         f'setup cast and a positive setup_wait_ms')
    times = (spec.setup_wait_ms, *waits)
    if any(low >= high for low, high in zip(times, times[1:])):
        raise ValueError(f'{spec.spell} monotone waits {list(times)} must rise strictly from setup_wait_ms')
    if spec.phase_power is not None or spec.expiry_wait_ms is not None or spec.attack_swings \
            or spec.gate_timing != 'between':
        raise ValueError(f'{spec.spell} monotone waits repeat the plain treatment phase only, without phase_power')


def level_label(spec, level: int) -> str:
    from behaviours import metric_delta_label
    return f'{metric_delta_label(spec, "level")} {level}'


def wait_label(spec, wait: int) -> str:
    from behaviours import metric_delta_label
    return f'{metric_delta_label(spec, "wait")} {wait}'


def waits_fixtures(spec, monotone: dict, scenario: dict):
    from behaviours import metric_delta_label
    steps = scenario['steps']
    after_label = metric_delta_label(spec, 'after')
    after = next(index for index, step in enumerate(steps) if step.get('label') == after_label)
    start = max(index for index, step in enumerate(steps[:after]) if step.get('label') in EXPIRE_WAIT_LABELS)
    block = steps[start:after + 1]
    held = [index for index, step in enumerate(block)
            if step.get('action') == 'wait' and 'label' not in step and step.get('ms') == spec.setup_wait_ms]
    if len(held) != 1:
        raise ValueError(f'{spec.spell} monotone waits find {len(held)} setup waits of {spec.setup_wait_ms} ms in the '
                         f'treatment phase, not one')
    added = []
    for wait in monotone['waits']:
        for index, step in enumerate(block):
            if index == held[0]:
                step = {**step, 'ms': wait}
            elif step.get('label') == after_label:
                step = {**step, 'label': wait_label(spec, wait)}
            added.append(step)
    scenario['steps'] = steps[:after + 1] + added + steps[after + 1:]
    from behaviours import METRIC_DELTA_UNTIMED_WAIT_MS
    from hits import MAX_ACCELERATED_SCENARIO_MS, timed
    waited = sum(step['ms'] for step in scenario['steps'] if step['action'] == 'wait')
    if 'timeout_ms' in scenario or waited > METRIC_DELTA_UNTIMED_WAIT_MS:
        timed(scenario, waited, MAX_ACCELERATED_SCENARIO_MS)
    scenario['contract'] += (f' The treatment phase is repeated with the wait after its setup cast set to '
                             f'{list(monotone["waits"])} ms after the after reading; the readings at the control, at '
                             f'{spec.setup_wait_ms} ms and at each wait must rise strictly'
                             + (', each phase judged by its own increase of the cumulative metric'
                                if monotone['cumulative'] else '') + '.')


def fixtures(class_file: dict, spec, monotone: dict, scenario: dict):
    from behaviours import metric_delta_label
    if 'waits' in monotone:
        waits_fixtures(spec, monotone, scenario)
        return
    steps = scenario['steps']
    after_label = metric_delta_label(spec, 'after')
    after = next(index for index, step in enumerate(steps) if step.get('label') == after_label)
    start = max(index for index, step in enumerate(steps[:after]) if step.get('label') == EXPIRE_WAIT_LABEL)
    power, _, first = spec.phase_power
    block = steps[start:after + 1]
    added = []
    for level in monotone['levels']:
        for step in block:
            if step.get('action') == 'set_power' and step.get('power') == power and step.get('value') == first:
                step = {**step, 'value': level}
            elif step.get('label') == after_label:
                step = {**step, 'label': level_label(spec, level)}
            added.append(step)
    scenario['steps'] = steps[:after + 1] + added + steps[after + 1:]
    scenario['contract'] += (f' The treatment phase is repeated at power {list(monotone["levels"])} (power type '
                             f'{power}) after the after reading; the readings at the control, at {first} and at '
                             f'each level must rise strictly' + (', each phase judged by its own increase of the '
                                                                 'cumulative metric' if monotone['cumulative']
                                                                 else '') + '.')


def model(spec, monotone: dict) -> dict:
    from behaviours import metric_delta_label
    if 'waits' in monotone:
        return {NAME: {'waits': [spec.setup_wait_ms, *monotone['waits']], 'cumulative': monotone['cumulative'],
                       'labels': [metric_delta_label(spec, 'before'), metric_delta_label(spec, 'after'),
                                  *(wait_label(spec, wait) for wait in monotone['waits'])]}}
    _, control, first = spec.phase_power
    return {NAME: {'powers': [control, first, *monotone['levels']], 'cumulative': monotone['cumulative'],
                   'labels': [metric_delta_label(spec, 'before'), metric_delta_label(spec, 'after'),
                              *(level_label(spec, level) for level in monotone['levels'])]}}


def verdict(verdict, run, monotone: dict):
    from compare import missing_measurement
    reads = [run.values.get(label) for label in monotone['labels']]
    missing = next((label for label, value in zip(monotone['labels'], reads) if value is None), None)
    if missing is not None:
        return replace(verdict, status='alert', explanation=missing_measurement(run, missing))
    phases = ([reads[0], *(high - low for low, high in zip(reads, reads[1:]))] if monotone['cumulative']
              else reads)
    rising = all(low < high for low, high in zip(phases, phases[1:]))
    if 'waits' in monotone:
        pairs = ', '.join([f'{phases[0]:g} in the control'] +
                          [f'{value:g} after {wait} ms' for wait, value in zip(monotone['waits'], phases[1:])])
    else:
        pairs = ', '.join(f'{value:g} at power {power}' for power, value in zip(monotone['powers'], phases))
    return replace(verdict, status='ok' if rising else 'alert', measured=phases[-1], expected=None, low=None,
                   high=None, explanation=f'per phase {pairs}; judged strictly rising from the control (no amount '
                                          f'stated, the plain before/after bands are not applied): '
                                          f'{"rising" if rising else "not rising"}')
