# 0016. Pyromancer Alexstrasza's Gift and Fire and Brimstone reach every Ember spender

- Status: accepted
- Date: 2026-12-07
- Owner ruling: Q-py-5 answer B (O-j); mentor record M-2b-4 (lot D2 fix note 02, claim 19)

## Context

Alexstrasza's Gift 300956 reads "Increases the damage and healing of your Ember spenders by `$s1`%" (15). Fire and
Brimstone 707480 reads "Generating an Ember now increases the damage of Ember spenders by 2% for 10 sec, stacking 5
times." In Spell.dbc (`/srv/coa/server-data/dbc`, sha 4e4ed9ba) both carry one `SPELL_AURA_ADD_PCT_MODIFIER` on
`SPELLMOD_DAMAGE` whose class mask lists three families: Ember Touch, Echo of Nozdormu and Flames of Neltharion (Fire
and Brimstone adds Legacy of Deathwing's bit). Fired Up! 704823 ("Your Ember spenders are now instant") lists eight.
The class contract already replaced the mask of 707480 and 704823 by the flags of every spender root (Explode, Blaze,
Ember Touch, Ignis Ultimatus, Echo of Nozdormu, Flames of Neltharion, Roaring Pyre, Pyroclasm), and left 300956 on its
DBC list. Lot D2b measured 300956 at +15% on Flames of Neltharion, Ember Touch and Echo, +0.00% on Explode and on the
Blaze tick, 0 on Lava Shard. The owner chose B: both talents apply to every Ember spender.

The engine applies `SPELLMOD_DAMAGE` to direct damage and direct healing only; a periodic tick reads `SPELLMOD_DOT`
(`Unit::SpellDamageBonusDone`, `Unit::SpellHealingBonusDone`). So a wider mask alone leaves Blaze's ticks unchanged,
for 300956 and for the already rebuilt 707480.

## Options

- Widen the mask of 300956 only: Explode would gain 15%, Blaze (an application whose damage is all periodic) none.
- Widen the mask and add a second modifier on `SPELLMOD_DOT` with the same amount and mask, for the two damage talents.
- Change the engine so that `SPELLMOD_DAMAGE` also reaches periodic damage: an engine change for every class.

## Decision

The second option, in the class contract only. `ApplyContracts` (`AscensionPyromancerContracts.cpp`) gives 300956
the rebuilt spender mask that 707480 and 704823 already receive, and for each of those whose effect 0 modifies
`SPELLMOD_DAMAGE` (300956 and 707480; 704823 modifies cast time) fills effect 1 with the same percentage on
`SPELLMOD_DOT` over the same mask. Lava Shard, a generator, stays outside the mask.

Regression: `scenarios/pyromancer-alexstraszas-gift-all-ember-spenders.json`, level 60, 0 spell power, crits off.
The native outgoing calculation from base 1000 gains 15% under 300956 for Explode, the Blaze tick, Flames of
Neltharion and the Ember Touch heal, 0% for Lava Shard; under 707480 at 5 stacks Explode, the Blaze tick and Flames of
Neltharion gain 10%, Lava Shard 0%. Real hits: Explode 570750 lands in 671..705 plain, 772..810 with 300956 and
738..775 with 707480 x5; Blaze 572160 ticks 277, 318 and 304.

## Consequences

- Claim 19 is judged against every Ember spender; lot D2b's `300956 explode` and `blaze_tick` rows are proved again
  at +15%. Claims 191-192 keep their Explode proof; the Blaze tick now also gains 2% per stack.
- The DBC lists of the two talents stay as they are; no text change.
- No engine file and no other class.
