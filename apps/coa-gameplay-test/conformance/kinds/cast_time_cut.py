from dataclasses import dataclass, replace
import math
from pathlib import Path

from behaviours import (BEHAVIOUR_METRIC_DELTA, CONDITION_CONTRAST, LEARNED_CONTRAST, behaviour_entry,
                        dummy_placement, dummy_placement_text, hit_ratio_cast, prose_rule, waited_ms)
from bonus import bonus_band
from compare import Run, Verdict, missing_measurement
from hits import creature_fixture, timed
from kinds.pushback_reduction import PUSHBACK_POLL_MS
from profile import CASTER, DBC_DIR, base_steps, measurement, player_fixture
from tooltip import Records
from values import Expectation, GCD_WAIT_MS, TARGET, dataset, facts_of

KIND = 'cast_time_cut'
ORDER = 7
CAST_TIME_METRIC = 'cast_time_casting'
ARMS = ('control', 'treatment')
TARGETS = (CASTER, TARGET)
MINIMUM_REPEATS = 2
Z_99 = 2.576


@dataclass(frozen=True)
class PriorCast:
    spell: int
    target: str
    wait_ms: int


@dataclass(frozen=True)
class CastTimeCutSpec:
    spell: int
    name: str
    quote: str
    cast_spell: int
    cast_target: str
    cast_power: int | None
    expected_pct: float
    windows: tuple[tuple[int, int], tuple[int, int]]
    repeats: int
    treatment_learn: tuple[int, ...] = ()
    treatment_auras: tuple[tuple[int, int], ...] = ()
    treatment_casts: tuple[PriorCast, ...] = ()
    label_suffix: str = ''
    dummy_distance: float | None = None
    target_auras: tuple[tuple[int, int], ...] = ()
    base_cast_ms: int | None = None


def cast_time_label(spec: CastTimeCutSpec) -> str:
    return f'{spec.spell} {BEHAVIOUR_METRIC_DELTA}' + (f' {spec.label_suffix}' if spec.label_suffix else '')


def cast_time_mark(spec: CastTimeCutSpec, name: str, mark: str) -> str:
    return f'{cast_time_label(spec)} {name} {mark}'


def cast_time_contrast(spec: CastTimeCutSpec) -> str:
    return LEARNED_CONTRAST if spec.treatment_learn else CONDITION_CONTRAST


def cast_time_cut_validate(records: Records, spec: CastTimeCutSpec) -> int:
    dbc_cast_ms = facts_of(records, spec.cast_spell).cast_time_ms
    if dbc_cast_ms <= 0:
        raise ValueError(f'{spec.spell} {KIND} needs a cast spell with a cast time; {spec.cast_spell} is instant')
    full_ms = spec.base_cast_ms if spec.base_cast_ms is not None else dbc_cast_ms
    if not 0 < spec.expected_pct < 100:
        raise ValueError(f'{spec.spell} {KIND} expects a cut between 0 and 100%, not {spec.expected_pct:g}')
    if spec.repeats < MINIMUM_REPEATS:
        raise ValueError(f'{spec.spell} {KIND} repeats each arm at least {MINIMUM_REPEATS} times')
    if spec.cast_target not in TARGETS or any(cast.target not in TARGETS for cast in spec.treatment_casts):
        raise ValueError(f'{spec.spell} {KIND} casts at one of {TARGETS}')
    if not spec.treatment_learn and not spec.treatment_auras and not spec.treatment_casts:
        raise ValueError(f'{spec.spell} {KIND} treatment needs learn, auras or casts')
    if any(stacks < 1 for _, stacks in spec.treatment_auras) or any(cast.wait_ms < 0 for cast in spec.treatment_casts):
        raise ValueError(f'{spec.spell} {KIND} sets treatment auras at one stack or more and waits 0 ms or more')
    if any(stacks < 1 for _, stacks in spec.target_auras):
        raise ValueError(f'{spec.spell} {KIND} sets target auras at one stack or more')
    if spec.target_auras and spec.cast_target != TARGET:
        raise ValueError(f'{spec.spell} {KIND} sets target auras on the {TARGET}, so {spec.cast_spell} needs the '
                         f'{TARGET} as its target, not {spec.cast_target!r}')
    ends = (full_ms, full_ms * (1 - spec.expected_pct / 100))
    for (low, high), end in zip(spec.windows, ends):
        if not 0 < low < end < high:
            raise ValueError(f'{spec.spell} {KIND} window ({low}, {high}) must hold the expected cast end '
                             f'{end:g} ms after the cast start')
    return full_ms


def cast_time_cut_scenario(class_file: dict, spec: CastTimeCutSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    full_ms = cast_time_cut_validate(records, spec)
    entry = behaviour_entry(records, spec.spell, spec.name, KIND, spec.quote, spec.expected_pct)
    windows = dict(zip(ARMS, spec.windows))
    polls = {}

    def cast(arm: str, sample: int) -> list[dict]:
        name = f'{arm} {sample}'
        low, high = windows[arm]
        steps = []
        if arm == ARMS[1]:
            for prior in spec.treatment_casts:
                steps += hit_ratio_cast(records, prior.spell, CASTER, prior.target)
                steps.append({'action': 'wait', 'label': f'{name} after {prior.spell}', 'ms': prior.wait_ms})
            steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': stacks}
                      for aura, stacks in spec.treatment_auras]
        steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': stacks, 'target': TARGET,
                   'caster': CASTER} for aura, stacks in spec.target_auras]
        prepared = hit_ratio_cast(records, spec.cast_spell, CASTER, spec.cast_target, spec.cast_power)[:-1]
        steps += prepared[:-1] + [measurement(cast_time_mark(spec, name, 'start'), CASTER, 'game_time_ms'),
                                  prepared[-1], {'action': 'wait', 'label': f'{name} to the window', 'ms': low}]
        marks = []
        for index in range((high - low) // PUSHBACK_POLL_MS + 1):
            casting, time = cast_time_mark(spec, name, f'{index} casting'), cast_time_mark(spec, name, f'{index} at')
            steps += [measurement(time, CASTER, 'game_time_ms'), measurement(casting, CASTER, 'casting'),
                      {'action': 'wait', 'label': f'{name} poll', 'ms': PUSHBACK_POLL_MS}]
            marks.append([time, casting])
        polls[name] = marks
        return steps + [{'action': 'wait', 'label': f'{name} settle', 'ms': GCD_WAIT_MS}]

    learned = [spec.cast_spell] + [prior.spell for prior in spec.treatment_casts]
    steps = (base_steps(class_file)
             + [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in dict.fromkeys(learned)]
             + [step for sample in range(1, spec.repeats + 1) for step in cast(ARMS[0], sample)]
             + [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in spec.treatment_learn]
             + [step for sample in range(1, spec.repeats + 1) for step in cast(ARMS[1], sample)])
    distance = dummy_placement(records, spec.spell, spec.dummy_distance, None)
    treatment = ', '.join(
        ([f'learns {list(spec.treatment_learn)}'] if spec.treatment_learn else [])
        + ([f'casts {[[prior.spell, prior.target, prior.wait_ms] for prior in spec.treatment_casts]} (spell, target, '
            f'wait ms) before every cast'] if spec.treatment_casts else [])
        + ([f'sets {[list(aura) for aura in spec.treatment_auras]} (spell, stacks) on the caster before every cast']
           if spec.treatment_auras else []))
    cast_note = f' ({full_ms} ms server baseline cast time)' if spec.base_cast_ms is not None else f' ({full_ms} ms)'
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour cast time cut'
                + (f' {spec.label_suffix}' if spec.label_suffix else ''),
        'contract': (f'{spec.repeats} casts of {spec.cast_spell}{cast_note} at the {spec.cast_target} in a '
                     f'control arm, then {spec.repeats} in a treatment arm that {treatment}. Each cast start and '
                     f'every poll of the caster\'s casting state are stamped in game time; a cast ends between its '
                     f'last casting and its first idle poll. The mean treatment end over the mean control end '
                     f'(bracket middles) must cut the cast time by {spec.expected_pct:g}% within the G-19 band, '
                     f'judged on its 99% interval.') + target_auras_text(spec) + dummy_placement_text(distance),
        'players': [player_fixture(class_file)],
        'creatures': [creature_fixture(class_file, distance)],
        'steps': steps}
    model = {'kind': KIND, 'metric': CAST_TIME_METRIC, 'contrast': cast_time_contrast(spec), 'quote': entry.quote,
             'expected_pct': spec.expected_pct, 'band': bonus_band(spec.expected_pct),
             'samples': {arm: [{'start': cast_time_mark(spec, f'{arm} {sample}', 'start'),
                                'polls': polls[f'{arm} {sample}']} for sample in range(1, spec.repeats + 1)]
                         for arm in ARMS}}
    expectation = Expectation(cast_time_label(spec), BEHAVIOUR_METRIC_DELTA, spec.spell, spec.cast_spell, None,
                              str(spec.expected_pct), prose_rule(entry.quote, spec.spell), model)
    return timed(scenario, waited_ms(steps)), [expectation]


def target_auras_text(spec: CastTimeCutSpec) -> str:
    if not spec.target_auras:
        return ''
    return (f' In both arms the caster sets {[list(aura) for aura in spec.target_auras]} (spell, stacks) on the '
            f'{TARGET} right before every cast of {spec.cast_spell}, so a cast that needs that state on its target is '
            f'not refused.')


def target_auras_of(entry: dict) -> tuple[tuple[int, int], ...]:
    raw = entry.get('target_auras', ())
    if (not isinstance(raw, (list, tuple))
            or any(not isinstance(item, (list, tuple)) or len(item) != 2
                   or any(type(value) is not int for value in item) for item in raw)):
        raise ValueError(f'{entry["spell"]} {KIND} target_auras are [aura, stacks] pairs of whole numbers, not {raw!r}')
    return tuple((aura, stacks) for aura, stacks in raw)


def prior_cast_of(raw) -> PriorCast:
    if not isinstance(raw, dict) or set(raw) - {'spell', 'target', 'wait_ms'} or 'spell' not in raw:
        raise ValueError(f'{KIND} treatment cast is {{"spell", "target", "wait_ms"}}, not {raw!r}')
    return PriorCast(int(raw['spell']), raw.get('target', TARGET), int(raw.get('wait_ms', 0)))


def base_cast_ms_of(entry: dict) -> int | None:
    if 'base_cast_ms' not in entry or entry['base_cast_ms'] is None:
        return None
    raw = entry['base_cast_ms']
    if type(raw) is not int or raw <= 0:
        raise ValueError(f'{entry["spell"]} {KIND} base_cast_ms is a whole number of ms above 0, not {raw!r}')
    return raw


def cast_time_cut_spec(entry: dict) -> CastTimeCutSpec:
    windows = tuple((int(low), int(high)) for low, high in entry['windows'])
    if len(windows) != len(ARMS):
        raise ValueError(f'{entry["spell"]} {KIND} polls one window per arm {ARMS}')
    return CastTimeCutSpec(int(entry['spell']), entry['name'], entry['quote'], int(entry['cast_spell']),
                           entry.get('cast_target', CASTER),
                           None if entry.get('cast_power') is None else int(entry['cast_power']),
                           float(entry['expected_pct']),
                           windows, int(entry['repeats']),
                           tuple(int(spell) for spell in entry.get('treatment_learn', ())),
                           tuple((int(spell), int(stacks)) for spell, stacks in entry.get('treatment_auras', ())),
                           tuple(prior_cast_of(raw) for raw in entry.get('treatment_casts', ())),
                           entry.get('label_suffix', ''),
                           None if entry.get('dummy_distance') is None else float(entry['dummy_distance']),
                           target_auras_of(entry), base_cast_ms_of(entry))


def cast_end_bounds(run: Run, phase: dict) -> tuple[float | None, float | None] | str:
    start = run.values.get(phase['start'])
    if start is None:
        return missing_measurement(run, phase['start'])
    last_casting, first_idle = None, None
    for time_label, casting_label in phase['polls']:
        at, casting = run.values.get(time_label), run.values.get(casting_label)
        if at is None or casting is None:
            return missing_measurement(run, time_label if at is None else casting_label)
        if casting >= 0.5:
            if first_idle is not None:
                return f'the caster casts again at {at - start:g} ms after an idle poll'
            last_casting = at - start
        elif first_idle is None:
            first_idle = at - start
    return last_casting, first_idle


def open_cut_verdict(base: Verdict, model: dict, bounds: dict) -> Verdict:
    def mean(values: list) -> float:
        return math.inf if None in values else sum(values) / len(values)

    lowest = {arm: sum(low or 0.0 for low, _ in pairs) / len(pairs) for arm, pairs in bounds.items()}
    highest = {arm: mean([high for _, high in pairs]) for arm, pairs in bounds.items()}
    cut_low = (1 - highest[ARMS[1]] / lowest[ARMS[0]]) * 100 if lowest[ARMS[0]] else -math.inf
    cut_high = (1 - lowest[ARMS[1]] / highest[ARMS[0]]) * 100
    expected, band = float(model['expected_pct']), float(model['band'])
    low, high = expected - band, expected + band
    status = 'alert' if cut_high < low or cut_low > high else 'unmeasured'
    return replace(base, status=status, expected=expected, low=low, high=high,
                   detail={'cut_range': [cut_low, cut_high]},
                   explanation=f'a cast did not end inside its polled window; the polls bound the cut to '
                               f'{cut_low:.4g}% to {cut_high:.4g}% against the stated {expected:g}%, band {low:g} to '
                               f'{high:g}: ' + ('wholly outside the band' if status == 'alert'
                                                else 'not decided, widen the window'))


def behaviour_cast_time_cut_verdict(base: Verdict, run: Run, model: dict) -> Verdict:
    bounds = {}
    for arm, samples in model['samples'].items():
        bounds[arm] = []
        for index, phase in enumerate(samples, 1):
            found = cast_end_bounds(run, phase)
            if isinstance(found, str):
                return replace(base, status='unmeasured', explanation=f'{arm} {index}: {found}')
            bounds[arm].append(found)
    if any(None in pair for pairs in bounds.values() for pair in pairs):
        return open_cut_verdict(base, model, bounds)
    means, spreads = {}, {}
    for arm, pairs in bounds.items():
        middles = [(last + first) / 2 for last, first in pairs]
        means[arm] = sum(middles) / len(middles)
        spreads[arm] = sum((middle - means[arm]) ** 2 for middle in middles) / (len(middles) - 1) / len(middles)
    control, treatment = means[ARMS[0]], means[ARMS[1]]
    measured = (1 - treatment / control) * 100
    half = Z_99 * math.sqrt(spreads[ARMS[1]] / control ** 2
                            + (treatment / control ** 2) ** 2 * spreads[ARMS[0]]) * 100
    expected, band = float(model['expected_pct']), float(model['band'])
    low, high = expected - band, expected + band
    if low - 1e-9 <= measured - half and measured + half <= high + 1e-9:
        status, reason = 'ok', 'the 99% interval lies inside the band'
    elif measured + half < low or measured - half > high:
        status, reason = 'alert', 'the 99% interval lies outside the band'
    else:
        status, reason = 'measured', 'the 99% interval crosses a band edge: effect present, not final'
    count = len(model['samples'][ARMS[0]])
    return replace(base, status=status, measured=measured, expected=expected, low=low, high=high,
                   detail={'mean_ends_ms': means, 'interval': [measured - half, measured + half]},
                   explanation=f'{count} casts per arm; mean cast ends (bracket middles) after the start in game '
                               f'time: control {control:.2f}, treatment {treatment:.2f} ms; the cast time falls by '
                               f'{measured:.4g}% (99% interval {measured - half:.4g} to {measured + half:.4g}) '
                               f'against the stated {expected:g}%, band {low:g} to {high:g}: {reason}')


def scenario(class_file: dict, entry: dict) -> tuple[dict, list[Expectation]]:
    return cast_time_cut_scenario(class_file, cast_time_cut_spec(entry))


def label(entry: dict) -> list[str]:
    return [f"{entry['spell']} behaviour_metric_delta"
            + (f" {entry['label_suffix']}" if entry.get('label_suffix') else '')]


JUDGES = {BEHAVIOUR_METRIC_DELTA: behaviour_cast_time_cut_verdict}
METRIC_EVIDENCE = {CAST_TIME_METRIC: 'state'}
STATE_PROMISES = {CAST_TIME_METRIC: r'cast time'}
