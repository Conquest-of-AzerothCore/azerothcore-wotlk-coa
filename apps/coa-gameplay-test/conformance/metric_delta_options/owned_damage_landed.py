from dataclasses import replace

NAME = 'owned_damage_landed'
ORDER = 6


def parse(raw) -> tuple[int, int]:
    if (not isinstance(raw, dict) or set(raw) != {'entry', 'least'} or type(raw['entry']) is not int
            or raw['entry'] < 1 or type(raw['least']) is not int or raw['least'] < 1):
        raise ValueError(f'owned_damage_landed is {{"entry": creature entry, "least": positive damage}}, not {raw!r}')
    return raw['entry'], raw['least']


def damage_label(spec, moment: str) -> str:
    from behaviours import metric_delta_label
    return f'{metric_delta_label(spec, moment)} owned_damage_landed'


def fixtures(class_file: dict, spec, landed: tuple[int, int], scenario: dict):
    from behaviours import metric_delta_label
    from profile import CASTER, measurement
    entry, least = landed
    for moment in ('after', 'before'):
        steps = scenario['steps']
        reading = next(index for index, step in enumerate(steps)
                       if step.get('label') == metric_delta_label(spec, moment))
        read = measurement(damage_label(spec, moment), CASTER, 'owned_creature_damage_total', entry=entry)
        scenario['steps'] = steps[:reading + 1] + [read] + steps[reading + 1:]
    scenario['contract'] += (f' Right after each reading, the damage the caster\'s creatures of entry {entry} have '
                             f'dealt is read: the after phase must add at least {least}, or the reading does not '
                             f'follow a landed hit and the verdict is unmeasured.')


def model(spec, landed: tuple[int, int]) -> dict:
    return {NAME: {'entry': landed[0], 'least': landed[1], 'before_label': damage_label(spec, 'before'),
                   'after_label': damage_label(spec, 'after')}}


def verdict(verdict, run, landed: dict):
    before, after = run.values.get(landed['before_label']), run.values.get(landed['after_label'])
    if before is None or after is None or after - before < landed['least']:
        return replace(verdict, status='unmeasured',
                       explanation=f'{verdict.explanation}; creatures of entry {landed["entry"]} dealt {before} then '
                                   f'{after} damage, less than {landed["least"]} in the after phase, so the reading '
                                   f'does not follow a landed hit')
    return replace(verdict, explanation=f'{verdict.explanation}; creatures of entry {landed["entry"]} dealt '
                                        f'{after - before:g} damage in the after phase')
