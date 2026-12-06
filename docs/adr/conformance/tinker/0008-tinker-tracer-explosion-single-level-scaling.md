# 0008. Tinker Tracer explosion applies the level curve once

- Status: accepted
- Date: 2026-12-06
- Mentor rulings: M-9-2 (fix note F-tk-6, confirmed defect, gated step 0)

## Context

Tracer Augmentation 653245 (Tinker claim 179): "After the duration they explode for
${$653247m3*$<scalingbp>+$RAP*0.08+$spfi*.15} Fire damage, increased based on stacks." The tooltip scales only
`$653247m3` by `$<scalingbp>` and adds `$RAP*0.08` unscaled. 653247 Effect[2] is PERIODIC_DAMAGE, BasePoints 79,
DieSides 1, RealPointsPerLevel 0 (`$m3` = 80); the level curve is s(60) = 0.98743, s(30) = 0.33972 (Spell.dbc,
`/srv/coa/server-data/dbc`, sha 4e4ed9ba).

`spell_ascension_tinker_tracer::PrepareDamage` (`AscensionTinkerAugmentations.cpp`) already returns the tooltip value
(BasePoints + 1) x s(L) + 0.08 x RAP through `SetSpellValue`. `SpellEffectInfo::CalcValue` then calls the shared
`ascension_scaling_base` hook (`AscensionScalingBase.cpp`), which multiplies the whole value by s(L) again because
`AscensionScalingBaseData.h` lists `{653247, 4}` (effect 2). The curve is applied twice, the second time on the RAP
term too.

Lane T5 measured level 60 at ranged attack power 236 / 1236 / 2236: aura amounts 76 / 139 / 202 against the tooltip's
77 / 141 / 205, exactly int(int(S x 0.98743) x 0.8) with S = 97 / 177 / 257. The gap is inside the 5% band at 60.
Step 0 of the fix note measured level 30 on the unfixed build (caster set to level 30 after equipping, ranged attack
power 115 and 1115, 887016 done multiplier read as 0.92): aura amounts 11 and 35, equal in both runs; the double
scaling predicts int(int(int(80 x 0.33972 + 0.08 x R) x 0.33972) x 0.92) = 11 and 35, the tooltip 33 and 106. The
contradiction is out of band below 60.

## Options

- Remove `{653247, 4}` from `AscensionScalingBaseData.h`: a `shared` file (`tools/coa_file_classes.json`), so it
  triggers the required rerun of every finished class and changes the exclusions at
  `AscensionBattlegroundCatchUp.cpp`. Rejected.
- Hand `CalcValue` the pre-image of the hook, in the Tinker's own file: chosen.

## Decision

`PrepareDamage` keeps the tooltip value, truncated once. While the shared table holds an entry for
(653247, effect 2), it passes the smallest integer whose value after the hook (`float(double(P) x s(L))`) is not
below the truncated tooltip value, so the stored amount is that value instead of its second scaling. The range
guard is unchanged; the table is read, not edited.

Regression (class file, claim 179): `tracer_amount_236` and `tracer_amount_2236` read the aura amount of 653247
Effect[2] on the level 60 dummy at ranged attack power 236 and 2236: exactly 77 and 205 (int(97 x 0.8),
int(257 x 0.8)), ok in both runs after the change (76 / 202 before). The value link
`653245 effect_value 653247e2 #2` goes to these labels. Lane T7 added the level-30 entries `tracer_amount_level30`
(33) and `tracer_amount_level30_rap` (ranged attack power 1000, 106): `phase_caster_level` [60, 30] and `cast_power` 300
on copies of the level 60 entry, ok in both runs. `caster_level` itself is not used: it requires the word "level" in
the quote (G-32) and this quote carries only `$<scalingbp>`.

## Consequences

- The Tracer explosion matches its tooltip at every level, not only at 60 where the error was -1.3%.
- Only Tinker's own file changes; the shared scaling table and its other spells are untouched.
- If the table entry is removed later, the pre-image is skipped and the script value is used as is.
- Coupling: the pre-image copies the formula of `AscensionScalingBase` (the `AugmentationBaseMultiplier` polynomial,
  the float rounding and the player level source). Only the table membership is read at runtime, so a change to
  that formula needs the Tinker Tracer entries (`tracer_amount_236`, `tracer_amount_2236`) re-run. A later change can
  expose the hook's own multiplier or a per-(spell, effect) opt-out and drop the local copy.
- Above level 60 the multiplier exceeds 1 (s(61) is about 1.015), consecutive pre-images step by more than 1 and the
  stored amount can be one point high. The production cap is 60, so it cannot happen there; dev and harness slots
  with `MaxPlayerLevel` 80 can show it (accepted, review R-1 M-2).
