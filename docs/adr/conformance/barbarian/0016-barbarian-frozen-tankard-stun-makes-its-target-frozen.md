# 0016. Frozen Tankard's stun makes its target Frozen

- Status: accepted
- Date: 2026-12-07
- Mentor decision M-10-1, fix note F-bb-16 (no owner question)

## Context

Frozen Tankard `807809`: "Throw one of your extra tankards at an enemy, dealing `${$m2+0}` Frost damage and stunning
them for `$800280d`. Stunned enemies are considered Frozen." The stun `800280` (aura text "Stunned and Frozen.") has
Effect[0] aura 12 `SPELL_AURA_MOD_STUN` (DurationIndex 35 = 4000 ms) and an Effect[1] dummy aura with EffectMechanic
13 that nothing reads. It is Physical (SchoolMask 1), and `SpellInfo::LoadAuraState` gives `AURA_STATE_FROZEN` only
to a Frost stun or root, so the stunned target never had the Frozen state. Lot B3-1 read it through Icebound Ancestry
`705216` (all armor of a Frozen target ignored): ratio 0.9993 and 1.0001 with the stun, 2.005 with Ice Lock `22856`.
Live shows the stun (18 applications in 6 logs) and cannot show the state.

## Options

- A: give the target the Frozen state while the stun of `800280` is applied, in Barbarian class code.
- B: make `800280` Frost or add a rule to `SpellInfo::LoadAuraState`: changes the stun's school or a shared engine
  file.
- C: change nothing; the text stays unmet.

## Decision

A. A `UnitScript` `barbarian_frozen_tankard` on aura apply and remove:

- apply of `800280` whose application holds effect 0: `ModifyAuraState(AURA_STATE_FROZEN, true)`;
- remove of `800280` or of any aura whose spell gives the Frozen state: the state is set to whether the unit still has
  an applied `800280` with effect 0 or any other applied Frozen aura. The engine clears its own state when the last
  aura of its list goes, before the hook, so a Frost root ending during the stun would otherwise drop the state, and
  the stun ending during a Frost root must keep it.

No change to `800280`'s school, to `LoadAuraState` or to `Unit.cpp`.

## Consequences

- Every Frozen consumer (Icebound Ancestry, and the Frozen conditions of other classes) sees a unit under Frozen
  Tankard's stun as Frozen, as the text says.
- Scenario `barbarian-frozen-tankard-stun-is-frozen`: before any cast not Frozen; inside the 4000 ms stun stunned and
  Frozen; after it not Frozen; Ice Lock cancelled inside the stun leaves the state; the stun ending under Ice Lock keeps
  it. Each stun is undiminished (a 15.5 s wait resets the dummy's stun diminishing returns).
- The two entries of lot B3-1 (`stun_frozen`, `stun_no_talent`) are not in the class file: their cadence (one cast
  every 3.2 s, before every observed Smash) runs into the dummy's stun diminishing returns (4000, 2000, 1000 ms, then
  immune for four casts), so only 2 casts in 7 leave the target stunned at the Smash: +28.7% read against +100.5%
  expected (2/7 x 100.5 = 28.7). Row 353 needs a design that lands one undiminished stun per observation.
