from dataclasses import dataclass, replace
from pathlib import Path

from behaviours import BEHAVIOUR_METRIC_DELTA, behaviour_entry, hit_ratio_cast, prose_rule, waited_ms
from hits import creature_fixture, timed
from profile import CASTER, DBC_DIR, base_steps, measurement, player_fixture
from tooltip import Records
from values import Expectation, dataset

KIND = 'bounce_amounts'
ORDER = 10

BOUNCE_BAND = 0.05
BOUNCE_FAR_MARGIN_YD = 16.0
BOUNCE_ARMS = ('control', 'treatment')
DAMAGE_MULTIPLIER_MODIFIER = 'damage_multiplier'
SPELL_AURA_ADD_PCT_MODIFIER = 108
SPELLMOD_DAMAGE_MULTIPLIER = 20


@dataclass(frozen=True)
class BounceAmountsSpec:
    spell: int
    name: str
    quote: str
    cast_spell: int
    hit_spell: int
    distances: tuple[float, ...]
    cast_wait_ms: int
    cast_power: int | None
    caster_auras: tuple[int, ...]
    label_suffix: str
    modifier: str | None = None
    casts: int = 1


def bounce_amounts_spec(entry: dict) -> BounceAmountsSpec:
    spec = BounceAmountsSpec(entry['spell'], entry['name'], entry['quote'], int(entry['cast_spell']),
                             int(entry['hit_spell']), tuple(float(value) for value in entry['distances']),
                             int(entry['cast_wait_ms']), entry.get('cast_power'),
                             tuple(int(spell) for spell in entry.get('caster_auras', ())),
                             entry.get('label_suffix', 'bounce_amounts'), entry.get('modifier'),
                             int(entry.get('casts', 1)))
    if spec.modifier not in (None, DAMAGE_MULTIPLIER_MODIFIER):
        raise ValueError(f'{spec.spell} bounce_amounts modifier is {DAMAGE_MULTIPLIER_MODIFIER!r}, not '
                         f'{spec.modifier!r}')
    if spec.casts < 1 or (spec.casts > 1 and spec.modifier is None):
        raise ValueError(f'{spec.spell} bounce_amounts casts more than once only with a modifier')
    if len(spec.distances) < 2 or list(spec.distances) != sorted(spec.distances) or spec.distances[0] <= 0:
        raise ValueError(f'{spec.spell} bounce_amounts needs the primary and at least one more dummy, nearest first')
    if spec.cast_wait_ms <= 0:
        raise ValueError(f'{spec.spell} bounce_amounts needs a positive cast_wait_ms')
    return spec


def bounce_dummy(index: int) -> str:
    return 'primary' if index == 0 else f'bounce{index}'


def bounce_label(spec: BounceAmountsSpec, arm: str, index: int, read: str) -> str:
    return f'{spec.spell} bounce_amounts {spec.label_suffix} {arm} {bounce_dummy(index)} {read}'


def damage_multiplier_points(records: Records, spec: BounceAmountsSpec) -> int:
    found = []
    for index in range(3):
        if (int(records.field('Spell', spec.spell, f'EffectApplyAuraName[{index}]') or 0) == SPELL_AURA_ADD_PCT_MODIFIER
                and int(records.field('Spell', spec.spell, f'EffectMiscValue[{index}]') or 0)
                == SPELLMOD_DAMAGE_MULTIPLIER):
            dice = int(records.field('Spell', spec.spell, f'EffectDieSides[{index}]') or 0)
            if dice > 1:
                raise ValueError(f'{spec.spell} bounce_amounts modifier effect {index} rolls {dice} die sides')
            found.append(int(records.field('Spell', spec.spell, f'EffectBasePoints[{index}]')) + dice)
    if len(found) != 1:
        raise ValueError(f'{spec.spell} bounce_amounts needs exactly one SPELLMOD_DAMAGE_MULTIPLIER percent effect, '
                         f'found {len(found)}')
    return found[0]


def base_multiplier(records: Records, spec: BounceAmountsSpec) -> float:
    return float(records.field('Spell', spec.hit_spell, 'EffectDamageMultiplier[0]'))


def control_ratios(records: Records, spec: BounceAmountsSpec) -> list[float]:
    return [base_multiplier(records, spec) ** jump for jump in range(1, len(spec.distances))]


def expected_ratios(records: Records, spec: BounceAmountsSpec) -> list[float]:
    multiplier = base_multiplier(records, spec)
    if spec.modifier == DAMAGE_MULTIPLIER_MODIFIER:
        multiplier *= 1 + damage_multiplier_points(records, spec) / 100
    return [multiplier ** jump for jump in range(1, len(spec.distances))]


def bounce_amounts_scenario(class_file: dict, spec: BounceAmountsSpec) -> tuple[dict, list[Expectation]]:
    records = Records(dataset(Path(class_file.get('dbc_dir', DBC_DIR))))
    entry = behaviour_entry(records, spec.spell, spec.name, 'bounce_amounts', spec.quote,
                            expected_ratios(records, spec)[0])
    ratios = expected_ratios(records, spec)
    far = len(spec.distances)
    distances = [*spec.distances, spec.distances[-1] + BOUNCE_FAR_MARGIN_YD]
    creatures = [{**creature_fixture(class_file), 'id': bounce_dummy(index), 'distance': distance}
                 for index, distance in enumerate(distances)]

    plain = {} if spec.modifier is None else {'critical': False}

    def reads(arm: str) -> list[dict]:
        return [measurement(bounce_label(spec, arm, index, read), CASTER, metric, spell=spec.hit_spell,
                            target=bounce_dummy(index), **plain)
                for index in range(far + 1)
                for read, metric in (('total', 'spell_damage_total'), ('count', 'spell_damage_count'))]

    def cast() -> list[dict]:
        return spec.casts * (hit_ratio_cast(records, spec.cast_spell, CASTER, bounce_dummy(0), spec.cast_power)
                             + [{'action': 'wait', 'label': 'bounce cast', 'ms': spec.cast_wait_ms}])

    steps = (base_steps(class_file)
             + [{'action': 'set_aura', 'actor': CASTER, 'spell': aura, 'stacks': 1} for aura in spec.caster_auras]
             + [{'action': 'learn', 'actor': CASTER, 'spell': spec.cast_spell}]
             + cast() + reads('control')
             + [{'action': 'learn', 'actor': CASTER, 'spell': spec.spell}]
             + cast() + reads('treatment'))
    scenario = {
        'schema': 1,
        'name': f'Conformance {class_file["name"]} {spec.name} {spec.spell} behaviour bounce amounts',
        'contract': (f'{spec.cast_spell} cast at the primary dummy without {spec.spell} (control), then with it '
                     f'learned (treatment); dummies at {list(spec.distances)} yd from the caster and one '
                     f'{BOUNCE_FAR_MARGIN_YD:g} yd beyond. The {spec.hit_spell} damage total and hit count of every '
                     f'dummy are read after each arm; the treatment hits are the difference. The control strikes '
                     f'the primary only; with the talent every further dummy is struck, the far one never, and the '
                     f'per-hit amounts, largest first, are the primary\'s times {[round(r, 4) for r in ratios]}.'),
        'players': [player_fixture(class_file)],
        'creatures': creatures,
        'steps': steps}
    model = {'kind': KIND, 'metric': 'spell_damage_total', 'quote': entry.quote, 'ratios': ratios, 'band': BOUNCE_BAND, 'far_index': far,
             'reads': {arm: [[bounce_label(spec, arm, index, read) for read in ('total', 'count')]
                             for index in range(far + 1)] for arm in BOUNCE_ARMS}}
    if spec.modifier is not None:
        model['control_ratios'] = control_ratios(records, spec)
        model['modifier'] = spec.modifier
        scenario['contract'] = (
            f'{spec.casts} casts of {spec.cast_spell} at the primary dummy without {spec.spell} (control), then '
            f'{spec.casts} with it learned (treatment); dummies at {list(spec.distances)} yd from the caster and one '
            f'{BOUNCE_FAR_MARGIN_YD:g} yd beyond. The non-critical {spec.hit_spell} damage total and hit count of '
            f'every dummy are read after each arm; the treatment hits are the difference. Both arms strike every '
            f'dummy in reach and never the far one. {spec.spell} is a SPELLMOD_DAMAGE_MULTIPLIER of '
            f'{damage_multiplier_points(records, spec):+d}% on the jump multiplier '
            f'{base_multiplier(records, spec):g}, so the per-hit means of the bounces, smallest change first, over '
            f'the primary\'s are {[round(r, 4) for r in model["control_ratios"]]} in the control and '
            f'{[round(r, 4) for r in ratios]} in the treatment (G-19 band {BOUNCE_BAND:.0%} of each).')
    expectation = Expectation(f'{spec.spell} {BEHAVIOUR_METRIC_DELTA} {spec.label_suffix}', BEHAVIOUR_METRIC_DELTA,
                              spec.spell, spec.hit_spell, None, f'{ratios[0]:g}',
                              prose_rule(entry.quote, spec.spell), model)
    return timed(scenario, waited_ms(steps)), [expectation]


def anchored_ratios(struck: list[list[float]]) -> list[float]:
    primary = struck[0][0] / struck[0][1]
    return sorted((total / count / primary for total, count in struck[1:]), key=lambda ratio: abs(ratio - 1))


def modifier_verdict(base, model: dict, control: list[list[float]], treatment: list[list[float]]):
    far, band = int(model['far_index']), float(model['band'])
    for arm, hits in (('control', control), ('treatment', treatment)):
        if hits[far][1] or any(count <= 0 for _, count in hits[:far]):
            return replace(base, status='alert', explanation=f'{arm} arm: the dummies took '
                                                             f'{[count for _, count in hits]} non-critical hits; '
                                                             f'every dummy in reach must be struck and the far one '
                                                             f'never')
    judged, inside = {}, True
    for arm, hits, key in (('control', control, 'control_ratios'), ('treatment', treatment, 'ratios')):
        stated = [float(value) for value in model[key]]
        ratios = anchored_ratios(hits[:far])
        judged[arm] = (ratios, stated, [count for _, count in hits[:far]])
        inside &= all(abs(ratio - value) <= band * value for ratio, value in zip(ratios, stated))
    ratios, stated, _ = judged['treatment']
    text = '; '.join(f'{arm}: ratios to the primary {[round(r, 4) for r in got]} against {[round(v, 4) for v in want]} '
                     f'over {counts} non-critical hits' for arm, (got, want, counts) in judged.items())
    return replace(base, status='ok' if inside else 'alert', measured=ratios[-1], expected=stated[-1],
                   low=stated[-1] * (1 - band), high=stated[-1] * (1 + band),
                   explanation=f'{text} (G-19 band {band:.0%} of each); both arms struck every dummy in reach and '
                               f'never the far one')


def bounce_amounts_verdict(base, run, model: dict):
    from compare import missing_measurement
    labels = [label for arm in BOUNCE_ARMS for row in model['reads'][arm] for label in row]
    missing = next((label for label in labels if run.values.get(label) is None), None)
    if missing is not None:
        return replace(base, explanation=missing_measurement(run, missing))
    control = [[run.values[label] for label in row] for row in model['reads']['control']]
    treatment = [[run.values[label] - before for label, before in zip(row, earlier)]
                 for row, earlier in zip(model['reads']['treatment'], control)]
    if model.get('modifier'):
        return modifier_verdict(base, model, control, treatment)
    far = int(model['far_index'])
    if control[0][1] <= 0 or any(total or count for total, count in control[1:]):
        return replace(base, status='alert', explanation=f'control arm: the primary took {control[0][1]:g} hits and '
                                                         f'the other dummies {[count for _, count in control[1:]]}; '
                                                         f'only the primary may be struck without the talent')
    if treatment[far][1]:
        return replace(base, status='alert', explanation=f'the dummy beyond every bounce took {treatment[far][1]:g} '
                                                         f'hits')
    struck = treatment[:far]
    if any(count <= 0 for _, count in struck):
        return replace(base, status='alert', explanation=f'with the talent the dummies took '
                                                         f'{[count for _, count in struck]} hits; every dummy in '
                                                         f'reach must be struck')
    means = sorted((total / count for total, count in struck), reverse=True)
    primary = means[0]
    ratios = [mean / primary for mean in means[1:]]
    stated = [float(value) for value in model['ratios']]
    band = float(model['band'])
    inside = all(abs(ratio - value) <= band * value for ratio, value in zip(ratios, stated))
    return replace(base, status='ok' if inside else 'alert', measured=ratios[0], expected=stated[0],
                   low=stated[0] * (1 - band), high=stated[0] * (1 + band),
                   explanation=f'per-hit means largest first {[round(mean, 2) for mean in means]} over '
                               f'{[count for _, count in struck]} hits; ratios to the primary '
                               f'{[round(ratio, 4) for ratio in ratios]} against the stated '
                               f'{[round(value, 4) for value in stated]} (G-19 band {band:.0%} of each); the control '
                               f'struck the primary only and the far dummy was never struck')


def scenario(class_file: dict, entry: dict) -> tuple[dict, list[Expectation]]:
    return bounce_amounts_scenario(class_file, bounce_amounts_spec(entry))


def label(entry: dict) -> list[str]:
    return [f"{entry['spell']} behaviour_metric_delta {entry.get('label_suffix', 'bounce_amounts')}"]


JUDGES = {BEHAVIOUR_METRIC_DELTA: bounce_amounts_verdict}
