# ADR 1636 — `swing_cast` on `metric_delta` swing phases

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Barbarian conformance cycle 1, lane T-3 item 1 (mentor batch M-3, M-3-6); shared tool change
  under O-12
- **Extends:** `hit_ratio` `swing_cast` (ADR 1634), `metric_delta` option modules (ADR 0582), `void_on_cast_failure`

## Context

- ADR 1634 reads a queued next-swing spell (Brutal Swing 501001, Attributes 0x4) on `hit_ratio` swing arms and left the
  `metric_delta` `attack_swings` form for a second pass. Two Barbarian claims need that form: Rancor 704876 ("triggers
  $s1 extra auto attacks ... for each target hit", claim 120) counts the melee attacks a Brutal Swing adds, and
  Relentless 300505 ("Critical strikes with ... Brutal Swing now refund 10 Energy", claim 7) reads Energy across one
  Brutal Swing.
- An `attack_swings` phase is one `attack`, a wait of `attack_swings` swing intervals and `stop_attack`; nothing is cast
  before a swing, and with a queued swing the next natural swing would fall inside a full interval.
- Server path: the queued spell is cast from `Unit::AttackerStateUpdate` in place of the swing, and the swing timer is
  reset after it (`PlayerUpdates.cpp`); `Unit::HandleProcExtraAttackFor` runs `AttackerStateUpdate(victim, BASE_ATTACK,
  true)`, which does not reset the timer (`Unit.cpp:3361-3368`).

## Options

1. An option module `swing_cast` with a new named point `swing_steps` that replaces the phase's attack with one block
   per swing: cast, attack for half the swing interval, stop, wait out the interval; a per-phase hit guard voids the
   trial.
2. A `MetricDeltaSpec` field handled inline in `metric_delta_scenario`: more code in the shared builder, and the judge
   would need a verdict hook the spec fields lack.
3. Keep the single attack and add a cast before it: one swing only, and the window would still cover the next natural
   swing.

## Decision

Option 1 (`metric_delta_options/swing_cast.py`, named point `swing_steps` in `metric_delta_options/__init__.py`, one
call in the `attack_swings` branch). The window is half the class file's swing interval: the queued strike lands at
the start of the attack and resets the timer, so no natural swing falls in it. The spell's `spell_damage_count` on the
dummy is read after each phase's last swing; a phase without exactly one hit per swing, or a missing read, is
unmeasured. Required: `attack_swings`, the spell in `learn`, `void_on_cast_failure`, the 0x4 attribute; refused with a
peaceful gate cast. Absent, nothing changes.

## Consequences

- `conformance.py generate` on the 17 class files (12-15, 17-21, 23, 25-31), before and after, without the new
  entries: every scenario file and manifest is byte-identical (`diff -r`).
- Barbarian proof (prove, two runs, both ok): Rancor `extra_attacks` reads 0 then 2 main-hand melee attacks;
  Relentless `brutal_swing_crit_refund` 5 then 15 Energy with one forced-critical Brutal Swing per phase (the DBC
  donor 560915 is never cast), `brutal_swing_no_crit` 5 and 5 with no critical hit.
- Unit tests: `metric_delta_options/test_swing_cast.py` (run by `test_kinds.py`).
- Not covered: `swing_cast` on `fixed_count` with a layout (claim 15) and hit scenarios of a queued swing (claim 16).
