# 1552. Accelerated scenarios may run two hours of game time

- Status: proposed (provisional number, renumbered at merge); amends ADR 0139
- Date: 2026-12-04

## Context

ADR 0139 capped an accelerated scenario at one hour of game time (`run.MAX_SIMULATED_TIMEOUT_MS`,
`hits.MAX_ACCELERATED_SCENARIO_MS`, `MaximumTimeoutMs` in `CoAGameplayTest.cpp`). The four Guardian shield
Reinforcements (Spiked 653131, Weighted 653277, Jagged 653279, Magic 653280) state "Lasts 1 hour" (temporary item
enchantments). Their expiry pair reads the enchantment 3,590 s and 3,610 s after the cast, so the scenario needs more
than 3,610 s of game time plus the 60 s timeout margin: the one-hour cap leaves the four clauses at data evidence
(Guardian claims 149, 152, 156, 161).

The owner approved raising the accelerated cap to two hours, in the test harness only, with the real-clock cap
unchanged and every finished class regenerating byte-identical (owner, 2026-12-04).

## Considered options

1. Read the remaining duration of the enchantment shortly after the cast. Rejected: it proves the data, not the end.
2. Raise the real-clock cap too. Rejected for the reason of ADR 0139: a real-pace run would take its game time in real
   time.
3. Raise only the accelerated cap from one hour to two hours, in the same three places. Chosen.

## Decision

- `run.MAX_SIMULATED_TIMEOUT_MS` is two hours under either schema; `MAX_TIMEOUT_MS` (the real-pace cap) is unchanged.
- The worldserver test harness admits a queued accelerated case up to two hours (`MaximumTimeoutMs(schema, true)`);
  single mode and real pace keep the real cap.
- `hits.MAX_ACCELERATED_SCENARIO_MS` follows the runner, so the conformance tool may build an accelerated scenario up
  to two hours. Its 10-minute part budget (`PART_BUDGET_MS`) is unchanged.
- Validation, catalog rules and hang rules stay as ADR 0139 states them.

## Consequences

- No game server code changes: the cap lives in the gameplay test harness, loaded only for test cases.
- The cap only bounds a scenario's `timeout_ms`: no generator sizes trials or parts from it, so every finished class
  regenerates byte-identical.
- A hung case that asks for two hours can hold a lane up to three times that long before the runner gives up, as
  ADR 0139 states for its own cap.
- Tests: `test_runner.RunnerTests.test_simulated_clock_allows_two_hours_of_game_time_and_the_real_clock_keeps_its_cap`
  (replaces ADR 0139's one-hour test), `test_expiry.HourEndAcceleratedCapTest`.
