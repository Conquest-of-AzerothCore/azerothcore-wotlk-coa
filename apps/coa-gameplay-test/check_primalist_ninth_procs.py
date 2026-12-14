import json
import sys
from pathlib import Path

from check_primalist_third_procs import check_probability


def main():
    folder = Path(sys.argv[1])
    mode = sys.argv[2]
    result = json.loads((folder / 'result.json').read_text(encoding='utf-8'))
    summary = json.loads((folder / 'summary.json').read_text(encoding='utf-8'))
    scenario = json.loads((folder / 'scenario.json').read_text(encoding='utf-8'))
    assert result['status'] == summary['status'] == 'passed'
    values = {scenario['steps'][int(step['index'])]['save_as']: float(step['actual'])
              for step in result['steps'] if step['action'] == 'snapshot'}
    if mode == 'earths-guidance':
        probes = [503264, 582532, 681114, 807432, 805462, 300693]
        for kind in ['damage', 'healing']:
            baselines = {spell: values[f'{kind}_baseline_0_{spell}'] for spell in probes}
            successes = 0
            for i in range(100):
                reductions = []
                for spell in probes:
                    actual = values[f'{kind}_talented_{i}_{spell}']
                    baseline = baselines[spell]
                    if not baseline:
                        assert actual == 0
                        continue
                    delta = baseline - actual
                    assert -250 <= delta <= 250 or 750 <= delta <= 1250, (kind, i, spell, delta)
                    reductions.append(delta > 500)
                assert reductions and len(set(reductions)) == 1, (kind, i, reductions)
                successes += int(reductions[0])
            p_value = check_probability(successes, 100, .2)
            print(f'{kind}: {successes}/100 reductions, exact binomial p={p_value:.5f}')
            for phase in ['baseline', 'removed']:
                for i in range(2):
                    for spell in probes:
                        assert abs(values[f'{kind}_{phase}_{i}_{spell}']-baselines[spell]) <= 250
    elif mode == 'lithic-lance':
        samples = [values[f'talented_{i}'] for i in range(100)]
        assert all(value in (0, 1) for value in samples)
        successes = int(sum(samples))
        p_value = check_probability(successes, 100, .2)
        print(f'Lithic Lance: {successes}/100 resource procs, exact binomial p={p_value:.5f}')
    elif mode == 'empowered-boons':
        assert values['wolf_339'] + values['wolf_116'] == 1, values
        expected_heal = 2250 if values['hawk_critical'] else 1500
        assert abs(values['hawk_heal']-expected_heal) <= 1, (values['hawk_heal'], expected_heal)
        expected_mana = int((values['hawk_max_mana']-1000)*.15)
        assert abs(values['hawk_mana']-expected_mana) <= 5, (values['hawk_mana'], expected_mana)
        print(f"Hawk: {values['hawk_heal']:g} healing, {values['hawk_mana']:g} mana; Wolf removed one impairment")
    elif mode == 'druid-training':
        for phase in ['talented', 'power']:
            maximum = int(values[phase+'_damage']*.1)
            for target in ['primalist', 'near', 'edge']:
                actual = values[phase+'_'+target+'_healed']
                assert maximum-2 <= actual <= maximum, (phase, target, actual, maximum)
            print(f"{phase}: {values[phase+'_damage']:g} source damage, {values[phase+'_near_healed']:g} healing per ally")
        assert values['power_source_damage'] > values['talented_source_damage']
        print(f"Fixed-base source damage: {values['talented_source_damage']:g} -> "
              f"{values['power_source_damage']:g}")
    elif mode == 'spiritual-frenzy':
        codes = {'baseline': 'base', 'first': 'first', 'highest': 'high', 'critical': 'crit', 'removed': 'rem'}
        struck = {'t': 'target', 'e1': 'extra1', 'e2': 'extra2'}
        spared = {'e3': 'extra3', 'e4': 'extra4', 'e5': 'extra5', 'far': 'far'}
        plain_hits = 0
        plain_damage = 0.0
        plain_swings = 0.0
        swing_damage_before_armor = 0.0
        strike_terms = []
        for phase, code in codes.items():
            hits = values[code+'_hits']
            melee = values[code+'_melee']
            assert hits > 0 and melee > 0, (phase, hits, melee)
            talented = phase in ['first', 'highest', 'critical']
            for key, unit in struck.items():
                strikes = values[f'{code}_{key}_sc']
                assert strikes == (hits if talented else 0), (phase, unit, strikes, hits)
                if key != 't':
                    assert values[f'{phase}_{unit}_delta'] == -values[f'{code}_{key}_sd'], (phase, unit)
            assert values[phase+'_target_delta'] == -(melee+values[code+'_t_sd']), (phase, melee)
            for key, unit in spared.items():
                assert values[f'{code}_{key}_sc'] == 0, (phase, unit)
                assert values[f'{phase}_{unit}_delta'] == 0, (phase, unit)
            if not talented:
                print(f'{phase}: {hits:g} damaging swings, no Spiritual Frenzy strike')
                continue
            multiplier = (values[code+'_done_2000']-values[code+'_done_1000'])/1000
            flat = values[code+'_done_1000']-1000*multiplier
            armor = values[code+'_armor']/1000 if values[code+'_uses_armor'] else 1
            forced_critical = phase == 'critical'
            if forced_critical:
                assert values[code+'_plain_count'] == 0, (phase, values[code+'_plain_count'])
            else:
                plain_swings += values[code+'_plain_count']
                swing_damage_before_armor += values[code+'_plain_damage']/armor
            crits = values[code+'_crits']
            assert crits <= hits and (not forced_critical or 4*crits >= hits), (phase, crits, hits)
            crit_base_total = values[code+'_crit_damage']/armor
            count = sum(values[f'{code}_{key}_pc'] for key in struck)
            damage = sum(values[f'{code}_{key}_pd'] for key in struck)
            plain_hits += count
            plain_damage += damage
            strike_terms.append((phase, count, damage, hits, crits, crit_base_total, multiplier, flat, armor))
            print(f'{phase}: {hits:g} damaging swings, {hits:g} strikes on each of 3 victims, '
                  f'{count:g} noncritical strikes, {values[code+"_plain_count"]:g} plain swings, '
                  f'{crits:g} critical swings ({crit_base_total:.1f} base), '
                  f'done x{multiplier:.4f} {flat:+.1f}, armor x{armor:.4f}')
        assert plain_hits >= 12, plain_hits
        assert plain_swings >= 8, plain_swings
        swing_before_mitigation = swing_damage_before_armor/plain_swings
        expected = {phase: count*(((hits-crits)*swing_before_mitigation+crit_base_total)/hits*multiplier+flat)*armor
                    for phase, count, _, hits, crits, crit_base_total, multiplier, flat, armor in strike_terms}
        expected_damage = sum(expected.values())
        ratio = plain_damage/expected_damage
        assert abs(ratio-1) <= .06, (plain_damage, expected_damage, ratio)
        critical_damage = next(damage for phase, _, damage, *_ in strike_terms if phase == 'critical')
        critical_ratio = critical_damage/expected['critical']
        assert abs(critical_ratio-1) <= .06, (critical_damage, expected['critical'], critical_ratio)
        print(f'Forced-critical window: noncritical strike damage {critical_damage:g} vs expected '
              f'{expected["critical"]:.1f} (x{critical_ratio:.4f})')
        print(f'Swing before mitigation {swing_before_mitigation:.1f} over {plain_swings:g} plain swings; '
              f'noncritical strike damage {plain_damage:g} vs expected {expected_damage:.1f} (x{ratio:.4f})')
    else:
        raise ValueError('Unknown check mode: '+mode)


if __name__ == '__main__':
    main()
