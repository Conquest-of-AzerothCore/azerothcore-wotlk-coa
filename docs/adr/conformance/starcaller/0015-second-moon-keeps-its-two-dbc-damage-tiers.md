# 0015. Second Moon keeps its two DBC damage tiers

- Status: accepted (mentor M16-3, 2026-12-02)
- Date: 2026-12-02

## Context

Second Moon `300252` launches the comet `520422` at an enemy every 10th Scattered Star consumed. `520422` has two
damage effects in the DBC: Effect[0] SCHOOL_DAMAGE on the target (BasePoints 499 + 1, +2 per level above 58) with
the 0.30 spell power coefficient of `AscensionStarcallerData.h`, and Effect[2] SCHOOL_DAMAGE on the target and
TARGET_UNIT_DEST_AREA_ENEMY within radius index 8 (5 yd), BasePoints 199 + 1, +2 per level, no coefficient;
MaxAffectedTargets 5. A load-time correction in `AscensionStarcallerContracts.cpp`, added by a bulk commit without
evidence, turned Effect[0] into the area and deleted Effect[2], so every enemy took the Effect[0] amount.

Live combat logs (three logs, 264 comet groups, non-critical) show two tiers: one high hit on the primary and lower
hits on the others, the one-secondary groups near Effect[2] at level 60. The tooltip shows a single figure. Rule
live > DBC > tooltip (G-44): the server follows the DBC and the text is aligned afterwards.

A lane F pair on the pre-fix build (runs 20261202-103113 and -103321) read, at level 60 with crits off, 504 on the
target at 0 spell power and 6504 at 20000, and 6504 on an enemy 4 yd from the target at 20000, in both runs.

## Options

- Keep the merged area tier and align live and the DBC to it.
- Delete the correction: stock DBC targeting and amounts.

## Decision

The `520422` correction is deleted. The class file no longer lists `520422` Effect[2] as disabled.

## Consequences

- The target takes Effect[0] + Effect[2] on one damage event (708 at 0 spell power at level 60); every other enemy
  within 5 yd takes Effect[2] only (204), up to 5 targets.
- The per-target drop of the secondary amount with the number of targets, and live groups of 6 hits, are
  observations outside this decision.
- Regression: class-file behaviours `300252 behaviour_metric_delta comet_dmg_sp0` (708), `comet_dmg_sp` (6708) and
  `comet_extra_dmg` (204 at 20000 spell power), with the radius entries `comet_in4`, `comet_out8` and `comet_out10`.
