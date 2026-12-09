# 1695. Cooldown reset rate casts at the caster in the conformance tool

- Status: accepted
- Date: 2026-12-08
- Decided by: Chronomancer cycle 2 tool lane T9 (mentor batch M-3, item M-3-1)
- Builds on: ADR 0603, ADR 1192, ADR 1646

## Context

Orderly Protector 806162 "Each stack gives you a $704482s2% chance when you cast Fabric of Time to reset its own
cooldown." `cooldown_reset_rate` casts its trigger and its `prime_casts` at the dummy, and Fabric of Time 806299 is
TargetA 21 (TARGET_UNIT_TARGET_ALLY): the cast is refused at a hostile dummy, so the claim had no route.

## Decision

An opt-in entry key `cast_target: "caster"` aims the trigger and prime casts at the caster. It needs `trial_casts`
(the trials are completed casts, since no hit lands on the dummy) and is stated in the contract ("is cast at the
caster itself") and in the model (`cast_target`). Any other value is refused. Without the key the scenario, the
contract and the model are unchanged, so every finished class regenerates byte-identically.

## Consequences

- Row 314 has a generating entry, `806162 fabric_reset_rate` (20 %, 12 parts of 1,700 casts, residual 0.001); it
  waits for the server fix F35 (no code resets Fabric of Time today, M-3-2) and is not in the class file yet.
- Control of the key only (lane T9 plans folder, prove `t9b`, two runs): Fabric of Time cast at the caster 20 times
  before and 110 times after the talent, every cast completed, exactly one clear-cooldown packet per fixture reset in
  both arms, 0 resets with the talent (the F35 defect).
