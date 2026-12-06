# 1537. After target health can follow a phase health percentage

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-04

## Context

`after_target_health` (ADR 1131) sets the dummy's health in the treatment phase only, so the treatment cast kills
it and the control cast, at full health, cannot. It refused `phase_target_health_pct`.

Guardian Final Verdict 500258 ("Killing blows reset the cooldown of this ability.") has `TargetAuraState` 13: it is
castable only at a target below 35% health. A full-health control is refused, so there is no landed, non-killing
control cast. The class script calls `RemoveSpellCooldown(500258, true)` when the hit target is dead, which sends
`SMSG_CLEAR_COOLDOWN`; the harness metric `client_cooldown_clears` counts such a clear while the client cooldown
still runs. The packet capture (`server_packets`) does not record opcode 0x1DE, and the harness is not changed.

## Options

- A new kind casting the spell twice (kill, then a second cast through or refused 67): more steps, and the
  generator's per-cast `reset_cooldown` fixture has to be bypassed.
- Allow `after_target_health` with `phase_target_health_pct`: the before percentage sets the control dummy, the
  treatment health replaces the after percentage. Chosen.

## Decision

- `after_target_health` accepts `phase_target_health_pct`. In the after phase the percentage step runs first
  (ORDER 13), then the health step (ORDER 14), so the treatment health wins; the contract says so.
- `client_cooldown_clears` is an event metric in `coverage.METRIC_EVIDENCE`.

## Consequences

- Without `phase_target_health_pct` the contract and steps are unchanged; no finished class sets both options, so
  their scenarios are byte-identical.
- Guardian claim 49: `kill_reset` reads 0 clears at 30% and 1 at 1 health. `expire_ms` 31000 lets the control
  cast's 30 s cooldown end before the treatment's `reset_cooldown` fixture, whose clear is then not counted.
