# 1475. A stun state read is promised by "unable to move"

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Venomancer (class 29) tool wave C-state, under the dispatch's shared tool rule (finished classes
  regenerate byte-identical, no key that closes, skips or silences a check)

## Context

Burrow 806154: "Burrow beneath the ground for $d, becoming immune to all physical attacks and spells, but unable to
move or act for the duration." Its Effect[0] is aura 12 `SPELL_AURA_MOD_STUN` on the caster. Two existing routes were
run on the pair 20261130 (prove1) and both read the harness, not the stun:

- `move_under_aura` `expect: "blocked"`: the forward move went through (2 yd under the aura, both runs).
- `metric_delta` `rooted` (`UNIT_STATE_ROOT`): 0 under the aura, both runs.

`Unit::SetRooted(true, stun)` adds `UNIT_STATE_STUNNED`, not `UNIT_STATE_ROOT`, and sends the root order
(Unit.cpp:16191-16200). On a player `Unit::SendMoveRoot` sets the root movement flag only when the client
acknowledges the order (Unit.cpp:16211-16245); the harness session never acknowledges it, so
`WorldSession::VerifyMovementInfo` (MovementHandler.cpp:601-603) never sees a rooted mover. The harness already reads
`UNIT_STATE_STUNNED` (`stunned`, CoAGameplayTest.cpp:4505), but `coverage.METRIC_EVIDENCE` had no row for it, so no
entry could use it.

## Options

- Record the root order packet (`SMSG_FORCE_MOVE_ROOT`) in the harness: a harness C++ change (G-39), outside a
  Python-only wave.
- Acknowledge the root order in the harness session: changes every rooted or stunned scenario of every class.
- Register `stunned` as a state metric whose reading a claim's stun or "unable to move" words promise.

## Decision

`coverage.METRIC_EVIDENCE['stunned'] = STATE` and `coverage.STATE_PROMISES['stunned'] =
r'stun\w*|unable to move|cannot move'`. A learned or own-cast contrast that reads 0 without the cause and 1 with it
counts as behaviour for a claim with those words, as for `rooted`. No harness change, no new check.

## Consequences

- Test: `test_a_stun_read_is_a_state_that_unable_to_move_promises` (test_coverage.py).
- No finished class reads `stunned`; their scenarios and coverage are unchanged.
- Venomancer: `806154 behaviour_metric_delta stunned` for "but unable to move".
- A `move_under_aura` `blocked` or `rooted` route does not prove a stun on a player; the G-39 note of wave C-state
  names the packet a harness change would record.
