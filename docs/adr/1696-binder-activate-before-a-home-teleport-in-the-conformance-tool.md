# 1696. Binder activate before a home teleport in the conformance tool

- Status: accepted
- Date: 2026-12-08
- Decided by: Chronomancer cycle 2 tool lane T10 (mentor batch M-3, item M-3-1)
- Builds on: ADR 1474

## Context

Temporal Return 583403 "You may speak to an Innkeeper in a different place to change your home location." The
existing entry `return_x` reads the teleport to the home bind the reference character starts with; nothing changed
the bind. The harness already has a `binder_activate` step (native `CMSG_BINDER_ACTIVATE`, regression scenario
`innkeeper-hearthstone-5671.json`) and a `summon` step.

## Decision

An opt-in `metric_delta` option `binder_activate` (`{"entry", "source"}`) with `teleport_site`: the caster summons
the innkeeper at the site; each phase teleports the caster back to the site; in the after phase only the caster makes
the inn its home; then the caster moves 40 yd along -x, its x is read and it casts. The judged readings stay the
entry's: the old home bind before, the inn after. A cast that moved the caster less than 39 yd from its pre-cast x
alerts, so a teleport that did not happen cannot read as the inn. Refused without a teleport site, without a cast in
both phases, without a `position_x` read or for a trigger with no TELEPORT_UNITS at TARGET_DEST_HOME. No harness
change. Absent, the scenario is unchanged.

## Consequences

- Row 135: entry `583403 inn_return`, ok in both runs of prove `t9b` (before -8949.95, after -9458; the casts moved
  the caster 548.0 and 40.0 yd).
- `position_x` counts as data until the cycle 2 option `own_cast_position` (tool lane T6) is set on the entry.
