# 0022. Hellfire Advance is refused in combat

- Status: accepted (owner Q-kx-5 a, 2026-12-03; mentor M-12 A5)
- Date: 2026-12-03

## Context

Claim 348: Hellfire Advance `804788`, "Cannot be used in combat." Its `Attributes` (151257088) lack
SPELL_ATTR0_NOT_IN_COMBAT_ONLY_PEACEFUL (0x10000000), and `spell_ascension_xoroth_hellfire_advance` had no combat check,
so the leap was accepted in combat. The owner answered card Q-kx-5 with option a: refuse it in combat as the tooltip
says.

## Options

- Add the attribute through the class contract (`AscensionXorothContracts.cpp`, owned by another lane).
- A `CheckCast` in the spell script (chosen, same file as the other Warsteed fixes of this lot).

## Decision

`spell_ascension_xoroth_hellfire_advance` registers an `OnCheckCast` that returns `SPELL_FAILED_AFFECTING_COMBAT` when
the caster is in combat.

## Consequences

- Regressions (lot F9b): `804788` `combat` (`cast_failure` 1 after a real Dreadrider Stomp hit) and `combat_control`
  (0 out of combat), both with the Warsteed cast first because `804788` needs `804703`.
