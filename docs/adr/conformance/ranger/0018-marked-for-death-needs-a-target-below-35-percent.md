# 0018. Marked for Death needs a target below 35% health

- Status: accepted (fix note N31, mentor decision M-r13-3)
- Date: 2026-11-27

## Context

Marked for Death `806973` (server Spell.dbc): "While you have daggers equipped, direct critical strikes on enemies
below 35% health now have a chance to allow the use of abilities as if you were in Elude for $806974d." Its
`spell_proc` row (`rev_20260921_40_ranger_dead_procs.sql`, ProcFlags 69972, HitMask 2) describes a companion
`conditions` row in its comments, but no file ever inserted it. A forced critical Quick Shot at 60% health granted
`806974` (diag-02, 2 of 2 runs).

`Aura::GetProcEffectMask` checks `CONDITION_SOURCE_TYPE_SPELL_PROC` (24) with the actor and the action target as
condition targets 0 and 1. `CONDITION_HP_PCT` (38) compares the target's health percent with ConditionValue1 using
ConditionValue2; `COMP_TYPE_LOW` (2) is strictly less than.

## Options

- A `conditions` row in a new pending file: (24, 0, 806973, 0, 0, 38, 1, 35, 2), the Mineralization shape.
- An AuraScript `CheckProc` on `806973` in Ranger C++: more code for the same gate.
- Edit `rev_20260921_40`: it may already be applied on the slots. Rejected (M-r13-3).

## Decision

`rev_20261127_12_ranger_marked_for_death_health_gate.sql` deletes then inserts the row: `806973` procs only when the
struck enemy is strictly below 35% health.

## Consequences

- The proc reads the target's health after the triggering hit, so a critical hit that takes a target from 40% to
  30% grants it: the engine's order for every row of this type.
- Regression `apps/coa-gameplay-test/scenarios/ranger-marked-for-death-below-35-percent-health.json`: one forced
  critical Quick Shot at 60% health grants no `806974`, one at 30% grants it (run `20261127-220726`).
- The "daggers equipped" part stays a separate observation.
