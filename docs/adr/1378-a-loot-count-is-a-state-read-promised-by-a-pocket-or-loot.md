# 1378. A loot count is a state read promised by a pocket or loot

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-28
- Extends: [ADR 0120](0120-two-proof-statuses-computed-by-clause-coverage.md) (the closed evidence tables)

## Context

Ranger Sticky Fingers 804669 (claim 366, "Pick an enemy target's pocket.") is proved in game by a `metric_delta` on
`loot_count`: item 5371 in the caster's open loot window reads 0 with no cast and 1 after one real cast (ranger lx
prove-04). The prove then aborted at coverage: `metric loot_count has no evidence class in coverage.METRIC_EVIDENCE`
(`coverage.metric_class`). The harness metric counts the unlooted items of the window the player has open
(`CoAGameplayTest.cpp`, the `loot_count` branch): a state of the window, like `item_count` of the bags.

## Decision

- `coverage.METRIC_EVIDENCE['loot_count'] = STATE`, and `coverage.STATE_PROMISES['loot_count'] = r'pocket\w*|loot\w*'`:
  the read is behaviour only in a learned or own-cast contrast whose clause names a pocket or loot, as `item_count`
  needs a creation word (ADR 0553 for the contrast rule).
- `loot_entry`, `loot_gold` and the other loot metrics keep no row: no entry reads them.

## Consequences

- A generation does not read the evidence tables except for the `setup_only_after` contrast of a state metric, and no
  finished class uses `loot_count`: classes 13, 14, 15, 19 (and 19 with `--stack`), 23, 25 and 27 regenerate
  byte-identically (`diff -rq`, tool15).
- Tests (`test_coverage.py`): the row is `STATE`; a learned read is behaviour for "Pick an enemy target's pocket." and
  a loot clause, data for a stun clause and without the contrast; mutant: without the row the coverage run fails
  with the `EvidenceError` the lx prove met.
- Ranger tool15 prove-01 (temporary entry `flow/tool15/entries-sticky-fingers.json`, the lx held entry, two runs):
  `804669 behaviour_metric_delta pick_pocket` `ok` in both runs (0 before, 1 after) and the prove completed its
  coverage (exit 0).
