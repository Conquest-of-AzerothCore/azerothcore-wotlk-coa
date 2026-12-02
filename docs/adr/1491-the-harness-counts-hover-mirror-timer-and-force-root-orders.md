# 1491. The harness counts hover, mirror timer and force root orders

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01
- Decided by: owner ruling O-13 (card Q-v-7, G-39 notes of the Venomancer C-state wave
  `.agents/plans/venomancer-conformance/fixes/C-state/g39-notes.md`); shared test-harness change

## Context

On a client-controlled player the server sends a movement order and waits for the client's acknowledgement before it
sets the movement flag: Unit::SetHover sends SMSG_MOVE_SET_HOVER / SMSG_MOVE_UNSET_HOVER (Unit.cpp:18447-18490) and
Unit::SendMoveRoot sends SMSG_FORCE_MOVE_ROOT (Unit.cpp:16218-16260). The harness session never acknowledges, so
`IsHovering()` and the root flag stay false: Venomwing Form 520307 "allowing you to hover" could not be read, and
`move_under_aura` `blocked` passed a stunned player. The breath timer (Player.cpp:945-986, SMSG_START_MIRROR_TIMER)
had no reading either, so Sea Serpent Form 803212 "breathe underwater" could only be read through drowning damage after
180 s. The harness already counts SMSG_MOVE_SET_CAN_FLY and SMSG_MOVE_FEATHER_FALL per actor.

## Options

- Acknowledge the orders in the harness session. Rejected: it changes the movement state of every scenario.
- Add the four opcodes to the observed list. Chosen.

## Decision

`ObserveExtensionPacket` (`CoAGameplayTest.cpp`) also counts SMSG_MOVE_SET_HOVER (0x0F4), SMSG_MOVE_UNSET_HOVER (0x0F5),
SMSG_START_MIRROR_TIMER (0x1D9) and SMSG_FORCE_MOVE_ROOT (0x0E8) per actor, read by `server_packets` `opcode`. The code
runs only with `CoAGameplayTest.Enable` (default false).

## Consequences

- Readings are per opcode, so no existing scenario's value changes; finished-class generation does not change (no
  Python change).
- Venomancer: Venomwing Form 520307 `hover_order` (244: 0, then 1) and `no_flight` (SMSG_MOVE_SET_CAN_FLY 835: 0, then
  0). The mirror timer and the root order are available to later entries (Sea Serpent Form, player stuns).
