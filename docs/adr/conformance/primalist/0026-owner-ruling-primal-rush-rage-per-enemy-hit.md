# 0026. Owner ruling: Primal Rush grants its Rage once per enemy hit

- Status: accepted (owner ruling 2026-12-14; provisional number, numbered at merge)
- Date: 2026-12-14

## Context

Primal Rush 500696-502724 (Spell.dbc) has `Effect[0]` 30 `SPELL_EFFECT_ENERGIZE` on `TARGET_UNIT_CASTER`, MiscValue 1
(Rage), BasePoints 199 + DieSides 1 = 200 tenths (20 Rage, the tooltip's `$/10;s1`), and `Effect[2]` 2
`SPELL_EFFECT_SCHOOL_DAMAGE` on `TARGET_UNIT_CONE_ENEMY_24`, MaxAffectedTargets 5. The server granted the flat 20
Rage once per cast, whatever it hit. Issue #14984 reports more Rage on Ascension. In the reporter's video (8:20-8:24),
Rage went from 18 to 98 on a cast that hit four dummies (one more missed): 80 Rage, 20 per enemy hit, while the
tooltip on screen read 30 Rage.

## Decision

Owner ruling, 2026-12-14: Primal Rush gives Rage for each enemy it hits ("donc 20 à 30 de rage par ennemies
touchés"). `spell_ascension_primal_rush_pet` (bound to the 500696 chain) prevents the flat self energize and, for
each enemy the damage effect hits, energizes the caster with the `Effect[0]` amount the spell computes, spell
modifiers included: 20 Rage, 30 with Fury of the Elements 706165 (+10 `SPELLMOD_EFFECT1`). A cast that hits no
enemy grants no Rage. Rage stays capped by `Unit::ModifyPower` at the maximum Rage (1000 tenths).

## Consequences

- Rage per cast = 20 (or 30) x enemies hit, up to 5 targets; misses, immunities and an empty line give nothing.
- The tooltip text is unchanged; it still reads "Generates $/10;s1 Rage.".
- Scenario `primalist-primal-rush-rage-per-enemy-14984` (new) asserts 0, 200 and 600 tenths for 0, 1 and 3 enemies
  and the cap. `primalist-fury-elements` now casts at one stationary golem, so its 200/300 expectations hold.
- Class file: 502724 `rage_gain` and 706165 `rage` cast at the dummy after a 12 yd step back (the 300695
  `primal_rush_grant` layout); their expected values are unchanged.
- Open point for the owner: the video's tooltip read 30 Rage but its gain was 20 per enemy; the talent's +10 is
  applied per enemy here, inside the owner's 20 to 30 range.

## Amendment (2026-12-17, #16093)

A cast with no enemy in its line grants the flat Rage once. Issue #16093 and a tester who played the original report
a guaranteed 20 Rage (30 with Fury of the Elements) on every cast, which ranged Geomancers rely on; #14984 also
described the flat 20/30 "from cast". The video above (four hits, 80 Rage) still fits 20 x max(1, enemies hit).

- `spell_ascension_primal_rush_pet` records in `OnObjectAreaTargetSelect` (`Effect[2]`, `TARGET_UNIT_CONE_ENEMY_24`)
  whether the line selected any enemy, and prevents the `Effect[0]` energize only then.
- Rage per cast = 20 (or 30) x max(1, enemies hit). A line that selected enemies which all missed or were immune
  still grants nothing.
- Scenario `primalist-primal-rush-rage-per-enemy-14984` now expects 200 tenths for the empty line.
