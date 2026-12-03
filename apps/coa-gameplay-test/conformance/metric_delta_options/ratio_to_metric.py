NAME = 'ratio_to_metric'
ORDER = 25
JUDGED_MOMENTS = ('before', 'after', 'expired')
SUMMED = ('fields_sum', 'area_sum', 'ring_sum')
BEFORE_TRIGGER = 'before_trigger'
ZERO_BASE_BEFORE = 'zero_base_before'
FLAGS = ('increments', BEFORE_TRIGGER, ZERO_BASE_BEFORE)


def parse(raw) -> dict:
    if not isinstance(raw, dict) or set(raw) - {'metric', 'fields', *FLAGS} \
            or not isinstance(raw.get('metric'), str) or not isinstance(raw.get('fields', {}), dict) \
            or any(type(raw.get(flag, False)) is not bool for flag in FLAGS):
        raise ValueError(f'ratio_to_metric is {{"metric": name, "fields": {{...}}, "increments": bool, '
                         f'"{BEFORE_TRIGGER}": bool, "{ZERO_BASE_BEFORE}": bool}}, the read each judged reading is '
                         f'divided by, not {raw!r}')
    parsed = {'metric': raw['metric'], 'fields': dict(raw.get('fields', {}))}
    for flag in FLAGS:
        if raw.get(flag):
            parsed[flag] = True
    return parsed


def check(spec, base):
    if base is None:
        return
    if base['metric'] == spec.metric and base['fields'] == spec.fields:
        raise ValueError(f'{spec.spell} ratio_to_metric divides {spec.metric} by itself')
    combined = [name for name, _ in spec.options if name in SUMMED]
    if combined:
        raise ValueError(f'{spec.spell} ratio_to_metric cannot divide a summed reading ({combined})')
    if base.get(BEFORE_TRIGGER) and base.get('increments'):
        raise ValueError(f'{spec.spell} ratio_to_metric {BEFORE_TRIGGER} reads one base before the trigger cast, not '
                         f'the increments of a running total')
    if base.get(ZERO_BASE_BEFORE):
        from coverage import EVENT, metric_evidence
        if not base.get('increments') or metric_evidence().get(spec.metric) != EVENT:
            raise ValueError(f'{spec.spell} ratio_to_metric {ZERO_BASE_BEFORE} judges a before reading on a zero base '
                             f'as its numerator, which needs increments and an event total, not {spec.metric}')


def base_label(label: str) -> str:
    return f'{label} ratio base'


def fixtures(class_file: dict, spec, base: dict, scenario: dict):
    from behaviours import metric_delta_label
    from profile import measurement
    judged = {metric_delta_label(spec, moment) for moment in JUDGED_MOMENTS}
    steps = []
    phase_start = 0
    moved = 0
    for step in scenario['steps']:
        steps.append(step)
        if step.get('action') == 'assert' and step.get('label') in judged:
            read = measurement(base_label(step['label']), step['actor'], base['metric'], **base['fields'])
            trigger = trigger_cast_index(steps, phase_start, spec.trigger_spell) if base.get(BEFORE_TRIGGER) else None
            if trigger is None:
                steps.append(read)
            else:
                steps.insert(trigger, read)
                moved += 1
            phase_start = len(steps)
    if base.get(BEFORE_TRIGGER) and not moved:
        raise ValueError(f'{spec.spell} ratio_to_metric {BEFORE_TRIGGER} needs a cast of the trigger spell '
                         f'{spec.trigger_spell} before a judged reading')
    scenario['steps'] = steps
    if base.get(BEFORE_TRIGGER):
        scenario['contract'] += (f' Each judged reading is {spec.metric} {spec.fields} divided by {base["metric"]} '
                                 f'{base["fields"]}, read right before the cast of {spec.trigger_spell} that precedes '
                                 f'it in its phase (the unit the base reads does not outlive that cast), or right '
                                 f'after the reading in a phase without that cast.')
    else:
        scenario['contract'] += (f' Each judged reading is {spec.metric} {spec.fields} divided by {base["metric"]} '
                                 f'{base["fields"]} of the same unit, read right after it.')
    if base.get('increments'):
        scenario['contract'] += (' Both reads are running totals, so the after reading divides the increase of the '
                                 'measured total over the after phase by the increase of the base over it.')
    if base.get(ZERO_BASE_BEFORE):
        scenario['contract'] += (f' A before reading whose base reads 0 is judged as its {spec.metric} total itself '
                                 f'(no event without the spell is the control).')


def trigger_cast_index(steps: list[dict], start: int, spell: int) -> int | None:
    casts = [index for index in range(start, len(steps))
             if steps[index].get('action') == 'cast' and steps[index].get('spell') == spell]
    return casts[-1] if casts else None


def model(spec, base: dict) -> dict:
    from behaviours import metric_delta_label
    found = {'metric': base['metric'], 'fields': base['fields'],
             'bases': {metric_delta_label(spec, moment): base_label(metric_delta_label(spec, moment))
                       for moment in JUDGED_MOMENTS}}
    if base.get('increments'):
        found['increments'] = {'before': metric_delta_label(spec, 'before'), 'after': metric_delta_label(spec, 'after')}
    if base.get(ZERO_BASE_BEFORE):
        found[ZERO_BASE_BEFORE] = metric_delta_label(spec, 'before')
    return {NAME: found}


def run_values(values: dict, ratio: dict) -> dict:
    out = dict(values)
    for label, base in ratio['bases'].items():
        if label in out:
            divisor = values.get(base)
            if divisor == 0 and label == ratio.get(ZERO_BASE_BEFORE):
                continue
            out[label] = out[label] / divisor if divisor else None
    phases = ratio.get('increments')
    if phases is not None and phases['after'] in values:
        before, after = phases['before'], phases['after']
        readings = [values.get(label) for label in (before, base_label(before), base_label(after))]
        if None in readings:
            out[after] = None
        else:
            divisor = readings[2] - readings[1]
            out[after] = (values[after] - readings[0]) / divisor if divisor else None
    return {label: value for label, value in out.items() if value is not None}
