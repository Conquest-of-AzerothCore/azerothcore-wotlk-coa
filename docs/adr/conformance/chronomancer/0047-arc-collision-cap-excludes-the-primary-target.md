# 0047. Arc Collision counts its cap past the primary target

- Status: accepted
- Date: 2026-12-09
- Owner ruling: card Q-ch-21 = B (C-165); mentor decision M-6-1 (lane F45)
- Claim: row 63, behaviour entry `524853 arc_targets` and regressions `chronomancer-arc-collision-extra-targets-*`

## Context

Arc Collision `524853` (server `Spell.dbc` sha256 `4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`):
"Create a timestorm around an enemy that causes them and up to $i nearby enemies to take ... Arcane damage, repeating
over $d." Effect[0] APPLY_AURA periodic damage every 2000 ms, TargetA 6 (TARGET_UNIT_TARGET_ENEMY), TargetB 16
(TARGET_UNIT_DEST_AREA_ENEMY), radius index 13 (10 yd), MaxAffectedTargets 2; one rank, no chain.

Stock engine: `Spell::SelectImplicitAreaTargets` searches the area around the destination, the primary included, calls
the area target hooks, then keeps `MaxAffectedTargets` candidates at random (`RandomResize`). When the draw keeps the
primary, `AddUnitTarget` merges it with its TargetA entry and one nearby enemy fewer is struck. Measured by lane AT
before this change: with 7 others in range 43 of 60 casts struck 2 others and 17 struck 1; with 3 others 17 of 36 and
19. Live: three casts in one log (2026-08-11), two units each; the Fire Arrows reading of M-6-1 shows the same random
draw on live. The owner chose a fixed count (answer B) over that draw.

## Options

- (A, card) Keep the draw. Not chosen by the owner.
- (B, card) A Chronomancer SpellScript removing the explicit target from the area candidates before the cap. Chosen.
- (C, card) Cap the area list at one other unit. Not chosen by the owner.
- An engine rule for every TargetA 6 + TargetB 16 spell. Not considered: shared engine change (Ranger ADR 0028 gives
  the same reason).

## Decision

`spell_ascension_arc_collision_extra_targets` (`AscensionChronomancerSecondary.cpp`) hooks `OnObjectAreaTargetSelect`
on `EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY` and removes only the unit equal to `GetExplTargetUnit()`; it does not sort,
resize or filter, and the cap stays the engine's. It is written again as Chronomancer code (no link to the Ranger's
script). `rev_20261209_04_chronomancer_arc_collision_extra_targets.sql` binds it to 524853; no row bound the spell
before (the only Arc Collision code was the Echo Fragment consumption in `chronomancer_secondary_casts`).

## Consequences

- With 2 or more enemies around the target, Arc Collision strikes the target and exactly 2 others on every cast; with
  fewer, every enemy is struck. The count never exceeds the tooltip's bound.
- Regressions (level 60, 10 casts each, read 1000 ms after each cast, since AttributesEx5 0x200 ticks at application):
  `chronomancer-arc-collision-extra-targets-seven-enemies` (7 others inside the radius, one dummy outside it): every
  cast strikes the primary once and 3 enemies in all. Control `chronomancer-arc-collision-extra-targets-two-enemies`
  (2 others): every cast strikes all 3. Before the change the arms would pass by chance with (3/4)^10 = 0.056 and
  (1/3)^10 = 1.7e-5. Both passed twice (verify runs 20261209-082051 and 20261209-082133).
- Prove `k2-arc` runs 1 and 2 (`--behaviour 524853`): `arc_targets` reads 2 extras on each of its 6 casts; the other
  nine 524853 entries stay `ok`.
- Damage of Arc Collision rises slightly against packs (3 units per cast instead of 2 or 3) and departs from the
  random draw that live shows for the same construction; the owner accepted it with answer B.
- Observation, not changed: Ranger ADR 0028 fixed the same draw for a finished class (card Q-ch-21 detail).
