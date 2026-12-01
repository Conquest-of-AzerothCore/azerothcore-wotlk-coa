# After trigger auras (`metric_delta` `after_trigger_auras`, ADR 1407, provisional)

`after_trigger_auras` is a non-empty list of `[spell, stacks, on, by]` (`stacks` from 0, `on` and `by` each `caster`
or `dummy`, a spell names one unit once). Right after the trigger cast of every phase that casts it, before the wait,
the scenario sets each aura with the harness `set_aura` step (the `phase_auras` step). No cast step is involved, so an
aura put on the dummy by the caster deals the caster's periodic damage without a cast of the caster. An aura on or by
the dummy adds the dummy fixture when the scenario has none. Refused with `attack_swings`. Absent, the scenario is
unchanged.

Named points: `after_trigger_steps`, `fixtures` (contract sentence, dummy fixture), `model`.

Reaper: Ghost (claim 204, G-39 note g39-204), "Enter an enhanced stealth mode that does not break on damage dealt or
taken." The talent 705426 makes the Sinister Litany cast grant the Ghost aura 705427 (Effect[0] aura 16 stealth, bp
169; AuraInterruptFlags 0), so the entry casts that trigger with 705426 learned, sets a periodic damage aura of the
Reaper on the dummy by the caster after it, and reads 705427 on the caster after the wait. A control with Underwalk
800797 (AuraInterruptFlags 0x1023807, damage taken bit 0x2) must lose its stealth. Damage taken uses the existing
`after_trigger_strike`. Underwalk cannot be cast in combat (Attributes 0x10000000), so a phase that casts it needs the
earlier phase's combat over (`expire_ms`).
