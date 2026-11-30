# 1406. A metric delta can read the released ghost of its caster

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 3 item 2 (G-39 note g39-113, claim 113); shared tool change under O-12
- Extends: ADR 0582 (`metric_delta` option modules)

## Context

Spirit Walker 561082: "Movement speed increased by $561093s1% while dead." (561093 Effect[0] aura 31, base points 99).
The harness already kills a player (`die`, self damage) and releases it (`release_spirit`, the native
`CMSG_REPOP_REQUEST`, a ghost required afterwards), but no `metric_delta` option killed the caster between its
readings, and there is no resurrect action, so a dead caster cannot start a later phase. No C++ change is needed.

## Options

- A new kind with its own arms for "while dead".
- An opt-in `metric_delta` option that kills and releases the caster in the after phase only, right before its wait.

## Decision

`metric_delta` takes `ghost_before_after_read: true`. In the after phase, right after the trigger cast, the scenario
adds `die` and `release_spirit` on the caster and waits 1000 ms; the entry's `wait_ms` and after reading follow. The
before reading is of the living caster. The repop moves the ghost to a graveyard, so the reading must be of the caster
itself and stays the last step: the option is refused with a non-caster reading, `attack_swings`, an expiry read,
`forced_chance`, `game_time`, `enemy_casts`, `helper_casts`, `target_casts` or `target_health_after`. The judge is
unchanged.

## Consequences

- Tests (`metric_delta_options/test_ghost_before_after_read.py`, `GhostBeforeAfterReadTests`): die and release right
  after the after phase's trigger, the after reading last, no death without the option, refusals.
- Finished-class entries do not set the field; their generation and snapshot digests do not move.
- The stock ghost speed is in every arm; an entry judges a treatment against a control without Spirit Walker.
- Not runtime-confirmed: no exploratory run (the tool worktree has no build); how 561093 is applied is not traced.
- Documented in `apps/coa-gameplay-test/conformance/docs/metric_delta_options/ghost_before_after_read.md`.
