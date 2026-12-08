# ADR 1642 — `regen_tick_ratio`: a health regeneration percent judged on one regeneration tick

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Barbarian conformance cycle 2, tool lane TL-A item T4 (row 334); shared tool change under O-12
- **Extends:** the behaviour kinds (`kinds/`), a new opt-in kind

## Context

- Ramhorn Rage 805804: "increasing their health regeneration by $805843s3%". Each 805804 aura applied to a party
  member adds 805843 (`AscensionBarbarianCompletion.cpp:395`), whose Effect[2] is aura 88
  SPELL_AURA_MOD_HEALTH_REGEN_PERCENT, BasePoints 99 (+100%).
- No kind judged a regeneration rate: there is no health regeneration read, and an absolute health read needs the
  regeneration basis, which no entry reads. The 805804 aura also heals through 805805 every 1.5 s, so a window of
  health gained after a real cast mixes two heals.
- `Player::RegenerateHealth` adds one truncated amount every 2000 ms (`Player::RegenerateAll`), and multiplies only its
  spirit part by the aura 88 total (`Player.cpp:2178`). An exploratory probe (not counted) read ticks of 13 without
  805843 and 27 with it.

## Options

1. A kind that reads the health faster than the regeneration timer in three arms (without, with, without the aura),
   takes each rise as one tick, and judges the treatment tick against the control tick times the stated ratio, with
   the truncation as the only band.
2. A `metric_delta` ratio of health gained over a long window: a window holds a whole number of ticks that depends on
   the timer's phase, so the ratio moves by a tick's share.
3. A real cast of 805804 with the gain of 805805 subtracted: no subtracting option exists, and the read would still
   carry the phase error of option 2.

## Decision

Option 1, `kinds/regen_tick_ratio.py`. The aura is set by the harness on the caster in the treatment arm; whether
805804 gives it to a grouped ally is a separate `metric_delta` aura read (`ally_regen_aura`). A control tick `C`
stands for an amount in `[C, C + 1)`, so the treatment tick must lie in `[floor(r x C), ceil(r x (C + 1)) - 1]`.
Fewer than three ticks, ticks of several sizes, a fall or a control tick that moves between the control arms is
`unmeasured`. The aura must carry aura 88; `read_ms` must be below 2000 ms and the window must hold four ticks.

## Consequences

- `conformance.py generate` on the 17 class files (12-15, 17-21, 23, 25-31), before and after: every scenario file
  and manifest of the finished classes is byte-identical (`diff -r`); only entries of the new kind use it.
- The game server's behaviour is unchanged: no C++ or SQL change; the reads are the existing `health`, `set_health`
  and `set_aura` harness steps.
- Unit tests: `kinds/test_regen_tick_ratio.RegenTickRatioTests` (run by `test_kinds.py`, which also requires the test
  file). Documented in `docs/kinds/regen_tick_ratio.md`.
