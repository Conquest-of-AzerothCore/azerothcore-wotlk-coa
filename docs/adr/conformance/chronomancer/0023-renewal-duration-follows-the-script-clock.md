# 0023. Renewal's aura duration follows the clock its script schedules ticks with

- Status: accepted
- Date: 2026-12-08
- Mentor rulings: M-2-14 (lane F19, cause before fix)
- Number: provisional (cycle 2 lane LD); the integrator renumbers it if another lane took 0023
- Engine impact: none; class file `AscensionChronomancerRenewal.cpp` only

## Context

Renewal `560355` (server `Spell.dbc`: periodic heal, aura 8, 1000 ms amplitude, DurationIndex 27 = 3000 ms; Time
Beacon `574310` / `574362` add 4000 / 8000 ms) is driven by `aura_ascension_epoch_renewal`. The script keeps the
heal pool in `Ascension::RenewalContributions`, measured in game time (`GameTime::GetGameTimeMS`): at each periodic
call it emits the ticks whose time has come and sets the periodic timer to the time left to the next one. It set the
aura duration only once, when the aura was applied.

Live: 29 of 29 clean applications run all 11 ticks (mentor M-1b). Ours lost the final tick in some runs; the
regression accepted N-1 ticks.

A 30-application scenario (ten applications each with 3, 7 and 11 ticks) with temporary logs in the script showed the
cause in every application of one run (30 of 30 lost the final tick). The aura's own counters (duration and periodic
timer, decremented by the update diffs) ran about 7 to 10 ms, one simulated world step, ahead of game time from the
first update after it was applied (which update order adds that step was not traced further):

```
apply  now=52288 dur=3000 timer=1000
tick   now=53281 dur=1997 remaining=2007 emitted=0   (7 ms before the tick's time: nothing emitted, timer = 7)
tick   now=53291 dur=1987 remaining=1997 emitted=1   (timer re-aligned to game time; duration not)
tick   now=54291 dur=987  remaining=997  emitted=1
remove now=55281 dur=0    mode=expire    remaining=7 (the final tick, due at 55288, never comes)
```

Each periodic call re-aligned the timer to game time, but the duration kept the offset and reached zero first; the
engine removed the expired aura before the last tick was due.

## Options

- A: re-align the aura duration to the pool's remaining game time whenever the script schedules the next tick. Chosen.
- B: emit the remaining ticks from a remove hook. Rejected: it heals after the aura is gone and changes the order of
  events other effects observe.
- C: change how the engine or the gameplay harness orders world updates. Rejected: engine scope, and the offset is
  legitimate for any aura applied mid-tick; only a script that keeps its own clock is exposed to it.

## Decision

`Schedule` sets the aura duration to `RenewalContributions::Remaining(now)` before it sets the amount and the periodic
timer, on application and after every tick. The duration and the timer then share the game-time base, so the final
tick is due in the same update in which the duration reaches zero and the periodic update runs before the expired
aura is removed. The maximum duration is still raised on application only. `AscensionRenewalContributions.h` is
unchanged.

## Consequences

- Every Renewal application runs 3, 7 or 11 ticks. `chronomancer-renewal-every-tick-30-applications` asserts the
  exact count in 30 applications; `chronomancer-aeon-of-renewal-live-tick` now asserts exactly 3, 3, 7 and 11
  instead of N-1 to N. Three passes of both after the change.
- The client sees the remaining duration corrected by a few milliseconds at each tick.
- The class-file entry for the 806290 no-crit claim still accepts 2 or 3 Renewal ticks (`tolerance` 1); it is a
  proven row with its own manifest and is left as it is.
