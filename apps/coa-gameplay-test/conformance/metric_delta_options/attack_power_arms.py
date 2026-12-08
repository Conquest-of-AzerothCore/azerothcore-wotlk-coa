from dataclasses import replace

NAME = 'attack_power_arms'
ORDER = 43
KEYS = {'aura', 'wait_ms', 'source'}
RECAST = 'recast'
ATTACK_POWER = 'attack_power'
ATTACK_POWER_TOLERANCE = 0.5
REPEATED_READ_TOLERANCE = 0.5
READS = ('control high', 'learned high')
POWER_READS = ('control low', 'control high', 'learned low', 'learned high')
EXPIRE_WAIT_LABEL = 'let the first effect fully expire'
RECAST_SUFFIX = f'{NAME} recast'
RUNNING_MAXIMUM_METRICS = frozenset({'spell_damage_max', 'spell_heal_max'})
EVENT_LOG_METRICS = RUNNING_MAXIMUM_METRICS | frozenset({
    'spell_damage_count', 'spell_damage_total', 'spell_damage_min', 'spell_damage_with_resist_total',
    'spell_absorb_total', 'spell_resist_total', 'spell_log_count',
    'spell_heal_count', 'spell_heal_total', 'spell_heal_min', 'spell_effective_heal_total', 'spell_heal_absorb_total',
    'melee_damage_count', 'melee_damage_total', 'melee_attack_count',
    'owned_creature_damage_count', 'owned_creature_damage_total', 'owned_creature_heal_count',
    'owned_creature_heal_total', 'owned_creature_effective_heal_total', 'owned_creature_spell_cast_count',
    'owned_creature_spell_proc_count', 'owned_creature_total_cast_count',
    'pet_melee_swings', 'pet_melee_crits', 'pet_melee_glancing', 'pet_melee_plain_count', 'pet_melee_plain_damage',
    'pet_melee_damage', 'pet_melee_hits', 'pet_melee_blocked',
    'spell_energize_count', 'spell_energize_total', 'spell_proc_count', 'spell_cast_count', 'spell_go_count',
})


def parse(raw) -> dict:
    if not isinstance(raw, dict) or not KEYS <= set(raw) <= KEYS | {RECAST}:
        raise ValueError(f'attack_power_arms is {{"aura", "wait_ms", "source"}} with an optional "recast", '
                         f'not {raw!r}')
    for key in ('aura', 'wait_ms'):
        if isinstance(raw[key], bool) or not isinstance(raw[key], int) or raw[key] <= 0:
            raise ValueError(f'attack_power_arms {key} is a positive integer, not {raw[key]!r}')
    if not isinstance(raw['source'], str) or not raw['source'].strip():
        raise ValueError('attack_power_arms source cites the attack power fixture aura')
    if not isinstance(raw.get(RECAST, False), bool):
        raise ValueError(f'attack_power_arms recast is true or false, not {raw[RECAST]!r}')
    return {'aura': raw['aura'], 'wait_ms': raw['wait_ms'], 'source': raw['source'],
            **({RECAST: True} if raw.get(RECAST) else {})}


def check(spec, value):
    if value is None:
        return
    if spec.gate_timing != 'between' or spec.setup_only_after or spec.attack_swings or \
            spec.expiry_wait_ms is not None:
        raise ValueError(f'{spec.spell} attack_power_arms repeats the plain learned contrast only')
    if any(found is not None for found in (spec.expected_gain, spec.expected_ratio, spec.after_at_least,
                                           spec.after_at_most, spec.phase_power)):
        raise ValueError(f'{spec.spell} attack_power_arms judges a direction only, so it states no gain, ratio, '
                         f'bound or phase power')
    if spec.metric == ATTACK_POWER:
        raise ValueError(f'{spec.spell} attack_power_arms reads attack power as its fixture, not as the metric')
    if value.get(RECAST):
        if spec.cast_in_before:
            raise ValueError(f'{spec.spell} attack_power_arms recast repeats the treatment cast block of an entry '
                             f'with cast_in_before false')
        if spec.metric not in RUNNING_MAXIMUM_METRICS:
            raise ValueError(f'{spec.spell} attack_power_arms recast reads a running maximum '
                             f'({sorted(RUNNING_MAXIMUM_METRICS)}), not {spec.metric}: a total or a count rises '
                             f'with any new event and would pass a flat bonus')
    elif spec.metric in EVENT_LOG_METRICS:
        raise ValueError(f'{spec.spell} attack_power_arms reads {spec.metric}, an event log: no event enters between '
                         f'the two reads of an arm, so the high read repeats the low one; use recast with a running '
                         f'maximum')


def labels(spec) -> dict:
    from behaviours import metric_delta_label
    return {'reads': {arm: metric_delta_label(spec, arm) for arm in READS},
            'power': {arm: f'{spec.spell} {NAME} {ATTACK_POWER} {arm}' for arm in POWER_READS}}


def recast_label(label: str) -> str:
    return f'{label} {RECAST_SUFFIX}'


def recast_block(spec, steps: list[dict], after_label: str) -> list[dict]:
    after = next(index for index, step in enumerate(steps) if step.get('label') == after_label)
    expiries = [index for index, step in enumerate(steps[:after]) if step.get('label') == EXPIRE_WAIT_LABEL]
    block = steps[max(expiries) + 1:after] if expiries else []
    if not any(step['action'] == 'cast' for step in block):
        raise ValueError(f'{spec.spell} attack_power_arms recast finds no treatment cast block before the after '
                         f'reading')
    return [{**step, 'label': recast_label(step['label'])} if step['action'] == 'assert' and 'label' in step else step
            for step in block]


def fixtures(class_file: dict, spec, value: dict, scenario: dict):
    from behaviours import AFTER, BEFORE, CASTER, METRIC_DELTA_UNTIMED_WAIT_MS, metric_delta_label
    from hits import MAX_ACCELERATED_SCENARIO_MS, MAX_SCENARIO_MS, timed
    from profile import measurement
    names = labels(spec)
    steps = scenario['steps']
    before_label, after_label = metric_delta_label(spec, BEFORE), metric_delta_label(spec, AFTER)
    reading = next(step for step in steps if step.get('label') == before_label)
    repeated = recast_block(spec, steps, after_label) if value.get(RECAST) else []

    def power(arm: str) -> dict:
        return measurement(names['power'][arm], CASTER, ATTACK_POWER)

    def aura(stacks: int) -> dict:
        return {'action': 'set_aura', 'actor': CASTER, 'spell': value['aura'], 'stacks': stacks}

    def raised(arm: str, block: list[dict]) -> list[dict]:
        return [power(f'{arm} low'), aura(1), {'action': 'wait', 'ms': value['wait_ms']}, power(f'{arm} high'),
                *block, {**reading, 'label': names['reads'][f'{arm} high']}]

    added = {before_label: [*raised('control', []), aura(0)], after_label: raised('learned', repeated)}
    scenario['steps'] = [step for original in steps for step in (original, *added.get(original.get('label'), ()))]
    scenario['contract'] += (f' Attack power arms: right after the before reading the caster reads its attack power, '
                             f'takes the fixture aura {value["aura"]} ({value["source"]}), waits {value["wait_ms"]} '
                             f'ms, reads its attack power and the metric again (control high), and loses the aura; '
                             f'right after the after reading the learned arm repeats it (learned high). The attack '
                             f'power gain is read, not assumed: it must be positive and the same in both arms, and '
                             f'the low and high attack power of the learned arm must match the control arm, else '
                             f'the trial is void. Judged on the direction only (no amount, no before value, the '
                             f'plain before/after bands are not applied): the learned gain at the low attack power '
                             f'(after minus before) is positive, and the learned gain at the high attack power '
                             f'(learned high minus control high) is strictly larger.')
    if repeated:
        scenario['contract'] += (' Recast: the learned arm repeats the trigger cast and its wait at the high attack '
                                 'power before its reading; the reading is a running maximum, so it rises only if a '
                                 f'larger event landed. Each read of the repeated block is labelled "<label> '
                                 f'{RECAST_SUFFIX}" and must equal the same read of the first block, else the trial '
                                 f'is void.')
        waited = sum(step['ms'] for step in scenario['steps'] if step['action'] == 'wait')
        if 'timeout_ms' in scenario or waited > METRIC_DELTA_UNTIMED_WAIT_MS:
            timed(scenario, waited,
                  MAX_ACCELERATED_SCENARIO_MS if waited > METRIC_DELTA_UNTIMED_WAIT_MS else MAX_SCENARIO_MS)


def model(spec, value: dict) -> dict:
    from behaviours import AFTER, BEFORE, metric_delta_label
    from compare import METRIC_DELTA_FLOAT_TOLERANCE
    tolerance = METRIC_DELTA_FLOAT_TOLERANCE if spec.tolerance is None else spec.tolerance
    return {NAME: {**value, **labels(spec), 'metric': spec.metric, 'tolerance': tolerance,
                   'before_label': metric_delta_label(spec, BEFORE), 'after_label': metric_delta_label(spec, AFTER)}}


def unrepeated_read(run) -> str | None:
    suffix = f' {RECAST_SUFFIX}'
    for label, found in run.values.items():
        if label.endswith(suffix):
            first = run.values.get(label[:-len(suffix)])
            if first is None or abs(float(found) - float(first)) > REPEATED_READ_TOLERANCE:
                return f'{label} read {found:g} against {first if first is None else f"{first:g}"} in the first block'
    return None


def verdict(verdict, run, recorded: dict):
    from compare import missing_measurement
    if verdict.status == 'unmeasured':
        return verdict
    tolerance = float(recorded['tolerance'])
    wanted = {'before': recorded['before_label'], 'after': recorded['after_label'],
              **recorded['reads'],
              **{f'{ATTACK_POWER} {arm}': label for arm, label in recorded['power'].items()}}
    read = {name: run.values.get(label) for name, label in wanted.items()}
    missing = next((wanted[name] for name, found in read.items() if found is None), None)
    if missing is not None:
        return replace(verdict, status='unmeasured', explanation=missing_measurement(run, missing))
    power = {arm: float(read[f'{ATTACK_POWER} {arm}']) for arm in POWER_READS}
    control_gain = power['control high'] - power['control low']
    learned_gain = power['learned high'] - power['learned low']
    powers = ', '.join(f'{power[arm]:g} {arm}' for arm in POWER_READS)
    if control_gain <= ATTACK_POWER_TOLERANCE or \
            abs(power['learned low'] - power['control low']) > ATTACK_POWER_TOLERANCE or \
            abs(power['learned high'] - power['control high']) > ATTACK_POWER_TOLERANCE:
        return replace(verdict, status='unmeasured',
                       explanation=f'attack power arms: attack power read {powers}; the fixture gain is '
                                   f'{control_gain:g} in the control arm and {learned_gain:g} in the learned arm, '
                                   f'so the two arms do not compare the same two attack powers and the trial is void')
    if recorded.get(RECAST):
        differing = unrepeated_read(run)
        if differing is not None:
            return replace(verdict, status='unmeasured',
                           explanation=f'attack power arms recast: {differing}, so the repeated cast block did not '
                                       f'start as the first one and the trial is void')
    low_gain = float(read['after']) - float(read['before'])
    high_gain = float(read['learned high']) - float(read['control high'])
    rising = low_gain > tolerance and high_gain > low_gain + tolerance
    detail = {**(verdict.detail or {}), 'arm_gains': [low_gain, high_gain],
              'attack_power': [power[arm] for arm in POWER_READS]}
    return replace(verdict, status='ok' if rising else 'alert', measured=high_gain, expected=None, low=low_gain,
                   high=None, detail=detail,
                   explanation=f'attack power arms ({recorded["metric"]}{", recast" if recorded.get(RECAST) else ""}): '
                               f'{read["before"]:g} before and {read["after"]:g} after the learn at attack power '
                               f'{power["control low"]:g} (gain {low_gain:g}); {read["control high"]:g} without and '
                               f'{read["learned high"]:g} with the spell at attack power {power["control high"]:g} '
                               f'(gain {high_gain:g}, the fixture adding {control_gain:g} attack power as read); '
                               f'judged on the direction only, the low gain above {tolerance:g} and the high gain '
                               f'strictly above the low gain: {"rising" if rising else "not rising"}')
