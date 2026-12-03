from dataclasses import replace

NAME = 'rage_per_swing'
ORDER = 22
MOMENTS = ('before', 'after')
RAGE = 1
METRIC = 'rage_per_swing'
METRIC_EVIDENCE = {METRIC: 'state'}
STATE_PROMISES = {METRIC: r'rage generated from damage dealt'}
DAMAGE_FACTOR = 7.5
MAIN_HAND_FACTOR = 3.5
TENTHS = 10
FLOAT_MARGIN = 1e-5
COUNTS = ('damage', 'hits', 'crits', 'swings', 'taken')


def parse(raw) -> dict:
    if not isinstance(raw, dict) or set(raw) != {'weapon_speed_ms', 'energize_spells'}:
        raise ValueError(f'rage_per_swing is {{"weapon_speed_ms", "energize_spells"}}, not {raw!r}')
    speed, spells = raw['weapon_speed_ms'], raw['energize_spells']
    if isinstance(speed, bool) or not isinstance(speed, int) or speed <= 0 or not isinstance(spells, list) \
            or any(isinstance(spell, bool) or not isinstance(spell, int) or spell <= 0 for spell in spells):
        raise ValueError(f'rage_per_swing weapon_speed_ms is a positive whole number of ms and energize_spells a list '
                         f'of positive spell ids, not {raw!r}')
    return {'weapon_speed_ms': speed, 'energize_spells': list(spells)}


def check(spec, value):
    if value is None:
        return
    from profile import CASTER
    if (spec.metric != 'power' or spec.fields != {'power': RAGE} or spec.measure_actor != CASTER
            or not spec.disable_regeneration or not spec.attack_swings or spec.phase_power is not None
            or spec.before_expected is None or spec.expected is None):
        raise ValueError(f'{spec.spell} rage_per_swing reads the caster\'s Rage (power 1) after attack_swings with '
                         f'regeneration off, without phase_power (it resets the Rage itself), with a before and an '
                         f'after expected factor')


def rage_conversion(level: int) -> float:
    conversion = 0.0091107836 * level * level + 3.225598133 * level + 4.2652911
    return conversion + 13.27 * (level - 70) if level > 70 else conversion


def speed_factor(speed_ms: float) -> int:
    return int(speed_ms * MAIN_HAND_FACTOR / 1000)


def stock_rage(damage: float, hits: float, level: int, speed_ms: float) -> float:
    return TENTHS * (DAMAGE_FACTOR * damage / rage_conversion(level) + hits * speed_factor(speed_ms)) / 2


def labels(spec, value: dict, moment: str) -> dict[str, str]:
    from behaviours import metric_delta_label
    base = metric_delta_label(spec, moment)
    names = {read: f'{base} {read}' for read in (*COUNTS, 'speed', 'level', 'cap')}
    return {**names, **{f'energize {spell}': f'{base} energize {spell}' for spell in value['energize_spells']}}


def attack_phase_steps(spec, value: dict, after: bool) -> list[dict]:
    from profile import CASTER
    return [{'action': 'set_power', 'actor': CASTER, 'power': RAGE, 'value': 0}]


def fixtures(class_file: dict, spec, value: dict, scenario: dict):
    from behaviours import metric_delta_label
    from hits import weapon_profile
    from profile import CASTER, measurement
    weapon = weapon_profile(class_file)
    if weapon is None or weapon.speed_ms != value['weapon_speed_ms']:
        raise ValueError(f'{spec.spell} rage_per_swing weapon_speed_ms {value["weapon_speed_ms"]} is not the class '
                         f'file\'s main-hand weapon speed')
    reads = {'damage': ('melee_damage_total', {}), 'hits': ('melee_damage_count', {}),
             'crits': ('melee_damage_count', {'critical': True}), 'swings': ('melee_attack_count', {}),
             'taken': ('melee_attacks_taken', {}), 'speed': ('attack_time_ms', {}), 'level': ('level', {}),
             'cap': ('max_power', {'power': RAGE}),
             **{f'energize {spell}': ('spell_energize_count', {'spell': spell}) for spell in value['energize_spells']}}
    marks = {}
    for moment in MOMENTS:
        names = labels(spec, value, moment)
        marks[metric_delta_label(spec, moment)] = [measurement(names[read], CASTER, metric, **fields)
                                                   for read, (metric, fields) in reads.items()]
    scenario['steps'] = [step for original in scenario['steps']
                         for step in (*marks.get(original.get('label'), ()), original)]
    scenario['contract'] += (
        f' Rage per swing: each phase starts at 0 Rage; right before each Rage reading the caster\'s melee damage, '
        f'landed and critical hits, swings, melee attacks taken, main-hand attack time, level, maximum Rage and the '
        f'energizes of {value["energize_spells"]} are read; every swing must land without a critical hit. The '
        f'judged value of a phase is its Rage over the stock formula of Unit::RewardRage summed over its swings, '
        f'{TENTHS} x (7.5 x damage / conversion + hits x int(attack time / 1000 x 3.5)) / 2, which each swing '
        f'truncates to whole tenths: the '
        f'before phase reads {spec.before_expected:g} and the after phase {spec.expected:g}, each within the '
        f'truncation bound of one tenth per landed hit below.')


def model(spec, value: dict) -> dict:
    return {NAME: {**value, 'expected': {'before': spec.before_expected, 'after': spec.expected},
                   'rage': {moment: f'{spec.spell} {spec.metric} {moment}' for moment in MOMENTS},
                   **{moment: labels(spec, value, moment) for moment in MOMENTS}},
            'evidence_metric': METRIC}


def phases(values: dict, recorded: dict) -> dict | str:
    found = {}
    for moment in MOMENTS:
        for read, label in (('rage', recorded['rage'][moment]), *recorded[moment].items()):
            if values.get(label) is None:
                return f'{label} is missing'
            found[(moment, read)] = values[label]
    cumulative = (*COUNTS, *(read for read in recorded['before'] if read.startswith('energize ')))
    return {moment: {read: found[(moment, read)] - (found[('before', read)] if moment == 'after'
                                                    and read in cumulative else 0)
                     for read in ('rage', *recorded[moment])} for moment in MOMENTS}


def refusals(moment: str, phase: dict, recorded: dict) -> list[str]:
    energized = {read: count for read, count in phase.items() if read.startswith('energize ') and count}
    return [*([f'the {moment} phase landed no hit'] if phase['hits'] <= 0 else []),
            *([f'the {moment} phase landed {phase["crits"]:g} critical hits, whose doubled speed factor meets the '
               f'per-swing cap'] if phase['crits'] else []),
            *([f'the {moment} phase swung {phase["swings"]:g} times for {phase["hits"]:g} landed hits']
              if phase['swings'] != phase['hits'] else []),
            *([f'the caster took {phase["taken"]:g} melee attacks in the {moment} phase'] if phase['taken'] else []),
            *([f'the {moment} phase attack time read {phase["speed"]:g} ms, not the weapon speed '
               f'{recorded["weapon_speed_ms"]} ms'] if phase['speed'] != recorded['weapon_speed_ms'] else []),
            *([f'the {moment} phase reached the Rage cap'] if phase['rage'] >= phase['cap'] else []),
            *(f'{count:g} {read} events in the {moment} phase' for read, count in energized.items())]


def reading(phase: dict, recorded: dict, expected: float) -> tuple[float, float, float, float]:
    formula = stock_rage(phase['damage'], phase['hits'], int(phase['level']), recorded['weapon_speed_ms'])
    margin = FLOAT_MARGIN * expected
    return phase['rage'] / formula, expected - phase['hits'] / formula - margin, expected + margin, formula


def verdict(verdict, run, recorded: dict):
    phase = phases(run.values, recorded)
    if isinstance(phase, str):
        return replace(verdict, status='unmeasured', explanation=f'rage per swing: {phase}')
    refused = [text for moment in MOMENTS for text in refusals(moment, phase[moment], recorded)]
    texts, judged = [], {}
    for moment in MOMENTS:
        current = phase[moment]
        texts.append(f'{moment} phase {current["rage"]:g} Rage (tenths) for {current["damage"]:g} damage in '
                     f'{current["hits"]:g} hits ({current["crits"]:g} critical) at level {current["level"]:g}')
    text = 'rage per swing: ' + '; '.join(texts)
    if refused:
        return replace(verdict, status='unmeasured', explanation=f'{text}: {"; ".join(refused)}')
    for moment in MOMENTS:
        judged[moment] = reading(phase[moment], recorded, float(recorded['expected'][moment]))
    held = {moment: low <= ratio <= high for moment, (ratio, low, high, _) in judged.items()}
    ratio, low, high, _ = judged['after']
    detail = {moment: {'ratio': judged[moment][0], 'formula': judged[moment][3], 'low': judged[moment][1],
                       'high': judged[moment][2]} for moment in MOMENTS}
    status = 'ok' if all(held.values()) else 'alert'
    control = '' if held['before'] else ' (the control phase does not read the stock formula, so the model fails)'
    return replace(verdict, status=status, measured=ratio, expected=float(recorded['expected']['after']), low=low,
                   high=high, detail=detail,
                   explanation=f'{text}: Rage over the stock formula {judged["before"][0]:.5g} in the before phase '
                               f'(expected {recorded["expected"]["before"]:g} within [{judged["before"][1]:.5g}, '
                               f'{judged["before"][2]:.5g}]) and {ratio:.5g} in the after phase (expected '
                               f'{recorded["expected"]["after"]:g} within [{low:.5g}, {high:.5g}]){control}')
