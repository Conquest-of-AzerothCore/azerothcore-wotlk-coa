# Owned spawn pickup (`behaviour_metric_delta`, `kind: "owned_spawn_pickup"`, ADR 1356, provisional)

A spawning spell summons an owned creature that hands an effect to the first ally who comes close and is consumed: a
periodic aura on the creature triggers an area search for one ally, which receives the pickup spell. The caster learns
`owner_aura` (the creature's owner check needs it), casts `spawn_spell` at itself and, 50 ms later, the harness places
the caster `caster_yd` and a second player `beyond_yd` from the creature (`relocate` with `around_owner`, at the
creature's height). The relocation adds both combat reaches, so the entry states their sum in `reach_sum` with
`reach_source`; the edge offsets must stay within the harness's 5 yd.

The chain is read from the DBC, never stated: `spawn_spell` must summon `entry` (`SPELL_EFFECT_SUMMON`); the
`periodic_spell` effect with `SPELL_AURA_PERIODIC_TRIGGER_SPELL` gives the period and the trigger spell; the trigger's
`SPELL_EFFECT_TRIGGER_SPELL` effect gives the pickup radius (`SpellRadius.dbc`) and the pickup spell, whose
`SPELL_EFFECT_HEAL_PCT` and `SPELL_AURA_MOD_INCREASE_SPEED` effects and duration are the expected values; the
creature's lifetime is `spawn_spell`'s duration, and the scenario's waits after the spawn must fit inside it.

Control: for three periods plus 200 ms the ally stays `beyond_yd` away; the creature must remain, and the ally gets
neither the pickup aura nor its heal. Treatment: the same ally is placed `inside_yd` from the creature; the creature
count, game time and the pickup aura's remaining duration on the ally are polled every 25 ms for one period plus 200 ms.
The game time is also read just before the inside placement (ADR 1362): a pickup that lands before the first poll is
bracketed from that read. The creature must go exactly once and the aura be on the ally from then on. The 2D distances
(`owned_creature_distance_2d`) and the creature's position are read in the control arm; the inside distance comes from
the ally's position after its placement and the creature's position at the end of the control (the creature must not
move), because the pickup can land before a later distance read. `owner_aura` is read on the caster in both arms.

`measure: "heal"` judges the pickup heal (`spell_heal_total` of the pickup spell from the creature) against the stated
percent of the ally's maximum health, floored, within 1. `measure: "speed"` judges the ally's run speed rate (1 before,
1 plus the stated percent after, within 0.001) and the aura's duration, bracketed by the remaining duration at the
first poll that sees the creature gone and the poll gap before it, against the G-19 band. A broken fixture (no
creature after the placements, no owner aura, a unit off its side of the radius, the creature gone in the control
with nobody picking it up, a polled count that is not one then none) is unmeasured; a pickup beyond the radius or
none inside it alerts.

`ally_grouped: false` leaves the ally out of the caster's group: the mutant, since a script that keeps raid members only
then never hands the pickup over and the treatment alerts.

The evidence metric is `owned_spawn_pickup_consumption` (`METRIC_EVIDENCE` event): every verdict rests on the observed
consumption against the same ally beyond the radius.

Ranger Dream Flower 561005 (creature 454239, periodic 561006 every 300 ms, trigger 561008 with radius index 7 = 2 yd,
pickup 561007: heal 5% and 40% speed for 5000 ms), with Dream Flowers 92117 or Forest Herald 800150 as `owner_aura`.

Fields: `spell`, `name`, `quote`, `measure`, `owner_aura`, `spawn_spell`, `entry`, `periodic_spell`, `inside_yd`,
`beyond_yd`, `caster_yd`, `reach_sum`, `reach_source`, optional `label_suffix` (`pickup_<measure>`), `ally_grouped`
(true).
