# 0007. Arrow of the Goddess applies Scattered Stars

- Status: accepted (mentor M8-1, 2026-12-02)
- Date: 2026-12-02

## Context

Arrow of the Goddess `563725`: "Fire a star-infused arrow hitting enemies in a line, dealing $s3% Ranged Weapon Damage
plus ${$POWER1*.45} Arcane damage, scaling with maximum mana and applying Scattered Stars to them." Spell.dbc `563725`
has no effect that applies Scattered Stars `804378`; the class script applies stars through `Stars()`
(`AscensionStarcaller.cpp`), the same as for the other star spells.

`OnSpellHitResult` (`AscensionStarcallerAbilities.cpp`) applies one star per enemy hit only to the chain roots
`680220`, `801127`, `800497` and `680703`. `563725` has no `spell_ranks` chain and no `Stars()` caller names it, so the
arrow hits and applies nothing.

A lane F counted pair on the pre-fix build (dummy 20 yd in front, a real cast): `arrow_hit` reads one `563725` damage
event on the dummy, `apply_star` reads 0 stars of `804378` (expected 1), in both runs. No live log holds the spell.

## Options

- Add an `804378` application effect to the `563725` contract (the hit would then bypass `Stars()` and its target
  checks, unlike every other star spell).
- Add `563725` to the star roots in `OnSpellHitResult`.

## Decision

`563725` joins the star roots of `OnSpellHitResult`. Each enemy the arrow hits gets one star; the `680703` count
condition does not match it.

## Consequences

- Arrow of the Goddess applies one Scattered Star per enemy hit, 30 sec, up to 4 stacks, consumable by Starfire Shot.
- Regression: class-file behaviours `563725 behaviour_metric_delta apply_star` (0 before, 1 after) with `arrow_hit` as
  the control, `star_cap` (4 stays 4), `star_cap_below` (3 becomes 4), `consumable` (one `804995` hit) and the
  `star_duration` expiry pair (30000 ms).
