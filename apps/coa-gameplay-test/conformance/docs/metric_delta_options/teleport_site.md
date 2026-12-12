# Teleport site (`metric_delta` `teleport_site`, ADR 1474, provisional)

`teleport_site` is `{"map", "x", "y", "z", "o", "source"}`: right after the base steps, before both phases, the
caster is teleported to that point (the harness `teleport` step) and waits 2000 ms there. `source` cites where the
coordinates come from (a `game_tele` row, a scenario that already reads the point), never a reading of the entry.
Only the caster moves: use it for a self-cast form or aura whose cast is refused at the default location, such as a
flying form limited to flying areas (`SPELL_ATTR4_ONLY_FLYING_AREAS`, `SpellInfo::CheckLocation`). It adds no
check and no metric; a timed scenario's timeout grows by the settle wait. Absent, the scenario is unchanged.

Venomancer: Wasp Form 805141 `fly` (Hellfire Peninsula, `game_tele` 475; `SMSG_MOVE_SET_CAN_FLY` counted with
`server_packets`).
