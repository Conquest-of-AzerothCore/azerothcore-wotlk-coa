from dataclasses import replace

NAME = 'setup_count_max'
ORDER = 32
FORBIDS_EXPECTED = True
METRIC = 'owned_creature_count'
KEYS = {'entry', 'max', 'at_cap'}


def parse(raw) -> dict:
    if not isinstance(raw, dict) or set(raw) != KEYS or any(type(raw[key]) is not int or raw[key] < 1 for key in KEYS):
        raise ValueError(f'setup_count_max is {{"entry": creature entry, "max": the cap, "at_cap": reads that must '
                         f'reach it}}, positive whole numbers, not {raw!r}')
    return dict(raw)


def check(spec, value):
    if value is None:
        return
    if not spec.setup_casts or spec.attack_swings:
        raise ValueError(f'{spec.spell} setup_count_max reads after every setup cast of the treatment phase, which '
                         f'needs setup_casts and no attack_swings')
    if value['at_cap'] > len(spec.setup_casts):
        raise ValueError(f'{spec.spell} setup_count_max at_cap {value["at_cap"]} exceeds its {len(spec.setup_casts)} '
                         f'setup casts')


def read_label(spec, index: int) -> str:
    return f'{spec.spell} setup_count_max {index}'


def setup_cast_steps(spec, value, index: int, after: bool) -> list[dict]:
    from profile import CASTER, measurement
    if not after:
        return []
    return [measurement(read_label(spec, index), CASTER, METRIC, entry=value['entry'])]


def fixtures(class_file: dict, spec, value: dict, scenario: dict):
    scenario['contract'] += (f' After every setup cast of the treatment phase (and its wait) the caster reads the '
                             f'number of its living creatures of entry {value["entry"]}; the verdict is ok when the '
                             f'largest read is {value["max"]} and at least {value["at_cap"]} reads reach it, an alert '
                             f'when a read is above {value["max"]}, and unmeasured when a read is missing or the cap '
                             f'was reached fewer than {value["at_cap"]} times.')


def model(spec, value: dict) -> dict:
    return {NAME: {**value, 'labels': [read_label(spec, index) for index in range(len(spec.setup_casts))]}}


def verdict(verdict, run, value: dict):
    from compare import missing_measurement
    reads = []
    for label in value['labels']:
        read = run.values.get(label)
        if read is None:
            return replace(verdict, status='unmeasured', measured=None, expected=float(value['max']), low=None,
                           high=None, explanation=missing_measurement(run, label))
        reads.append(read)
    largest = max(reads)
    at_cap = sum(1 for read in reads if read >= value['max'])
    lead = (f'creature {value["entry"]} count read {len(reads)} times after the setup casts, largest {largest:g}, '
            f'{at_cap} reads at the cap {value["max"]}')
    if largest > value['max']:
        return replace(verdict, status='alert', measured=float(largest), expected=float(value['max']),
                       low=0.0, high=float(value['max']),
                       explanation=f'{lead}; a read is above the cap')
    if at_cap < value['at_cap']:
        return replace(verdict, status='unmeasured', measured=float(largest), expected=float(value['max']),
                       low=0.0, high=float(value['max']),
                       explanation=f'{lead}; fewer than the {value["at_cap"]} reads at the cap the check needs, so '
                                   f'the cap was not pressed')
    return replace(verdict, status='ok', measured=float(largest), expected=float(value['max']),
                   low=0.0, high=float(value['max']), explanation=f'{lead}; none above the cap')
