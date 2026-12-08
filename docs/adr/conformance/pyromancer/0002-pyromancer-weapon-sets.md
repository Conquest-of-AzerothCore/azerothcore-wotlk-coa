# 0002. Pyromancer weapon sets

- Status: accepted
- Date: 2026-12-07

## Context

The scaffolded Pyromancer (`class_id` 24, `ChrSpecs.dbc` class token `PYROMANCER`, `SpellFamilyName` 30) class file arms
the character with item `49340` ("Monster - Icecrown - 1H Sword - D03 - Blue", subclass 7, skill 43) in slot 15 and
alternate `14392` ("Durability Staff", ilvl 1 QA item, subclass 10, skill 136) in slot 15, with no ranged weapon in
slot 17. Owner rule O-10 requires a researched weapon table per specialization before any counted pair ([ADR
0681](../../0681-a-specialization-wears-its-own-weapon-set.md)). The class has three `CharacterAdvancement`
(`ClassType` 26) specialization tabs — `19` Destruction (`Flameweaving`), `62` Incineration (`Incineration`) and `63`
Draconic (`Draconic`) — plus tab `87` (`Class`); `ChrSpecs.dbc` rows `37` `DESTRUCTION` "Flameweaving", `38`
`INCINERATION` "Incineration" and `39` `DRACONIC` "Draconic".

## Options

- One reference weapon with alternates (the scaffold shape): uses Monster prop `49340` and QA item `14392`, omits the
  ranged wand slot so baseline `Wand` (`5019`) is unfit, and leaves `skill_lines` with Swords (`43`) instead of Staves
  (`136`).
- One-handed Sword or Dagger plus a Held Off-hand (`InventoryType` 23): One-Handed Swords (`201`) and Daggers (`1180`)
  appear only in `AscensionLiveBaselineData.h`, not in `ClassProficiencies` (`AscensionCustomClassData.h:1450-1452`),
  no clean non-dev Quality 1 `InventoryType` 23 item exists in `acore_world.item_template`, Squidbots `caster` sets
  `wantsTwoHand = true`, and all logged Pyromancer weapon enchants are on two-handed staves.
- One weapon set per specialization (ADR 0681), mapped by advancement tab, each carrying a clean two-handed staff in
  slot 15 and a clean wand in slot 17, with slot 16 empty.

## Decision

`classes/pyromancer.json` holds three `weapon_sets`:

| Set | Tab | Main hand | Off hand | Ranged |
|---|---|---|---|---|
| Draconic (default) | 63 Draconic | 2535 War Staff (staff, inv 17, skill 136) | none | 5239 Blackbone Wand (wand, inv 26, skill 228) |
| Incineration | 62 Incineration | 2535 War Staff (staff, inv 17, skill 136) | none | 5239 Blackbone Wand (wand, inv 26, skill 228) |
| Flameweaving | 19 Destruction | 2535 War Staff (staff, inv 17, skill 136) | none | 5239 Blackbone Wand (wand, inv 26, skill 228) |

Sources:

- Specialization texts (`ChrSpecs.dbc`, server set `/srv/coa/server-data/dbc`): 37 `DESTRUCTION` "Flameweaving"
  (icon `Ability_Mage_FieryPayback`, Spirit) "Find solace in the caress of flames, where healing ignites the spirit and
  rekindles the hope in the heart of battle."; 38 `INCINERATION` "Incineration" (icon `Ability_Warlock_Backdraft`,
  Intellect) "Stoke incinerating flames, burning enemies to a crisp, and leaving them writhing in agony."; 39 `DRACONIC`
  "Draconic" (icon `INV_Weapon_Hand_06`, Intellect) "Ascend into an empowered state and obliterate enemies with powerful
  magic granted to you by the Dragon Aspects." None names a weapon type.
- DBC requirements (`EquippedItemClass`/`EquippedItemSubClassMask`/`EquippedItemInventoryTypeMask`, `DmgClass`,
  `Attributes`/`AttributesEx3` and weapon-damage effects `17/19/31/58/121` across all 366 obtainable ranks, 496
  CA/progression/baseline/code spells, and all 1,057 `SpellFamilyName == 30` rows):
  - Zero Pyromancer class or talent spells require a weapon type or deal weapon damage (`DmgClass` 2 or 3). `Draconic
    Aspect` (`92128` -> `802117`) is a pure spell-damage/spell-crit aura that triggers `Dragon's Wrath` (`802173`) on
    direct spell damage; `Magma Skin` (`680387`) and `Earthwarder` (`706239`) react to *incoming* enemy melee/ranged
    hits (`AscensionPyromancerEvents.cpp:40-48`), not caster swings; `Breath of Neltharion` (`511109`) disarms enemies.
  - Tab 19 (`Destruction` / Flameweaving): `Tender Touch` (`704273`/`707786`), `Shielded by Flames` (`704275`) and
    `Warmth` (`706464`/`707892`) carry stale `EquippedItemSubClassMask` `34961` with `EquippedItemClass` `-1` (inert).
  - Unobtainable `SpellFamilyName == 30` rows `706764` (`Binding Flames`, `IC=2, Sub=173555`) and `800801` (`Fury of the
    Phoenix Hidden Passive`, `IC=2, Sub=32768`) have empty descriptions and are absent from CA, progression, baseline and
    C++ code.
  - Baseline `ClassSpells` lvl 1 (`AscensionCustomClassData.h:496-502`, `AscensionLiveBaselineData.h:202-208`): `Wand`
    (`5019`) requires class 2, mask `524288` (`1<<19`, wand only; `DmgClass` 3, `Effect[0]` 17, `Attributes` `0x10012`);
    inherited stock `Block` (`107`) carries class 4, mask `96` (Pyromancer has no Shield proficiency `9116`).
  - No Pyromancer talent requires a distinct weapon set (zero alternate sets, zero `weapon_set_spells`).
- Squidbots (`Zyth45/mod-playerbots`, branch `coa`, commit `272c350`, local
  `~/CoaServer/slots/s2/parked-modules/mod-playerbots`): `CoaSpecStrategies.h:107-109` marks all three specs `"ranged"`
  (`Draconic` default DPS, `Flameweaving` Heal, `Incineration` DPS); `CoaSpecStatWeights.h:183-198,324-326` assigns all
  three weapon shape `"caster"`, `needsThrown = false`, `STATS_TYPE_ATTACK_POWER = -1.0f` and zero melee/ranged DPS
  weight; `StatsWeightCalculator.cpp:778-809` sets `wantsTwoHand = true` for `"caster"` (removing the 0.5x two-hand
  penalty) and penalizes shields 0.1x; `ItemUsageValue.cpp:384-389` leaves the off-hand empty with a two-hander.
- Sidekick snapshot (`~/CoaServer/reference/snapshots/sidekick/data.js`): class summary lists `"weapons": "Wands"`;
  `coaWeapons.Pyromancer` marks all three specs `"Caster weapon (staff or 1H + off-hand)"` (confidence `high`, `"no
  weapon-damage abilities in the kit; itemize spell power"`); `coaSpecGuides` Flameweaving lists `"weapon": "Wand +
  Staff (caster)"`.
- Live combat logs (`~/Projects/coa-log-history`, 19 Pyromancer players across 51 player-log pairs / 44 logs):
  - `ENCHANT_APPLIED` across 10 logs (2026-08-02 to 2026-08-31) shows a confirmed Flameweaving player applying
    Wizard/Mana Oil to three successive 2H staves: `1655201` Emberstone Staff, `18571` Living Lavastone Conduit and
    `19356` Staff of the Shadow Flame (all `Item.dbc` class 2, subclass 10, inv 17).
  - A confirmed Draconic player cast `5019` Wand in log 105 (2026-08-10, 2 `RANGE_DAMAGE` hits of 163/169).
  - A confirmed Incineration player (log 171, 2026-08-23) recorded single-weapon swings at 2.64-2.74 s cadence
    with 0 off-hand swings. Zero `BLOCK` events and zero dual-wield swings occur across all Pyromancer logs.
  - No Pyromancer video observations exist in `~/Projects/coa-video-evidence`.
- Live starter equipment (`AscensionCustomClassData.h:1562,1704`, `rev_1787754600000000000.sql:256`): slot 15 `484327`
  Kindled Branch (2H staff, class 2, subclass 10, inv 17, ilvl 3), slot 16 empty, slot 17 empty; rejected as ilvl 3.
- Proficiencies: `ClassProficiencies` (`AscensionCustomClassData.h:1450-1452`) grants Staves `227` (skill `136`), Wands
  `5009` (`228`) and Cloth `9078` (`415`); `AscensionLiveBaselineData.h:941-945` adds One-Handed Swords `201` (`43`) and
  Daggers `1180` (`173`). No Dual Wield (`674`), Shield (`9116`), or `TalentProficiencies` row exists for class 24.
- Items (RAM `acore_world.item_template` queried 2026-12-07 via `coa-verify-env:24.04`, `Item.dbc`, `ItemAddon.dbc`
  fields 1/38/39 per `AscensionItemAddonFile.h`, and `data/sql/base/db_world/item_template.sql`): Quality 1, all
  `stat_type1..10`/`stat_value1..10` 0, all `spellid_1..5` 0, `AllowableClass` -1, `AllowableRace` -1, `RequiredSkill`
  0, `Flags` 0, `FlagsExtra` 0, `RandomProperty` 0, `RandomSuffix` 0, `ScriptName` empty, `ItemAddon.dbc` PvE Power 0
  and PvP Power 0:
  - `2535` War Staff (2/10, inv 17, ilvl 45, req 40): `84.53-119.41`, `3300` ms, norm `3.3` (highest-ilvl clean Q1 staff
    in DB; base SQL `85-129`; matches `bloodmage.json`, `cultist.json`, `starcaller.json`, `venomancer.json`).
  - `5239` Blackbone Wand (2/19, inv 26, ilvl 46, req 41): `39.0-74.0` Shadow (`dmg_type1` 5), `1600` ms, norm `2.8`
    (highest-ilvl clean Q1 wand in DB; base SQL `39-74`; matches `bloodmage.json`, `cultist.json`, `felsworn.json`,
    `primalist.json`, `venomancer.json`).
  - Rejected: scaffold props `49340` and `14392`; starter `484327`; logged Q4 staves `1655201`, `18571`, `19356` (carry
    Intellect/spell power and PvE Power 96); higher-ilvl Q1 staff `106745` Gnarled Ashwood Staff (ilvl 63, req 58,
    `spellid_4` 101696, PvE Power 96) and Q1 wands `40018`-`40021` (ilvl 75, req 70, `spellid_4` 101645, PvE Power 45).
- Unsourced: exact level-60 items; exact clean staff pick `2535` War Staff and Staff vs 1H+OH preference for Draconic
  and Incineration; exact clean wand pick `5239` Blackbone Wand (`5238` Pitchwood Wand ilvl 45 req 40, `41-77` Fire,
  `1700` ms, PvE/PvP `0/0` is also clean); wand slot on Incineration specifically (0 Incineration wand events in logs).

`default_weapon_set` is `Draconic` (Squidbots default DPS spec and live-logged Wand cast). `weapon` equals its main hand
(`2535`, skill line `136`). `alternate_weapons` and `off_hand_weapons` are empty. `skill_lines` becomes `[85, 86, 87,
117, 136]` (replacing scaffold `43` Swords with `136` Staves; `117` comes from `Wild Magic` `705559`; `with_weapon_set`
adds `228` Wands at measurement time). `ratings` keeps `spell_hit_rating`/`melee_hit_rating`/`expertise_rating` `10000`
(matching `bloodmage.json`, `cultist.json`, `venomancer.json`; add `ranged_hit_rating: 10000` only if `5019` Wand hit
tests need it).

`spell_weapon_sets` maps every rank of the class spells in tabs `19` (`Flameweaving`, 40 CA rows / 50 ranks), `62`
(`Incineration`, 38 CA rows / 59 ranks) and `63` (`Draconic`, 41 CA rows / 57 ranks) — 166 ranks total, computed via
`values.armed_for` with no remap; tab `87` (`Class`, 40 CA rows / 71 ranks) and `extra_spells` take the default set
(`Draconic`, not listed). Across all 366 obtainable Pyromancer ranks checked against `profile.weapon_set_unfit_reason`,
0 ranks are unfit (without `5239`, `5019` Wand is unfit).

## Consequences

- Every Pyromancer spell rank — including baseline `5019` Wand — fits all three specialization weapon sets with zero
  unfit ranks.
- Clean Quality 1 items with zero stats, zero equip spells and 0/0 `ItemAddon.dbc` PvE/PvP Power keep `spell_power` at
  `0` for every caster coefficient check across all three specializations; Shadow school on `5239` avoids accidental
  Fire-school interactions.
- `weapon_sets`, `default_weapon_set`, `weapon`, `skill_lines` and `spell_weapon_sets` (166 ranks: Flameweaving 50,
  Incineration 59, Draconic 57) are in `classes/pyromancer.json`; `ratings` is unchanged. Items 2535 and 5239 were
  re-read on 2026-12-07 from RAM `acore_world` (updates applied up to 2026-12-03) with the figures above.
- One naked run per set (2026-12-07, stamps `20261207-091343`, `-091431`, `-091507`) passed: staff and wand equip, skill
  lines `85`, `86`, `87`, `117`, `136`, `228` read 300. `reference_stats` comes from the Draconic run (attack power 14,
  ranged attack power 22, spell power 0 in every school, stats 24/32/45/131/130); the three runs measured the same.
- If the owner changes an unsourced item choice (e.g., `5238` Pitchwood Wand or dropping the wand on Incineration), only
  that item changes, and the naked run and pair repeat.
