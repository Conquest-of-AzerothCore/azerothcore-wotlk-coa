# 0002. Barbarian weapon sets

- Status: accepted
- Date: 2026-12-07
- Mentor rulings: to be assigned

## Context

The scaffolded Barbarian (`class_id` 12, `ChrSpecs.dbc` class token `BARBARIAN`) class file arms the character with
item `49340` (a creature prop 1H sword, subclass 7) in slot 15 and alternate `72038` ("Ascension Appearance 72038" /
Placeholder 1H Axe, subclass 0) in slot 15, with no thrown weapon in slot 17 and no `ranged_hit_rating`. Owner rule
O-10 requires a researched weapon table per specialization before any counted pair ([ADR
0681](../../0681-a-specialization-wears-its-own-weapon-set.md)). The class has three `CharacterAdvancement`
(`ClassType` 14) specialization tabs, `31` Brutality, `32` Tactics (`Headhunting`) and `33` Ancestry, plus tab `87`
(`Class`); `ChrSpecs.dbc` rows `2` `BRUTALITY` "Brutality", `1` `TACTICS` "Headhunting" and `3` `ANCESTRY` "Ancestry".

## Options

- One reference weapon with alternates (the scaffold shape): uses prop items `49340` and `72038`, equips no thrown
  weapon for `Throw Weapon`, `Headhunter's Spear`, `Maiming Spear` and the entire Headhunting kit, fails `Battering
  Ram` (`561362`) and `Frost Giant's Fury` (`570222`) 2H checks, and cannot exercise off-hand strikes (`Smash`,
  `Barbaric Whirl`), `Thane's Guard` (shield) or `Thane's Grip` (dual 2H).
- Putting `1H + Shield + Thrown` on `Ancestry` with `weapon_set_spells: {"Ancestry": [800132]}` (following Squidbots
  and Sidekick): class 12 lacks baseline Shield proficiency (`9116`), so equipping a shield requires learning `Thane's
  Guard` (`800132`), which injects `+40%` melee attack speed and `+100%` shield armor into all 75 Tab 33 ranks,
  violates `check_weapon_set_relearns` for `800132` itself, and prevents `Frost Giant's Fury` (`805812` -> `570222`)
  from triggering its 2H bonus.
- One clean weapon set per specialization (ADR 0681), mapped by advancement tab, each carrying a clean two-handed axe
  in slot 15 and a clean thrown weapon in slot 17 with slot 16 empty, plus three dedicated extra sets (`Dual Wield`,
  `Ancestry Thane's Guard`, `Ancestry Thane's Grip`) for dual-wield off-hand hits and the two talent-unlocked setups
  (matching Guardian ADR 0002 and [ADR 1182](../../1182-a-weapon-set-can-learn-the-spells-it-needs-to-be-equipped.md)).

## Decision

`classes/barbarian.json` holds six `weapon_sets`:

| Set | Tab | Main hand | Off hand | Ranged |
|---|---|---|---|---|
| Brutality (default) | 31 Brutality | 2531 Great Axe (2H axe, inv 17, skill 172) | none | 29010 Wicked Throwing Dagger (thrown, inv 25, skill 176) |
| Headhunting | 32 Tactics | 2531 Great Axe (2H axe, inv 17, skill 172) | none | 29010 Wicked Throwing Dagger (thrown, inv 25, skill 176) |
| Ancestry | 33 Ancestry | 2531 Great Axe (2H axe, inv 17, skill 172) | none | 29010 Wicked Throwing Dagger (thrown, inv 25, skill 176) |
| Dual Wield | none (behaviour entries) | 2029 Cleaver (1H axe, inv 13, skill 44) | 2029 Cleaver (1H axe, inv 13, skill 44) | 29010 Wicked Throwing Dagger (thrown, inv 25, skill 176) |
| Ancestry Thane's Guard | none (behaviour entries) | 2029 Cleaver (1H axe, inv 13, skill 44) | 17190 Ornate Buckler (shield, inv 14, skill 433) | 29010 Wicked Throwing Dagger (thrown, inv 25, skill 176) |
| Ancestry Thane's Grip | none (behaviour entries) | 2531 Great Axe (2H axe, inv 17, skill 172) | 2531 Great Axe (2H axe, inv 17, skill 172) | 29010 Wicked Throwing Dagger (thrown, inv 25, skill 176) |

`weapon_set_spells` (ADR 1182) holds `Ancestry Thane's Guard` `[800132]` and `Ancestry Thane's Grip` `[803798]`. `Dual
Wield` needs no `weapon_set_spells` because class 12 learns `Dual Wield` (`674`) at level 1 (`AscensionCustomClassData.h:20`,
`AscensionLiveBaselineData.h:22`).

`server_inventory_masks` maps `Throw Weapon` ranks 3-8 (`806876`-`806881`) to `33587200` (`32768 | (1 << 25)`),
matching `RepairedRangedInventoryMask` (`src/server/coa/AscensionClassMechanics.cpp:1031-1045,1275`).

Sources:

- Specialization texts (`ChrSpecs.dbc`, server set `/srv/coa/server-data/dbc`): 2 `BRUTALITY` "Brutality" (icon
  `Ability_Warrior_BloodFrenzy`, Agility) "Embrace true barbarism and devastate your enemies with a powerful two-handed
  weapon."; 1 `TACTICS` "Headhunting" (icon `5_axe_(3)_Border`, Agility) "Rain a storm of steel upon your prey, pinning
  foes with bone-crushing spears before finishing them with a flurry of expertly thrown axes."; 3 `ANCESTRY` "Ancestry"
  (icon `Achievement_Dungeon_UtgardeKeep_Normal`, Agility) "Invoke the power of the North and your thirst for alcohol
  to support allies with short boons or powerful auras." Brutality explicitly names a two-handed weapon; Headhunting
  explicitly names thrown spears and axes; Ancestry names no weapon.
- DBC requirements (`EquippedItemClass`/`EquippedItemSubClassMask`/`EquippedItemInventoryTypeMask`, 356 obtainable
  ranks across all 4 `CharacterAdvancement` tabs, `AscensionSpellProgressionData.h`, `AscensionCustomClassData.h`
  `ClassSpells`, plus helper/replacement spells):
  - Base `ClassSpells` (every specialization): `Throw` `2764` and `Throw Weapon` (`804136`, `572614`, `806876`-`806881`,
    8 ranks) require class 2, mask `65536` (`1<<16`, Thrown only, `DmgClass` 3, `USES_RANGED_SLOT`); ranks
    `806876`-`806881` carry DBC `EquippedItemInventoryTypeMask` `32768` (`1<<15` `INVTYPE_RANGED`), which
    `RepairedRangedInventoryMask` (`AscensionClassMechanics.cpp:1031-1045,1275`) widens to `32768 | (1<<25) = 33587200`
    (`INVTYPE_THROWN`) at load. `Barbaric Whirl` (`500002`, `500450`-`500453`, 5 ranks) and `Smash` (`801755`,
    `501027`-`501035`, 10 ranks) require class 2, mask `173555` (any melee weapon) main hand (`AttributesEx3` `0x400`)
    and dispatch off-hand strikes (`805232` via `AscensionBarbarianAbilities.cpp:110-121`; `570724`/`578277`-`578284`
    via Effect 1 trigger, `AttributesEx3` `0x1000000`) when an off-hand weapon is equipped. `Ancestral Strike`
    (`801576`, `802444`-`802450`, 8 ranks) has `EIC` -1 (inert mask `173555`) and scales damage by `Delay / 2700.0`
    (`AscensionBarbarianCompletion.cpp:535-537`, rewarding slow 2H weapons). Stock `Block` `107` requires class 4, mask
    `96` (shield/buckler).
  - Tab 87 (`Class`, every specialization): `Headhunter's Spear` (`503402`-`503407`, `504712`, `804137`, 8 ranks) and
    `Maiming Spear` (`804139`, `806888`-`806892`, `807976`, 7 ranks) require class 2, mask `65536` (Thrown only).
    `Skull Smash` `560532` (mask `65536`) has `EIC` -1 and is inert.
  - Tab 31 (`Brutality`): `Battering Ram` (`561326`, `561331`) triggers `561362` (`EIC` 2, mask `354`: 2H Axe, 2H Mace,
    Polearm, 2H Sword — excluding Staff and 1H weapons). `Brutal Swing` (`500913`, `500996`-`501002`, 8 ranks), `Crush`
    (`500915`, `501003`-`501011`, 10 ranks), `Decapitate` (`573228`, `804414`, `806905`-`806908`, 6 ranks) and `Storm
    of Steel` `800637` require class 2, mask `173555` main hand. PR #5446 (`AscensionBarbarian.cpp:43-59`) clears the
    stray DBC `EquippedItemInventoryTypeMask` `131072` (`1<<17`) on `Brutal Swing` `500996`-`501002` and `Decapitate`
    `806905`/`806907`/`806908` so one-handed weapons also work; on the 2H `Brutality` set both raw DBC and server pass.
  - Tab 32 (`Tactics` / Headhunting): `Barbed Spear` (`560555`-`560559`, `560881`, 6 ranks), `Berserker Axe`
    (`503408`-`503414`, `804138`, 8 ranks + damage helper `806960`), `Gutspiller` (`805832`, `806882`-`806887`, 7
    ranks), `Impaling Spear` (`500984`, `503088`-`503093`, 7 ranks), `Rapid Throw` (`807482`/`807236`, granted by
    `Gurubashi Technique` `705198`) and `Javelin Toss` (`504217`, replacing `Throw Weapon` via `Sen'jin's Guidance`
    `707661`) all require class 2, mask `65536` (Thrown only). `Spite` (`707584` -> `520541`) and `Berserker Throw`
    (`520518`, via `Berserker` `804141`) have `EIC` -1, `DmgClass` 3 and `USES_RANGED_SLOT`, rolling Ranged Weapon
    Damage from the thrown weapon.
  - Tab 33 (`Ancestry`): `Frost Giant's Fury` `805812` triggers `570222` (`EIC` 2, mask `132450`, +20% melee attack
    speed) only when `weapon->GetTemplate()->InventoryType == INVTYPE_2HWEAPON` (`AscensionBarbarianCompletion.cpp:485-487`).
    `Thane's Guard` `800132` (`EIC` 4, mask `64`, `inv` `16384`) grants Shield proficiency `9116`
    (`AscensionCustomClassData.h:1525`), `+40%` melee attack speed and `+100%` shield armor (`SpellInfo.cpp:402-404`).
    `Thane's Grip` `803798` (`SPELL_EFFECT_TITAN_GRIP`, `TalentProficiencies` `199`/`202`) allows dual-wielding 2H
    Axes, Maces or Swords (`Player.cpp:14299-14308`; note `PlayerUpdates.cpp:2000-2003` still retains aura `49152`
    `-10%` physical damage on class 12, unlike `kami-labs` patch notes — a behaviour to verify during conformance).
  - No Barbarian talent requires a specific 1H/2H weapon subtype (axe vs mace vs sword).
- Squidbots (`Zyth45/mod-playerbots`, branch `coa`, local `~/CoaServer/slots/s2/parked-modules/mod-playerbots`):
  `CoaSpecStrategies.h:45-47` sets `Brutality` (2, default, close DPS), `Ancestry` (3, close support DPS), `Headhunting`
  (1, ranged DPS). `CoaSpecStatWeights.h:59-71,286-288` gives `Brutality` `twoHand` + `needsThrown = true`, `Headhunting`
  `RANGED_DPS 10.0f` + `twoHand` + `needsThrown = true`, and `Ancestry` `shield` + `needsThrown = true` (quoting
  Sidekick's `Thane's Guard` note in `StatsWeightCalculator.cpp:767-769`). `PlayerbotFactory.cpp:5940-5953` explicitly
  adds `INVTYPE_THROWN` to slot 17 for Barbarian.
- Sidekick snapshot (`~/CoaServer/reference/snapshots/sidekick/data.js`): `coaWeapons.Barbarian.Brutality` "Dual-wield
  or two-handed" (conf `medium`); `Ancestry` "1H + Shield" (conf `high`, citing `Thane's Guard`); `Headhunting` "Melee
  weapon, ranged: null" (stale/incorrect against DBC `sub=65536`, Squidbots `needsThrown = true`, starter items and
  live logs).
- Live combat logs (`~/Projects/coa-log-history`, 15 Barbarian players across 42 logs):
  - Brutality: 2H (`Iromroarg`, `Ieger`: 0 off-hand `805232` hits) and DW (`Tratterclap`: 857 `805232` + 324 `570724`).
  - Headhunting: ranged thrown (`Stickinyoass`, `Gothands` with 215 `Barbaric Whirl` and 0 off-hand `805232` -> 2H +
    Thrown, `Plap`, `Thunderwlla`).
  - Ancestry: **0 shield blocks** across all 15 Barbarians; both level-60 Ancestry players (`Zuggymcwkey`, `Mickeyrorc`)
    triggered `Frost Giant's Fury` 2H bonus `570222` (509 and 71 applications) alongside off-hand `Barbaric Whirl`
    `805232` (1077 and 431 hits) and off-hand `Smash` `578284` (1502 and 197 hits) — dual-wielding 2H weapons via
    `Thane's Grip` (`Zuggymcwkey` `ENCHANT_APPLIED` shows 2H Axe `1030637` and Polearms `1317074`/`1319408`).
- Live starter equipment (`AscensionCustomClassData.h:1588-1589`, `rev_20260911_01_live_starter_templates.sql:75,127`):
  slot 15 `629997` Stone Cutter (2H mace, 2/5, inv 17, ilvl 3) and slot 17 `484473` Headhunter Spear (thrown, 2/16, inv
  25, ilvl 3), slot 16 empty. `StarterKits` (`AscensionCustomClassData.h:1550`) equips `12282` Worn Battleaxe (2H axe,
  2/1, inv 17, ilvl 2). All starter items are rejected as ilvl 2-3.
- Proficiencies: `AscensionLiveBaselineData.h:814-825` grants 1H Axes `196` (44), 2H Axes `197` (172), 1H Maces `198`
  (54), 2H Maces `199` (160), Polearms `200` (229), 1H Swords `201` (43), 2H Swords `202` (55), Daggers `1180` (173),
  Thrown `2567` (176), Leather `9077`, Cloth `9078`, Fist `15590` (473). `ClassProficiencies`
  (`AscensionCustomClassData.h:1385-1390`) grants `197`, `200`, `2567`, `9077`, `9078`, `15590`. **Thrown `2567` is the
  only ranged proficiency; Shield `9116` is absent at baseline** and granted only by `Thane's Guard` `800132`
  (`TalentProficiencies`, `AscensionCustomClassData.h:1525`). Two-Handed Axes `197` is in both lists and fits
  `Battering Ram`, `Frost Giant's Fury` and `Thane's Grip` (which excludes Polearms in `Player.cpp:14307`).
- Items (`data/sql/base/db_world/item_template.sql`, `Item.dbc`, `ItemAddon.dbc` fields 1/38/39 per
  `AscensionItemAddonFile.h`, and RAM DB figures already verified in finished class files): Quality 1, all `stat_type`
  and `spellid` 0, `AllowableClass` -1, `AllowableRace` -1, `FlagsExtra` 0, `RandomProperty`/`RandomSuffix` 0,
  `ScriptName` empty, `ItemAddon.dbc` (`EntryField = 1`) PvE Power 0 and PvP Power 0:
  - `2531` Great Axe (2/1, inv 17, ilvl 44, req 39, `Flags` 0): `90.86-127.3`, `3600` ms, norm `3.3`, skill `172`
    (`cultist.json`, `knight_of_xoroth.json`; base SQL `90-135`).
  - `2029` Cleaver (2/0, inv 13, ilvl 20, req 15, `Flags` 0): `17.325-28.875`, `2200` ms, norm `2.4`, skill `44`
    (`guardian.json`; base SQL `14-26`).
  - `29010` Wicked Throwing Dagger (2/16, inv 25, ilvl 40, req 35, `Flags` `4194304` = `ITEM_FLAG_NO_DURABILITY_LOSS`,
    `MaxDurability` 0): base SQL `33.0-63.0`, `1800` ms, norm `2.8` (`Unit.cpp:15319-15320`), skill `176` (RAM DB
    damage confirmed in the RAM DB at apply: 33-63, 1800 ms).
  - `17190` Ornate Buckler (4/6, inv 14, ilvl 47, req 42, `Flags` 0): armor `1033` (Guardian RAM DB; base SQL `1377`),
    block `20`, skill `433` (`guardian.json`).
  - Rejected: scaffold props `49340` and `72038`; level-60 Q1 `30752` Mag'hari Battleaxe (PvE Power 96), `30751`
    Mag'hari Light Axe (PvE Power 48), `29013`/`29014`/`25876`/`25875` Thrown (PvE Power 45 each), `25877` Master's
    Throwing Dagger (`0-0` damage, `FlagsExtra` 8192); ilvl 2-3 starters `629997`, `484473`, `12282`.
- Unsourced: exact level-60 items; `Ancestry` default set shape (2H vs 1H+Shield); exact picks `2531` (`2523` Bullova
  also clean), `2029` (`927` Double Axe also clean), `29010` (`29009` Heavy Throwing Dagger and `29008` Sharp Throwing
  Axe also clean) and `17190` (`2444`/`2451` also 0/0 on `EntryField = 1`).

`default_weapon_set` is `Brutality`. `weapon` equals its main hand (`2531`, skill line `172`). `alternate_weapons` and
`off_hand_weapons` are empty. `skill_lines` becomes `[41, 42, 47, 172]` (replacing scaffold `43` Swords with `172` 2H
Axes; `with_weapon_set` adds `176` Thrown, `44` 1H Axes and `433` Shield at measurement time). `ratings` adds
`ranged_hit_rating: 10000` (matching `ranger.json:29` and `tinker.json:27`) so thrown attacks do not miss.

`spell_weapon_sets` maps every rank in tabs `31` (`Brutality`, 40 CA rows / 72 ranks), `32` (`Headhunting`, 38 CA rows /
70 ranks) and `33` (`Ancestry`, 43 CA rows / 75 ranks), leaving tab `87` (`Class`, 41 CA rows / 65 ranks) and
`extra_spells` on default `Brutality` (not listed). `800132` (`Thane's Guard`) and `803798` (`Thane's Grip`) stay on
`Ancestry` so `check_weapon_set_relearns` accepts learning them; their equipped-shield and dual-2H behaviour entries
name `weapon_set` `Ancestry Thane's Guard` or `Ancestry Thane's Grip`, and off-hand / PR #5446 1H behaviour entries for
`Smash`, `Barbaric Whirl`, `Brutal Swing` and `Decapitate` (plus non-2H controls for `Battering Ram` and `Frost Giant's
Fury`) name `weapon_set` `Dual Wield`. Across all 356 obtainable Barbarian ranks tested against
`profile.weapon_set_unfit_reason` with `server_inventory_masks` for `806876`-`806881`, 0 ranks are unfit.

## Consequences

- Every Barbarian spell rank fits its specialization's weapon set and resolves `attack_hand` to `ranged` (`29010`) for
  all thrown spears, axes and `Throw Weapon` ranks and to `main_hand` (`2531`) for melee abilities.
- Quality 1 items with no stats, spells, random properties or PvE/PvP Power keep weapon-damage, armor and haste readings
  uncontaminated; `29010`'s `ITEM_FLAG_NO_DURABILITY_LOSS` avoids thrown-weapon depletion across repeated trials.
- Applied 2026-12-07: RAM `acore_world.item_template` rows match the table for all four items (`2531` 90.86-127.3 3600 ms,
  `2029` 17.325-28.875 2200 ms, `29010` 33-63 1800 ms Flags 4194304, `17190` armor 1033 block 20; no
  `item_template_coa` row; `ItemAddon.dbc` PvE/PvP 0/0 for all; no PvePower.Enable override in the RAM worldserver conf),
  so no replacement was needed. The class file holds `spell_weapon_sets` for 217 ranks (Brutality 72, Headhunting 70,
  Ancestry 75), none moved by `armed_for`. Naked runs for all six sets passed with every equip step completed
  (slot 17 Thrown, slot 16 Dual Wield, slot 16 shield after `800132`, slot 16 2H axe after `803798`). Readings:
  attack_power 379, ranged_attack_power 183, spell_power 0, stats 86/133/78/29/49, skills 41/42/47/172/176 at 300
  (44 and 433 added by the dual-wield and shield sets). `weapon_damage_min`: 188.32 (2H), 76.88 (dual wield and
  shield sets), 169.49 on Thane's Grip, which is the 2H reading times 0.9 (the retained aura `49152`, as noted above).
  `reference_stats` was filled from the `Brutality` run. A cast check with `2531` + `29010` equipped let `Throw Weapon`
  `806877` and `Headhunter's Spear` `804137` both damage a level 60 enemy.
- If the owner prefers `Ancestry` on 1H+Shield or changes an unsourced item pick, only that set/item changes and the
  affected naked run repeats.
