# ADR 1580 — `metric_delta` `aura_timeline`: stack cap and expiry judged from the recorded timeline

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m6, lane T4 item T4-a (claims 113, 114); shared tool change under O-12
- **Extends:** the `metric_delta` kind (option registry, ADR 0880); uses the encounter timeline (ADR 1236 reads)

## Context

- Claims 113 and 114: 573269 on the Sentry Turret "stacking $573269u times, for $573269d". Every application comes
  from a 30% roll on a turret damage event (`AscensionTinkerEvents.cpp:56-62`), so neither the moment of an
  application nor a further application at the cap can be forced (lane T3 gap).
- The designs-m6 sketch (max `aura_stacks` over 25 s of plain turret hits) does not hold: with one Sentry Shot every
  2000 ms and an 8000 ms duration, the chance that the stacks never reach 5 in 30 s of hits is about 0.5, and the
  chance of no natural expiry in 80 s about 0.08.
- The harness encounter timeline records every `aura_applied` (new aura, added stack and refresh: `Unit.cpp:5575-5576`
  calls `OnAuraApply` after `ModStackAmount`) with its stack count, and every `aura_removed` with its remove mode, on
  any unit of the instance, named by its scenario id (a bound creature included), and writes them to `result.json`;
  `compare` already loads them into the run.

## Considered options

1. Poll `aura_stacks` and `aura_duration_ms` every few hundred ms: a stack held at the cap between two polls, and an
  expiry between polls, are only bracketed; many steps.
2. A harness max-stacks metric or a forced roll: C++ (G-39).
3. Judge the recorded timeline in the option's verdict: exact stack counts, refreshes at the cap and expiry stamps in
  game time, with no new harness read. Chosen.

## Decision

- `aura_timeline` `{aura, holder, judge, cap | window, stop_aura?, source}` opens the timeline on the dummy entry at
  the start of the after phase (after its phase auras). `cap`: stacks at most N, N reached and a further application
  at N; `expiry`: each removal by expiry `low..high` ms after the last application before it. A missing event is
  `unmeasured`; `stop_aura` (expiry only) is set on the holder right after the after phase's trigger.

## Consequences

- Claim 113: `z15_cap` (Molten Grenade Turret 706692 set on the turret: a hit and three ticks per shot, 96 rolls in
  40 s; residual 8.7e-6 per run). Claim 114: `z15_lasts` (Pacified 7056 stops the turret after 60 s of shots;
  expiries read 7975..7984 ms after the last application, window 7600..8400 ms; residual 2.3e-5 per run).
- One timeline per scenario: refused with `game_time` or `apply_stamp`; the scenario runs exclusive in a batch.
- Entries without the option generate unchanged; finished classes regenerate byte-identical.
- Tests: `metric_delta_options/test_aura_timeline.py`.
