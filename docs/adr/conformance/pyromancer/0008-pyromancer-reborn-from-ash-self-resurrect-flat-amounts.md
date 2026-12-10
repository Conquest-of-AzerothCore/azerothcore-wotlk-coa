# 0008. Pyromancer Reborn from Ash on self restores the flat health and mana

- Status: accepted
- Date: 2026-12-07
- Owner ruling: O-h, card Q-py-4, answer A (mentor recommendation M-2a-4, fix note C2/03)

## Context

Reborn from Ash reads "Returns a dead ally to life with `$s1` health and `$q` mana, can also be used on self while
dead." All five ranks (Spell.dbc, `/srv/coa/server-data/dbc`, sha 4e4ed9ba) carry effect 0 SPELL_EFFECT_RESURRECT_NEW
(113, the ally) and effect 1 SPELL_EFFECT_SELF_RESURRECT (94, the caster while dead) with the same points and
MiscValue: 804231 400 / 635, 807678 583 / 833, 807679 820 / 1030, 807680 1320 / 1250, 807681 2420 / 1750 (BasePoints
+ DieSides 1, then MiscValue).

`Spell::EffectSelfResurrect` (`SpellEffects.cpp`) reads negative points as a flat amount with MiscValue as mana and
positive points as a percentage of maximum health and mana, the stock convention (Use Soulstone 3026: -401 and
MiscValue 700; Reincarnation 21169: 19). Read as a percentage, every rank's number restores full health and mana:
lot C2 measured 1673 health and 2898 mana on the level 60 reference character with 807679, in both runs. Live logs hold
11 casts, all on allies. The owner chose the flat amounts, as on an ally.

## Options

- Keep the percentage: rejected by the owner.
- Change `Spell::EffectSelfResurrect`: an engine file that every self-resurrection spell uses.
- Select the engine's existing flat case in the class contract: negative points on effect 1 of the five ranks.

## Decision

The third option. `ApplyContracts` (`AscensionPyromancerContracts.cpp`) sets effect 1 of the ranks listed in
`PyromancerRebornFromAshRanks` (`AscensionPyromancerData.h`) to `-(BasePoints + DieSides)` with `DieSides` 0, so the
computed value is minus the rank's own DBC amount (-820 at 807679) and the engine restores that health and the
effect's MiscValue as mana. It changes only an effect that is still SPELL_EFFECT_SELF_RESURRECT with non-negative
points. Effect 0 (the ally) is untouched, and effect 1 does nothing when the caster is alive.

Regression: `scenarios/pyromancer-reborn-from-ash-self-flat-amounts.json`, level 60, regeneration off for the read
players. A Pyromancer dies and casts 807679 on itself: alive with 820 health and 1030 mana (before the change: full,
1673 health). Control: a second Pyromancer casts it on a dead ally that answers the resurrection request before the
cast (stays dead) and after it: 820 health and 1030 mana.

## Consequences

- The self half of claim 335 is judged against 820 health and 1030 mana at 807679.
- The text already gives these numbers; no client text change.
- Only Pyromancer class files change; no engine file and no other class.
