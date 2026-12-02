# 0009. Self-heal procs roll their chance once

- Status: accepted (cause established in the cycle-4 root-cause study, fix approved under mentor decision D-11,
  2026-11-30)
- Date: 2026-11-30

## Context

Three Venomancer auras roll a chance on a heal:

- Vizier Form 800912: "causing your periodic healing to have a $560281h% chance to grant allies Replenishment." (20%)
- Cycle of Rebirth 560200: "Effective periodic healing with Shadra's Balm now has a $h% chance" (10%)
- Serpent Lord's Ritual 706018: "Direct healing done now has a $h% chance to grant you 5 sec of Serpent Lord's
  Amulet." (5%)

The B8 `flat_chance_rate` entries (`replenish_rate`, `cycle_rate`, `ritual_rate`) heal the caster itself and read
40.07%, 19.99% and 9.40%. The ally-heal entry `rate_ritual_ally` reads 4.88% for 706018.

Cause: the `spell_proc` rows of 560200, 560281 and 706018 hold every DONE and TAKEN proc flag. A heal raises one proc
event; `Unit::TriggerAurasProcOnEvent` collects the actor's auras with the actor mask and then the action target's
auras with the target mask. On a self heal both are the caster, so each aura passes `Check` twice before either proc
runs, and the class `State(player).event` guard does not stop the second pass. `Check` rolls `Chance()` in both
passes. An ally heal puts the aura holder only in the actor pass, so it rolls once.

The class already guards the same double for 680768, 706016 and 706938 with
`!(event.GetTypeMask() & TAKEN_HIT_PROC_FLAG_MASK)`.

## Options

- Add the same guard to the cases of 560200, 560281 and 706018 in `AscensionVenomancerEvents.cpp`. Chosen: it is the
  class's existing pattern and stays in the three reported ids.
- Drop the TAKEN flags from the three `spell_proc` rows. Rejected: the same rows serve the received-damage cases of the
  aura script.
- One guard before the own-actor switch for every id. Not taken here: other ids share the cause but were not reported;
  that wider change is a mentor call.

## Decision

The `Check` cases of 560200, 560281 and 706018 require the event to carry no TAKEN proc flag, so a self heal rolls
only in the actor pass.

## Consequences

Each heal rolls the stated chance once, for the caster and for an ally. Regression: the class file entries
`800912 replenish_rate`, `560200 cycle_rate` and `706018 ritual_rate` (self heals) must read 20%, 10% and 5%, and
`706018 rate_ritual_ally` (an ally heal) stays at 5%.

Observations, same cause, unchanged: 503856, 705993, 706035, 806449, 805884, 706021, 504792 and any damage case when
the caster damages itself still pass `Check` twice on a self event.
