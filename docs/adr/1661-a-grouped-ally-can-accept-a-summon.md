# ADR 1661 — A grouped ally can accept a summon

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer mentor ruling M-5-14 item 4 (lane T item T-3); shared tool change under O-12
- **Extends:** ADR 1526 (`select_ally`)

## Context

- Windride 804724 (claim 357): "You call upon the wind to bring a friendly party or raid member to your location."
  The entry `804724 summon_pending` proves that the request reaches the grouped ally (lot U prove p52), not that the
  ally arrives. Arrival needs the ally's `CMSG_SUMMON_RESPONSE` (opcode 684, accept), which the merged scenario
  `guardian-call-to-arms-summons-9794.json` sends by hand and no `metric_delta` option sent (lot U gap G-U-4).

## Considered options

1. A hand-written scenario for Windride: outside the generated pipeline, so the clause ledger cannot cite it.
2. A `metric_delta` option `ally_accepts_summon` that sends the answer in both phases. Chosen.

## Decision

- `ally_accepts_summon: {"ally", "after_ms"}`: the ally answers accept at the start of the control phase (no summon
  pending) and `after_ms` after the treatment's trigger cast, right after a `summon_pending` read of the ally; a read
  other than 1 makes the verdict unmeasured. The entry's own metric (for Windride `distance_2d` of the ally to the
  caster, with `ally_offsets` 30 yd) judges the arrival.

## Consequences

- Opt-in: an entry without the key generates the same scenario and verdict. Runemaster and Starcaller regenerate
  byte-identical.
- Test: `metric_delta_options/test_ally_accepts_summon.py`. Doc: `docs/metric_delta_options/ally_accepts_summon.md`.
- Windride `804724 summon_arrival`: 30 yd before, 0 yd after the accepted summon, ok in both runs.
