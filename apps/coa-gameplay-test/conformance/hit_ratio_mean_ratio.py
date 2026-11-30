from dataclasses import replace
import math

from bonus import POINT_BAND, bonus_detail, bonus_of, bonus_status, bonus_text, per_event_sample

NAME = 'mean_ratio'
ARMS = ('control', 'treatment')
KEYS = {'of', 'arm', 'expected', 'band_points'}


def parse(raw) -> dict | None:
    if raw is None:
        return None
    band = raw.get('band_points') if isinstance(raw, dict) else None
    if not isinstance(raw, dict) or set(raw) - KEYS or not {'of', 'arm', 'expected'} <= set(raw) or \
            not isinstance(raw['of'], str) or raw['arm'] not in ARMS or type(raw['expected']) not in (int, float) or \
            raw['expected'] <= 0 or \
            (band is not None and (type(band) not in (int, float) or not 0 < band < POINT_BAND)):
        raise ValueError(f'hit_ratio {NAME} is {{"of": another hit_ratio label, "arm": one of {ARMS}, "expected": a '
                         f'ratio above 0, "band_points"?: above 0 and below {POINT_BAND:g}}}, not {raw!r}')
    return {'of': raw['of'], 'arm': raw['arm'], 'expected': float(raw['expected']),
            **({'band_points': float(band)} if band is not None else {})}


def label(own: str) -> str:
    return f'{own} {NAME}'


def check_partner(spell: int, own: str, option: dict, partner: dict | None, metric: str, critical, observe: int):
    if option['of'] == own:
        raise ValueError(f'{spell} hit_ratio {NAME} names its own label')
    if partner is None:
        raise ValueError(f'{spell} hit_ratio {NAME} names "{option["of"]}", which is no hit_ratio entry of the class '
                         f'file')
    same = (partner.get('metric', 'spell_damage_total'), partner.get('critical'), partner.get('observe_spell'))
    if same != (metric, critical, observe):
        raise ValueError(f'{spell} hit_ratio {NAME} compares hits of the same metric, critical filter and observed '
                         f'spell, not {(metric, critical, observe)} against "{option["of"]}" {same}')


def contract(option: dict) -> str:
    return (f'; the per-hit mean of this entry\'s {option["arm"]} arm over that of "{option["of"]}" (another '
            f'scenario, pooled over its parts) must give the stated ratio {option["expected"]:g}, judged as '
            f'"{NAME}"')


def model(option: dict, reads: list, parts: int, minimum_hits: int, metric: str) -> dict:
    return {'kind': 'hit_ratio', NAME: {**option, 'reads': reads}, 'parts': parts, 'minimum_hits': minimum_hits,
            'metric': metric}


def series(runs, reads, missing) -> tuple[list[float], list[float]] | str:
    totals, counts = [], []
    for run in runs:
        marks = []
        for total_label, count_label in reads:
            total, count = run.values.get(total_label), run.values.get(count_label)
            if total is None or count is None:
                return missing(run, total_label if total is None else count_label)
            marks.append((total, count))
        totals += [later[0] - earlier[0] for earlier, later in zip(marks, marks[1:])]
        counts += [later[1] - earlier[1] for earlier, later in zip(marks, marks[1:])]
    return totals, counts


def judge(base, own_runs: list, own_model: dict, partner_runs: list, partner_model: dict | None, missing):
    option = own_model[NAME]
    if partner_model is None or not partner_runs:
        return replace(base, status='unmeasured', explanation=f'not judged: "{option["of"]}" did not run')
    if len(partner_runs) != int(partner_model.get('parts', 1)) or len(own_runs) != int(own_model.get('parts', 1)):
        return replace(base, status='unmeasured',
                       explanation=f'not judged: {len(own_runs)} of {own_model.get("parts", 1)} own parts and '
                                   f'{len(partner_runs)} of {partner_model.get("parts", 1)} parts of "{option["of"]}" '
                                   f'ran')
    if partner_model.get('metric') != own_model['metric']:
        return replace(base, status='unmeasured',
                       explanation=f'not judged: "{option["of"]}" reads {partner_model.get("metric")}, not '
                                   f'{own_model["metric"]}')
    own = series(own_runs, option['reads'], missing)
    other = series(partner_runs, partner_model['reads'][option['arm']], missing)
    for found in (own, other):
        if isinstance(found, str):
            return replace(base, status='unmeasured', explanation=found)
    minimum = {'own': int(own_model['minimum_hits']) * len(own_runs),
               'other': int(partner_model['minimum_hits']) * len(partner_runs)}
    hits = {'own': sum(own[1]), 'other': sum(other[1])}
    if hits['own'] < minimum['own'] or hits['other'] < minimum['other']:
        return replace(base, status='unmeasured',
                       explanation=f'not judged: {hits["own"]:g} own and {hits["other"]:g} "{option["of"]}" hits '
                                   f'counted, below {minimum["own"]} and {minimum["other"]}')
    numerator, denominator = per_event_sample(*own), per_event_sample(*other)
    try:
        bonus = bonus_of(numerator, denominator, (option['expected'] - 1) * 100)
    except ValueError as error:
        return replace(base, status='unmeasured', explanation=f'not judged: {error}')
    if option.get('band_points'):
        bonus = replace(bonus, fixed_band=option['band_points'], band_note='the band of the stated value')
    status, reason, needed = bonus_status(bonus)
    detail = {'bonus': bonus_detail(bonus), 'trials_needed': needed, 'of': option['of'], 'arm': option['arm'],
              'parts': [len(own_runs), len(partner_runs)]}
    ratio = numerator.mean / denominator.mean
    return replace(base, status=status, measured=bonus.measured, expected=bonus.expected,
                   low=bonus.expected - bonus.band, high=bonus.expected + bonus.band, detail=detail,
                   explanation=f'per-hit mean {numerator.mean:.6g} over {numerator.events:g} hits of the '
                               f'{option["arm"]} arm against {denominator.mean:.6g} over {denominator.events:g} hits '
                               f'of the {option["arm"]} arm of "{option["of"]}", ratio {ratio:.5g} against the stated '
                               f'{option["expected"]:g}; {bonus_text(bonus)}; {reason}'
                               + ('' if math.isfinite(bonus.half) else '; one trial per arm gives no interval'))
