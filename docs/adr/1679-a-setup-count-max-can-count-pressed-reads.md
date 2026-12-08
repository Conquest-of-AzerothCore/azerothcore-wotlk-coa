# ADR 1679 — A setup count max can count pressed reads

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer lane T brief T-E item 3 (mentor M-14-2, claim 233); shared tool change under O-12
- **Extends:** ADR 1675 (`setup_count_max`)

## Context

- Spheres of Power 706434 "one Sphere up at a time": a read at the cap after the sphere's own spawn presses nothing.
  What presses the cap is a cast made with a sphere already up (25% each if the cap were absent). The stored runs had
  14 and 22 reads at the cap of 60, so a run passed with a false-pass probability the contract could not state.

## Decision

- `setup_count_max.pressed: true` (optional boolean): only a read at the cap whose previous read was at the cap too
  counts toward `at_cap`; `at_cap` may then be at most the number of setup casts less one. The verdict names the
  pressed reads. The entry asks 25 of them (0.75^25 = 0.075%).

## Consequences

- Absent key: unchanged scenario, model and verdict text. Test: `metric_delta_options/test_setup_count_max.py`.
  Docs: `docs/metric_delta_options/setup_count_max.md`.
- Entry `706434 one_sphere_pressed` (300 Shocks, at_cap 25): ok x2, 41 and 44 pressed reads (verdicts/te04); a run of
  170 casts read 23 and 19 and stayed `unmeasured` (verdicts/te03). Lot M decides which entry replaces `one_sphere`.
