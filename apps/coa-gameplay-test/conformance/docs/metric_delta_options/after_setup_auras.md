# After setup auras (`metric_delta` `after_setup_auras`, ADR 1391, provisional)

`after_setup_auras` is `{"index": i, "auras": [[spell, stacks, on, by], ...]}`, with `i` a setup cast index from 0,
`stacks` from 1, and `on` and `by` each `caster` or `dummy` (a spell names one unit once). In every phase that makes
the entry's `setup_casts`, right after setup cast `i` (and its `setup_wait_ms`), the scenario sets each aura with the
harness `set_aura` step, the same step as a `phase_auras` entry. On an aura the setup cast applied, the step finds it by
its caster and changes only its stack count (`Aura::SetStackAmount`, which recomputes the effect amounts); the duration
runs on. It adds no check and no read; pair it with `after_setup_stacks` to read the count the next setup cast leaves.

Use it for a stack cap that no real feed reaches inside the aura's window: the fixture sets the aura one or two stacks
below the cap after the cast that applies it, and real hits carry it to the cap and past it. The stacking itself must be
proven through the real route by another entry. Needs `setup_casts` (at least `i + 1`) and no `attack_swings`. Absent,
the scenario is unchanged.

Named points: `setup_cast_steps` (at index `i`), `fixtures` (contract sentence), `model`.

Ranger: Outmaneuver 557325 `stack_cap` (the mark set to 19 stacks after the Outmaneuver cast, then two landed Wild
Strikes read 20, not 21; the stacking route is `stack_per_hit` and `stack_per_hit_three`).
