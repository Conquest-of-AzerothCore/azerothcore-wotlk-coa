# ADR 1518 — A taken-hit proc can judge a reduced event chance

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-8-B1 / M-8-F1 item 1 (tool item T7); shared tool change under O-12
- **Extends:** ADR 0960 (`events_baseline_per_attempt`), ADR 1517 (`attempt_auras` on a `taken_hit` trigger)

## Context

- Bloodrider 704964 (claim 131): "Reduces the chance that you will lose your Path of Hellfire stacks from taking damage
  by $s1%". `$s1` is the aura's own percent token (Effect[0] BasePoints -26 + 1 = -25, aura 108), not a `$h` chance.
  Without the aura every qualifying strike casts Losing Momentum 805746; with it the cast happens unless
  `roll_chance_i(abs(Amount(704964)))` passes (`AscensionXorothContracts.cpp:665-668`, fix 80bc669cb9, ADR 0012).
- The fix changes gameplay and needs a measured regression with a control (M-8-B1). The `procs` judge read only a
  `$h` chance (or an `applied_by` percent token) as the event rate, and its baseline arm had to read no event.

## Considered options

1. Record the deterministic code read only: leaves the fix without a regression (rejected by M-8-B1).
2. A `metric_delta` over N strikes: has no trial count (rejected by M-8-B1).
3. An opt-in `procs` key: the token read by absolute value, the event rate its complement, and a baseline arm that
   must read one event per trial. Chosen.

## Decision

- `chance_reduction: true` on a `procs` entry with a `taken_hit` trigger and `baseline: true` reads `chance_token` as
  the aura's own percent token. The expected event rate is `100 - |value|` (75% for Bloodrider); sizing, parts and the
  Wilson judgement are those of any rate (the interval width of 25% and 75% is the same).
- The baseline arm (the strikes before the aura is learned) must read exactly one event per trial: an empty or
  uncounted arm leaves the rate `unmeasured`, another count alerts with the measured events per trial against 1.0.
  Its events and trials are subtracted from part 1, as for every baseline arm.
- `compare` reads the token again from the tooltip and applies the same complement before checking the generated
  chance.
- Refused with `applied_by`, `chance_modifiers`, `aura_stacks` events, a summon count or `events_per_proc` other
  than 1.

## Consequences

- Lot E5a can prove claim 131 with the lane F5 draft entry plus `chance_reduction: true`:
  6 parts, 3540 minimum trials at 75% with the band, 20 baseline strikes; a server that already keeps the stacks at
  25% without the aura passes that arm with probability 0.75^20 = 0.0032.
- Entries without the key generate and judge as before; no finished class sets it, so finished classes regenerate
  byte-identical (snapshot suites).
- Tests: `test_chance_reduction.py` (complement rate and baseline in the model, refusals, an ok verdict at 3000 of
  4000, mutants that ignore the reduction, invert it or keep stacks in the baseline alert, an empty arm is
  `unmeasured`).
