# 0004. Tinker My Greatest Invention heal without a minimum range

- Status: accepted
- Date: 2026-12-06
- Mentor rulings: M-5-1b (fix note F-tk-2, confirmed defect)

## Context

My Greatest Invention! 560744 (Tinker claim 129): "Show off your Greatest Invention, healing party and raid members in a
`$560746a1` yd radius for `${$560746ppl1+$560746m1+$BH*.65}` every `$560745t1` sec for `$d`." (Spell.dbc,
`/srv/coa/server-data/dbc`, sha 4e4ed9ba: radius 30 yd, period 1500 ms, duration 9000 ms).

The invention 500362 pulses every 1500 ms and casts My Greatest Heal! 560746 on each ally of
`Allies(player, me, Radius(560746))` (`AscensionTinkerSummons.cpp:552-556`). `ApplyContracts` rewrites 560746's
DBC target (`TARGET_UNIT_CASTER_AREA_RAID`) to `TARGET_UNIT_TARGET_ALLY`, so every pulse is a unit-targeted cast from
the invention to one ally. 560746 keeps RangeIndex 173 "Anywhere (Combat Min Range)", RangeMin 5 yd, and
`Spell::CheckRange` runs for triggered casts: its minimum-range branch refuses every ally within 5 yd plus both combat
reaches with `SPELL_FAILED_TOO_CLOSE`. Lot I5 read 0 heals on the caster and on a grouped ally standing at the
invention (runs a9, a9b, a9c, a9d). The cause check on this branch before the change read 4 heals on an ally 15 yd away
and 0 on the caster at the invention, 6.2 s after the cast, in both runs. No live combat log holds 560744, 560745 or
560746 (coa-history, 186 logs), so the tooltip governs.

## Options

- Keep RangeIndex 173: allies near the invention, where the tooltip's radius starts, are never healed.
- Restore the DBC area target: the area search, the class's per-ally casts and the healing-order sort of `Allies()`
  would change for every pulse.
- Give 560746 range entry 13 "Anywhere" (no minimum), as Sun Cleric does for a rewritten target
  (`AscensionSunClericContracts.cpp`); the 30 yd reach stays enforced by `Allies(..., Radius(560746))`.

## Decision

`ApplyContracts` sets `info->RangeEntry = sSpellRangeStore.LookupEntry(SpellRangeAnywhere)` (13) for 560746, after the
target rewrite. Nothing else changes: no AI change, no amount change.

Regression (class file, claim 129): `mgi_pulses_5600` (3 heals) and `mgi_pulses_6200` (4 heals) of 560746 from the
invention on a grouped ally standing with the caster, and `mgi_heal_min` / `mgi_heal_max`, the smallest and largest
non-critical heal of four pulses on that ally at 20000 bonus healing: 750 + 1..33 + int32(60 x 1.2) + 0.65 x 20000 =
13823..13855. Counted pair after the change: 3 and 4 heals in both runs; smallest 13832 and 13827, largest 13846 and
13852.

## Consequences

- Every party or raid member inside the invention's 30 yd, the caster included, is healed every 1.5 s.
- The heal is cast by the invention, a creature: the player's class tuning 887016 does not reduce it.
- Only Tinker's own contracts file changes; no finished class casts 560746.
