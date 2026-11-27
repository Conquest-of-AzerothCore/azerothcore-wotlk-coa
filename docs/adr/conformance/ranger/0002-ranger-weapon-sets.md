# 0002. Ranger weapon sets

- Status: accepted
- Date: 2026-11-27

## Context

The scaffold armed the Ranger (class 21) with item `49340` "Monster - Icecrown - 1H Sword - D03 - Blue" (subclass 7,
skill 43) and the alternate `72038` "Placeholder 1H Axe" (subclass 0, skill 44), with no off hand and no ranged weapon.
With that file no shot (Bow/Crossbow masks 262148 and 262156) and no off-hand strike can be armed, so those ranks stay
unmodelled. The class has three `CharacterAdvancement.dbc` (`ClassType` 23) specialization tabs, `54` Archery, `55`
Dueling and `2` Survival, plus tab `87` (`Class`); `ChrSpecs.dbc` rows `28` `ARCHERY`, `29` `SURVIVAL`, `30` `DUELING`
(class token `RANGER`). The weapon conditions of the class do not follow the tabs: every specialization fires shots,
and inside Dueling the talents split between a polearm build and a dagger/dual-wield build.

## Options

- One reference weapon with alternates (the scaffold shape): a spell without a DBC requirement never leaves the first
  weapon, so the polearm talents would never see a polearm.
- One weapon set per specialization (ADR 0681): Archery, Survival and Dueling would wear the same melee pair and bow,
  and the Dueling polearm build would still have no set.
- One weapon set per weapon build (ADR 0681 mechanism): a dual-dagger set with a bow as the default, and a polearm set
  with the same bow for the polearm-conditioned spells.

## Decision

`classes/ranger.json` holds two `weapon_sets`:

| Set | Main hand | Off hand | Ranged | `weapon_set_spells` |
|---|---|---|---|---|
| Daggers (default) | 2534 Rondel (1H dagger, skill 173) | 2534 Rondel (1H dagger, skill 173) | 3027 Heavy Recurve Bow (bow, skill 45) | none |
| Polearm | 15811 Heavy Spear (2H polearm, skill 229) | none | 3027 Heavy Recurve Bow (bow, skill 45) | none |

Sources:

- Proficiencies: Daggers `1180` (skill `173`), Bows `264` (skill `45`) and Polearms `200` (skill `229`) are class 21
  rows of `AscensionLiveBaselineData.h` `Proficiencies` (lines 921-929), granted by `InitializeLiveBaseline`
  (`AscensionCompat.cpp:1406-1413`). The same class 21 rows also grant One-Handed Axes `196` (skill `44`),
  One-Handed Swords `201` (skill `43`), Crossbows `5011` (skill `226`), Fist Weapons `15590` (skill `473`) and
  `9077` Leather and `9078` Cloth (skills `414` and `415`). The sets use only daggers, polearm and bow because those
  are the weapon types the sourced spell conditions below name; a one-hand sword was a legitimate weapon type, and
  was rejected only as the prop item `49340`. `ClassProficiencies` (`AscensionCustomClassData.h:1438-1442`)
  holds Bows, Daggers and Crossbows but not Polearms; class 21 has no `TalentProficiencies` row.
- Hand layout: the class 21 starter outfit (`LiveStarterItems`, `AscensionCustomClassData.h:1673-1675`) is 484323
  Weathered Knife (dagger, slot 15), 484373 Weathered Axe (one-hand axe, slot 16) and 484322 Old Bow (slot 17). Dual
  Wield `674` is a class 21 live baseline spell (`AscensionLiveBaselineData.h:160`), as for the Witch Hunter, whose dual
  default set has no `weapon_set_spells`.
- Daggers: Wild Strike `800083` ("If dual wielding, deals additional Weapon Damage with your off-hand weapon"; its
  off-hand strike `560962` has `EquippedItemClass` 2, mask 173555 and the off-hand `AttributesEx3` flag); Rusty Shiv
  `561315` (mask 32768, Dagger); Marked for Death `806973` ("While you have daggers equipped"; trigger `806974` mask
  32768); Assault `803108` (1.75x with a dagger, `AscensionRangerAssault.cpp:42-46`); Flank `804940` (2x with a
  dagger); Serrated Shot's trigger `802038` (mask 173555). Marked for Death `806973` and Rusty Shiv `561315` also
  support the dagger off hand: the first requires daggers by tooltip, the second a dagger by its DBC mask.
- Polearm: Skewer `800093` (mask 64 with the main-hand `AttributesEx3` flag); Beatdown `705047`, Ambuscade `705053`,
  Polearm Craft `707885`, Trueshot Lodge Training `803113`/`803855` and Tip of the Spear `807023` name a polearm in
  their tooltips, and their triggers `706586`, `707887`, `712481`, `803854`, `807024` require mask 64;
  `spell_ascension_ranger_polearm_gate` (`AscensionRangerSecondary.cpp:178-193`) gates `803854`, `707887` and `712481`.
- Ranged: every Archery, Survival and Class shot requires mask 262148 or 262156, or uses the ranged slot; the bow
  fits both masks. Custom classes need no ammunition (`Spell.cpp:7960-7963`).
- Items (effective world database, RAM `acore_world.item_template`, queried 2026-11-27; `Item.dbc` class, subclass and
  inventory type agree): `Quality` 1, all `stat_type` and `spellid` 0, `AllowableClass` -1, `AllowableRace` -1,
  `Flags` 0, `FlagsExtra` 0, not a Monster or Placeholder prop:
  - `2534` Rondel (2/15, inv 13, ilvl 44, req 39): `28.46-45.46`, `1600` ms, norm `1.7` (Bloodmage and Cultist item).
  - `15811` Heavy Spear (2/6, inv 17, ilvl 35, req 30): `77.24-108.2`, `3800` ms, norm `3.3`; the highest clean
    polearm.
  - `3027` Heavy Recurve Bow (2/2, inv 15, ilvl 25, req 20): `20.8-39.7`, `2400` ms, norm `2.8`; the highest clean bow.
- Unsourced: exact level-60 items; bow versus crossbow (`15809` Heavy Crossbow also fits every shot); the off-hand item
  type (the starter off hand is an axe, the set uses a second dagger).

Rejected items: the scaffold props `49340` and `72038`; the starter items `484323`, `484373`, `484322` (item level 3).

`default_weapon_set` is `Daggers`. `weapon` equals the `Daggers` main hand (`2534`). `alternate_weapons` is empty.
`off_hand_weapons` is [`2534` at slot 16]. `skill_lines` is `[76, 77, 78, 173]` (`43` Swords of the scaffold prop is
removed; `with_weapon_set` adds `45` Bows for both sets and `229` Polearms for `Polearm`).

`spell_weapon_sets` maps 7 ranks to `Polearm`: `705047`, `705053`, `707885`, `800093`, `803113`, `803855`, `807023`.
Every other class spell rank, the class-wide tab `87` and the `extra_spells` ranks stay on `Daggers`. With the sets
merged, `profile.armed` fits every Ranger rank that has a weapon requirement (149 ranks of 45 spells); only the stock
Throw `2764` (Thrown) fits no set and stays outside the sets.

## Consequences

- A behaviour, proc or trigger entry of a polearm talent is measured with the polearm; every other entry with two
  daggers and the bow.
- Trueshot Lodge Training measures its polearm clause; its off-hand damage clause has no off-hand swing in that set.
  Beatdown's base chance and Wild Strike's off-hand strike under Tip of the Spear are each measured in one weapon
  state only.
- Assault `803108` and Flank `804940` both carry `EquippedItemSubClassMask` 173555, which includes subclass 6
  (polearm), so the Polearm set measures their non-dagger damage and the Daggers set their dagger damage.
- If the naked run refuses the off-hand Rondel, `weapon_set_spells` gains `{"Daggers": [674]}`.
- If the owner changes an unsourced item choice, only that item changes, and the naked run and the pair repeat.
