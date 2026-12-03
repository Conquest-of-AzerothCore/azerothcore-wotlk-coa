# 0007. Serpent's Embrace rank 2 raises Serpent's Fang's spell power scaling

- Status: accepted (cause established by the fix author FX1 under mentor decision D-6, 2026-11-30)
- Date: 2026-11-30

## Context

Serpent's Embrace, both ranks: "Increases the damage of Serpent's Fang and its spell power scaling by $s1%." Rank 1
560194 and rank 2 561349: effect 0 and effect 1 aura 108, BasePoints 14 and 29 (15% and 30%).

The B6 run read Serpent's Fang 800946 at 100000 spell power: rank 1 x1.3224 (1.15 x 1.15), rank 2 x1.30 against
1.30 x 1.30 = 1.69. At 0 spell power rank 2 read x1.30 as expected.

`ApplyContracts` keeps effect 0 as the damage modifier and makes effect 1 a dummy; the Venomancer scaling hook reads it
as the coefficient factor through `GetAuraEffectOfRankedSpell(560194, EFFECT_1)`. That call walks the spell rank
chain of 560194, and there is none: the two ranks are linked only by CharacterAdvancement 6646 (`RankSpell[0..1]`),
with no Talent or SpellRank.dbc row. A caster with rank 2 has no 560194 aura, so the factor was skipped.

## Options

- Read effect 1 of either rank by id in the class hook. Chosen: class code, no rank chain needed.
- Add a rank chain for the two spells. Rejected: shared rank data for one class lookup.

## Decision

The hook reads effect 1 of 561349, else of 560194, and applies the first one found.

## Consequences

Rank 2 multiplies Serpent's Fang's coefficient by 1.30 and its damage by 1.30. Regression: the class file entry
`561349 sp_large` (x1.69 at 100000 spell power), with `560194 sp_large` and both `sp_zero` entries as controls.

Measured after the fix (two runs): rank 2 +68.98% at 100000 spell power against +69%, rank 1 +32.24% against
+32.25%.
