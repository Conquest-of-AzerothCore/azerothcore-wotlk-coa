# 0028. Harvesting Grounds pulls back at the radius it leaves

- Status: accepted (mentor M-r13-3, 2026-11-30)
- Date: 2026-11-30

## Context

Harvesting Grounds `705413` (claim 197): "For the duration, enemies that try to exit the harvesting ground will be
pulled back to its center." `aura_ascension_reaper_harvesting_grounds::Leave` runs when the persistent area aura
leaves a target and MoveJumps the target to the ground's center unless the ground still holds it within its radius.
The pair final01 read no pull (25.18 yd, lanes 11 and 9) where lot A prove-28 and a postpair diagnostic read one
(10.22 yd, lane 0), with the same scenario file.

The lead was a phase mismatch (`InSamePhase`). Diagnostic runs (uncounted, `.cache/verify-all/20261130-210309`,
12 lanes, and `-210513`, 20 ms reads) show the aura reaching the dummy and the pull working in every lane, lane 0
included: the first exit is pulled back (aura removed at 18.5 yd from the center, the dummy lands at the center),
the second is not (aura removed between 16.50 and 16.76 yd, no jump). The dynamic object's aura keeps a target
within the radius plus the target's combat reach (`AnyAoETargetUnitInObjectRangeCheck`, `IsWithinDistInMap(u,
radius, true, false, true)`: 15 + 1.275 = 16.275 yd for dummy 36), while `Leave` treated the target as still inside
up to the radius plus both object sizes (`IsWithinDistInMap` defaults: + 0.389 for the dynamic object, 16.664 yd).
An exit that the 500 ms target-map refresh catches inside that 0.389 yd band removes the aura without a pull, so
the outcome of a single read depends on the refresh phase, not on the lane.

## Options

- Measure the distance in `Leave` as the target map does (no own radius), so every removal by distance pulls.
- Keep the check: an escape through the band stays possible.

## Decision

`Leave` calls `IsWithinDistInMap(target, ground->GetRadius(), true, false)`, the target map's own test.

## Consequences

- An enemy the ground drops for distance is always pulled back to the center; one dropped for another reason
  (still within range) is not. The 20 ms diagnostic on the fixed build (`.cache/verify-all/20261130-210748`,
  uncounted) pulls the second exit back too (aura removed at 16.50 yd, the dummy lands at the center).
- Claim 197 is proven by the existing behaviour entry `pull_back` (read 2..20.5 yd from the caster, a missing pull
  reads 25.18) in a lane other than 0 in both runs of the focused pair.
