# 1492. A monotone series can lengthen the setup wait

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01
- Rulings: ADR 0712 (monotone), mentor ruling D-165 (direction-only claims)

## Context

Barbed Stinger 803196: "Recasting this ability on the same target will rip the stinger out, ... dealing Nature
damage, scaling based on how long the stinger was left in them" (Venomancer claim 391.1). The tooltip states no
figure, so the claim is a direction (D-165), and the rip damage grows with the embed time (wave c5-B7 measured 112,
219 and 418 at 1.7, 4 and 9 s). `monotone` repeats the treatment phase at rising power levels only; no kind judged a
reading that must rise with a time.

## Decision

`monotone` takes `{"waits": [ms, ...], "cumulative": bool}` in place of `levels`, on an entry with exactly one setup
cast and a positive `setup_wait_ms` (no `phase_power`, the default gate timing, no expiry read). After the after
reading the treatment phase (from the expiry wait to the after reading) is repeated once per wait with the wait after
the setup cast set to that wait; the readings at the control, at `setup_wait_ms` and at each wait must rise strictly,
as for levels. The expiry wait of either metric_delta path (`let the first effect fully expire`, `let the first
phase fully expire`) starts the repeated block.

## Consequences

- An entry with `levels` generates and judges exactly as before; no finished class uses `waits`, so classes 13, 14,
  15, 19 (and 19 with `--stack`), 20, 21, 23, 25, 27, 30 and 31 regenerate byte-identically.
- Venomancer `rip_scaling`: 803208 damage after 1600, 4000 and 7000 ms, crits and resists removed by phase auras.
- Tests: `metric_delta_options/test_monotone.py`.
