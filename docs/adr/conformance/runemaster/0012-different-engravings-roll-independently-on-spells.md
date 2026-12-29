# 0012. Two engravings of different elements roll independently on damage from no hand

- Status: proposed (ruling of 2026-12-19 by IvanU from the CoA live game, for owner review; supersedes, for two
  engravings of different elements, the 50/50 draw of Runemaster ADR 0009)
- Date: 2026-12-19
- Decided by: IvanU (contributor), pending the owner's confirmation in review

## Context

Runemaster ADR 0009 treats weapon engravings like weapon enchantments: a main-hand hit rolls only the main-hand
engraving, an off-hand hit only the off-hand one. For damage from no hand (a spell such as Primordial Blast or
Runeblade) with an engraving on each weapon, it draws one hand 50/50 and rolls only that hand's engraving, so Fire
30% and Ice 40% become 15% Fire and 20% Ice and never both from one event. The draw was chosen because two Ice
Engravings rolled 40% twice on every hit (#15349).

On the CoA live game, as reported on 2026-12-19, casting a Weapon Engraving puts it on the main hand; casting the
same engraving again refreshes that enchant, and casting a different engraving puts it on the other weapon. Two of
the same element on both weapons is reachable only by moving a weapon to the bags, which is accepted. Two different
engravings do not interfere: each rolls its own chance and both can trigger from the same spell. The tooltips say
"Your direct damage has a $h% chance", per engraving.

The class's first-pass reviewer checked this against Ascension live combat logs (reported 2026-12-19): two different
engravings rolled independently at full chance on spells and regularly triggered together from one cast, also under
Zenith, with no 50/50 split. Live also let two of the same engraving roll twice (consistent with Bursting Pulses
rewarding Earth on each weapon); the reviewer endorsed keeping the 50/50 draw for that case only, as the safeguard
against the #15349 double roll.

## Options

- A: keep the 50/50 draw for every pair (ADR 0009): a second, different engraving halves the first one's chance.
- B: roll every engraving independently, including two of one element: brings back the #15349 double roll.
- C: two different elements roll independently; two of one element keep the 50/50 draw: chosen.

## Decision

- `RunemasterEngravingRollsForDamageHand` (`src/server/coa/AscensionRunemasterBrand.cpp`) keeps the hand rule of
  ADR 0009 for main-hand, off-hand and ranged damage. For damage from no hand, an engraving rolls its own chance
  unless the other hand's weapon carries the same proc aura (`HasSameEngravingOnHand`); only then does
  `DrawnEngravingHand` draw one hand per event, as before.
- Its own chance is unchanged: the DBC ProcChance with every `SPELLMOD_CHANCE_OF_SUCCESS`, Fire's Expansive Engraver
  bonus and Arcane's 5 s proc cooldown.
- Where an engraving lands when cast (main hand first, a different element on the other weapon) is the client's
  item targeting and is not changed here.

## Consequences

- With two different engravings, a spell rolls each at its full chance: Fire 30% and Ice 40% give 18% Fire only,
  28% Ice only, 12% both and 42% none per damage event. A dual-wield Runemaster gains engraving procs on spells
  compared with ADR 0009; a single engraving is unchanged.
- Two of one element (two Ice) still give 20% + 20% and never both.
- Melee and ranged attacks are unchanged.
- Regression: `apps/coa-gameplay-test/scenarios/runemaster-engraving-own-hand-15349.json` now expects the full chance
  of each different-element engraving on Primordial Blast and Runeblade, the independent pair rates, and with Zenith
  `both` = 100; the two-Ice draw assertions are unchanged.
