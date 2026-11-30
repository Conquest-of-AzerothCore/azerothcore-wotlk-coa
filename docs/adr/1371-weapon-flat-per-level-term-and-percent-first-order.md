# 1371. script_hit weapon models: the flat's per-level term and the percent-first order

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-28
- Extends: [ADR 0990](0990-a-weapon-only-script-hit-can-read-a-normalized-weapon-percent.md) and
  [ADR 1281](1281-raid-ally-arm-stated-hand-and-shifted-control-judge.md) (the two weapon effect orders of
  `normalized_percent`)

## Context

Ranger Hawkeye 800358 (claim 307) says its arrow deals "${$801192m1+$801192ppl1}% Ranged Weapon Damage". The arrow
801192 (Spell.dbc set 4e4ed9ba) is Effect[0] SPELL_EFFECT_WEAPON_PERCENT_DAMAGE 74 + 1 = 75% and Effect[1]
SPELL_EFFECT_NORMALIZED_WEAPON_DMG with base points 0, one die side and EffectRealPointsPerLevel 0.75 (BaseLevel and
SpellLevel 13, MaxLevel 0), Physical, ranged damage class. `script_hit` with `normalized_percent` refused it at
generate (`hits.py`, "adds a flat value", Ranger s4a prove-14): the percent-first order took a zero flat only, and
`flat_effect_points` refused points per level in the other order. The flat is `SpellEffectInfo::CalcValue`: base
points + int(level x points per level) + the die roll, the level clamped by MaxLevel and BaseLevel and reduced by
max(BaseLevel, SpellLevel) (`SpellInfo.cpp:479-498`). Mentor decision M-r17-3 asked for this extension and expected the
order not to matter, because the engine handles every weapon effect together at the last one
(`SpellEffects.cpp:4454-4468`). It does matter: the engine then walks the effects in order ("Sequence is important",
`SpellEffects.cpp:4743-4762`), adding the flat at a normalized weapon damage effect and applying the percent at a
weapon percent effect, so a percent-first spell adds its flat after the percent. The first in-game pair (Ranger
tool13 prove-01, the held entry) read 67.575 and 69.325 per hit against 62.0 for the flat inside the percent; the
engine order gives 68.5.

## Decision

- `flat_effect_points` adds `int(hits.calc_value_term(...))` at the caster level (the existing engine term, used for
  `level_points`); a flat with more than one die side stays refused.
- `script_normalized_percent_model` routes a weapon percent effect followed by a normalized weapon damage effect with
  a non-zero flat (base points + 1 or points per level) to the model of ADR 1281, which now picks its effects by type
  and follows their order: int((roll + flat) x percent / 100) for flat first (unchanged), int(roll x percent / 100) +
  flat for percent first, named in the displayed terms. `hand` stays refused for the percent-first order.
- Not covered: CoA's `AscensionFlatAfterWeaponPercent` (set by some class contracts) moves the percent before the flat
  for a flat-first spell; the flat-first model does not read it (observation, unchanged).
- A non-zero per-level term is named in the model's displayed terms ("effect 1 flat 36 (per-level term 35 at level
  60)"), so the verdict states it as a displayed model term, apart from the tooltip's 75%.

## Consequences

- Ranger tool13 prove-02 (the held Hawkeye entry, two runs): `800358 script_hit 801192 arrow_hit` ok, 68.625 and
  68.025 per hit against the model 68.5.
- Both shapes were refusals before, so no existing entry changes: every finished class regenerates byte-identical
  (generation before and after, `diff -rq`, tool13 notes).
- Tests: `test_weapon_flat_order.py` (the per-level term added after the percent, the arrow entry generated,
  mutants without the per-level term or with the flat inside the percent alerting, a multi-sided flat still refused).
