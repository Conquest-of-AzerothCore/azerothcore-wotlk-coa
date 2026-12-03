# ADR 1504 — A hit_ratio entry can judge a stat slope

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02
- **Decided by:** Knight of Xoroth mentor ruling M-3-C (tool item T3b); shared tool change under O-12
- **Extends:** the `hit_ratio` behaviour kind (`behaviours.hit_ratio_scenario`, `compare.behaviour_hit_ratio_verdict`)

## Context

- Shieldgore (claim 36, talent 301302, rank 7 806874 at level 60): "causing ${$m2+0+$AP*.35} High Threat Fire Damage,
  scaling with your block value". The server adds `0.35 x AP` (`AscensionXorothData.h`, `XorothCoefficients`) and the
  block value once (`AscensionXorothContracts.cpp:578-579`). The block-value coefficient has no tooltip figure and is
  owner question Q-kx-1.
- A single damage read mixes the base roll, the attack-power term and the block-value term, so it cannot prove the
  0.35 without assuming the block coefficient. Lot D (`c1/lot-d/gaps.md`): a difference between two attack powers at
  one block value is the only read independent of it; the `hit_ratio` fixture sets one attack power for both arms,
  and the kind judges a ratio, which depends on the base and the block term.

## Considered options

1. `power_term_direction` (ADR 1192): proves "grows with attack power" only, no figure.
2. `metric_delta` `attack_power_arms` (ADR 1284): direction only, on a learned contrast; Shieldgore has no talent to
   learn between the arms.
3. A per-arm attack power fixture in the harness: a harness C++ change (G-39), and it would not cover block value.
4. A `hit_ratio` option that sets the stat with an arm aura amount (existing `aura_amounts`), reads it before every
   observed cast, and judges the per-hit difference against the coefficient times the read difference. Chosen: no
   harness change, the existing flat-difference judge (`bonus.delta_of`), and the stat difference is read, not assumed.

## Decision

- `hit_ratio_stat_slope.py`, entry key `stat_slope` `{"stat", "coefficient", "source", "held"?, "done_factor"?}`;
  `stat` and `held` among `attack_power` and `block_value`. The entry `expected` equals the coefficient. Refused with
  swings, a rate, versus, `expected_token`, stated parts, `mean_ratio`, `second_hit_expected`, `control_excluded`,
  `band_points` or a caster other than the player.
- Scenario: the stat and each held stat are read before every observed cast of both arms. Model: the read labels.
- `done_factor` (melee and ranged spells only, DmgClass 2 or 3): `melee_spell_damage_done_scripted` of a 1000 probe of
  the observed spell at its target (`Unit::MeleeDamageBonusDone` and the scripted taken modifiers) is read before every
  observed cast; the stated difference is multiplied by it over 1000. The tooltip formula is the effect value; a done
  modifier that scales the whole hit is a separate effect, read rather than assumed.
- Judge: each read holds one value per arm over every trial and part, held stats and the done factor equal in both
  arms, the slope stat different between the arms, else `unmeasured`; then the flat difference
  `coefficient x (treatment - control) x factor` with the hit_ratio band, and the measured coefficient per point with
  its 99% interval in the explanation.
- `classes/knight_of_xoroth.json`: Shieldgore `ap_slope` (QA Test +1000 Melee and Ranged AP 10031 effect 0 at 1000
  and 3000, block value held, coefficient 0.35) and `block_slope` (QA Test +100 Block Value 10037 effect 0 at 1000 in
  the treatment arm, attack power held, coefficient 1 = the server's choice, evidence for Q-kx-1).

## Consequences

- Claim 36's attack-power term is proven by `301302 behaviour_hit_ratio ap_slope` (prove `t3b-2`, both runs ok:
  measured coefficient 0.3492 and 0.3464); the block-value term stays pending Q-kx-1. `block_slope` measures the
  server's coefficient (1.0041 and 0.9979 per point, the server's 1:1); it is not counted before the ruling.
- A first pair without the done factor (`t3b-1`) alerted in both runs at 0.28 and 0.80 per point: the server applies a
  0.8 damage-done factor to Shieldgore at the dummy (a 1000 probe reads 800, both arms). Its source is not traced
  here; it applies to the whole hit, not to the tooltip's terms.
- Finished classes regenerate byte-identical (no entry uses the key; the contract sentence of other entries is
  unchanged).
- Test: `test_hit_ratio_stat_slope.py` (reads before every cast of each arm, the amounts per arm, the option absent
  leaves the scenario unchanged, refused shapes including a magic spell with `done_factor`; judge: the stated
  coefficient passes, mutants at 0.30, 0.40, 0.70 and 0 alert, the same reads judged without the done factor alert, a
  stat equal in both arms, a held stat or done factor that differs, a stat that moved or a missing read is
  `unmeasured`).
- Doc: `docs/behaviour-scenarios.md` (hit_ratio options).
