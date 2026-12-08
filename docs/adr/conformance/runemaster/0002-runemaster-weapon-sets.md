# 0002. Runemaster weapon sets

- Status: accepted
- Date: 2026-12-05
- Mentor rulings: none

## Context

The Runemaster (class 32, `ChrSpecs.dbc` class token `SPIRITMAGE`) class file was scaffolded with the default weapon
rule: main hand 49340 "Monster - Icecrown - 1H Sword - D03 - Blue" and alternate 72038, both props. Owner rule O-10
requires a researched weapon table per specialization before any counted pair ([ADR
0681](../../0681-a-specialization-wears-its-own-weapon-set.md)). The class has three `CharacterAdvancement`
(`ClassType` 34) specialization tabs, `11` Glyphic, `85` Engravement and `86` Riftblade, plus tab `87` (`Class`);
`ChrSpecs.dbc` rows `62` `ARCANE` "Glyphic", `61` `RUNIC` "Engravement" and `63` `RIFTBLADE` "Riftblade".

## Options

- One reference weapon with alternates (the scaffold shape): a spell without a DBC requirement never leaves the first
  weapon, so the Engravement kit would never see an off-hand weapon and the Riftblade kit never a two-hander.
- One weapon set per specialization (ADR 0681), mapped by the advancement tab.

## Decision

`classes/runemaster.json` holds three `weapon_sets`:

| Set | Tab | Main hand | Off hand | Ranged |
|---|---|---|---|---|
| Riftblade (default) | 86 | 2529 Zweihander (2H sword, skill 55) | none | none |
| Engravement | 85 | 2027 Scimitar (1H sword, skill 43) | 2027 Scimitar | none |
| Glyphic | 11 | 2535 War Staff (staff, skill 136) | none | none |

Sources:

- Specialization texts (`ChrSpecs.dbc`, server set `/srv/coa/server-data/dbc`): 63 "Bring destruction upon your
  enemies with grace while wielding a two-handed weapon and powerful devastating magical attacks"; 61 "Wield two
  one-handed weapons and use them in conjunction with powerful engravings to pummel your foes with wild primordial
  magic"; 62 "Invoke frost, flame, and arcane glyphs in rapid succession, bombarding foes with layered elemental power
  and primordial force". Riftblade and Engravement name a weapon style; Glyphic names none.
- DBC requirements (`EquippedItemClass`/`EquippedItemSubClassMask`), read over the 170 advancement ranks and the class
  base spells:
  - Tab 86: Fracture `803018`, Hoarfrost `801104`, Smolder `801087` and Hurricane `645435` (the last also a main-hand
    requirement, `AttributesEx3` 0x400) require class 2, mask 1378 (two-handed axe, two-handed mace, polearm,
    two-handed sword, staff).
  - Tab 85: Fist of the Ancients `712326` and Runic Brand `712299` require class 2, mask 41105 (one-handed axe, one-handed
    mace, one-handed sword, fist weapon, dagger) and an off-hand weapon (`AttributesEx3` 0x1000000); Runic Brand
    deals damage "with each weapon".
  - Tab 11: no rank has a class requirement.
  - Tab 87: Zenith `712325` carries mask 173555 with `EquippedItemClass` -1 and is inert.
  - Class base spells: the six Weapon Engraving spells (`653022` Fire, `653213` Water, `653218` Earth, `653222` Air,
    `653264` Ice, `653265` Arcane, effect 54 enchant item temporary) and Runeblade `707141` (main hand) require any
    melee weapon (class 2, mask 173555). Dual Wield `674` is a level 1 baseline spell. Passives such as Bursting Pulses
    `300584` ("Each weapon enchanted by Weapon Engraving: Earth") count enchanted weapons, which only a dual-wield set
    has two of.
- Squidbots (Zyth45/mod-playerbots branch `coa`, commit f23575056b, `src/Ai/Coa/CoaSpecStatWeights.h:353-355`, read from
  GitHub on 2026-12-05): Glyphic `twoHand`, Engravement `dualWield`, Riftblade `twoHand`.
- Sidekick snapshot (`~/CoaServer/reference/snapshots/sidekick/data.js`, `coaWeapons.Runemaster`): Riftblade
  "Two-hand weapon" ("Fracture requires a two-hander", high); Glyphic "Caster weapon (staff or 1H + off-hand)" ("no
  weapon-damage abilities in the kit", high); Engravement "One-hand melee" with "Off-hand weapon" ("Fist of the Ancients
  requires a one-hander", med).
- Live starter equipment (`LiveStarterItems`, `AscensionCustomClassData.h:1782`, class 32): slot 15 629952 Etched Blade,
  a two-handed sword (`item_template` 2/8, inventory type 17, level 1); no off-hand and no ranged item.
- Proficiencies: the class 32 live baseline `Proficiencies` (`AscensionLiveBaselineData.h:1047-1058`) holds One-Handed
  Axes 196 (skill 44), Two-Handed Axes 197 (172), Polearms 200 (229), One-Handed Swords 201 (43), Two-Handed Swords
  202 (55), Staves 227 (136), Daggers 1180 (173), Thrown 2567, Wands 5009 (228), Leather, Cloth and Fist Weapons 15590
  (473). `ClassProficiencies` (`AscensionCustomClassData.h`) holds Two-Handed Axes 197, Two-Handed Maces 199, Polearms
  200, Two-Handed Swords 202, Thrown 2567, Wands 5009, Leather and Cloth, so the two-handed sword is in both lists and
  the one-handed sword and the staff only in the live baseline (the Starcaller and Guardian sets were accepted with the
  same property). No one-handed mace and no shield proficiency exist for the class.
- Items (RAM `acore_world.item_template`, queried 2026-12-05): `Quality` 1, `stat_type1`, `stat_type2`, `spellid_1` to
  `spellid_3`, `RandomProperty` and `RandomSuffix` 0, `AllowableClass` and `AllowableRace` -1, `Flags` and `FlagsExtra`
  0, `ScriptName` empty, no `item_template_coa` row, no pending SQL touching their `item_template` rows;
  `ItemAddon.dbc` PvE and PvP Power (fields 38 and 39) 0 for all three:
  - `2529` Zweihander (2/8, inv 17, ilvl 46, req 41): `73.62-103.34`, `2800` ms, norm `3.3` (Witch Hunter and Sun Cleric
    item).
  - `2027` Scimitar (2/7, inv 13, ilvl 19, req 14): `17.25-28.75`, `2300` ms, norm `2.4` (Witch Hunter, Felsworn, Reaper,
    Starcaller and Guardian item; the same id in both hands as in Felsworn Slayer and Witch Hunter Inquisition).
  - `2535` War Staff (2/10, inv 17, ilvl 45, req 40): `84.53-119.41`, `3300` ms, norm `3.3` (Starcaller, Bloodmage,
    Cultist and Venomancer item).
- Unsourced: exact level-60 items; the Riftblade two-hander type (any of five satisfies mask 1378; the 2H sword follows the
  live starter and both proficiency lists); the Engravement one-hander type (mask 41105 accepts five; the sword follows
  the live baseline, the 1H sword is the starter's sword type, no text names one); the Glyphic weapon type (no rank
  requires one; the staff is the Sidekick caster option and a two-hander for Squidbots `twoHand`, but Staves 227 is in
  the live baseline only).

`default_weapon_set` is `Riftblade`, the type of the live starter weapon (two-handed sword); the tab 87 ranks and the
`extra_spells` ranks (the Weapon Engravings and Runeblade, all "any melee") take it and are not listed. `weapon` equals
the Riftblade main hand (`2529`, skill line 55). `alternate_weapons` and `off_hand_weapons` are empty. `skill_lines` is
`[55, 116, 117, 119]` (`class_skill_lines` over the 170 advancement ranks plus the two-handed sword skill line; the same
with the `extra_spells` listed); the scaffold value `[43, 116, 117, 119]` came from the prop sword. Skill lines 116
Glyphic, 117 Engravement and 119 Riftblade are the class's three specialization skill lines (`SkillLine.dbc`, category
7); `with_weapon_set` adds 43 and 136 at measurement time.

`spell_weapon_sets` maps every rank of tab 85 to `Engravement` (44 ranks), tab 86 to `Riftblade` (44) and tab 11 to
`Glyphic` (43): 131 entries; tab 87 (39 ranks) takes the default set. 170 ranks in all, no rank in two tabs, read from
`CharacterAdvancement` (`ClassType` 34, `Tab`, `RankSpell[0..4]`); `values.armed_for` returns the listed set for all 131
entries and the default set for every `extra_spells` entry (the Weapon Engravings and Runeblade need any melee weapon, so
the default Riftblade set fits).

## Consequences

- A behaviour, proc or trigger entry is measured with the weapons of its own specialization. A Weapon Engraving
  behaviour that depends on the number of enchanted weapons names `weapon_set: Engravement`.
- Quality 1 low-level items with no stats, spell, random property or PvE/PvP Power, as for Reaper, Witch Hunter,
  Starcaller and Guardian: every weapon-damage claim is judged against the equipped weapon's own figures.
- The Engravement set holds one item id in both hands, as the Felsworn and Witch Hunter dual-wield sets do.
- Naked runs of the three sets (2026-12-05): every equip step completed on the level 60 reference character, including the
  staff 2535 (Staves 227 only in the live baseline) and the second 2027 in slot 16, so the Glyphic fallback to 2529 is not
  needed. Measured `weapon_damage_min` follows each set's own main hand: Riftblade 121.42, Engravement 56.51, Glyphic 140.87.
  `reference_stats` is the Riftblade (default set) run: attack_power 239, ranged_attack_power 49, stat 0-4 80/59/98/95/100,
  spell_power 1-6 0, skills 55/116/117/119 300.
- If the owner changes an unsourced item choice, only that item changes, and the naked run and the pair repeat.
