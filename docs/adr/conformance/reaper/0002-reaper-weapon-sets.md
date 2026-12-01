# 0002. Reaper weapon sets

- Status: accepted
- Date: 2026-11-30

## Context

The Reaper (class 30) has no class file yet. Owner rule O-10 requires a researched weapon table per specialization
before any counted pair ([ADR 0681](../../0681-a-specialization-wears-its-own-weapon-set.md)). The class has three
`CharacterAdvancement` (`ClassType` 32) specialization tabs, `79` Reaping, `80` Soul and `81` Domination, plus tab `87`
(`Class`); `ChrSpecs.dbc` rows `55` `SOUL`, `56` `REAPING` and `57` `DOMINATION` (class token `REAPER`; the bot and
community sources call Reaping "Harvest"). Here the weapon conditions follow the tabs: the Reaping and Domination
spells need a two-hander, the Soul spells two one-handers.

## Options

- One reference weapon with alternates (the scaffold shape): a spell without a DBC requirement never leaves the first
  weapon, so the Soul talents would never see an off hand.
- One weapon set per weapon build (Ranger ADR 0002 shape): a two-hander set and a dual set, with only the
  weapon-conditioned spells mapped to the dual set.
- One weapon set per specialization (ADR 0681), mapped by the advancement tab, Harvest and Domination wearing the same
  items.

## Decision

`classes/reaper.json` holds three `weapon_sets`:

| Set | Main hand | Off hand | Ranged | `weapon_set_spells` |
|---|---|---|---|---|
| Harvest (default) | 15811 Heavy Spear (2H polearm, skill 229) | none | none | none |
| Soul | 2534 Rondel (1H dagger, skill 173) | 2534 Rondel (1H dagger, skill 173) | none | none |
| Domination | 15811 Heavy Spear (2H polearm, skill 229) | none | none | none |
| Swords (Dirge only) | 2027 Scimitar (1H sword, skill 43) | 2027 Scimitar (1H sword, skill 43) | none | none |
| Mixed (Dirge only) | 2534 Rondel (1H dagger, skill 173) | 2027 Scimitar (1H sword, skill 43) | none | none |
| MixedReversed (Dirge only) | 2027 Scimitar (1H sword, skill 43) | 2534 Rondel (1H dagger, skill 173) | none | none |

Sources:

- Specialization texts: `ChrSpecs.dbc` 56 "Reap the life essence of your foes to empower crushing two-handed strikes";
  57 "Crush your foes with powerful soul magic while parrying their attacks" (no weapon type); 55 names no weapon. The
  live class interface text (Adûnâi text archive, September 2026, "Combat Style"): Soul "assassinate key targets from
  stealth with dual weapons", Harvest "strike foes with powerful two-handed attacks".
- Two-hander: Slaughter `500373` ("Eradicate an enemy with your scythe"), Crow's Harvest `504011`, Doomrend `800172`
  (Reaping), Dreadwake `803992` and Requiem `805717` (Domination) require `EquippedItemClass` 2, mask 1378 (two-handed
  axe, mace, polearm, sword, staff). Squidbots (Zyth45/mod-playerbots `coa` aa3103af45,
  `CoaSpecStatWeights.h:346-347`) gives Harvest and Domination the weapon shape `twoHand`; the Sidekick snapshot gives
  both "Two-hand weapon". Combat logs (2026-08) show a Harvest/Domination player casting Slaughter, Doomrend, Crow's
  Harvest, Dreadwake and Requiem.
- Polearm: the class 30 starter weapon 484324 Faded Scythe (`LiveStarterItems`, `AscensionCustomClassData.h:1763`)
  and the kit item 2000005 Reaper Scythe (`StarterKits`, line 1568) are subclass 6, inventory type 17; Polearms `200`
  (skill `229`) is in both `ClassProficiencies` (`AscensionCustomClassData.h:1493`) and the live baseline
  `Proficiencies` (`AscensionLiveBaselineData.h:1024`).
- Dual one-handers: Dirge `801328` ("Strike the enemy with both weapons, dealing $s1% (${$m2*1.85}% if a dagger is
  equipped) Weapon Damage ... with each") requires mask 41105 (one-handed axe, mace, sword, fist, dagger) with the
  main-hand and off-hand `AttributesEx3` flags, and `CheckDirgeWeapons` (`AscensionReaperDirge.cpp:41-48`) refuses it
  without both weapons; its hit `801311` and Soulforged Weaponry's proc `705964` require an off-hand weapon. Squidbots
  gives Soul `dualWield` (`CoaSpecStatWeights.h:348`); the CoA Knowledge MCP `rules:coa:equipment` gives Reaper
  `dualWield: true` and `noOneHanded: Mace`. Combat logs (2026-07-12) show a Soul player casting Dirge and procing
  705964.
- Dagger: Dirge's dagger clause, applied per hand (`AscensionReaperDirge.cpp:148-150`); Daggers `1180` (skill `173`)
  is a class 30 live baseline proficiency (`AscensionLiveBaselineData.h:1029`). Dual Wield `674` is a class 30 live
  baseline spell (`AscensionLiveBaselineData.h:292`), the same rows as the Ranger, whose dual set needed no
  `weapon_set_spells`.
- Items (effective world database, RAM `acore_world.item_template`, queried 2026-11-30; `Item.dbc` class, subclass and
  inventory type agree): `Quality` 1, all `stat_type` and `spellid` 0, `AllowableClass` -1, `AllowableRace` -1,
  `Flags` 0, `FlagsExtra` 0, not a Monster or Placeholder prop:
  - `15811` Heavy Spear (2/6, inv 17, ilvl 35, req 30): `77.24-108.2`, `3800` ms, norm `3.3`; the highest clean
    polearm (Ranger Polearm item).
  - `2534` Rondel (2/15, inv 13, ilvl 44, req 39): `28.46-45.46`, `1600` ms, norm `1.7` (Ranger, Bloodmage and
    Cultist item).
- Ranged: no Reaper class spell requires a ranged weapon. Throw `2764` (thrown) and Shoot `3018` (bow, gun, crossbow)
  stay outside the sets, as for the Felsworn and the Ranger; Squidbots hands its bots a thrown weapon only because
  Throw exists (`needsThrown`).
- Unsourced: exact level-60 items; the one-hand type of the Soul set (no source names daggers over swords or axes);
  the two-handed type (2531 Great Axe, ilvl 44, two-handed axes `197` in `ClassProficiencies`, also fits every
  two-handed spell).

Rejected items: the starter items `484324` and `2000005` (item level 3 and 2); every scythe-named Quality 2 polearm
(PvE Power equip spells `101648`/`101696`); staves (in mask 1378, but class 30 has no Staves proficiency).

`default_weapon_set` is `Harvest`. `weapon` equals the `Harvest` main hand (`15811`). `alternate_weapons` is empty.
`off_hand_weapons` is [`2534` at slot 16]. `skill_lines` is `[106, 107, 108, 229]` (`with_weapon_set` adds `173`
Daggers for `Soul`).

`spell_weapon_sets` maps every rank of the class spells of tab 79 to `Harvest` (65 ranks), tab 80 to `Soul` (55) and
tab 81 to `Domination` (53), 173 ranks; the class spells of tab 87 and the `extra_spells` ranks take the default set
and are not listed. No spell needed a remap: every rank with a weapon requirement (58 ranks of 10 spells) fits the set
of its specialization, and the Class-tab Wraithblade `805258` (any melee) fits every set.

## Consequences

- A behaviour, proc or trigger entry is measured with the weapons of its own specialization.
- Dirge is measured with two daggers only: its 1.85 dagger clause is exercised, its base clause is not.
  Amended 2026-11-30 (mentor M-r1-12, M-r4-1): Dirge's own `hit_ratio` entries name the Swords, Mixed and
  MixedReversed sets through their `weapon_set`; no `spell_weapon_sets` row changes. The base clause ($s1%, factor
  1.0) is the Swords set, the dagger in either hand the two mixed sets (Reaper ADR 0009).
- The sword is `2027` Scimitar (`item_template` 2026-11-30: class 2 subclass 7, inventory type 13, `17.25-28.75`,
  `2300` ms, Quality 1, no stats, no spell, `RandomProperty` 0, ItemAddon PvE/PvP Power 0; the Witch Hunter
  Inquisition item). Rune Sword `15216` was read first and set aside: `RandomProperty` 12400 (random enchantments
  rolled on `Player::AddItem`) and PvE Power 48 (ItemAddon, on-equip `101648`), which scales damage to creatures and
  would sit as a hidden bias in every sword arm (Ranger M-r5-4).
- If the naked run refuses the off-hand Rondel, `weapon_set_spells` gains `{"Soul": [674]}`.
- If the owner changes an unsourced item choice, only that item changes, and the naked run and the pair repeat.
- Reference stats are re-read by a naked run per set.
