# 0021. Decomposition accelerates as on live and ticks faster under haste

- Status: accepted
- Date: 2026-12-08
- Owner ruling: Q-ch-7 = A (live rhythm of 2026-08-23..29 with standard haste), answered 2026-12-08
- Mentor rulings: M-1g-2, M-1g-4 (the card), M-1g-5 (shape and rule)
- Engine impact: none. Class code only (`AscensionChronomancerSecondary.cpp`), on the hooks of ADR 0020.
- Number: renumbered from 0020 at integration; the commit message and the class file texts cite "class ADR 0020". The hook ADR it builds on (cited as 0019 there) is now 0020.

## Context

Decomposition (`800856`, `801028`-`801033`, `802597`) says: "This damage is dealt slowly, and accelerates as it
reaches the full duration." and "Haste does not decrease the duration but increases the total instances of damage."
Server `Spell.dbc` (sha256 `4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`): effect 0 is a
periodic damage aura (aura 3), EffectAmplitude 4000, DurationIndex 86 (21000 ms; Eternal `706777` and Distorted Time
`707553` add 3000 ms each); AttributesEx5 8388608, no periodic haste attribute.

Root cause: no code gives Decomposition a varying period, and the engine hastes periodic auras only through
`SpellAuraEffects.cpp:729` (see ADR 0020). Lot E read 5 even ticks 4000 ms apart, with and without haste.

Live (mentor M-1g-1, M-1g-2; research R-2 and its counter-review on 18 segments, 4 casters, 6 logs of
2026-08-23..29): fixed lifespan, no tick at 0 s, constant amount per tick, haste read at the application and again
at a refresh, which restarts the schedule. Shape for a first period T0 and a lifespan L: T0, minus T0 / N after each
tick while the tick is before L / 2, held from L / 2, T0 / 3 from 3 L / 4. Without any buff log 264 shows 10
instances in 21 s with gaps 3.9, 3.2, 2.4, 1.6, 1.6, 1.6, 1.6, 1.3, 1.3, 1.3 s. The tooltip total ("$o1 over $d")
is five ticks' worth, so following live deals about twice that total without haste (M-1g-3 5); the owner chose live.

## Options

- A: the live rhythm with standard haste: T0 = 4000 ms x the caster cast speed read at the application,
  N = round(L / T0). Chosen.
- B: keep 5 even ticks (text total, no acceleration, no haste). Not chosen.
- C: later. Not chosen.

## Decision

- In `chronomancer_hasted_periods` (ADR 0020), a Decomposition rank's application or refresh stores T0 (the aura
  amplitude times `UNIT_MOD_CAST_SPEED`, or the amplitude if the engine already hasted it), the step
  `T0 / round(L / T0)` and the current period, sets the first tick one T0 after the cast and resets the tick count.
- On each damage tick the elapsed time of that tick (maximum duration - remaining duration + overdue time) chooses
  the next period: T0 / 3 from 3 L / 4, the current period from L / 2, otherwise the current period minus the step.
  A tick that would fall after L is not scheduled. L is the aura's maximum duration, so the duration talents count.
- The amount per tick is not changed (Echo Fragment scaling of `chronomancer_secondary_hits` still applies once).

## Consequences

- Without haste (L 21000, T0 4000, N 5, step 800): ticks at 4000, 7200, 9600, 11200, 12800, 14400, 16000, 17333,
  18666 and 19999 ms, 10 instances, as on live. With cast speed 0.714286 (QA haste rating fixture `10033` x 4):
  T0 2857, N 7, 17 instances.
- Regression entries (class file, proved twice, `.cache/prove/f9-decomp-1`): `decomp_accelerates` rewritten (shortest
  gap 1333, read 1325), `decomp_first_gap` (4000, read 4003), `decomp_ticks` (10), `decomp_tick_min` and
  `decomp_tick_max` (212 and 212: first and last tick equal), `decomp_refresh` (first tick 4000 ms after the
  refreshing cast, read 4003; the old schedule gives 1600), `decomp_haste_count` 5 + 6 -> 10 + 17 = 27 with 4 stacks
  (round and floor of L / T0 agree there), `decomp_haste_cast_speed` (0.714286); `decomp_haste_duration` and
  `decomp_fragments_1|3|5` unchanged.
- With strong haste the held period can be shorter than T0 / 3 (817 ms against 952 at cast speed 0.714286): the
  rule is applied as written by M-1g-5. L = 24 s with Eternal or Distorted Time follows the same rule; no zero-haste
  live observation at 24 s exists, so it is not judged.
- The ledger value row of "$o1 over $d" for Decomposition is rejudged by the integrator (10 instances) and goes to
  the class-end text note.
- Reversible by removing the Decomposition branch of the two hooks.
