CLI_DESCRIPTION = """Judge a Ranger power-coefficient arm scenario: stated-stat slope in band, control slope at 0."""

import argparse
import json
import math
import re
from pathlib import Path
from statistics import NormalDist, fmean, variance

TWO_SIDED_99 = 0.995
SIMPSON_STEPS = 2000
BISECTIONS = 100
BAND = 0.05
PRECISION_SHARE = 0.8
PROBE_BASE = 1000.0
STAT_READS = {'ap': 'attack_power', 'rap': 'ranged_attack_power'}
SAMPLE = re.compile(r'^(\w+) (\d+) (total|count) #(\d+)$')

SPELLS = {
    500071: {'coefficient': 0.360687, 'stat': 'rap', 'armor': False, 'minimum': 10, 'resisted': True},
    500073: {'coefficient': 0.25, 'stat': 'rap', 'armor': False, 'minimum': 3, 'resisted': False},
    524870: {'coefficient': 0.27, 'stat': 'rap', 'armor': False, 'minimum': 10, 'resisted': True},
    586212: {'coefficient': 0.15, 'stat': 'rap', 'armor': False, 'minimum': 6, 'resisted': True},
    800360: {'coefficient': 0.4785, 'stat': 'ap', 'armor': True, 'minimum': 4, 'resisted': False},
    803851: {'coefficient': 0.080055, 'stat': 'ap', 'armor': False, 'minimum': 3, 'resisted': False},
    804712: {'coefficient': 0.2, 'stat': 'rap', 'armor': False, 'minimum': 10, 'resisted': True},
    806342: {'coefficient': 0.33, 'stat': 'rap', 'armor': False, 'minimum': 10, 'resisted': True},
    806368: {'coefficient': 0.35, 'stat': 'rap', 'armor': True, 'minimum': 10, 'resisted': False},
}
ARMS = ('base', 'rap', 'ap')


def student_t_quantile(probability, dof):
    if math.isinf(dof):
        return NormalDist().inv_cdf(probability)
    scale = math.exp(math.lgamma((dof + 1) / 2) - math.lgamma(dof / 2)) / math.sqrt(math.pi)

    def area(theta):
        step = theta / SIMPSON_STEPS
        total = 1.0 + math.cos(theta) ** (dof - 1)
        for index in range(1, SIMPSON_STEPS):
            total += (4 if index % 2 else 2) * math.cos(index * step) ** (dof - 1)
        return scale * total * step / 3

    low, high = 0.0, math.pi / 2
    for _ in range(BISECTIONS):
        middle = (low + high) / 2
        if area(middle) < probability - 0.5:
            low = middle
        else:
            high = middle
    return math.sqrt(dof) * math.tan((low + high) / 2)


def load(directory):
    result = json.loads((directory / 'result.json').read_text(encoding='utf-8'))
    summary = json.loads((directory / 'summary.json').read_text(encoding='utf-8'))
    if result['status'] != 'passed' or summary['status'] != 'passed':
        raise ValueError('A completed native scenario is required')
    return {step['label']: float(step['actual']) for step in result['steps']
            if step.get('action') == 'assert' and 'actual' in step}


def samples(reads, arm, spell):
    totals, counts = {}, {}
    for label, value in reads.items():
        found = SAMPLE.match(label)
        if found and found.group(1) == arm and int(found.group(2)) == spell:
            (totals if found.group(3) == 'total' else counts)[int(found.group(4))] = value
    if not counts or sorted(counts) != list(range(len(counts))) or sorted(totals) != sorted(counts):
        raise ValueError(f'{arm}: incomplete per-cast reads of {spell}')
    out, total, count = [], 0.0, 0.0
    for index in range(len(counts)):
        new_total, new_count = totals[index] - total, counts[index] - count
        if new_count < 0 or new_total < 0:
            raise ValueError(f'{arm}: cumulative reads of {spell} decreased at cast {index}')
        if new_count:
            out.append(new_total / new_count)
        total, count = totals[index], counts[index]
    return out


def mean_share(values):
    return fmean(values), (variance(values) / len(values) if len(values) > 1 else 0.0), len(values)


def welch_interval(difference, shares, scale=1.0):
    error = math.sqrt(sum(share for share, _ in shares))
    if error == 0:
        value = difference / scale
        return value, value, value
    dof = error ** 4 / sum(share ** 2 / (count - 1) for share, count in shares if share > 0)
    half = student_t_quantile(TWO_SIDED_99, dof) * error
    return difference / scale, (difference - half) / scale, (difference + half) / scale


def slope(arm, base, change):
    arm_mean, arm_share, arm_count = mean_share(arm)
    base_mean, base_share, base_count = mean_share(base)
    return welch_interval(arm_mean - base_mean, [(arm_share, arm_count), (base_share, base_count)], change)


def check(directory, spell):
    config = SPELLS[spell]
    reads = load(directory)
    stated, other = config['stat'], 'ap' if config['stat'] == 'rap' else 'rap'
    sample_spell = next(int(m.group(2)) for m in map(SAMPLE.match, reads) if m)
    arms = {arm: samples(reads, arm, sample_spell) for arm in ARMS}
    for arm, found in arms.items():
        if len(found) < config['minimum']:
            raise ValueError(f'{arm}: {len(found)} samples, fewer than {config["minimum"]}')
    stats = {}
    for arm in arms:
        for stat, metric in STAT_READS.items():
            start, end = reads[f'{arm} {metric}'], reads[f'{arm} {metric} end']
            if start != end:
                raise ValueError(f'{arm}: {metric} moved during the run ({start:g} -> {end:g})')
            stats[arm, stat] = start
    for arm, moved in (('rap', 'rap'), ('ap', 'ap')):
        unmoved = 'ap' if moved == 'rap' else 'rap'
        if stats[arm, moved] <= stats['base', moved] or stats[arm, unmoved] != stats['base', unmoved]:
            raise ValueError(f'{arm}: the fixture must move only {STAT_READS[moved]}')
    probe = reads[f'base probe spell_damage_done {spell}']
    multiplier = probe / (PROBE_BASE + config['coefficient'] * stats['base', stated])
    if config['armor']:
        multiplier *= reads[f'base probe armor_reduced_damage {spell}'] / PROBE_BASE
    expected = config['coefficient'] * multiplier
    low_band, high_band = expected * (1 - BAND), expected * (1 + BAND)
    value, low, high = slope(arms[stated], arms['base'], stats[stated, stated] - stats['base', stated])
    control, control_low, control_high = slope(arms[other], arms['base'], stats[other, other] - stats['base', other])
    counts = ', '.join(f'{arm} n={len(found)} mean={fmean(found):.2f}' for arm, found in arms.items())
    resist = ', '.join(f'{arm} {reads[f"{arm} resist chance"]:g}%' for arm in arms if f'{arm} resist chance' in reads)
    print(f'{spell}: {counts}; m={multiplier:.5f}' + (f'; average resist {resist}' if resist else ''))
    if config['resisted']:
        absorbed = {arm: reads[f'{arm} {sample_spell} absorb total'] for arm in ARMS}
        resisted = {arm: reads[f'{arm} {sample_spell} resist total'] for arm in ARMS}
        print('absorbed ' + ', '.join(f'{arm} {value:g}' for arm, value in absorbed.items()) + '; resisted '
              + ', '.join(f'{arm} {value:g}' for arm, value in resisted.items()))
        if any(absorbed.values()):
            raise ValueError(f'{spell}: absorbed damage is outside the landed plus resisted read')
    print(f'{STAT_READS[stated]} slope {value:.5f} [{low:.5f}, {high:.5f}] against {expected:.5f} '
          f'(band {low_band:.5f}-{high_band:.5f})')
    print(f'control {STAT_READS[other]} slope {control:.5f} [{control_low:.5f}, {control_high:.5f}]')
    if not low_band <= value <= high_band:
        raise ValueError(f'{spell}: {STAT_READS[stated]} slope {value:.5f} outside {low_band:.5f}-{high_band:.5f}')
    if (high - low) / 2 > PRECISION_SHARE * (high_band - low_band) / 2:
        raise ValueError(f'{spell}: 99% half-width {(high - low) / 2:.5f} exceeds '
                         f'{PRECISION_SHARE * (high_band - low_band) / 2:.5f}')
    if not control_low <= 0 <= control_high:
        raise ValueError(f'{spell}: control {STAT_READS[other]} slope interval excludes 0')


def main():
    parser = argparse.ArgumentParser(description=CLI_DESCRIPTION)
    parser.add_argument('result', type=Path)
    parser.add_argument('spell', type=int, choices=sorted(SPELLS))
    arguments = parser.parse_args()
    check(arguments.result, arguments.spell)


if __name__ == '__main__':
    main()
