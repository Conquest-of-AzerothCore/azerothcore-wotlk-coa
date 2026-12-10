# ADR 1514 — A mounted speed is promised by the run speed rate

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-7-D item 2 (tool item T6); shared tool change under O-12
- **Extends:** ADR 1429 (`run_speed_rate` promise words)

## Context

- Path of Hellfire 804703 (claim 333): "Mounted speed increased by $s1%." Lot M3 read the mounted run speed rate on
  the Warsteed at 1 and 5 Path stacks (`804787 behaviour_metric_delta path_speed_1` 1.44 and `path_speed_5` 2.4, ok in
  both runs). `run_speed_rate` is a state read, and `coverage.STATE_PROMISES` only counts it as behaviour when the
  clause says "movement speed", "run speed", "slow..." or a bare speed raised or lowered on a unit: claim 333 stayed
  data.

## Considered options

1. Leave 333 as data: the behaviour is measured and the clause names the speed it changes.
2. Add `mount(?:ed)? speed` to the `run_speed_rate` promise row. Chosen.

## Decision

- `coverage.py` `STATE_PROMISES['run_speed_rate']` also takes "mount speed" and "mounted speed".

## Consequences

- Claim 333 counts as behaviour from the existing verdicts (re-audit of the I-6 inputs: 289 to 290 behaviour, no
  other clause changes).
- No clause of a finished class (or of Bloodmage) changes: none matches the new words without the old ones.
  Knight of Xoroth 804785 ("Increases the mount speed of Xorothian Warsteed") also matches; it has no
  `run_speed_rate` label today.
- Test: `test_coverage.py` (both clause forms promised, "Summons a mount." not).
