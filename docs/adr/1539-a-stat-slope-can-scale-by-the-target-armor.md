# 1539. A stat slope can scale by the target's armor

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-04
- Extends: ADR 1504 (hit ratio stat slope)

## Context

The `hit_ratio` `stat_slope` option (ADR 1504) judges the per-hit difference of two arms against
`coefficient x stat difference x done factor`. A Physical hit is also mitigated by the target's armor, which the
done-factor probe does not include and spell penetration 823764 does not remove. Guardian Heavy Blow 503125
(`${$m1+0+$AP*0.37}`) measured a slope of 0.3375 / 0.3373 per point at the dummy (armor 528, level 60):
0.37 x (1 - 528 / (528 + 5500)) = 0.3376, so the shortfall is the armor mitigation, not a missing term (lot V pass 2
gap V2-1). Hammer of the Law 707713 (`$AP*1`) has the same shape.

## Options

- Zero the dummy's armor in both arms (a target aura or an armorless creature entry): changes the fixture of every
  slope entry that would use it, and no such aura was found.
- An opt-in `armor` flag on `stat_slope` that reads the target's armor and level and applies
  `mitigation.armor_reduction`, as `hit_ratio_versus` does. Chosen.

## Decision

- `stat_slope` takes `armor: true` for a Physical observed spell (SchoolMask 1). Before every observed cast it reads
  the target's `armor` and the caster's `view_level` of the target; both are held reads (same value in both arms).
- The stated difference is multiplied by `1 - armor_reduction(armor, caster level, target level)`, the caster level
  being the class file's level, recorded in the model as `caster_level`.

## Consequences

- Entries without `armor` read nothing new and keep their model and contract, so finished classes are
  byte-identical.
- Guardian claims 371 (Heavy Blow, measured coefficient 0.368 / 0.370 against 0.37) and 173 (Hammer of the Law,
  1.0001 against 1) are judged on their tooltip coefficients; a 0.30 coefficient for Heavy Blow alerts.
