# Submerge arms (`metric_delta` `submerge_arms`)

`submerge_arms` is `{"dive_dz": negative yards, "submerged_z": z, "wait_ms": ms}` paired with `teleport_site` at a
surface water point, `cast_in_before: false`, `metric: "server_packets"`, `fields: {"opcode": 473}`
(`SMSG_START_MIRROR_TIMER`).

It adds a second identical player (`control`) and teleports both `caster` and `control` to `teleport_site`. Both arms
first read `terrain_in_water` (must be `1`) and `server_packets` opcode `473` (must be `0`, proving the breath timer
has not started at the surface). The `control` arm (before reading, without casting `trigger_spell`) relocates by
`dive_dz` to `submerged_z`, waits `wait_ms`, proves submersion (`terrain_in_water == 1`, `position_z == submerged_z`),
reads `server_packet_u32` opcode `473` offset `0` (`BREATH_TIMER == 1`), and records the `before` count of opcode `473`.
The `caster` arm casts `trigger_spell` at the surface, then relocates by the same `dive_dz` to `submerged_z`, waits
`wait_ms`, proves submersion and that `aura` of `trigger_spell` remains `1` underwater, and records the `after` count
of opcode `473`.

Any failed surface, submersion, or form-survival precondition voids the verdict (`unmeasured`); a non-breath mirror timer
payload on the control arm alerts. Absent, the scenario is unchanged.

Venomancer: Sea Serpent Form 803212 `water_breathing` (open water at `(-10650, 2200, -1.75)` diving to `-5.0`: `control`
reads 1 `BREATH_TIMER` start packet, `caster` reads 0).
