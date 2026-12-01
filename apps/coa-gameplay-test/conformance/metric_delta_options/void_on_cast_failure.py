from dataclasses import replace

NAME = 'void_on_cast_failure'
ORDER = 27


def parse(raw) -> bool | tuple[tuple[int, int], ...]:
    if raw is True:
        return raw
    pairs = raw.get('except') if isinstance(raw, dict) and set(raw) == {'except'} else None
    if not isinstance(pairs, list) or not pairs \
            or any(not isinstance(pair, list) or len(pair) != 2
                   or any(type(number) is not int or number < 1 for number in pair) for pair in pairs) \
            or len({tuple(pair) for pair in pairs}) != len(pairs):
        raise ValueError(f'void_on_cast_failure is true or {{"except": [[spell, reason], ...]}} with distinct, '
                         f'positive pairs, not {raw!r}')
    return tuple(tuple(pair) for pair in pairs)


def check(spec, value):
    if value is not None and spec.metric == 'cast_failure':
        raise ValueError(f'{spec.spell} void_on_cast_failure voids a trial for a refused setup or step cast, and a '
                         f'cast_failure entry judges the cast itself')


def fixtures(class_file: dict, spec, value, scenario: dict):
    scenario['contract'] += (' A refused setup or step cast (a native SMSG_CAST_FAILED in the result) voids the '
                             'trial: the verdict is unmeasured, never ok or alert.')
    if value is not True:
        from compare import cast_result_name
        named = ', '.join(f'{spell} refused with {cast_result_name(reason)}' for spell, reason in value)
        scenario['contract'] += (f' Named refusals that the fixture itself causes do not void it: {named}.')


def model(spec, value) -> dict:
    return {NAME: True if value is True else {'except': [list(pair) for pair in value]}}


def verdict(verdict, run, value):
    from compare import NO_CAST_FAILURE, describe_failures
    allowed = set() if value is True else {tuple(pair) for pair in value['except']}
    refused = [reason for spell, reasons in run.cast_failures.items() for reason in reasons
               if reason != NO_CAST_FAILURE and (spell, reason) not in allowed]
    if not refused:
        return verdict
    return replace(verdict, status='unmeasured',
                   explanation=f'{verdict.explanation}; the trial is void, a cast was refused '
                               f'({describe_failures(refused)})')
