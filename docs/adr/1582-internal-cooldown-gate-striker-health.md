# ADR 1582 — Caster health before each striker attempt of an internal cooldown gate

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m6, lane T4 item T4-c (claim 231); shared tool change under O-12
- **Extends:** the `internal_cooldown_gate` kind (`trigger_actor: "striker"`, Templar Sacred Defense 705306) and
  ADR 1381 (`closed_gap_ms`)

## Context

- Claim 231: Backup Fuel 705810 "Can occur only once every 3 min." The Check case fires when the caster falls below
  35% health from above it, through `Chance(player,705810,180000)` (`AscensionTinkerEvents.cpp:108-111`,
  `AscensionTinker.cpp:210-218`); the Proc case casts 570189 on the caster (`AscensionTinkerEvents.cpp:189`).
- Each attempt must start above 35% health. The striker path of `internal_cooldown_gate` ignored
  `caster_health_pct`; only the caster-cast path set it before each attempt.
- A scenario waits 180500 ms of game time, above the 90000 ms default timeout, so the scenario must carry its own.

## Considered options

1. The designs-m6 sketch: `after_trigger_strike` with a second strike, a health reset and a Rocket Boots recast in the
   same phase. It proves only that the refresh does not repeat at once, not that it returns after 3 min.
2. `internal_cooldown_gate` with a striker and the caster health set before each strike: proves both edges with the
   existing judge. Chosen.

## Decision

- `trigger_actor: "striker"` sets the caster to `caster_health_pct` of 10000 health before every strike; it refuses
  `restore_charges`, `force_crit`, `forced_roll` and `dummy_distance`.
- An `internal_cooldown_gate` scenario whose waits plus the 60000 ms margin exceed 90000 ms gets
  `timeout_ms = waits + 60000`.

## Consequences

- Claim 231 gets `705810 behaviour_internal_cooldown_gate` (36% health, striker 32247, `closed_gap_ms` 171000).
- Entries without these values generate unchanged; finished classes regenerate byte-identical.
- Tests: `test_behaviours.py` (`IcdGateScenarioTests`).
