# 1428. A metric_delta can cast its trigger at a far creature

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 7 (lot C claim 45, tool gap 500484-scythe-follows-soul-strike); shared tool
  change under O-12
- Extends: ADR 0713 (`relocate_before_trigger`), ADR 1410 (a second creature, `lurker`)

## Context

Spectral Scythe 500484: "Striking enemies with Soul Strike causes the Spectral Scythe to attack that enemy". The server
fix (Reaper ADR 0019) is proven by a catalog pair only: the Reaper attacks A at 3 yd, casts 500484, moves 42 yd
(-20, -20, -2) to B at dx -45, and Soul Strikes B. A `metric_delta` cast its trigger at the caster, the dummy, the enemy
player or a corpse; `relocate_before_trigger` moves once by at most 20 yd (the `run.py` relocate limit), and a 20 yd
split put B inside the Scythes' on-sight aggro (22 yd, lot C diag-01).

## Options

- Raise the relocate cap: `run.py` refuses a relocate over 20 yd, so a single step cannot carry 42 yd.
- Several `relocate_before_trigger` moves before every trigger cast: the caster would keep moving phase after phase,
  and B still could not be the trigger target.
- Opt-in `far_target`: a second creature at a stated offset, chained moves before the one trigger cast, and that cast
  aimed at it.

## Decision

`far_target` `{"dx", "moves", "entry"?}` spawns a stationary creature `far` at `dx` along x (nonzero, at most 100 yd),
inserts one caster `relocate` per move (nonzero, toward `dx`, at most 20 yd each, ending within 5 yd of the offset)
right before the trigger cast, and aims that cast at `far`. It needs a trigger at the dummy, no `attack_swings` or
trigger item, and exactly one trigger cast in the scenario. The contract and the model state it. No harness or judge
change; readings name `far` through `fields`.

## Consequences

- Tests: `metric_delta_options/test_far_target.py`; docs `docs/metric_delta_options/far_target.md`.
- Only entries that set it generate other steps; finished-class digests do not move.
- The cast is made after relocations that keep the caster's orientation; the catalog layout with the same steps lands
  its Soul Strike on B (ADR 0019 pair), but a melee trigger needing a facing is the entry's run to show.
