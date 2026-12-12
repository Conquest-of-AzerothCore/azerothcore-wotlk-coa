from dataclasses import dataclass, replace
from pathlib import Path
import re
from statistics import NormalDist, fmean, variance

from behaviours import BEHAVIOUR_METRIC_DELTA, behaviour_entry, prose_rule, waited_ms
from compare import Run, Verdict, missing_measurement
from hits import base_mana_steps, creature_fixture, timed
from kinds.power_term_direction import DIRECTION_PROBABILITY, OK_TEXT, quantile_text, reaches, welch
from profile import CASTER, DBC_DIR, base_steps, measurement, player_fixture
from tooltip import Records
from values import DUMMY_DISTANCE, Expectation, TARGET, dataset, facts_of, required_aura_steps

KIND = 'extra_target_direction'
ORDER = 70
EXTRA = 'extra'
UNITS = (TARGET, EXTRA)
MINIMUM_CASTS = 10
MAXIMUM_CASTS = 40
MINIMUM_SAMPLES = 10
MAXIMUM_EXTRA_DISTANCE_YD = 7.0
DEFAULT_LABEL_SUFFIX = 'extra_target_direction'
DEFAULT_EMPOWER_WAIT_MS = 1600
DEFAULT_CAST_WAIT_MS = 1500
REFUSED_FIELDS = frozenset({'expected', 'expected_ratio', 'ratio', 'tolerance', 'band_points'})
FIGURE = re.compile(r'\d|\$|%')
EMPOWER_READ = 'empower aura'


@dataclass(frozen=True)
class ExtraTargetDirectionSpec:
    spell: int
    name: str
    quote: str
    hit_spell: int
    casts: int
    extra_distance: float
    empower_spell: int | None = None
    empower_aura: int | None = None
    empower_wait_ms: int = DEFAULT_EMPOWER_WAIT_MS
    cast_wait_ms: int = DEFAULT_CAST_WAIT_MS
    caster_auras: tuple[tuple[int, int], ...] = ()
    label_suffix: str = DEFAULT_LABEL_SUFFIX


def positive_id(value) -> bool:
    return type(value) is int and value > 0


def aura_pairs(spell: int, raw) -> tuple[tuple[int, int], ...]:
    if not isinstance(raw, list) or not all(
            isinstance(pair, list) and len(pair) == 2 and positive_id(pair[0]) and positive_id(pair[1])
            for pair in raw):
        raise ValueError(f'{spell} {KIND} caster_auras is a list of [spell, stacks] pairs, not {raw!r}')
    return tuple((pair[0], pair[1]) for pair in raw)


def whole_ms(spell: int, name: str, value) -> int:
    if type(value) is not int or value < 0:
        raise ValueError(f'{spell} {KIND} {name} {value!r} is a whole number of at least 0')
    return value


def extra_target_direction_spec(entry: dict) -> ExtraTargetDirectionSpec:
    spell = entry['spell']
    refused = sorted(REFUSED_FIELDS.intersection(entry))
    if refused or FIGURE.search(entry['quote']):
        raise ValueError(f'{spell} {KIND} judges a direction only: no figure field ({refused}) and no digit, $ or % '
                         f'in the quote; a figure goes to hit_ratio or mean_ratio with its own proof')
    casts = entry.get('casts')
    if type(casts) is not int or not MINIMUM_CASTS <= casts <= MAXIMUM_CASTS:
        raise ValueError(f'{spell} {KIND} casts {casts!r}: a whole count from {MINIMUM_CASTS} to {MAXIMUM_CASTS}')
    distance = entry.get('extra_distance')
    if type(distance) not in (int, float) or not 0 < distance <= MAXIMUM_EXTRA_DISTANCE_YD:
        raise ValueError(f'{spell} {KIND} extra_distance {distance!r}: yards behind the primary dummy, above 0 and at '
                         f'most {MAXIMUM_EXTRA_DISTANCE_YD:g}')
    hit_spell = entry.get('hit_spell')
    empower_spell = entry.get('empower_spell')
    empower_aura = entry.get('empower_aura', empower_spell)
    for name, value in (('hit_spell', hit_spell), ('empower_spell', empower_spell), ('empower_aura', empower_aura)):
        if value is not None and not positive_id(value):
            raise ValueError(f'{spell} {KIND} {name} is a positive spell id, not {value!r}')
    if hit_spell is None:
        raise ValueError(f'{spell} {KIND} needs the hit_spell whose damage is read on both dummies')
    if empower_spell == hit_spell:
        raise ValueError(f'{spell} {KIND} empower_spell {empower_spell} is the hit spell itself')
    return ExtraTargetDirectionSpec(
        int(spell), entry['name'], entry['quote'], hit_spell, casts, float(distance), empower_spell, empower_aura,
        whole_ms(spell, 'empower_wait_ms', entry.get('empower_wait_ms', DEFAULT_EMPOWER_WAIT_MS)),
        whole_ms(spell, 'cast_wait_ms', entry.get('cast_wait_ms', DEFAULT_CAST_WAIT_MS)),
        aura_pairs(spell, entry.get('caster_auras', [])), entry.get('label_suffix', DEFAULT_LABEL_SUFFIX))


def read_label(spec: ExtraTargetDirectionSpec, read: str, cast: int) -> str:
    return f'{spec.spell} {spec.label_suffix} {read} {cast}'


def reads(spec: ExtraTargetDirectionSpec) -> dict:
    found = {unit: {'totals': [read_label(spec, f'{unit} total', cast) for cast in range(spec.casts + 1)],
                    'counts': [read_label(spec, f'{unit} count', cast) for cast in range(spec.casts + 1)]}
             for unit in UNITS}
    if spec.empower_aura is not None:
        found[EMPOWER_READ] = [read_label(spec, EMPOWER_READ, cast) for cast in range(1, spec.casts + 1)]
    return found


def unit_reads(spec: ExtraTargetDirectionSpec, labels: dict, cast: int) -> list[dict]:
    return [step for unit in UNITS for step in (
        measurement(labels[unit]['totals'][cast], CASTER, 'spell_damage_total', spell=spec.hit_spell, target=unit,
                    critical=False),
        measurement(labels[unit]['counts'][cast], CASTER, 'spell_damage_count', spell=spec.hit_spell, target=unit,
                    critical=False))]


def cast_block(records: Records, class_file: dict, spell: int, wait_ms: int, label: str) -> list[dict]:
    facts = facts_of(records, spell)
    return (base_mana_steps(class_file, facts)
            + [{'action': 'reset_cooldown', 'actor': CASTER, 'spell': spell}]
            + required_aura_steps(facts)
            + [{'action': 'cast', 'actor': CASTER, 'spell': spell, 'target': TARGET},
               {'action': 'wait', 'label': label, 'ms': facts.cast_time_ms + wait_ms}])


def extra_target_direction_scenario(class_file: dict, spec: ExtraTargetDirectionSpec
                                    ) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, KIND, spec.quote, 0.0)
    labels = reads(spec)
    learned = [spec.hit_spell] + ([spec.empower_spell] if spec.empower_spell is not None else [])
    steps = base_steps(class_file) + [{'action': 'learn', 'actor': CASTER, 'spell': spell} for spell in learned]
    steps += unit_reads(spec, labels, 0)
    for cast in range(1, spec.casts + 1):
        if spec.empower_spell is not None:
            steps += cast_block(records, class_file, spec.empower_spell, spec.empower_wait_ms, 'empower cast')
        steps += [{'action': 'set_aura', 'actor': CASTER, 'spell': spell, 'stacks': stacks}
                  for spell, stacks in spec.caster_auras]
        if spec.empower_aura is not None:
            steps.append(measurement(labels[EMPOWER_READ][cast - 1], CASTER, 'aura', spell=spec.empower_aura))
        steps += cast_block(records, class_file, spec.hit_spell, spec.cast_wait_ms, 'hit cast')
        steps += unit_reads(spec, labels, cast)
    primary = creature_fixture(class_file)
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour extra target direction',
        'contract': contract(spec),
        'players': [player_fixture(class_file)],
        'creatures': [primary, {**creature_fixture(class_file), 'id': EXTRA,
                                'distance': DUMMY_DISTANCE + spec.extra_distance}],
        'steps': steps}
    model = {'kind': KIND, 'metric': 'spell_damage_total', 'quote': entry.quote, 'hit_spell': spec.hit_spell,
             'direction_probability': DIRECTION_PROBABILITY, 'minimum_samples': MINIMUM_SAMPLES, 'reads': labels,
             **({'empower_aura': spec.empower_aura} if spec.empower_aura is not None else {})}
    expectation = Expectation(f'{spec.spell} {BEHAVIOUR_METRIC_DELTA} {spec.label_suffix}', BEHAVIOUR_METRIC_DELTA,
                              spec.spell, spec.hit_spell, None, 'extra below primary',
                              prose_rule(entry.quote, spec.spell), model)
    return timed(scenario, waited_ms(steps)), [expectation]


def contract(spec: ExtraTargetDirectionSpec) -> str:
    empower = (f' Before each cast {spec.empower_spell} is cast and {spec.empower_wait_ms} ms pass; the caster\'s '
               f'aura {spec.empower_aura} is read right before the hit cast and must be present every time, else '
               f'the run is not judged.' if spec.empower_spell is not None else
               (f' The caster\'s aura {spec.empower_aura} is read right before each hit cast and must be present every '
                f'time, else the run is not judged.' if spec.empower_aura is not None else ''))
    auras = ''.join(f' Aura {spell} is set on the caster at {stacks} stacks before each hit cast.'
                    for spell, stacks in spec.caster_auras)
    return (f'{spec.hit_spell} is cast {spec.casts} times at the primary dummy {DUMMY_DISTANCE:g} yd ahead; an extra '
            f'dummy stands {spec.extra_distance:g} yd behind it on the same line.{empower}{auras} After every cast '
            f'the non-critical damage total and count of {spec.hit_spell} are read on both dummies: each cast that '
            f'raised a dummy\'s count by one gives that dummy one sample. The primary mean must exceed the extra mean '
            f'by the one-sided {DIRECTION_PROBABILITY:.1%} Student t quantile at the Welch-Satterthwaite degrees of '
            f'freedom (Welch standard error; z {NormalDist().inv_cdf(DIRECTION_PROBABILITY):.2f} at infinite '
            f'freedom), with at least {MINIMUM_SAMPLES} samples on each dummy: {OK_TEXT}. A server that deals the '
            f'extra target as much as the primary passes with at most {1 - DIRECTION_PROBABILITY:.1%} per run, '
            f'so at most 0.0001% over a pair, proving the "{spec.quote}" clause as a direction, with no amount.')


def unit_samples(values: dict, labels: dict) -> list[float]:
    totals = [values[label] for label in labels['totals']]
    counts = [values[label] for label in labels['counts']]
    return [totals[cast] - totals[cast - 1] for cast in range(1, len(totals)) if counts[cast] - counts[cast - 1] == 1]


def extra_target_direction_verdict(base: Verdict, run: Run, model: dict) -> Verdict:
    labels = model['reads']
    every = [label for unit in UNITS for read in labels[unit].values() for label in read] + labels.get(EMPOWER_READ, [])
    missing = next((label for label in every if run.values.get(label) is None), None)
    if missing is not None:
        return replace(base, status='unmeasured', explanation=missing_measurement(run, missing))
    absent = [cast + 1 for cast, label in enumerate(labels.get(EMPOWER_READ, [])) if run.values[label] <= 0]
    if absent:
        return replace(base, status='unmeasured',
                       explanation=f'aura {model["empower_aura"]} was absent before hit casts {absent}; the cause of '
                                   f'the extra target was not held, so the run is not judged')
    samples = {unit: unit_samples(run.values, labels[unit]) for unit in UNITS}
    short = {unit: len(found) for unit, found in samples.items() if len(found) < model['minimum_samples']}
    if short:
        return replace(base, status='insufficient_trials',
                       explanation=f'fewer than {model["minimum_samples"]} non-critical hits of {model["hit_spell"]} '
                                   f'in {short}')
    means = {unit: fmean(found) for unit, found in samples.items()}
    shares = [(variance(samples[unit]) / len(samples[unit]), len(samples[unit])) for unit in UNITS]
    statistic = welch(means[TARGET] - means[EXTRA], shares)
    probability = model['direction_probability']
    stated = (f'mean non-critical hit of {model["hit_spell"]}: primary {means[TARGET]:.2f} ({len(samples[TARGET])}), '
              f'extra {means[EXTRA]:.2f} ({len(samples[EXTRA])}), ratio {means[EXTRA] / means[TARGET]:.4f} (observed, '
              f'not judged); primary minus extra {statistic.difference:.2f} (Welch standard error '
              f'{statistic.error:.2f}, z {statistic.z:.2f} against the one-sided t quantile '
              f'{quantile_text(probability, statistic.dof)})')
    detail = {'means': means, 'samples': {unit: len(found) for unit, found in samples.items()},
              'difference': statistic.difference, 'standard_error': statistic.error, 'z': statistic.z,
              'dof': statistic.dof}
    if not reaches(statistic.z, probability, statistic.dof):
        return replace(base, status='alert', measured=statistic.difference, detail=detail,
                       explanation=f'the extra target does not take strictly less damage than the primary: {stated}')
    return replace(base, status='ok', measured=statistic.difference, detail=detail,
                   explanation=f'{OK_TEXT}: {stated}')


def scenario(class_file: dict, entry: dict) -> tuple[dict, list[Expectation]]:
    return extra_target_direction_scenario(class_file, extra_target_direction_spec(entry))


def label(entry: dict) -> list[str]:
    return [f"{entry['spell']} {BEHAVIOUR_METRIC_DELTA} {entry.get('label_suffix', DEFAULT_LABEL_SUFFIX)}"]


JUDGES = {BEHAVIOUR_METRIC_DELTA: extra_target_direction_verdict}
