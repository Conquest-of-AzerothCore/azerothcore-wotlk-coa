# 0002. Guardian weapon sets

- Status: accepted
- Date: 2026-12-03
- Mentor rulings: M-1-A1, M-1-A4, M-1-B1, M-1-B2, M-1-B3

## Context

The Guardian (class 18, `ChrSpecs.dbc` class token `GUARDIAN`) has no class file yet. Owner rule O-10 requires a
researched weapon table per specialization before any counted pair ([ADR
0681](../../0681-a-specialization-wears-its-own-weapon-set.md)). The class has three `CharacterAdvancement`
(`ClassType` 20) specialization tabs, `7` Vanguard, `48` Inspiration and `49` Gladiator, plus tab `87` (`Class`);
`ChrSpecs.dbc` rows `21` `PROTECTION` "Vanguard", `20` `INSPIRATION` and `19` `GLADIATOR`.

## Options

- One reference weapon with alternates (the scaffold shape): Axe, Mace and Sword Training exclude each other's
  weapon, and a spell without a DBC requirement never leaves the first weapon.
- One weapon set per specialization (ADR 0681), mapped by the advancement tab, plus extra sets that exist only for
  the weapon-type requirements of the Gladiator tab, for the talent that holds the Ballads, and for the two weapon
  types a talent unlocks beside a shield.

## Decision

`classes/guardian.json` holds eight `weapon_sets`:

| Set | Tab | Main hand | Off hand | Ranged |
|---|---|---|---|---|
| Vanguard (default) | 7 | 2027 Scimitar (1H sword, skill 43) | 17190 Ornate Buckler (shield, skill 433, block value 20) | none |
| Inspiration | 48 | 2027 Scimitar | 17190 Ornate Buckler | none |
| Gladiator | 49 | 2027 Scimitar | 17190 Ornate Buckler | none |
| Gladiator Axe | none (by requirement) | 2029 Cleaver (1H axe, skill 44) | 17190 Ornate Buckler | none |
| Gladiator Mace | none (by requirement) | 2028 Hammer (1H mace, skill 54) | 17190 Ornate Buckler | none |
| Inspiration Ballads | none (`spell_weapon_sets` 574340, 574364) | 2027 Scimitar | 17190 Ornate Buckler | none |
| Gladiator Polearm | none | 420 Simple Spear (2H polearm, skill 229) | 17190 Ornate Buckler | none |
| Vanguard Two-Handed Mace | none | 2525 War Hammer (2H mace, skill 160) | 17190 Ornate Buckler | none |

`weapon_set_spells` ([ADR 1182](../../1182-a-weapon-set-can-learn-the-spells-it-needs-to-be-equipped.md)) holds
`Inspiration Ballads` [505344], `Gladiator Polearm` [802299] and `Vanguard Two-Handed Mace` [803738].

Sources:

- Specialization texts (`ChrSpecs.dbc`, server set `/srv/coa/server-data/dbc`): 21 "Charge into the fray and protect
  your allies from harm with a massive shield and heavy defensive capability"; 19 "Destroy enemies using a shield as a
  master of the arena, devastating your opponents with powerful kicks and trapping them in nets"; 20 "Lead from the
  front with rousing speeches, war banners, and heroic ballads that embolden allies and shatter enemy resolve". The
  Vanguard and Gladiator texts name a shield; none names a weapon type.
- DBC requirements (`EquippedItemClass`/`EquippedItemSubClassMask`):
  - Base class spells (any specialization): Pulverize and Ram (17 ranks) require class 4, mask 64 (shield); Broad
    Sweep, Heavy Blow and Reprisal require any melee weapon (class 2, mask 173555); Spear Throw requires class 4
    mask 0 (any armor), not a thrown weapon; Hammer of the Law (mask 34961), Battle Rush (64) and Standard of
    Valiance (-1) carry `EquippedItemClass` -1 and are inert.
  - Tab 7: Bastion `802283` requires class 4, mask 64; Heavy Blow `803129` and Hold the Line `803830` require any melee
    weapon in the main hand (`AttributesEx3` 0x400).
  - Tab 49: Axe Training `704515`, `707818`, `712474` (class 2, mask 1, one-handed axe), Mace Training `705336`,
    `707819`, `712475` (mask 16, one-handed mace), Sword Training `802297`, `803831`, `807891` (mask 128, one-handed
    sword), One-Handed Mastery `300541` (mask 41105: one-handed axe, mace, sword, fist, dagger), Centurion Strike
    `802286` (any melee main hand, "plus an additional effect based on your weapon": sword, axe or mace).
    Polearm Training (mask 64, class -1) is inert.
  - Tab 87: Press the Attack `801219` and Reflective Shield `300927` require class 4, mask 64; Counter Stance
    `802188` (mask 41105) and Lord of the Arena `802290` (mask 64) are class -1, inert.
  - Tab 48: no rank has a class requirement.
- Squidbots (Zyth45/mod-playerbots branch `coa`, `src/Ai/Coa/CoaSpecStatWeights.h:305-307`, read from GitHub on
  2026-12-03, file head 318e80b698): Gladiator, Inspiration and Vanguard all take the weapon shape `shield`.
- Sidekick snapshot (`~/CoaServer/reference/snapshots/sidekick/data.js`, `coaWeapons.Guardian`): all three
  specializations "1H + Shield", main hand "One-hand melee" (high); Vanguard "Bastion requires a shield", the others
  "Press the Attack requires a shield".
- Live starter equipment (`LiveStarterItems`, `AscensionCustomClassData.h`, class 18): slot 15 629951 Dull Shortsword
  (1H sword, subclass 7, inventory type 13) and slot 16 629929 Studded Buckler (shield, subclass 6).
- Proficiencies: the class 18 live baseline (`AscensionLiveBaselineData.h`) holds Axes 196 (skill 44), Maces 198 (54),
  One-Handed Swords 201 (43), Bows 264, Guns 266, Thrown 2567, Crossbows 5011 and Shield 9116 (433);
  `ClassProficiencies` holds 201, 202, 264, 266, 750, 2567, 5009, 5011 and the armors and Shield 9116; talents add
  Polearms 200 (Polearm Training `802299`, `803832`, `807892`) and Two-Handed Maces 199 (Shieldlord's Strength
  `803738`). The one-hand axe, mace and sword are all proficient.
- Items (RAM `acore_world.item_template`, queried 2026-12-03): `Quality` 1, `stat_type1`, `spellid_1`,
  `RandomProperty` and `RandomSuffix` 0, `AllowableClass` -1, `Flags` 0, `ScriptName` empty, no `item_template_coa`
  row, no pending SQL touching them; `ItemAddon.dbc` PvE Power (field 38) and PvP Power (field 39) 0 for all four:
  - `2027` Scimitar (2/7, inv 13, ilvl 19, req 14): `17.25-28.75`, `2300` ms, norm `2.4`.
  - `2029` Cleaver (2/0, inv 13, ilvl 20, req 15): `17.325-28.875`, `2200` ms, norm `2.4`.
  - `2028` Hammer (2/4, inv 13, ilvl 21, req 16): `19.98-33.3`, `2400` ms, norm `2.4` (Primalist item).
  - `17190` Ornate Buckler (4/6, inv 14, ilvl 47, req 42, armor 1033, block 20).
- Shield choice: Guardian formulas read the equipped shield (Ram adds its effective block value, Footman's Call adds a
  block-value share to Pulverize, Shield Combat grants attack power equal to the raw block rating;
  `docs/coa/guardian-completion.md`), so the block value 1 of `2129` would put every such reading on a rounding edge.
  `2451` (block 23) and `2444` (block 23) were rejected because their `ItemAddon.dbc` record carries PvE Power 38 and
  25 (`docs/coa/item-power.md`: +0.05% damage dealt to and -0.05% damage taken from creatures per point at level 60),
  which would scale every damage and mitigation reading; `17190` (block 20) is the highest block among clean
  Quality 1 shields with required level 60 or below and no power. `3990` (block 23) and `3987` (block 21) are
  Quality 0.
- Extra sets (M-1-A1, M-1-B2):
  - `Inspiration Ballads` has the hands of `Inspiration`. The talent synchronisation removes a Ballad the talent does
    not want, so a generated scenario of `574340` or `574364` learns `505344` Inspiring Leader through the set. `505344`
    itself stays on `Inspiration`, otherwise `check_weapon_set_relearns` refuses its scenarios. The probe of ADR 0001
    shows both Ballads known and castable after the base steps and 1500 ms, so the set does not need `800311` or
    `805150`.
  - `Gladiator Polearm` serves the clause of Polearm Training `802299`, `803832`, `807892` ("While a polearm is
    equipped, your melee abilities have $s1 yds increased range"; class -1 mask, so `armed_for` never selects it) and
    the polearm branch of Centurion Strike. `Player.cpp:14417-14421` allows a polearm with a shield only with one of the
    three ranks, hence `weapon_set_spells` [802299]; the range is `Player::GetMeleeAbilityRangeBonus`
    (`Player.cpp:14424-14432`).
  - `Vanguard Two-Handed Mace` serves the clause of Shieldlord's Strength `803738` ("You may now use two-handed Maces
    and can now equip two-handed Maces with a shield"; `Player.cpp:14421`, Titan Grip effect removed at load,
    `AscensionGuardianCompletion.cpp:259-262`), hence `weapon_set_spells` [803738]. Its Stamina and Heavy Blow clauses
    stay on the `Vanguard` set.
  - Items: filter Quality 1, no stats, spell or random property, `ItemAddon.dbc` fields 38 and 39 equal 0, required
    level at most 60. `420` Simple Spear (2/6, inv 17, ilvl 4, req 1): `5.4375-9.0625`, `2900` ms, norm `3.3`; it is the
    only Quality 1 polearm of that filter besides `15810` and `15811`, whose `ItemAddon.dbc` PvP Power is 48. `420` has
    an `item_template_coa` row (an `item_dbc_sha256` record) that no formula reads (`src` names the table only in the
    `AscensionCompat.cpp:11004` consistency check). `2525` War Hammer (2/5, inv 17, ilvl 35, req 30): `70.88-99.92`,
    `3500` ms, norm `3.3`; `2533` was rejected for its PvP/PvE Power 48.
- Unsourced: exact level-60 items; the one-hander type of Vanguard and Inspiration (any melee works; the sword is the
  live starter's type and in both proficiency lists); the axe `2029` and mace `2028` among clean one-handers of their
  subclass (picked for item level parity with the Scimitar).

`default_weapon_set` is `Vanguard`. `weapon` equals its main hand (`2027`, skill line 43). `alternate_weapons` and
`off_hand_weapons` are empty. `skill_lines` gains 43 and 433 from the sets and 44 and 54 from the two extra sets.

`spell_weapon_sets` has 174 entries (the 172 below plus `574340` and `574364` -> `Inspiration Ballads`), computed as the
Witch Hunter test does (tab of each rank, then
`values.armed_for` with that tab's set; no remap): tab 7 ranks Vanguard, tab 48 Inspiration, tab 49 Gladiator, except
Axe Training `704515`, `707818`, `712474` -> `Gladiator Axe` and Mace Training `705336`, `707819`, `712475` ->
`Gladiator Mace`, because `armed_for` falls through the Gladiator and Vanguard sets to the first set whose weapon fits
the DBC requirement. Tab 87 and tab 1 ranks take the default set (not listed). Value counts: Vanguard 56, Inspiration
55, Gladiator 55, Gladiator Axe 3, Gladiator Mace 3. Centurion Strike `802286` and One-Handed Mastery `300541` resolve
to Gladiator (sword), which is right for generated value scenarios (M-1-B3): Centurion Strike's axe (guaranteed crit),
mace (armor ignored) and polearm (extra stab; the streamed text of 802738 says "Swipe ... an additional time") clauses
each need a behaviour entry naming `weapon_set` `Gladiator Axe`, `Gladiator Mace` or `Gladiator Polearm`
(`AscensionClassMechanics.cpp:1339-1341` axe and mace auras, `:1389-1398` sword and polearm events), and a clause read
on the sword set is not a proof of another branch; One-Handed Mastery keeps the sword set and its control arm can wear
the polearm set. The behaviour entries come with the ledger batches. Every set holds the
shield, so Pulverize, Ram, Bastion, Press the Attack and Reflective Shield (class 4 requirements, which
`profile.unfit_reason` does not read) are measured with a shield in every case. Any `extra_spells` rank with a class 4
mask 64 requirement needs the same kind of explicit entry only if its tab set lacks a shield (none: all sets have one).

`skill_lines` stays `[43, 67, 68, 69, 91]`; `with_weapon_set` adds 44 (Gladiator Axe), 54 (Gladiator Mace), 229
(Gladiator Polearm), 160 (Vanguard Two-Handed Mace) and 433 (shield) at measurement time. Line 91 (Moon Guard) stays
(M-1-A4): it comes from `SkillLineAbility` row 88972 (line 91, spell 804383 Vanguard's Shield, a class 18 Vanguard
spell), and it is inert: the `skill_lines` only drive the base `set_skill` and `skill_value` steps and the level-scaled
tooltip rank (ADR 0014), 804383 and its `@s:` spell 804384 have no `EffectRealPointsPerLevel`, the 120 line 91 rows
all have `AcquireMethod` 0 so setting the skill learns nothing (`Player::learnSkillRewardedSpells`), and no server
code reads skill 91. Finished class files keep foreign lines from the same derivation (Bloodmage 48, Venomancer 48,
Necromancer 77). `reference_stats` come from the Vanguard naked run (below).

## Consequences

- A behaviour, proc or trigger entry is measured with the weapons of its own specialization.
- Quality 1 low-level items with no stats, spell, random property or PvE/PvP Power (M-1-B1): every weapon-damage claim
  is judged against the equipped weapon's own figures; item levels 19-47 enter no class 18 formula read here.
- The shield `17190` has block value 20 and armor 1033: block-value claims read on a total well above rounding, and
  no claim compares its armor across classes (the shields of Cultist, Sun Cleric and Starcaller have armor 41).
- Naked runs of the first five sets passed (reports in `apply-report.md`): both equip steps completed for each, so the
  sword,
  axe, mace and the shield `17190` (skill 433, level 42 requirement) equip on the level 60 reference character.
  Measured reference stats are identical across the five sets: attack power 408, ranged attack power 130, spell power 0,
  stats 124/80/118/26/42, skills 300; `weapon_damage_min` differs by weapon (sword 84.28, axe 81.44, mace 89.92).
- Naked runs of the two item sets (runs 20261203-190411 and -190445, both passed, every equip step completed):
  `Gladiator Polearm` learned 802299, equipped 420 and 17190, skill 229 and 433 read 300, attack power 408,
  `weapon_damage_min` 89.95; `Vanguard Two-Handed Mace` learned 803738, equipped 2525 and 17190, skill 160 and 433 read
  300, attack power 408, `weapon_damage_min` 172.88, and Stamina (stat 2) 135 against 118 on the other sets
  (observation, the cause is not traced here).
- If the owner changes an unsourced item choice, only that item changes, and the naked run and the pair repeat.
