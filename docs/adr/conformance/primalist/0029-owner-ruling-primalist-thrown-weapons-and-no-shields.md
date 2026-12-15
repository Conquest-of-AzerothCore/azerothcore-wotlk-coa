# 0029. Owner ruling: Primalists equip thrown weapons and no shields

- Status: accepted (owner ruling 2026-12-14; provisional number, numbered at merge)
- Date: 2026-12-14

## Context

Issue #12327 reports that a level 43 Wildwalker cannot equip Gurubashi Trainee Hatchet (415098, a thrown weapon).
Issue #15264 reports that a level 4 Wildwalker could equip a shield. The class 31 rows of
`AscensionLiveBaseline::Proficiencies` and `Skills` (`src/server/coa/AscensionLiveBaselineData.h`) hold Bows (264,
skill 45) and Wands (5009, skill 228) but not Thrown (2567, skill 176) and not Shield (9116, skill 433). The
provenance of those rows is not recorded. `SkillRaceClassInfo` 233, the only row for skill 176, allows classes 4, 10
and 12 in the DBC; `skillraceclassinfo_dbc` already adds classes 18, 30 and 32.

## Decision

Owner ruling, 2026-12-14: "checking with bisbeard shows bows, thrown and wands as equippable, but they currently CAN
equip shields, which they shouldn't". A Primalist equips bows, thrown weapons and wands and cannot equip shields.
Swords are not part of the ruling and stay as they are.

- Thrown is added to class 31 the way Bows and Wands are: a `Proficiencies` row `{31, 176, 2567}` and a `Skills`
  row `{31, 176, 1, 1}`. `SynchronizeProficiencies` then teaches 2567 and sets skill 176 at login, level change and
  proficiency learn, as for classes 30 and 32.
- `SkillRaceClassInfo` 233 gains the class 31 bit (1073741824) in `skillraceclassinfo_dbc`, so `_LoadSkills` keeps
  skill 176 at login and `_LoadInventory` keeps an equipped thrown weapon, as for classes 18, 30 and 32.
- Shields: no change. `Player::CanUseItem(Item*)` refuses an item whose skill is `SKILL_SHIELD` while
  `GetSkillValue(433)` is 0, and `SynchronizeProficiencies` removes 9116 and skill 433 from class 31, which has no
  baseline or talent grant of 9116. The server already refuses; a regression keeps it so.

## Consequences

- C++: `AscensionLiveBaselineData.h` (`Skills` 453 rows, `Proficiencies` 246 rows).
- SQL: `rev_20261214_12327_coa_primalist_thrown_skill_race_class.sql`.
- Gameplay harness: the `equip_result` metric reads `Player::CanEquipItem` for a carried item and slot, so a scenario
  can assert a refusal code (8, `EQUIP_ERR_NO_REQUIRED_PROFICIENCY`).
- Scenarios: `primalist-thrown-proficiency-12327` (Thrown known, thrown weapon equipped and kept across a relog, a
  one-hand sword still refused) and `primalist-shield-refused-15264` (a shield refused with code 8 with no
  specialization and with each of Grovekeeper, Wildwalker and Mountain King; a Sun Cleric control equips it).
- Class file: no class 31 conformance entry asserts a weapon or armor proficiency; none changes.
- `AscensionCompatData::ClassProficiencies` still lists `{31, 9116}`; nothing reads that array.
