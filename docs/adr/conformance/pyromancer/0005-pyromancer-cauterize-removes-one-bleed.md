# 0005. Pyromancer Cauterize removes one bleed per cast

- Status: accepted
- Date: 2026-12-07
- Mentor rulings: M-2a-3 (fix note C2/02, confirmed defect, G-37, on the condition that no engine file changes)

## Context

Cauterize 560749 (Pyromancer claim 110): "Cauterize an ally's wound, removing 1 bleed effect from them." (Spell.dbc,
`/srv/coa/server-data/dbc`, sha 4e4ed9ba). Effect 0: SPELL_EFFECT_DISPEL_MECHANIC (108), MiscValue 15 (bleed),
BasePoints 0, DieSides 1, so the value is 1. Effect 1: SPELL_EFFECT_DUMMY (3), MiscValue 4.

`Spell::EffectDispelMechanic` (`SpellEffects.cpp`) queues every aura of the mechanic and stops after the first only
when the effect's raw `BasePoints` is 1 (its comment: "spell only removes 1 bleed effect"). 560749's raw BasePoints is
0, and no class contract or script existed for it. Lot C2 measured Rend 772 and Rupture 1943 on an ally, both gone
after one cast, in both runs of its pair. Live logs (27 of 74 casts remove a debuff) always show exactly one removal
per cast, including a target with two bleeds (Primal Shred 504684 removed by one cast, Torn to Shreds 560313 by the
next).

## Options

- Change the engine's branch (for example test the computed value): forbidden by the ruling, and it would change
  every spell that uses SPELL_EFFECT_DISPEL_MECHANIC.
- A class spell script that removes one bleed itself: duplicates the engine's loop.
- Set what the engine's existing branch tests in the class contract: `BasePoints = 1` on 560749 effect 0.

## Decision

The third option. `ApplyContracts` (`AscensionPyromancerContracts.cpp`) sets 560749 effect 0 `BasePoints` to 1; the
engine's existing one-bleed branch then stops after the first bleed it queues. The order is the engine's (the target's
owned auras as the engine iterates them); no priority is added.

Nothing else reads that value: no server code names 560749 apart from its trainer row, its custom class data row and
the spellbook notification data, which do not read effect points; `EffectDispelMechanic` ignores the computed amount
(now 2 instead of 1); the tooltip is a literal "1". Effect 1 (dummy, MiscValue 4) has no server handler: no script or
class code names 560749, and `Spell::EffectDummy` has no generic use of MiscValue. Its purpose is unknown and it is
unchanged.

Regression: `scenarios/pyromancer-cauterize-one-bleed.json`, level 60. A grouped ally carries Rend 772 from one
creature and Rupture 1943 from another, plus Curse of Weakness 702 (no mechanic). `carried_aura_count` over the two
bleeds reads 1 after one cast and 0 after a second; which bleed goes first is not asserted. Control: Curse of Weakness
is still there after both casts. The defect reads 0 after the first cast.

## Consequences

- Claim 110 (`560749 one_bleed`) expects one removal per cast; lot C2b re-proves it.
- Only the Pyromancer's contracts file changes; no engine file and no other class.
