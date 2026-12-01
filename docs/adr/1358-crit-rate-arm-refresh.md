# 1358. crit_rate arm `refresh`: remove an arm's auras before setting them for every cast

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: G-21 point 6; Ranger fix note N13 (Brutal Shot, claim 139); extends ADR 0173; the `taken_hit` arm `refresh`
  is the precedent

## Context

The harness `set_aura` action (`CoAGameplayTest.cpp`, action `set_aura`) gives an aura with no duration a 60000 ms
maximum duration when it creates it, and on an aura that already exists only sets the stack count. `crit_rate` sets the
arm's auras before every cast, so an aura with `DurationIndex` 0 expires 60 s after its first application and is
absent for one cast per cycle. Brutal Shot 570014 ("While Skirmish is active this ability is guaranteed to critically
strike", Skirmish 802039 has no duration) read 264 of 281 and 271 of 286 critical hits in the treatment arm, one
non-critical cast in every 17th cycle at the 3.6 s cadence, while the server's chance was above 100 whenever Skirmish
was present (fix note N13).

## Decision

- `crit_rate` arms take an opt-in boolean `refresh` (default false). It needs the arm's `auras`. When true, the arm
  removes each of its auras (`set_aura` with `stacks` 0) right before setting them for every cast, so each cast starts
  a fresh 60 s. The scenario contract states it.
- Other kinds refuse the field as an unknown arm field. Without it, the generated steps and the contract are
  unchanged and the finished classes regenerate byte-identical.
- The harness is not changed.

## Consequences

- Claim 139 is re-proved with the held entry plus `"refresh": true` on its treatment arm.
- Any other `crit_rate` entry that sets an aura without a duration over more than 60 s of casts can take the option.
- Tests: `test_crit_rate_refresh.py` (the removal precedes each set and each cast, the unchanged shape without the
  field, the refusals).
