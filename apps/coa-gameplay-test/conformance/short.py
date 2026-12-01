import copy
from dataclasses import dataclass
from fractions import Fraction
import math
from typing import Collection

from bonus import POINT_BAND
from hits import Z_99
from procs import (DELTA_CHECK, PER_TRIGGER, PROC_CHECK, PROC_ENERGIZE_CHECK, attempt_trials, entry_proc_label,
                   proc_entries)

SHORT_BUDGET = 1500
SHORT_KEY = 'short_rerun'
HIT_RATIO_CHECK = 'behaviour_hit_ratio'
RIDING_CHECKS = frozenset({PROC_ENERGIZE_CHECK})
NO_PROC_ENTRY = 'no_proc_entry'
AMBIGUOUS_TRIALS = 'ambiguous_trials'
MISSING_PARTS = 'missing_parts'
SHARED_ENTRIES = 'shared_entries'
MISS_EXCLUSION = 'miss_exclusion'
SMALL_DELTA = 'small_delta'
WITHIN_BUDGET = 'within_budget'
CHANCE_BUDGET = 'chance_budget'
SCALED_BY_CHANCE = 'scaled_by_chance'
NO_POWER_GAIN = 'no_power_gain'
POWER_NOT_MODELLED = 'power_not_modelled'
REFERENCE_CHANCE = Fraction(15, 100)
SCREENED_DROP = Fraction(1, 5)
POWER_DIGITS = 4


@dataclass(frozen=True)
class Sizing:
    target: int
    reason: str | None = None
    scaled: int | None = None
    power_at_budget: float | None = None
    power_at_scaled: float | None = None


@dataclass(frozen=True)
class RateFamily:
    label: str
    check: str
    parts: int
    part_trials: int
    keys: tuple[str, ...]
    kept: int
    reason: str | None = None
    sizing: Sizing | None = None

    @property
    def reduced(self) -> bool:
        return self.reason is None

    @property
    def target(self) -> int | None:
        return self.sizing.target if self.sizing else None

    @property
    def target_reason(self) -> str | None:
        return self.sizing.reason if self.sizing else None

    @property
    def scaled_target(self) -> int | None:
        return self.sizing.scaled if self.sizing else None

    @property
    def power_at_budget(self) -> float | None:
        return self.sizing.power_at_budget if self.sizing else None

    @property
    def power_at_scaled(self) -> float | None:
        return self.sizing.power_at_scaled if self.sizing else None

    @property
    def kept_trials(self) -> int:
        return self.kept * self.part_trials


def rate_expectation(entry: dict) -> dict | None:
    return next((expectation for expectation in entry['expectations']
                 if expectation['check'] == PROC_CHECK
                 or (expectation['check'] == HIT_RATIO_CHECK and (expectation.get('model') or {}).get('rate'))),
                None)


def kept_parts(parts: int, part_trials: int, budget: int, pooled: bool, round_up: bool = False) -> int:
    wanted = math.ceil(budget / part_trials) if round_up else math.floor(budget / part_trials + 0.5)
    return min(parts, max(2 if pooled and parts > 1 else 1, wanted))


def exact(value: float) -> Fraction:
    return Fraction(str(value))


def chance_target(chance_pct: float, budget: int = SHORT_BUDGET) -> int:
    chance = exact(chance_pct) / 100
    if chance <= 0:
        raise ValueError(f'A stated chance of {chance_pct}% has no trial budget')
    if chance >= REFERENCE_CHANCE:
        return budget
    return math.ceil(budget * (1 - chance) / chance / ((1 - REFERENCE_CHANCE) / REFERENCE_CHANCE))


def binomial_probability(events: int, trials: int, rate: float) -> float:
    if not 0 < rate < 1:
        raise ValueError(f'A rate of {rate} has no binomial spread')
    return math.exp(math.lgamma(trials + 1) - math.lgamma(events + 1) - math.lgamma(trials - events + 1)
                    + events * math.log(rate) + (trials - events) * math.log1p(-rate))


def drop_detection(chance: float, trials: int, drop: float = float(SCREENED_DROP), banded: bool = False,
                   z: float = Z_99) -> float:
    from compare import banded_rate, rate_judgement
    rate = chance * (1 - drop)
    detected = 0.0
    for events in range(trials + 1):
        status, low, high, why = rate_judgement(events, trials, 0, chance, z)
        if banded and low is not None:
            status, *_ = banded_rate(status, low, high, chance, why)
        if status == 'alert':
            detected += binomial_probability(events, trials, rate)
    return detected


def short_power(model: dict, parts: int, part_trials: int, target: int, round_up: bool) -> float | None:
    from compare import MINIMUM_BETWEEN_PARTS
    kept = kept_parts(parts, part_trials, target, False, round_up)
    banded = bool(model.get('band')) and not model.get(PER_TRIGGER)
    if banded and kept >= MINIMUM_BETWEEN_PARTS:
        return None
    return round(drop_detection(model['chance_pct'] / 100, kept * part_trials, banded=banded), POWER_DIGITS)


def family_target(check: str, model: dict, parts: int, part_trials: int, budget: int) -> Sizing:
    if check != PROC_CHECK:
        return Sizing(budget)
    scaled = chance_target(model['chance_pct'], budget)
    if scaled == budget:
        return Sizing(budget)
    at_budget = short_power(model, parts, part_trials, budget, False)
    at_scaled = short_power(model, parts, part_trials, scaled, True)
    if at_budget is None or at_scaled is None:
        target, reason = budget, POWER_NOT_MODELLED
    elif at_scaled > at_budget:
        target, reason = scaled, SCALED_BY_CHANCE
    else:
        target, reason = budget, NO_POWER_GAIN
    return Sizing(target, reason, scaled, at_budget, at_scaled)


def family_entries(manifest: dict) -> dict[str, list[dict]]:
    families: dict[str, list[dict]] = {}
    for entry in manifest['scenarios']:
        expectation = rate_expectation(entry) if entry.get('file') else None
        if expectation is not None:
            families.setdefault(expectation['label'], []).append(entry)
    return families


def class_file_entries(class_file: dict, label: str) -> list[dict]:
    return [entry for entry in proc_entries(class_file)
            if entry.get('kind') != DELTA_CHECK and not entry.get('status')
            and entry_proc_label(class_file, entry) == label]


def rate_family(manifest: dict, label: str, entries: list[dict], budget: int) -> RateFamily:
    expectation = rate_expectation(entries[0])
    check, model = expectation['check'], expectation.get('model') or {}
    parts = model.get('parts', 1)
    keys = tuple(entry['key'] for entry in entries)

    def long(reason: str, part_trials: int = 0, sizing: Sizing | None = None) -> RateFamily:
        return RateFamily(label, check, parts, part_trials, keys, parts, reason, sizing)

    if check == PROC_CHECK:
        matches = class_file_entries(manifest['class_file'], label)
        if not matches:
            return long(NO_PROC_ENTRY)
        if len(matches) > 1:
            return long(AMBIGUOUS_TRIALS)
        part_trials = model['part_attempts'] * attempt_trials(matches[0])
    else:
        part_trials = model['trials']
    if len(entries) != parts:
        return long(MISSING_PARTS, part_trials)
    allowed = {check, *RIDING_CHECKS}
    if any(other['check'] not in allowed for entry in entries for other in entry['expectations']):
        return long(SHARED_ENTRIES, part_trials)
    if check == PROC_CHECK and 'miss_exclusion' in model:
        return long(MISS_EXCLUSION, part_trials)
    if check == HIT_RATIO_CHECK and 0 < abs(model.get('expected_delta') or 0) <= POINT_BAND:
        return long(SMALL_DELTA, part_trials)
    sizing = family_target(check, model, parts, part_trials, budget)
    scaled = sizing.reason == SCALED_BY_CHANCE
    if scaled and sizing.target >= parts * part_trials:
        return long(CHANCE_BUDGET, part_trials, sizing)
    kept = kept_parts(parts, part_trials, sizing.target, check == HIT_RATIO_CHECK, scaled)
    if kept == parts:
        return long(WITHIN_BUDGET, part_trials, sizing)
    return RateFamily(label, check, parts, part_trials, keys, kept, None, sizing)


def rate_families(manifest: dict, budget: int = SHORT_BUDGET) -> list[RateFamily]:
    return [rate_family(manifest, label, entries, budget) for label, entries in family_entries(manifest).items()]


def short_manifest(manifest: dict, budget: int = SHORT_BUDGET) -> dict:
    if SHORT_KEY in manifest:
        raise ValueError(f'The manifest already holds a {SHORT_KEY} block: a short manifest is never shortened again')
    families = rate_families(manifest, budget)
    dropped = {key for family in families if family.reduced for key in family.keys[family.kept:]}
    block = {'budget': budget,
             'families': {family.label: {'check': family.check, 'parts': family.parts, 'kept': family.kept,
                                         'part_trials': family.part_trials, 'target': family.target,
                                         'target_reason': family.target_reason,
                                         'scaled_target': family.scaled_target,
                                         'power_at_budget': family.power_at_budget,
                                         'power_at_scaled': family.power_at_scaled,
                                         'kept_trials': family.kept_trials, 'keys': list(family.keys[:family.kept])}
                          for family in families if family.reduced},
             'unchanged': {family.label: family.reason for family in families if not family.reduced}}
    return {**manifest, 'scenarios': [entry for entry in manifest['scenarios'] if entry['key'] not in dropped],
            SHORT_KEY: block}


def entry_labels(entry: dict) -> set[str]:
    return {expectation['label'] for expectation in entry['expectations']}


def family_labels(manifest: dict, label: str) -> set[str]:
    return {held for entry in family_entries(manifest).get(label, []) for held in entry_labels(entry)}


def confirm_manifest(manifest: dict, labels: Collection[str]) -> dict:
    return {**manifest, 'scenarios': [entry for entry in manifest['scenarios']
                                      if entry.get('file') and entry_labels(entry) & set(labels)]}


def scaled_manifest(manifest: dict) -> dict:
    if SHORT_KEY not in manifest:
        return manifest
    scaled = copy.deepcopy({key: value for key, value in manifest.items() if key != SHORT_KEY})
    families = manifest[SHORT_KEY]['families']
    for entry in scaled['scenarios']:
        for label in entry_labels(entry) & families.keys():
            family = families[label]
            for expectation in entry['expectations']:
                model = expectation.get('model')
                if model is None or 'parts' not in model:
                    continue
                model['parts'] = family['kept']
                if expectation['label'] == label and expectation['check'] == PROC_CHECK:
                    model['minimum_trials'] = max(1, model['minimum_trials'] * family['kept'] // family['parts'])
                    model.pop('residual', None)
    return scaled
