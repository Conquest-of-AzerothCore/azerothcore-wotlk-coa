# 0002. Starcaller weapon sets

- Status: accepted
- Date: 2026-12-01
- Mentor rulings: M-1-B1, M-1-B2, M-1-B3, M-1-B4

## Context

The Starcaller (class 26) class file was scaffolded with the default weapon rule: main hand 49340 "Monster - Icecrown -
1H Sword - D03 - Blue" and alternate 72038, both props. Owner rule O-10 requires a researched weapon table per
specialization before any counted pair ([ADR 0681](../../0681-a-specialization-wears-its-own-weapon-set.md)). The
class has four `CharacterAdvancement` (`ClassType` 28) specialization tabs, `67` AstralWarfare, `68` Tides, `69`
Moonbow and `89` Hydromancy, plus tab `87` (`Class`); `ChrSpecs.dbc` rows `100` `ASTRALWARFARE` "Moon Guard", `43`
`TIDES` "Moon Priest", `44` `MOONBOW` "Sentinel" and `45` `HYDROMANCY` "Warden" (class token `STARCALLER`).

## Options

- One reference weapon with alternates (the scaffold shape): a spell without a DBC requirement never leaves the first
  weapon, so the Sentinel kit would never see a bow and the Moon Guard kit never a shield.
- One weapon set per specialization (ADR 0681), mapped by the advancement tab.

## Decision

`classes/starcaller.json` holds four `weapon_sets`:

| Set | Tab | Main hand | Off hand | Ranged |
|---|---|---|---|---|
| Moon Guard (default) | 67 AstralWarfare | 2027 Scimitar (1H sword, skill 43) | 2129 Large Round Shield (shield, skill 433) | none |
| Sentinel | 69 Moonbow | 2027 Scimitar (1H sword, skill 43) | none | 3027 Heavy Recurve Bow (bow, skill 45) |
| Moon Priest | 68 Tides | 15811 Heavy Spear (2H polearm, skill 229) | none | none |
| Warden | 89 Hydromancy | 2535 War Staff (staff, skill 136) | none | none |

Sources:

- Specialization texts (`ChrSpecs.dbc`, server set `/srv/coa/server-data/dbc`): 100 "Become a mana infused bulwark
  shielding the secrets of the cosmos from unwelcome influences"; 44 "Join the Sentinels to unleash enchanted arrows lit
  by the Moon's everpresent glow"; 45 "Become an avatar of Elune's wrath, sundering foes with relentless lunar
  strikes and dispensing indiscriminate justice"; 43 "Embrace the Lunar Cycles, harnessing their power influencing
  magical waters to heal allies". Only the Sentinel text names a weapon (arrows).
- DBC requirements (`EquippedItemClass`/`EquippedItemSubClassMask`):
  - Tab 67: Blanket of Stars `804381` ("Cover your shield ...") requires item class 4, subclass mask 64 (shield);
    Starsweep `805550` requires any melee weapon (class 2, mask 173555).
  - Tab 69: Starfire Shot `801978` (8 ranks), Trueshot `520590` (4) and Arrow of the Goddess `563725` require class 2,
    mask 262156 (bow, gun, crossbow); Starfire Shot and Arrow of the Goddess deal Ranged Weapon Damage.
  - Tab 89: Sentinel Glaive `800506` and Astral Blade `805563` require any melee weapon (mask 173555).
  - Tab 68: no rank has a weapon requirement.
  - Tab 87: Warden's Blade `805508` (6 ranks) requires any melee weapon in the main hand (`AttributesEx3` 0x400).
- Squidbots (Zyth45/mod-playerbots branch `coa`, commit 4e91b7ecca, `src/Ai/Coa/CoaSpecStatWeights.h:331-334`):
  Sentinel `ranged`, Moon Guard `shield`, Moon Priest `twoHand`, Warden `caster` (staff or one-hand plus held
  off-hand) with a melee-DPS weight; lines 209-211 note that Starfire Shot, Huntress Shot and Trueshot use the bow.
- Sidekick snapshot (`~/CoaServer/reference/snapshots/sidekick/data.js`, `coaWeapons.Starcaller`): Moon Guard
  "1H + Shield" ("Blanket of Stars requires a shield", high), Sentinel "Ranged weapon" (high), Moon Priest and Warden
  "Melee weapon, no specific type" (medium); class weapons "2H Axes, Staves, Wands, Shield".
- Live starter equipment (`LiveStarterItems`, `AscensionCustomClassData.h`, class 26): slot 15 629931 Worn Glaive
  (1H sword, subclass 7, inventory type 21), slot 16 629974 Moon Shield, slot 17 486316 Cresent Bow (bow); the kit item
  2000004 Moonsong Halberd (`StarterKits`) is a polearm (subclass 6, inventory type 17).
- Proficiencies: the class 26 live baseline `Proficiencies` (`AscensionLiveBaselineData.h:965-980`) holds One-Handed
  Swords 201 (skill 43), Polearms 200 (229), Staves 227 (136), Bows 264 (45) and Shield 9116 (433);
  `ClassProficiencies` (`AscensionCustomClassData.h:1463-1471`) holds Polearms 200, Staves 227 and Shield 9116, not
  swords or bows.
- Items (RAM `acore_world.item_template`, queried 2026-12-01): `Quality` 1, all `stat_type` and `spellid` 0,
  `RandomProperty` and `RandomSuffix` 0, `AllowableClass` -1, `AllowableRace` -1, `Flags` 0, `FlagsExtra` 0, not a
  Monster or Placeholder prop; `ItemAddon.dbc` PvE and PvP Power 0 for all five:
  - `2027` Scimitar (2/7, inv 13, ilvl 19, req 14): `17.25-28.75`, `2300` ms, norm `2.4` (Witch Hunter, Felsworn and
    Reaper item).
  - `2129` Large Round Shield (4/6, inv 14, ilvl 4, armor 41, block 1; reborn armor 48) (Cultist and Sun Cleric item).
  - `3027` Heavy Recurve Bow (2/2, inv 15, ilvl 25, req 20): `20.8-39.7`, `2400` ms, norm `2.8` (Ranger item).
  - `15811` Heavy Spear (2/6, inv 17, ilvl 35, req 30): `77.24-108.2`, `3800` ms, norm `3.3` (Ranger and Reaper item).
  - `2535` War Staff (2/10, inv 17, ilvl 45, req 40): `84.53-119.41`, `3300` ms, norm `3.3` (Bloodmage and Cultist
    item).
- Unsourced: exact level-60 items; the Warden weapon type (every Warden-tab weapon requirement is any melee weapon, the
  Staves proficiency and Squidbots `caster` give a staff, no Warden clause names a weapon type; M-1-B1); the Sentinel
  melee main hand (the one-hand sword of the live starter Worn Glaive; no Sentinel-tab rank has a melee requirement, so
  it affects only white swings; M-1-B2).
- Sourced three ways, not unsourced: the Sentinel bow over a gun or crossbow (ChrSpecs 44 text "enchanted arrows", live
  starter Cresent Bow 486316, Bows 264 the only ranged proficiency of the live baseline; guns and crossbows also
  satisfy mask 262156 but have no source; M-1-B2).

`default_weapon_set` is `Moon Guard`, the shape of the live starter equipment (one-hand sword and shield). `weapon`
equals the Moon Guard main hand (`2027`, skill line 43). `alternate_weapons` and `off_hand_weapons` are empty.
`skill_lines` stays `[43, 91, 92, 93, 502]`; `with_weapon_set` adds 433, 45, 229 or 136 for the other hands.

`spell_weapon_sets` maps every rank of the class spells of tab 67 to `Moon Guard` (45 ranks), tab 69 to `Sentinel`
(56), tab 68 to `Moon Priest` (55) and tab 89 to `Warden` (52), 208 ranks; the class spells of tab 87 (including the
four `ChrSpecs` signature spells 704777, 574328, 800505 and 805508) and the `extra_spells` ranks take the default set
and are not listed. No rank needed a remap: every rank with a weapon requirement fits the set of its
specialization.

## Consequences

- A behaviour, proc or trigger entry is measured with the weapons of its own specialization.
- The naked runs of the four sets (run 20261201-214659, all passed) measured the same attack power 107, ranged attack
  power 46, stats 71/56/75/105/105 and spell power 0; every set's weapons were equipped (equip steps completed,
  `weapon_damage_min` follows each main hand). `reference_stats` holds the Moon Guard run.
- Quality 1 low-level items with no stats, spell, random property or PvE/PvP Power, as for Reaper, Witch Hunter,
  Ranger and Cultist (M-1-B3): every weapon-damage claim is judged against the equipped weapon's own figures. The
  shield 2129 has block value 1, so a Blanket of Stars `804381` block-value percentage reads on a small total; a
  reading on a rounding edge follows the cause-first ruling (guide 11.1) and G-26 before another shield is asked for.
- Warden's Blade `805508` is measured with the default one-hand sword, not the Warden staff (M-1-B4): ADR 0681 maps
  `spell_weapon_sets` by advancement tab and its seeded test recomputes the map from the tabs, so a remap of tab 87
  spells would break it. Its text states "$s2% Weapon Damage", a ratio to the equipped weapon, and its
  Aspect-dependent effects depend on the active Aspect aura, so sword versus staff does not change the verdict.
- If the owner changes an unsourced item choice, only that item changes, and the naked run and the pair repeat.
