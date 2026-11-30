# 1376. An act-anchored expiry pair that 5% cannot bracket is judged at 10%

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-28
- Extends: [ADR 0143](0143-a-short-expiry-pair-is-timed-from-an-instant-cast.md) (a short expiry pair is timed from an instant cast)

## Context

Ranger Throatpunch 500617 (claim 34) locks the interrupted school for `$d`, 2000 ms. The lockout lands inside its cast
step, so the arm is timed from the cast (ADR 0143), but `expiry.act_margins_of(2000)` is `NotModelled` at the 5% shift
(100 ms): the after reading would have to be 100 - 4 x 25 ms = 0 ms past the end. An end timed from a poll at 10% was
also refused (it falls one millisecond short, ranger ly report). Mentor ruling M-r21-8 (derived from D-200, which
accepts "10% off excluded" for periods and durations): an expiry that 5% cannot bracket at 25 ms steps may be judged
at 10%, stated, and only there.

## Decision

- `act_margins_of(expected_ms, share)` takes the shift share (default 5%, so every existing call is unchanged);
  `act_anchored_arm` passes it to the arm (`shift_share`, so the model's `shift_ms` is the 10% one).
- `expiry.act_anchored_arm_widening` tries 5% and, only when that raises `NotModelled` and the entry sets the opt-in
  `ten_percent_shift: true`, retries once at 10%; when 10% also cannot be bracketed it raises the 5% refusal, so a
  still-unmodelled claim keeps its text. Only `school_lockout` reads the option (the single-arm `cast_applies_aura`
  fallback is unchanged); a value that is not a boolean is refused.
- An arm judged at 10% says so in its contract (`expiry.widened_shift_text`): "an end N ms off fails and one 5% off is
  not excluded". A 2000 ms end is read 174 ms before and 26 ms after it, with a shift of 200 ms.

## Consequences

- The option is opt-in because widening by default regenerated a finished class: Witch Hunter's 680323 expiry,
  `unmodelled` today, became a scenario (tool14, first generation). With the option no class file changes, and an arm
  that fitted at 5% keeps its margins, shift and contract even when the option is set. The generation of the finished
  classes 13, 14, 15, 19 (and 19 with `--stack`), 23, 25 and 27 is byte-identical before and after (`diff -rq`).
- A conformant server reads `ok` and an end 10% off alerts, as the 5% arms. The verdict does not exclude an end 5%
  off, which the contract says.
- Tests: `test_expiry.py` (`act_margins_of` with and without the share, the Throatpunch scenario and its contract, `ok`
  at the stated end and at 5% off, `alert` at 10% off, the unchanged 3000 ms contract and the opt-in on a 3000 ms end,
  a 2000 ms end unmodelled without the option, a non-boolean option refused, a 1000 ms end still refused with it).
- Ranger tool14 prove-01 (`500617` with a temporary entry, two runs, no flip): `500617 behaviour_expiry lockout` `ok` in
  both runs, `school_prohibited` read 1 between 1826 and 1876 ms after the effect began and 0 between 2026 and 2126 ms,
  so an end at or before 1826 ms or after 2126 ms is excluded (stated 2000 ms; an end 5% off is not excluded). The
  scenario regenerated with the opt-in is byte-identical to the one that ran.
- The author adds `ten_percent_shift: true` to the Throatpunch entry (`flow/tool14/entries-throatpunch-lockout.json`).
