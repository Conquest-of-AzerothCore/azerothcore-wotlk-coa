# Locked gameobject (`metric_delta` `locked_gameobject`, ADR 1604)

`locked_gameobject` is `{"entry": id, "distance": yards}` for an entry with `trigger_only_after` whose trigger is an
open-lock spell cast at a gameobject. The option summons the locked door or chest `distance` yards (0 to 10) in front
of the caster at the start of the before phase (the harness `summon_gameobject`, then a 500 ms wait) and aims the
treatment cast at it (`target_gameobject` instead of a unit `target`). The metric is `nearby_gameobject_state` with
`fields` `{"entry": id}` (a door: 1 closed, 0 open) or `loot_count` (a chest fills the caster's loot window when it
opens). The uncast control reads the object still locked. Absent, the scenario is unchanged; it cannot be combined
with `locked_item`. The option gives `nearby_gameobject_state` its coverage rows: evidence class `state`,
promised by a tooltip that names a door or says "open ... locked".

Named points: `phase_steps`, `fixtures`.

Tinker: 'Pick Lock' 804154 `pick_lock_door` (Door 150137, lock 84) and `pick_lock_chest` (Large Iron Bound Chest
75297, lock 60), with `skill_line` Lockpicking 633 at 300.
