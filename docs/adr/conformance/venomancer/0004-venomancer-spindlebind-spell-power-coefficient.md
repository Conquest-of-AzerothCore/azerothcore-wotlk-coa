# 0004. Spindlebind takes its 40% spell power coefficient

- Status: accepted (mentor decision D-6, 2026-11-30)
- Date: 2026-11-30

## Context

Every Spindlebind rank (800887, 502890 to 502895, ranks 1 to 7) has the tooltip "Emit webs at all enemies behind
you, rooting them for $d and inflicting ${$m1+0+$spn*0.4} Nature damage." (server DBC `/srv/coa/server-data/dbc`,
SchoolMask 8).

The B2 run read rank 7 502895 at 404 and 421 with 5000 spell power, against 2392..2500 (392..500 + 2000); at 0 spell
power it read 392..500 as expected.

The Venomancer coefficient table `VenomancerCoefficients` (`AscensionVenomancerData.h`) had no Spindlebind row, and
the stock coefficient is zeroed: all seven ranks are in `AscensionStockCoefficientData.h`, which
`AscensionStockCoefficients.cpp` turns into `BonusMultiplier = 0`. No SQL row gives a coefficient.

## Options

- Add one row per rank to the class table: effect 0, sp 0.40, school 8. Chosen: the same mechanism as every other
  Venomancer coefficient (Venom Fang 502896 to 502904 use it).
- Restore the stock `EffectBonusMultiplier`. Rejected: its value (0.6457 on 502895) is not the tooltip's 0.4, and the
  stock list is shared CoA data.

## Decision

`VenomancerCoefficients` gains `{502890..502895, 800887, 0, 0.40, 0, 0, 8}`.

## Consequences

Spindlebind deals its base roll plus 40% of the caster's Nature spell power at every rank. Regression: the class file
entries `502895 damage_sp` (5000 spell power, 2392..2500) and `502895 damage_sp0` (392..500).

Measured after the fix (two runs): 2452 and 2482 at 5000 spell power, 468 and 489 at 0.
