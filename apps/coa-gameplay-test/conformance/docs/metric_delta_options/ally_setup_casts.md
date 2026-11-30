# Ally setup casts (`metric_delta` `ally_setup_casts`, ADR 1409, provisional)

`ally_setup_casts` is `{"spells": [spell, ...], "learn"?: [spell, ...], "settle_ms"?: ms from 0}` (`settle_ms` default
2000). The scenario adds a grouped ally player of the caster's own class (`ally`, at the shared spawn) that learns
`learn` and the spells. In the after phase
only, before the trigger, the ally casts each spell at itself for real (cooldown reset, its power cost paid by a
fixture), waits `settle_ms` and asserts its own `spell_go_count` of that spell (a cast that did not go fails the run).
The before phase has no ally cast. Refused with `attack_swings`, `ally_arm` or `ally_player`. Absent, the scenario is
unchanged.

Named points: `phase_steps` (after phase), `fixtures` (ally, group, learn, power, contract sentence), `model`.

Reaper: Gravesite 572213 "This effect is still active while in another Reaper's Gravesite." (claim 143, G-39 note
g39-143): the ally casts Endbringer 803839 (whose cast marks its Gravesite under Gravesite 572213's tooltip, so the ally
learns 572213 through `learn`) while the caster stands in it; the caster's reading is the effect with and without the
ally's Gravesite. Which spell carries "the effect" and whether the server ties it to the area's owner are the entry's
questions; the second is the claim under test.
