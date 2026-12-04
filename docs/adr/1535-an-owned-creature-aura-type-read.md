# 1535. An owned creature aura type read

- Status: accepted
- Date: 2026-12-04

## Context

Witch Doctor wards are fear immune through `IMMUNITY_STATE` for `SPELL_AURA_MOD_FEAR` (#14724). Immunity applies per
effect: Fear 5782 still creates its aura on an immune ward because effect 1 (`SPELL_AURA_MOD_INCREASE_SPEED`) is not
blocked, so `owned_creature_aura_max_duration_ms` reads the same 10000 with or without the immunity. No metric could
tell whether the fear effect itself is active on an owned creature.

## Decision

- The harness metric `owned_creature_aura_type_count` reads how many active aura effects of `aura_type` the caster's
  present owned creature of `entry` holds (`GetAuraEffectsByType`). It is a read only (G-39): it changes no state.
- It has no `METRIC_EVIDENCE` class; no conformance expectation consumes it yet.

## Consequences

- A scenario can prove an effect-level immunity on a minion even when the spell's other effects still apply.
