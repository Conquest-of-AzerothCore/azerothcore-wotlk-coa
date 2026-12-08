# 0034. Pyromancer Fueling the Fire belongs to the summon's owner

- Status: accepted
- Date: 2026-12-07
- Mentor record: M-2g-12 (lot G1 fix note 806747, claim 375, fix F34)

## Context

Fueling the Fire 806747 reads "Using Ember Touch on your Roaring Pyre or Phoenix will cause them to erupt in flames,
healing `$806749i` allies within `$806749a1` yds" and "Allied Pyromancers can also fuel the fire with your Roaring
Pyre and Phoenix." In Spell.dbc 806747 is effect 190: it puts the proc aura (trigger 806749) on the holder's summons,
so the talent belongs to the summon's owner, not to whoever casts Ember Touch.

The class hook on Ember Touch asked the caster of Ember Touch for 806747 and accepted any Pyromancer's Phoenix 50258
or Roaring Pyre 50359. Lot G1 measured it twice, Phoenix and Pyre alike: a grouped Pyromancer without the talent
casting Ember Touch on the holder's creature gave 0 casts of 806749 (at least 1 expected), and a holder casting it on
a non-holder's creature gave 3 casts of 806749 (0 expected). Live logs are silent on allied fuel: 131 eruptions in one
log, each within 1 s of the owner's own Ember Touch.

## Options

- Keep the caster gate: contradicts the text and the DBC carrier of the talent on both arms.
- Gate on the summon's owner and cast 806749 as the caster of Ember Touch: the heal would scale with the ally's
  Spirit and credit the ally, although the eruption is the holder's talent on the holder's creature.
- Gate on the summon's owner and cast 806749 as that owner.

## Decision

The class hook (`AscensionPyromancerAbilities.cpp`) asks the owner of the Phoenix or Roaring Pyre for 806747. When the
owner holds it, 806749 is cast by the owner on the owner's raid members around the creature, so its Spirit
coefficient reads the owner's Spirit. The owner's class event guard is raised for those casts, as it was when the
holder fuelled its own creature.

Regression: `scenarios/pyromancer-fueling-the-fire-allied-pyromancers.json`: a grouped Pyromancer without the talent
casts Ember Touch on the holder's Phoenix, then on the holder's Roaring Pyre, and each time the holder heals the ally
once with 806749 while the ally casts none; the holder casting it on the ally's Phoenix gives no eruption from either
player; the holder on its own Phoenix still erupts.

## Consequences

- Claim 375 is re-proved by the four lot G1 entries of 806747 (`ally_fuels_phoenix`, `ally_fuels_pyre`,
  `holder_on_stranger_phoenix_none`, `holder_on_stranger_pyre_none`).
- An ally's Ember Touch on a holder's creature credits the eruption to the holder.
- No engine file, no shared CoA file and no other class.
