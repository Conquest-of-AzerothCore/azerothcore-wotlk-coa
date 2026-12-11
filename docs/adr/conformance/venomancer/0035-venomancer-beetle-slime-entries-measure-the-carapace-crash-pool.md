# 0035. Beetle Slime entries measure the Carapace Crash pool

- Status: proposed (#9899, pending review); amends the `cap` regression in the Consequences of
  [ADR 0018](0018-venomancer-beetle-slime-strikes-at-most-ten-enemies.md)
- Date: 2026-12-10

## Context

Slimy Stingers 706001: "Carapace Crash now creates a pool of Beetle Slime under each enemy struck." #9662 (for #9651)
let Hivebreak 803193 make the pool as well. #9899 reverses that on the tooltip and on live Ascension combat logs
(a Beetle Slime aura follows 40.0% of Carapace Crash hits and 20.9% of Hivebreak hits, the background rate of
abilities that never make a pool): `AscensionVenomancerEvents.cpp` case 706001 passes only Carapace Crash 803199
again. The commit of that fix gives the log counts.

Four Beetle Slime 704347 entries of `venomancer.json` made their pool with a Hivebreak: `tick_damage`, `cap`, `radius`
and `pool_duration`. After #9899 they read 0. ADR 0018 names that setup for `cap` ("one Hivebreak pool among 11
dummies: 10 ticks summed"); its decision, the target cap script, is unchanged.

Carapace Crash is not a single-target strike: Effect[0] `TARGET_UNIT_DEST_AREA_ENEMY` (16), EffectRadiusIndex 14
(8.0 yd), MaxAffectedTargets 25, centred on the dummy it is cast at; a player caster's search adds the dummy's combat
reach 1.275 yd (`Spell.cpp` `WorldObjectSpellAreaTargetCheck`), an edge of 9.275 yd. Beetle Slime lands at each struck
enemy (`TARGET_DEST_TARGET_ENEMY`) with an edge of 5.0 + 1.275 = 6.275 yd. Every dummy inside one pool is therefore
inside the Crash area too, is struck, and holds a pool of its own: the Hivebreak layouts of `cap` (11 dummies 0.4 to
4.0 yd from the primary) and `radius` (5.95 and 6.6 yd from the primary) no longer isolate one pool.

The first run of a two-pool layout found a second constraint: `DynObjAura::FillTargetMap` visits only the grid cells
within the bare 5.0 yd radius (`Cell::VisitObjects(owner, searcher, radius)`), so a dummy past a cell boundary is
missed although it is inside the 6.275 yd edge. Cells are 66.667 yd; the race 1 caster stands at x -8949.95, so a
boundary lies 16.617 yd along +x from it. A dummy 5.95 yd beyond a pool centred 11.0 yd along +x read 0 there.

## Options

- Keep one pool and move the measured dummies into it after the cast. Rejected: it needs a harness or tool step
  the four entries do not have, where a second struck dummy needs none.
- A second struck dummy B 8.0 yd from the primary (inside the Crash edge by 1.275 yd, outside the primary's pool by
  1.725 yd) carries the measured pool; the measured dummies stand beyond B, more than 9.275 yd from the primary
  (unstruck, outside the primary's pool), and inside B's grid cell. Chosen: the Slimy Stingers `pool_struck` entry
  already reads a pool under such a B.

## Decision

- `tick_damage` and `pool_duration` cast Carapace Crash at their single dummy; nothing else changes.
- `cap`: B at 11.0 yd along +x and ten dummies at 13.3 to 15.55 yd (2.3 to 4.55 yd from B, 10.3 to 12.55 yd from the
  primary, at least 1.067 yd short of the cell boundary). B's pool holds 11 enemies; `area_sum` over the 12 dummies
  reads 1 (the primary's own pool) + 10 = 11 with the cap and 12 without it.
- `radius`: B at dx -5.0, behind the caster, where the next cell boundary is 50.05 yd away; the measured pair stands
  at dx -10.95 (5.95 yd from B, ticks) and -11.6 (6.6 yd from B, no tick), the distances of the Hivebreak layout.
- Each entry keeps its spell, label and quote. The `pool_struck` observe source now cites the Carapace Crash-only
  gate.

## Consequences

- Regressions: `704347 behaviour_metric_delta` `tick_damage`, `cap` (now 11 of 12 summed: the primary 1, B and nine
  dummies 1, one dummy 0), `radius` and `pool_duration` read `ok` on Carapace Crash; the focused run of the change
  holds the outputs.
- The `cap` and `radius` layouts depend on the race 1 start position; a harness change that moves the caster moves
  the cell boundary.
- Reruns: the four entries and `706001 behaviour_metric_delta pool_struck`. The class's snapshot digests
  (`snapshots/venomancer.json`) change with these scenarios and are rewritten with `snapshots.py write --class 29`.
