from dataclasses import replace
import math

from bonus import POINT_BAND, bonus_detail, bonus_of, bonus_status, bonus_text, per_event_sample

NAME = 'mean_ratio'
ARMS = ('control', 'treatment')
KEYS = {'of', 'arm', 'expected', 'band_points', 'per_cast'}
PER_CAST = 'per_cast'
PER_CAST_KEYS = {'hits', 'of_hits', 'source', 'shared_auras'}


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
            **({'band_points': float(band)} if band is not None else {}),
            **({PER_CAST: per_cast(raw[PER_CAST])} if PER_CAST in raw else {})}


def per_cast(raw) -> dict:
    shared = raw.get('shared_auras') if isinstance(raw, dict) else None
    if not isinstance(raw, dict) or set(raw) != PER_CAST_KEYS \
            or any(type(raw[key]) is not int or raw[key] < 1 for key in ('hits', 'of_hits')) \
            or not isinstance(raw['source'], str) or not raw['source'].strip() \
            or not isinstance(shared, list) or not shared \
            or any(not isinstance(aura, list) or len(aura) != 2 or any(type(value) is not int or value < 1
                                                                       for value in aura) for aura in shared):
        raise ValueError(f'hit_ratio {NAME} {PER_CAST} is {{"hits": landed hits per cast of this entry, "of_hits": '
                         f'those of the partner, "source": where the counts come from, "shared_auras": '
                         f'[[spell, stacks], ...] both compared arms hold}}, not {raw!r}')
    return {'hits': raw['hits'], 'of_hits': raw['of_hits'], 'source': raw['source'],
            'shared_auras': [list(aura) for aura in shared]}


def label(own: str) -> str:
    return f'{own} {NAME}'


def check_partner(spell: int, own: str, option: dict, partner: dict | None, metric: str, critical, observe: int,
                  own_entry: dict | None = None):
    if option['of'] == own:
        raise ValueError(f'{spell} hit_ratio {NAME} names its own label')
    if partner is None:
        raise ValueError(f'{spell} hit_ratio {NAME} names "{option["of"]}", which is no hit_ratio entry of the class '
                         f'file')
    if PER_CAST in option:
        check_per_cast(spell, option, partner, metric, critical, own_entry)
        return
    same = (partner.get('metric', 'spell_damage_total'), partner.get('critical'), partner.get('observe_spell'))
    if same != (metric, critical, observe):
        raise ValueError(f'{spell} hit_ratio {NAME} compares hits of the same metric, critical filter and observed '
                         f'spell, not {(metric, critical, observe)} against "{option["of"]}" {same}')


def arm_auras(entry: dict, arm: str) -> list[list[int]]:
    return [[int(spell), int(stacks)] for spell, stacks in (entry.get(arm) or {}).get('auras', ())]


def check_per_cast(spell: int, option: dict, partner: dict, metric: str, critical, own_entry: dict | None):
    if own_entry is None:
        raise ValueError(f'{spell} hit_ratio {NAME} {PER_CAST} needs the entry in the class file')
    if (partner.get('metric', 'spell_damage_total'), partner.get('critical')) != (metric, critical):
        raise ValueError(f'{spell} hit_ratio {NAME} {PER_CAST} compares hits of the same metric and critical filter, '
                         f'not {(metric, critical)} against "{option["of"]}" '
                         f'{(partner.get("metric", "spell_damage_total"), partner.get("critical"))}')
    for key in ('weapon_set', 'fixture', 'caster', 'caster_entry', 'level', 'target_entry'):
        if own_entry.get(key) != partner.get(key):
            raise ValueError(f'{spell} hit_ratio {NAME} {PER_CAST} needs the same caster fixture in both entries: '
                             f'{key} {own_entry.get(key)!r} against "{option["of"]}" {partner.get(key)!r}')
    arm = option['arm']
    for aura in option[PER_CAST]['shared_auras']:
        for name, entry in (('this entry', own_entry), (f'"{option["of"]}"', partner)):
            if aura not in arm_auras(entry, arm):
                raise ValueError(f'{spell} hit_ratio {NAME} {PER_CAST} shared aura {aura} is not in the {arm} arm '
                                 f'auras of {name}')


def contract(option: dict) -> str:
    if PER_CAST in option:
        counts = option[PER_CAST]
        return (f'; the per-cast mean of this entry\'s {option["arm"]} arm (its per-hit mean times '
                f'{counts["hits"]} landed hits per cast) over that of "{option["of"]}" (another scenario and observed '
                f'spell, pooled over its parts, per-hit mean times {counts["of_hits"]}) must give the stated ratio '
                f'{option["expected"]:g}, judged as "{NAME}"; hits per cast: {counts["source"]}; both arms hold '
                f'{counts["shared_auras"]} and the same weapon set and fixture; a trial with more landed hits than '
                f'its stated count is not judged')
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


def scaled(sample, hits: int):
    return replace(sample, mean=sample.mean * hits, share=sample.share * hits * hits)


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
    counts = option.get(PER_CAST)
    if counts:
        over = [(name, found) for name, found, limit in (('own', own[1], counts['hits']),
                                                         (f'"{option["of"]}"', other[1], counts['of_hits']))
                if max(found) > limit]
        if over:
            return replace(base, status='unmeasured',
                           explanation='not judged: ' + '; '.join(f'a trial of {name} landed {max(found):g} hits, '
                                                                  f'over its stated count per cast'
                                                                  for name, found in over))
        numerator, denominator = scaled(numerator, counts['hits']), scaled(denominator, counts['of_hits'])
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
    unit = 'per-hit'
    if counts:
        unit = 'per-cast'
        detail[PER_CAST] = {'hits': counts['hits'], 'of_hits': counts['of_hits'],
                            'landed_per_trial': [sum(own[1]) / len(own[1]), sum(other[1]) / len(other[1])]}
    return replace(base, status=status, measured=bonus.measured, expected=bonus.expected,
                   low=bonus.expected - bonus.band, high=bonus.expected + bonus.band, detail=detail,
                   explanation=f'{unit} mean {numerator.mean:.6g} over {numerator.events:g} hits of the '
                               f'{option["arm"]} arm against {denominator.mean:.6g} over {denominator.events:g} hits '
                               f'of the {option["arm"]} arm of "{option["of"]}", ratio {ratio:.5g} against the stated '
                               f'{option["expected"]:g}; {bonus_text(bonus)}; {reason}'
                               + ('' if math.isfinite(bonus.half) else '; one trial per arm gives no interval'))
