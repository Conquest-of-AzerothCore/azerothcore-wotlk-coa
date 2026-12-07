# 0040. Pyromancer Phoenix Egg period follows the owner's spell haste

- Status: accepted
- Date: 2026-12-07
- Mentor decision: M-2-6 (lane F40)

## Context

Phoenix Egg 712290 (Spell.dbc `/srv/coa/server-data/dbc`, sha 4e4ed9ba) is a periodic trigger of 707110 every 5000 ms
with `SPELL_ATTR5_SPELL_HASTE_AFFECTS_PERIODIC`. For such an aura the engine multiplies the period by the caster's
`UNIT_MOD_CAST_SPEED` after `SPELLMOD_ACTIVATION_TIME`, once, when the aura is applied
(`SpellAuraEffects.cpp:723-731`). The class replaces the aura by the Phoenix's own timer: `PhoenixPeriod()` took the
DBC amplitude and `SPELLMOD_ACTIVATION_TIME` only (Burning Crescendo 805378, ADR 0033) and was read again at every
pulse.

Live logs (mentor M-2-6, 262,589 heals of 707110, 279 Phoenixes with at least 10 intervals): under Burning Crescendo
the intervals spread continuously from 2.1 to 3.1 s, 3000 ms divided by 1.08 to 1.16 (a gear haste), and each
Phoenix keeps its own value within about 0.1 s.

## Options

- Multiply the period by the owning player's `UNIT_MOD_CAST_SPEED` after `SPELLMOD_ACTIVATION_TIME`, as the engine
  does for the DBC aura, and read it once when the Phoenix's timer starts.
- Read the haste at every pulse: contradicts the one period per Phoenix seen on live.
- Keep the period unhasted: contradicts the DBC attribute and the live intervals.

## Decision

`PhoenixPeriod()` returns the DBC amplitude, plus `SPELLMOD_ACTIVATION_TIME`, times the owner's
`UNIT_MOD_CAST_SPEED`. The Phoenix (entry 50258) reads it once in `IsSummonedBy`, stores it and schedules every
pulse with that stored period; a later change of the owner's haste or talents does not change a Phoenix already out.
The haste is the owning player's spell haste (the class casts the heal from the player; the logs cannot tell whose
haste live used). The dormant heals 706856 (ADR 0032, 0036) keep their own period.

Regression: `scenarios/pyromancer-phoenix-egg-haste.json`: 25% spell haste from Flamecasting 804301 at 5 stacks
(effect 1 aura 216, BasePoints 4: 5% per stack; cast speed multiplier 0.80 asserted). Phoenix Egg heals 707110 on a
grouped ally come 5000 ms apart without haste, 4000 ms with it, 4000 ms when Flamecasting is removed right after
the Egg's cast completes, 3000 ms with Burning Crescendo and 2400 ms with Burning Crescendo and the haste
(tolerance +-150 ms, as ADR 0033).

## Consequences

- A hasted Pyromancer's Phoenix heals more often, as on live; the period of a Phoenix is fixed for its life.
- A Burning Crescendo learned while a Phoenix is out reaches the next Phoenix only.
- Observation, no change: the other class timers that replace a DBC aura carrying
  `SPELL_ATTR5_SPELL_HASTE_AFFECTS_PERIODIC` are listed in the lane report.
- No engine file, no SQL and no other class.
