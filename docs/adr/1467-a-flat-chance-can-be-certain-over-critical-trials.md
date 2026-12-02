# ADR 1467 — A flat chance can be certain over critical trials

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02
- **Decided by:** Starcaller tool lane T7 (T7-4), mentor decision M14-2 (row 188); shared tool change under O-12
- **Amends:** ADR 1012 (flat chance rate) and ADR 1450 (summed trial reads)

## Context

- Highest Order 680771 (row 188): "increases the chance to trigger Warden's Blade by $s2%", +60 on the 40% of
  Shadowsong's Mandate 805439 (`ProcChance` 40), so every damaging critical strike triggers Warden's Blade 805508.
- `flat_chance_rate` refused a chance of 100%. Forced crits (`melee_crit_rating` 100000, the 805439 entry) would make
  a certain chance repeat on every Warden's Blade hit without end.
- M14-2: accept a certain chance, use natural crits with the trials restricted to critical hits (the harness
  `critical` filter) and `also_spells` [805508], keep the judge, and hold the Wilson 99% interval inside the G-19 band
  of +60 (3 points), so at least 215 critical trials with no miss (n / (n + 2.576^2) >= 0.97).

## Options

- A: a separate ratio kind for certain chances.
- B: opt-in keys on `flat_chance_rate`: `critical` on the trial read and `chance_pct` 100 with `bonus_pct`.

## Decision

- Option B.
- `trial.critical` (boolean, `spell_damage_count` or `spell_heal_count` trials only) adds the harness filter to every
  trial read, the `also_spells` reads included.
- `chance_pct` 100 requires `bonus_pct` (the stated bonus, in (0, 100]); `bonus_pct` is refused otherwise. The
  treatment arm carries `certain_band`, the G-19 band of the bonus (`rate_band(bonus_pct / 100)`), and needs
  `ceil(z^2 (1 - band) / band)` trials (215 for +60).
- The certain treatment is judged on the pooled trials of every part with the Wilson 99% interval (the between-part
  interval of a rate with no spread is empty): one trial without its event alerts, more events than trials alert,
  fewer trials than needed are `insufficient_trials`, and a lower bound below 1 minus the band is `measured`.
- The unlearned control is unchanged: no event before the talents.

## Consequences

- Tests (`kinds/test_flat_chance_rate.FlatChanceCertainTests`): every trial read carries `critical` and the event
  read does not; 215/215 passes with a lower bound of at least 0.97; 214 trials are insufficient; a 95% mutant
  (950/1000) and a single miss alert; parts pool into one interval; the refused inputs.
- Entries without the keys keep their scenarios, models and verdict texts; no class file has either key.
- Documented in `apps/coa-gameplay-test/conformance/docs/kinds/flat_chance_rate.md`.
