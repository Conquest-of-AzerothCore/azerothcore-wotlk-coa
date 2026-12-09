# ADR 1579 — `metric_delta` phase and after auras on a `bind_owned` creature

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m6, lane T4 items T4-a (claim 112) and T4-b (claim 145); shared tool change under
  O-12
- **Extends:** ADR 1576 (`bind_owned`), the `metric_delta` `phase_auras` / `after_auras` fields (ADR 1228)

## Context

- Claim 112: Turret Upgrade Z-15 524979 "increase critical strike chance of the turret by $573269s1%". The aura sits
  on the Sentry Turret only after a 30% roll on a turret damage event (`AscensionTinkerEvents.cpp:56-62`,
  `roll_chance_i` of 801811's ProcChance), which no spell-modifier fixture reaches. Its amount per stack is read as
  the turret's crit chance, so the aura has to be on the turret at a known stack count.
- Claim 145 (Graftbolts 808008 on ZIGGI, cap 3) needs stacks set on a pet before real applications.
- `phase_auras` and `after_auras` could hold an aura only on the caster, the dummy or the striker. The harness
  `set_aura` step already takes any scenario unit as `target`, including a creature bound by `bind_nearby`.

## Considered options

1. A harness metric or action for owned-creature auras: a C++ change (G-39 owner go), not needed.
2. A separate option listing auras for the bound creature: it would repeat the phase-aura timing.
3. Let `on` name the `bind_owned` creature (`owned_<name>`); `by` stays the caster, the dummy or the striker. Chosen.

## Decision

- `phase_aura` accepts an `on` matching the `bind_owned` id pattern. `bind_owned.check` refuses such an aura without
  a `bind_owned` of that id, and accepts a bound creature that only holds phase auras (not read).
- `bind_owned` binds the creature right before the first step that reads or targets it, or right before the before
  reading, whichever comes first, so a caster-side owned-creature read finds it in both phases.

## Consequences

- Claim 112 gets `524979 behaviour_metric_delta z15_crit`: the turret's crit chance against the dummy reads 5 without
  573269 and 10 with 573269 at 5 stacks (prove a3, two runs).
- Entries whose bound creature is their measured unit already reference it at or before the before reading, so the
  bind position is unchanged; entries without the option generate unchanged; finished classes regenerate
  byte-identical.
- Tests: `metric_delta_options/test_bind_owned.py`.
