# 1554. A stat slope may read Stamina

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-04

## Context

Spiked Reinforcement 653131: "causing your blocks to deal ${$803131m1+$803131ppl1+$AP*0.06+$STA*0.0375} High Threat
Physical damage to the attacker" (Guardian claim 148). The attack power term can be judged by `hit_ratio`
`stat_slope` (ADR 1504), but the option read only attack power, block value and spell power, so the Stamina term had
no reading: `stat_arms` judges a direction only, and the effect_value label reads the DBC base points, not the term.

## Options

- `stat_arms` on a block-strike entry: direction only, no coefficient.
- Add Stamina to the `stat_slope` stats, read with the existing `stat` metric (stat 2). Chosen: the same arms, judge
  and contract; only the read differs.

## Decision

- `stat_slope.stat` (and `held`) may be `stamina`, read before every observed cast as the caster's `stat` 2 (the
  harness `stat` metric, `Unit::GetStat`). Everything else follows ADR 1504.
- Opt-in: an entry that names no `stamina` generates exactly as before.

## Consequences

- Every finished class regenerates byte-identical.
- Guardian Spiked Reinforcement 653131 `spike_sta_slope`: 803131 cast at the dummy at two Stamina values, attack power
  held, coefficient 0.0375 from the tooltip.
- Test: `test_hit_ratio_stat_slope.StatSlopeScenarioTests`
  `.test_a_stamina_slope_reads_the_stamina_stat_and_holds_attack_power`.
