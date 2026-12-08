# ADR 1643 — `enemy_cast_before_trigger`: an enemy player cast in progress when the trigger lands

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Barbarian conformance cycle 2, tool lane TL-A item T3-3 (row 219); shared tool change under O-12
- **Extends:** the `metric_delta` options (`metric_delta_options/`), a new opt-in option

## Context

- Spirit of War 712467: "and increasing their spell pushback from casting by $s3%." Effect[2] is aura 149
  SPELL_AURA_REDUCE_PUSHBACK on enemies, BasePoints -21 + 1 = -20 (Spell.dbc).
- `Spell::Delayed` (`Spell.cpp`) pushes a cast back by 500 ms changed by the REDUCE_PUSHBACK total, at most by the cast
  time already spent, and only for a cast with SPELL_INTERRUPT_FLAG_PUSH_BACK. Creatures take no pushback
  (`Unit.cpp`, `victim->IsPlayer()`), so the claim needs an enemy player that is casting when it is struck.
- The harness read `cast_pushback_ms` (the enemy's cumulative pushback, from SMSG_SPELL_DELAYED) exists, but no option
  had the enemy start a cast at the caster just before the trigger. `enemy_casts_before` casts at the enemy itself,
  once, at the start of the phase.
- An exploratory probe (not counted): with a 300 ms lead both phases were clamped to the time spent; with an 800 ms
  lead into Frostbolt 116 (1300 ms) the pushback was 500 ms without the Spirit and 600 ms more with it.

## Options

1. An opt-in option `enemy_cast_before_trigger {"spell", "lead_ms"}`: the enemy learns the spell once and, right
   before each trigger cast, starts it at the caster, then the scenario waits `lead_ms`. Generation checks the spell's
   cast time and interrupt flags, so a lead the clamp would cut or a spell without pushback cannot be written.
2. Extend `enemy_casts_before` with a target and a per-trigger timing: it would change the meaning of an option whose
   finished users rely on one cast at the phase start.
3. Judge `cast_remaining_ms` before and after the strike: it also moves by the time elapsed between the reads, so the
   500 ms step is not read exactly.

## Decision

Option 1, `metric_delta_options/enemy_cast_before_trigger.py`. The entry reads `cast_pushback_ms` on the enemy with the
ordinary `metric_delta` gain (`setup_only_after` with the real cast of 712467 as the treatment condition); the module
gives `cast_pushback_ms` its `coverage.METRIC_EVIDENCE` row (event).

## Consequences

- `conformance.py generate` on the 17 class files (12-15, 17-21, 23, 25-31), before and after: every scenario file
  and manifest of the finished classes is byte-identical (`diff -r`); only entries that set the option use it.
- The game server's behaviour is unchanged: no C++ or SQL change; the steps are the existing `learn`,
  `reset_cooldown`, `cast` and `wait` harness steps and the existing `cast_pushback_ms` read.
- Unit tests: `metric_delta_options/test_enemy_cast_before_trigger.EnemyCastBeforeTriggerTests` (run by
  `test_kinds.py`, which also requires the test file). Documented in
  `docs/metric_delta_options/enemy_cast_before_trigger.md`.
