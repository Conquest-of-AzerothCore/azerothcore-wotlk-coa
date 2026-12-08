# 0012. Born in Blood keeps its tick rhythm when it is re-granted

- Status: accepted
- Date: 2026-12-07
- Mentor decision: M-6-4 (defect lead, conditional fix F-bb-12, confirmed by its step 0 measurement, 2026-12-07)

## Context

Born in Blood `560521`: "Battle fuels your vitality, restoring `${($d*1000/$T1)*($m1+$AP*0.05)}` health and `$o2` Energy
over `$d`." Spell.dbc: Effect[0] `SPELL_AURA_PERIODIC_HEAL`, Effect[1] `SPELL_AURA_PERIODIC_ENERGIZE`, amplitude
1000 ms, DurationIndex 35 (4000 ms), StackAmount 1. Many class sources grant it (Unbridled Rage with Strength of
Goria `705202`, Warband `560883` every 3000 ms, Vengeance For Zul'jin, Savagery, Thick Skull, Rapid Throw, ...), so a
unit often receives it again while it is running.

Live (combat logs, 38 Warband windows of five players, M-6-4): of 60 re-grants that fell 200 to 800 ms after a tick,
the next tick came about 1000 ms after the previous tick in all 60, never 1000 ms after the re-grant.

Server: a re-grant goes through `Aura::ModStackAmount` and `Aura::RefreshTimers`, whose `AuraEffect::CalculatePeriodic`
sets the timer of every periodic aura that is not a damage or leech aura back to one full amplitude
(`SpellAuraEffects.cpp`). Step 0 (Unbridled Rage with `705202` at t0, Warband at t0 + 1600 ms) read 1 heal tick by
t0 + 2300 and 3 by t0 + 4400, the timer-reset column; the kept rhythm gives 2 and 4.

## Options

- A: keep the reset (against the live logs; a re-grant 500 ms after a tick delays the next one by 500 ms, and grants
  faster than one per second would stop the ticks).
- B: change the engine rule in `AuraEffect::CalculatePeriodic`. It applies to every class's periodic heals and
  energizes, and live was not checked for them: an owner decision, not this class's.
- C: in the class's own lifecycle AuraScript, already bound to `560521`: its `DoEffectCalcPeriodic` handler runs inside
  `CalculatePeriodic` before the reset, so it records the time left to the next tick of effects 0 and 1; the
  `AfterEffectApply` handler, which the refresh calls in `AURA_EFFECT_HANDLE_REAPPLY` mode from `Aura::SetStackAmount`,
  puts that time back.

## Decision

C, limited to `560521` effects 0 and 1. A first application records no time (the timer is still 0 when the effect is
built) and is unchanged; the recorded time is consumed by the next apply call of the effect, so a real apply (creation,
load from the database) clears it and only a refresh's reapply restores it. Brutal Form `705235`'s shorter amplitude
(1000 / 1.25 = 800 ms) still applies on every calculation, and its kept time is restored the same way. No shared engine
file and no SQL change.

## Consequences

- A re-grant renews the 4000 ms duration and the tick count; the next tick stays one amplitude after the previous one.
  Under Warband's 3000 ms re-grants one application's four ticks are all delivered: the Warband entries `heal_560883`
  and `energy_560883` read 256 health and 12 Energy at 4500 ms in two runs (lot E2 read them at 2500 ms because the
  reset made the 4500 ms count vary).
- Live showed 12 to 15 heal ticks per 12 s Warband window, never 16: a tick due at the re-grant's instant was sometimes
  missing on live. Here the tick due with Warband's 3000 ms re-grant was delivered in both prove runs; not changed.
- By code reading (not measured), a second stack under Bloody Fighter `570235` goes through the same refresh
  (`ModStackAmount`, then `SetStackAmount`) and keeps the rhythm as well.
- Scenario `barbarian-born-in-blood-keeps-tick-rhythm-on-regrant` reads the step 0 arm (2 then 4 ticks, Energy too), a
  single application (4 ticks, 12 Energy) and a Brutal Form arm (800 ms amplitude kept, 2 ticks by t0 + 1750 ms).
- Other classes' periodic heals keep the engine's reset; whether live kept their rhythm too is an open question.
