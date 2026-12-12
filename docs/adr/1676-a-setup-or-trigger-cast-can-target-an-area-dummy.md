# ADR 1676 — A setup or trigger cast can target an area dummy

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer lane T brief T-D item 6 (mentor M-13-2, claim 234); shared tool change under O-12
- **Extends:** ADR 0995 (`area_dummies`), ADR 1256 (`setup_cast_targets`)

## Context

- Spheres of Power 706434, claim 234 "Power Sphere will redirect its movement towards enemies you cast Stormflow on":
  the proof needs a second enemy as the Stormflow target while the sphere flies to the first, then the hits of 706433
  read per enemy. `area_dummies` creates the second creature, but setup casts keep the dummy as their target, the
  trigger target is the dummy or a scenario unit, and the harness `cast` step already takes any creature id.

## Considered options

1. Harness change: none needed, the `cast` step resolves any creature id.
2. Allow area ids in `setup_cast_targets` and add a trigger option. Chosen.

## Decision

- `setup_cast_targets` accepts `area1`, `area2`, ... when the entry's `area_dummies` creates them (refused otherwise).
- `trigger_at_area: "areaN"` aims the trigger cast at that creature, with the same condition. The contract of
  `area_dummies` stops saying "setup casts never target them" when a setup cast does.

## Consequences

- Absent keys: unchanged scenario, model and contract. Runemaster and Starcaller regenerate byte-identical.
- Test: `metric_delta_options/test_area_dummy_casts.py`. Docs: `docs/metric_delta_options/setup_cast_targets.md`,
  `trigger_at_area.md`, `area_dummies.md`.
- No gameplay proof: no entry exists for claim 234 (lot M pass 6 writes it); the unit test is the only proof here.
