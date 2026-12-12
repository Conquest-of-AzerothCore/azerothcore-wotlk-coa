# ADR 1674 — effectiveness_delta reads mana regeneration

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer lane T brief T-D item 4 (mentor M-13-1, claim 198); shared tool change under O-12
- **Extends:** ADR 0601 (`effectiveness_delta`), ADR 1663 (armor, haste and spell crit reads)

## Context

- Storm Sorcery 705689, claim 198 "Increases the effectiveness of Call of the Winds and Call of the Storm by $s1%":
  Call of the Storm gives Intellect (an `effectiveness_delta` read since ADR 0601) and Greater Call of the Wind 680291
  restores mana every 5 s (aura 85 MOD_POWER_REGEN). The regeneration was read by a plain `metric_delta`
  (`storm_regen`, metric `mana_regen`), which the word "effectiveness" does not promise, so the claim audits as data.

## Considered options

1. A new promise word for `mana_regen`: it would also make every other `mana_regen` clause match "effectiveness".
2. `mana_regen` in the `READ_METRICS` of `effectiveness_delta`. Chosen: the kind already names the state metric
   `effectiveness_<metric>` and promises it with the word `effectiveness` only.

## Decision

- `READ_METRICS` of `effectiveness_delta` adds `mana_regen`, the caster's (or the ally's) regeneration flat modifier in
  mana per second, a state metric of the `metric_delta` judge. The metric is absolute: an entry states the baseline
  of its fixture in `before_expected` and `expected` (a gain cannot be stated: its float difference must equal
  `expected_gain` exactly).

## Consequences

- Other metrics and entries unchanged; Runemaster and Starcaller regenerate byte-identical.
- Test: `kinds/test_effectiveness_delta.py`. Doc: `docs/kinds/effectiveness_delta.md`.
- Storm Sorcery `storm_regen_effectiveness` (two real casts of 680291 around the learn of 705689; read 15.6374 before
  and 16.8373 after, the bands 15.64 and 16.84 within 0.25): ok in both runs.
