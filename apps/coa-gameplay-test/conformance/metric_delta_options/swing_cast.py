from dataclasses import replace

NAME = 'swing_cast'
ORDER = 53
MOMENTS = ('before', 'after')
WINDOW_SHARE = 2
GUARD_METRIC = 'spell_damage_count'


def parse(raw) -> int:
    if type(raw) is not int or raw <= 0:
        raise ValueError(f'swing_cast is the spell id cast before every attack_swings swing, not {raw!r}')
    return raw


def check(spec, spell):
    if spell is None:
        return
    present = dict(spec.options)
    if not spec.attack_swings:
        raise ValueError(f'{spec.spell} swing_cast casts {spell} before every swing of attack_swings, which it needs')
    if spell not in spec.learn:
        raise ValueError(f'{spec.spell} swing_cast casts {spell}, so its learn list names it')
    if present.get('void_on_cast_failure') is not True:
        raise ValueError(f'{spec.spell} swing_cast needs void_on_cast_failure so a refused {spell} is unmeasured')


def class_file(class_file: dict, spec, spell: int, records) -> dict:
    from hit_ratio_swing_cast import SPELL_ATTR0_ON_NEXT_SWING_NO_DAMAGE
    if not int(records.field('Spell', spell, 'Attributes')) & SPELL_ATTR0_ON_NEXT_SWING_NO_DAMAGE:
        raise ValueError(f'{spec.spell} swing_cast {spell} lacks SPELL_ATTR0_ON_NEXT_SWING_NO_DAMAGE (Attributes 0x4), '
                         f'so it does not strike on the next swing')
    return class_file


def window_ms(swing_ms: int) -> int:
    return swing_ms // WINDOW_SHARE


def guard_label(spec, moment: str) -> str:
    from behaviours import metric_delta_label
    return f'{metric_delta_label(spec, moment)} swing_cast hits'


def swing_steps(spec, spell: int, records, swing_ms: int, after: bool) -> list[dict]:
    from behaviours import TARGET, hit_ratio_cast
    from profile import CASTER, measurement
    window = window_ms(swing_ms)
    steps = []
    for swing in range(1, spec.attack_swings + 1):
        steps += hit_ratio_cast(records, spell, CASTER, TARGET, spec.cast_power)
        steps += [{'action': 'attack', 'actor': CASTER, 'target': TARGET},
                  {'action': 'wait', 'label': f'swing_cast window {swing}', 'ms': window},
                  {'action': 'stop_attack', 'actor': CASTER},
                  {'action': 'wait', 'label': f'swing_cast timer {swing}', 'ms': swing_ms - window}]
    return steps + [measurement(guard_label(spec, MOMENTS[after]), CASTER, GUARD_METRIC, spell=spell, target=TARGET)]


def fixtures(class_file: dict, spec, spell: int, scenario: dict):
    from procs import swing_interval
    swing_ms = swing_interval(class_file)
    power = '' if spec.cast_power is None else f' with its power set to {spec.cast_power}'
    scenario['contract'] += (
        f' Every swing is a real cast of {spell} at the dummy{power} (SPELL_ATTR0_ON_NEXT_SWING_NO_DAMAGE: it strikes '
        f'on the next swing), then the caster attacks the dummy for {window_ms(swing_ms)} ms, half the '
        f'{swing_ms} ms swing interval, and stops; the queued swing lands at once and resets the swing timer, so no '
        f'natural swing falls inside that window, and the rest of the interval passes before the next cast. Each '
        f'phase must land exactly {spec.attack_swings} hit{"s" if spec.attack_swings != 1 else ""} of {spell} on the '
        f'dummy ({GUARD_METRIC} read after its '
        f'last swing), else the trial is void (unmeasured).')


def model(spec, spell: int) -> dict:
    return {NAME: {'spell': spell, 'hits': spec.attack_swings,
                   'labels': {moment: guard_label(spec, moment) for moment in MOMENTS}}}


def verdict(verdict, run, recorded: dict):
    before = run.values.get(recorded['labels']['before'])
    after = run.values.get(recorded['labels']['after'])
    if before is None or after is None:
        missing = recorded['labels']['before' if before is None else 'after']
        return replace(verdict, status='unmeasured',
                       explanation=f'{verdict.explanation}; swing_cast: {missing} was not read: the trial is void')
    landed = {'before': before, 'after': after - before}
    off = {moment: count for moment, count in landed.items() if count != recorded['hits']}
    if off:
        text = ', '.join(f'{count:g} in the {moment} phase' for moment, count in off.items())
        return replace(verdict, status='unmeasured',
                       explanation=f'{verdict.explanation}; swing_cast: {recorded["spell"]} landed {text}, not '
                                   f'{recorded["hits"]}: the trial is void')
    return replace(verdict, explanation=f'{verdict.explanation}; {recorded["spell"]} landed {recorded["hits"]} hits '
                                        f'in each phase')
