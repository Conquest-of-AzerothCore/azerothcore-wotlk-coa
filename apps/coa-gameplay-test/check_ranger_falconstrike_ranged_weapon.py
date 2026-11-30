CLI_DESCRIPTION = """Judge the Falconstrike ranged weapon arms: ranged attack power slope in band, attack power at 0."""

import argparse
import math
from pathlib import Path
from statistics import fmean

from check_ranger_power_coefficients import BAND, PRECISION_SHARE, STAT_READS, load, samples, slope

SPELL = 806443
ARMS = ('base', 'rap', 'ap', 'noweap')
MINIMUM_SAMPLES = 10
DAGGER = 2534
BOW = 3027
BOW_DAMAGE = (20.8, 39.7)
EQUIPMENT = {'base': (DAGGER, DAGGER, BOW), 'rap': (DAGGER, DAGGER, BOW), 'ap': (DAGGER, DAGGER, BOW),
             'noweap': (DAGGER, DAGGER, 0)}
RANGED_NORMALIZED_SPEED = 2.8
UNARMED_NORMALIZED_SPEED = 2.4
ATTACK_POWER_PER_DAMAGE = 14.0
TABLE_TOLERANCE = 0.01


def bow_roll_mean(reads, arm):
    power = reads[f'{arm} ranged_attack_power'] / ATTACK_POWER_PER_DAMAGE
    speed = reads[f'{arm} attack_time_ms 2'] / 1000.0
    base = [reads[f'{arm} weapon_damage_{edge} 2'] - power * speed for edge in ('min', 'max')]
    if any(abs(found - table) > TABLE_TOLERANCE for found, table in zip(base, BOW_DAMAGE)):
        raise ValueError(f'{arm}: ranged base damage {base[0]:.3f}-{base[1]:.3f} read at {speed:g} s does not '
                         f'match item {BOW} {BOW_DAMAGE[0]:g}-{BOW_DAMAGE[1]:g}')
    rolled = [math.trunc(edge + power * RANGED_NORMALIZED_SPEED) for edge in base]
    return sum(rolled) / 2


def check_fixtures(reads):
    for arm, items in EQUIPMENT.items():
        found = tuple(reads[f'{arm} equipped {slot}'] for slot in (15, 16, 17))
        if found != items:
            raise ValueError(f'{arm}: expected equipment {items}, found {found}')
    stats = {}
    for arm in ARMS:
        for stat, metric in STAT_READS.items():
            start, end = reads[f'{arm} {metric}'], reads[f'{arm} {metric} end']
            if start != end:
                raise ValueError(f'{arm}: {metric} moved during the run ({start:g} -> {end:g})')
            stats[arm, stat] = start
    for arm in ('rap', 'ap'):
        unmoved = 'ap' if arm == 'rap' else 'rap'
        if stats[arm, arm] <= stats['base', arm] or stats[arm, unmoved] != stats['base', unmoved]:
            raise ValueError(f'{arm}: the fixture must move only {STAT_READS[arm]}')
    for arm in ARMS:
        if reads[f'{arm} {SPELL} absorb total']:
            raise ValueError(f'{arm}: absorbed damage is outside the landed plus resisted read')
    return stats


def check(directory):
    reads = load(directory)
    stats = check_fixtures(reads)
    arms = {arm: samples(reads, arm, SPELL) for arm in ARMS}
    for arm, found in arms.items():
        if len(found) < MINIMUM_SAMPLES:
            raise ValueError(f'{arm}: {len(found)} samples, fewer than {MINIMUM_SAMPLES}')
    percent = reads[f'base spell_effect_value {SPELL} 2'] / 100.0
    flat = reads[f'base spell_effect_value {SPELL} 0']
    weapon = bow_roll_mean(reads, 'base') + flat
    base_mean = fmean(arms['base'])
    multiplier = base_mean / (percent * weapon)
    per_point = RANGED_NORMALIZED_SPEED / ATTACK_POWER_PER_DAMAGE
    expected = percent * per_point * multiplier
    low_band, high_band = expected * (1 - BAND), expected * (1 + BAND)
    value, low, high = slope(arms['rap'], arms['base'], stats['rap', 'rap'] - stats['base', 'rap'])
    control, control_low, control_high = slope(arms['ap'], arms['base'], stats['ap', 'ap'] - stats['base', 'ap'])
    print(f'{SPELL}: ' + ', '.join(f'{arm} n={len(found)} mean={fmean(found):.2f}' for arm, found in arms.items())
          + f'; percent {percent:g}, flat {flat:g}, base weapon + flat {weapon:.2f}, m={multiplier:.5f}')
    print('ranged attack power ' + ', '.join(f'{arm} {stats[arm, "rap"]:g}' for arm in ARMS)
          + '; attack power ' + ', '.join(f'{arm} {stats[arm, "ap"]:g}' for arm in ARMS))
    print(f'ranged_attack_power slope {value:.5f} [{low:.5f}, {high:.5f}] against {expected:.5f} '
          f'(band {low_band:.5f}-{high_band:.5f})')
    print(f'control attack_power slope {control:.5f} [{control_low:.5f}, {control_high:.5f}]')
    unarmed = percent * multiplier * (stats['noweap', 'rap'] / ATTACK_POWER_PER_DAMAGE * UNARMED_NORMALIZED_SPEED
                                      + flat)
    casts = reads[f'noweap {SPELL} cast_count']
    rounds = sum(1 for label in reads if label.startswith(f'noweap {SPELL} count #'))
    logs = reads[f'noweap {SPELL} log count']
    print(f'noweap: {casts:g} casts of {rounds}, {logs:g} hits, non-critical mean {fmean(arms["noweap"]):.2f} '
          f'(no ranged weapon model {unarmed:.2f})')
    if not low_band <= value <= high_band:
        raise ValueError(f'{SPELL}: ranged_attack_power slope {value:.5f} outside {low_band:.5f}-{high_band:.5f}')
    if (high - low) / 2 > PRECISION_SHARE * (high_band - low_band) / 2:
        raise ValueError(f'{SPELL}: 99% half-width {(high - low) / 2:.5f} exceeds '
                         f'{PRECISION_SHARE * (high_band - low_band) / 2:.5f}')
    if not control_low <= 0 <= control_high:
        raise ValueError(f'{SPELL}: control attack_power slope interval excludes 0')
    if casts != rounds:
        raise ValueError(f'noweap: {casts:g} casts of {rounds} without a ranged weapon')


def main():
    parser = argparse.ArgumentParser(description=CLI_DESCRIPTION)
    parser.add_argument('result', type=Path)
    arguments = parser.parse_args()
    check(arguments.result)


if __name__ == '__main__':
    main()
