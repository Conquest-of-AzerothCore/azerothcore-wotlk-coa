# 0002. Venomancer weapon sets

- Status: accepted
- Date: 2026-11-30

## Context

The scaffold armed the Venomancer (class 29) with placeholder items: a bow in the main-hand slot and a one-hand mace as
the alternate. Owner ruling O-10 of the Witch Hunter pass requires a researched weapon table per specialization
instead of the scaffold placeholder (Sun Cleric ADR 0001).

Nothing in the data names a weapon per specialization:

- Proficiencies: the class 29 rows of `AscensionLiveBaselineData.h` `Proficiencies` (lines 1009-1020) grant One-Handed
  Maces `198` (skill `54`), Two-Handed Maces `199` (`160`), Polearms `200` (`229`), Staves `227` (`136`), Bows `264`
  (`45`), Daggers `1180` (`173`), Wands `5009` (`228`), Crossbows `5011` (`226`), Fist Weapons `15590` (`473`) and
  the armor skills `413`, `414` and `415`. No sword or axe skill is granted. The class 29 `Spells` rows grant Dual Wield
  `674` (line 276) and Wand `5019` (line 280).
- `Spell.dbc`: over the 269 spells of the class map, only Block `107`, Parry `3124`, Throw `2764`, Shoot `3018` and
  Wand `5019` carry an `EquippedItemClass`. No Venomancer ability requires a weapon type.
- Squidbots (`Zyth45/mod-playerbots`, branch `coa`) gives roles and stat weights per Venomancer specialization but no
  weapon type.
- The combat log archive stores no class or weapon per player. The weapon names of `ENCHANT_APPLIED` lines from one
  player who cast Fortitude abilities over 2026-05-16 to 2026-08-31 show a two-hand mace (Sulfuras, Hand of Ragnaros
  `17182`, the most frequent and the latest), a weapon named as a staff, a hammer, and two weapons at once on
  2026-08-09 to 2026-08-11 (dual wield). Only `17182` is in the base item table. The specialization at each date is
  unknown.

## Options

- One reference weapon with alternates (the scaffold shape). Rejected by O-10.
- One weapon set per specialization ([ADR 0681](../../0681-a-specialization-wears-its-own-weapon-set.md)), with items
  chosen by the owner on the research above. Chosen.

## Decision

Owner ruling O-4 (2026-11-30) sets the reference weapons: Fortitude a two-hand mace, `2533` War Maul; Venom a staff,
`2535` War Staff, with the wand `5239` Blackbone Wand; Stalking two daggers, `2534` Rondel, and also a staff set with
`2535` ("a staff is fine too"); Vizier a staff, `2535`. `classes/venomancer.json` holds five `weapon_sets`:

| Set | Main hand | Off hand | Ranged |
|---|---|---|---|
| Fortitude | 2533 War Maul (2H mace, skill 160) | none | none |
| Venom | 2535 War Staff (staff, skill 136) | none | 5239 Blackbone Wand (wand, skill 228) |
| Stalking (default) | 2534 Rondel (dagger, skill 173) | 2534 Rondel (dagger, skill 173) | none |
| Stalking Staff | 2535 War Staff (staff, skill 136) | none | none |
| Vizier | 2535 War Staff (staff, skill 136) | none | none |

Research basis for the ruling:

- Fortitude: the logged player's most frequent and latest weapon is a two-hand mace; skill `160` is granted.
- Venom: a caster role with Intellect weights (Squidbots); Wand `5019` and skill `228` are granted; a staff appears in
  the log; Bloodmage and Cultist pair the same staff and wand.
- Stalking: the only hint is the dual-wield pair of 2026-08-09 to 2026-08-11; Dual Wield `674` and skill `173` are
  granted. The second, staff set follows the owner's ruling.
- Vizier: a healer role and the granted staff skill; no log or Squidbots weapon data.

Items: the rows are the ones verified for earlier classes, and the class file copies their item entries verbatim
(Primalist ADR 0001 for `2533` and `5239`, Bloodmage ADR 0001 for `2535` and `2534`, Ranger ADR 0002 for `2534`). All
are `Quality` 1 with no stat or spell:

- `2533` War Maul (`Item.dbc` 2/5, inv 17): `84.53-119.41`, `3300` ms, norm `3.3`, skill `160`.
- `2535` War Staff (`Item.dbc` 2/10, inv 17): `84.53-119.41`, `3300` ms, norm `3.3`, skill `136`.
- `2534` Rondel (`Item.dbc` 2/15, inv 13): `28.46-45.46`, `1600` ms, norm `1.7`, skill `173`.
- `5239` Blackbone Wand (`Item.dbc` 2/19, inv 26, slot 17): `39-74` shadow, `1600` ms, norm `2.8`, skill `228`.

`default_weapon_set` is `Stalking`. `weapon` equals its main hand (`2534`); `alternate_weapons` and `off_hand_weapons`
are empty. `skill_lines` is `[48, 103, 104, 105, 173, 499]`: the scaffold's bow skill `45` left with the placeholder
bow, and `with_weapon_set` adds each set's own weapon skill. No set needs `weapon_set_spells`: Dual Wield `674` is a
class 29 baseline spell.

`spell_weapon_sets` maps 266 ranks by their `CharacterAdvancement.dbc` tab: 64 to `Fortitude` (tab 78), 62 to `Venom`
(tab 76), 81 to `Stalking` (tab 77) and 59 to `Vizier` (tab 92). The class-wide tab `87` and the `extra_spells` ranks
stay on the default. No rank is unfit for its set (`weapon_set_unfit_reason`). No rank maps to `Stalking Staff`; a
behaviour, proc or trigger entry reaches it through its own `weapon_set`.

An exploratory naked run (one scenario per set, 2026-11-30) passed in all five sets with no `EQUIP_ERR` line, the
off-hand daggers included. The measured base state is equal in every set except the weapon: attack power 238, ranged
attack power 43, spell power 0, weapon skills 300, minimum weapon damage 140.63 with the two-hand items and 55.66 with
the daggers. `reference_stats` comes from the default `Stalking` set.

## Consequences

- A Fortitude, Venom or Vizier entry is measured with its specialization's two-hand weapon, a Stalking entry with two
  daggers; class-wide and `extra_spells` entries use the daggers.
- The Venom set is the only set with a ranged weapon, so a Shoot or Wand clause is measured there.
- Exact level 60 items stay unsourced: the sets fix the weapon type, not an item a level 60 player would carry. If the
  owner changes an item, only that item changes, and the naked run and the pair repeat.
