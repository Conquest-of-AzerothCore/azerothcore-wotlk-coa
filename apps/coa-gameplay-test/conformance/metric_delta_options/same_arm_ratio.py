from dataclasses import replace

NAME = 'same_arm_ratio'
ORDER = 26
MOMENTS = ('before', 'after')
KEYS = {'metric', 'fields', 'ratio', 'tolerance', 'least', 'source'}
OPTIONAL = {'main_below', 'parts'}


def number(raw, name: str, positive: bool = True) -> float:
    if isinstance(raw, bool) or not isinstance(raw, (int, float)) or (raw <= 0 if positive else raw < 0):
        raise ValueError(f'same_arm_ratio {name} is a {"positive" if positive else "non-negative"} number, '
                         f'not {raw!r}')
    return float(raw)


def parse(raw) -> dict:
    required = KEYS - {'tolerance'} if isinstance(raw, dict) and 'parts' in raw else KEYS
    if not isinstance(raw, dict) or not required <= set(raw) or set(raw) - required - OPTIONAL:
        raise ValueError(f'same_arm_ratio is {{"metric", "fields", "ratio", "tolerance", "least", "source"}} '
                         f'with an optional "main_below", or with "parts" in place of "tolerance", not {raw!r}')
    if not isinstance(raw['metric'], str) or not raw['metric'] or not isinstance(raw['fields'], dict):
        raise ValueError(f'same_arm_ratio reads a metric name with its fields, not {raw["metric"]!r} '
                         f'{raw["fields"]!r}')
    if not isinstance(raw['source'], str) or not raw['source'].strip():
        raise ValueError('same_arm_ratio source cites the tooltip or data line that states the ratio')
    parsed = {'metric': raw['metric'], 'fields': dict(raw['fields']), 'ratio': number(raw['ratio'], 'ratio')}
    if 'parts' in raw:
        if type(raw['parts']) is not int or raw['parts'] < 2 or parsed['ratio'] >= 1:
            raise ValueError(f'same_arm_ratio parts is a whole number of at least 2 for a rate below 1, not '
                             f'{raw["parts"]!r} at {raw["ratio"]!r}')
    else:
        parsed['tolerance'] = number(raw['tolerance'], 'tolerance', positive=False)
    parsed.update(least=number(raw['least'], 'least'), source=raw['source'])
    if 'main_below' in raw:
        parsed['main_below'] = number(raw['main_below'], 'main_below')
    if 'parts' in raw:
        parsed['parts'] = raw['parts']
    return parsed


def pooled(model: dict | None) -> bool:
    return (model or {}).get(NAME, {}).get('pooled_parts', 1) > 1


def check(spec, value):
    if value is None:
        return
    if value['metric'] == spec.metric and value['fields'] == spec.fields:
        raise ValueError(f'{spec.spell} same_arm_ratio reads a second metric, not the entry\'s own '
                         f'{spec.metric} {spec.fields}')
    if spec.expected_ratio is not None:
        raise ValueError(f'{spec.spell} same_arm_ratio judges the after arm\'s own gains and replaces '
                         f'expected_ratio, which relates the arms')


def labels(spec) -> dict[str, str]:
    from behaviours import metric_delta_label
    return {moment: f'{metric_delta_label(spec, moment)} same_arm_ratio part' for moment in MOMENTS}


def fixtures(class_file: dict, spec, value: dict, scenario: dict):
    from behaviours import metric_delta_label
    from profile import measurement
    names = labels(spec)
    reads = {metric_delta_label(spec, moment): measurement(names[moment], spec.measure_actor, value['metric'],
                                                           **value['fields'])
             for moment in MOMENTS}
    scenario['steps'] = [step for original in scenario['steps']
                         for step in (original, *((reads[original['label']],)
                                                  if original.get('label') in reads else ()))]
    fields = f' {value["fields"]}' if value['fields'] else ''
    judged = (f'summed over {value["parts"]} identical parts, the summed gain of the reading over the summed gain of '
              f'that metric is a rate whose 99% Wilson interval is judged against {value["ratio"]:g} inside the larger '
              f'of 5% of it and 2 points' if 'parts' in value else
              f'the gain of the reading divided by the gain of that metric is judged against {value["ratio"]:g} '
              f'within {value["tolerance"]:g}')
    scenario['contract'] += (f' Same-arm ratio: right after each reading, {value["metric"]}{fields} '
                             f'is read at the same moment; between the before and the after reading '
                             f'(the after arm), {judged} ({value["source"]}), with a '
                             f'gain of at least {value["least"]:g} of that metric'
                             + (' in each part' if 'parts' in value else '')
                             + (f' and an after reading below {value["main_below"]:g}'
                                if 'main_below' in value else '') + '.')


def model(spec, value: dict) -> dict:
    from behaviours import metric_delta_label
    recorded = {**value, 'parts': labels(spec),
                'reads': {moment: metric_delta_label(spec, moment) for moment in MOMENTS}}
    if 'parts' not in value:
        return {NAME: recorded}
    return {NAME: {**recorded, 'pooled_parts': value['parts']}, 'parts': value['parts']}


def verdict(verdict, run, recorded: dict):
    values = run.values
    labels_needed = [*recorded['reads'].values(), *recorded['parts'].values()]
    missing = [label for label in labels_needed if values.get(label) is None]
    if missing:
        return replace(verdict, status='unmeasured', explanation=f'same-arm ratio: {", ".join(missing)} missing')
    main = [float(values[recorded['reads'][moment]]) for moment in MOMENTS]
    part = [float(values[recorded['parts'][moment]]) for moment in MOMENTS]
    gain, base = main[1] - main[0], part[1] - part[0]
    ratio, tolerance = recorded['ratio'], recorded.get('tolerance')
    text = (f'same-arm ratio: reading {main[0]:g} then {main[1]:g} (gain {gain:g}), {recorded["metric"]} '
            f'{part[0]:g} then {part[1]:g} (gain {base:g})')
    if base < recorded['least']:
        return replace(verdict, status='unmeasured',
                       explanation=f'{text}: a {recorded["metric"]} gain below the stated {recorded["least"]:g}')
    if 'main_below' in recorded and main[1] >= recorded['main_below']:
        return replace(verdict, status='unmeasured',
                       explanation=f'{text}: the after reading reached the stated bound {recorded["main_below"]:g}')
    if 'pooled_parts' in recorded:
        return replace(verdict, detail={**(verdict.detail or {}), 'same_arm_gains': [gain, base]},
                       explanation=f'{verdict.explanation}; {text}')
    measured = gain / base
    status = 'ok' if abs(measured - ratio) <= tolerance else 'alert'
    return replace(verdict, status=status, measured=measured, expected=ratio, low=ratio - tolerance,
                   high=ratio + tolerance, detail={**(verdict.detail or {}), 'same_arm_gains': [gain, base]},
                   explanation=f'{text}: {measured:.4g} against {ratio:g} within {tolerance:g} '
                               f'({recorded["source"]})')


def pooled_verdict(base, verdicts: list, recorded: dict):
    from compare import banded_rate, rate_judgement
    failed = [(index, verdict) for index, verdict in enumerate(verdicts, start=1) if verdict.status != 'ok']
    if failed:
        index, worst = next(((index, verdict) for index, verdict in failed if verdict.status == 'alert'), failed[0])
        return replace(base, status=worst.status, measured=worst.measured, expected=worst.expected,
                       explanation=f'same-arm ratio part {index} of {len(verdicts)}: {worst.explanation}')
    gains = [verdict.detail['same_arm_gains'] for verdict in verdicts]
    events, trials = sum(gain for gain, _ in gains), sum(count for _, count in gains)
    ratio = recorded['ratio']
    text = (f'same-arm ratio pooled over {len(verdicts)} parts: reading gains {[gain for gain, _ in gains]} over '
            f'{recorded["metric"]} gains {[count for _, count in gains]}, {events:g} of {trials:g}')
    if any(not float(value).is_integer() for pair in gains for value in pair) \
            or any(not 0 <= gain <= count for gain, count in gains):
        return replace(base, status='unmeasured',
                       explanation=f'{text}: a part\'s gains are not a whole count of events within its trials')
    status, low, high, why = rate_judgement(events, trials, 0, ratio)
    status, low, high, why = banded_rate(status, low, high, ratio, why)
    return replace(base, status=status, measured=events / trials if trials else None, expected=ratio, low=low,
                   high=high, detail={**(base.detail or {}), 'same_arm_gains': [events, trials],
                                      'same_arm_parts': [list(pair) for pair in gains]},
                   explanation=f'{text}: {why} ({recorded["source"]})')
