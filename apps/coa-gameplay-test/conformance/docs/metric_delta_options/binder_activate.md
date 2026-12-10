# Binder activate (`metric_delta` `binder_activate`, ADR 1696, provisional)

`binder_activate` is `{"entry": innkeeper creature, "source": text citing it}` and goes with `teleport_site`, a
self-cast trigger cast in both phases (`cast_in_before: true`) that teleports the caster to its home bind
(SPELL_EFFECT_TELEPORT_UNITS at TARGET_DEST_HOME), and a `position_x` read without fields; anything else is refused.
Right after the teleport site's settle wait the caster summons the innkeeper (harness `summon`, 5 yd along +x). Each
phase starts with a teleport back to the site and a 2000 ms wait; in the after phase only the caster makes the inn
its home (harness `binder_activate`, native `CMSG_BINDER_ACTIVATE`) and waits 1000 ms. The caster is then moved 40 yd
along -x (two `relocate` steps) and its x is read right before the cast. The judged readings are the existing ones:
the old home bind before, the inn after. A reading less than 39 yd from the x read before its cast (a cast that did
not move the caster) alerts. Absent, the scenario is unchanged.

Chronomancer: Temporal Return 583403 `inn_return` (Innkeeper Farley 295 at the Elwynn Forest site of
`scenarios/innkeeper-hearthstone-5671.json`; row 135).
