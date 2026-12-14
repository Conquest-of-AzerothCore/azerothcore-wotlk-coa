# 0048. Pyromancer Scorched reaches the Ignis Ultimatus hit

- Status: accepted
- Date: 2026-12-14
- Issue: #15694

## Context

Scorched 704801 reads "Direct critical strikes with Ember spenders now Scorch the target, Burning them for an additional
30% of the damage dealt over `$680962d`." Ignis Ultimatus 680369 reads "Consumes 1 Ember" (it is in the class's Ember
spender list and in `AscensionCustomResourceData.h`), but its damage is a separate spell: at the end of the channel the
class aura script casts 680371 (`SPELL_EFFECT_SCHOOL_DAMAGE`, a cone of enemies). The class event handler tests the
damaging spell with `Spender()`, which compares rank chains; 680371 has no rank row tying it to 680369, so a critical
Ignis Ultimatus hit never applied Scorched.

Live logs cannot settle it: the archived critical 680371 hits came from players without Scorched. The tooltips are the
source.

## Options

- Add 680371 to `Spender()`: the list names spells that consume Embers, and 680371 consumes none.
- Accept 680371 in the Scorched test only, beside `Spender()`.
- No change: contradicts the text.

## Decision

The second option: the 704801 test accepts a direct critical hit of 680371 as an Ember spender hit. The Scorched amount
and duration are unchanged (30% of the hit over 680962's 6 s).

Regression: `scenarios/pyromancer-scorched-ignis-ultimatus-15694.json`: a critical Ignis Ultimatus hit applies 680962,
whose 3 ticks total 30% of the hit; a non-critical one applies none.

## Consequences

- The class entries of 704801 keep their assertions (they trigger with Explode, Flames of Neltharion, Flare Bolt and
  Blaze).
- No engine file, no SQL and no other class.
