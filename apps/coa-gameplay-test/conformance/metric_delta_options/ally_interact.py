import math
from dataclasses import dataclass, replace

NAME = 'ally_interact'
ORDER = 27
ACTOR = 'ally'
SETTLE_MS = 1500
REFUSED_SHARE = 0.9
ACCEPTED_SHARE = 1.1
MOMENTS = ('before', 'after')
READS = ('start x', 'start y', 'start o', 'end x', 'end y')
DEFAULT_BEARING_TOLERANCE = 15.0
MINIMUM_YD = 1.0
FIRST_LABEL = 'ally interact first'
REFUSED_LABEL = 'ally interact refused'
ACCEPTED_LABEL = 'ally interact accepted'
BLINK_LABEL = 'ally interact'
UNGROUPED_LABEL = 'ally interact ungrouped'
GROUPED_LABEL = 'ally interact grouped'
GATE_LABEL = 'gate'
AURA_METRICS = ('aura', 'aura_apply_count')
STATE_METRICS = ('run_speed_rate',)
POWER_METRIC = 'power'
MAX_POWERS = 7
LOCKOUT_WAIT_LABEL = 'ally lockout wait'
RELOCATE_STEP_YD = 20.0
RECORD_LABEL = 'record'
REPEAT_LABEL = 'ally interact repeat'
MAX_INTERACTIONS = 5
VEHICLE_METRIC = 'vehicle_base_entry'
STRIKE_SEATED = 'strike_seated'
SEAT_LABEL = 'ally interact seated'
SEATED_METRIC = 'health'
VEHICLE_PACKET_FIELDS = {'server_packets': {'opcode'}, 'server_packet_u32': {'opcode', 'offset'}}
METRIC_EVIDENCE = {VEHICLE_METRIC: 'state'}
STATE_PROMISES = {VEHICLE_METRIC: r'enter\w*|vehicle\w*|ride\w*'}


@dataclass(frozen=True)
class AllyInteract:
    entry: int
    lockout_aura: int | None = None
    return_yd: float | None = None
    bearing: float | None = None
    bearing_tolerance: float = DEFAULT_BEARING_TOLERANCE
    judged_spell: int | None = None
    aura: int | None = None
    interactions: int = 1
    vehicle: bool = False
    strike_seated: bool = False


def number(raw, key: str) -> float:
    if isinstance(raw, bool) or not isinstance(raw, (int, float)) or not math.isfinite(raw):
        raise ValueError(f'ally_interact {key} is a finite number, not {raw!r}')
    return float(raw)


def parse(raw) -> AllyInteract:
    keys = {'entry', 'lockout_aura', 'return_yd', 'bearing', 'bearing_tolerance', 'judged_spell', 'aura',
            'interactions', 'vehicle', STRIKE_SEATED}
    if not isinstance(raw, dict) or not set(raw) <= keys or isinstance(raw.get('entry'), bool) \
            or not isinstance(raw.get('entry'), int) or raw['entry'] <= 0:
        raise ValueError(f'ally_interact is {{"entry": creature, "lockout_aura"?, "return_yd"?, "bearing"?, '
                         f'"bearing_tolerance"?, "judged_spell"?, "aura"?, "interactions"?, "vehicle"?}}, not '
                         f'{raw!r}')
    if STRIKE_SEATED in raw and (raw[STRIKE_SEATED] is not True or 'vehicle' not in raw):
        raise ValueError(f'ally_interact {STRIKE_SEATED} is true, with the vehicle form, not {raw!r}')
    if 'vehicle' in raw:
        if not {'entry', 'vehicle'} <= set(raw) <= {'entry', 'vehicle', STRIKE_SEATED} or raw['vehicle'] is not True:
            raise ValueError(f'ally_interact vehicle is true, alone with the entry and {STRIKE_SEATED}, not {raw!r}')
        return AllyInteract(raw['entry'], vehicle=True, strike_seated=STRIKE_SEATED in raw)
    if 'interactions' in raw and 'aura' not in raw:
        raise ValueError(f'ally_interact interactions goes with the aura form, not {raw!r}')
    if 'aura' in raw:
        aura = raw['aura']
        if not set(raw) <= {'entry', 'aura', 'interactions'} or isinstance(aura, bool) or not isinstance(aura, int) \
                or aura <= 0:
            raise ValueError(f'ally_interact aura is a spell id, alone with the entry and interactions, not {raw!r}')
        count = raw.get('interactions', 1)
        if 'interactions' in raw and (isinstance(count, bool) or not isinstance(count, int)
                                      or not 2 <= count <= MAX_INTERACTIONS):
            raise ValueError(f'ally_interact interactions is a count of 2 to {MAX_INTERACTIONS}, not {count!r}')
        return AllyInteract(raw['entry'], aura=aura, interactions=count)
    lockout = raw.get('lockout_aura')
    if lockout is not None and (isinstance(lockout, bool) or not isinstance(lockout, int) or lockout <= 0):
        raise ValueError(f'ally_interact lockout_aura is a spell id, not {lockout!r}')
    if (lockout is None) != ('return_yd' not in raw) or (lockout is not None and 'bearing' in raw):
        raise ValueError('ally_interact lockout_aura and return_yd go together, and bearing only without them')
    judged = raw.get('judged_spell')
    if 'judged_spell' in raw and (lockout is None or isinstance(judged, bool) or not isinstance(judged, int)
                                  or judged <= 0 or judged == lockout):
        raise ValueError(f'ally_interact judged_spell is a spell id other than the lockout aura, with it, not '
                         f'{judged!r}')
    if 'bearing_tolerance' in raw and 'bearing' not in raw:
        raise ValueError('ally_interact bearing_tolerance needs a bearing')
    value = AllyInteract(raw['entry'], lockout, judged_spell=judged)
    if lockout is not None:
        distance = number(raw['return_yd'], 'return_yd')
        if not 0 < distance <= 2 * RELOCATE_STEP_YD:
            raise ValueError(f'ally_interact return_yd {distance:g} lies in (0, {2 * RELOCATE_STEP_YD:g}]')
        value = replace(value, return_yd=distance)
    if 'bearing' in raw:
        bearing = number(raw['bearing'], 'bearing')
        tolerance = number(raw.get('bearing_tolerance', DEFAULT_BEARING_TOLERANCE), 'bearing_tolerance')
        if not -180 < bearing <= 180 or not 0 < tolerance < 90:
            raise ValueError(f'ally_interact bearing {bearing:g} lies in (-180, 180] and its tolerance '
                             f'{tolerance:g} in (0, 90)')
        value = replace(value, bearing=bearing, bearing_tolerance=tolerance)
    return value


def lockout(value: AllyInteract) -> bool:
    return value.lockout_aura is not None


def aura_read(value: AllyInteract) -> bool:
    return value.aura is not None


def grouped_control(value: AllyInteract) -> bool:
    return aura_read(value) or value.vehicle


def judged_spell(value: AllyInteract) -> int | None:
    return value.lockout_aura if value.judged_spell is None else value.judged_spell


def power_read(spec, ally) -> bool:
    power = spec.fields.get('power')
    return spec.metric == POWER_METRIC and set(spec.fields) == {'power'} and type(power) is int \
        and 0 <= power < MAX_POWERS and spec.disable_regeneration and (power, 0) in ally.ally_power


def record_label(spec, value: AllyInteract, moment: str) -> str:
    from behaviours import metric_delta_label
    return f'{metric_delta_label(spec, moment)} {ACTOR} {RECORD_LABEL} {value.lockout_aura}'


def check(spec, value):
    if value is None:
        return
    from metric_delta_options.ally_arm import NAME as ALLY_ARM
    from profile import CASTER
    ally = dict(spec.options).get(ALLY_ARM)
    if ally is None or ACTOR not in ally.ally_ids or spec.target != CASTER or spec.measure_actor != ACTOR \
            or spec.attack_swings or spec.setup_casts:
        raise ValueError(f'{spec.spell} ally_interact needs a grouped {ACTOR} as the measured actor, a self-cast '
                         f'trigger, no setup casts and no swings')
    if aura_read(value) and (not spec.cast_in_before or not (
            (spec.metric in AURA_METRICS and spec.fields == {'spell': value.aura})
            or (spec.metric in STATE_METRICS and not spec.fields) or power_read(spec, ally))):
        raise ValueError(f'{spec.spell} ally_interact aura casts in both phases and reads the {ACTOR}\'s '
                         f'{" or ".join(AURA_METRICS)} of {value.aura}, its {" or ".join(STATE_METRICS)} '
                         f'without fields, or its {POWER_METRIC} {{"power": index}} set to 0 by ally_power before '
                         f'the trigger, with disable_regeneration')
    if value.strike_seated and not ally.ally_strikes:
        raise ValueError(f'{spec.spell} ally_interact {STRIKE_SEATED} moves the ally_arm ally_strikes after the '
                         f'interaction, so it needs ally_strikes')
    if value.vehicle and (not spec.cast_in_before or not (
            (spec.metric == VEHICLE_METRIC and not spec.fields and not value.strike_seated)
            or ('opcode' in spec.fields and set(spec.fields) <= VEHICLE_PACKET_FIELDS.get(spec.metric, set())
                and not value.strike_seated)
            or (spec.metric == SEATED_METRIC and not spec.fields and value.strike_seated))):
        raise ValueError(f'{spec.spell} ally_interact vehicle casts in both phases and reads the {ACTOR}\'s '
                         f'{VEHICLE_METRIC} without fields, or a packet the {ACTOR} received '
                         f'({" or ".join(VEHICLE_PACKET_FIELDS)} with an opcode), or with {STRIKE_SEATED} its '
                         f'{SEATED_METRIC} without fields')
    if grouped_control(value):
        return
    if lockout(value) and (not spec.cast_in_before or spec.cast_power is None or spec.metric != 'aura_apply_count'
                           or spec.fields != {'spell': judged_spell(value)}):
        raise ValueError(f'{spec.spell} ally_interact lockout casts in both phases with cast_power and reads the '
                         f'{ACTOR}\'s aura_apply_count of {judged_spell(value)}')
    if not lockout(value) and (spec.cast_in_before or spec.metric != 'position_x' or spec.fields):
        raise ValueError(f'{spec.spell} ally_interact blink casts in the after phase only and reads the {ACTOR}\'s '
                         f'position_x without fields')


def gossip(value: AllyInteract, label: str) -> dict:
    return {'action': 'gossip_hello', 'label': label, 'actor': ACTOR, 'entry': value.entry}


def relocated(actor: str, distance: float) -> list[dict]:
    steps, left = [], distance
    while left > 0:
        chunk = min(left, RELOCATE_STEP_YD)
        steps.append({'action': 'relocate', 'actor': actor, 'dx': -chunk})
        left -= chunk
    return steps


def phase_steps(spec, value: AllyInteract, after: bool) -> list[dict]:
    from profile import CASTER
    if grouped_control(value):
        return ([{'action': 'group', 'actor': CASTER, 'target': ACTOR}] if after
                else [{'action': 'leave_group', 'actor': ACTOR}])
    if not lockout(value) or after:
        return []
    return ([{'action': 'set_power', 'actor': CASTER, 'power': 0, 'value': spec.cast_power},
             {'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.trigger_spell},
             {'action': 'cast', 'actor': CASTER, 'spell': spec.trigger_spell, 'target': CASTER},
             {'action': 'wait', 'label': 'first gate', 'ms': SETTLE_MS}, gossip(value, FIRST_LABEL),
             {'action': 'wait', 'label': 'first blink', 'ms': SETTLE_MS}]
            + relocated(CASTER, value.return_yd) + relocated(ACTOR, value.return_yd)
            + [{'action': 'wait', 'label': LOCKOUT_WAIT_LABEL, 'ms': 0}])


def after_trigger_steps(spec, value: AllyInteract, after: bool) -> list[dict]:
    from profile import CASTER
    steps = [{'action': 'wait', 'label': GATE_LABEL, 'ms': SETTLE_MS}]
    if grouped_control(value):
        first = GROUPED_LABEL if after else UNGROUPED_LABEL
        return steps + [gossip(value, first)] + repeated_steps(value, first) + seated_strike_steps(spec, value, after)
    if not lockout(value):
        return steps + [gossip(value, BLINK_LABEL)] if after else []
    if after:
        return steps + [gossip(value, ACCEPTED_LABEL)]
    return steps + [gossip(value, REFUSED_LABEL), {'action': 'wait', 'label': 'refused blink', 'ms': SETTLE_MS}] \
        + relocated(CASTER, value.return_yd)


def repeated_steps(value: AllyInteract, first: str) -> list[dict]:
    from profile import CASTER
    steps = []
    for count in range(2, value.interactions + 1):
        steps += [{'action': 'wait', 'label': REPEAT_LABEL, 'ms': SETTLE_MS},
                  {'action': 'set_aura', 'actor': CASTER, 'spell': value.aura, 'stacks': 0, 'target': ACTOR},
                  gossip(value, f'{first} {count}')]
    return steps


def strikes_seated(spec) -> bool:
    value = dict(spec.options).get(NAME)
    return value is not None and value.strike_seated


def seated_strike_steps(spec, value: AllyInteract, after: bool) -> list[dict]:
    from metric_delta_options.ally_arm import NAME as ALLY_ARM, ally_strike_steps
    if not value.strike_seated:
        return []
    return [{'action': 'wait', 'label': SEAT_LABEL, 'ms': SETTLE_MS}] + \
        ally_strike_steps(spec, dict(spec.options)[ALLY_ARM], after)


def labels(spec, moment: str) -> dict[str, str]:
    from behaviours import metric_delta_label
    base = metric_delta_label(spec, moment)
    return {read: f'{base} {ACTOR} {read}' for read in READS}


def dbc_duration_ms(class_file: dict, spell: int) -> int:
    from pathlib import Path
    from profile import DBC_DIR
    from tooltip import Records
    from values import dataset
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    index = int(records.field('Spell', spell, 'DurationIndex'))
    return int(records.field('SpellDuration', index, 'Duration')) if index else 0


def lockout_duration_ms(class_file: dict, aura: int) -> int:
    duration = dbc_duration_ms(class_file, aura)
    if duration <= 0:
        raise ValueError(f'ally_interact lockout aura {aura} has no duration in the DBC')
    return duration


def waited_between(steps: list[dict], first: int, last: int) -> int:
    return sum(step['ms'] for step in steps[first:last] if step['action'] == 'wait')


def lockout_fixtures(class_file: dict, spec, value: AllyInteract, scenario: dict):
    steps = scenario['steps']
    duration = lockout_duration_ms(class_file, value.lockout_aura)
    refused_ms, accepted_ms = round(duration * REFUSED_SHARE), round(duration * ACCEPTED_SHARE)
    index = {label: next(i for i, step in enumerate(steps) if step.get('label') == label)
             for label in (FIRST_LABEL, LOCKOUT_WAIT_LABEL, REFUSED_LABEL, ACCEPTED_LABEL)}
    steps[index[LOCKOUT_WAIT_LABEL]]['ms'] = refused_ms - waited_between(steps, index[FIRST_LABEL],
                                                                         index[REFUSED_LABEL])
    if steps[index[LOCKOUT_WAIT_LABEL]]['ms'] <= 0:
        raise ValueError(f'{spec.spell} ally_interact lockout {duration} ms leaves no wait before the refused try')
    gap = waited_between(steps, index[REFUSED_LABEL], index[ACCEPTED_LABEL])
    if gap != accepted_ms - refused_ms:
        raise ValueError(f'{spec.spell} ally_interact waits {gap} ms between the refused and the accepted try, not '
                         f'{accepted_ms - refused_ms}: set expire_ms {spec.expire_ms + accepted_ms - refused_ms - gap}')
    if value.judged_spell is not None:
        record_lockout(spec, value, scenario)
    scenario['contract'] += (
        f' The grouped {ACTOR} stands at the gate the caster leaves ({value.entry}) and interacts with it (native '
        f'gossip_hello within the interaction distance, no walk): first after a Sun Gate cast at the start of the '
        f'before phase, then {refused_ms} ms later at a new gate ({REFUSED_SHARE:g} of the {duration} ms lockout '
        f'aura {value.lockout_aura}, DBC duration: refused), then {accepted_ms} ms after the first ({ACCEPTED_SHARE:g} '
        f'of it: accepted). After each blink the caster and the {ACTOR} are moved back {value.return_yd:g} yd along '
        f'x, so each new gate stands where the {ACTOR} is.')


def record_lockout(spec, value: AllyInteract, scenario: dict):
    from behaviours import metric_delta_label
    from profile import measurement
    steps = scenario['steps']
    for moment in MOMENTS:
        read = next(i for i, step in enumerate(steps) if step.get('label') == metric_delta_label(spec, moment))
        steps.insert(read, measurement(record_label(spec, value, moment), ACTOR, 'aura_apply_count',
                                       spell=value.lockout_aura))
    scenario['contract'] += (
        f' The judged count is the {ACTOR}\'s {value.judged_spell} applications; its lockout aura '
        f'{value.lockout_aura} application count is read beside each reading and recorded, never judged.')


def blink_fixtures(spec, value: AllyInteract, scenario: dict):
    from behaviours import metric_delta_label
    from profile import measurement
    steps = scenario['steps']
    marks = {}
    for moment in MOMENTS:
        read = next(i for i, step in enumerate(steps) if step.get('label') == metric_delta_label(spec, moment))
        interact = [i for i, step in enumerate(steps[:read]) if step.get('label') == BLINK_LABEL]
        if moment == 'after' and len(interact) != 1:
            raise ValueError(f'{spec.spell} ally_interact finds {len(interact)} interactions in the after phase')
        begin = interact[0] if moment == 'after' else read
        names = labels(spec, moment)
        marks.setdefault(begin, []).extend(
            measurement(names[f'start {axis}'], ACTOR, f'position_{axis}') for axis in ('x', 'y', 'o'))
        marks.setdefault(read, []).extend(
            measurement(names[f'end {axis}'], ACTOR, f'position_{axis}') for axis in ('x', 'y'))
    scenario['steps'] = [step for index, step in enumerate(steps) for step in (*marks.get(index, ()), step)]
    scenario['contract'] += (
        f' After the after phase\'s cast, the grouped {ACTOR} interacts with the gate {value.entry} the caster leaves '
        f'(native gossip_hello within the interaction distance, no walk). The judged readings are the {ACTOR}\'s 2D '
        f'displacement: its position is read right before the interaction (right before the reading in the before '
        f'phase, which casts nothing) and right before the reading.'
        + (f' The treatment displacement must point {value.bearing:g} degrees from the {ACTOR}\'s facing at its start, '
           f'within {value.bearing_tolerance:g} degrees, and be at least {MINIMUM_YD:g} yd long.'
           if value.bearing is not None else ''))


def cast_time_ms(class_file: dict, spell: int) -> int:
    from pathlib import Path
    from profile import DBC_DIR
    from values import dataset, facts_of
    from tooltip import Records
    return facts_of(Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR)))), spell).cast_time_ms


def aura_fixtures(class_file: dict, spec, value: AllyInteract, scenario: dict):
    gate_ms = cast_time_ms(class_file, spec.trigger_spell) + SETTLE_MS
    for step in scenario['steps']:
        if step['action'] == 'wait' and step.get('label') == GATE_LABEL:
            step['ms'] = gate_ms
    scenario['contract'] += (
        f' In the before phase the grouped {ACTOR} leaves the caster\'s group (native group disband), the caster casts '
        f'and, {gate_ms} ms later (cast time plus {SETTLE_MS} ms), the {ACTOR} interacts with {value.entry} (native '
        f'gossip_hello within the interaction distance, no walk): the ungrouped control. In the after phase the {ACTOR} '
        f'is grouped again and interacts the same way. The judged readings are the {ACTOR}\'s {spec.metric}'
        + (f' {spec.fields} after the strikes.' if value.strike_seated
          else f' (the entry of the vehicle it rides, 0 on foot).' if value.vehicle and spec.metric == VEHICLE_METRIC
           else f' {spec.fields}, a packet the server sent the {ACTOR}\'s session (cumulative count, or a field of the '
                f'last one; -1 when none came).' if value.vehicle
           else f', the state {value.aura} changes when the interaction applies it.' if spec.metric in STATE_METRICS
           else f' {spec.fields["power"]}: set to 0 ahead of the trigger and not regenerated, it holds what the '
                f'interaction restores.' if spec.metric == POWER_METRIC
           else f' of {value.aura}.'))
    if value.interactions > 1:
        repeat_fixtures(class_file, spec, value, scenario)
    if value.strike_seated:
        scenario['contract'] += (
            f' The ally_arm strikes at the {ACTOR} land {SETTLE_MS} ms after its interaction in both phases, so in '
            f'the after phase they reach it seated in {value.entry} and in the ungrouped control on foot.')


def repeat_fixtures(class_file: dict, spec, value: AllyInteract, scenario: dict):
    lasts = dbc_duration_ms(class_file, spec.trigger_spell)
    if lasts <= 0 or spec.expire_ms < lasts:
        raise ValueError(f'{spec.spell} ally_interact interactions needs an expire_ms of at least the trigger\'s DBC '
                         f'duration ({lasts} ms), so the before phase\'s {value.entry} is gone and each phase meets '
                         f'one creature')
    scenario['contract'] += (
        f' In each phase the {ACTOR} interacts {value.interactions} times with the same {value.entry}: before each '
        f'repeat it waits {SETTLE_MS} ms and {value.aura} is removed from it, so a repeat the creature accepted would '
        f'apply {value.aura} again. The phases are {spec.expire_ms} ms apart, not less than the trigger\'s {lasts} '
        f'ms DBC duration, so the after phase meets only its own {value.entry}.')


def fixtures(class_file: dict, spec, value: AllyInteract, scenario: dict):
    from hits import MAX_ACCELERATED_SCENARIO_MS, timed
    if grouped_control(value):
        aura_fixtures(class_file, spec, value, scenario)
    elif lockout(value):
        lockout_fixtures(class_file, spec, value, scenario)
    else:
        blink_fixtures(spec, value, scenario)
    scenario.pop('timeout_ms', None)
    timed(scenario, sum(step['ms'] for step in scenario['steps'] if step['action'] == 'wait'),
          MAX_ACCELERATED_SCENARIO_MS)


def model(spec, value: AllyInteract) -> dict:
    if value.vehicle:
        return {NAME: {'vehicle': value.entry, 'control': 'ungrouped',
                       **({STRIKE_SEATED: True} if value.strike_seated else {})}}
    if aura_read(value):
        repeats = {'interactions': value.interactions} if value.interactions > 1 else {}
        return {NAME: {'aura': value.aura, 'control': 'ungrouped', **repeats}}
    if lockout(value):
        if value.judged_spell is None:
            return {NAME: {'lockout_aura': value.lockout_aura}}
        return {NAME: {'lockout_aura': value.lockout_aura, 'judged_spell': value.judged_spell,
                       'recorded': {moment: record_label(spec, value, moment) for moment in MOMENTS}}}
    shift = {moment: labels(spec, moment) for moment in MOMENTS}
    shift['judged'] = {moment: f'{spec.spell} {spec.metric} {moment}' for moment in MOMENTS}
    if value.bearing is not None:
        shift.update(bearing=value.bearing, bearing_tolerance=value.bearing_tolerance)
    return {NAME: shift, 'evidence_metric': 'displacement_2d'}


def moved(values: dict, names: dict) -> tuple[float, float, float] | None:
    found = [values.get(names[read]) for read in READS]
    if any(reading is None for reading in found):
        return None
    x, y, facing, end_x, end_y = found
    return end_x - x, end_y - y, facing


def run_values(values: dict, shift: dict) -> dict:
    if 'judged' not in shift:
        return values
    out = dict(values)
    for moment in MOMENTS:
        found = moved(values, shift[moment])
        out.pop(shift['judged'][moment], None)
        if found is not None:
            out[shift['judged'][moment]] = math.hypot(found[0], found[1])
    return out


def verdict(verdict, run, shift: dict):
    from metric_delta_options.displacement import bearing_of
    if 'bearing' not in shift or verdict.status == 'unmeasured':
        return verdict
    found = moved(run.values, shift['after'])
    if found is None:
        return verdict
    dx, dy, facing = found
    length = math.hypot(dx, dy)
    if length < MINIMUM_YD:
        return replace(verdict, status='alert', explanation=f'{verdict.explanation}; the {ACTOR}\'s displacement of '
                                                            f'{length:.3g} yd is too short to show a direction')
    angle = bearing_of(dx, dy, facing)
    off = abs((angle - shift['bearing'] + 180.0) % 360.0 - 180.0)
    text = (f'{verdict.explanation}; {ACTOR} displacement {length:.3g} yd at {angle:.1f} degrees from its start '
            f'facing (stated {shift["bearing"]:g}, within {shift["bearing_tolerance"]:g})')
    return replace(verdict, status=verdict.status if off <= shift['bearing_tolerance'] else 'alert', explanation=text)
