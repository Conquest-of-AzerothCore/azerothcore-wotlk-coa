# ADR 1707 — Conquest of Azeroth classes do not learn Jewelcrafting or Inscription

- **Status:** accepted
- **Date:** 2026-12-13
- **Decided by:** owner card G8 = B (2026-12-13): disable Jewelcrafting and Inscription only for the Conquest of
  Azeroth game mode; other modes (Wildcard, Bronzebeard, ...) may want them; owner card G11 = B (2026-12-13): freeze
  characters that already know them
- **Related:** #4587

## Context

- Jewelcrafting (skill 755) and Inscription (773) reach a character only through trainer rows: placed trainers, the
  Book of Artisans (trainer 200001) and the Beginner's Book of Artisans (200002). All of them run through
  `Trainer::SendSpells` and `Trainer::GetSpellState`, which consult `TrainerProficiencyFilter`. The Tradesman's Scroll
  raises a known profession and lists the unknown ones. Recipe items (Designs, Techniques, Book of Glyph Mastery:
  item class 9 with `RequiredSkill` 755 or 773) teach further recipes to a character that has the skill.
- The DBC does not exclude any class from either skill.
- A Conquest of Azeroth character is class 12-32 (`IsAscensionCustomClassId`). Warcraft Reborn characters are classes
  1-9 and 11, Wildcard and Free-Pick characters class 10.

## Options

- Character class 12-32 (chosen): equals the CoA realm on production and lets one server prove both sides.
- Realm `CoA.ClassModel == "coa"`: would also block stock-class fixtures and Warrior shells on a CoA realm.
- Lower the realm expansion, or remove trainer rows by SQL: realm-wide, would also hit the other modes.
- Block `Player::learnSpell`: would also block GM, harness, PTR copy and class change paths.
- Existing holders (G11): A keep them with full access, B freeze them (chosen), C unlearn both at login.

## Decision

- `AscensionTrainerProficiency::WithholdsProfession(player, skill)` is true for a class 12-32 character and skill 755
  or 773, whether or not the character has the skill.
- `RefusesRow` refuses a trainer row whose spell belongs to such a skill: the spell or a spell it teaches is in the
  skill's SkillLineAbility rows or has a `SKILL` / `SKILL_STEP` effect for it. The row is left out of the window and
  the purchase is refused.
- The Tradesman's Scroll leaves such a skill out of its list and refuses its selection. Hiding an option keeps the
  mapping because the gossip action is the index into the full profession list.
- Freeze: a character that already knows a withheld profession keeps the skill and the recipes it knows, but the
  trainer rows above (further ranks and recipes) are refused and the scroll does not list it.
- `Player::CanUseItem` refuses a recipe item (item class 9) whose `RequiredSkill` is withheld, through the
  `OnPlayerCanUseItem` hook, so a holder cannot learn a recipe from a Design or Technique either. Equipment and gems
  that require Jewelcrafting are not recipe items and stay usable.

## Consequences

- No Conquest of Azeroth character learns either profession or advances it; Wildcard, Free-Pick, Warcraft Reborn and
  base-class characters are unchanged.
- A holder keeps a profession slot it cannot advance. Its crafted items, skill value and known recipes stay.
- A recipe item is also unusable for the item checks that call `Player::CanUseItem` (Need rolls, cache loot filters)
  for a Conquest of Azeroth character, as it already was for one without the skill.
- The client profession book still shows both professions while the session expansion allows them; hiding them is a
  client change.
- Regression: gameplay scenario `coa-class-withholds-jewelcrafting-inscription-4587`.
