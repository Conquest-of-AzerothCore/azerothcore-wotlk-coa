# Item cooldown gate (`behaviour_cast_condition`, `kind: "item_cooldown_gate"`, ADR 0492)

A grouped ally holds `item` (a named precondition fixture: the caster creates it and hands it out) and uses it through
the real item-use handler (harness `use_item`): first with no earlier use (accepted, the control), then
`cooldown_ms - margin_ms` after the first use (refused, 67 SPELL_FAILED_NOT_READY) and `cooldown_ms + margin_ms`
after it (accepted). Each attempt reads the ally's `cast_failure` of `item_spell` and its completed `spell_go_count`
(1, 1, 2), judged exactly. With `shared_item`/`shared_spell`, the ally uses that item right after the second accepted
use: refused for a shared cooldown. Create Bone Reliquary 803771 and Create Frozen Reliquary 803777: "Allies may only
use a ... once per minute."

An `item_cooldown_gate` entry's `label_suffix` (ADR 0534) keeps several entries of one item apart, and
`combat_kill_spell` reads the shared potion rule in combat: the ally attacks the dummy, uses `item`, is refused
`shared_item` past the cooldown while still in combat, the caster kills the dummy (set to 1 health) with that spell,
and `shared_item` is refused right after the combat end, still refused just before the cooldown from the combat end
and accepted just after it.

`user: "caster"` with `talent` and `base_cooldown_ms` (ADR 1383, provisional) gates an item cooldown a talent of the
caster shortens ("Reduces the cooldown of Bushcraft Glider by 30 sec."): the caster holds the item (no ally, no
group) and uses it through the real item-use handler. Control, before `talent` is learned: accepted, then refused
`cooldown_ms + margin_ms` after the first use (the base cooldown still runs). `base_cooldown_ms + margin_ms` after the
first use `talent` is learned (a real learn), then the plain gate runs with the shortened `cooldown_ms`: accepted,
refused `cooldown_ms - margin_ms` later, accepted `cooldown_ms + margin_ms` after that use. Labels add the arms
`control_first` and `control_reduced` (`cast_failure` and `spell_go_count`, judged exactly: 0/1, 67/1, then 0/2,
67/2, 0/3). A talent needs the caster as the user and no shared item or combat; a caster user needs a talent. Ranger:
To The Skies! 301365 (item 835211, 803648, 60000 to 30000 ms).
