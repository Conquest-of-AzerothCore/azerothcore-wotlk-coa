from dataclasses import dataclass, replace

NAME = 'aura_state_before_trigger'
ORDER = 31
METRIC = 'has_aura_state'
UNITS = ('caster', 'dummy')
KEYS = {'unit', 'state', 'expected', 'wait_ms'}
MINIMUM_WAIT_MS = 100
MAXIMUM_WAIT_MS = 5000
MAXIMUM_STATE = 32


@dataclass(frozen=True)
class AuraStateRead:
    unit: str
    state: int
    expected: int
    wait_ms: int


def whole(value, low: int, high: int) -> bool:
    return type(value) is int and low <= value <= high


def parse(raw) -> AuraStateRead:
    if not isinstance(raw, dict) or set(raw) != KEYS or raw['unit'] not in UNITS \
            or not whole(raw['state'], 1, MAXIMUM_STATE) or not whole(raw['expected'], 0, 1) \
            or not whole(raw['wait_ms'], MINIMUM_WAIT_MS, MAXIMUM_WAIT_MS):
        raise ValueError(f'{NAME} is {{"unit": one of {UNITS}, "state": AuraStateType 1-{MAXIMUM_STATE}, '
                         f'"expected": 0 or 1, "wait_ms": {MINIMUM_WAIT_MS}-{MAXIMUM_WAIT_MS}}}, not {raw!r}')
    return AuraStateRead(raw['unit'], raw['state'], raw['expected'], raw['wait_ms'])


def check(spec, read):
    if read is not None and spec.attack_swings:
        raise ValueError(f'{spec.spell} {NAME} reads before a trigger cast, not before attack_swings')


def phases(spec) -> tuple[str, ...]:
    from metric_delta_options.before_trigger_reads import phases as cast_phases
    return cast_phases(spec)


def read_label(spec, read: AuraStateRead, phase: str) -> str:
    return f'{spec.spell} {NAME} {read.unit} {read.state} {phase}'


def fixtures(class_file: dict, spec, read: AuraStateRead, scenario: dict):
    from metric_delta_options.before_trigger_reads import trigger_cast_indices
    from profile import CASTER, measurement
    active = phases(spec)
    casts = trigger_cast_indices(spec, scenario['steps'])
    if len(casts) != len(active):
        raise ValueError(f'{spec.spell} {NAME} expected {len(active)} trigger casts of {spec.trigger_spell}, found '
                         f'{len(casts)}')
    insert_at = dict(zip(casts, active))
    steps = []
    for index, step in enumerate(scenario['steps']):
        if index in insert_at:
            steps += [{'action': 'wait', 'label': f'{NAME} settle', 'ms': read.wait_ms},
                      measurement(read_label(spec, read, insert_at[index]), CASTER, METRIC, target=read.unit,
                                  aura_state=read.state)]
        steps.append(step)
    scenario['steps'] = steps
    scenario['contract'] += (f' Immediately before the trigger cast of each phase that makes it, after its fixture '
                             f'steps, {read.wait_ms} ms pass and AuraState {read.state} on the {read.unit} is read and '
                             f'judged {"present" if read.expected else "absent"}: a precondition check, so a mismatch '
                             f'voids the trial.')


def model(spec, read: AuraStateRead) -> dict:
    return {NAME: {'unit': read.unit, 'state': read.state, 'expected': read.expected, 'wait_ms': read.wait_ms,
                   'read_labels': {phase: read_label(spec, read, phase) for phase in phases(spec)}}}


def verdict(verdict, run, model: dict):
    off = [(phase, run.values.get(label)) for phase, label in model['read_labels'].items()
           if run.values.get(label) is None or (run.values.get(label) > 0) != bool(model['expected'])]
    if not off:
        return verdict
    detail = ', '.join(f'{value} in the {phase} phase' for phase, value in off)
    return replace(verdict, status='unmeasured',
                   explanation=f'{verdict.explanation}; before the trigger cast AuraState {model["state"]} on the '
                               f'{model["unit"]} read {detail} (expected '
                               f'{"present" if model["expected"] else "absent"}), so the precondition did not hold')
