# Recorded shift (`metric_delta` `recorded_shift`, ADR 1693)

`recorded_shift: {"index": i, "dx": yards, "health"?: points, "mana"?: points}` is for a trigger that restores a
state a setup cast recorded (Rewind 801294 after Infinite Clone 804492). It needs `setup_in_before`,
`cast_in_before` false, a setup cast at `index` and `gate_timing` `between`, without swings. Each phase starts by
moving the caster `dx` yd along x (`relocate`, 0 < |dx| <= 20), so setup cast `index` is made there; right after it
the caster moves `-dx` back to where the phase started, its health is set to `health` (`set_health`; needs
`caster_health`, whose value the setup cast records, a different value within its maximum) and its mana to `mana`
(`set_power` 0; needs `cast_power`, the mana the setup cast is made at, and no `phase_power`). The before phase
then reads the shifted state without the trigger; the treatment casts the trigger from it. A caster aura that the
trigger must ignore (a stun, a fear, a disorient) is set by `after_setup_auras` at the same index. The scenario uses
existing steps only. Absent, the scenario is unchanged.

Chronomancer (class 22, mentor M-2-21 item T7): Rewind 801294 `rewind_x`, `rewind_health`, `rewind_mana`,
`rewind_speed`, `rewind_slow`, `rewind_stunned`, `rewind_feared` and `rewind_disoriented`.
