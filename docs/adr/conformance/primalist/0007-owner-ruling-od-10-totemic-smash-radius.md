# 0007. Owner ruling OD-10: Totemic Smash area radius 8 yards, uncapped

- Status: accepted (owner ruling OD-10 A, 2026-11-29; provisional number, numbered at merge)
- Date: 2026-11-29

## Context

Totemic Smash (800178, 803914, 802553-802557), "Deals an additional `${$m2+$AP*0.35}` damage to up to $500945i
enemies within $500945a1 yds": the tooltip borrows Pulverize's 500945 radius (`RadiusIndex` 14 = 8 yd) and target
cap (`MaxAffectedTargets` 5), while every rank's own area effect 1 uses `RadiusIndex` 8 (5 yd) and has no target cap.
Alert `802557 aoe_radius_edge`: an enemy at 8.78 yd from the target was not hit (inside 0). Live play shows the area
uncapped. The owner chose "uncapped (live) + 8 yd radius (tooltip)" and a tooltip update.

## Options

- Effect 1 radius to `SpellRadius` 14 on every rank, `MaxAffectedTargets` left at 0. Chosen.
- Also cap at five targets. Rejected by the owner (live is uncapped).

## Decision

`primalist_pulverize_metadata`: the seven Totemic Smash ranks' effect 1 (`SCHOOL_DAMAGE`) `RadiusEntry` = 14.
The tooltip text ("up to $500945i enemies") is changed by the client-text packet of the same wave.

## Consequences

The area hits every enemy within 8 yd of the target.
