# 0005. Toxic Expulsion deals its displayed damage (O-37)

- Status: accepted (mentor decision D-6, 2026-11-30, under standing owner ruling O-37)
- Date: 2026-11-30

## Context

Toxic Expulsion 705959: "Hivebreak now consumes $/1000;803202s2 sec of Venomtip Poison's duration to gush toxic
slime, dealing ${$803202m1} Nature damage to $803202i enemies within $803202a1 yds."

803202 effect 0: BasePoints 19, DieSides 1, `RealPointsPerLevel` 1.5, `BaseLevel` 29, no `MaxLevel`, no
SkillLineAbility row. The client prints the borrowed `$803202m1` as base only: 20. The server's stock
`SpellEffectInfo::CalcValue` adds int(31 x 1.5) = 46 at level 60: the batch0 value read was 66.

Owner ruling O-37 (Sun Cleric, 2026-11-23): a borrowed `$m` token without per-level points follows the displayed
value. Bloodmage ADR 0014 and Primalist ADR 0006 applied it the same way in class code.

## Options

- Clear `RealPointsPerLevel` on 803202 effect 0 in the Venomancer contracts. Chosen (O-37).
- Keep the per-level growth and change the tooltip. Rejected by O-37.

## Decision

`AscensionVenomancer::ApplyContracts` sets 803202 effect 0 `RealPointsPerLevel = 0`. Effect 1 (the 2 s of Venomtip
Poison consumed) is unchanged.

## Consequences

Toxic Expulsion deals 20 Nature damage at every level. Regression: the generated value scenario
`conformance-venomancer-value-705959` (803202 effect 0 reads 20).

Measured after the fix (two runs): 803202 effect 0 reads 20.
