# Spawn fuse (`behaviour_metric_delta`, `kind: "spawn_fuse"`, ADR 0602)

A proc that summons a creature which casts a spell a fixed time after it appears ("explode after N sec"). An
encounter timeline (`encounter_start` on the dummy) records every spawn and cast on the map. A forcing fixture raises
`talent`'s roll by 1000% for the scenario and is removed and read gone at the end. Control: `control_casts` casts of
`trigger_spell` at the dummy before `talent` is learned; the timeline must hold no spawn of `entry`. Treatment:
`casts` casts with it learned, then `settle_ms`; the first `fuse_spell` cast by a creature `entry`
(`timeline_first_ms`, `event` `cast`, `source_entry`) minus the first spawn of `entry` is judged against
`expected_ms` in the G-19 band. No spawn is unmeasured; a spawn without its fuse cast, a control spawn or a kept
mutant alerts.

Necromancer: Muck Summoner 806086, Rotlings 50133 casting 500585 after $807640t2 = 5 sec (claim 279.0).

## Owner fuse, talent-less and anchored forms (ADR 1487, provisional)

- `fuse_caster: "owner"` (default `"creature"`): the fuse read drops `source_entry`, for a creature whose detonation
  the owner casts (Venomancer Mushroom 506018: the player casts 504543 at every enemy in range when the Mushroom's
  2000 ms Detonate event fires, AscensionVenomancerSummons.cpp:161-162, 197-205).
- No `talent`: for a trigger that summons the creature itself, the trigger is learned between the arms instead of
  before them, so the control casts are refused (no spawn, no fuse) and no forcing fixture is set (Decay 800910,
  Spore 572869).
- `anchor` (`{"event": "aura_applied"|"cast", "spell": id}`, in place of `fuse_spell`): the judged value is the first
  spawn of `entry` minus the first anchor event on the timeline, for a delay before the spawn ("After 10 sec, drop a
  Mushroom"); the control must hold no anchor event either (Spore 572869: aura 572869 applied, its Effect[2] periodic
  dummy of 10000 ms drops the Mushroom, AscensionVenomancerContracts.cpp:101-106, AscensionVenomancerAuras.cpp:281-288).

Venomancer: Sporelord 804989 (Mushroom 504543 text, `sporelord_fuse`), Decay 800910 `mushroom_fuse`, Spore 572869
`spore_fuse` and `spore_delay`.

## Kill arms (ADR 1496, provisional)

`kill: true` (with a `talent`, one control cast and one treatment cast) is for a creature that a kill spawns: the
control casts `trigger_spell` at its own creature `fuse_control` (12 yd aside of the dummy) and the treatment at the
dummy, each set to 1 health right before the cast, which must kill it (`alive` read 0 after the settle, else
`unmeasured`). A bystander `fuse_bystander` stands 0.5 yd behind the dummy, so a detonation that the owner casts at
enemies in range has an enemy left once the dummy is dead. Absent, the scenario is unchanged.

Venomancer: From Life Comes Death 504855 `kill_fuse` (a kill spawns the Mushroom 506018, which explodes 2000 ms later).
