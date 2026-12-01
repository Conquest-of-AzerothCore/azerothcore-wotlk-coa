# 1382. A debuff resist rate can add its chance to the stock roll

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-28
- Extends: [ADR 1268](1268-debuff-resist-rate-judges-a-resist-chance-against-learned-arms.md) (debuff resist rate)

## Context

Ranger Dirty Fighter 705044 (claim 201): "and increases your chance to resist root effects by $s2%." Its Effect[1] is
`SPELL_AURA_MOD_MECHANIC_RESISTANCE` (117), MiscValue 7 (root), 25. `Unit::MagicSpellHitResult` rolls once
(`rand = irand(1, 10000)`): a miss below `10000 - HitChance`, then `tmp += GetMechanicResistChance * 100` and a resist
below the new `tmp` (`Unit.cpp:3951-4090`). The chance is added to the stock miss, so a same-level striker's root lands
with the stock chance p = 0.0399 resisted and 0.0399 + 0.25 with the talent. `debuff_resist_rate` (ADR 1268) knew the
Felsworn second roll only, 1 - (1 - p)^2, with a low-health arm (rate mode), or a lockout (tool12 U18: "no kind for a
root landing/resist rate").

## Decision

- `mode: "added"` with `added_chance_pct` (above 0, the base plus it below 100; `low_health_pct` refused, and
  `added_chance_pct` refused in the other modes): control trials, a real learn, treatment trials; expected p and
  p + a.
- Sizing, judge and evidence are the rate mode's: each arm sized by the exact binomial false-fail through the judge,
  the residual split over the two arms; Wilson 99% interval inside the G-20 band; one label `<suffix>` (control and
  treatment), behaviour evidence.
- The model of an added entry carries `treatment` (p + a) and `arms`; a rate or lockout model is unchanged.

## Consequences

- Rate and lockout entries generate and judge as before: classes 13, 14, 15, 19 (and 19 with `--stack`), 23, 25 and 27
  regenerate byte-identically (tool16).
- Tests (`kinds/test_debuff_resist_rate.py` `DebuffResistRateAddedTests`): a control before the real learn, a
  treatment after it and no low-health arm (272 and 1253 trials per part over 16 parts for p 0.0399 and a 0.25, one
  label); the added chance passes, and the mutants (no effect, 0.25 instead of 0.2899, the second-roll shape, a
  control that never resists) alert; rate models keep their keys; incomplete added entries refused.
- The strike must have no diminishing returns group on a player. Frostbite 12494 (DR group `DIMINISHING_ROOT`,
  `DRTYPE_PLAYER`) read 93% not applied in both arms of tool16 prove-03: three landings per 15 s, then immunity until
  15 s after the last removal (`Unit::GetDiminishing`). Grasping Void 993738 is the only root of the DBC set in
  SpellFamilyName 1, which `GetDiminishingReturnsGroupForSpell` maps to `DIMINISHING_NONE` (magic, root mechanic, a
  root aura and a 2000 ms periodic, instant). The reference caster has no debuff resistance and no shadow resistance,
  so the binary-spell resist term adds nothing (Felsworn 804613 precedent).
- Ranger tool16 prove-04: see `flow/tool16/progress.md` (entry `flow/tool16/entries-dirty-fighter-root.json`).
