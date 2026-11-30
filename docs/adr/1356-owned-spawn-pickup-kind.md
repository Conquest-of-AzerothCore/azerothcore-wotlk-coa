# 1356. owned_spawn_pickup kind: an owned creature consumed by an ally inside its pickup radius

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: G-16, G-19, G-21; mentor M-r3-10 and M-r6-9 (D5); contributor-owned kind module (ADR 0581)

## Context

Ranger Dream Flowers 92117 and Forest Herald 800150 spawn a green Dream Flower (561005, creature 454239) that heals an
ally who "runs over" it and speeds them up (claims 6, 7, 289 and 290 of the Ranger ledger). No kind placed an ally
against an owned creature that is consumed on contact: `summon_edge` reads a field that stays.

The server path (`AscensionRangerFlowers.cpp`): the flower casts its periodic 561006 (aura 23, amplitude 300 ms) whose
trigger 561008 (`TARGET_UNIT_SRC_AREA_ALLY`, `EffectRadiusIndex[0]` 7) is bound to
`spell_ascension_ranger_flower_pickup` (`rev_20260914_10_ranger_green_flowers.sql:18`). Its `SelectAlly` keeps the
nearest living, assistable raid member in line of sight, and that unit receives 561007 (heal 5% of maximum health,
40% run speed for 5000 ms, and an instakill on the flower itself). `FlowerOwner` despawns the flower every 500 ms
unless its Ranger owner holds 92117 or 800150. `GetOwnedCreature` matches the flower through the owner GUID that
`IsSummonedBy` sets, so the harness needs no change.

## Decision

- A kind module `owned_spawn_pickup` (opt-in: only entries of this kind use it). Every number comes from the DBC:
  the pickup radius from 561008's radius index 7 in `SpellRadius.dbc` (2 yd), the period from 561006 (300 ms), the
  flower's lifetime from 561005 (`DurationIndex` 1, 10000 ms, before the script's `SPELLMOD_DURATION`; the scenario's
  waits after the spawn must fit inside it), the heal, speed and duration from 561007. Generation refuses a chain
  that does not hold.
- Arms on the script's own filter: one ally player grouped with the caster, placed beyond the radius for three
  periods (the flower stays, the ally gets nothing), then the same ally inside it (the flower is consumed within one
  period and the ally holds 561007). The caster stands beyond the radius in both arms and its owner aura is read in
  both.
- `measure: heal` judges the heal against the stated percent of the ally's read maximum health; `measure: speed`
  judges the run speed rate and the aura's duration, bracketed by game-time polls of the flower count.
- The inside distance is taken from the ally's position after its placement and the flower's position read at the
  end of the control: a distance read after the inside placement can fall after the pickup and fail the run (run
  20261127-183156: both Forest Herald scenarios failed there).
- The evidence metric `owned_spawn_pickup_consumption` is registered as `event` in the kind's `METRIC_EVIDENCE`; the
  geometry reads (`owned_creature_distance_2d`, positions) are not evidence metrics.
- `ally_grouped: false` is the mutant: the ally left out of the group is filtered by the script.

## Consequences

- Run 20261127-183428 (temporary class-file entries; server 16d5a285db8b+, scenarios and verdicts in the tool lane's
  plan folder `tool4/d5`): with 92117 and with 800150 the ally beyond the radius got nothing and the flower stayed;
  placed 1 yd from it, the ally consumed it in (259, 296] ms; heal 112 against 5% of 2246 (ok); run speed 1.0 to 1.4
  (ok) and an aura of 4985 to 5022 ms and 4975 to 5012 ms against 5000 ms (ok). The ungrouped mutant reads `alert`
  ("not consumed within 21 polls").
- The spawn on a critical strike (claim 4), the once-per-second limit (5), the Forest Herald chance (288), Highlander
  (248, 249) and Petalkeeper's red flower (72-77) are not covered by this kind.
- No existing scenario changes; the finished classes regenerate byte-identical.
- Tests: `kinds/test_owned_spawn_pickup.py`.
