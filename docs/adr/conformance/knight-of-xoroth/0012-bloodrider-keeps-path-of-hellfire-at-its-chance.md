# 0012. Bloodrider keeps Path of Hellfire at its stated chance

- Status: accepted (mentor M-7-A3, 2026-12-03)
- Date: 2026-12-03

## Context

Bloodrider `704964`, claim 131: "Reduces the chance that you will lose your Path of Hellfire stacks from taking
damage by $s1%". Spell.dbc (`/srv/coa/server-data/dbc`, sha256 `4e4ed9ba`) Effect[0] aura 108
`SPELL_AURA_ADD_PCT_MODIFIER`, MiscValue 18
(`SPELLMOD_CHANCE_OF_SUCCESS`), class mask word 2 = 1024, BasePoints -26 + DieSides 1 = -25; the tooltip shows 25.
Losing Momentum `805746` has SpellFamilyFlags[2] 0, so the modifier itself touches no loss roll.

`xoroth_scaling::OnDamage` casts Losing Momentum `805746` on every qualifying damage event unless
`roll_chance_i(Amount(704964))` succeeds. `Amount` returns the signed DBC value, -25, and `roll_chance_i(c)` is
`c > irand(0, 99)`: -25 never passes, so the loss chance stayed 100% with or without Bloodrider. The outcome is
deterministic, so the code read is the measurement. The base loss chance is 100%; 25 points or 25% less both give a
75% loss chance and a 25% keep chance. No live read.

## Options

- Read the magnitude of the DBC amount for the keep roll, as the class already does for other negative amounts.
- Rebuild the loss roll as a spell modifier (the DBC mask does not cover Losing Momentum, so it needs new data).

## Decision

Roll the keep chance with `std::abs(Amount(704964))`, 25. Only the class code changes.

## Consequences

- With Bloodrider known, a qualifying hit keeps Path of Hellfire 25% of the time; without it, never.
- The class-file behaviour `704964 bloodrider_duration` reads Losing Momentum after one hit with Bloodrider learned;
  that hit now keeps the stacks 25% of the time, so the single-hit read is no longer certain.
