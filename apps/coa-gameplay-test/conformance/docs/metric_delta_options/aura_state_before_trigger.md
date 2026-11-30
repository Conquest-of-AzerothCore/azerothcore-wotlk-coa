# Aura state before the trigger (`metric_delta` `aura_state_before_trigger`, ADR 1414, provisional)

`aura_state_before_trigger` is `{"unit": "caster" | "dummy", "state": AuraStateType 1-32, "expected": 0 | 1, "wait_ms":
100-5000}` or absent. Immediately before the trigger cast of every phase that casts it (the phases of
`before_trigger_reads`), after that phase's fixture steps (phase auras, power, setup casts, `target_health_pct`), the
scenario waits `wait_ms` and reads the harness metric `has_aura_state` (`Unit::HasAuraState`) of the named unit. A read
off `expected`, or a missing read, makes the verdict unmeasured: a precondition check, never the judged value. The
option is refused with `attack_swings` (no trigger cast to place it before). Absent, the scenario is unchanged.

Named points: `check`, `fixtures` (steps and contract sentence), `model`, `verdict`.

Why the wait: `set_health_pct` changes health at once, but the health aura states (`AURA_STATE_HEALTHLESS_20_PERCENT` 2,
`AURA_STATE_HEALTHLESS_35_PERCENT` 13) are refreshed in `Unit::Update` (Unit.cpp:843-844), on the unit's next world
update (about 10 ms later per the fix4 trace), so a cast made right after the fixture can meet the old state. A
triggered spell whose `TargetAuraState` is not met then fails with reason 27 (`SPELL_FAILED_DONT_REPORT`). The 100 ms
floor is the mentor's.

Reaper: Chasing Death 707455 (claims 233, 328, gap G-8). Its proc 807418 has `TargetAuraState` 2 in the server DBC set;
prove-13 of lot B logged 807418 refused with reason 27 when the dummy was set to 15% right before Deathchaser 573053.
Treatment arm: `target_health_pct` 15 with `{"unit": "dummy", "state": 2, "expected": 1, "wait_ms": 100}`; control arm:
`target_health_pct` 50 with `"expected": 0`.
