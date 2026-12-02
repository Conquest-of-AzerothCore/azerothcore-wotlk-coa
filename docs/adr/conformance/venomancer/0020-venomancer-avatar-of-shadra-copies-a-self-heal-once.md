# 0020. Avatar of Shadra copies a self heal once

- Status: accepted (mentor decision D-21, 2026-12-01; cause in the cycle-5 root-cause study c7, item 3)
- Date: 2026-12-01

## Context

Avatar of Shadra 503856: "Dealing damage or healing with Serpent's Fang, Claw Strike, or Venom Fang on an enemy that
is cursed will deal damage or heal them for an additional $504792s1% of the value" (25%). The c5-B14 pair read the
copied heal 504803 at 0.483 to 0.50 of the Serpent's Fang heal 560202 when the cursed unit healed is the caster; the
damage arm read 0.25.

Cause: the helper 504792 has a `spell_proc` row with ProcFlags 1048575, so a heal of the caster on itself is checked
twice, once as the actor and once as the action target (`Unit.cpp`, proc passes). `Check` case 504792
(`AscensionVenomancerEvents.cpp`) accepted both passes, and `Proc` copied 25% twice; the self heal 504376 was cast
twice as well. This is the mechanism of Venomancer ADR 0009.

## Options

- Refuse the taken pass in `Check`, as Venomancer ADR 0009 did for 560200, 560281 and 706018. Chosen.
- Narrow the `spell_proc` ProcFlags. Rejected: the damage half needs the done flags, and the row serves both halves.

## Decision

- `Check` case 504792 adds `!(event.GetTypeMask() & TAKEN_HIT_PROC_FLAG_MASK)`.

## Consequences

- Regression: `503856 behaviour_metric_delta curse_heal` (a Serpent's Fang heal on the cursed caster: 504803 over
  560202 is 0.25 within 0.02) turns from alert to ok.
- The extra self heal 504376 fires once per qualifying hit.
- Reruns: the 503856 entries `curse_damage` and `curse_self_heal`.
