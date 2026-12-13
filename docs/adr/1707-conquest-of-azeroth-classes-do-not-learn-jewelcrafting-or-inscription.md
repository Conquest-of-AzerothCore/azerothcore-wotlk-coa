# ADR 1707 — Conquest of Azeroth classes do not learn Jewelcrafting or Inscription

- **Status:** accepted
- **Date:** 2026-12-13
- **Decided by:** owner card G8 = B (2026-12-13): disable Jewelcrafting and Inscription only for the Conquest of
  Azeroth game mode; other modes (Wildcard, Bronzebeard, ...) may want them
- **Related:** #4587; open owner question G11 (characters that already know them)

## Context

- Jewelcrafting (skill 755) and Inscription (773) reach a character only through trainer rows: placed trainers, the
  Book of Artisans (trainer 200001) and the Beginner's Book of Artisans (200002). All of them run through
  `Trainer::SendSpells` and `Trainer::GetSpellState`, which consult `TrainerProficiencyFilter`. The Tradesman's Scroll
  raises a known profession and lists the unknown ones.
- The DBC does not exclude any class from either skill.
- A Conquest of Azeroth character is class 12-32 (`IsAscensionCustomClassId`). Warcraft Reborn characters are classes
  1-9 and 11, Wildcard and Free-Pick characters class 10.

## Options

- Character class 12-32 (chosen): equals the CoA realm on production and lets one server prove both sides.
- Realm `CoA.ClassModel == "coa"`: would also block stock-class fixtures and Warrior shells on a CoA realm.
- Lower the realm expansion, or remove trainer rows by SQL: realm-wide, would also hit the other modes.
- Block `Player::learnSpell`: would also block GM, harness, PTR copy and class change paths.

## Decision

- `AscensionTrainerProficiency::WithholdsProfession(player, skill)` is true for a class 12-32 character, skill 755 or
  773, when the character does not have the skill.
- `RefusesRow` refuses a trainer row whose spell belongs to such a skill: the spell or a spell it teaches is in the
  skill's SkillLineAbility rows or has a `SKILL` / `SKILL_STEP` effect for it. The row is left out of the window and
  the purchase is refused.
- The Tradesman's Scroll leaves such a skill out of its list and refuses its selection. Hiding an option keeps the
  mapping because the gossip action is the index into the full profession list.
- Characters that already know a withheld profession keep it with full trainer and scroll access until the owner
  answers G11.

## Consequences

- No new Conquest of Azeroth character learns either profession; Wildcard, Free-Pick, Warcraft Reborn and base-class
  characters are unchanged.
- The client profession book still shows both professions while the session expansion allows them; hiding them is a
  client change.
- Regression: gameplay scenario `coa-class-withholds-jewelcrafting-inscription-4587`.
