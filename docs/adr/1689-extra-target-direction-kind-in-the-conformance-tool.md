# 1689. Extra target direction kind in the conformance tool

- Status: accepted
- Date: 2026-12-08
- Decided by: Chronomancer cycle 1 tool lane T3 (mentor batch M-1c, item M-1c-8)
- Builds on: ADR 0364, ADR 0581, ADR 1192, ADR 1280

Two Chronomancer (class 22) claims were tool gaps after lot E (gaps of claims 39 and 266). Claim 39 needed no tool
change; claim 266 adds one opt-in behaviour kind. Every finished class regenerates byte-identically (guide 14.5): no
other class file uses the new kind.

## A. Claim 39: the sum of two damage ranges, judged by an existing kind

### Context

Wand of Time 520707 "deals an additional $s2 Arcane damage": Effect[0] NORMALIZED_WEAPON_DMG (fixed bonus 2) and
Effect[1] SCHOOL_DAMAGE (121 to 140) land as one Arcane hit (`Spell::EffectWeaponDmg`). The hit scenario is
`unmodelled: effects of several hit models` and `520707 effect_value #0` is unreadable. M-1c-8 asked for one behaviour
design before a hit model summing the two effects.

### Decision

No tool change. A `metric_delta` entry (`additional_arcane`, the Witch Hunter `bolt_sp` shape, ADR 0364) reads one
non-critical hit (crit removed by the fixture 984954 at -100, beeg spellpen 823764) against the sum of the two ranges
at the reference stats: the wand 39 to 74 plus ranged attack power 25 / 14 x 2.8, plus 2, plus 121 to 140, so
[167, 221]. A hit without the Arcane part reads at most 81. No other ledger spell has a weapon and a school damage
effect, so no other label has this shape.

## B. Claim 266: an extra target's hits strictly below the primary's

### Context

Flux Emitter 804435 "Affected attacks deal less damage per additional enemy hit." states no figure. `ratio_to_metric`
needs a base read of the same phase, `same_arm_ratio` a stated ratio, `monotone` has no per-target form.

### Options

1. A stated ratio from the DBC damage multiplier (0.7): the text gives no figure, and the live medians (0.66, 0.50,
   0.49) are observations of other creatures.
2. A direction-only judge between the two dummies of the same casts, with the statistics of `power_term_direction`.

### Decision

Option 2: `kinds/extra_target_direction.py`. The hit spell is cast at the primary dummy with an extra dummy behind it;
an optional empowering cast precedes every hit cast and its aura is read present right before it. Each dummy's
non-critical hits are samples; the primary mean minus the extra mean must reach the one-sided 99.9% Student t quantile
at the Welch-Satterthwaite degrees of freedom. Refused with a figure field or a figure in the quote.

## Consequences

- Chronomancer generation: two new scenarios, no other scenario changes.
- Proves (lane T3 plans folder, two runs each, ok in both): `additional_arcane` 198 and 191 in [167, 221];
  `extra_target_less` primary 193.14 / extra 137.57 (z 13.88) and 191.00 / 134.07 (z 16.12), observed ratios 0.7123
  and 0.7019, not judged.
