# 1432. A spawn fuse can follow a kill

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01
- Rulings: ADR 0602 (spawn fuse), ADR 1418 (owner fuse), ADR 1404 (kill arms of spawn placement), guide 9.7

## Context

From Life Comes Death 504855 spawns a Mushroom 506018 under a killed experience target
(AscensionVenomancerSummons.cpp:264-273); its pulled line "that explodes after 2 sec" had no shape (wave c5-B3): the
Mushroom comes from a kill, and `spawn_fuse` casts its trigger at a living dummy. The owner casts the detonation 504543
at enemies in reach of the Mushroom (AscensionVenomancerSummons.cpp:197-205), so a living enemy must stand near the
corpse.

## Decision

Opt-in `spawn_fuse` field `kill: true` (with the talent, one cast per arm and a fuse spell): two creatures like the dummy
stand 2 yd to either side of it; each arm sets its own to 1 health and kills it with its single trigger cast; each must
read dead after the cast, else the trial is `unmeasured`. The dummy stays alive in reach of the corpse.

## Consequences

- An entry without `kill` generates byte-identically; finished classes do not move.
- Venomancer From Life Comes Death `kill_fuse`.
- Tests: `kinds/test_spawn_fuse.py`.
