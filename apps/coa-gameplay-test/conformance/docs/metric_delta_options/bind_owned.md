# Bound owned creature (`metric_delta` `bind_owned`, ADR 1576, provisional)

`bind_owned` is `{"entry": id, "as": "owned_<name>"}` with an optional `radius` (yards, default 60, at most 200) and an
optional `summon` (a spell id) with `summon_wait_ms` (default 1500, at most 10000). Right before the first step that
reads or targets the `as` id, it inserts the harness `bind_nearby` step (the caster's nearest living creature of that
entry within the radius gets the id), so the entry can name the creature as `measure_actor` (or `fields.target`) and
read unit metrics on it: `aura`, `aura_stacks` and the other unit reads, which are events on that creature, unlike the
owned-creature readbacks (`owned_aura`, `owned_creature_aura_max_duration_ms`). With `summon`, the caster learns the
spell, its cooldown is reset, it casts it at itself and waits `summon_wait_ms` before the bind, so a creature that the
phases do not summon (a turret) exists at the first read. The id must be read by the entry, hold its phase auras or be the
[`ally_setup_casts`](ally_setup_casts.md) `target` (ADR 1656); the creature must still
be alive at every read (the harness refuses a read on a creature that disappeared). Absent, the scenario is unchanged.

The creature may also hold the entry's `phase_auras` and `after_auras` (ADR 1579, provisional): `on` names the `as` id
and the harness `set_aura` step sets the aura on it, with the listed caster; `by` may also be that `owned_<name>`
id, so the creature is the aura's caster (no `caster` sent), as for an aura it casts on itself (ADR 1581). The creature is then bound before the
before reading at the latest, so a read of an owned-creature stat taken by the caster (`owned_creature_crit_chance`)
finds it in both phases. An aura on an `owned_<name>` id needs a `bind_owned` of that id.

Use it for an aura on a summon: presence before and after a stated duration (with `gate_timing` `start` and
`expiry_wait_ms`), or a stack cap after N+1 applications.

Named point: `fixtures` (the summon and bind steps, and the contract).

Tinker: Haywired State! 707395 `haywired_lasts` (805519 on the Scrapmaw for 6000 ms), Junker 705786 `junker_cap` and
`junker_one` (705787 on the Scrapmaw, 2 stacks after 3 Scrap Shots, 1 after one), Upgrade! 800349 `grenade_lasts`
(706692 on a Sentry Turret summoned by `summon` 500239 for 60000 ms), Gear Grind 504594 `summon_buff_lasts` (505161 on
the Scrapmaw for 8000 ms).
Turret Upgrade Z-15 524979 `z15_crit` (573269 set at 5 stacks on the turret: its crit chance against the dummy rises
by 5 points).
