# 0006. Owner ruling OD-07: O-37 on Judgement and Mountain Fury damage helpers

- Status: accepted (owner ruling OD-07 A, 2026-11-29; provisional number, numbered at merge)
- Date: 2026-11-29

## Context

Two damage helpers borrow a `$m` token in a tooltip that shows no per-level growth, while their DBC effect has one:

- Judgement of The Three Hammers 520468 ("Deals $s1 Physical Damage"): effect 0 base 99 + die 1, `BaseLevel` 1,
  `RealPointsPerLevel` 5.0, no `MaxLevel`. Alert `520466 hammer_damage_base` read 1002 against [305, 322].
- Mountain Fury hit 806186 (cast by Mountain Fury 806185): effect 1 base 891 + die 15, `BaseLevel` 58, `MaxLevel` 60,
  `RealPointsPerLevel` 5.2. Alert `806185 damage_base` read 28573 and 28582 against [28000, 28410].

Owner ruling O-37 (2026-11-23): a borrowed `$m` token without per-level points follows the displayed value.

## Options

- Clear `RealPointsPerLevel` on the two effects. Chosen (owner OD-07 A).
- Keep the DBC growth and change the tooltips. Rejected by the owner.

## Decision

`primalist_judgement_metadata`: 520468 effect 0 `RealPointsPerLevel = 0`. `primalist_mountain_metadata`: 806186
effect 1 `RealPointsPerLevel = 0`. The spell power downrank of 806186 (level 58, max 60) is unchanged.

## Consequences

The two helpers deal their displayed base plus their tooltip coefficients at every level.
