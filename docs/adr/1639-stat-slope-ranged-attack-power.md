# ADR 1639 — `stat_slope` reads ranged attack power

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Barbarian conformance cycle 2, tool lane TL-A item T1 (rows 292, 363, 26); shared tool change under
  O-12
- **Extends:** the `hit_ratio` option `stat_slope` (ADR 1504 and its successors)

## Context

- Maiming Spear 806892 states "${$m1+0+$RAP*.365} Physical damage" (row 292). Its c0 readback is an alert (105.23
  against 171.795), as if the ranged attack power term were missing; the spell is Effect[0] WEAPON_PERCENT_DAMAGE 100%
  plus Effect[1] NORMALIZED_WEAPON_DMG 120 (Spell.dbc), so the server may scale it only through the weapon roll.
- `stat_slope` judges a per-hit difference against a coefficient times a read stat difference, but its stats were
  attack power, block value, spell power and stamina. The harness already reads `ranged_attack_power`
  (`CoAGameplayTest.cpp`, `GetTotalAttackPowerValue(RANGED_ATTACK)`) and QA Test 10031 Effect[1] (aura 124) sets it.

## Options

1. Add `ranged_attack_power` to `hit_ratio_stat_slope.STATS`: its read is the metric of the same name.
2. A separate option module for ranged terms: it would copy every `stat_slope` judge and read.

## Decision

Option 1. A `stat_slope` naming `ranged_attack_power` reads it before every observed cast; `held` can hold
`attack_power` so that the melee power is shown equal in both arms. Nothing else changes: an entry that does not name
the stat generates the same steps.

## Consequences

- `conformance.py generate` on the 17 class files (12-15, 17-21, 23, 25-31), before and after, without the new entries:
  every scenario file and manifest is byte-identical (`diff -r`).
- Unit tests: `test_hit_ratio_stat_slope.RangedAttackPowerSlopeTests` (reads before each cast, judge on the ranged
  difference with a held melee power, refusal of a held slope stat), run through `test_behaviours.py`.
- Observation: `ArmorSlope*` and `SpellPathDoneFactor*` test classes of the same file are not imported by
  `test_behaviours.py`, and the file is not listed in `tools/check_source.py`, so they do not run in the source stage.
