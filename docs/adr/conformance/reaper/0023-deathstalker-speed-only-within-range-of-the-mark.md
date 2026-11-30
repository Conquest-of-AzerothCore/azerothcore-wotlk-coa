# 0023. Deathstalker speed only within range of the mark

- Status: accepted (mentor M-r10-1, 2026-11-30)
- Date: 2026-11-30

## Context

Deathstalker `804054` (claim 308): "Mark an enemy target and increase your speed by $807775s1% while within
$807776a2 yds of them for $d." `804054` Effect[0] triggers `807775` on the Reaper (Effect[0] aura 31 +40%,
DurationIndex 8 = 15 sec), Effect[2] puts the mark (aura 4) on the target. `$807776a2` is Anxiety `807776`
EffectRadiusIndex[1] 9 = 20 yd; that effect is a 500 ms PERIODIC_DUMMY without a handler, and no code read the
Reaper's distance to the mark (the M-r7-3 "condition never built" shape). Lot B prove-26 (server 59d513df58) kept
1.4 run speed 23 yd centre to centre from the dummy, against 1.0. Live logs hold no Deathstalker event (0 events).

## Options

- Remove `807775` when the Reaper leaves the range: the tooltip names a range condition for the whole duration, so a
  return within the 15 sec would not restore the speed.
- Suspend the speed while beyond the range and restore it on re-entry, keeping the aura and its duration.
- Drive the check from Anxiety's periodic dummy on the target: Anxiety's application gate is a separate owner ruling
  (Q-r7-2) and the speed belongs to the Reaper's own aura.

## Decision

`aura_ascension_reaper_deathstalker_speed` (`AscensionReaperSecondary.cpp`, bound to `807775` by
`rev_20261130_42_reaper_deathstalker_range.sql`) makes Effect[0] periodic with `807776` Effect[1]'s amplitude
(500 ms). Each tick finds the unit carrying the Reaper's own `804054` (cached by GUID, else a grid search over the
visibility range) and sets the speed to its calculated amount when the Reaper is within `807776` Effect[1]'s radius
of it (`WorldObject::IsWithinDistInMap`, 2D, both combat reaches included), and to 0 otherwise. The aura, its
stealth detection effect and its duration stay; the damage break (ADR 0015) is unchanged.

## Consequences

- Beyond 20 yd plus both combat reaches the Reaper moves at its normal speed; coming back within the 15 sec restores
  the 40% within 500 ms. Without a living mark the speed stays suspended.
- Catalog scenario `reaper-deathstalker-range.json`: pair `20261130-162436` /
  `20261130-162541` (both runs): control 1.0; stalker 1.4 at 3 yd, 1.4 at 21 yd centre to centre (combat reaches
  1.5 and 1.275), 1.0 at 28 yd with `807775` and the mark kept, 1.4 again back at 3 yd. The damage break scenario
  `reaper-deathstalker-breaks-on-damage.json` (claim 309) passed in both runs.
