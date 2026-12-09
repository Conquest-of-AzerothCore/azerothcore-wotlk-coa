# Aura tick periods (`behaviour_metric_delta`, `kind: "aura_tick_period"`, ADR 1473, provisional)

The period of an aura's ticks where the tooltip names another spell's amplitude (`$502946t3`, the `$t1` of a pulled
`@s:705985:0@` tooltip) or a passive's own (`$T2`), which the value scenario leaves unmeasurable. The ticks are read as
events stamped in game time, so the proof is behaviour (an EVENT metric), not the aura's stored amplitude.

The stated period is DBC `EffectAmplitude` of `amplitude: [spell, effect]`; it is never typed by hand and an effect
without one is refused. `trigger_spell` is learned with `learn` and cast at `trigger_target` (`dummy`, default, or
`caster`) after the precondition `fixtures` (`[[spell, "caster" | "dummy"]]`, set by `set_aura`), the control read and
the optional real `setup_casts` (the `hit_period` shape: a form cast, for one). A flat cost (no base-mana percentage,
no per-level part) of a caster setup cast or of the trigger is set right before that cast, as `metric_delta` does; a
percentage cost keeps the full pool. The trigger's cost is set after the setup casts, so a form change cannot zero it.
Without `trigger_spell` the setup casts are the cause (the dummy striking the caster, for a taken-hit proc) and the
start stamp follows them; `caster_health` sets the caster's health and maximum first. `force_crit` (`melee` | `spell` |
`ranged`) sets that forced crit rating on the player.

`stream` picks the counted events of `event_spell`, read by the caster:

| `stream` | Metric | Filter |
|---|---|---|
| `spell_damage` | `spell_damage_count` | `on`: the unit hit |
| `spell_heal` | `spell_heal_count` | `on`: the unit healed |
| `spell_energize` | `spell_energize_count` | `on`: the unit energized; optional `power` |
| `cooldown_modify` | `spell_cooldown_modify_count` | the caster's own `SMSG_MODIFY_COOLDOWN` packets (no `on`) |
| `aura_apply` | `aura_apply_count` | `on`: the unit given the aura (the read's actor); new or refreshed (ADR 1620) |

`aura_apply` reads a periodic trigger of an aura that raises none of the other events, such as an absorb shield:
Granite Shield 806996 gains 520822 every 20 s while Runic Tattoos: Earth 801094 is active; its control arm casts
Runic Tattoos: Air 802630 instead and reads no application.

From the cast, the game time and the count are read every `poll_ms` (default 1) of wait to `window_ms`; the poll
spacing (`poll_ms` + 9 ms step) must stay below the G-19 band, and the window must hold `events` periods plus the band.
The trigger's `cast_failure` is read last.

Judge: a missing read or a failed trigger is `unmeasured`. With `events` 3 or more (default 3) the `cast_period` judge
takes (last - first) / (n - 1) between bracketing polls against the period +- the G-19 band; a first event inside the
first poll is anchored at the start stamp (a passive ticks out of phase with the trigger). With `events: 2` (an aura
that ticks twice, Shadra's Prayer) the one gap between the two events is bracketed instead. An event before the trigger,
two events between two polls (a doubled application) or a period 10% off alerts; fewer events than needed is
`unmeasured`. `control: true` makes the entry a control arm (the same scenario without the talent): any event alerts,
none is `ok` once the polls reach `events` periods of game time.

`quote_spell` (absent by default) takes the quote from that spell's tooltip, allowed only for a tooltip the entry spell's
tooltip pulls (`@s:<id>:`): Wicked Barbs 504402 quotes `every $t1 sec` from Wicked Poison 705985.

Venomancer: Wicked Barbs 504402 and Wicked Poison 705982 (705985, 1500 ms), Slimy 705998 and Slimy Stingers 706001
(Beetle Slime 704347, 2000 ms), Mycelial Ring 805238 (681291, 1000 ms), Ambush Predator 800878 (its Effect[1],
1000 ms, Burrow cooldown cuts), Ritual Healing 681047 (Shadra's Prayer 502946 Effect[2], 8999 ms, 800874 energizes).

Fixture stacks and dummy distance (ADR 1572, provisional): a `fixtures` item may be `[aura, unit, stacks]` (stacks at
least 1; `[aura, unit]` keeps one stack), and `dummy_distance` (over 0, at most 40 yd) places the dummy farther than
the default 3 yd. Tinker: Living Flame 504521 `tick_spacing` (claim 68) sets Scrap 801816 at 100 before the Mechsuit
801384 (the suit ejects at 0 Scrap) and throws Makeshift Dynamite 572888 at a dummy 20 yd away.
