# 0005. Tinker beacon force fields reach their stated radius

- Status: accepted
- Date: 2026-12-06
- Mentor rulings: M-5-1d (fix note F-tk-3, confirmed defect)

## Context

Build: Shield Beacon 803802 (Tinker claim 342, radius half): "Throw down a shield beacon for `$d` which projects a
force field in a `$706829a` yd radius, increasing the Armor of nearby allies by `${$801256m1+$801256ppl1}`."
`$706829a` is 706829 EffectRadiusIndex 13 = 10 yd (Spell.dbc, `/srv/coa/server-data/dbc`, sha 4e4ed9ba).

Every 1000 ms the beacon AI casts its helper aura (801256 for 50036, 803804..803808 for 51036..56036) on each ally of
`Allies(player, me, Radius(706829))` and sets it to 2000 ms (`AscensionTinkerSummons.cpp:552-553`, `:580-586`).
`ApplyContracts` turns the helpers' `SPELL_EFFECT_PERSISTENT_AREA_AURA` into `SPELL_EFFECT_APPLY_AURA` at
`TARGET_UNIT_TARGET_ALLY`, a unit-targeted cast from the beacon to each ally. The six helpers keep RangeIndex 2
"Combat Range" (5 yd, `SPELL_RANGE_MELEE`), and `Spell::CheckRange` runs for triggered casts: its melee branch needs
`IsWithinMeleeRange`, about 6.0 yd centre to centre for a standing beacon and a player. Lot G2 read the field (803807,
beacon 55036) on a grouped ally at 4.95 and about 5.7 yd from the beacon, and not at about 6.5 or 7.37 yd. Live combat
logs hold 83 applications of 803807 (coa-history) but no positions, so the tooltip governs.

## Options

- Keep RangeIndex 2: the field reaches about 6 yd, not the stated 10 yd.
- Restore the persistent area aura: the beacon's per-ally casts, the 2000 ms duration and the Overcharge and
  crowd-control paths that rely on the same search would change.
- Give the six helpers range entry 13 "Anywhere" (no minimum, as F-tk-2 does for 560746 and Sun Cleric for a rewritten
  target); the 10 yd reach stays enforced by `Allies(..., Radius(706829))`.

## Decision

Inside the `801256` / `803804..803808` block of `ApplyContracts`, `info->RangeEntry =
sSpellRangeStore.LookupEntry(SpellRangeAnywhere)` (13). Nothing else changes.

Regression (class file, claim 342): `803802 behaviour_metric_delta field_edge`, kind `summon_edge` role ally. One
second after the cast two grouped allies are placed at the beacon 55036 on one line, 0.5 yd inside and 0.5 yd beyond
10 yd + both combat reaches; the helper 803807 is read on both 4500 ms later. Counted pair after the change:
beacon reach 1.0, ally reach 1.5, inside at 12.0 yd reads 1, beyond at 13.0 yd reads 0, in both runs. Value links:
`803802 effect_value #2` to `field_edge`, `803802 aura_duration_ms #0` to `duration`. The beacon scenarios
`tinker-shield-beacon-armor`, `tinker-overcharge-shield-beacon-absorb`, `tinker-beacon-crowd-control-immunity-12128`
and `tinker-beacons-friendly-targets-4102` pass with the wider field.

## Consequences

- Every beacon's force field (Shield, and the helpers of 51036..56036) reaches allies within 10 yd plus both combat
  reaches, the engine's standard area test.
- Only Tinker's own contracts file changes; no finished class casts these helpers.
