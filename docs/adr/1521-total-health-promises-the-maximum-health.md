# ADR 1521 — "Total health" promises the maximum health

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-8-D4 / M-8-F1 item 4 (tool item T7); shared tool change under O-12
- **Extends:** `coverage.STATE_PROMISES` (ADR 1514 for the run speed row)

## Context

- Claim 6, Demon's Blood 92104: "In addition, increases your total health by $706935s1% for each stack of Demon's
  Blood." Lot D4 measured `92104 behaviour_metric_delta total_health` (`max_health`, learned contrast) at 1.0999
  against 1.10 in both e2 runs.
- The `max_health` promise row took "maximum health" only, so the audit classed the ok label as `data`.

## Considered options

1. A `promise_of` or a declared claim on row 6: the clause names the state itself, in other words.
2. Widen the row to `(?:maximum|total) health`. Chosen (M-8-D4).

## Decision

- `STATE_PROMISES['max_health']` is `(?:maximum|total) health`.

## Consequences

- Row 6 counts as behaviour from the e2 verdicts: the audit of the e2 pair with the row's label reads it `data`
  before and `behaviour` after.
- Finished classes: the only finished-class clause that says "total health" without "maximum health" is Cultist
  582591 ("... a maximum of 100% of your total health."), whose labels read `aura`, `health` and `spell_heal_total`,
  not `max_health`. The audits of the Ranger, Starcaller and Reaper verdict sets give the same figures and the same
  evidence on every clause before and after the change.
- Test: `test_coverage.py` `test_maximum_or_total_health_promises_the_maximum_health`.
