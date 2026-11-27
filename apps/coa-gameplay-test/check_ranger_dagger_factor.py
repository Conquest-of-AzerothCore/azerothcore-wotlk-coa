CLI_DESCRIPTION = """Judge the Ranger dagger weapon factor of Assault or Flank with a dagger in either hand."""

import argparse
import math
from pathlib import Path
from statistics import fmean, variance

from check_ranger_power_coefficients import (BAND, PRECISION_SHARE, PROBE_BASE, TWO_SIDED_99, load, samples,
                                            student_t_quantile)

ARMS = ('dag', 'pol', 'mix', 'ss')
MINIMUM_SAMPLES = 10
NO_BONUS = 1.0
WEAPON_DAMAGE = {2534: (28.46, 45.46), 886: (19.4, 31.1), 15811: (77.24, 108.2)}
NORMALIZED_SPEED = {2534: 1.7, 886: 2.4, 15811: 3.3}
ATTACK_POWER_PER_DAMAGE = 14.0
TABLE_TOLERANCE = 0.01
EQUIPMENT = {'dag': (2534, 2534), 'pol': (15811, 0), 'mix': (886, 2534), 'ss': (886, 886)}
SPELLS = {
    'assault': {'spell': 503103, 'factor': 1.75, 'school_mean': 179.0, 'attack_power_coefficient': 1.0},
    'flank': {'spell': 582530, 'factor': 2.0, 'percent': 1.5, 'flat_mean': 165.5},
}


def interval(value, relative_error, dof):
    half = student_t_quantile(TWO_SIDED_99, dof) * value * relative_error if relative_error else 0.0
    return value, value - half, value + half


def ratio_interval(numerator, denominator):
    value = numerator[0] / denominator[0]
    parts = [(numerator[1] / numerator[0]) ** 2, (denominator[1] / denominator[0]) ** 2]
    relative_error = math.sqrt(sum(parts))
    if not relative_error:
        return value, value, value
    dof = sum(parts) ** 2 / sum(part ** 2 / (count - 1) for part, count in zip(parts, (numerator[2], denominator[2]))
                                if part > 0)
    return interval(value, relative_error, dof)


def arm_term(found, offset, scale):
    mean = fmean(found)
    error = math.sqrt(variance(found) / len(found)) if len(found) > 1 else 0.0
    return (mean / scale - offset, error / scale, len(found))


def judge(name, measured, expected, no_bonus=NO_BONUS, sized=False):
    value, low, high = measured
    band = (expected * (1 - BAND), expected * (1 + BAND))
    print(f'{name} {value:.4f} [{low:.4f}, {high:.4f}] against {expected:g} (band {band[0]:.4f}-{band[1]:.4f})')
    if not band[0] <= value <= band[1]:
        raise ValueError(f'{name} {value:.4f} outside {band[0]:.4f}-{band[1]:.4f}')
    if no_bonus is not None and low <= no_bonus <= high:
        raise ValueError(f'{name} interval holds the no-bonus value {no_bonus:g}')
    if sized and (high - low) / 2 > PRECISION_SHARE * (band[1] - band[0]) / 2:
        raise ValueError(f'{name} 99% half-width {(high - low) / 2:.4f} exceeds '
                         f'{PRECISION_SHARE * (band[1] - band[0]) / 2:.4f}')


def print_weapon_reads(reads):
    print('weapon damage ' + ', '.join(
        f'{arm} main {reads[f"{arm} weapon_damage_min 0"]:.3f}-{reads[f"{arm} weapon_damage_max 0"]:.3f} '
        f'off {reads[f"{arm} weapon_damage_min 1"]:.3f}-{reads[f"{arm} weapon_damage_max 1"]:.3f}'
        for arm in ARMS))


def normalized_weapon_mean(reads, arm):
    item = EQUIPMENT[arm][0]
    power = reads[f'{arm} attack_power'] / ATTACK_POWER_PER_DAMAGE
    speed = reads[f'{arm} attack_time_ms 0'] / 1000.0
    base = [reads[f'{arm} weapon_damage_{edge} 0'] - power * speed for edge in ('min', 'max')]
    if any(abs(found - table) > TABLE_TOLERANCE for found, table in zip(base, WEAPON_DAMAGE[item])):
        raise ValueError(f'{arm}: main-hand base damage {base[0]:.3f}-{base[1]:.3f} read at {speed:g} s does not '
                         f'match item {item} {WEAPON_DAMAGE[item][0]:g}-{WEAPON_DAMAGE[item][1]:g}')
    rolled = [math.trunc(edge + power * NORMALIZED_SPEED[item]) for edge in base]
    return sum(rolled) / 2


def check(directory, mode):
    config = SPELLS[mode]
    spell = config['spell']
    reads = load(directory)
    for arm, (main_hand, off_hand) in EQUIPMENT.items():
        if (reads[f'{arm} equipped 15'], reads[f'{arm} equipped 16']) != (main_hand, off_hand):
            raise ValueError(f'{arm}: expected main hand {main_hand} and off hand {off_hand}')
        if reads[f'{arm} attack_power'] != reads[f'{arm} attack_power end']:
            raise ValueError(f'{arm}: attack power moved during the run')
    found = {arm: samples(reads, arm, spell) for arm in ARMS}
    for arm, values in found.items():
        if len(values) < MINIMUM_SAMPLES:
            raise ValueError(f'{arm}: {len(values)} samples, fewer than {MINIMUM_SAMPLES}')
    probe = 'melee_spell_damage_done_scripted'
    scale = {arm: reads[f'{arm} probe {probe} {spell}'] / PROBE_BASE
             * reads[f'{arm} probe armor_reduced_damage {spell}'] / PROBE_BASE for arm in ARMS}
    print(f'{mode} {spell}: ' + ', '.join(f'{arm} n={len(v)} mean={fmean(v):.2f} k={scale[arm]:.4f}'
                                          for arm, v in found.items()))
    if mode == 'assault':
        school = {arm: config['school_mean'] + config['attack_power_coefficient'] * reads[f'{arm} attack_power']
                  for arm in ARMS}
        weapon = {arm: (reads[f'{arm} weapon_damage_min 0'] + reads[f'{arm} weapon_damage_max 0']) / 2
                  for arm in ARMS}
        print_weapon_reads(reads)

        def factor(arm):
            term = arm_term(found[arm], school[arm], scale[arm])
            return (term[0] / weapon[arm], term[1] / weapon[arm], term[2])

        for arm, name in (('pol', 'Polearm'), ('ss', 'Sword+Sword')):
            control = factor(arm)
            judge(f'{name} factor (control)', interval(control[0], control[1] / control[0], control[2] - 1),
                  NO_BONUS, None)
        judge('Daggers/Polearm factor ratio', ratio_interval(factor('dag'), factor('pol')), config['factor'])
        judge('Mixed/Sword+Sword factor ratio', ratio_interval(arm_term(found['mix'], school['mix'], scale['mix']),
                                                               arm_term(found['ss'], school['ss'], scale['ss'])),
              config['factor'])
    else:
        print_weapon_reads(reads)
        weapon = {arm: normalized_weapon_mean(reads, arm) + config['flat_mean'] for arm in ARMS}
        print('normalized weapon + flat ' + ', '.join(f'{arm} {value:.2f}' for arm, value in weapon.items()))

        def factor(arm):
            term = arm_term(found[arm], 0.0, scale[arm])
            return (term[0] / weapon[arm], term[1] / weapon[arm], term[2])

        for arm, name in (('pol', 'Polearm'), ('ss', 'Sword+Sword')):
            control = factor(arm)
            judge(f'{name} factor (control)', interval(control[0], control[1] / control[0], control[2] - 1),
                  config['percent'], None)
        judge('Daggers/Polearm factor ratio', ratio_interval(factor('dag'), factor('pol')), config['factor'],
              sized=True)
        judge('Mixed/Sword+Sword factor ratio', ratio_interval(factor('mix'), factor('ss')), config['factor'],
              sized=True)


def main():
    parser = argparse.ArgumentParser(description=CLI_DESCRIPTION)
    parser.add_argument('result', type=Path)
    parser.add_argument('mode', choices=sorted(SPELLS))
    arguments = parser.parse_args()
    check(arguments.result, arguments.mode)


if __name__ == '__main__':
    main()
