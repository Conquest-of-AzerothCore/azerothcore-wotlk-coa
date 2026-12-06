# Locked item (`metric_delta` `locked_item`, ADR 1590)

`locked_item` is `{"item": id}` for a `loot_count` entry with `trigger_only_after` whose trigger is an open-lock
spell cast at an item. The option gives the caster the locked container at the start of the before phase (the harness
`add_item`), aims the treatment cast at it (`target_item` instead of a unit `target`) and opens it through the client
open handler (`open_item`) right before each judged read. A still-locked item is refused, so the uncast control reads
0 and an unlocked one fills the loot window. Absent, the scenario is unchanged.

Named points: `phase_steps`, `fixtures`.

Tinker: 'Pick Lock' 804154 `pick_lock` (Eternium Lockbox 5760 with `skill_line` Lockpicking 633 at 300).
