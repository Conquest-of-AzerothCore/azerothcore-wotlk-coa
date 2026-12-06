from dataclasses import dataclass, replace

NAME = 'after_trigger_swings'
ORDER = 52
KEYS = {'ms', 'min_swings', 'delay_ms'}
REQUIRED_KEYS = {'ms', 'min_swings'}
MIN_MS = 100
MAX_MS = 30000
WITNESS_METRIC = 'melee_attack_count'
MOMENTS = ('before', 'after')
EDGES = ('start', 'end')


@dataclass(frozen=True)
class AfterTriggerSwings:
    ms: int
    min_swings: int
    delay_ms: int = 0


def whole(value) -> bool:
    return type(value) is int


def parse(raw) -> AfterTriggerSwings:
    if not isinstance(raw, dict) or not REQUIRED_KEYS <= set(raw) <= KEYS:
        raise ValueError(f'after_trigger_swings is {{"ms": {MIN_MS}..{MAX_MS}, "min_swings": n}} with an optional '
                         f'"delay_ms", not {raw!r}')
    ms, least, delay = raw['ms'], raw['min_swings'], raw.get('delay_ms', 0)
    if not (whole(ms) and MIN_MS <= ms <= MAX_MS and whole(least) and least >= 1 and whole(delay) and delay >= 0):
        raise ValueError(f'after_trigger_swings needs ms in {MIN_MS}..{MAX_MS}, min_swings of at least 1 and '
                         f'delay_ms of at least 0, all whole numbers, not {raw!r}')
    return AfterTriggerSwings(ms, least, delay)


def check(spec, swings):
    if swings is None:
        return
    from behaviours import TARGET
    if spec.attack_swings or spec.gate_timing != 'between' or spec.setup_only_after or not spec.cast_in_before \
            or spec.trigger_only_after or spec.trigger_item is not None or spec.target != TARGET:
        raise ValueError(f'{spec.spell} after_trigger_swings has the caster melee the dummy after the trigger cast of '
                         f'both phases: a trigger cast at the dummy in both phases (cast_in_before, no '
                         f'trigger_only_after, setup_only_after or trigger item), the default gate timing and no '
                         f'attack_swings')


def witness_label(spec, moment: str, edge: str) -> str:
    from behaviours import metric_delta_label
    return f'{metric_delta_label(spec, moment)} after_trigger_swings {edge}'


def after_trigger_steps(spec, swings: AfterTriggerSwings, after: bool) -> list[dict]:
    from behaviours import TARGET
    from profile import CASTER, measurement
    moment = MOMENTS[after]
    steps = [{'action': 'wait', 'label': 'before the caster swings', 'ms': swings.delay_ms}] if swings.delay_ms else []
    return steps + [measurement(witness_label(spec, moment, 'start'), CASTER, WITNESS_METRIC),
                    {'action': 'attack', 'actor': CASTER, 'target': TARGET},
                    {'action': 'wait', 'label': 'the caster swings at the dummy', 'ms': swings.ms},
                    {'action': 'stop_attack', 'actor': CASTER},
                    measurement(witness_label(spec, moment, 'end'), CASTER, WITNESS_METRIC)]


def fixtures(class_file: dict, spec, swings: AfterTriggerSwings, scenario: dict):
    delay = f' {swings.delay_ms} ms after the trigger cast' if swings.delay_ms else ' right after the trigger cast'
    scenario['contract'] += (f' In both phases,{delay}, the caster melees the dummy for {swings.ms} ms (attack, wait, '
                             f'stop_attack); its {WITNESS_METRIC} is read before and after, and a phase with fewer '
                             f'than {swings.min_swings} swings voids the trial (unmeasured).')


def model(spec, swings: AfterTriggerSwings) -> dict:
    return {NAME: {'min_swings': swings.min_swings,
                   'witness': {moment: [witness_label(spec, moment, edge) for edge in EDGES]
                               for moment in MOMENTS}}}


def swing_counts(run, swings: dict) -> tuple[dict, str | None]:
    counts = {}
    for moment, (start_label, end_label) in swings['witness'].items():
        start, end = run.values.get(start_label), run.values.get(end_label)
        if start is None or end is None:
            return counts, f'{start_label if start is None else end_label} was not read'
        counts[moment] = end - start
    return counts, None


def verdict(verdict, run, swings: dict):
    counts, missing = swing_counts(run, swings)
    if missing is not None:
        return replace(verdict, status='unmeasured',
                       explanation=f'{verdict.explanation}; after_trigger_swings: {missing}: the trial is void')
    short = {moment: count for moment, count in counts.items() if count < swings['min_swings']}
    if short:
        swung = ', '.join(f'{count:g} times in the {moment} phase' for moment, count in short.items())
        return replace(verdict, status='unmeasured',
                       explanation=f'{verdict.explanation}; after_trigger_swings: the caster swung {swung}, fewer '
                                   f'than {swings["min_swings"]}: the trial is void')
    return replace(verdict, explanation=f'{verdict.explanation}; the caster swung {counts["before"]:g} and '
                                        f'{counts["after"]:g} times after the trigger')
