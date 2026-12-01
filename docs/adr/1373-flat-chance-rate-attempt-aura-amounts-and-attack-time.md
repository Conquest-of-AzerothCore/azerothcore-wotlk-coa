# 1373. flat_chance_rate: attempt aura amounts and an attack time read

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-28
- Extends: [ADR 1048](1048-a-combat-rating-bonus-is-read-and-a-flat-chance-rate-can-carry-player-ratings.md) (the fixture-read pattern of
  `rating_bonus`)

## Context

Ranger Rapid Strikes (claim 108) procs at 25% "once per sec". Its second design sweeps the Auto Shot period across
the 1 s gate: below 1 s the gated rate is predicted at 20%, above it 25% (Ranger pr1 report, design 2). The period
needs a stated haste on every attempt. `flat_chance_rate` sets `attempt_auras` with stacks only, and its
`player_ratings` carry no haste, while the harness `set_aura` already takes an `effect` and an `amount`
(`CoAGameplayTest.cpp`, `AuraEffect::ChangeAmount`). Nothing read the resulting period.

## Decision

- An `attempt_auras` item may add `effect` (0 to 2) and `amount` (a whole number), together; the per-attempt
  `set_aura` step then carries them. Unknown keys, one without the other, or an effect above 2 are refused. Without
  them the step and the fixture text are unchanged.
- Opt-in `attack_time: {hand, expected_ms, tolerance_ms}` reads the caster's `attack_time_ms` of that hand on every
  stream at the end of the treatment arm, after its last trigger. A part whose read is missing or off the stated
  period by more than the tolerance is `unmeasured`, as a `rating_bonus` off its statement; a held period is named in
  the explanation. It changes no status otherwise.

## Consequences

- Ranger tool13 prove-04 (Rapid Strikes 560341, Hasty 94757 Effect[1] ranged haste set to 153 per attempt, 12 parts x 4
  streams, two runs): the attack time held at 949 ms within 15 in every part, and the Auto Shot proc rate read
  0.2034 [0.1974, 0.2094] and 0.2047 [0.1998, 0.2096] against the gated 20% (25% excluded); the unhasted entry read
  0.2510 and 0.2470 against 25%. Rapid Fire 3045 was not used: its 15 s aura is not refreshed by `set_aura`
  (`Aura::SetStackAmount`, `SpellAuras.cpp:960-984`), so an attempt could fall in an unhasted gap.
- Every existing `attempt_auras` item uses only `spell`, `stacks` and `source` (all class files checked), and no entry
  names `attack_time`, so every finished class regenerates byte-identical (generation before and after, `diff -rq`,
  tool13 notes).
- Tests: `kinds/test_flat_chance_rate.py` `FlatChanceAttemptHasteTests` (the amount set before every trigger and
  absent from other auras, an entry without the fields unchanged, the period read on every stream after the treatment
  arm, a held period judged and an off or missing one unmeasured, a mutant stated at the unhasted period, refused
  inputs).
