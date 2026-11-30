# 0001. Primalist weapon sets

- Status: accepted (provisional number, numbered at merge)
- Date: 2026-11-27

## Context

The scaffold armed the Primalist (class 31, `CLASS_WILDWALKER`, `SpellFamilyName` 37) with item `72038` (1H Axe,
subclass 0, skill 44) and the alternate weapon `2000265` (Bow, subclass 2, skill 45). Primalist conformance requires a
researched weapon table per specialization before any counted pair
([ADR 0681](../../0681-a-specialization-wears-its-own-weapon-set.md)), with equip-prerequisite spells learned per set
via `weapon_set_spells` when needed
([ADR 1182](../../1182-a-weapon-set-can-learn-the-spells-it-needs-to-be-equipped.md)). The class has four
`CharacterAdvancement.dbc` (`ClassType` 31) specialization tabs — `82` `Primal` (`Wildwalker`), `83` `Geomancy`
(`Geomancy`), `84` `Life` (`Grovekeeper`) and `91` `MountainKing` (`Mountain King`) — plus tab `87` (`Class`) for
class-wide spells. `ChrSpecs.dbc` rows `58` `LIFE`, `59` `PRIMAL`, `60` `MOUNTAINKING` and `95` `GEOMANCY` (class token
`WILDWALKER`) display as Grovekeeper, Wildwalker, Mountain King and Geomancy.

## Options

- One reference weapon with alternates (the scaffold shape).
- One weapon set per specialization (`weapon_sets`, ADR 0681), omitting `weapon_set_spells` where Dual Wield (`674`) is
  granted natively at login.

## Decision

`classes/primalist.json` holds four `weapon_sets` (frozen 2026-11-27, D-2):

| Set | Spec (`ChrSpecs`) | Main hand | Off hand | Ranged | `weapon_set_spells` |
|---|---|---|---|---|---|
| Wildwalker (default) | 59 (`PRIMAL`) | 2533 War Maul (2H mace, skill 160) | none | none | none |
| Mountain King | 60 (`MOUNTAINKING`) | 2028 Hammer (1H mace, skill 54) | 2028 Hammer (1H mace, skill 54) | none | none |
| Grovekeeper | 58 (`LIFE`) | 2533 War Maul (2H mace, skill 160) | none | none | none |
| Geomancy | 95 (`GEOMANCY`) | 2028 Hammer (1H mace, skill 54) | none | 5239 Blackbone Wand (wand, skill 228) | none |

Sources:

- Proficiencies: `SynchronizeProficiencies` (`AscensionCompat.cpp:1297-1315`) enforces
  `AscensionLiveBaseline::Proficiencies` (`AscensionLiveBaselineData.h:1034-1045`), granting 1H/2H Axes (`196`/`197`),
  1H/2H Maces (`198`/`199`), Polearms (`200`), Bows (`264`), Wands (`5009`), Fist Weapons (`15590`), and Cloth through
  Plate armor (`9078`, `9077`, `8737`, `750`), with 0 `TalentProficiencies` rows (`AscensionCustomClassData.h:1520-1536`).
  Primalist cannot equip Staves (`227`), Daggers (`1180`), 1H/2H Swords (`201`/`202`), Shields (`9116`), Guns (`266`),
  Crossbows (`5011`), or Thrown (`SkillRaceClassInfo.dbc` row `233` excludes class 31 from skill `176`). CoA Knowledge
  MCP `rules:coa:equipment` (`weaponPermissions.Primalist`) agrees: `dualWield: true`, `shield: false`, no Staff,
  Dagger, Sword, or Titan's Grip.
- Dual Wield (native at login): `AscensionLiveBaselineData.h:308-317` and `AscensionCustomClassData.h:782-791` grant
  `674` Dual Wield natively at level 1 (and `LiveStarterItems` at `AscensionCustomClassData.h:1770-1771` equips dual
  `629941` Stone Mallet). `Player::CanTitanGrip` (`Player.cpp:14267-14276`) has no Primalist override. Because `674` is
  already known at spawn, `weapon_set_spells` is omitted (matching `witch_hunter.json`).
- Wildwalker: Squidbots shape `"twoHand"` (`CoaSpecStatWeights.h:255-270`, `weaponDps` weight `14` in MCP); `Totemic
  Smash` (`800178` chain, tab `82`) carries 2H `SubMask` `1378` and `Rylak's Bite` (`706342` chain) carries melee
  `SubMask` `173555`; `Primal Weapons` (`537218`, `AscensionPrimalistWeapons.cpp:24-45`) activates `704098` `Primal
  Weapon: Primal Might` on `INVTYPE_2HWEAPON` (24 players and 1,657 ticks across the 186-log combat archive vs 0 events
  for 1H `801242` `Bestial Might`, with single-weapon 2.68–2.82 s median swing intervals).
- Mountain King: `ChrSpecs.dbc` ID `60` describes *"wielding two powerful weapons"*; Squidbots shape `"dualWield"` and
  no shield (`CoaSpecialization.cpp:246`); `Bash` (`680964`) and `Mountain Hammer` (`681130` chain, 6 ranks) require 1H
  melee (`EquippedItemClass` 2, `EquippedItemSubClassMask` `41105`); `Stone Soldier` (`570157`/`570225`) and `Terrasmash`
  (`706220`) operate on the off-hand weapon; combat-log archive records 0 blocks across sampled Primalist logs, 5,931
  `680949` `Bashed` hits (14 logs, 4 players), 6,030 `804002` `Geode` off-hand procs (13 logs, 5 players), and bimodal
  fast dual-wield swing bands (0.55 s median interval).
- Grovekeeper: melee/hybrid healer (`ChrSpecs` 58, Strength/Intellect; Squidbots `Wildclaw` melee play and MCP
  `weaponDps` `14`). Tab `84` talent `Power Hammer` (`303014`, `AscensionPrimalistPowerHammer.cpp:15-25`) requires
  `INVTYPE_2HWEAPON` (`303030` `SubMask` `132450`). `2533` War Maul satisfies `Power Hammer`, `Nature's Fury` (`300742`),
  `Grove Training` (`92150`), and baseline `Wildclaw` (`800140`).
- Geomancy: caster DPS (`ChrSpecs` 95, Intellect; Squidbots `"caster"` with `Wand` filler; 0 weapon-gated spells in tab
  `83`; 0 tab-83 events in the 186-log archive). Because Primalist lacks Staff proficiency, Geomancy wears `2028` Hammer
  in the main hand plus `5239` Blackbone Wand in the ranged slot (backed by level-1 `5019` Wand and `5009` Wands
  proficiency).
- Forms: `Golem Form` (`805335`, tab `83`) uses `SpellShapeshiftForm.dbc` ID `59` (`attackSpeed = 0`), leaving
  `IsAttackSpeedOverridenShapeShift()` and `IsInFeralForm()` false so equipped weapon damage and speed apply normally.
- Items (effective world database, RAM `acore_world.item_template`, and server `/srv/coa/server-data/dbc/Item.dbc`,
  verified 2026-11-27): all three rows have `Quality` 1, `ItemLevel > 0`, `RequiredLevel <= 60`, `stat_type1..10` all 0,
  `stat_value1..10` all 0, `spellid_1..5` all 0, `AllowableClass` -1, `Flags` 0, `FlagsExtra` 0, non-Monster:
  - `2533` War Maul (`Item.dbc` 2/5, inv 17, ilvl 45, req 40): `84.53–119.41` physical, `3300` ms, norm `3.3`, skill `160`.
  - `2028` Hammer (`Item.dbc` 2/4, inv 13, ilvl 21, req 16): `19.98–33.3` physical, `2400` ms, norm `2.4`, skill `54`.
  - `5239` Blackbone Wand (`Item.dbc` 2/19, inv 26, ilvl 46, req 41): `39.0–74.0` shadow (`dmg_type1` 5), `1600` ms, norm
    `2.8`, skill `228` (matches `felsworn.json`, `cultist.json` and `bloodmage.json`).
- Unsourced: exact level-60 item IDs for all four specializations and slots; Wildwalker/Grovekeeper 2H Mace (`2533`) vs
  2H Axe (`2531`) vs Polearm preference; Mountain King 1H Mace (`2028`) vs 1H Axe (`927`) vs Fist preference; Geomancy
  main-hand 1H Mace (`2028`) vs 2H Mace (`2533`) preference (0 live Geomancy log events); ranged slot for Wildwalker,
  Mountain King and Grovekeeper (left `null`; 0 `Wand`/`Shoot` events across all 82 Primalist player-log pairs).

Rejected items:

- Scaffold placeholders `72038` and `2000265` (Bow, skill 45); removed and `alternate_weapons` is empty.
- Non-proficient weapons `2535` War Staff, `2534` Rondel, `49340` (1H Sword) and `2129` Large Round Shield; novelty food
  items (`19292`/`19293`); TBC PvE Power items (`30749`–`30759`); custom off-hand `2021258`.

`default_weapon_set` is `Wildwalker`. `weapon` equals the `Wildwalker` main hand (`2533` War Maul). `alternate_weapons`
and `off_hand_weapons` are empty. `skill_lines` is `[110, 112, 114, 160, 496]` (`110` Wildwalker, `112` Geomancy, `114`
Grovekeeper, `160` Two-Handed Maces, `496` Mountain King; `44` Axes from scaffold `72038` is removed; `with_weapon_set`
appends `54` Maces for `Mountain King`/`Geomancy` and `228` Wands for `Geomancy`).

`spell_weapon_sets` maps all 249 specialization ranks across the four `CharacterAdvancement` tabs (0 multi-tab overlaps):
tab `82` (`Primal`) to `Wildwalker` (64), tab `83` (`Geomancy`) to `Geomancy` (60), tab `84` (`Life`) to `Grovekeeper`
(66), and tab `91` (`MountainKing`) to `Mountain King` (59). The 47 class-wide ranks of tab `87` and all 113 ranks of the
38 `extra_spells` stay unmapped and inherit `default_weapon_set` (`Wildwalker`). Zero spells required a DBC-requirement
remap (`Wildclaw` `800140` fits `Wildwalker`; `Bash` `680964` and `Mountain Hammer` `681130` fit `Mountain King`;
`Power Hammer` `303014` fits `Grovekeeper`).

### Live 4-set naked verification

Verified in one batched `coa-verify --ram --stages gameplay --fresh-databases` run (stamp `20261127-140143`, 4 passed /
0 failed, 33.0 s, 0 `EQUIP_ERR` messages across all 4 sets; level 60 Human Primalist):

| Set | AP | RAP | SP (1–6) | Stats (STR/AGI/STA/INT/SPI) | Skills at 300 | `weapon_damage_min` |
|---|---:|---:|---:|---|---|---:|
| `Wildwalker` (default) | 126.0 | 47.0 | 0.0 | 73 / 57 / 75 / 100 / 108 | `110, 112, 114, 160, 496` | `114.229996` |
| `Mountain King` | 126.0 | 47.0 | 0.0 | 73 / 57 / 75 / 100 / 108 | `110, 112, 114, 160, 496, 54` | `41.580002` |
| `Grovekeeper` | 126.0 | 47.0 | 0.0 | 73 / 57 / 75 / 100 / 108 | `110, 112, 114, 160, 496` | `114.229996` |
| `Geomancy` | 126.0 | 47.0 | 0.0 | 73 / 57 / 75 / 100 / 108 | `110, 112, 114, 160, 496, 54, 228` | `41.580002` |

`reference_stats` in `classes/primalist.json` is recorded from the live `Wildwalker` run (`AP 126.0`, `RAP 47.0`,
`SP 1..6 = 0.0`, `stat 0..4 = 73/57/75/100/108`, `skill 110/112/114/160/496 = 300.0`).

## Consequences

- Each behaviour, proc or trigger entry is measured with the weapons of its own specialization.
- `Mountain King` equips dual `2028` Hammers cleanly using native level-1 `674` Dual Wield without `weapon_set_spells`.
- If the owner changes any unsourced item choice later, only that item changes and the naked run and pair repeat.
