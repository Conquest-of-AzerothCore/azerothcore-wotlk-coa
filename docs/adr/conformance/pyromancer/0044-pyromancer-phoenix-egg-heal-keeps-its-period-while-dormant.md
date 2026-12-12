# 0044. Pyromancer Phoenix Egg heal keeps its period while the Phoenix is dormant

- Status: accepted
- Date: 2026-12-08
- Mentor decision: M-2i-9 (lane F44)
- Supersedes: the sentence of ADR 0032 "after the fifth the AI casts 707110 again on its Phoenix Egg period"

## Context

Kael's Command 800816 reads "While dormant, it radiates healing ... every `$707060t2` sec" and is silent on the
Phoenix Egg heal 707110. The Phoenix AI served both heals from one timer: Kael's Command rescheduled it on the dormant
period and the five dormant heals 706856 replaced 707110 until the fifth (ADR 0032).

Live (mentor's parse of 112 casts of 800816): in 83 of 84 dormant windows the same source also casts 707110 on its own
period, and in 73 of 73 windows with one Phoenix and at least five egg heals around the command the egg intervals stay
within 0.4 s of the window's median.

## Options

- Two independent timers: 707110 on the period read at the summon (ADR 0040), never touched by Kael's Command; the five
  dormant heals 706856 on 707060's amplitude (ADR 0032), never critical (ADR 0036).
- Keep one timer: contradicts the live intervals.

## Decision

The first option, in `AscensionPyromancerSummons.cpp`. Kael's Command schedules its own event for the dormant heals;
the Phoenix Egg event keeps its schedule. A Phoenix Dive is unchanged.

Regression: `scenarios/pyromancer-kaels-command-egg-heal-during-dormancy.json`: no haste, no Burning Crescendo, egg
period 5000 ms. Command one second after an egg heal: five 706856 heals 2000 ms apart (none by 1.5 s, one by 2.7 s,
four by 9.3 s, five by 11 s, five at 13.5 s), at least one 707110 between the first and the fifth of them, and every
gap between consecutive 707110 heals since the Egg cast, across the command included, is 5000 ms (+-150 ms). The F32
regression's two Phoenix Egg assertions now read the egg heals going on through and after the dormancy.

## Consequences

- A dormant Phoenix heals with both spells, as on live.
- Observation, no change: the model shown during a dive in dormancy cannot be read on live; 3 of the 24 live windows
  with a dive in the first 8 s show fewer dormant heals (cause not read).
- No engine file, no SQL and no other class.
