# Ghost before the after read (`metric_delta` `ghost_before_after_read`, ADR 1406, provisional)

`ghost_before_after_read` is `true` or absent. In the after phase only, right after the trigger cast and before the
wait, the caster dies (harness `die`, self damage for its whole health) and releases its spirit (harness
`release_spirit`, the native `CMSG_REPOP_REQUEST`, which requires a ghost afterwards), then 1000 ms pass; the after
reading follows the entry's `wait_ms`. The before reading is of the living caster. The repop moves the ghost to a
graveyard, away from every fixture, so the reading must be of the caster itself (`measure_actor` caster, no other
`fields.target`) and the after reading stays the scenario's last step: the option is refused with `attack_swings`, an
expiry read, `forced_chance`, `game_time`, `enemy_casts`, `helper_casts`, `target_casts` or `target_health_after`.
Absent, the scenario is unchanged.

Named points: `after_trigger_steps` (after phase), `fixtures` (contract sentence).

Reaper: Spirit Walker 561082 "Movement speed increased by $561093s1% while dead." (claim 113, G-39 note g39-113): the
caster's `run_speed_rate` alive (before) and as a released ghost (after). The stock ghost speed is in every arm, so the
entry pairs a treatment with a control without Spirit Walker learned and judges their difference, not an absolute.
Whether 561093 is applied by a native trigger on death or by CoA code is not traced.
