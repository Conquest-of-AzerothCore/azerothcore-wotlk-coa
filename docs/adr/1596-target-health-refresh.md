# ADR 1596 — Refresh the dummy's health during a long reading

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m7, lane T5 item T5-j (claim 437); shared tool change under O-12
- **Extends:** ADR 0993 (`relocate_during_wait`, the same named point `after_trigger_steps`)

## Context

- Claim 437: Control Mechanical 807846 "forcing them to do your bidding for up to $d (8 sec vs players)."
  DurationIndex 5 = 300000 ms. Effect[2] aura 89 PERIODIC_DAMAGE_PERCENT takes 2% of the target's maximum health every
  3000 ms, so the charmed dummy dies at about 150 s and no reading near 5 min exists (lot L-RB gaps: "Creature
  disappeared: dummy").
- The harness `set_health_pct` only lowers health (`CoAGameplayTest.cpp`, "set_health_pct cannot raise health"); the
  harness `set_health` on a creature actor sets any health up to its maximum (`CoAGameplayTest.cpp:8888-8894`).

## Considered options

1. A periodic-damage immunity aura on the dummy after the charm lands: it changes the subject spell's own effects.
2. A `lasts` read at the dummy's death time: the death ends the charm, so it says nothing about $d.
3. A new option that sets the dummy back to a percent of its fixture maximum at fixed intervals after the trigger cast.
   Chosen: a precondition fixture that leaves the charm and its ticks untouched.

## Decision

- `target_health_refresh {"every_ms", "count", "pct"}` adds, after each trigger cast, `count` pairs of a wait of
  `every_ms` and a harness `set_health` of the dummy to `pct`% of `DUMMY_HEALTH`; the reading follows by `wait_ms`. The
  trigger must target the dummy, without attack swings. No C++ change.

## Consequences

- Claim 437 (creatures) gets `807846 behaviour_metric_delta control_lasts`: 0 uncast, the charm held inside game time
  [273000, 300000] ms after the cast and gone inside [306000, 333000] ms; prove j1, ok in both runs.
- The "8 sec vs players" half is not built: see the lane T5 report (the only Mechanical player form is the mounted
  Mechsuit, and a mounted target refuses MOD_CHARM).
- Entries without the option generate unchanged; finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_target_health_refresh.py`.
