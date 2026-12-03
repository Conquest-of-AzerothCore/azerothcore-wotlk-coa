# Spawn placement (`behaviour_metric_delta`, `kind: "spawn_placement"`, ADR 1477, provisional)

A cast, a talent or a kill summons owned creatures: how many, where they stand against the target, and whether they
attack it. Every read is an existing harness metric: the cumulative `owned_creature_summon_count` of `entry` around
each cast (the evidence metric, an event), the GUID-sorted live copies' `owned_creature_copy_x` / `_y`, the target's
`position_x` / `_y`, the caster's `distance_2d` to it, `owned_creature_count` with `target` (live copies whose victim
is the target), `view_level`, `alive` and `cast_failure`.

Arms, in this order, each followed by a global cooldown wait:

- `control`: `trigger_spell` cast at the dummy before `talent` is learned; without a `talent` (the trigger itself
  summons) nothing is cast. No `entry` may be summoned.
- `no_xp` (only with `kill` and `no_xp_entry`): `talent` learned, a creature of `no_xp_entry` killed at the class
  level; its `creature_type` must read 8 (critter, which `Player::isHonorOrXPTarget` refuses). No spawn.
- `treatment`: `talent` learned, `trigger_spell` cast at the dummy (`trigger_target: "caster"` casts it at the caster,
  for a spell that summons in front of its caster). After the cast time plus `read_ms` the spawns must lie in
  `copies` (a count, or a `[low, high]` range read from the DBC), every summoned copy must still be alive, and:
  - `radius_spell` / `radius_effect`: each copy within that effect's SpellRadius (2D) of the dummy, with the dummy
    more than the radius plus 3 yd from the caster (refused otherwise), so a spawn at the caster alerts;
  - `victim: true`: every live copy's victim is the dummy.

`kill: true` sets each arm's creature to 1 health before the cast, which must kill it (`alive` 0, else
`unmeasured`). The control and no-experience arms then use their own creatures, 12 yd to either side of the dummy.
The control and treatment creatures' level for the caster (`view_level`, which `getRewardLevelForTarget` returns
outside battlegrounds) must lie above the caster's grey level (Formulas.h `GetGrayLevel`), else `unmeasured`. A low
level creature is no grey contrast here: creature level scaling read a level 1 creature at 56 for a level 60 caster.

Verdicts: a refused cast or a broken fixture is `unmeasured`; a spawn in the control or no-experience arm, a treatment
count outside `copies` (none: "does nothing"; one more: "applies twice"), a dead copy, a copy beyond the radius or a
copy not attacking alerts; otherwise `ok`, with the farthest copy distance (or the count) as the measured value.

Venomancer: Blightfang 680763 (one Mushroom 506018 below a Serpent's Fang target), Decay 800910, Sporelord 804989
(three Mushrooms), From Life Comes Death 504855 (kill and critter arms), each within the 4 yd radius of the Mushroom
spell 680764 effect 0; Fungal Assailant 504344 (one Fungarian 45896 attacking) and Brood Trap 803525 (2 to 6
Spiderlings 999298 attacking, the range of 807611 effect 1).

Fields: `spell`, `name`, `quote`, `trigger_spell`, `entry`, `copies`, `dummy_distance`, `read_ms`, optional
`variant`, `label_suffix` (`placement`), `trigger_target` (`dummy`), `talent`, `learn`, `radius_spell`,
`radius_effect` (0), `victim`, `kill`, `no_xp_entry`, `cast_power`, `weapon_set`, `observe_source`. An unknown field
is refused.

## Caster-centred placement (ADR 1498, provisional)

`centre: "caster"` (default `"dummy"`), with a `radius_spell` and no `kill` or `victim`: the treatment reads the
caster's `position_x` / `_y` instead of the dummy's, and every copy must lie within the radius of the caster. The
trigger may be cast at the caster. The dummy must still stand beyond the radius plus 3 yd (`caster distance`), so a
spawn at the dummy alerts. Venomancer: Mycelial Ring 681056 `ring_mushrooms` (12 Mushrooms 506018 within the 4 yd
of 680764 effect 0 around the caster).
