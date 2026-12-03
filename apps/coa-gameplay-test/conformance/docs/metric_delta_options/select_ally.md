# Select ally (`metric_delta` `select_ally`, ADR 1526)

`select_ally` is the id of an ally player of the scenario (`ally`, `ally2`, ... from `ally_arm`). Right before every
cast of the entry's `trigger_spell` by the caster, the scenario adds the harness `select` step (caster -> that ally,
`CMSG_SET_SELECTION`), so a spell that reads the caster's selection rather than its explicit target sees the ally
(`SPELL_EFFECT_SUMMON_PLAYER` reads it in `Spell.cpp`). It adds no check: the entry's own metric judges the effect.
Refused for an id that is not an ally fixture, an ally the scenario lacks, an entry without a trigger cast, or attack
swings. Absent, the scenario is unchanged.

Knight of Xoroth: Drag Through Hell 804773 `summon_pending` (M-9-A3).
