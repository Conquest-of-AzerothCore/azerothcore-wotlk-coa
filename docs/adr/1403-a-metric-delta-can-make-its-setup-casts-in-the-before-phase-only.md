# 1403. A metric delta can make its setup casts in the before phase only

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, mentor ruling M-r5-9 (a) (Reaper lot B claim 309); shared tool change under O-12
- Extends: ADR 0582 (`metric_delta` option modules) and the `setup_in_before` field

## Context

Deathstalker 804054: "Dealing damage will break the effect." (claim 309; it needs Underwalk 800797's form 30 and grants
807775). Lot B prove-13 cast Underwalk and Deathstalker in both phases (`setup_in_before`); the after phase's Underwalk
was refused (reason 1, the before phase put the caster in combat), so the after reading only showed the before phase's
807775 surviving a Murder 504622 hit, and the verdict was void. No option made the setup casts in the before phase only.

## Options

- A single-phase kind for "an action breaks a state".
- A `metric_delta` option that keeps the setup casts in the before phase only, the judge unchanged.

## Decision

`metric_delta` takes `setup_only_before: true`, valid only with `setup_in_before`. The after phase's `cast_steps` then
omits the setup casts, and the trigger is cast on the state the before phase left; the contract says so. It is refused
with `after_setup_reads`, `after_setup_stacks` or `after_setup_auras`, which read the after phase's setup casts.

## Consequences

- Tests (`metric_delta_options/test_setup_only_before.py`, `SetupOnlyBeforeTests`): Underwalk and Deathstalker cast
  once, before the before reading, and Murder after it; without the option both setup casts repeat; the option refused
  without `setup_in_before` or with an after-phase setup read.
- Finished-class entries do not set the field; their generation and snapshot digests do not move.
- The before phase's state must outlast `expire_ms` and the after phase's steps (807775: 15000 ms, entry 500 ms).
- Documented in `apps/coa-gameplay-test/conformance/docs/metric_delta_options/setup_only_before.md`.
