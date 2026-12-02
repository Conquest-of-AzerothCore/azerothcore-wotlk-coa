# 1495. A pushback reduction can cast its reducer before every repeat

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-01
- Rulings: ADR 0543 (pushback_reduction), ADR 0546 (repeats)

## Context

Lifeblood 804963: "reducing your damage taken and pushback from casting spells by $s2%" (Venomancer claim 432.1).
Its aura lasts 10 s; the pushback kind casts the reducer once before the reduced casts, and ten repeats outlast it:
wave c5-B17 read 4.0% and 4.5% because the aura was gone after the first reduced casts.

## Decision

`pushback_reduction` takes `reducer_each: true`: the reducer is cast for real (cooldown reset) and `reducer_wait_ms`
waited before every reduced repeat instead of once. It needs a cast reducer (no `reducer_learn`) and at least two
repeats.

## Consequences

- Without the field the steps are unchanged; no finished class uses it, so classes 13, 14, 15, 19 (and 19 with
  `--stack`), 20, 21, 23, 25, 27, 30 and 31 regenerate byte-identically.
- Venomancer Lifeblood `pushback_game_time`: Mycosis, a Light of the Naaru strike, 20% expected.
- Tests: `kinds/test_pushback_reduction.py`.
