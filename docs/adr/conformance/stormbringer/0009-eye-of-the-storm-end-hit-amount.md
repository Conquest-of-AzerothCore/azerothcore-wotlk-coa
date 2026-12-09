# 0009. Eye of the Storm's end hit moves its triggered amount to the damage effect

- Status: accepted
- Date: 2026-12-08
- Mentor decision: M-10 (F-21), confirmed defect, no owner card

## Context

Eye of the Storm (806307, 807580-807586) casts its end hit 806455 from Effect[0], an aura 227
(SPELL_AURA_PERIODIC_TRIGGER_SPELL_WITH_VALUE) holding `$m1`. `AuraEffect::HandlePeriodicTriggerSpellWithValueAuraTick`
passes the amount as `SPELLVALUE_BASE_POINT0` only. 806455 holds a dummy (with the root's mechanic) in Effect[0], its
SCHOOL_DAMAGE in Effect[1] (BasePoints 0, DieSides 1) and the root trigger 807712 in Effect[2]. The amount landed on the
dummy and every end hit dealt 1 damage (lot X fix note 03). The tooltip states `$m1 + 0.64 x` the higher school power,
and live logs hold 1962 end hits in 23 logs with per-log means from 111 to 2872, never 1.

## Options

- Change the engine handler to pass the amount to every effect: touches every aura 227 spell of every class.
- An AuraScript on the eight Eye of the Storm ranks that replaces the periodic trigger: needs new script-name rows and
  duplicates the engine handler.
- In the SpellScript 806455 already has (`spell_ascension_eye_of_the_storm_pulse`), copy a passed Effect[0] amount to
  Effect[1] before the cast.

## Decision

The third option. `PassTriggeredAmountToDamageEffect` (BeforeCast) acts when Effect[0] is not school damage, Effect[1]
is, and Effect[0]'s base points differ from the DBC (a value was passed); it sets `SPELLVALUE_BASE_POINT1` to the
passed amount. Effect[0] and Effect[2] are untouched, so the root is unchanged. The tick 806308 shares the script but
has its damage in Effect[0] and is skipped. The 0.64 term is ADR 0008's table row on Effect[1].

## Consequences

- Scenario `stormbringer-eye-of-the-storm-end-hit-amount` reads the landed end hit at spell power 0 and 1000 (and the
  ticks at 1000) with the root still applied; the class file holds lot X's `end_sp_total` arm.
- A cast of 806455 without a passed value keeps the DBC amount.
