# 1407. A metric delta can set auras right after its trigger

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 3 item 2 (G-39 note g39-204, claim 204); shared tool change under O-12
- Extends: ADR 1391 (`after_setup_auras`)

## Context

Ghost (claim 204): "Enter an enhanced stealth mode that does not break on damage dealt or taken." Talent 705426 makes
the Sinister Litany cast grant 705427 (aura 16 stealth, AuraInterruptFlags 0). Damage taken has a route
(`after_trigger_strike`); damage dealt needs the caster's damage after the stealth exists without a cast of the
caster, which `phase_auras` (set before the trigger) and `after_setup_auras` (after a setup cast) do not give. The
harness `set_aura` with a `caster` adds the aura as that unit's, so the caster's periodic damage aura on the dummy deals
the caster's damage with no cast step. No C++ change is needed.

## Options

- Cast a damage spell after the trigger (`after_trigger_casts`): a cast is the state change under test for a stealth.
- Opt-in `after_trigger_auras`, `[spell, stacks, on, by]` set right after each trigger cast.

## Decision

`metric_delta` takes `after_trigger_auras` (non-empty `[spell, stacks from 0, on, by]`, `on` and `by` caster or dummy,
one spell per unit). Right after the trigger cast of every phase that casts it, before the wait, each is set with the
`phase_auras` step; an aura on or by the dummy adds the dummy fixture when the scenario has none. Refused with
`attack_swings`. The readings and the judge are unchanged.

## Consequences

- Tests (`metric_delta_options/test_after_trigger_auras.py`, `AfterTriggerAurasTests`): the aura right after both
  trigger casts, the dummy added, unchanged steps without the field, malformed lists refused.
- Finished-class entries do not set the field; their generation and snapshot digests do not move.
- Not runtime-confirmed: no exploratory run (the tool worktree has no build).
- Documented in `apps/coa-gameplay-test/conformance/docs/metric_delta_options/after_trigger_auras.md`.
