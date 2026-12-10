# 0035. Pyromancer Supernova holds its channel on a lone immune or resistant enemy

- Status: accepted
- Date: 2026-12-07
- Mentor record: M-2h-1 (lot G1 fix note 803546, claim 325, fix F35)

## Context

Supernova 803546 reads "After `$t3` sec, you deal `${$803547m1+$803547ppl1+$spfi*3}` Fire damage to nearby enemies,
ignoring absorption effects, resistances, and immunities." A lone immune or resistant enemy must take the explosion.

Lot G1 measured 0 damage through Divine Shield (4 of 4) and through 20,000 Fire resistance (3 of 4 runs, the channel
gone 0.2 s after the cast in 12 of 12 refused casts), and 1,771 as soon as a plain enemy stood beside the dummy or the
shield came after the cast.

In Spell.dbc (`/srv/coa/server-data/dbc`, sha 4e4ed9ba) effects 0 and 1 of 803546 are persistent area auras whose
target B is `TARGET_UNIT_SRC_AREA_ENEMY`: every enemy of the radius enters the cast's own target list with a hit
result rolled for the cast. 803546 has only aura effects, so it is a binary spell: Divine Shield gives an immune result
and the resistance a resisted one. The channel remembers effects 0 and 1 as needing a target, and its first update
(`Spell::UpdateChanneledTargetList`, a shared engine rule) skips every target whose result is not a hit, finds both
effects uncovered, removes the caster's 803546 aura (the holder of the 803547 trigger) and ends the channel.

Live logs hold no missed 803546 line in 13 casts and no cast with a lone immune or resistant enemy; the text decides.

## Options

- Change `Spell::UpdateChanneledTargetList`: an engine rule shared by every channel of every class.
- Give 803546 `SPELL_ATTR0_NO_IMMUNITIES`: the mark and its slow would land on an immune enemy, which nothing asks for.
- Record the enemy entries of the cast's target list as hit in the class hook, after the cast's effects ran.

## Decision

The third option. The class `OnSpellCast` hook for 803546, which the engine calls after the cast's effects, sets the
hit result of every target entry other than the caster to a hit. The channel then keeps its targets while they live.
The mark still refuses an immune enemy (the aura application checks immunity itself); what happens when the marked
enemies die is unchanged; `Spell.cpp` is not edited.

Regression: `scenarios/pyromancer-supernova-lone-enemy-defences.json`: one dummy alone in the 15 yd radius per arm.
A plain dummy (control) and a Divine Shield dummy: the caster holds 803546 and its three wards at 0.2 s and at 4 s, the
immune dummy holds no mark, then one 803547 hit of 1,771. A dummy at 20,000 Fire resistance: 8 casts with the cooldown
reset, each holding the channel at 0.2 s and landing 1,771 (an unfixed server passes all 8 with probability below
2e-5).

## Consequences

- Lot G2 re-proves claim 325 (`through_immunity`, `no_resist`) and replays the other Supernova entries of claims 321
  to 326.
- A Supernova cast whose every enemy missed now runs its channel and explodes, as with a plain enemy.
- No engine file, no shared CoA file and no other class.
