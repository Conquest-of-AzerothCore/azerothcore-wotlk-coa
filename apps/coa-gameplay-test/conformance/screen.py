from dataclasses import dataclass, replace
import math
from pathlib import Path
from typing import Collection, Mapping

from compare import FLOAT_EPSILON, LINKED_FROM, Verdict, banded_rate, linked_references, own_status, rate_judgement
from diff import Change, diff, significance
from procs import PROC_CHECK
from short import HIT_RATIO_CHECK, SCREENED_DROP, SHORT_KEY

SCREEN_FILE = 'screen.md'
QUIET, FLAGGED = 'quiet', 'flagged'
CASES, ONE_SIDE, ALERT, VOID, SHIFT, SHIFT_NOT_JUDGED = (
    'cases', 'one_side', 'alert', 'void', 'shift', 'shift_not_judged')
CONFIRMED, NOT_CONFIRMED, UNJUDGED = 'confirmed', 'not_confirmed', 'not_judged'
NOTHING_FLAGGED = 'nothing_flagged'
CASE_REASONS = frozenset({CASES})
VOID_REASONS = frozenset({VOID, ONE_SIDE})
SHORT_QUIET = {PROC_CHECK: frozenset({'ok', 'measured'}), HIT_RATIO_CHECK: frozenset({'ok', 'insufficient_trials'})}
ALERT_STATUS = 'alert'

Pair = tuple[str, str]


@dataclass(frozen=True)
class FamilyScreen:
    label: str
    check: str
    kept: int
    parts: int
    state: str
    reason: str | None
    status_before: str | None
    status_after: str | None
    confirmation: str | None = None
    kept_trials: int | None = None
    target: int | None = None


def binomial_probability(events: int, trials: int, rate: float) -> float:
    if not 0 < rate < 1:
        raise ValueError(f'A rate of {rate} has no binomial spread')
    return math.exp(math.lgamma(trials + 1) - math.lgamma(events + 1) - math.lgamma(trials - events + 1)
                    + events * math.log(rate) + (trials - events) * math.log1p(-rate))


def drop_detection(chance: float, trials: int, drop: float = float(SCREENED_DROP), banded: bool = False) -> float:
    rate = chance * (1 - drop)
    detected = 0.0
    for events in range(trials + 1):
        status, low, high, why = rate_judgement(events, trials, 0, chance)
        if banded and low is not None:
            status, *_ = banded_rate(status, low, high, chance, why)
        if status == ALERT_STATUS:
            detected += binomial_probability(events, trials, rate)
    return detected


def shifted(before: Verdict, after: Verdict) -> bool | None:
    if before.measured is None or after.measured is None:
        return None if before.measured != after.measured else False
    if before.check == PROC_CHECK:
        moved, judged, _ = significance(before, after)
        return moved if judged else None
    halves = [((verdict.detail or {}).get('bonus') or {}).get('half') for verdict in (before, after)]
    if None in halves:
        return None if before.measured != after.measured else False
    return abs(after.measured - before.measured) > math.hypot(*halves) + FLOAT_EPSILON


def screen_family(family: Mapping, label: str, before: Verdict | None, after: Verdict | None,
                  problems: int) -> FamilyScreen:
    check = family['check']

    def screen(state: str, reason: str | None = None) -> FamilyScreen:
        return FamilyScreen(label, check, family['kept'], family['parts'], state, reason,
                            before.status if before else None, after.status if after else None,
                            kept_trials=family['kept_trials'], target=family['target'])

    if problems > 0:
        return screen(FLAGGED, CASES)
    if before is None or after is None:
        return screen(FLAGGED, ONE_SIDE)
    if after.status == ALERT_STATUS and before.status != ALERT_STATUS:
        return screen(FLAGGED, ALERT)
    quiet = SHORT_QUIET[check]
    if after.status not in quiet and after.status != before.status:
        return screen(FLAGGED, VOID)
    if check == HIT_RATIO_CHECK or before.status not in quiet:
        moved = shifted(before, after)
        if moved is None:
            return screen(FLAGGED, SHIFT_NOT_JUDGED)
        if moved:
            return screen(FLAGGED, SHIFT)
    return screen(QUIET)


def own_linked(verdicts: list[Verdict], labels: set[str]) -> list[Verdict]:
    return [replace(verdict, status=own_status(verdict))
            if LINKED_FROM in (verdict.detail or {}) and set(linked_references(verdict)) & labels else verdict
            for verdict in verdicts]


def paired(verdicts: list[Verdict], pairs: Collection[Pair], side: str) -> dict[Pair, Verdict]:
    result: dict[Pair, Verdict] = {}
    for verdict in verdicts:
        pair = verdict.label, verdict.check
        if pair not in pairs:
            continue
        if pair in result:
            raise ValueError(f'{side} holds two verdicts for {pair[0]!r} ({pair[1]}): scenarios '
                             f'{result[pair].scenario!r} and {verdict.scenario!r}')
        result[pair] = verdict
    return result


def screen_verdicts(manifest: dict, before: list[Verdict], after: list[Verdict],
                    problems: Mapping[str, int]) -> tuple[list[FamilyScreen], list[Change]]:
    families = manifest[SHORT_KEY]['families']
    pairs = {(label, family['check']) for label, family in families.items()}
    old, new = paired(before, pairs, 'before'), paired(after, pairs, 'after')
    screens = [screen_family(family, label, old.get((label, family['check'])), new.get((label, family['check'])),
                             problems.get(label, 0))
               for label, family in families.items()]
    labels = set(families)
    rest = [[verdict for verdict in side if (verdict.label, verdict.check) not in pairs] for side in (before, after)]
    return screens, diff(*(own_linked(side, labels) for side in rest), set())


def confirmation(before: list[Verdict], after: list[Verdict], labels: Collection[str], problems: int) -> str:
    if problems > 0 or not any(verdict.label in labels for verdict in after):
        return UNJUDGED
    pairs = {(verdict.label, verdict.check) for verdict in (*before, *after) if verdict.label in labels}
    old, new = paired(before, pairs, 'before'), paired(after, pairs, 'after')
    for pair in sorted(pairs):
        first, second = old.get(pair), new.get(pair)
        if first is None or second is None or first.status != second.status:
            return CONFIRMED
        if pair[1] == HIT_RATIO_CHECK:
            if shifted(first, second) is not False:
                return CONFIRMED
        else:
            moved, judged, _ = significance(first, second)
            if moved or not judged:
                return CONFIRMED
    return NOT_CONFIRMED


def category(family: FamilyScreen) -> str:
    if family.state == QUIET:
        return NOTHING_FLAGGED
    return family.confirmation or UNJUDGED


def cell(value: str | None) -> str:
    return value or '-'


def trials_cell(family: FamilyScreen) -> str:
    if family.kept_trials is None or family.target is None:
        return '-'
    return f'{family.kept_trials} of {family.target}'


def screen_lines(families: list[FamilyScreen]) -> list[str]:
    lines = ['# Short rerun screen', '',
             '| label | check | kept | trials of target | record | short | state | reason | confirmation |',
             '|---|---|---|---|---|---|---|---|---|']
    lines += [f'| {family.label} | {family.check} | {family.kept} of {family.parts} | {trials_cell(family)} | '
              f'{cell(family.status_before)} | {cell(family.status_after)} | {family.state} | {cell(family.reason)} | '
              f'{cell(family.confirmation)} |'
              for family in families]
    return lines + ['']


def write_screen(families: list[FamilyScreen], out_dir: Path) -> Path:
    out_dir = Path(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)
    path = out_dir / SCREEN_FILE
    path.write_text('\n'.join(screen_lines(families)), encoding='utf-8')
    return path
