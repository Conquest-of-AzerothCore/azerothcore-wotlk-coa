# Timed no-cast control on the caster (`metric_delta` `control_wait`, ADR 1611)

`control_wait` is `true`, on an entry whose before phase does not cast the trigger (`cast_in_before` false) and that
has no `ally_arm` (with one, use `ally_arm` `control_wait`). The uncast before phase waits `wait_ms`, the after
phase's interval from the trigger to its reading, after its phase fixtures (phase auras, `phase_power_in_uncast_before`)
and before its reading. The control then measures what the caster gains or loses over the same time without the
trigger, such as its own regeneration, instead of an assumed baseline.

Refused with `cast_in_before`, `trigger_only_after`, a gate timing other than `between`, `setup_only_after`,
`setup_in_before`, `attack_swings`, a `strike`, `target_casts_before`, `enemy_casts_in_before` or `caster_health`, and
with after-phase-only acts (`setup_wait_ms` with setup casts, `enemy_casts`, `helper_casts`, `target_casts`). At
generation the waits from the control wait to the before reading and from the treatment's trigger to the after reading
are compared; any other option wait after the trigger (`relocate_during_wait`, ...) is refused. The model carries
`control_wait` (the waited ms) and the contract states it.

Named points: `check`, `phase_steps`, `fixtures`, `model`.

Runemaster: Runic Tattoos: Water 803785 (claim 308): mana 1480 in both phases, the tattoo cast in the after phase only,
both phases read 10000 ms later, so the delta holds the cost and the tattoo's regeneration, not the caster's own.
