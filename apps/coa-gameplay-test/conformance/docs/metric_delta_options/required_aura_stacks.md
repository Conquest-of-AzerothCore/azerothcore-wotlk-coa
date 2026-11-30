# Required aura stacks (`metric_delta` `required_aura_stacks`, ADR 1138)

`required_aura_stacks` is `{"spell": id, "stacks": n}`, the CasterAuraSpell of the trigger or of a setup cast. The
precondition fixture the scenario sets before that cast (`set_aura`, one stack by default) is set to `n` stacks, for a
cast whose effect scales with the stacks it consumes. Absent, the scenario is unchanged.

Named point: `fixtures`.

Witch Doctor: Frenzied Spirits 560748 `heal_three` (three Spirits 561136 consumed) and `heal_one` (one).

Without the option, the automatic step before the trigger cast keeps a stack count that the entry's `phase_auras` or
`after_auras` set on the caster for the same CasterAuraSpell (a positive count set since the last cast step; ADR 1361).
Otherwise it sets one stack.
The observed cast of each `hit_ratio` and `crit_rate` trial reads the arm auras the same way (ADR 1361): an arm aura
of the CasterAuraSpell at a positive count is the count of the cast.
