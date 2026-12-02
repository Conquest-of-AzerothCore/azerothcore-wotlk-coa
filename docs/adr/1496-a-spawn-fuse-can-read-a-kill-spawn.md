# 1496. A spawn fuse can read a creature that a kill spawns

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01
- Rulings: ADR 0602 and ADR 1487 (spawn_fuse), ADR 1477 (spawn_placement kill arms)

## Context

From Life Comes Death 504855: a kill spawns a Mushroom that "explodes after 2 sec" (Venomancer claim 96.1). The
Mushroom's detonation is cast by the owner at enemies in range (AscensionVenomancerSummons.cpp:197-205), so once the
killed dummy is dead nothing receives it; `spawn_fuse` has no kill arms (spawn_placement has).

## Decision

`spawn_fuse` takes `kill: true` (with a `talent`, one control and one treatment cast): the control casts at its own
creature `fuse_control` 12 yd aside of the dummy and the treatment at the dummy, each set to 1 health right before the
cast (`alive` read 0, else `unmeasured`); a bystander `fuse_bystander` stands 0.5 yd behind the dummy, an enemy in
range of the detonation.

## Consequences

- Without the field the scenario, contract and model are unchanged; no finished class uses it, so classes 13, 14, 15,
  19 (and 19 with `--stack`), 20, 21, 23, 25, 27, 30 and 31 regenerate byte-identically.
- Venomancer `kill_fuse` (entry spell 504543, the Mushroom text the talent pulls): Serpent's Fang 800946 kills, fuse
  2000 ms.
- Tests: `kinds/test_spawn_fuse.py`.
