# 0003. Tinker Molten Grenade coefficients over three ticks

- Status: accepted
- Date: 2026-12-06
- Mentor rulings: M-2-1 (fix note F-tk-1, confirmed defect)

## Context

Upgrade! 800349 pulls the Description of Molten Grenade Turret 706692 (`@s:706692:0@`), whose last clause is "plus an
additional `${$706694m2+$706694ppl2+$spfi*.15+$AP*0.085}` Fire Damage over `$706694d`." (Tinker claim 319). The
coefficient terms are a total over the duration of Molten Grenade 706694.

Molten Grenade 706694 (Spell.dbc, `/srv/coa/server-data/dbc`): Effect[1] aura 3 `SPELL_AURA_PERIODIC_DAMAGE`,
EffectAmplitude 500, DurationIndex 65 = 1500 ms, AttributesEx5 0 (no tick at apply), so one application ticks three
times. The X-1 probe measured one direct hit and three periodic ticks.

`AscensionTinkerData.h` TinkerCoefficients row `{ 706694, 1, 0.0375f, 0.02125f, ... }` adds 0.0375 x Fire spell power
and 0.02125 x attack power of the owner to every tick (`tinker_scaling` `ModifySpellEffectBaseValue`). The row was
written as the stated total divided across four ticks (`docs/coa/tinker-completion.md`), so one application delivered
0.1125 SP + 0.06375 AP, three quarters of the tooltip. No live combat log holds 706694 (coa-history: 0 events for
706694, "Molten Grenade", 800349 and "Upgrade!"), so nothing contradicts the tooltip.

## Options

- Keep the four-tick division: the turret deals 75% of the stated coefficient damage.
- Add a fourth tick (duration or amplitude change): contradicts the DBC duration and amplitude the client shows.
- Divide the stated total by the three ticks the DBC gives: 0.15 / 3 = 0.05 SP and 0.085 / 3 = 0.02833333 AP per tick.

## Decision

Row 706694 effect 1 becomes `{ 706694, 1, 0.05000000f, 0.02833333f, 0.00000000f, 0.00000000f, 4, false }`. Nothing
else changes: the per-tick base stays the DBC's `$m2+$ppl2` (706694's own text "plus `$s2` every `$t2` sec"); the
800349 text that shows one tick's base as the total is a text-align note, not part of this fix.

Regression: class file entry `706692 behaviour_metric_delta grenade_ap`. Deconstruct Sentry Turret 500470, Bomb Toss
547209 at the dummy (Tinker focus) and Build: Sentry Turret 500239 raise turret 50046 in each phase; Upgrade! 800349
makes it fire Molten Grenade. Each phase reads the non-critical periodic damage per tick of the turret's 706694 on the
dummy from its own Upgrade! cast, with spell penetration 823764 on the owner. The treatment phase adds QA Test +1000
Melee and Ranged AP 10031 with effect 0 set to 1500. Expected per-tick gain 0.085 x 1500 / 3 = 42.5 (127.5 per
application), tolerance 2; the four-tick row gives 0.02125 x 1500 = 31.9. Counted pair after the fix: 103 per tick at
attack power 285 and 145 at 1785, a gain of 42 in both runs.

## Consequences

- One Molten Grenade application now deals the tooltip's 0.15 Fire SP + 0.085 AP over its three ticks.
- The turret's ticks carry no damage-done factor: 103 per tick at attack power 285 is the effect value
  int(95 + 285 x 0.085 / 3), without the x0.8 of the player's class tuning 887016. Fix note F-tk-1 assumed the x0.8
  (68 per 1000 attack power); the regression states the measured route.
- Only Tinker's own data file changes; no finished class reads 706694.
