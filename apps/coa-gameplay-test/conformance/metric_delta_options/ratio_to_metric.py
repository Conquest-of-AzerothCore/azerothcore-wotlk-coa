NAME = 'ratio_to_metric'
ORDER = 25
JUDGED_MOMENTS = ('before', 'after', 'expired')
SUMMED = ('fields_sum', 'area_sum', 'ring_sum')
KEYS = {'metric', 'fields', 'increments', 'sum_fields'}


def parse(raw) -> dict:
    if not isinstance(raw, dict) or set(raw) - KEYS \
            or not isinstance(raw.get('metric'), str) or not isinstance(raw.get('fields', {}), dict) \
            or type(raw.get('increments', False)) is not bool \
            or not isinstance(raw.get('sum_fields', {}), dict) or raw.get('sum_fields') == {}:
        raise ValueError(f'ratio_to_metric is {{"metric": name, "fields": {{...}}, "increments": bool, "sum_fields": '
                         f'{{...}}}}, the read each judged reading is divided by, not {raw!r}')
    parsed = {'metric': raw['metric'], 'fields': dict(raw.get('fields', {}))}
    if raw.get('increments'):
        parsed['increments'] = True
    if 'sum_fields' in raw:
        parsed['sum_fields'] = dict(raw['sum_fields'])
    return parsed


def check(spec, base):
    if base is None:
        return
    if base['metric'] == spec.metric and base['fields'] == spec.fields:
        raise ValueError(f'{spec.spell} ratio_to_metric divides {spec.metric} by itself')
    combined = [name for name, _ in spec.options if name in SUMMED]
    if combined:
        raise ValueError(f'{spec.spell} ratio_to_metric cannot divide a summed reading ({combined})')
    if 'sum_fields' in base:
        if base['sum_fields'] == base['fields'] or (base['metric'] == spec.metric
                                                    and base['sum_fields'] == spec.fields):
            raise ValueError(f'{spec.spell} ratio_to_metric sum_fields names a second read of the base metric, not '
                             f'the base itself or the measured reading')
        if base.get('increments'):
            raise ValueError(f'{spec.spell} ratio_to_metric sums its divisor or divides increments, not both')


def base_label(label: str) -> str:
    return f'{label} ratio base'


def sum_label(label: str) -> str:
    return f'{label} ratio base part'


def fixtures(class_file: dict, spec, base: dict, scenario: dict):
    from behaviours import metric_delta_label
    from profile import measurement
    judged = {metric_delta_label(spec, moment) for moment in JUDGED_MOMENTS}
    steps = []
    for step in scenario['steps']:
        steps.append(step)
        if step.get('action') == 'assert' and step.get('label') in judged:
            steps.append(measurement(base_label(step['label']), step['actor'], base['metric'], **base['fields']))
            if 'sum_fields' in base:
                steps.append(measurement(sum_label(step['label']), step['actor'], base['metric'],
                                         **base['sum_fields']))
    scenario['steps'] = steps
    if 'sum_fields' in base:
        scenario['contract'] += (f' Each judged reading is {spec.metric} {spec.fields} divided by the sum of '
                                 f'{base["metric"]} {base["fields"]} and {base["metric"]} {base["sum_fields"]} of '
                                 f'the same unit, read right after it.')
    else:
        scenario['contract'] += (f' Each judged reading is {spec.metric} {spec.fields} divided by {base["metric"]} '
                                 f'{base["fields"]} of the same unit, read right after it.')
    if base.get('increments'):
        scenario['contract'] += (' Both reads are running totals, so the after reading divides the increase of the '
                                 'measured total over the after phase by the increase of the base over it.')


def model(spec, base: dict) -> dict:
    from behaviours import metric_delta_label
    found = {'metric': base['metric'], 'fields': base['fields'],
             'bases': {metric_delta_label(spec, moment): base_label(metric_delta_label(spec, moment))
                       for moment in JUDGED_MOMENTS}}
    if base.get('increments'):
        found['increments'] = {'before': metric_delta_label(spec, 'before'), 'after': metric_delta_label(spec, 'after')}
    if 'sum_fields' in base:
        found['sum_fields'] = base['sum_fields']
        found['parts'] = {metric_delta_label(spec, moment): sum_label(metric_delta_label(spec, moment))
                          for moment in JUDGED_MOMENTS}
    return {NAME: found}


def run_values(values: dict, ratio: dict) -> dict:
    out = dict(values)
    parts = ratio.get('parts', {})
    for label, base in ratio['bases'].items():
        if label in out:
            divisor = values.get(base)
            if label in parts:
                part = values.get(parts[label])
                divisor = None if divisor is None or part is None else divisor + part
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
