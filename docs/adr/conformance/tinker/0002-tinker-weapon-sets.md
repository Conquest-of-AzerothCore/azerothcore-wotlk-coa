# 0002. Tinker weapon sets

- Status: accepted
- Date: 2026-12-05
- Mentor rulings: to be assigned

## Context

The scaffolded Tinker (`class_id` 28, `ChrSpecs.dbc` class token `TINKER`) class file arms the character with item
`72038` ("Ascension Appearance 72038" / Placeholder 1H Axe, subclass 0, skill 44) in slot 15 and alternate `450021`
(subclass 3 gun, placed in slot 15), with no ranged weapon in slot 17 and no `ranged_hit_rating`. Owner rule O-10
requires a researched weapon table per specialization before any counted pair ([ADR
0681](../../0681-a-specialization-wears-its-own-weapon-set.md)). The class has three `CharacterAdvancement`
(`ClassType` 30) specialization tabs, `73` Firearms, `74` Invention and `75` Mechanics, plus tab `87` (`Class`);
`ChrSpecs.dbc` rows `49` `FIREARMS` "Demolition", `50` `MECHANICS` "Mechanics" and `51` `INVENTION` "Invention".

## Options

- One reference weapon with alternates (the scaffold shape): uses prop item `72038`, puts the gun alternate in the
  wrong slot (15), and never equips a ranged weapon for spells without a gun requirement (`Mechsuit: Laser Beam`,
  `Gatling Gun`, `Makeshift Dynamite` ranks 2-7).
- Distinct main-hand weapon per specialization (e.g., 2H staff `2535` for Mechanics/Invention per Sidekick's Mechanics
  note and one live Demolition log): fails `Makeshift Dynamite` ranks 2-7 (`504589`-`504593`, `572888`), whose DBC
  `EquippedItemInventoryTypeMask` `2105344` (`(1<<13)|(1<<21)`, one-hand or main-hand weapon) excludes inventory type
  17 (2H staff) and inventory type 26 (gun) in both `Player::HasItemFitToSpellRequirements` and `profile.unfit_reason`.
- One weapon set per specialization (ADR 0681), mapped by the advancement tab, each carrying a clean one-handed mace
  in slot 15 and a clean gun in slot 17, with slot 16 empty.

## Decision

`classes/tinker.json` holds three `weapon_sets`:

| Set | Tab | Main hand | Off hand | Ranged |
|---|---|---|---|---|
| Demolition (default) | 73 Firearms | 2524 Truncheon (1H mace, inv 21, skill 54) | none | 3025 BKP 42 "Ultra" (gun, inv 26, skill 46) |
| Mechanics | 75 Mechanics | 2524 Truncheon (1H mace, inv 21, skill 54) | none | 3025 BKP 42 "Ultra" (gun, inv 26, skill 46) |
| Invention | 74 Invention | 2524 Truncheon (1H mace, inv 21, skill 54) | none | 3025 BKP 42 "Ultra" (gun, inv 26, skill 46) |

Sources:

- Specialization texts (`ChrSpecs.dbc`, server set `/srv/coa/server-data/dbc`): 49 `FIREARMS` "Demolition" (icon
  `INV_Musket_04`, Agility/Intellect) "Detonate powerful explosives, launch rockets, and build deadly contraptions to
  sow chaos and destruction amongst your enemies."; 50 `MECHANICS` "Mechanics" (Agility/Intellect) "Upgrade your
  turrets and clockwork allies while collecting scrap to build a jet-fueled mechsuit, unlocking enhanced abilities.";
  51 `INVENTION` "Invention" (Intellect) "Heal yourself and allies with a vast array of nanobots and modules, and build
  powerful beacons to empower your allies." None names a melee weapon; Demolition's token and icon name firearms/musket.
- DBC requirements (`EquippedItemClass`/`EquippedItemSubClassMask`/`EquippedItemInventoryTypeMask`, 324 obtainable
  ranks across all 4 `CharacterAdvancement` tabs, `AscensionSpellProgressionData.h`, `AscensionCustomClassData.h`
  `ClassSpells`, `Gatling Gun` `500213`/`500577` and `Gear Grind` `504594`):
  - Base `ClassSpells` (every specialization): `Scrap Shot` (`500549`, `500556`-`500561`, 7 ranks), `Aether
    Augmentation` `653130`, `Piercing Augmentation` `653234`, `Explosive Augmentation` `653236` and `Magic Augmentation`
    `653242` require class 2, mask 8 (gun only); `Auto Shot` `75` requires class 2, mask 262156 (bow/gun/crossbow);
    `Spanner Smash` (`805351`, `805651`-`805656`, 7 ranks) requires class 2, mask 173555 (any melee weapon) in the main
    hand (`AttributesEx3` `0x400`); stock `Block` `107` requires class 4, mask 96 (shield/buckler).
  - Tab 73 (`Firearms`): `Tracer Augmentation` `653245` requires class 2, mask 8 (gun only). `Rocket Barrage` `805314`
    (mask 262156) carries `EquippedItemClass` -1 and is inert.
  - Tab 74 (`Invention`): `Stim Augmentation` `653239` ("Add a Stim Augmentation to your gun") requires class 2, mask 8
    (gun only). `Combat Symbiosis` `805305`, `Rejuvenating Gadget` `805306`, `Build: Battery Recharge Station` `805308`
    and `Build: Noise Box` `807723` carry mask 96 with `EquippedItemClass` -1 and are inert.
  - Tab 75 (`Mechanics`): `Makeshift Dynamite` rank 1 `504527` carries mask 8 with `EquippedItemClass` -1 (inert), and
    ranks 2-7 (`504589`-`504593`, `572888`) require class 2, mask 0, `EquippedItemInventoryTypeMask` `2105344`
    (`(1<<13)|(1<<21)`, one-hand or main-hand weapon) while dealing Ranged Weapon Damage (`DmgClass` 3, `Attributes`
    `0x12` = `USES_RANGED_SLOT`, so `attack_hand` resolves to `ranged`). `RepairedRangedInventoryMask`
    (`AscensionClassMechanics.cpp:1031-1045`) skips `subclassMask == 0`, so the `2105344` mask stays live on the server
    and excludes a 2H staff (inv 17) and a gun (inv 26); the main-hand 1H mace satisfies it. `Mechsuit: Laser Beam`
    (`805372`-`807291`, 6 ranks) and `Gatling Gun` (`500213`/`500577`, transforming `Scrap Shot` in Mechsuit) have
    `EquippedItemClass` -1, `DmgClass` 3 and `USES_RANGED_SLOT`, rolling Ranged Weapon Damage from the gun. `Augmentor`
    `801821` (mask 8) carries `EquippedItemClass` -1 (inert). `Gear Grind` helpers `505160`/`505161` have their stale
    DBC weapon requirements cleared at load (`AscensionTinkerContracts.cpp:96-109`); `Stim Augmentation` triggered
    spells have their stale mask `173555` cleared at load (`AscensionTinkerAugmentations.cpp:422-431`).
  - Tab 87 (`Class`): no rank has an `EquippedItemClass` requirement.
  - No Tinker talent requires a weapon type other than a gun or any melee main hand (zero extra sets needed).
- Squidbots (`Zyth45/mod-playerbots`, branch `coa`, local `~/CoaServer/slots/s2/parked-modules/mod-playerbots`):
  `CoaSpecStrategies.h:130-132` marks all three specs `"ranged"` (`Demolition` default DPS, `Invention` Heal,
  `Mechanics` DPS); `CoaSpecStatWeights.h:231,236,339-341` gives `Demolition` and `Mechanics` `STATS_TYPE_RANGED_DPS`
  `10.0f` and weapon shapes `Demolition` `"ranged"`, `Invention` `"ranged"`, `Mechanics` `"caster"` (`needsThrown`
  false for all three; none is `"shield"`, so `StatsWeightCalculator.cpp:768-771` penalizes off-hand shields by 0.1x);
  `playerbots_coa_rotations.sql` `tinker-mechanics` opens with `Scrap Shot`, `Makeshift Dynamite` and `Mechsuit: Laser
  Beam`.
- Sidekick snapshot (`~/CoaServer/reference/snapshots/sidekick/data.js`): `coaWeapons.Tinker.Demolition` and
  `coaWeapons.Tinker.Invention` both `"Ranged"` (high; Tracer/Stim Augmentation require a gun) and `coaSpecGuides`
  Invention names `"Gun (ranged)"`. `coaWeapons.Tinker.Mechanics` claims `"Caster — no weapon-damage abilities in the
  kit"`, which is contradicted by DBC (`Makeshift Dynamite`, `Mechsuit: Laser Beam`, `Gatling Gun`, `Scrap Shot`),
  Squidbots (`STATS_TYPE_RANGED_DPS = 10.0f`) and live combat logs.
- Live combat logs (`~/Projects/coa-log-history`, 29 Tinker players across 37 logs): `ENCHANT_APPLIED` lines confirm
  gun augmentations in all three specs — Demolition (`Mattxplode`, `Sknk`, `Falkenstedt`, `Musette` applying
  Explosive/Piercing/Tracer Rounds to guns), Mechanics (`Elfbar`, `Madhandy`, `Metatronic` applying Piercing Rounds to
  guns while casting `Makeshift Dynamite`, `Gatling Gun`, `Mechsuit: Laser Beam`, `Scrap Shot` and `Spanner Smash`) and
  Invention (`Slipigadget`, `Backeinstein`, `Greasytinks` applying Stim Rounds to guns). Zero level-60 Tinkers blocked
  a swing (only two single blocks from two low-level characters).
- Live starter equipment (`AscensionCustomClassData.h:1743-1744`, `rev_20260911_01_live_starter_templates.sql:35,63`):
  slot 15 `431911` Old Wrench (1H mace, subclass 4, inv 13, ilvl 3) and slot 17 `484365` Singed Musket (gun, subclass
  3, inv 26, ilvl 3), slot 16 empty. `StarterKits` (`AscensionCustomClassData.h:1566`) similarly pairs `2000048` Worn
  Spanner (1H mace, inv 21) and `484364` Old Rifle (gun, inv 26). Both starter guns and wrenches are rejected as ilvl 3.
- Proficiencies: `AscensionLiveBaselineData.h:997-1008` grants One-Handed Axes `196` (44), Two-Handed Axes `197` (172),
  One-Handed Maces `198` (54), Two-Handed Maces `199` (160), Polearms `200` (229), Staves `227` (136), Guns `266` (46),
  Daggers `1180` (173), Mail `8737`, Leather `9077`, Cloth `9078` and Shield `9116` (433); `ClassProficiencies`
  (`AscensionCustomClassData.h:1479-1485`) grants `198`, `200`, `266` and the armors/shield. Guns `266` is the only
  ranged proficiency; Swords and Dual Wield `674` are absent from both lists.
- Items (`data/sql/base/db_world/item_template.sql`, `Item.dbc`, `ItemAddon.dbc` fields 1/38/39 per
  `AscensionItemAddonFile.h`, and effective world DB values already measured in finished class files): Quality 1, all
  `stat_type` and `spellid` 0, `AllowableClass` -1, `AllowableRace` -1, `Flags` 0, `FlagsExtra` 0, `RandomProperty` 0,
  `RandomSuffix` 0, `ScriptName` empty, `ItemAddon.dbc` PvE Power 0 and PvP Power 0:
  - `2524` Truncheon (2/4, inv 21, ilvl 34, req 29): `34.61-55.4`, `2500` ms, norm `2.4` (`sun_cleric.json`; base SQL
    `29-54`; confirmed in RAM `acore_world.item_template` at apply: 34.61-55.4, 2500 ms, req 29).
  - `3025` BKP 42 "Ultra" (2/3, inv 26, ilvl 36, req 31): `27.0-51.0`, `2100` ms, norm `2.8` (`witch_hunter.json`; base
    SQL `27-51`; confirmed in RAM `acore_world.item_template` at apply: 27-51, 2100 ms, req 31).
  - Rejected: scaffold props `72038` and `450021`; level-60 Q1 gun `30758` Aldor Guardian Rifle (PvE Power 45 in
    `ItemAddon.dbc`) and Q1 mace `30754` Ancient Bone Mace (PvE Power 48 in `ItemAddon.dbc`); ilvl 3 starters `431911`
    and `484365`.
- Unsourced: exact level-60 items; exact 1H mace pick `2524` Truncheon (`2028` Hammer inv 13 from `primalist.json` /
  Guardian also satisfies every check); exact gun pick `3025` BKP 42 "Ultra" (`3024` BKP 2700 "Enforcer" ilvl 26 is
  also clean); empty off-hand vs shield (no Tinker spell needs a shield).

`default_weapon_set` is `Demolition`. `weapon` equals its main hand (`2524`, skill line 54). `alternate_weapons` and
`off_hand_weapons` are empty. `skill_lines` becomes `[54, 99, 100, 102]` (replacing scaffold `44` Axes with `54`
Maces; `with_weapon_set` adds `46` Guns at measurement time). `ratings` should also include `ranged_hit_rating: 10000`
(matching `ranger.json:29`) so ranged shots do not miss.

`spell_weapon_sets` maps every rank of the class spells in tabs `73` (`Demolition`, 40 CA rows / 53 CA+progression
ranks), `74` (`Invention`, 39 CA rows / 51 ranks) and `75` (`Mechanics`, 43 CA rows / 62 ranks), computed via
`values.armed_for` with no remap; tab `87` (`Class`, 36 CA rows / 55 ranks) and `extra_spells` take the default set
(`Demolition`, not listed). Across all 324 obtainable Tinker ranks tested against `profile.weapon_set_unfit_reason`,
0 ranks are unfit.

## Consequences

- Every Tinker spell rank (including `Scrap Shot`, `Auto Shot`, all six Gun Augmentations, `Spanner Smash`, `Makeshift
  Dynamite` ranks 1-7, `Mechsuit: Laser Beam` and `Gatling Gun`) fits its specialization's weapon set and resolves
  `attack_hand` to `ranged` (`3025`) for ranged abilities and `main_hand` (`2524`) for `Spanner Smash`.
- Quality 1 items with no stats, spells, random properties or PvE/PvP Power keep every weapon-damage and spell-power
  reading uncontaminated; item levels 34-36 enter no class 28 formula.
- Applied 2026-12-05: RAM `item_template` rows for `2524` and `3025` match the table (no fallback needed; `ItemAddon.dbc`
  PvE/PvP Power 0 for both). Naked runs for `Demolition`, `Mechanics` and `Invention` passed with both equip steps
  (slot 15 + slot 17) and identical readings: attack_power 285, ranged_attack_power 236, spell_power 0, stats 59/126/92/68/65,
  skills 54/99/100/102 (and 46) 300; `reference_stats` filled from them. `ranged_hit_rating` 10000 added; `spell_weapon_sets`
  holds 166 ranks (Demolition 53, Invention 51, Mechanics 62), 0 unfit.
- If the owner changes an unsourced item choice (e.g., `2028` instead of `2524`, or adding an off-hand shield), only
  that item changes, and the naked run and pair repeat.
