# 1370. crit_rate: the observed spell's TargetAuraState precondition

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-28
- Extends: [ADR 1363](1363-counter-transform-target-health-precondition.md) (the same precondition for
  `counter_transform`)

## Context

Ranger Instinctual Combatant 707319 "guarantees your next 3 Skullpiercers or Assaults within $520572d to critically
strike" (claim 243). The Skullpiercer half is proven with `crit_rate`; the Assault half was refused: Assault 503103 has
TargetAuraState 2 (`AURA_STATE_HEALTHLESS_20_PERCENT`, Spell.dbc set 4e4ed9ba), and `crit_rate` brings the dummy to
no target state, so every Assault read 111 `SPELL_FAILED_TARGET_AURASTATE` (Ranger t11a prove-05 and prove-06). The
held entry also named `target_auras` (a bleed fixture), which `crit_rate` accepted and silently ignored.

## Decision

- The first `crit_rate` arm whose observed spell has a TargetAuraState gets `values.required_target_health_steps` once
  at its start, before its first read and cast (`set_health_pct` 15 and a 1000 ms wait for state 2), and the fixture
  is not set again: the harness refuses a `set_health_pct` that would raise health ("set_health_pct cannot raise
  health"), which the first in-game pair read at the treatment arm's start when each arm set it. Arms whose observed
  spells need different fixtures are refused. DBC-decided, no field. The contract names the state and the arm.
- `crit_rate` refuses `target_auras` instead of ignoring them.

## Consequences

- No existing `crit_rate` entry observes a spell with a TargetAuraState or names `target_auras` (every class
  file's `crit_rate` entries checked against the DBC), so every scenario regenerates byte-identical and the finished
  classes match their digests (`snapshots.py check`).
- Tests: `test_crit_rate_target_state.py` (one health step before the first arm's casts, the refusal of different
  fixtures, none for a spell without a state, the target_auras refusal, the judged run ok, a lost guarantee alerting,
  refused casts not judged).
