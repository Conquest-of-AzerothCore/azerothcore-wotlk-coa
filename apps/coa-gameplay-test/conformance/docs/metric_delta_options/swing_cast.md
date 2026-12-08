# Next-swing cast on swing phases (`metric_delta` `swing_cast`, ADR 1636, provisional)

`swing_cast` is a spell id that carries `SPELL_ATTR0_ON_NEXT_SWING_NO_DAMAGE` (Attributes 0x4). In each
`attack_swings` phase it replaces the single attack with one block per swing: the spell is cast at the dummy (its
power set to `cast_power` when the entry states one, else its flat cost paid; cooldown reset; global cooldown wait, the
steps of the `hit_ratio` form, ADR 1634), then the caster attacks the dummy for half the class file's swing interval,
stops, and waits out the rest of the interval before the next block. The queued spell strikes on the first swing and
that swing resets the swing timer, so no natural swing lands inside the window: a reading of the main-hand
`melee_attack_count` over the window counts only what the queued strike adds (extra attacks), and a `power` reading
sees its cost and refunds.

After the last swing of each phase the spell's `spell_damage_count` on the dummy is read. A phase that did not land
exactly one hit per swing, or a missing read, voids the trial (`unmeasured`). The entry must set `attack_swings`, name
the spell in `learn` and set `void_on_cast_failure`, so a refused cast is unmeasured too. Refused with a peaceful gate
cast (the reversed phase order). Absent, the scenario is unchanged.

Named points: `check`, `class_file` (the attribute check), `swing_steps` (new: the swing blocks that replace the phase's
attack; at most one option may state it), `fixtures` (the contract), `model` and `verdict` (the hit guard).

Barbarian: Rancor 704876 `extra_attacks` (one Brutal Swing 501001 per phase: main-hand melee attacks 0 without
Rancor, 2 with it); Relentless 300505 `brutal_swing_crit_refund` (Energy 50 before the swing, forced crit: 5 without,
15 with) and its non-critical contrast `brutal_swing_no_crit`.
