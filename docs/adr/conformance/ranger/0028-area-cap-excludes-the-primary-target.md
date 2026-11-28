# 0028. Incendiary Shot and Fire Arrows count their cap past the primary target

- Status: accepted (mentor decision 15, M-r22-1)
- Date: 2026-11-28

## Context

Incendiary Shot `524870` (server Spell.dbc): "Shoot a burning arrow dealing ... Fire damage to an enemy and up to $i
enemies within $a1 yds". Effect[0] SCHOOL_DAMAGE, TargetA 6 (TARGET_UNIT_TARGET_ENEMY), TargetB 16
(TARGET_UNIT_DEST_AREA_ENEMY), radius index 193 (6 yd), MaxAffectedTargets 5. Searing Quiver `500103`: "Ranged
abilities deal $s1% additional direct Fire damage to your target and up to $681109i nearby enemies." Its Fire Arrows
`681109` has Effect[0] SCHOOL_DAMAGE, TargetA 6 / TargetB 16, radius index 8 (5 yd), MaxAffectedTargets 3, and is cast
at the shot's target (`HandleRangerQuiverHit`, `CastCustomSpell(target, 681109, ...)`). Both tooltips name the
primary plus up to $i others: 6 and 4 enemies in all when enough stand in range.

Measured before the change (fix lane inv12 at 902786c964): 12 enemies around the Incendiary target gave 6 or 5 struck
per cast (6 x 6, 5 x 5 of 11 landed casts); 7 enemies around the Fire Arrows target gave 4 or 3 (4 x 9, 3 x 3 of 12).
The primary was struck on every cast. The live logs (186 logs) never exceed 6 (2,567 Incendiary volleys) or 4
(39,066 Fire Arrows volleys).

Cause (stock engine). `Spell::SelectImplicitAreaTargets` searches the area around the destination, the primary
included, calls the area target hooks, then draws `MaxAffectedTargets` candidates at random (`RandomResize`). When the
draw picks the primary, `AddUnitTarget` merges it with its TargetA entry and one enemy fewer is struck.

## Options

- (A) A Ranger SpellScript that removes the explicit target from the area candidates in the area hook, which runs
  before the cap, bound to 524870 and 681109.
- (B) An engine rule "for TargetA 6 + TargetB 16, exclude the explicit target from the cap". 231 Spell.dbc spells
  share this draw across stock and CoA families; whether their `MaxAffectedTargets` means the total or the extras
  depends on each tooltip, and CoA code already reads it as the total for one spell (`FilterInjuredAllies`). A global
  risk, so owner ruling Q-rg-10 sends the change to the Ranger side.

## Decision

Option (A). `spell_ascension_ranger_area_extra_targets` (`AscensionRangerSecondary.cpp`) hooks
`OnObjectAreaTargetSelect` on `EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY` and removes only the unit equal to
`GetExplTargetUnit()`; it does not sort, resize or filter by range or line of sight, and the cap stays the engine's.
`rev_20261128_01_ranger_area_extra_targets.sql` binds it to 524870 and 681109 (no rank chain exists for either; no
other binding existed). In Spell.dbc family 27 only these two spells carry the TargetA 6 + TargetB 16 + cap draw.

## Consequences

- With 6 or more enemies around the target, Incendiary Shot strikes exactly 6; with 4 or more, Fire Arrows strike
  exactly 4. With fewer enemies than the cap, every enemy is struck and none is added. The result never exceeds the
  live maximum.
- The s5b reading "Fire Arrows 3 in all" (prove-02) was one outcome of the draw, not a cap: an incorrect test reading.
- Regression `ranger-area-extra-targets-twelve-enemies` (level 60, 12 enemies within 3 yd of the target): 10 judged
  Incendiary Shots, each strikes the target once and 6 enemies; 20 Quick Shots with Searing Quiver held, each lands and
  its Fire Arrows strike the target once and 4 enemies. Before the fix every cast reads the full count with
  probability 7/12 and 9/12, so the whole arm passes by chance with (7/12)^10 = 0.005 and (3/4)^20 = 0.003. Control
  `ranger-area-extra-targets-three-enemies`: 10 casts of each arm, 3 of 3 enemies every cast. Both passed twice
  (verify runs 20261128-014018 and 20261128-014055 at e2d12609ba).
- Class file entries `524870 target_count` (6 of 12) and `500103 fire_arrows_four` (4 of 7) with the control
  `fire_arrows_three` (3 of 3) prove claims 92 and 30.
- Observation, not changed: the first Incendiary Shot of a scenario sends SMSG_SPELL_GO but logs no damage on any
  enemy (seen in the inv12 diagnostic before this change and in this lane's diagnostics with the script, with a 0.5 or
  4 s wait after the learn); the class file entry's first cast is not affected. The regression makes one unjudged
  opening cast.

## References searched

- Combat logs (coa-history, fix lane inv12 `live/`): distinct targets per volley, Incendiary 1:1473 2:498 3:308 4:141
  5:98 6:49, Fire Arrows 1:22708 2:7083 3:6872 4:2403; enemy density near each volley is unknown.
- Snapshots and CoA Knowledge: nothing beyond the tooltip and the server DBC.
