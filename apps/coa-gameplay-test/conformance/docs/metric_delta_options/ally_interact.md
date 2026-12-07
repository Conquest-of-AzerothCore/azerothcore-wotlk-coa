# Ally interact (`metric_delta` `ally_interact`, ADR 1220, provisional)

`ally_interact` makes the grouped `ally` (from `ally_arm`) interact with a creature the trigger leaves behind, through
the harness `gossip_hello` with `entry`, 1500 ms after each trigger cast. The entry measures the ally
(`measure_actor: "ally"`), casts the trigger at the caster and has no setup casts or swings. Place the ally inside
the interaction distance of the creature with `ally_offsets`, so the step does not walk it (calibration read rb7,
2026-11-22: 3 yd, no walk). Two forms:

- `{"entry": N, "bearing"?: degrees, "bearing_tolerance"?: degrees}` (blink): `cast_in_before: false` and the ally's
  `position_x` without fields. The after phase interacts once; the judged readings become the ally's 2D displacement
  from right before the interaction (right before the reading in the uncast before phase) to the reading, the
  evidence metric `displacement_2d` of the `displacement` option. A `bearing` also judges the direction from the
  ally's facing at its start, as `displacement` does.
- `{"entry": N, "lockout_aura": A, "return_yd": d}` (lockout): `cast_in_before: true`, a `cast_power`, and the ally's
  `aura_apply_count` of `A`. The before phase first casts the trigger and interacts; the caster and the ally are then
  moved back `d` yd along x (relocate steps of at most 20 yd), so each new creature stands where the ally is. The
  before phase's trigger and try come 0.9 x the DBC duration of `A` after the first try (refused), the after phase's
  1.1 x after it (accepted). The builder sets the first wait and refuses an `expire_ms` that misplaces the accepted
  try, naming the one that fits.
- `{"entry": N, "aura": A}` (aura read, ADR 1516): `cast_in_before: true` and the ally's `aura` or `aura_apply_count`
  of `A`. The before phase is the ungrouped control: the ally leaves the caster's group (`leave_group`), the caster
  casts the trigger and the ally interacts; the after phase groups the ally again (`group`) and repeats. Each
  interaction waits the trigger's DBC cast time plus 1500 ms after the cast. The aura form may read a state of the
  ally instead (ADR 1591, provisional): `run_speed_rate` without fields, for an aura `A` whose effect is that state.
  It may also read the ally's `power` with `{"power": index}` (ADR 1601, provisional): the entry sets
  `disable_regeneration` and `ally_arm` `ally_power` `[[index, 0]]`, so the power is 0 ahead of each trigger and holds
  only what the interaction restores; pair it with `ratio_to_metric` `max_power` of the same index for a percent of
  the maximum. `ally_arm` `ally_class` picks a CoA class whose maximum of that power is above 0.

- `{"entry": N, "vehicle": true}` (vehicle, ADR 1585, provisional): the aura form's ungrouped control and grouped
  treatment, reading the ally's `vehicle_base_entry` without fields (the entry of the vehicle it rides, 0 on foot;
  evidence class `state`, promised by "enter", "vehicle" or "ride"). It may instead read a packet the server sent the
  ally's session (ADR 1597, provisional): `server_packets` with `{"opcode"}` (the cumulative count) or
  `server_packet_u32` with `{"opcode", "offset"}` (a field of the last one, -1 when none came), such as the
  SMSG_PET_SPELLS action bar a seated passenger receives. With `"strike_seated": true` (ADR 1601, provisional) the
  `ally_arm` `ally_strikes` land 1500 ms after each interaction instead of before it, so the after phase strikes the
  seated ally and the ungrouped control strikes it on foot; the entry then reads the ally's `health` without fields.

- Repeats (ADR 1561, provisional): the aura form takes `"interactions": n` (2 to 5). In each phase, after the first
  interaction, each repeat waits 1500 ms, removes `A` from the ally and interacts again, so an accepted repeat would
  apply `A` again; read `aura_apply_count` for a single-use claim. `expire_ms` must be at least the trigger's DBC
  duration, so the control phase's creature is gone before the after phase (the harness picks the nearest creature of
  the entry); a shorter one is refused.

The scenario timeout is recomputed with the added waits. Absent, the scenario is unchanged.

Sun Cleric: Sun Gate 802161 `ally_blink` (ledger row 327, claim 2: the ally blinks 25 yd forward) and
`ally_lockout` (row 328: "Allies can only use Sun Gate every $802148d", refused at 81 s, accepted at 99 s).

Knight of Xoroth: Dreadsteed Portal 804774 (claim 340, "Allies can interact with the portal to mount a Dreadsteed"):
the portal 50268 casts 23161 on a grouped interacting player (`AscensionXorothSummons.cpp:175-183`). An exploratory
read of a draft entry (lot T6, 2026-12-03) gave 0 ungrouped and 1 grouped; the entry and its proof are lot M4's.

Tinker (ADR 1561): Battery Recharge Station 805308 `interact_once` (claim 390, "allies can interact with once"): two
interactions per phase with the station 506051, Charged Battery 570716 removed before the second; 0 applications
ungrouped, 1 grouped, in both runs.

Tinker (ADR 1585): Battle Turret X-13 504680 `ally_enters` (claim 66, "Allies can enter the turret"): the ally
interacts with 457772 (VehicleId 116); `vehicle_base_entry` 0 ungrouped, 457772 grouped, in both runs.

Tinker (ADR 1597): Battle Turret X-13 504680 `turret_abilities_sent` and `turret_ability_1` to `turret_ability_4`
(claim 66, "giving them access to unique abilities"): the seated ally receives one SMSG_PET_SPELLS (377), whose slots
1 to 4 hold 503600, 503604, 503606 and 503602 (creature_template_spell of 457772); none ungrouped, in both runs.

Tinker (ADR 1591): Charged Battery 570716 `battery_speed`, `battery_held`, `battery_gone` (claim 395, "Movement speed
increased by $s1% for $d."): the ally's `run_speed_rate` reads 1.0 ungrouped and, grouped, 1.3 at 3000 ms and 11000 ms
after the interaction, then 1.1 at 13500 ms (570716 gone, the station's Depleting Battery 560774 back), in both runs.

Tinker (ADR 1601): Battery Recharge Station 805308 `battery_mana`, `battery_rage`, `battery_energy`, `battery_runic`,
`battery_focus` (claim 391, "and mana, and $570715s2% maximum Rage, Energy, Focus, and Runic Power"): the ally's power
over its maximum reads 0 ungrouped and, grouped, 0.149981 (385 of 2567 mana, Witch Doctor 13) and 0.5 for Rage, Energy,
Runic Power (Witch Doctor 13) and Focus (Ranger 21), in both runs.
