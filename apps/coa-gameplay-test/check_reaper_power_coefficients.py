CLI_DESCRIPTION = """Judge a Reaper power-coefficient arm scenario: attack or spell power slope inside its band."""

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
SAMPLE = re.compile(r'^(\w+) (\d+) (total|count) #(\d+)$')

SPELLS = {
    300979: {'coefficient': 0.36, 'minimum': 15},
    505326: {'coefficient': 0.2, 'minimum': 20},
    570097: {'coefficient': 0.36, 'minimum': 6, 'base': 660.0, 'armor_constant': 5500.0},
    573053: {'coefficient': 0.08, 'minimum': 15},
    704299: {'coefficient': 0.18, 'minimum': 15},
    803742: {'coefficient': 0.5, 'minimum': 12},
    806147: {'coefficient': 0.25, 'minimum': 12},
    806823: {'coefficient': 0.18, 'minimum': 15, 'weapon_ap_slope': 1.5 * 3.3 / 14},
    806844: {'coefficient': 0.4, 'minimum': 20},
    807740: {'coefficient': 0.310294, 'minimum': 20},
}
SPELL_POWER_SPELLS = {
    806823: {'coefficient': 0.625, 'ap_coefficient': 0.18, 'minimum': 15},
}
ARMS = ('base', 'ap')
SPELL_POWER_ARMS = ('base', 'sp')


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


def armor_factor(reads, config):
    if 'armor_constant' not in config:
        return 1.0
    armors = {reads[f'{arm} armor'] for arm in ARMS}
    if len(armors) != 1:
        raise ValueError(f'the arms must share one armor value, read {sorted(armors)}')
    armor = armors.pop()
    return config['armor_constant'] / (config['armor_constant'] + armor)


def check(directory, spell):
    config = SPELLS[spell]
    reads = load(directory)
    arms = {arm: samples(reads, arm, spell) for arm in ARMS}
    for arm, found in arms.items():
        if len(found) < config['minimum']:
            raise ValueError(f'{arm}: {len(found)} samples, fewer than {config["minimum"]}')
    stats = {}
    for arm in ARMS:
        for metric in ('attack_power', 'ranged_attack_power'):
            start, end = reads[f'{arm} {metric}'], reads[f'{arm} {metric} end']
            if start != end:
                raise ValueError(f'{arm}: {metric} moved during the run ({start:g} -> {end:g})')
            stats[arm, metric] = start
    if (stats['ap', 'attack_power'] <= stats['base', 'attack_power']
            or stats['ap', 'ranged_attack_power'] != stats['base', 'ranged_attack_power']):
        raise ValueError('ap: the fixture must move only attack_power')
    probe = reads[f'base probe spell_damage_done {spell}']
    multiplier = probe / (PROBE_BASE + config['coefficient'] * stats['base', 'attack_power'])
    armor = armor_factor(reads, config)
    weapon = 0.0
    if 'weapon_ap_slope' in config:
        weapon_multiplier = reads[f'base probe melee_spell_damage_done {spell}'] / PROBE_BASE
        weapon = config['weapon_ap_slope'] * weapon_multiplier
        print(f'weapon attack power slope {weapon:.5f} (w={weapon_multiplier:.5f})')
    expected = config['coefficient'] * multiplier * armor + weapon
    low_band, high_band = expected * (1 - BAND), expected * (1 + BAND)
    change = stats['ap', 'attack_power'] - stats['base', 'attack_power']
    value, low, high = slope(arms['ap'], arms['base'], change)
    counts = ', '.join(f'{arm} n={len(found)} mean={fmean(found):.2f}' for arm, found in arms.items())
    resist = ', '.join(f'{arm} {reads[f"{arm} resist chance"]:g}%' for arm in ARMS
                       if f'{arm} resist chance' in reads)
    print(f'{spell}: {counts}; m={multiplier:.5f}; average resist {resist}')
    absorbed = {arm: reads[f'{arm} {spell} absorb total'] for arm in ARMS}
    resisted = {arm: reads[f'{arm} {spell} resist total'] for arm in ARMS}
    print('absorbed ' + ', '.join(f'{arm} {amount:g}' for arm, amount in absorbed.items()) + '; resisted '
          + ', '.join(f'{arm} {amount:g}' for arm, amount in resisted.items()))
    if any(absorbed.values()):
        raise ValueError(f'{spell}: absorbed damage is outside the landed plus resisted read')
    print(f'attack_power slope {value:.5f} [{low:.5f}, {high:.5f}] '
          f'against {expected:.5f} (band {low_band:.5f}-{high_band:.5f}); armor factor {armor:.5f}')
    if not low_band <= value <= high_band:
        raise ValueError(f'{spell}: attack_power slope {value:.5f} outside {low_band:.5f}-{high_band:.5f}')
    if (high - low) / 2 > PRECISION_SHARE * (high_band - low_band) / 2:
        raise ValueError(f'{spell}: 99% half-width {(high - low) / 2:.5f} exceeds '
                         f'{PRECISION_SHARE * (high_band - low_band) / 2:.5f}')
    if 'base' in config:
        for arm in ARMS:
            landed = (config['base'] + config['coefficient'] * stats[arm, 'attack_power']) * multiplier * armor
            mean = fmean(arms[arm])
            print(f'{arm} landed mean {mean:.2f} against {landed:.2f} '
                  f'(band {landed * (1 - BAND):.2f}-{landed * (1 + BAND):.2f})')
            if not landed * (1 - BAND) <= mean <= landed * (1 + BAND):
                raise ValueError(f'{spell}: {arm} landed mean {mean:.2f} outside '
                                 f'{landed * (1 - BAND):.2f}-{landed * (1 + BAND):.2f}')


def fixed_stat(reads, arm, metric):
    start, end = reads[f'{arm} {metric}'], reads[f'{arm} {metric} end']
    if start != end:
        raise ValueError(f'{arm}: {metric} moved during the run ({start:g} -> {end:g})')
    return start


def check_spell_power(directory, spell):
    config = SPELL_POWER_SPELLS[spell]
    reads = load(directory)
    arms = {arm: samples(reads, arm, spell) for arm in SPELL_POWER_ARMS}
    for arm, found in arms.items():
        if len(found) < config['minimum']:
            raise ValueError(f'{arm}: {len(found)} samples, fewer than {config["minimum"]}')
    stats = {(arm, metric): fixed_stat(reads, arm, metric) for arm in SPELL_POWER_ARMS
             for metric in ('attack_power', 'ranged_attack_power', 'spell_power')}
    if stats['sp', 'spell_power'] <= stats['base', 'spell_power'] or any(
            stats['sp', metric] != stats['base', metric] for metric in ('attack_power', 'ranged_attack_power')):
        raise ValueError('sp: the fixture must move only spell_power')
    probe = reads[f'base probe spell_damage_done {spell}']
    multiplier = probe / (PROBE_BASE + config['ap_coefficient'] * stats['base', 'attack_power']
                          + config['coefficient'] * stats['base', 'spell_power'])
    expected = config['coefficient'] * multiplier
    low_band, high_band = expected * (1 - BAND), expected * (1 + BAND)
    change = stats['sp', 'spell_power'] - stats['base', 'spell_power']
    value, low, high = slope(arms['sp'], arms['base'], change)
    counts = ', '.join(f'{arm} n={len(found)} mean={fmean(found):.2f}' for arm, found in arms.items())
    sp_probe = reads[f'sp probe spell_damage_done {spell}']
    print(f'{spell}: {counts}; m={multiplier:.5f}; spell_power base {stats["base", "spell_power"]:g}, '
          f'sp {stats["sp", "spell_power"]:g}; probe base {probe:g}, sp {sp_probe:g}')
    absorbed = {arm: reads[f'{arm} {spell} absorb total'] for arm in SPELL_POWER_ARMS}
    if any(absorbed.values()):
        raise ValueError(f'{spell}: absorbed damage is outside the landed plus resisted read')
    print(f'spell_power slope {value:.5f} [{low:.5f}, {high:.5f}] '
          f'against {expected:.5f} (band {low_band:.5f}-{high_band:.5f})')
    if not low_band <= value <= high_band:
        raise ValueError(f'{spell}: spell_power slope {value:.5f} outside {low_band:.5f}-{high_band:.5f}')
    if (high - low) / 2 > PRECISION_SHARE * (high_band - low_band) / 2:
        raise ValueError(f'{spell}: 99% half-width {(high - low) / 2:.5f} exceeds '
                         f'{PRECISION_SHARE * (high_band - low_band) / 2:.5f}')


def main():
    parser = argparse.ArgumentParser(description=CLI_DESCRIPTION)
    parser.add_argument('result', type=Path)
    parser.add_argument('spell', type=int, choices=sorted(set(SPELLS) | set(SPELL_POWER_SPELLS)))
    parser.add_argument('--power', choices=('attack_power', 'spell_power'), default='attack_power')
    arguments = parser.parse_args()
    if arguments.power == 'spell_power':
        if arguments.spell not in SPELL_POWER_SPELLS:
            parser.error(f'no spell power arms for {arguments.spell}')
        check_spell_power(arguments.result, arguments.spell)
    else:
        if arguments.spell not in SPELLS:
            parser.error(f'no attack power arms for {arguments.spell}')
        check(arguments.result, arguments.spell)


if __name__ == '__main__':
    main()
