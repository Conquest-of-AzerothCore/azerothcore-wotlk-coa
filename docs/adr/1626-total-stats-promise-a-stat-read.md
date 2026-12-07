# ADR 1626 — "Total stats" and "all stats" promise a stat read

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Runemaster mentor ruling M-9-2 / M-11-7 item 2 (lane T item T-15); shared tool change under O-12
- **Extends:** `coverage.STATE_PROMISES` (ADR 1521 for the `max_health` row, ADR 1304 for "primary attributes")

## Context

- Claims 116 and 121: Etching of the Leylines 561236 "Enhance an ally, increasing their total stats by $s1%." and
  Greater Etching of the Leylines 561242 "Enhance all party and raid members, increasing their total stats by $s1%."
- Lot E measured `561236 behaviour_metric_delta total_stats` and `561242 behaviour_metric_delta total_stats` (`stat`,
  Agility on the ally, learned contrast) ok in both runs of p03: 59 before, 64 after.
- The `stat` and `stat_exact` promise rows took the five attribute names only, so the audit classed these ok labels as
  `data`.

## Considered options

1. A claim-scoped promise (`CLAIM_STATE_PROMISES`): it holds only the `casting` metric, and the words name the state
   for every class, not one claim.
2. Treat "total stats" like "primary attributes" (all five `stat_exact` reads required, ADR 1304): it would hold these
   claims to five arms where M-9-2 asks for the promise words only, and the finished classes that say "total stats"
   already name the five attributes in their claim words.
3. Add `(?:total|all) stats` to the `stat` and `stat_exact` rows. Chosen (M-9-2).

## Decision

- `STATE_PROMISES['stat']` and `STATE_PROMISES['stat_exact']` are
  `strength|agility|stamina|intellect|spirit|(?:total|all) stats`.

## Consequences

- Claims 116 and 121 count as behaviour from their learned-contrast `stat` reads.
- Finished classes, gains only, none lost: an added regex alternative can only add matches. Over every finished
  class ledger (the 14 classes of `snapshots.FINISHED_CLASSES`), the claims whose words match the new row and not the
  old one are four: Templar 572629 and 572630, Cultist 561386 and 561387, each on its "for $d." part. Their labels
  are `aura_duration_ms` (a data readback) and `behaviour_expiry duration` (behaviour by its check, before any
  promise is read), so no evidence changes. The stat parts of these spells, Sun Cleric 572552 and 572553 and
  Primalist 570755 already name the attributes ("Strength, Agility, ...") and were matched before.
- Finished-class scenario generation is untouched (the change is in the audit only).
- Test: `test_coverage.py` `test_total_or_all_stats_promise_a_stat_read`.
