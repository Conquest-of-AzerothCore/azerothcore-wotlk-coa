from dataclasses import dataclass, replace
from pathlib import Path

from behaviours import BEHAVIOUR_METRIC_DELTA, behaviour_entry, cleaned_tooltip, prose_rule, waited_ms
from bonus import bonus_band
from hits import creature_fixture, timed
from kinds.aura_window import AURA_WINDOW_STEP_OVERHEAD_MS
from kinds.cast_period import CAST_PERIOD_MINIMUM_CASTS, cast_period_verdict
from kinds.hit_period import setup_cast
from profile import CASTER, DBC_DIR, base_steps, measurement, player_fixture
from tooltip import Records
from values import FORCE_CRIT_RATINGS, FORCED_CRIT_RATING, Expectation, TARGET, dataset, facts_of, pay_power_steps

KIND = 'aura_tick_period'
ORDER = 68
COOLDOWN_MODIFY = 'cooldown_modify'
AURA_APPLY = 'aura_apply'
STREAMS = {'spell_damage': 'spell_damage_count', 'spell_heal': 'spell_heal_count',
           'spell_energize': 'spell_energize_count', COOLDOWN_MODIFY: 'spell_cooldown_modify_count',
           AURA_APPLY: 'aura_apply_count'}
UNITS = (CASTER, TARGET)
GAP_EVENTS = 2
FAILURE_METRIC = 'cast_failure'
MAX_DUMMY_DISTANCE = 40.0


@dataclass(frozen=True)
class TickPeriodSpec:
    spell: int
    name: str
    quote: str
    amplitude: tuple[int, int]
    stream: str
    event_spell: int
    on: str | None
    trigger_spell: int | None
    trigger_target: str
    window_ms: int
    poll_ms: int = 1
    events: int = CAST_PERIOD_MINIMUM_CASTS
    power: int | None = None
    learn: tuple[int, ...] = ()
    fixtures: tuple[tuple, ...] = ()
    force_crit: str | None = None
    setup_casts: tuple[tuple[str, int, str, int], ...] = ()
    control: bool = False
    label_suffix: str = 'tick_period'
    quote_spell: int | None = None
    caster_health: int | None = None
    dummy_distance: float | None = None


def fixture(entry: dict, raw) -> tuple:
    if not isinstance(raw, (list, tuple)) or len(raw) not in (2, 3) or (
            len(raw) == 3 and (type(raw[2]) is not int or raw[2] < 1)):
        raise ValueError(f"{entry['spell']} {KIND} fixture is [aura, unit] or [aura, unit, stacks >= 1], not {raw!r}")
    return (int(raw[0]), unit(entry, 'fixture unit', raw[1]), *raw[2:])


def dummy_distance(entry: dict) -> float | None:
    distance = entry.get('dummy_distance')
    if distance is not None and (isinstance(distance, bool) or not isinstance(distance, (int, float))
                                 or not 0 < distance <= MAX_DUMMY_DISTANCE):
        raise ValueError(f"{entry['spell']} {KIND} dummy_distance is over 0 and at most {MAX_DUMMY_DISTANCE:g} yd, "
                         f"not {distance!r}")
    return distance


def flag(entry: dict, name: str) -> bool:
    value = entry.get(name, False)
    if type(value) is not bool:
        raise ValueError(f"{entry['spell']} {KIND} {name} is true or false, not {value!r}")
    return value


def unit(entry: dict, name: str, value) -> str:
    if value not in UNITS:
        raise ValueError(f"{entry['spell']} {KIND} {name} is one of {list(UNITS)}, not {value!r}")
    return value


def optional_int(entry: dict, name: str) -> int | None:
    return None if entry.get(name) is None else int(entry[name])


def stream_target(entry: dict, stream: str) -> str | None:
    if stream not in STREAMS:
        raise ValueError(f"{entry['spell']} {KIND} stream is one of {sorted(STREAMS)}, not {stream!r}")
    on = entry.get('on')
    if stream != COOLDOWN_MODIFY:
        return unit(entry, 'on', on)
    if on is not None:
        raise ValueError(f"{entry['spell']} {KIND} cooldown_modify counts the caster's own packets: no 'on'")
    return None


def tick_period_spec(entry: dict) -> TickPeriodSpec:
    stream = entry['stream']
    on = stream_target(entry, stream)
    power = optional_int(entry, 'power')
    if power is not None and stream != 'spell_energize':
        raise ValueError(f"{entry['spell']} {KIND} power filters a spell_energize stream only")
    force_crit = entry.get('force_crit')
    if force_crit is not None and force_crit not in FORCE_CRIT_RATINGS:
        raise ValueError(f"{entry['spell']} {KIND} force_crit is one of {sorted(FORCE_CRIT_RATINGS)}")
    spell, effect = (int(value) for value in entry['amplitude'])
    spec = TickPeriodSpec(
        entry['spell'], entry['name'], entry['quote'], (spell, effect), stream, int(entry['event_spell']), on,
        optional_int(entry, 'trigger_spell'), unit(entry, 'trigger_target', entry.get('trigger_target', TARGET)),
        int(entry['window_ms']), int(entry.get('poll_ms', 1)), int(entry.get('events', CAST_PERIOD_MINIMUM_CASTS)),
        power, tuple(int(value) for value in entry.get('learn', ())),
        tuple(fixture(entry, raw) for raw in entry.get('fixtures', ())),
        force_crit, tuple(setup_cast(raw) for raw in entry.get('setup_casts', ())), flag(entry, 'control'),
        entry.get('label_suffix', 'tick_period'), optional_int(entry, 'quote_spell'),
        optional_int(entry, 'caster_health'), dummy_distance(entry))
    if not 0 <= effect <= 2:
        raise ValueError(f'{spec.spell} {KIND} amplitude names effect {effect}, not an effect 0-2')
    if spec.events < GAP_EVENTS:
        raise ValueError(f'{spec.spell} {KIND} needs at least {GAP_EVENTS} events: one gap')
    if spec.poll_ms < 1:
        raise ValueError(f'{spec.spell} {KIND} poll_ms is at least 1')
    if spec.trigger_spell is None and not spec.setup_casts:
        raise ValueError(f'{spec.spell} {KIND} without a trigger_spell needs the setup_casts that cause the ticks')
    if spec.caster_health is not None and spec.caster_health <= 0:
        raise ValueError(f'{spec.spell} {KIND} caster_health is above 0')
    return spec


def stated_period(records: Records, spec: TickPeriodSpec) -> int:
    spell, effect = spec.amplitude
    period = int(records.field('Spell', spell, f'EffectAmplitude[{effect}]'))
    if period <= 0:
        raise ValueError(f'{spec.spell} {KIND} amplitude {spell} effect {effect} has no EffectAmplitude in the DBC')
    return period


def check_window(spec: TickPeriodSpec, period: int, band: float):
    spacing = spec.poll_ms + AURA_WINDOW_STEP_OVERHEAD_MS
    if spacing >= band:
        raise ValueError(f'{spec.spell} {KIND} polls every {spacing} ms of game time, not below the {band:g} ms band '
                         f'of a {period} ms period')
    if spec.window_ms < spec.events * period + band:
        raise ValueError(f'{spec.spell} {KIND} window {spec.window_ms} ms holds fewer than {spec.events} periods of '
                         f'{period} ms plus the {band:g} ms band')


def quoted_entry(records: Records, spec: TickPeriodSpec, period: int):
    if spec.quote_spell is None:
        return behaviour_entry(records, spec.spell, spec.name, KIND, spec.quote, float(period))
    if f'@s:{spec.quote_spell}:' not in cleaned_tooltip(records, spec.spell):
        raise ValueError(f'{spec.spell} {KIND} quote_spell {spec.quote_spell} is not a tooltip the {spec.spell} '
                         f'tooltip pulls (@s:{spec.quote_spell}:)')
    return behaviour_entry(records, spec.quote_spell, spec.name, KIND, spec.quote, float(period))


def read_label(spec: TickPeriodSpec, read: str) -> str:
    return f'{spec.spell} {KIND} {spec.label_suffix} {read}'


def count_step(spec: TickPeriodSpec, label: str) -> dict:
    if spec.stream == AURA_APPLY:
        return measurement(label, spec.on, STREAMS[AURA_APPLY], spell=spec.event_spell)
    fields = {'spell': spec.event_spell}
    if spec.on is not None:
        fields['target'] = spec.on
    if spec.power is not None:
        fields['power'] = spec.power
    return measurement(label, CASTER, STREAMS[spec.stream], **fields)


def fixture_steps(spec: TickPeriodSpec) -> list[dict]:
    steps = [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': stacks[0] if stacks else 1,
              **({'target': on, 'caster': CASTER} if on != CASTER else {})} for aura, on, *stacks in spec.fixtures]
    if spec.caster_health is not None:
        steps.append({'action': 'set_health', 'actor': CASTER, 'value': spec.caster_health,
                      'maximum': spec.caster_health})
    return steps


def paid_steps(records: Records, spell: int) -> list[dict]:
    facts = facts_of(records, spell)
    if facts.mana_cost > 0 and not facts.mana_cost_percentage and not facts.mana_cost_per_level:
        return pay_power_steps(facts.power_type, facts.mana_cost)
    return []


def cause_steps(records: Records, spec: TickPeriodSpec) -> list[dict]:
    steps = []
    for actor, spell, target, wait_ms in spec.setup_casts:
        if actor == CASTER:
            steps += paid_steps(records, spell) + [{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spell}]
        steps += [{'action': 'cast', 'actor': actor, 'spell': spell, 'target': target},
                  {'action': 'wait', 'label': 'tick period setup', 'ms': wait_ms}]
    if spec.trigger_spell is not None:
        steps += [{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spec.trigger_spell}]
        steps += paid_steps(records, spec.trigger_spell)
    return steps


def player(class_file: dict, spec: TickPeriodSpec) -> dict:
    fixture = player_fixture(class_file)
    return {**fixture, FORCE_CRIT_RATINGS[spec.force_crit]: FORCED_CRIT_RATING} if spec.force_crit else fixture


def tick_period_scenario(class_file: dict, spec: TickPeriodSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    period = stated_period(records, spec)
    band = bonus_band(float(period))
    check_window(spec, period, band)
    entry = quoted_entry(records, spec, period)
    control, start, failure = (read_label(spec, read) for read in ('control', 'start', 'trigger failure'))
    learned = dict.fromkeys([*([spec.trigger_spell] if spec.trigger_spell else []), *spec.learn,
                             *(spell for actor, spell, _, _ in spec.setup_casts if actor == CASTER)])
    steps = (base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in learned]
             + fixture_steps(spec) + [count_step(spec, control)] + cause_steps(records, spec)
             + [measurement(start, CASTER, 'game_time_ms')]
             + ([{'action': 'cast', 'actor': CASTER, 'spell': spec.trigger_spell, 'target': spec.trigger_target}]
                if spec.trigger_spell else []))
    elapsed, reads = 0, []
    while elapsed <= spec.window_ms:
        row = [read_label(spec, f'{len(reads)} time'), read_label(spec, f'{len(reads)} events')]
        steps += [measurement(row[0], CASTER, 'game_time_ms'), count_step(spec, row[1]),
                  {'action': 'wait', 'label': 'tick period poll', 'ms': spec.poll_ms}]
        reads.append(row)
        elapsed += spec.poll_ms + AURA_WINDOW_STEP_OVERHEAD_MS
    if spec.trigger_spell:
        steps.append(measurement(failure, CASTER, FAILURE_METRIC, spell=spec.trigger_spell))
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour tick period'
                f'{" control" if spec.control else ""}',
        'contract': contract(spec, period, band),
        'players': [player(class_file, spec)],
        'creatures': [creature_fixture(class_file) if spec.dummy_distance is None
                      else creature_fixture(class_file, spec.dummy_distance)],
        'steps': steps}
    model = {'kind': KIND, 'metric': STREAMS[spec.stream], 'quote': entry.quote, 'expected_ms': period,
             'band_ms': band, 'reads': reads, 'control_label': control, 'start_label': start,
             'window_ms': spec.window_ms, 'events': spec.events}
    if spec.trigger_spell:
        model['failure_label'] = failure
    if spec.control:
        model['control'] = True
    elif spec.events == GAP_EVENTS:
        model['gaps'] = {'casts_per_event': 1, 'expected_ms': [period], 'band_ms': [band]}
    else:
        model['first_tick_at_apply'] = True
    expectation = Expectation(f'{spec.spell} {BEHAVIOUR_METRIC_DELTA} {spec.label_suffix}', BEHAVIOUR_METRIC_DELTA,
                              spec.spell, spec.event_spell, None, '0' if spec.control else str(period),
                              prose_rule(entry.quote, spec.quote_spell or spec.spell), model)
    return timed(scenario, waited_ms(steps)), [expectation]


def contract(spec: TickPeriodSpec, period: int, band: float) -> str:
    spell, effect = spec.amplitude
    events = (f'{spec.stream} events of {spec.event_spell}'
              + (f' on the {spec.on}' if spec.on else ' (the caster\'s cooldown-modify packets)')
              + (' (new or refreshed applications of the aura)' if spec.stream == AURA_APPLY else '')
              + (f', power {spec.power}' if spec.power is not None else ''))
    arm = (f'Control arm: no {events} may be read over the window.' if spec.control else
           (f'The two events must lie {period} ms +- {band:g} ms apart (G-19), bracketed between the polls.'
            if spec.events == GAP_EVENTS else
            f'(last event - first event) / (events - 1) must lie inside {period} ms +- {band:g} ms (G-19), each event '
            f'bracketed between two polls; at least {CAST_PERIOD_MINIMUM_CASTS} events, a first event inside the '
            f'first poll is anchored at the start stamp.'))
    cause = (f'{spec.trigger_spell} cast at the {spec.trigger_target}' if spec.trigger_spell
             else 'the real setup casts, the start stamp right after them,')
    setup = [[actor, cast, target, wait_ms] for actor, cast, target, wait_ms in spec.setup_casts]
    pulled = (f' The quote is in the {spec.quote_spell} tooltip the {spec.spell} tooltip pulls.'
              if spec.quote_spell else '')
    learned = list(dict.fromkeys([*([spec.trigger_spell] if spec.trigger_spell else []), *spec.learn]))
    return (f'{cause} (learned {learned}, precondition fixtures {[list(fixture) for fixture in spec.fixtures]}'
            + (f', caster health {spec.caster_health}' if spec.caster_health is not None else '')
            + (f', dummy {spec.dummy_distance:g} yd away' if spec.dummy_distance is not None else '')
            + (f', forced {spec.force_crit} crit rating' if spec.force_crit else '')
            + (f', real setup casts {setup}' if setup else '')
            + f'); the game time and the {events} are read every {spec.poll_ms} ms of wait over {spec.window_ms} ms '
            f'of game time from the start stamp; none before the cause'
            + ('; the trigger cast must not fail' if spec.trigger_spell else '')
            + f'. Stated period: {spell} EffectAmplitude[{effect}] = {period} ms. {arm}{pulled}')


def tick_period_verdict(base, run, model: dict):
    from compare import missing_measurement
    labels = [*([model['failure_label']] if 'failure_label' in model else []), model['control_label'],
              model['start_label'], *(label for pair in model['reads'] for label in pair)]
    missing = next((label for label in labels if run.values.get(label) is None), None)
    if missing is not None:
        return replace(base, status='unmeasured', explanation=missing_measurement(run, missing))
    failure = run.values.get(model.get('failure_label'), 0.0)
    if failure:
        return replace(base, status='unmeasured', measured=failure,
                       explanation=f'the trigger cast failed with reason {failure:g}: no period to read')
    if not model.get('control'):
        return cast_period_verdict(base, run, model)
    times = [run.values[pair[0]] for pair in model['reads']]
    counts = [run.values[model['control_label']], *(run.values[pair[1]] for pair in model['reads'])]
    reach = times[-1] - run.values[model['start_label']]
    needed = model['events'] * model['expected_ms']
    if max(counts):
        return replace(base, status='alert', measured=max(counts), expected=0.0,
                       explanation=f'the control arm reads {max(counts):g} events over {reach:g} ms of game time '
                                   f'(expected none)')
    if reach < needed:
        return replace(base, status='unmeasured', measured=0.0, expected=0.0,
                       explanation=f'the control arm polls {reach:g} ms of game time, fewer than the {needed:g} ms the '
                                   f'treatment needs: an absence that short proves nothing')
    return replace(base, status='ok', measured=0.0, expected=0.0,
                   explanation=f'no event over {reach:g} ms of game time from the start stamp, as the control arm '
                               f'expects')


def scenario(class_file: dict, entry: dict) -> tuple[dict, list[Expectation]]:
    return tick_period_scenario(class_file, tick_period_spec(entry))


def label(entry: dict) -> list[str]:
    return [f"{entry['spell']} behaviour_metric_delta {entry.get('label_suffix', 'tick_period')}"]


JUDGES = {BEHAVIOUR_METRIC_DELTA: tick_period_verdict}
