# 1430. A pushback reduction can recast its reducer before every repeat

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01
- Rulings: ADR 0543 (pushback reduction), ADR 0546 (repeats), guide 9.7

## Context

Lifeblood 804963: "reducing your damage taken and pushback from casting spells by $s2%" for 10 s. Wave c5-B17 read
4.0% / 4.5% with 10 repeats after one Lifeblood cast: the aura was gone after the first reduced cast, so the reading
measured the aura window, not the reduction.

## Decision

Opt-in `reducer_each_repeat: true` (repeats of 2 or more, a cast reducer): the reducer is cast for real (cooldown and
power reset) `reducer_wait_ms` before every reduced repeat.

## Consequences

- An entry without the key generates byte-identically; finished classes do not move.
- Venomancer Lifeblood `pushback_game_time`.
- Tests: `kinds/test_pushback_reduction.py`.
