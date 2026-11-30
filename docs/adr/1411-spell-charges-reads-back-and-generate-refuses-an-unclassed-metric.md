# 1411. Spell charges read back, and generate refuses an unclassed metric

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, mentor ruling M-r6-9 (a) (Reaper lot A claim 77); shared tool change under O-12
- Extends: ADR 1399 (`charge_recharge` setup and cancel options)

## Context

Lot A prove-14 ran Reaper claim 77's `metric_delta` entries on `spell_charges` (504269 kill_refund 2 -> 2 after a kill,
control 2 -> 1) and crashed after both runs at the ledger step: `coverage.EvidenceError` "metric 'spell_charges' has
no evidence class in coverage.METRIC_EVIDENCE" (coverage.py `metric_class`), so no summary and no fragment were
written. Two runs of gameplay were spent before a fact known at generation surfaced.

## Options

- Class `spell_charges` as an event: a charge count read is a stored value, not an event of the run.
- Class it as `readback`, the class of `cooldown_ms` (mentor M-r6-9 a), and add a generate-time check.

## Decision

`spell_charges` joins `METRIC_EVIDENCE` as `readback` (data), like `cooldown_ms`. A claim on a refunded charge counts as
behaviour only through a follow-up cast that spends it (the `charge_recharge` shape of ADR 1399), not through this
read. `conformance.py generate` calls `coverage.require_generated_metric_evidence` on each behaviour entry's
expectations: an expectation whose check is judged by metric and whose observed metric (`evidence_metric`, else
`metric`, else `observe_metric`, as `compare.observed`) is a string without a class raises `EvidenceError` naming the
label and the metric. Verdicts, classes of other metrics and the ledger step are unchanged.

## Consequences

- Tests (test_coverage.py, `GeneratedMetricEvidenceTests`): `spell_charges` is `readback` like `cooldown_ms`; an
  unclassed judged metric is refused; known metrics, an `evidence_metric` override and a check not judged by metric pass.
- Finished classes: every `metric_delta` entry's metric in the eleven class files has a class (checked by script before
  the change), so their generation and snapshot digests do not move.
- Documented in `apps/coa-gameplay-test/conformance/docs/clause-ledger.md` (evidence classes).
