# 0003. Venomancer base values take the level curve once

- Status: accepted (mentor decision D-6, 2026-11-30)
- Date: 2026-11-30

## Context

Tooltips such as Mushroom 504855 ("dealing ${$m1*$<scalingbp>+$SP*.35} Plague Damage") and Brood Trap 803525
(`${$807611m1*$<scalingbp>+$spn*1.5}`) scale the base points by one level curve. At level 60 the curve is
c(60) = 0.0267291844 + 0.0048541098 x 60 + 0.0001859598 x 3600 = 0.98743.

The batch0 run (build `2017bcce`) read 504543 effect 0 at 295..339 (110 reads, SP 0) against the single-curve range
299.19..343.63, and 807611 effect 0 at 849 against 860.05..864.00. Both fit c(60)^2 = 0.97502: 303 x 0.97502 = 295.4,
871 x 0.97502 = 849.2.

Two `UNITHOOK_MODIFY_SPELL_EFFECT_BASE_VALUE` scripts multiplied the same base by the curve:

- the shared `ascension_scaling_base` (`AscensionScalingBase.cpp`), whose table `AscensionScalingBaseData.h` lists
  503857, 503925, 503929, 504543, 570208, 705985, 807611 (effect 0) and 707234 (effect 1);
- the Venomancer hook `venomancer_scaling::ModifySpellEffectBaseValue` (`AscensionVenomancerContracts.cpp`), whose list
  held the same eight spells and 807342 Corrosive Toxin.

The Tinker fix #7108 (`1180dacaa8`) removed the same double curve by keeping one hook.

## Options

- Reduce the Venomancer list to 807342, the only spell the shared table does not scale. Chosen: class code only.
- Delete the eight rows from the shared table. Rejected: the owner prefers class code over shared CoA files.

## Decision

The Venomancer hook scales only 807342 effect 0; the shared table keeps scaling the eight others once.

## Consequences

504543, 503925, 503929, 503857, 705985, 570208, 807611 effect 0 and 707234 effect 1 read the tooltip's single curve:
about 1.3% more than before at level 60. 807342 keeps its one curve. Regression: the generated value scenarios
`conformance-venomancer-value-*` of the spells whose tooltip reads these effects (504855, 680763, 707233, 803525 and the
others of the D1 family). The residual on 707233 and 800910 (their tooltips carry no `$<scalingbp>`) is a tooltip
question, not part of this fix: they read 318.9 to 321.1 against 325.5 after it (313.4 and 317.4 before).

Measured after the fix (two runs, level 60, SP 0): 504543 effect 0 mean 318.1 to 323.9 against 321.41 in every
D1 scenario, 807611 effect 0 863 and 860 against 862.0, 503857 effect 0 90 against 90.84, 503929 effect 0 223
against 223.16, 705985 effect 0 66.2 to 67.0 against 67.36.
