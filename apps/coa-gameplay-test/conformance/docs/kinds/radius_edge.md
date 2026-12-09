# Radius edges (`behaviour_metric_delta`, `kind: "radius_edge"`, ADR 0592)

Three dummies stand on one line from the caster: the primary 3 yd out, one `margin_yd` (0.5) inside and one
`margin_yd` beyond the stated `radius` plus the dummy's combat reach `dummy_reach` (the engine's area test,
`WorldObject::IsWithinDist3d`, adds the target's object size). Each dummy's combat reach, height and distance to the
primary are read first; a layout that does not bracket the edge with the read values is unmeasured.

The control arm casts `cast_spell` at the primary `repeats` times (after `setup_casts` at the caster) before
`gate_spell` is learned; the treatment arm repeats the casts after it. `hit_spell` hits per dummy are read after each
arm (`spell_damage_count`, from `caster_entry` when given). Verdict: the treatment strikes the inside dummy and never
the outside one, the control strikes none; a treatment that never strikes the primary is unmeasured.

With `corpse` (`entry`, `health`, `kill_spell`, `reach`) the primary is that creature, killed by a real `kill_spell`
cast before the arms; the edge adds its object size as well (a script search with `IsWithinDistInMap`). `cast_at:
caster` casts a self-targeted spell. A `gate_spell` equal to `cast_spell` is learned only between the arms.

With `leeway: true` (ADR 1190) the edge adds the player caster's area leeway, computed from the engine rule: 2.66 yd
(`LEEWAY_BONUS_RANGE`) when the caster's run speed rate times 7.0 exceeds 4.97 (`LEEWAY_MIN_MOVE_SPEED`), else 0
(`Spell.cpp:1388-1394`, `Object.cpp:1787-1808`). Generation refuses it unless the caster is the player (no
`caster_entry`) and an effect of `cast_spell` has TargetA or TargetB 15, 20 or 56; the dummies stand on the edge at
the base rate 1, the caster's `run_speed_rate` is read with the geometry and the judge recomputes the leeway from it.
Run mode is required by construction (no movement step; the harness sets no walking flag), and the verdict says so.

With `caster_auras` (a list of distinct spell ids, ADR 1627) each aura is set on the caster (one stack) right before
every cast of `cast_spell` in both arms, a named precondition fixture of the cast: a form a spell needs (Runeshroud
500288 for Whisperwind 807823) stays on through both arms, where a `setup_casts` toggle would switch it off again in
the treatment arm. Without the key the scenario is unchanged.

Fields: `gate_spell`, `cast_spell`, `hit_spell`, `radius`, `dummy_reach`, `reach_source`, optional `caster_entry`,
`learn`, `setup_casts`, `power` (set before each cast), `repeats` (3), `settle_ms` (1500), `margin_yd` (0.5),
`cast_at`, `corpse`, `primary_yd` (3), `center_reach`, `hit_metric` (`spell_damage_count` or `aura`), `leeway`
(false), `caster_auras` ([]).
