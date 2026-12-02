# 0012. Lethargy reduces the enemy's chance to hit

- Status: accepted (mentor decision D-18, 2026-12-01)
- Date: 2026-12-01

## Context

Lethargy 573307 applies Lethargy 804979 on Wilt damage: "Reduces an enemy's chance to hit by $503952s1% and increases
their Nature Damage taken from you by $s3% for $d." `$503952s1` is 503952 Effect[0], aura 333
SPELL_AURA_ASCENSION_MOD_HIT_CHANCE_ALL_PCT, BasePoints -4 + DieSides 1 = -3. The c5-B3 pair found 804979 on an enemy
player with its melee and spell chance to hit unchanged (gain 0 against -3).

Cause: the class proc casts 804979 only (`AscensionVenomancerEvents.cpp`, case 573307). 804979 Effect[0] is aura 4
DUMMY with amount 0; Effect[1] triggers 804990 and Effect[2] is the +5% Nature damage taken. Nothing applies 503952:
no C++ cast, no SQL row. The aura 333 handler exists (`HandleAscensionModHitChanceAll`) and players read it in
`StatSystem.cpp`; it is simply never applied.

## Options

- Give 804979 Effect[0] the effect of 503952 Effect[0] in the class contract. Chosen: one aura, so dispel, refresh
  and duration stay those of 804979, which Venomous Fumes 706455 tests with `HasAura(804979)`.
- Also cast 503952 from the proc and remove it with 804979. Rejected: two auras to keep in step, and 804979 has no
  script binding for the removal.

## Decision

`AscensionVenomancer::ApplyContracts` copies 503952 Effect[0]'s aura type, BasePoints and DieSides into 804979
Effect[0] (its TargetA, a unit target, is kept).

## Consequences

- Regression: `573307 behaviour_metric_delta enemy_hit` and `enemy_spell_hit` (an enemy Orc player's melee and spell
  chance to hit fall by 3 after a Wilt tick; 0 before the passive is learned, the control).
- Observation, unchanged: 804979 Effect[1] triggers Sporelord 804990 (+10% damage done, raid area aura on the
  Venomancer); code read only, unmeasured.
