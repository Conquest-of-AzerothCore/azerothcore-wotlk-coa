# 0023. Owner rulings: pet, Lithic Lance, Primal Rush and Mend Animal Spirit scaling

- Status: accepted (owner rulings 2026-12-12 and 2026-12-13; provisional number, numbered at merge)
- Date: 2026-12-13

## Context

The Primalist builds Strength and melee attack power, and several of its spells did not scale with it:

- The tamed pet wears Hunter Pet Scaling 01 (34902). Its attack power and spell power amounts read 22% and 12.87% of
  the owner's ranged attack power, which a Primalist barely has (Agility - 10), so the pet hardly scaled.
- Lithic Lance 681251, Primal Rush 500696-502724 and Mend Animal Spirit 570335 had no attack power term, and Mend
  Animal Spirit had no spell power term either (`EffectBonusMultiplier` 0, no `spell_bonus_data` row).

## Decision

These values are the owner's balance rulings, not values from DBC or tooltips:

- Pet (`spell_hun_generic_scaling`, Primalist owner only): 26.4% of the owner's melee attack power as attack power
  (the hunter's 22% plus the 20% more ranged attack power a hunter has than an equivalent melee class) and 14.7% of
  it as spell power. Hunters keep the stock formulas. Pet abilities keep using the pet's own attack power.
- Lithic Lance 681251: 1.8 Nature SP plus 0.178 AP.
- Primal Rush 500696 (served to its rank chain through `spell_ranks`): 0.128 SP and 0.089 AP.
- Mend Animal Spirit 570335: 109% SP and 81% AP over the whole five-tick heal, so 0.218 SP and 0.162 AP per tick.
  The owner kept it this low so that a pet still needs about two casts to heal to full as gear improves.

Left unchanged until a whole-team review: Geode, Seismic Wave, Earth's Embrace (SP only) and the rank-to-rank jumps.

## Consequences

- SQL: `rev_1797107633881583400.sql` (`spell_bonus_data` 681251, 500696, 570335). C++: `spell_hunter.cpp` (pet).
- Scenarios: `primalist-pet-melee-attack-power-scaling`, `primalist-primal-rush-coefficients` and
  `primalist-mend-animal-spirit-coefficients` (new); `primalist-physical-coefficients` now asserts Lithic Lance's
  attack power term.
- Class file: at reference AP 126 the attack power terms move three expectations: 706159 `damage_base` 837 -> 854
  and `damage_sp` 28757 -> 28774, 570335 `heal_total` 880 -> 980. At AP 126 Primal Rush's 11-point attack power
  term hides inside its 17-point roll, so 502724 `nature_damage` gains a +2000 attack power fixture and moves
  546 -> 706 ([698, 715], apart from the 538..552 without the term). `primalist-primal-rush-coefficients` also casts
  502724 for real at base, +2000 attack power and +2000 spell power.
