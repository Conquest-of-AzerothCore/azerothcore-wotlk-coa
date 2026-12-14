# Use gameobject after (`metric_delta` `use_gameobject_after`, ADR 1139)

`use_gameobject_after` is `{"entry": id, "uses": n, "gap_ms": n}` with an optional `destroy_item` and `lead_ms`, for an
entry whose treatment cast creates a gameobject (`trigger_only_after`). After the treatment cast the caster uses its
own object of `entry` `uses` times through the client use handler (the harness `use_gameobject`), the first `lead_ms`
(default `gap_ms`) after the cast, the others `gap_ms` apart; with `destroy_item` each item a use gives is destroyed
`gap_ms` later, so a stack-one item never fills the bags. The module also gives the reads
`owned_gameobject_count` (event) and `gameobject_remaining_ms` (state, promise `lasts?|duration`) their
`coverage.METRIC_EVIDENCE` rows. With `"user": "ally"` (ADR 1174, provisional) the
[`grouped_ally`](grouped_ally.md) uses the caster's object instead (the harness `use_gameobject` with
`owner`) and destroys the items it gets; an [`ally_player`](ally_player.md) entry may use `"user": "ally"` as well
(ADR 1640, provisional), for an ally of another class and power, and so may the first ally of an
[`ally_arm`](ally_arm.md) with at least one ally (Guardian ADR 0012). Absent, the scenario is unchanged.

`nearest: true` (Guardian ADR 0012) adds `nearest` to each `use_gameobject`, so the user picks the owned object of
`entry` nearest to it when the cast creates several (Battle Drums places three drums 9000117). `first: true` runs the
uses right after the treatment cast, ahead of the after-trigger steps of every other option (such as
`after_trigger_casts`), so a buff the object gives is in place before those casts. Both default to false, which
leaves the scenario unchanged.

Named point: `after_trigger_steps`.

Witch Doctor: Mojo Cauldron 807908 `created`, `lasts`, `mojo_item`, `mojo_cast`, `charges_left` and
`charges_spent`; `ally_mojo` and `stranger_mojo` with `user: ally`. Barbarian: Ancestral Keg 804748
`keg_ally_mana` with an `ally_player` mage (class 8, power 0).

`use_item` (`{"item": id, "spell": id}`, ADR 1681, provisional): after the last use of the object (and its
`destroy_item`),
`gap_ms` later, the `user` uses that item with that spell (the harness `use_item` with the user as actor). The item may
not be the `destroy_item`. Stormbringer: Conjure Thunder Ale 808073 `ally_tankard_drink` (the ally
uses the Thunderkeg 807849, then a tankard 2000405 with 808081; aura 808081 on the ally).

Guardian: Battle Drums 803683 `ally_crit`, `ally_haste`, `ally_charges` and `ally_duration` (the `ally_arm` ally
clicks the nearest drum) and `next_five` (the caster clicks first, then deals its six instances of damage).
