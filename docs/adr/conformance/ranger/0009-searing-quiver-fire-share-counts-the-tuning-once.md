# 0009. Searing Quiver's Fire Arrows deal 15% of the shot the Ranger dealt

- Status: accepted (owner ruling Q-r7-1 `ranger_only`, 2026-11-27; fix note N16, mentor decision M-r7-3)
- Date: 2026-11-27

## Context

Searing Quiver `500103` (server Spell.dbc): "Ranged abilities deal $s1% additional direct Fire damage to your target
and up to $681109i nearby enemies. This damage can benefit from your Burning Toxin and other effects that increase
Fire damage and is able to critically strike." (`$s1` = 15). `HandleRangerQuiverHit` (`AscensionClassMechanics.cpp`)
casts Fire Arrows `681109` (`SPELL_EFFECT_SCHOOL_DAMAGE`, Fire) with 15% of the shot's dealt damage. That damage
already carries the Ranger class tuning `887009` (aura 341 `SPELL_AURA_ASCENSION_MOD_PVE_DAMAGE_DONE_PCT`, -20% at
level 60), and `Unit::SpellPctDamageModsDone` applies `GetAscensionNormalTuningDamageMultiplier` to the Fire Arrows
again (`Unit.cpp:9385`, `10043-10058`): 0.15 x 0.8 = 0.12. Measured 0.1196 (173 of 1447; prove-12/13 0.112 and
0.1196). Live logs could not decide (Fire Arrows / Quick Shot ratios 0.6 to 17).

The owner ruled: 15% of the shot as the Ranger sees it, the tuning counted once, in Ranger code only.

## Options

- Divide the Fire Arrows base points by the caster's normal tuning multiplier for the target in the Ranger quiver
  handler, so the second application restores 15% of the dealt shot.
- Skip the tuning for derived amounts in `Unit::SpellPctDamageModsDone`: a shared engine change for every class
  (G-31). Rejected by the ruling.
- Keep 12% (the mentor's recommended option, not chosen).

## Decision

`RangerSearingQuiverBasePoints` (`AscensionClassMechanics.cpp`) takes `CalculatePct(damage, 15)` as before and,
when the caster's `GetAscensionNormalTuningDamageMultiplier(target, Fire)` is positive, returns
`ceil(share / tuning)`; `HandleRangerQuiverHit` casts Fire Arrows with it. Fire done modifiers other than the
tuning still apply once, as the tooltip states. No shared file changes.

## Consequences

- Against creatures, Fire Arrows deal 15% of the Quick Shot (or other ranged ability) the Ranger dealt, at every
  level the tuning has; the PvP tuning (aura 322) path is unchanged.
- Regression `apps/coa-gameplay-test/scenarios/ranger-searing-quiver-fire-share-of-the-tuned-shot.json`: a level-60
  Ranger (tuning -20) and a level-35 Ranger (tuning -10) fire 10 Quick Shots each; Fire Arrows over Quick Shot must
  lie in [0.147, 0.1505] on both. A fixed x1.25 would fail the level-35 arm (0.169). Run `20261127-211959` read
  0.1496 and 0.1497. Removing `887009` with `set_aura` does not hold (the class re-applies it), hence the
  level-based control.
- `ranger-quick-witted-searing-fire-arrows-13043` (critical Fire Arrows after a Quick-Witted stab, band 0.20-0.305)
  now reads 0.2984 instead of about 0.24.
