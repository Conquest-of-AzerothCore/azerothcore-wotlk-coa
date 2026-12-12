# 0011. Pyromancer Death From Above ground damage ends with Soar

- Status: accepted
- Date: 2026-12-07
- Mentor approval: M-2b-3 (lot D2 fix note 04, claim 80)

## Context

Death From Above 520402 reads "Root enemies in a line for `$520385d` and then soar forward in a blaze of glory, dealing
... Fire damage every `$520404T2` sec to enemies beneath you for `$520404d`" (10 s). Spell.dbc: 520404 "Soar" lasts
10 s (DurationIndex 1) and triggers 520403 every 500 ms (aura 23); 520403 is a persistent area (effect 27, periodic
damage every 1000 ms) with its own 10 s. Read literally, 20 areas are dropped and the last ends 20 s after the cast.
No class code handled 520402, 520403 or 520404. Lot D2 measured 21-23 damage events on one stationary enemy in 22 s.

Live (mentor's parse, one caster, 10 casts, 1447 ticks): each target is ticked every 1.0 s, at most 11 times, and no
tick comes later than 11.96 s after the cast. Soar 520404 is applied 0.44-0.49 s after the cast and removed 1.57-2.40 s
after it: live ends Soar at landing, each area then keeps its 10 s. Here the flight is not implemented (#14407,
#1133), so Soar runs its full 10 s and keeps dropping areas at the caster's feet.

## Options

- Implement the flight: out of scope, and no DBC field gives its length; a literal would be invented.
- Shorten Soar or the areas by a literal: invented numbers.
- Bound the damage window by Soar's own DBC duration: when Soar expires, the caster's 520403 areas are removed.

## Decision

The third option. `pyromancer_scaling` (`AscensionPyromancerContracts.cpp`) listens to `UNITHOOK_ON_AURA_REMOVE`: when
the caster's own Soar (`DeathFromAboveSoar`, 520404) is removed by expiry, `Unit::RemoveDynObject` removes its
Death From Above areas (`DeathFromAboveGround`, 520403), as the stock Power Circle 45042 removes its area when its
aura ends. No area of a cast outlives Soar's 10 s, so the damage window matches the text and live's maximum (11 ticks,
none after 12 s). Only expiry triggers it: a Soar that ends early leaves each area its own 10 s, which is live's
mechanism at landing; a future flight that removes Soar at landing keeps that behaviour.

This rule is revisited by a new ADR when the flight is implemented (#14407).

Regression: `scenarios/pyromancer-death-from-above-ground-duration.json`, level 60, one cast on a stationary dummy:
Soar still runs at 3 s, the root 520385 lands (claim 79), ticks come 1 s apart, no 520403 area is left at 12 s, 9 to 11
ticks in all and none after 12 s.

## Consequences

- Claim 80 is judged against a 10 s window (9 to 11 ticks).
- The text's period (`$520404T2`, 0.5 s) differs from the area's 1.0 s amplitude and from live: a text-align item for
  the class end, not a server change.
- Not changed here: the flight, the 520808 hit of Soar's third effect.
- No engine file and no other class.
