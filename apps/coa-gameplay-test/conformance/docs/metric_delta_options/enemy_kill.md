# Enemy kill (`metric_delta` `enemy_kill`, ADR 1648, provisional)

`enemy_kill` is a settle wait in ms (1..10000). The scenario gains a second enemy player (`enemy_helper`, the entry's
`enemy_player_race`, PvP on next to the enemy player). The caster kills `enemy_helper` in the uncast before phase,
before the before reading, and kills the enemy player that many ms after the trigger cast in the after phase. Each
kill removes Honorless Target 2479 from the victim, sets its dodge and parry to 0 (`set_combat_avoidance`), sets it to
1 health, starts the caster's melee and asserts the victim dead within 10000 ms, then stops the melee. Absent, the
scenario is unchanged.

The entry needs `enemy_player_race`, `cast_in_before` false and a plain cast trigger: no `enemy_casts`,
`helper_casts`, `attack_swings`, trigger item, `setup_only_after` or `gate_timing` "start".

Use it for a claim on what a player kill gives the caster, read on a cumulative caster metric: the before reading is
one kill without the trigger, the after reading adds one kill under it. A kill that does not land fails the run on its
assert instead of reading a short value.

Named points: `check`, `phase_steps` (the before kill), `after_trigger_steps` (the settle wait and the after kill) and
`fixtures` (the second enemy, its PvP step and the contract).

Barbarian: Clanlord's Totem 804737 (row 316), `honor_points` 93 then 232.5 (+50% on the second kill).
