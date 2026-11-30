# 1409. A metric delta can have an ally of the class cast before its trigger

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 3 item 2 (G-39 note g39-143, claim 143); shared tool change under O-12
- Extends: ADR 0582 (`metric_delta` option modules)

## Context

Gravesite 572213: "Casting Endbringer now marks the ground beneath you as your Gravesite ... This effect is still
active while in another Reaper's Gravesite." A second player of the caster's class is an existing fixture and every
player actor can `learn` and `cast`, but every setup cast of `metric_delta` is the caster's, and `ally_arm`'s
`ally_casts` are casts of the caster at the ally. No C++ change is needed.

## Options

- Extend `ally_arm` (a 1186-line module with its own arms and judge additions).
- A small opt-in `ally_setup_casts`: a grouped ally of the class casts stated spells at itself in the after phase.

## Decision

`metric_delta` takes `ally_setup_casts` (`{"spells": [...], "learn"?: [...], "settle_ms"?: 2000}`). The scenario adds
a grouped ally player of the caster's class at the shared spawn that learns `learn` and the spells. In the after phase
only, before the trigger, it resets each spell's cooldown, has its power cost paid by a fixture, casts it at itself,
waits `settle_ms` and asserts its own `spell_go_count` of that spell. Refused with `attack_swings`, `ally_arm` or
`ally_player`. The readings and the judge are unchanged.

## Consequences

- Tests (`metric_delta_options/test_ally_setup_casts.py`, `AllySetupCastsTests`): the ally, its group and learns, one
  ally cast after the before reading and before the trigger with its SPELL_GO assert, no ally without the field,
  malformed values refused.
- Finished-class entries do not set the field; their generation and snapshot digests do not move.
- Not runtime-confirmed: no exploratory run (no build); which spell carries "the effect" is the entry's question.
- Documented in `apps/coa-gameplay-test/conformance/docs/metric_delta_options/ally_setup_casts.md`.
