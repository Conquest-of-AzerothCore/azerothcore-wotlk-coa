# After-trigger casts (`metric_delta` `after_trigger_casts`, ADR 1028)

`after_trigger_casts` is a non-empty list of `{"spell": id, "delay_ms": n}`, each with an optional `target` and an
optional `destination_unit` (`caster` or `dummy`; `target` defaults to the caster). In the treatment phase only, right
after the trigger cast, the caster waits `delay_ms`, its cooldown of `spell` is reset, the spell's `CasterAuraSpell` is
set (a precondition fixture, as for setup casts) and it casts `spell` for real at `target`; with `destination_unit`
the cast sends that unit's current position as its ground target (the harness `destination_unit` of ADR 1028), for a
spell with a destination target. The entry's `wait_ms` follows the last cast. The control phase makes no such cast.
Absent, the scenario is unchanged.

Use it for a claim about a cast made while the trigger's effect runs (a channel, a window), read after the cast.

Per cast (ADR 1161, provisional): `in_before: true` makes the cast in the control phase too (that phase must cast the
trigger: `cast_in_before` true and no `trigger_only_after`), so the two phases differ only by the gate;
`reset_cooldown: false` leaves the spell's cooldown running, so a second cast of the same spell is an attempt that the
cooldown the first one started may refuse. Both default to the behaviour above.

Per cast (ADR 1387, provisional): `relocate_dx` (a nonzero number of yards, at most 20, the bound `run.py`
`validate` puts on a relocate offset) moves the caster along x with the harness `relocate` step after the delay,
before the cast, so a cast can be made from another side of the dummy than the trigger (in front after a trigger from
behind); `set_power` (`{"power": type, "value": n}`) sets the caster's power before the cast, a precondition fixture
for a cast whose cost the trigger's spent power would refuse. Both need `in_before: true`, so the control phase makes
the same cast with the same move and power. After the last cast of each phase one relocate step moves the caster back
by the sum of its moves (at most 20 yd), so both phases cast the trigger from the same place. `set_power` is refused
for a claim about mana, cost or a resource (the `refill_power_after_setup_casts` rule), and `relocate_dx` for a claim
about range, distance, position or movement (its quote, or a distance, movement, speed or root metric). Absent, the
steps and the contract are unchanged.

Named points: `after_trigger_steps` (the casts) and `fixtures` (the caster aura fixtures).

Witch Doctor: Mojo Beam 501117 `potion_in_channel`, `potion_keeps_beam`, `splash_in_channel` and `splash_keeps_beam`
(Potion Toss and Splash Potion cast 1700 ms into the channel: each completes and the Beam still channels).

Witch Doctor (ADR 1161): Overflowing Juju 705844 `next_cut_early` and `next_cut_late` (a Bad Juju after a forced
proc, then a second attempt 4300 and 5500 ms after its cast ends, both phases), A Price To Pay 705948 `stalker_cut`
(a Spirit Glaive after Spirit Eclipse with 5 Spirits, both phases).

Ranger (ADR 1387): Highwayman 707744 `one_attack_left` and `two_attacks_spent` (one or two forced critical Wild
Strikes 501732 from in front of the dummy after the granting strike from behind, `relocate_dx` 3.5 and focus set to
100 before each, in both phases: the haste aura 704545 is still there after one and gone after two, inside its
5000 ms).

Ally target (ADR 1493, provisional): `target: "ally"` casts at the grouped ally, only on an entry with `ally_arm` or
`grouped_ally` (refused otherwise). Venomancer: Parasite 800921 `cooldown_refused` (a recast at the ally 2000 ms after
Parasite: Unburrow, its cooldown left running, is refused with SPELL_FAILED_NOT_READY 67).
`target` may also name a further ally of the entry's `ally_arm` (`ally2` .. `ally16`, within its `allies`; ADR 1581,
provisional): Graftbolts 808008 `graftbolts_cap` casts Med Pack at six allies in turn.

Owned creature target (ADR 1562, provisional): `target_owned_entry` (a creature entry) casts at the caster's own living
creature of that entry (the harness `target_owned_entry` of the player `cast` step), without `target` or
`destination_unit` (both refused with it). Tinker: Beacon Charging 524834 `repair_shot_overcharge` (claim 107): the
trigger builds a Restorative Beacon 801801, Repair Shot 801707 is cast at the beacon (entry 50037) 1600 ms later in
both phases; the beacon's Overcharge heal 560710 on the caster reads 0 before 524834 is learned and 1 after.

Pet casts and the pet window (ADR 1575, provisional): `pet: true` makes the cast a pet cast request (the harness
`cast_charm` step with `pet`, CMSG_PET_CAST_SPELL) at the dummy, so it needs `summoned_pet` or `tamed_pet`, takes
`target: "dummy"` and refuses `destination_unit`, `reset_cooldown`, `relocate_dx`, `set_power` and
`target_owned_entry`; the pet's cooldown is never reset and no caster fixture is set for it. `in_pet_window: true`
(with a `summoned_pet` that has `pet_attack_ms`) moves the cast inside the pet attack window: after the pet is sent at
the dummy its delay counts from the previous step, and the final pet attack wait shrinks by the window delays so the
window keeps its length; the delays must add up to less than `pet_attack_ms`, `in_before` needs
`pet_attack_in_before`, and `relocate_dx` / `set_power` are refused. A caster cast in the window keeps its cooldown
reset and fixtures. Both default to false; absent, the steps and the contract are unchanged. Tinker: Arclight Core
704449 `mark_consumed`, `mark_consumed_control`, `mark_amount` (claim 212): Makeshift Dynamite marks the dummy, the
Scrapmaw is sent at it, and 3000 ms later the pet is asked to cast Missile Swarm 807386; one 524903 hit reads with the
passive, none without.

Charm casts (ADR 1586, provisional): `charm: true` makes the cast a pet cast request from the unit the caster controls
(the harness `cast_charm` step without `pet` or `target`, CMSG_PET_CAST_SPELL, the charmed unit as its own target),
with only `spell`, `delay_ms` and `in_before`; its cooldown is never reset and no caster fixture is set for it.
Tinker: Build: Destructo-Bot 804673 `bot_disorient`, `bot_explodes` (claim 379): 3500 ms after the build starts, the
possessed bot casts Self-Destruct 802176.
