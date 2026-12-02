# Spawn front (`behaviour_metric_delta`, `kind: "spawn_front"`, ADR 1488, provisional)

A cast at the caster summons one creature "in front of you" whose owner GUID is empty (a summoner-only TempSummon), so
the owned-creature reads of `spawn_placement` refuse it. Every read is an existing harness metric or step:

- control: before the cast, `nearby_creature_count` of `entry` (live, within 60 yd) reads 0;
- the caster's `position_x`, `position_y` and facing `position_o` are read, `trigger_spell` is cast at the caster
  (power `cast_power`, cooldown reset, its CasterAuraSpell set first as for any cast), and after `read_ms` (at
  least a global cooldown) `nearby_creature_count` must read exactly 1;
- the caster is moved onto the creature (`relocate_to_creature`, radius 20 yd) and reads its position again.

The judge computes the creature's distance from the casting spot and its bearing from the facing. Front is a bearing
under 90 degrees (the front half) at `min_distance` yd or more: a creature at the caster's feet, beside or behind it
alerts, a creature in the control or a second creature alerts, none after the cast is `unmeasured`. The measured
value is the absolute bearing; the detail holds the distance. The evidence metric is `spawn_front_bearing`, an event
row of the kind.

Venomancer: Brood Trap 803525, the egg 52121 at `GetNearPosition(2, 0)` (AscensionVenomancerSummons.cpp:58).

Fields: `spell`, `name`, `quote`, `trigger_spell`, `entry`, `min_distance`, `read_ms`, optional `variant`,
`label_suffix` (`front`), `cast_power`, `observe_source`. An unknown field is refused.
