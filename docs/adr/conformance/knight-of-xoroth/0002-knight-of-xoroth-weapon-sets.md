# 0002. Knight of Xoroth weapon sets

- Status: accepted
- Date: 2026-12-02
- Mentor rulings: M-1-C1, M-1-C2, M-1-C3, M-1-C4

## Context

The Knight of Xoroth (class 17, `ChrSpecs.dbc` class token `FLESHWARDEN`) has no class file yet. Owner rule O-10
requires a researched weapon table per specialization before any counted pair ([ADR
0681](../../0681-a-specialization-wears-its-own-weapon-set.md)). The class has three `CharacterAdvancement` (`ClassType`
19) specialization tabs, `45` War, `46` Hellfire and `47` Defiance, plus tab `87` (`Class`); `ChrSpecs.dbc` rows `18`
`WAR`, `16` `HELLFIRE` and `17` `DEFIANCE`.

## Options

- One reference weapon with alternates (the scaffold shape): a spell without a DBC requirement never leaves the first
  weapon, so Shieldgore would never see a shield.
- One weapon set per specialization (ADR 0681), mapped by the advancement tab, War and Hellfire wearing the same item.

## Decision

`classes/knight_of_xoroth.json` holds three `weapon_sets`:

| Set | Tab | Main hand | Off hand | Ranged |
|---|---|---|---|---|
| War (default) | 45 | 2531 Great Axe (2H axe, skill 172) | none | none |
| Hellfire | 46 | 2531 Great Axe (2H axe, skill 172) | none | none |
| Defiance | 47 | 2027 Scimitar (1H sword, skill 43) | 2451 Crested Heater Shield (shield, skill 433, block value 23) | none |

Sources:

- Specialization texts (`ChrSpecs.dbc`, `/srv/coa/server-data/dbc`): 18 "Butcher your enemies with savage slashes and
  brutal cleaves, tearing through flesh as a relentless, blood-soaked juggernaut"; 16 "Beckon forth hellfire from the
  distant world of Xoroth to incinerate enemies with powerful burst attacks as an effective melee fire hybrid"; 17
  "Command an army of Xorothian demons to both augment your own prowess in battle, and defend your allies, as a
  juggernaut from hell". None names a weapon.
- DBC requirements (`EquippedItemClass`/`EquippedItemSubClassMask`/`EquippedItemInventoryTypeMask`):
  - Tab 47: Shieldgore `804353` (ranks `806869`-`806874`) requires class 4, mask 64, inventory mask 16384 (shield) and
    scales with block value; the talent `301302` replaces Infernal Strike `801016` by it
    (`AscensionTalentReplacementData.h:34`, whose second field 17 is the `ChrSpecs` Defiance row).
  - Tab 45: Gore `805555` requires any melee weapon (class 2, mask 173555) in the main hand (`AttributesEx3` 0x400);
    the base spells Infernal Strike `501511`, Sever `500904`, Skulltaker `800168` and Meatsaw `501508` require the same.
  - Tab 46: Hellmaw `806965` requires any melee weapon.
  - Inert hints: Legion Strength `572370`, Mutilation `805695` and Render `704951` (tab 45), Burning Power `500004`,
    Flamewrath, Rain of Chaos `704452` and Seething Strikes `300375` (tab 46) carry mask 1378 (two-handed axe, mace,
    polearm, sword, staff) with `EquippedItemClass` -1; the server ignores the mask for class -1
    (`Item.cpp:894`), so these are the only data pointing at a two-hander. Forgefiend's Bulwark `801065` (mask 354,
    inventory mask 131072) and Pestilent Retaliation `704971` (mask 64) are the same inert kind in tab 47.
  - Tab 87: Chains of Malice `803185` (mask 1024, class -1) is inert; no tab-87 rank has a class requirement.
- Live starter equipment (`LiveStarterItems`, `AscensionCustomClassData.h:1635-1639`, class 17): slot 15 629983 Charred
  Blade (class 2, subclass 8: two-handed sword, inventory type 17, `rev_20260911_01_live_starter_templates.sql:123`),
  no off hand; kit armor 2000022-2000024 (plate).
- Proficiencies: the class 17 live baseline `Proficiencies` (`AscensionLiveBaselineData.h`) holds Axes 196 (skill 44),
  Two-Handed Axes 197 (172), Maces 198 (54), Two-Handed Maces 199 (160), Polearms 200 (229), One-Handed Swords 201 (43),
  Two-Handed Swords 202 (55), Bows 264 (45), Crossbows 5011 (226) and Shield 9116 (433); no Daggers, Staves or Fist.
  `ClassProficiencies` (`AscensionCustomClassData.h`) holds Two-Handed Axes 197 and One-Handed Swords 201 only, plus the
  armors; it does not hold Shield 9116 (the baseline does).
- Sidekick snapshot (`~/CoaServer/reference/snapshots/sidekick/data.js`, `coaWeapons["Knight of Xoroth"]`): War and
  Hellfire "Melee weapon, no specific type" (medium); Defiance "no weapon requirement, we don't guess" (unknown). Its
  Defiance text states "Shieldgore generates 2 Demonfire and requires a shield". Its War rotation note describes a "2H
  %-weapon/attack power striker". Squidbots (Zyth45/mod-playerbots branch `coa`, commit `a3efaa8d79`,
  `src/Ai/Coa/CoaSpecStatWeights.h:302-304`, M-1-C1) gives War (spec 18) and Hellfire (spec 16) the weapon shape
  `twoHand` and Defiance (spec 17) `shield`.
- Items (effective world database as recorded in the Cultist and Starcaller ADRs; Quality 1, all `stat_type` and
  `spellid` 0, `AllowableClass` -1, not Monster props; figures are the effective ones in the class files):
  - `2531` Great Axe (2/1, inv 17, ilvl 44, req 39): `90.86-127.3`, `3600` ms, norm `3.3` (Cultist item).
  - `2027` Scimitar (2/7, inv 13, ilvl 19, req 14): `17.25-28.75`, `2300` ms, norm `2.4` (Witch Hunter, Felsworn,
    Reaper and Starcaller item).
  - `2451` Crested Heater Shield (4/6, inv 14, ilvl 50, req 45, armor 1093, block 23): read from `item_template` of
    the effective world database on 2026-12-02 (Quality 1, `stat_type1..10`, `spellid_1..5`, `RandomProperty` and
    `RandomSuffix` all 0, `AllowableClass` -1, no `ScriptName`, no `item_template_coa` row, no pending SQL touching
    it). Chosen over `2129` Large Round Shield (4/6, ilvl 4, armor 41, block 1; the Cultist, Sun Cleric and Starcaller
    shield) because Shieldgore scales with block value and a block value of 1 makes every such reading a rounding
    edge. Other clean Quality 1 candidates read the same day: `2448` Heavy Pavise (req 32, block 14), `17190` and
    `2444` Ornate Buckler (req 42 and 45, block 20 and 23).
- The two-hander and shield shapes are sourced by Squidbots (M-1-C1). The type within two-handers is neutral for
  conformance: no class 17 code reads a weapon subclass (the only item read in `AscensionXoroth*.cpp` is
  `GetShieldBlockValue`, `AscensionXorothContracts.cpp:579`), no class 17 tooltip names a weapon type, and normalised
  speed 3.3 is the same for every two-hander. The axe is allowed by both `ClassProficiencies` (197) and the live
  baseline; the live starter 629983 Charred Blade (2H sword) stays the recorded alternative.
- Unsourced: exact level-60 items; the axe rather than a sword, mace or polearm among two-handers (mask 1378 accepts
  all four; no clean sword with measured effective figures exists in the class files); the Defiance one-hander type
  (any melee works, the sword is in both proficiency lists).

`default_weapon_set` is `War`, the shape of the live starter (a two-hander, no shield). `weapon` equals the War main
hand (`2531`, skill line 172). `alternate_weapons` and `off_hand_weapons` are empty. `skill_lines` is
`[64, 65, 66, 172, 526]` (the class spell lines and the weapon line 172); `with_weapon_set` adds 43 and 433 for
Defiance.

`spell_weapon_sets` (154 entries) maps every rank of the class spells of tab 45 to `War` (49 ranks of 43 spells), tab 46
to `Hellfire` (54 ranks of 43 spells) and tab 47 to `Defiance` (44 ranks of 44 spells); the class spells of tab 87 (40
spells) and the `extra_spells` ranks take the default set and are not listed, except Shieldgore `804353` and its
unchained ranks `806869`-`806874`, listed as `Defiance`. One remap beyond the tabs: `profile.unfit_reason` checks only
weapon requirements (`EquippedItemClass` 2), so the shield requirement of Shieldgore (class 4, mask 64) does not select
a set by itself and the default `War` would be worn; the explicit `Defiance` entries fix that (M-1-C3: the replacement
row gives Shieldgore only in specialization 17). Infernal Strike `801016` and Warbringer `802581` (row SpecId 18) stay
on the default `War` set. No tab rank needed a remap. A behaviour entry that casts Shieldgore from another spell's set
names `weapon_set` `Defiance` (ADR 1366).

## Consequences

- A behaviour, proc or trigger entry is measured with the weapons of its own specialization.
- Quality 1 low-level items with no stats, spell, random property or PvE/PvP Power, as for Reaper, Starcaller and
  Cultist (M-1-C4): every weapon-damage claim is judged against the equipped weapon's own figures; item levels 19-50
  enter no class 17 formula read here.
- The shield 2451 has block value 23 and armor 1093 (M-1-C2), so Shieldgore and block-value claims read on a total well
  above rounding, but the Defiance armor is far higher than the 41 of the shield other classes wear; no Defiance claim
  compares armor across classes, and a claim that reads item armor (Infernal Bulwark `706564`) is judged with treatment
  and control on this same set.
- The naked runs of the three sets (runs 20261202-172804, -172931 and -173008, all passed) measured the same attack
  power 416, ranged attack power 131, stats 128/81/116/28/38 and spell power 0; every equip step completed, the
  Defiance run equipped 2027 and 2451 (`weapon_damage_min` 85.59 against 197.83 for the two-hander). Shield 9116 is
  in the baseline proficiencies but not in `ClassProficiencies`; the equip of 2451 completed. `reference_stats` holds
  the War run.
- If the owner changes an unsourced item choice, only that item changes, and the naked run and the pair repeat.
