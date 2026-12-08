# 0046. Pyromancer Fired Up! and Arsonist reach every Ember spender

- Status: accepted
- Date: 2026-12-08
- Owner ruling: Q-py-12 answer A (O-n); mentor decision M-2i-5 (lane F46, external review finding I2 part 2)
- Extends: ADR 0016, ADR 0043

## Context

Fired Up! 704823 reads "Your Ember spenders are now instant ..." (effect 0: -100% `SPELLMOD_CASTING_TIME`) and
Arsonist 301286 "Increases the critical damage of your Ember spenders by $s1%." (10, `SPELLMOD_CRIT_DAMAGE_BONUS`).
In Spell.dbc (`/srv/coa/server-data/dbc`, sha 4e4ed9ba) Arsonist's list holds Explode, Ember Touch, Flames of
Neltharion and Ignis Ultimatus only, so Echo of Nozdormu (word 1 bit 128) and Firestorm's damage 803704 (no flag)
were outside it. Fired Up! already takes the rebuilt spender mask (ADR 0016), but Firestorm 802791, the only spender
with a cast time outside it (1500 ms, SpellCastTimes 16), carries no family flag. Live is silent for both talents.

The owner ruled that "Ember spenders" means every Ember spell (Q-py-12 A), as for Alexstrasza's Gift and Fire and
Brimstone (O-j).

## Options

- A: Arsonist joins the mask rebuild of ADR 0016; the class `OnIsAffectedBySpellModCheck` hook of ADR 0043 also
  names 802791 for Fired Up!'s cast-time modifier and 803704 for Arsonist's critical damage modifier.
- B: no code; the two texts name their spells in the class-end text file.
- C: no change.

## Decision

Option A, in `AscensionPyromancerContracts.cpp`. Arsonist's effect 0 takes the mask OR-ed from the spender roots
(its DBC bits are all inside it; Echo of Nozdormu, Blaze, Pyroclasm and Roaring Pyre's cast join). The hook returns
"affected" for 802791 against a `SPELLMOD_CASTING_TIME` modifier of 704823 and for 803704 against a
`SPELLMOD_CRIT_DAMAGE_BONUS` modifier of 301286, besides the pairs of ADR 0043. No family flag is added or moved.

Regression: `scenarios/pyromancer-fired-up-arsonist-every-ember-spender.json`, level 60. Cast times: Firestorm 802791
and Explode 800792 1500 ms, Flare Bolt 502018 2500 ms; under Fired Up! Firestorm and Explode 0, Flare Bolt 2500.
Critical damage from base 1000: 1500, and 1550 with Arsonist for Echo of Nozdormu 567590, Firestorm 803704 and Explode
800792, Flare Bolt unchanged. Real casts: without Fired Up! Firestorm has not gone off 400 ms after the key press;
with it, it goes off within 400 ms. The real Firestorm hit computes its critical damage on the owner (the tornado
casts 803704 with its owner as original caster), the function the query arm calls.

## Consequences

- The stored Arsonist and Fired Up! regressions and class entries 289-292 and 351-354 keep their assertions.
- Arsonist's critical damage now also reaches Blaze, Pyroclasm and Roaring Pyre's cast, Ember spells under the same
  ruling.
- No engine file, no SQL and no other class.
