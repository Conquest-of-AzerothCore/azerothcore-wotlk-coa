# 1417. A metric delta can set the dummy's react state

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 5 (claim 139, mentor M-r9-4); shared tool change under O-12
- Extends: ADR 0582 (`metric_delta` option modules)

## Context

Claim 139 needs a hostile target that can hold a threat list: the taunt effect returns early for a unit without one
or with an empty list (`Spell::EffectTaunt`, SpellEffects.cpp:4431-4445). The harness applies a creature fixture's
`reaction` with `SetReactState` (CoAGameplayTest.cpp:3893-3895) and `run.py` validates it (0-2), but `metric_delta`
always builds the dummy from `hits.creature_fixture`, which sets no `reaction`, so the dummy stays passive.

## Options

- Change the dummy's default react state: moves every finished scenario.
- An opt-in option that sets the dummy's `reaction`.

## Decision

`metric_delta` takes `target_reaction` (1 defensive or 2 aggressive) and writes it on the dummy's fixture, with a
contract sentence and a model field. Refused without a dummy in the scenario. Nothing is judged differently.

## Consequences

- Tests `metric_delta_options/test_target_reaction.py`: both values on the dummy, unchanged scenario without the
  option, refusals.
- Finished-class entries do not set the field; their scenarios and digests do not move.
- Documented in `apps/coa-gameplay-test/conformance/docs/metric_delta_options/target_reaction.md`.
- Not runtime-confirmed: whether an aggressive stationary dummy beyond the stealthed caster's aggro range and a lure
  inside it give claim 139 its threat list is for the lot's prove run.
