# 0009. Weapon engravings roll on their own weapon's hits

- Status: accepted (owner ruling of 2026-12-15, card Q-rm-3 C; supersedes the proc part of the #10466 precedent)
- Date: 2026-12-15
- Decided by: the owner

## Context

Each Weapon Engraving enchants one weapon; the enchant's equip spell aura carries that weapon as cast item, so two
engraved weapons give two aura instances (#10466 and #10467, `rev_20261101_110_runemaster_engraving_per_weapon.sql`
for Air `653225` and Earth `653221`). None of the auras is limited to its weapon (`EquippedItemClass` -1), so with two
engraved weapons each one rolled its proc on every direct damage event: two Ice Engravings `653266` rolled 40% twice
on every hit (#15349). The tooltips say "Your direct damage has a $h% chance", not "this weapon's hits".

On 2026-12-15 the owner ruled (card Q-rm-3, option C): "Each engraving rolls only on the hits of its own weapon. For
spells that come from no hand, take the roll of the main-hand engraving if there is one." The card stated that the
decision covers the Ice, Fire and Air engravings.

## Options

- A: keep one roll per engraved weapon on every event (the #10466 behaviour): rejected by the owner.
- B: one roll per event whatever the number of engraved weapons: rejected by the owner.
- C: each engraving rolls on its own weapon's hits; damage from no hand rolls the main-hand engraving: chosen.

## Decision

- `RunemasterEngravingRollsForDamageHand` (`src/server/coa/AscensionRunemasterBrand.cpp`) decides, in the proc check
  of Fire Engraving `653211`, Ice Engraving `653266` (new script `aura_ascension_runemaster_ice_engraving`, bound in
  `rev_20261215_01_runemaster_ice_engraving_own_hand.sql`) and Air Engraving `653225`, whether the aura rolls.
- The engraving's hand is the equipment slot of its cast item: main hand or off hand. An aura without such a cast
  item (a harness fixture) keeps rolling on every event.
- The damage event's hand comes from its weapon attack type (`DamageInfo::GetAttackType`): off hand for an off-hand
  swing and for a spell the engine or a script marks as an off-hand attack (`SPELL_ATTR3_REQUIRES_OFF_HAND_WEAPON`,
  `SPELLVALUE_MELEE_ATTACK_TYPE`); ranged for a ranged attack, where no engraving can sit (the engravings require a
  melee weapon subclass). Main hand for a main-hand swing, a spell with a weapon damage effect, and a spell a script
  marks as a main-hand attack. Every other spell comes from no hand: `Spell` gives every non-off-hand melee spell and
  every magic spell the main-hand attack type, so the attack type alone cannot tell them apart. Runeblade `707146`
  (melee class, school damage) and Primordial Blast `502824` (magic) come from no hand, as the ruling names them.
- Open case, implemented and kept in `OffHandEngravingStandsInForMainHand`: with no Fire, Ice or Air engraving on the
  main-hand weapon, damage from no hand rolls the off-hand engraving, so a single engraving keeps its spell rolls. The
  controller asks the owner whether this stays.
- Water `653214`, Arcane `653267` and Earth `653221` are outside the ruling and unchanged.

## Consequences

- Two engraved weapons no longer double the proc rate: each hand's swings roll their own engraving once, spells roll
  one engraving.
- A single engraving no longer rolls on the other hand's swings.
- Talent triggers that cast the engravings directly (Decoder `706523`, Genesis, Water Runes through Hurricane) are
  unchanged.
- Regression: `apps/coa-gameplay-test/scenarios/runemaster-engraving-own-hand-15349.json` (`aura_proc_rate` gained
  `attack_type` and `item`). The haste stacking of `runemaster-air-engraving-dual-wield-10466` is unchanged.
