# ADR 1638 — `untokened_weapon_flats`: DBC points of a flat weapon effect that the tooltip does not show

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Barbarian conformance cycle 2, tool lane TL-A item T3-2 (row 193); shared tool change under O-12
- **Extends:** the rank hit model (`hits.rank_hit`), beside `weapon_school_percents` (ADR 0790)

## Context

- Spite 520541, cast three times by the Barbarian volley aura of 707584 (`AscensionBarbarianAbilities.cpp:213`), has
  Effect[0] NORMALIZED_WEAPON_DMG (BasePoints 0, DieSides 1: 1 point) and Effect[1] WEAPON_PERCENT_DAMAGE 125%
  (Spell.dbc). Its text reads only "Deals $s2% Ranged Weapon damage."; 707584 states "$520541s2% Ranged Weapon Damage"
  (row 193).
- The weapon hit model reads every flat weapon effect from a tooltip token, so the rank answered "unmodelled: effect 0
  has no readable tooltip value" and no hit mean could be judged, although the server adds the point to the roll.

## Options

1. A class-file map `untokened_weapon_flats`, rank to `{effect, source}`, that adds the effect's DBC points as the
   displayed value of that flat weapon effect.
2. Dropping untokened flat effects silently: the model would differ from the server by the points of the effect.
3. A `literal_tokens` or `effect_overrides` entry: they change a token's value, and here no token exists.

## Decision

Option 1. For a listed rank, `hits.with_untokened_weapon_flat` adds one displayed value `<rank> effect <n> points
<p>` at the named effect, with `p` from `hits.effect_points` (base points, level points and a one-sided die; a rolled
die stays unmodelled). The entry is refused when: its keys are not exactly `effect` and `source`, the source is blank,
the effect index is not one of the spell's effects (ValueError); the effect is not a flat weapon effect (17, 58, 121),
or the tooltip already shows a token at that effect (unmodelled). Absent, nothing changes.

## Consequences

- `conformance.py generate` on the 17 class files (12-15, 17-21, 23, 25-31), before and after, without the new entry:
  every scenario file and manifest is byte-identical (`diff -r`).
- Unit tests: `test_hits.UntokenedWeaponFlatTests` (unlisted refusal, points inside the 125%, a mutant that leaves the
  point out, wrong effect, malformed entries, finished class files hold no entry).
- Spite's reference model: tooltip mean 1.25 x (ranged roll mean + RAP / 14 x 2.8 + 1) = 107.0 on the Barbarian
  reference stats; the percent-before-flat order (owner card Q-bb-10) moves it by 0.25.
