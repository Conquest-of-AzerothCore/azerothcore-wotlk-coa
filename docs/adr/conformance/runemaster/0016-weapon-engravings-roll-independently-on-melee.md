# 0016. Two engravings of different elements roll independently on melee swings too

- Status: accepted (owner ruling of 2026-12-20, option 2; supersedes the melee hand-binding of Runemaster ADR 0009
  and the melee retention of Runemaster ADR 0012; confirms ADR 0012's independent different-element rolls and
  same-element 50/50 draw across all direct damage)
- Date: 2026-12-20
- Decided by: the owner

## Context

Runemaster ADR 0009 (2026-12-15) bound Weapon Engravings to their weapon's hand on melee hits and drew one hand
50/50 on spells without a hand, to stop two copies of the same engraving from double-rolling on one event (`#15349`).
Runemaster ADR 0012 (2026-12-19, `proposed`) lifted the 50/50 draw on spells for two engravings of different
elements while keeping both melee hand-binding and the same-element 50/50 draw.

August 2026 Ascension live combat logs (Patch M, noted in Runemaster ADR 0015) showed melee swings rolling both
engravings on one hit, and all six Weapon Engraving tooltips read "Your direct damage has a $h% chance..." without
restricting procs to that weapon's swings. On 2026-12-20, a Runemaster player confirmed that putting the same
engraving on both weapons on Ascension live required bagging one weapon to bypass the recast refresh, and the owner
approved option 2 (hybrid): unbind melee hand-binding so different elements roll independently on all direct damage
(spells and melee swings of either hand), while keeping the 50/50 draw safeguard whenever both weapons carry the
same engraving.

Client tooltip text changes (`coa_client_spell_description`) were not requested and remain untouched.

## Options

- A: keep ADR 0012 as written (different elements independent on spells only; melee hand-bound; same element 50/50).
- B (option 2): unbind melee hand-binding across all direct damage; different elements roll independently on spells
  and melee swings of either hand; two engravings of the same element keep the 50/50 draw on both spells and melee:
  chosen.
- C: remove both restrictions to match raw live logs including two copies of one element via the bag workaround:
  rejected by the owner.

## Decision

- In `src/server/coa/AscensionRunemasterBrand.cpp`:
  - Remove `StrikesWithWeapon`, `HandOfDamage`, and `WeaponHand::Ranged`.
  - Simplify `RunemasterEngravingRollsForDamageHand` so that after its existing Genesis and triggered-payload
    exclusions and no-cast-item early return, an engraving rolls its own chance unless the other hand's weapon
    carries the same proc aura (`HasSameEngravingOnHand`), in which case `DrawnEngravingHand` draws one hand 50/50
    per event.
  - Add `WeaponAttackType AttackType` to `EngravingDraw` so same-tick main-hand and off-hand melee swings draw
    independently when both weapons carry the same engraving.
- Leave ADRs 0009, 0012, and 0015 unmodified as historical records.
- Do not modify client tooltips (`coa_client_spell_description`).

## Consequences

- With two different engravings, main-hand and off-hand swings roll both engravings independently at full chance
  (e.g., Fire 30% + Ice 40% gives 18% Fire only, 28% Ice only, 12% both, 42% none on either swing, and `both = 100%`
  under `Zenith` `712325`).
- With a single engraving in either hand, that engraving rolls its full chance on both main-hand and off-hand
  swings as well as spells.
- With two copies of the same engraving (e.g., Ice + Ice), both spells and melee swings draw one hand 50/50 per
  event (20% + 20%, `both = 0` even under `Zenith`).
- Ranged attacks are no longer filtered out by `HandOfDamage` in `RunemasterEngravingRollsForDamageHand`; melee
  engravings' own `spell_proc` masks and weapon rules remain unchanged.
- Regression: `apps/coa-gameplay-test/scenarios/runemaster-engraving-own-hand-15349.json` updated to verify all six
  Weapon Engravings across main-hand swings, off-hand swings, spells, same-element 50/50 draws, and `Zenith`.
