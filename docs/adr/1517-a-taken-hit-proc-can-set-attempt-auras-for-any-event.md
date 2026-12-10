# ADR 1517 — A taken-hit proc can set attempt auras for any event metric

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-7-A3 / M-7-D item 6 (tool item T6); shared tool change under O-12
- **Extends:** ADR 1279 (`attempt_auras` on a `taken_hit` trigger with `aura_stacks` events)

## Context

- Bloodrider 704964 (claim 131): "Reduces the chance that you will lose your Path of Hellfire stacks from taking damage
  by $s1%". Each qualifying damage event casts Losing Momentum 805746 unless the keep roll succeeds
  (`AscensionXorothContracts.cpp:667`). The rate needs Path of Hellfire 804787 at one stack and no Losing Momentum
  before every strike, and counts the 805746 casts.
- `procs.attempt_auras` accepted a `taken_hit` trigger only with `aura_stacks` events (ADR 1279), so a cast-count
  event could not hold its fixtures.

## Considered options

1. A stack read of 804787 as the event (ADR 1279 shape): the loss is a removal, not a gain, and the stack model
   counts gains above `stack_set`.
2. Accept `attempt_auras` on every `taken_hit` trigger. Chosen: `taken_hit_attempts` already sets them before every
   strike, baseline strikes included; only the guard refused it.

## Decision

- `procs.attempt_auras` accepts a `taken_hit` trigger with any event metric; the fixtures, their shape check and their
  place (before every strike of both arms) are unchanged.

## Consequences

- Lane F5 can write the 131 `procs` entry (striker 41394, 804787 at 1, 805746 at 0, `spell_cast_count` of 805746) and
  prove its rate.
- Entries without `attempt_auras` generate the same scenario; no finished class sets `attempt_auras` on a `taken_hit`
  entry outside `aura_stacks` (it was refused), so finished classes regenerate byte-identical (snapshot suites).
- Test: `test_procs.py` `TakenHitCastEventsTest` (fixtures before every strike of both arms, the cast-count events,
  none without the key) and the updated refusal test.
