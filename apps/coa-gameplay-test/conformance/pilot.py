from pathlib import Path
from typing import Callable, Mapping, Sequence

from behaviours import BEHAVIOUR_HIT_RATIO, HIT_RATIO_PILOT_TRIALS, hit_ratio_entry_label
from compare import Verdict
from prove import Pilot

MakeSized = Callable[[Path, Mapping[str, int]], Path]


def sizable_labels(entries: Sequence[dict]) -> list[str]:
    return [hit_ratio_entry_label(entry) for entry in entries if entry.get('kind') == 'hit_ratio']


MIN_TRIALS = 'min_trials'


def trial_floors(entries: Sequence[dict]) -> dict[str, int]:
    floors = {}
    for entry in entries:
        if entry.get('kind') != 'hit_ratio' or MIN_TRIALS not in entry:
            continue
        floor, trials = entry[MIN_TRIALS], entry.get('trials')
        if isinstance(floor, bool) or not isinstance(floor, int) or floor < HIT_RATIO_PILOT_TRIALS \
                or not isinstance(trials, int) or trials < floor:
            raise ValueError(f'{entry["spell"]} hit_ratio {MIN_TRIALS} {floor!r} is a whole number of trials per arm '
                             f'from {HIT_RATIO_PILOT_TRIALS}, with the entry trials at least that floor')
        floors[hit_ratio_entry_label(entry)] = floor
    return floors


def kept_sizing(record: dict, ceiling: int | None) -> tuple[int | None, dict]:
    if ceiling is None:
        return None, {**record, 'trials': None, 'reason': f'{record["reason"]}; generated sizing kept'}
    return ceiling, {**record, 'trial_limit': ceiling, 'capped': True, 'trials': ceiling,
                     'reason': f'{record["reason"]}; the generated trials exceed the {ceiling} one scenario holds, '
                               f'capped there'}


def pilot_record(label: str, verdict: Verdict | None, pilot_trials: int,
                 floor: int | None = None, ceiling: int | None = None) -> tuple[int | None, dict]:
    if verdict is None:
        return kept_sizing({'label': label, 'pilot_status': None,
                            'reason': 'the pilot run holds no verdict for this label'}, ceiling)
    detail = verdict.detail or {}
    sized, limit = detail.get('sized_trials'), detail.get('trial_limit')
    if sized is None:
        return kept_sizing({'label': label, 'pilot_status': verdict.status,
                            'reason': f'the pilot reads no interval ({verdict.explanation})'}, ceiling)
    trials = max(pilot_trials, int(sized), floor or 0)
    capped = limit is not None and trials > int(limit)
    trials = int(limit) if capped else trials
    return trials, {'label': label, 'pilot_status': verdict.status, 'sized': int(sized), 'trial_limit': limit,
                    'capped': capped, 'trials': trials, **({MIN_TRIALS: floor} if floor else {})}


def hit_ratio_pilot(labels: Sequence[str], pilot_make: MakeSized, sized_make: MakeSized,
                    pilot_trials: int = HIT_RATIO_PILOT_TRIALS,
                    floors: Mapping[str, int] | None = None,
                    ceilings: Mapping[str, int] | None = None) -> Pilot | None:
    if not labels:
        return None

    def generate(out: Path) -> Path:
        return pilot_make(Path(out), {label: pilot_trials for label in labels})

    def size(verdicts: Sequence[Verdict]) -> tuple[dict[str, int], list[dict]]:
        by_label = {verdict.label: verdict for verdict in verdicts if verdict.check == BEHAVIOUR_HIT_RATIO}
        trials, records = {}, []
        for label in labels:
            sized, record = pilot_record(label, by_label.get(label), pilot_trials, (floors or {}).get(label),
                                         (ceilings or {}).get(label))
            records.append(record)
            if sized is not None:
                trials[label] = sized
        return trials, records

    def sized(out: Path, trials: Mapping[str, int]) -> Path:
        return sized_make(Path(out), dict(trials))

    return Pilot(generate, size, sized)
