# 0009. Weapon engravings roll on their own weapon's hits; a spell from no hand draws one engraving

- Status: accepted (owner ruling of 2026-12-15, afternoon; replaces the morning ruling of the same day, card Q-rm-3
  C, and supersedes the proc part of the #10466 precedent)
- Date: 2026-12-15
- Decided by: the owner

## Context

Each Weapon Engraving enchants one weapon; the enchant's equip spell aura carries that weapon as cast item, so two
engraved weapons give two aura instances (#10466 and #10467, `rev_20261101_110_runemaster_engraving_per_weapon.sql`
for Air `653225` and Earth `653221`). None of the auras is limited to its weapon (`EquippedItemClass` -1), so with two
engraved weapons each one rolled its proc on every direct damage event: two Ice Engravings `653266` rolled 40% twice
on every hit (#15349). The tooltips say "Your direct damage has a $h% chance", not "this weapon's hits".

On the morning of 2026-12-15 the owner ruled (card Q-rm-3, option C): "Each engraving rolls only on the hits of its
own weapon. For spells that come from no hand, take the roll of the main-hand engraving if there is one", for Ice,
Fire and Air. A first version of this ADR recorded that rule, with an off-hand fallback for spells when the main hand
carried none of the three.

On the afternoon of the same day, after review, the owner settled the model that replaces it: "This subject is
treated like weapon enchantments." A main-hand hit can trigger only the main-hand engraving, an off-hand hit only the
off-hand engraving. A damage event that comes from no hand (a spell such as Runeblade or Primordial Blast): with one
engraving in total, that engraving can trigger; with two engravings, one of the two is drawn at random with equal
weight and its own chance is rolled, never both from one event (with Fire 30% and Ice 40%: 15% Fire, 20% Ice; with
two Ice engravings: 40%). This applies to all six weapon engravings. Decoder, Genesis and Water Runes keep firing
every engraving present ("we keep both effects"). The owner was told that stock weapon enchantments trigger nothing
on spells (`Player::CastItemCombatSpell` is called only for melee and ranged damage classes) and chose to keep spells
triggering engravings.

## Options

- A: keep one roll per engraved weapon on every event (the #10466 side effect): rejected by the owner.
- B: one roll per event whatever the number of engraved weapons: rejected by the owner.
- C: each engraving rolls on its own weapon's hits; damage from no hand rolls the main-hand engraving: the morning
  ruling, replaced.
- D: weapon enchantment model: each engraving rolls on its own weapon's hits; damage from no hand draws one of two
  engravings 50/50 and rolls only that one: chosen.

## Decision

- `RunemasterEngravingRollsForDamageHand` (`src/server/coa/AscensionRunemasterBrand.cpp`) decides, in the proc check
  of the six proc auras listed in `HandBoundEngravings`, whether the aura rolls: Fire `653211` (its own script), Air
  `653225` (its own script), and Ice `653266`, Water `653216`, Arcane `653267` and Earth `653221` through
  `aura_ascension_runemaster_engraving_hand` (`rev_20261215_03_runemaster_engravings_as_weapon_enchants.sql`).
- The engraving's hand is the equipment slot of its cast item: main hand or off hand. An aura without such a cast
  item (a harness fixture) keeps rolling on every event.
- The damage event's hand comes from its weapon attack type (`DamageInfo::GetAttackType`): off hand for an off-hand
  swing and for a spell the engine or a script marks as an off-hand attack (`SPELL_ATTR3_REQUIRES_OFF_HAND_WEAPON`,
  `SPELLVALUE_MELEE_ATTACK_TYPE`); ranged for a ranged attack, where no engraving can sit (the engravings require a
  melee weapon subclass). Main hand for a main-hand swing, a spell with a weapon damage effect, and a spell a script
  marks as a main-hand attack. Every other spell comes from no hand: `Spell` gives every non-off-hand melee spell and
  every magic spell the main-hand attack type, so the attack type alone cannot tell them apart. Runeblade `707146`
  (melee class, school damage) and Primordial Blast `502824` (magic) come from no hand, as the ruling names them.
- From no hand, an engraving whose other hand carries none of the six rolls its own chance. With an engraving on each
  hand, `DrawnEngravingHand` draws one hand per damage event and only that hand's engraving rolls. The draw is the
  single place of the rule. The two proc checks of one event run in sequence on one thread, inside one
  `Unit::GetProcAurasTriggeredOnEvent` loop over one copy of the `ProcEventInfo`, so the draw is kept in a small
  `thread_local` ring keyed by that copy's address, the proc spell, the damage info, the player, the target and the
  tick's game time: the second check of the event reads the first one's draw, and map threads never share a slot. A
  later event matches only if it repeats all six keys in the same tick; two events on the same target from the same
  spell object in one game-time tick can therefore share one draw. The rates and "never both" are unaffected. The
  gameplay harness, which reuses one event object, forgets the draws before each trial
  (`ForgetRunemasterEngravingDraws`).
- "Its own chance" is what the aura rolls alone: the DBC ProcChance with every `SPELLMOD_CHANCE_OF_SUCCESS` (Zenith,
  Master Engraver, the etchings, Flowing Rivers, Earthen Fists), Fire's Expansive Engraver bonus, and Arcane's 5 s
  proc cooldown, applied to the drawn engraving only. A drawn engraving that cannot roll gives nothing for that
  event.
- Water's proc aura `653216` was one shared aura added by `spell_linked_spell` without a weapon. It is now cast per
  engraved weapon by `aura_ascension_runemaster_engraving_per_weapon` from the equip aura `653214`, like Air and
  Earth, and leaves with its weapon's engraving.
- Not per-event procs, unchanged: Air's haste per engraved weapon, Bursting Pulses' cooldown and damage per Earth
  weapon, and the talents that cast engravings directly (Decoder `706523`, Genesis, Water Runes through Hurricane),
  which still fire every engraving present.

## Consequences

- Each hand's swings and abilities roll only that hand's engraving once; ranged attacks roll none, which also
  changes a single-engraving player who makes ranged attacks (they rolled every engraving before).
- A spell rolls one engraving per damage event, and an event is one target hit: with two engravings, each at half its
  chance, and never both from one event. An area spell draws once per target, so one cast can trigger different
  engravings on different targets, as stock weapon enchantments are also rolled per target.
- Water, Arcane and Earth no longer roll on the other hand's swings, nor twice when both weapons carry them.
  Unequipping one of two Water weapons no longer removes the other weapon's Water proc.
- Regression: `apps/coa-gameplay-test/scenarios/runemaster-engraving-own-hand-15349.json` (`aura_proc_rate` gained
  `attack_type` and `item`; `aura_proc_pair_rate` counts first, second, both or none for two auras on one event).
  The haste stacking of `runemaster-air-engraving-dual-wield-10466` and the Bursting Pulses scenarios are unchanged.
