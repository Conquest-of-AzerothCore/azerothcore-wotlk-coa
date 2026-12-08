# 0033. Pyromancer Burning Crescendo reaches the Phoenix Egg only

- Status: accepted
- Date: 2026-12-07
- Mentor record: M-2g-9 (lot W2 fix note 805378, claim 344)

## Context

Burning Crescendo 805378 reads "Increases the tick rate of your Phoenix Egg by `$/1000;s1` sec." In Spell.dbc
(`/srv/coa/server-data/dbc`, sha 4e4ed9ba) it is aura 107 `SPELLMOD_ACTIVATION_TIME` -2000 on class mask word 2
0x40000000. The family 30 spells carrying that bit are Infernus 706874 (period 3000 ms), Phoenix Egg 707110 and 712290
(period 5000 ms) and Phoenix Rebirth 712482. Lot W2 measured Infernus ticking every 1 s with the talent, twice. Live is
silent on the pair: Infernus ticks every 3.0 s in 2,454 of 2,456 intervals, and the one player who used both had no
Phoenix out while their Infernus ticked.

SpellAffect.dbc names one target for 805378: 712290. The engine reads a modifier's SpellAffect targets only when its
mask is empty (`SpellInfo::IsAffectedBySpellMod`).

## Options

- Empty the talent's mask in the class contract; the engine then applies it to its SpellAffect target, Phoenix Egg
  712290, which the Phoenix AI already reads through `ApplySpellMod`.
- Empty the mask and add the talent's amount to the Phoenix Egg period in the AI. With the SpellAffect row, that
  applied the talent twice (measured: 1000 ms between Phoenix Egg heals).
- Narrow the mask to bits that only the Phoenix Egg carries. None exists: 712290 and 706874 share their only flag.

## Decision

The class contract empties 805378's class mask. The modifier reaches Phoenix Egg 712290 through SpellAffect.dbc and no
longer reaches Infernus.

Regression: `scenarios/pyromancer-burning-crescendo-phoenix-egg-only.json`: with the talent `spell_modifier` op 19
reads 3000 on base 5000 for 712290 and 3000 on base 3000 for 706874; Phoenix Egg heals come 5000 ms apart without the
talent and 3000 ms apart with it; Infernus ticks once within 4 s and 3000 ms apart with the talent known.

## Consequences

- Claim 344 is judged with Infernus unchanged; lot G1 re-proves `805378 infernus_unchanged` and replays N1's
  `infernus_period` of claims 189, 255 and 379.
- A character with both talents no longer gets a tripled Infernus tick rate.
- Explosive 704845 / 707787 and Sulfuron Harbinger 807147 aim at mask (0x200, 0x100, 0), which Infernus does not carry;
  this change does not touch them.
- No engine file and no other class.
