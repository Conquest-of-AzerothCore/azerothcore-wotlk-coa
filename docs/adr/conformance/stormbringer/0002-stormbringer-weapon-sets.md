# 0002. Stormbringer weapon sets

- Status: accepted
- Date: 2026-12-07
- Mentor rulings: none

## Context

The Stormbringer (class 16, `ChrSpecs.dbc` class token `STORMBRINGER`) class file was scaffolded with the default
weapon rule: main hand 68013 "Monster - Mace1H, Firemaul of Destruction", a prop, and `skill_lines` `[54, 61, 62, 63]`.
Owner rule O-10 requires a researched weapon table per specialization before any counted pair ([ADR
0681](../../0681-a-specialization-wears-its-own-weapon-set.md)). The class has three `CharacterAdvancement`
(`ClassType` 18) specialization tabs, `42` Lightning, `43` Wind and `44` Gifts (the Maelstrom specialization), plus tab
`87` (`Class`); `ChrSpecs.dbc` rows `15` `LIGHTNING`, `13` `WIND` and `14` `GIFTS` "Maelstrom".

## Options

- One reference weapon with alternates (the scaffold shape): a spell without a DBC requirement never leaves the first
  weapon, and a later requirement-driven change would move every specialization.
- One weapon set per specialization (ADR 0681), mapped by the advancement tab. The three sets are identical today.
- A single shared set: fewer entries, but a later owner ruling for one specialization would need the map split.

## Decision

`classes/stormbringer.json` holds three `weapon_sets`:

| Set | Tab | Main hand | Off hand | Ranged |
|---|---|---|---|---|
| Lightning (default) | 42 | 2535 War Staff (staff, skill 136) | none | none |
| Wind | 43 | 2535 War Staff | none | none |
| Maelstrom | 44 | 2535 War Staff | none | none |

Sources:

- Specialization texts (`ChrSpecs.dbc`, server set `/srv/coa/server-data/dbc`): 15 "Obliterate the enemy through the
  force of lightning itself, unleashing massive bursts of energy and chaining electricity across the battlefield"; 13
  "Support your allies with powerful boons and control enemies using a wind servant to aid you"; 14 "Invoke the power of
  storms, utilizing powerful water and lightning magic in conjunction to electrocute enemies". None names a weapon.
- DBC requirements (`EquippedItemClass`/`EquippedItemSubClassMask`): every rank of the four advancement tabs (173
  ranks: tab 42 41, tab 43 46, tab 44 43, tab 87 43) and every rank of the 37 unaccounted class spells listed by
  `audit-extra` (89 ranks) has `EquippedItemClass` -1 and subclass mask 0, so no Stormbringer spell requires a weapon,
  shield or held item. No rank of those 262 has a weapon-damage effect (effects 17, 19, 31, 58, 121) and no talent
  text names a weapon, off hand or wand (the two matches for "shield" are absorb auras, Kiss of the Clouds `500039` and
  Thunder Ward `800098`). Baseline spells outside that scope: Wand `5019` requires a wand (class 2, mask 524288),
  Block `107` a shield (class 4, mask 96, no Shield proficiency for the class).
- Squidbots (Zyth45/mod-playerbots branch `coa`, head 15434eb1c8, `src/Ai/Coa/CoaSpecStatWeights.h:299-301`, read from
  GitHub on 2026-12-07): Lightning (15), Maelstrom (14) and Wind (13) all take the weapon shape `caster` with
  `needsThrown` false.
- Sidekick snapshot (`~/CoaServer/reference/snapshots/sidekick/data.js`, `coaWeapons.Stormbringer`): all three
  specializations "Caster weapon (staff or 1H + off-hand)", off hand "Held off-hand", confidence high, "no
  weapon-damage abilities in the kit".
- Live starter equipment (`LiveStarterItems`, `AscensionCustomClassData.h:1625-1634`, class 16): slot 15 682734 Worn
  Storm Staff (staff, subclass 10, inventory type 17), no off hand; `StarterKits` (line 1554) lists the same staff
  with cloth armor.
- Proficiencies: `ClassProficiencies` (`AscensionCustomClassData.h:1407-1409`) holds Staves 227, Wands 5009 and Cloth
  9078; the live baseline (`AscensionLiveBaselineData.h:863-867`) holds Maces 198 (skill 54), Staves 227 (136),
  Daggers 1180 (173), Wands 5009 (228) and Cloth 9078 (415). No talent adds a weapon training spell.
- Skill lines (`SkillLine.dbc`, read 2026-12-07): 54 Maces and 136 Staves (category 6, weapons), 61 Lightning, 62 Wind
  and 63 Maelstrom (category 7, the class specialization lines), 433 Shield (not used). The scaffold took 54 from the
  prop mace.
- Item (RAM `acore_world.item_template`, queried 2026-12-07): `2535` War Staff (2/10, inv 17, ilvl 45, req 40,
  `Quality` 1): `84.53-119.41`, `3300` ms, norm `3.3`; `stat_type1`, `spellid_1`, `RandomProperty` 0, `AllowableClass`
  -1, `Flags` 0, no `item_template_coa` row; `ItemAddon.dbc` row 2535 PvE and PvP Power (fields 38 and 39) 0. The same
  item is the Warden, Glyphic, Heretic and Sanguine weapon of Starcaller, Runemaster, Cultist and Bloodmage.
- Unsourced: exact level-60 items; the weapon type (no DBC clause names one: the staff follows the live starter, the
  Sidekick caster note and Squidbots `caster`, and Staves 227 is in both proficiency lists); the default set (the
  three sets are identical).

`default_weapon_set` is `Lightning`. `weapon` equals its main hand (`2535`, skill line 136). `alternate_weapons` and
`off_hand_weapons` are empty. `skill_lines` is `[61, 62, 63, 136]` (the prop mace line 54 left with the prop; confirmed
on 2026-12-07 by `class_skill_lines` with weapon subclass 10, identical with and without the `extra_spells`: 61
Lightning, 62 Wind, 63 Maelstrom, 136 Staves).

`spell_weapon_sets` maps every rank of the class spells of tab 42 to `Lightning` (41 ranks), tab 43 to `Wind` (46) and
tab 44 to `Maelstrom` (43), 130 entries, read from `CharacterAdvancement` (`ClassType` 18, `RankSpell[0..4]`; no rank is
in two tabs, 173 spells in all); tab 87 (43 ranks) and the `extra_spells` ranks take the default set and are not
listed. No rank needs a remap: no rank has a weapon requirement. The shape follows `tinker.json`, the finished class whose
three sets are also identical (per-tab map kept).

Applied and measured (2026-12-07): `ItemAddon.dbc` fields 38 and 39 of row 2535 read 0. A naked run of the Lightning
set (`VERIFY ALL: INCOMPLETE`, gameplay 1 passed, 0 failed; the status only means exploratory scenarios ran) equipped the
staff: `weapon_damage_min` 138.5086 = 84.53 + 229/14 * 3.3. `reference_stats`: `attack_power` 229, `ranged_attack_power`
40, `spell_power 1` to `6` 0, `stat 0` to `4` 79/50/93/101/109, `skill 61`, `62`, `63`, `136` 300. The three sets are
identical, so one run covers them.

## Consequences

- A behaviour, proc or trigger entry is measured with the staff of its own specialization; because the sets are
  identical, the per-tab map only keeps the structure ready for an owner ruling on one specialization.
- Quality 1 level-40 item with no stats, spell, random property or PvE/PvP Power: every claim that reads the equipped
  weapon is judged against `84.53-119.41` at `3300` ms. No Stormbringer rank reads weapon damage.
- A held off-hand, a one-hand weapon or a wand is not equipped. Wand `5019` is a baseline spell outside the
  advancement; if a claim measures it, the set needs a ranged wand (Bloodmage, Cultist, Felsworn and Venomancer carry
  `5239`, skill 228) and a naked run.
- If the owner changes an unsourced item choice, only that item changes, and the naked run and the pair repeat.
