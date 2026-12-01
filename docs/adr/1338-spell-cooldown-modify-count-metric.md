# 1338. The harness counts SMSG_MODIFY_COOLDOWN per spell

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-29

## Context

Primalist Earth's Guidance 706138, claim part [334.0]: "$h% chance" (ProcChance 20) to reduce the cooldown of the
Seismic abilities by 1 sec. `AscensionPrimalistEarthsGuidance.cpp` prevents the proc's default action, so no spell is
cast and `spell_proc_count` reads nothing. For every family-37 Seismic spell on cooldown it calls
`Player::RemoveSpellCooldown` when the cut covers the remaining time and `Player::ModifySpellCooldown` otherwise; the
latter sends `SMSG_MODIFY_COOLDOWN` (spell, player GUID, signed milliseconds). `flat_chance_rate` counts events with a
`spell` read only (`spell_cast_count`, `owned_creature_*`), so a proc that only changes a cooldown has no event metric.

`server_packets` with `opcode: 1169` and `row: <spell>` already counts any packet whose first word is that spell, but
it reads `opcode` and `row` instead of the `spell` that every `flat_chance_rate` read names, and it does not check the
player GUID in the packet.

## Options

- Read `cooldown_ms` before and after each trial: one read per trial and a rounding judgement per cut.
- Map a `flat_chance_rate` event onto `server_packets` `opcode`/`row`: a second read shape inside the kind.
- A per-spell count of `SMSG_MODIFY_COOLDOWN` packets addressed to the actor's own player, read with `spell`.

## Decision

`spell_cooldown_modify_count` (requires `spell`): the number of `SMSG_MODIFY_COOLDOWN` packets the actor's session was
sent for that spell and its own player GUID since the case started. It is an `event` metric in `coverage.py` and a
`flat_chance_rate` event metric. It records only: no game state changes.

## Consequences

- One packet per proc per affected spell, and none when the proc clears the cooldown (that is
  `SMSG_CLEAR_COOLDOWN`); a lengthened cooldown is sent as `SMSG_SPELL_COOLDOWN`. A rate scenario therefore keeps
  exactly one counted spell on a cooldown longer than the cut for every trial.
- An exploratory scenario (Primalist fix wave P1) with Earth's Guidance forced to 100% by a
  `SPELLMOD_CHANCE_OF_SUCCESS` mutant reads one packet for Seismic Crash 503264 after one Seismic Spike hit, and none
  from the Seismic Crash ticks before Earth's Guidance is learned.
- No generated scenario changes; the snapshot digests of the finished classes match.
