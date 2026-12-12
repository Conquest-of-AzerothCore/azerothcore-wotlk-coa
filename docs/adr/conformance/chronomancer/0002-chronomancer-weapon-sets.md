# 0002. Chronomancer weapon sets

- Status: accepted
- Date: 2026-12-08

## Context

The scaffolded Chronomancer (`class_id` 22, `ChrSpecs.dbc` class token `CHRONOMANCER`, `SpellFamilyName` 28) class file
arms the character with item `68013` ("Monster - Mace1H, Firemaul of Destruction", subclass 4, skill 54) in slot 15 and
alternate `14392` ("Durability Staff", ilvl 1 QA item, subclass 10, skill 136) in slot 15, with no ranged weapon in
slot 17. Owner rule O-10 requires a researched weapon table per specialization before any counted pair ([ADR
0681](../../0681-a-specialization-wears-its-own-weapon-set.md)). The class has three `CharacterAdvancement`
(`ClassType` 24) specialization tabs — `56` Duality (`Infinite`), `57` Time (`Artificer`) and `58` Displacement
(`Time`) — plus tab `87` (`Class`); `ChrSpecs.dbc` rows `31` `DISPLACEMENT` "Time", `32` `DUALITY` "Infinite" and `33`
`TIME` "Artificer".

## Options

- One reference weapon with alternates (the scaffold shape): uses Monster prop `68013` and QA item `14392`, leaves
  `skill_lines` with Maces (`54`) instead of Staves (`136`), and omits the ranged wand slot, leaving 16 obtainable
  wand-gated spells/triggers unfit (`Wand`, all 7 ranks of `Wand of Time`, all 5 ranks of `Artificer's Wand`,
  `Artificer's Wand` Damage, `Singularity Core` Damage and `Discovery`).
- One-handed Dagger or Mace plus a Held Off-hand (`InventoryType` 23): One-Handed Maces (`198`) and Daggers (`1180`)
  appear only in `AscensionLiveBaselineData.h:931-935`, not in `ClassProficiencies`
  (`AscensionCustomClassData.h:1444-1446`); no clean non-dev, non-fish Quality 1 `InventoryType` 23 held off-hand exists
  in RAM `acore_world.item_template` (the only zero-stat Q1 rows are dev item `558898` `SID_offhand_1h` and fishing
  catches); Squidbots `caster` sets `wantsTwoHand = true`; and `LiveStarterItems` equips a 2H staff plus a wand.
- One weapon set per specialization (ADR 0681), mapped by advancement tab, each carrying a clean two-handed staff in
  slot 15 and a clean wand in slot 17, with slot 16 empty.

## Decision

`classes/chronomancer.json` holds three `weapon_sets`:

| Set | Tab | Main hand | Off hand | Ranged |
|---|---|---|---|---|
| Infinite (default) | 56 Duality | 2535 War Staff (staff, inv 17, skill 136) | none | 5239 Blackbone Wand (wand, inv 26, skill 228) |
| Artificer | 57 Time | 2535 War Staff (staff, inv 17, skill 136) | none | 5239 Blackbone Wand (wand, inv 26, skill 228) |
| Time | 58 Displacement | 2535 War Staff (staff, inv 17, skill 136) | none | 5239 Blackbone Wand (wand, inv 26, skill 228) |

Sources:

- Specialization texts (`ChrSpecs.dbc`, server set `/srv/coa/server-data/dbc`): 31 `DISPLACEMENT` "Time" (icon
  `_AuraCloak_Ice`, Spirit) "Bend the flow of aeons to mend wounds, delay incoming damage, and outmaneuver fate itself
  with elegant temporal mastery."; 32 `DUALITY` "Infinite" (icon `inv_enchant_philostone_lv2`, Intellect) "Rampant
  chaotic energies flow through you as you channel the power of the Infinite Dragonflight and use them with purpose to
  unmake your enemies."; 33 `TIME` "Artificer" (icon `inv_wand_1h_pvp400_c_01`, Spirit) "Weave fragmented echoes of time
  into your wand attacks to continually empower them or unleash single bursts of magic damage." Artificer explicitly
  names wand attacks; Infinite and Time name no weapon type.
- DBC requirements (`EquippedItemClass`/`EquippedItemSubClassMask`/`EquippedItemInventoryTypeMask`, `DmgClass`,
  `Attributes`/`AttributesEx3` and weapon-damage effects `17/19/31/58/121` across all 328 obtainable ranks, 482
  reachable spells and all 925 `SpellFamilyName == 28` rows):
  - Wand-requiring (`EquippedItemClass = 2`, `EquippedItemSubClassMask = 524288` = `1<<19`, Wands only) and ranged
    weapon-damage (`DmgClass = 3`, `Effect[0] = 121` `NORMALIZED_WEAPON_DMG` or `17` `WEAPON_DAMAGE_NOSCHOOL`,
    `Attributes & 0x2` `USES_RANGED_SLOT`) spells:
    - Baseline `ClassSpells` lvl 1 (`AscensionCustomClassData.h:418`): `5019` `Wand` (`IC=2, Sub=524288, DmgClass=3,
      Eff=17, Attr=0x10012`).
    - Baseline `ClassSpells` lvl 4 (`AscensionCustomClassData.h:426`, ranks 2-7 in `AscensionSpellProgressionData.h:1276-1281`):
      `520175`, `520702`-`520707` `Wand of Time` (`IC=2, Sub=524288, DmgClass=3, Sch=64, Eff=[121,2,0], Attr=0x50002`);
      replaced by `Timerend` (`801291`/`501831`-`501835`/`572578`) in Infinite via talent `707430`
      (`AscensionTalentReplacementData.h:60-63`).
    - Tab 57 (`Artificer`): `804478` `Artificer's Wand` replaces `Unmake` (`804418`) with `561284`/`561354`-`561357`
      (`IC=2, Sub=524288, DmgClass=1, Eff=6`, `AscensionTalentReplacementData.h:64-66`) triggering `561064` `Artificer's
      Wand` Damage (`IC=2, Sub=524288, DmgClass=3, Sch=124, Eff=121, Attr=0x2`); `804503`/`807950`-`807953`/`572417`
      `Shatter Echo` (`IC=-1, DmgClass=3, Sch=64, Eff=[121,31,0], Attr=0x50002`); `804438` `Singularity Core` -> `804437`
      Damage (`IC=2, Sub=524288, DmgClass=3, Sch=64, Eff=[121,31,0], Attr=0x50012`, `AscensionChronomancerTime.cpp:423-427,
      506-518` reads `AttackPower(RANGED_ATTACK)`); `500116` `Discovery` -> `806201` (`IC=2, Sub=524288, DmgClass=1,
      Sch=64, Eff=[121,3,0], Attr=0x40002`); `806204`/`806216` `Crystal Cannon` -> `704481` -> `560134` (`IC=-1,
      DmgClass=3, Sch=64, Eff=121, Attr=0x12`).
  - Zero obtainable Chronomancer spells require a melee weapon type, shield or off-hand, or deal melee weapon damage.
    Inherited stock `Block` (`107`, `IC=4, Sub=96`) is unusable (no Shield proficiency `9116`); `DmgClass = 2` on
    passives/CDRs `570061`, `706077`, `706096`, `706098`, `706099` and `707312` is inert (`IC=-1`, no weapon effect).
    Unobtainable `SpellFamilyName == 28` rows `804363`/`804364` (`Scimitar Strike`), `804366` (`Unearth`) and
    `704529`/`801879` (`Disintegration`, `IC=2, Sub=173555`) are absent from CA, progression, baseline and C++ code.
    `804464`/`804465` (`Starfire Shot`) sit only in `LegacyGeneratedClassSpells` (`AscensionCustomClassData.h:1020-1021`).
  - No Chronomancer talent requires a distinct weapon set (zero alternate sets, zero `weapon_set_spells`).
- Spell schools and wand-school safety: obtainable Chronomancer spells use single schools Arcane (`64`), Holy (`2`),
  Nature (`8`, `Warping Reality` `504602` and `Displacement` `806727`) and Physical (`1`), plus multi-school Chromatic
  (`124` = Fire|Nature|Frost|Shadow|Arcane), Holy+Arcane (`66`) and All Magic (`126`). All 36 Chronomancer `spell_proc`
  rows in RAM `acore_world` have `SchoolMask = 0`; the only school-filtered auras/code checks are `555729` Constant
  Recovery (Holy `2` threat), `572357`/`706114` (all magic `126`), `560528`/`570067`/`572851` (all `127`), and
  `680373`/`Ripple` (incoming Physical `1`). Neither Shadow (`5239`) nor Fire (`5238`) feeds a Chronomancer
  school-specific proc, while both avoid Arcane (`64`), Holy (`2`), Nature (`8`) and Physical (`1`).
- Squidbots (`Zyth45/mod-playerbots`, branch `coa`, commit `272c350`, local
  `~/CoaServer/slots/s2/parked-modules/mod-playerbots`): `CoaSpecStrategies.h:97-99` marks all three specs `"ranged"`
  (`Infinite` default DPS, `Artificer` DPS, `Time` Heal); `CoaSpecStatWeights.h:166-176,318-320` assigns all three weapon
  shape `"caster"`, `needsThrown = false`, with `Infinite` and `Time` penalizing AP `-1.0f` and `Artificer` leading with
  `STATS_TYPE_RANGED_DPS = 5.0f` ("Artificer fights with its wand"); `StatsWeightCalculator.cpp:778-809` sets
  `wantsTwoHand = true` for `"caster"` and penalizes shields `0.1f`; `ItemUsageValue.cpp:384-389` leaves the off-hand
  empty with a two-hander.
- Sidekick snapshot (`~/CoaServer/reference/snapshots/sidekick/data.js`): class summary lists `"weapons": "Wands"`;
  `coaWeapons.Chronomancer` marks `Infinite` and `Time` `"Caster weapon (staff or 1H + off-hand)"` (confidence `high`)
  and `Artificer` `"Wand + main-hand"` with `"ranged": "Slow, high-damage-range wand (core damage stat-stick)"`;
  `coaSpecGuides` Time lists `"weapon": "Staff / caster + off-hand"`.
- Live combat logs (`~/Projects/coa-log-history`, 32 Chronomancer players across 55 player-log pairs / 48 logs):
  - All three specs confirm Wand usage in live logs: Infinite (`5019` Wand and `520705` Wand of Time across 2 logs),
    Artificer (`520702`-`520707` Wand of Time, `561284`/`561357`/`561064` Artificer's Wand, `804503`/`572417` Shatter
    Echo, `804438`/`804437` Singularity Core, `704481`/`560134` Crystal Cannon and `5019` Wand across 16 pure + 6 mixed
    logs), and Time (`5019` Wand across 4 logs and `520702` Wand of Time across 2 logs).
  - `ENCHANT_APPLIED` confirms 2H staves on Time (`221840` Headmaster's Charge, `18608` Benediction) and Artificer
    (`18608` Benediction), plus 1H daggers on Artificer (`222048` Witchblade) and Infinite (`260441` Flarethorn).
    Staff-speed single-weapon melee swings appear on Time (~2.72-2.81 s) and Infinite (3.50 s); zero `BLOCK` events and
    zero dual-wield swings occur across all Chronomancer logs.
  - No Chronomancer video observations exist in `~/Projects/coa-video-evidence`.
- Live starter equipment (`AscensionCustomClassData.h:1560,1682-1691`, `rev_1787754600000000000.sql:265`,
  `rev_20260911_01_live_starter_templates.sql:71`): slot 15 `629948` Novice Staff (2H staff, 2/10, inv 17, ilvl 3), slot
  16 empty, slot 17 `484464` Time-worn Twig (wand, 2/19, inv 26, ilvl 3, Arcane `dmg_type1` 6); both rejected as ilvl 3
  starters.
- Proficiencies: `ClassProficiencies` (`AscensionCustomClassData.h:1444-1446`) grants Staves `227` (skill `136`), Wands
  `5009` (`228`) and Cloth `9078` (`415`); `AscensionLiveBaselineData.h:931-935` adds One-Handed Maces `198` (`54`) and
  Daggers `1180` (`173`). No Dual Wield (`674`), Shield (`9116`), or `TalentProficiencies` row exists for class 22.
- Items (RAM `acore_world.item_template` queried 2026-12-08 via `coa-verify-env:24.04`, `Item.dbc`, `ItemAddon.dbc`
  fields 1/38/39 per `AscensionItemAddonFile.h`, and `data/sql/base/db_world/item_template.sql`): Quality 1, all
  `stat_type1..10`/`stat_value1..10` 0, all `spellid_1..5` 0, `AllowableClass` -1, `AllowableRace` -1, `RequiredSkill`
  0, `Flags` 0, `FlagsExtra` 0, `RandomProperty` 0, `RandomSuffix` 0, `ScriptName` empty, `ItemAddon.dbc` PvE Power 0
  and PvP Power 0:
  - `2535` War Staff (2/10, inv 17, ilvl 45, req 40): `84.53-119.41`, `3300` ms, norm `3.3` (highest-ilvl clean Q1 staff
    in DB; base SQL `85-129`; matches `bloodmage.json`, `cultist.json`, `pyromancer.json`, `starcaller.json`,
    `venomancer.json`).
  - `5239` Blackbone Wand (2/19, inv 26, ilvl 46, req 41): `39.0-74.0` Shadow (`dmg_type1` 5), `1600` ms, norm `2.8`
    (highest-ilvl clean Q1 wand in DB; base SQL `39-74`; matches `bloodmage.json`, `cultist.json`, `felsworn.json`,
    `primalist.json`, `pyromancer.json`, `venomancer.json`).
  - Rejected: scaffold props `68013` and `14392`; starters `629948` and `484464`; logged Q4 weapons `18608`, `221840`,
    `222048`, `260441` (carry stats/spell power and PvE Power 48-96); higher-ilvl Q1 staff `106745` Gnarled Ashwood
    Staff (ilvl 63, req 58, `spellid_4` 101696, PvE Power 96) and Q1 wands `40018`-`40021` (ilvl 75, req 70,
    `spellid_4` 101645, PvE Power 45).
- Unsourced: exact level-60 items; exact clean staff pick `2535` War Staff and Staff vs 1H Dagger/Mace + OH preference
  for Infinite and Artificer; exact clean wand pick `5239` Blackbone Wand vs clean Fire alternative `5238` Pitchwood
  Wand (ilvl 45, req 40, `41-77` Fire, `1700` ms, PvE/PvP `0/0`).

`default_weapon_set` is `Infinite` (Squidbots default DPS spec). `weapon` equals its main hand (`2535`, skill line
`136`). `alternate_weapons` and `off_hand_weapons` are empty. `skill_lines` becomes `[79, 80, 81, 136]` (replacing
scaffold `54` Maces with `136` Staves; `with_weapon_set` adds `228` Wands at measurement time). Because Chronomancer
casts `DmgClass == 3` ranged weapon attacks (`Wand of Time`, `Artificer's Wand`, `Shatter Echo`, `Singularity Core`,
`Crystal Cannon`), `ratings` should add `ranged_hit_rating: 10000` alongside `spell_hit_rating`/`melee_hit_rating`/
`expertise_rating` `10000` (matching `ranger.json`, `starcaller.json`, `tinker.json`, `witch_doctor.json`,
`witch_hunter.json`).

`spell_weapon_sets` maps every rank of the class spells in tabs `56` (`Infinite`, 39 CA rows / 42 `class_spells` / 56
ranks), `57` (`Artificer`, 41 CA rows / 44 `class_spells` / 49 ranks) and `58` (`Time`, 39 CA rows / 42 `class_spells`
/ 53 ranks) — 158 ranks total; tab `87` (`Class`, 38 CA rows / 41 `class_spells` / 52 ranks) and `extra_spells` take
the default set (`Infinite`, not listed). Across all 333 checked Chronomancer ranks and triggered payloads against
`profile.weapon_set_unfit_reason`, 0 are unfit (without `5239`, 16 are unfit).

## Consequences

- Every Chronomancer spell rank — including baseline `5019` Wand, all 7 ranks of `Wand of Time`, all 5 ranks of
  `Artificer's Wand`, `Shatter Echo`, `Singularity Core` and `Discovery` — fits all three specialization weapon sets
  with zero unfit ranks.
- Clean Quality 1 items with zero stats, zero equip spells and 0/0 `ItemAddon.dbc` PvE/PvP Power keep `spell_power` at
  `0` for every caster coefficient check across all three specializations; Shadow school on `5239` avoids Chronomancer's
  single-school Arcane/Holy/Nature/Physical categories and feeds no Chronomancer school-specific proc.
- Applied 2026-12-08: `classes/chronomancer.json` carries `weapon` (`2535`), `default_weapon_set` `Infinite`,
  `weapon_sets` (three identical sets: `2535` slot 15, `5239` slot 17, no off hand), `alternate_weapons` and
  `off_hand_weapons` empty, `skill_lines` `[79, 80, 81, 136]`, `ratings.ranged_hit_rating` `10000` and
  `spell_weapon_sets` (158 ranks: Infinite 56, Artificer 49, Time 53). `profile.check_weapon_sets` passes; 0 of 211
  ranks (`class_spells` ranks + `5019`) are unfit, and the triggered payloads `806201`, `561064`, `804437` and `560134`
  are not unfit either.
- `reference_stats` measured by one naked run per set (stamps `20261208-101652`, `-101743`, `-101827`; each 1 passed,
  `VERIFY ALL: INCOMPLETE` because the scenarios are exploratory); both items equipped in every run and the three
  results are identical: attack power 23, ranged attack power 25, spell power (schools 1-6) 0, stats 33/35/49/125/135,
  skills 79/80/81/136 at 300; measured `weapon_damage_min` 89.95.
- `Discovery` `806201` has `DmgClass` 1 with `USES_RANGED_SLOT`: the harness resolves its hand to `main_hand`
  (`2535`) and the wand in slot 17 satisfies its `EquippedItemSubClassMask`; the class file needs no extra field.
- If the owner changes an unsourced item choice (e.g., `5238` Pitchwood Wand for a higher flat wand damage range on
  Artificer, or a 1H dagger on Infinite/Artificer), only that item changes, and the naked run and pair repeat.
