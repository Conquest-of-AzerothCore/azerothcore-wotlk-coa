# ADR 1672 — An offensive dispel gate can be renewed every N trials

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** Stormbringer lane T brief T-D item 2 (mentor M-13-1, claim 373); shared tool change under O-12
- **Extends:** ADR 1294 (`offensive_dispel_resist_rate`), ADR 1314 (`gate_auras`)

## Context

- Stormcloak 804833, claim 373 "has a $805161s2% chance to resist dispel effects" (805161 Effect[1] aura 235
  MOD_DISPEL_RESIST, 59 + 1 = 60; Dispel 1, DurationIndex 8 = 15 s). The kind sizes 9783 treatment trials for a 60%
  rate (residual 0.1%, `arm_trials`, lot C pass 4 arithmetic), and casts its gate once per arm, so a 15 s gate cannot
  cover an arm.
- Design 2 of lot C (Continuum Restoration 801271 on 99 stacks of Hardened Bark) judges each trial alone (sd 4.9 of
  100 rolls) and carries three unknowns; the mentor kept the existing kind.

## Considered options

1. One cast per arm (today): the gate ends inside the arm.
2. A cast per trial: doubles the steps and the scenario time of every kind entry.
3. An opt-in `gate_renew_every`: the gate is cast again every N trials and read present at each renewal. Chosen.

## Decision

- `gate_renew_every: N` (positive whole number, requires `gate_cast`). Before trial `N + 1`, `2N + 1`, ... of the
  control and treatment arms of every part, the arm casts the gate again with the steps of the first cast and reads
  the gate aura present; an absent or missing read leaves the arm `unmeasured`. The model carries the key only when set.

## Consequences

- Absent key: unchanged scenario, model and verdict. Runemaster and Starcaller regenerate byte-identical.
- Test: `kinds/test_offensive_dispel_resist_rate.py` `GateRenewalTests`.
  Doc: `docs/kinds/offensive_dispel_resist_rate.md`.
- No Stormbringer entry proves it yet: the 373 entry needs a control arm without the gate, and a gate equal to the
  entry's `spell` is refused (lot C pass 5 decides the shape).
