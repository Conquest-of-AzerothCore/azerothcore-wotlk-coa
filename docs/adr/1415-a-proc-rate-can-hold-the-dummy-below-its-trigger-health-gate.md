# 1415. A proc rate can hold the dummy below its trigger's health gate

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 5 item 1 (claim 198, lot A author 5 tool-lane note); shared tool change
  under O-12
- Extends: ADR 1414 (`aura_state_before_trigger`, the `has_aura_state` precondition read)

## Context

Crimson Death 705414: "$h% chance" to cast Slaughter an additional time free of cost. Slaughter 500434 has
`TargetAuraState` 13 (`AURA_STATE_HEALTHLESS_35_PERCENT`) in the server DBC set, and its repeat (RepeatSlaughter,
AscensionReaperTalentProcs.cpp:145-150) rolls the DBC 20% (`spell_proc` Chance 20, rev_20260927_99). Lot A proved the
free repeat with a forced roll but could not measure the 20%: a `procs` cast trigger has no target-health fixture
(`procs.attempt_fixtures`), so every Slaughter at the full-health dummy is refused, and a fixture without a wait is not
enough because the health aura states are refreshed in `Unit::Update` (Unit.cpp:843-844; lot A prove-28 refused the
before-phase Slaughter for that reason). `triggers` has a per-attempt `target_state_fixture`
(`required_target_health_steps`, 1000 ms wait each), too slow for about 10,600 trials at 1250 ms per cast. The harness
`set_health_pct` cannot raise health (CoAGameplayTest.cpp:9963), and the dummy only loses health to the trials.

## Options

- Per-attempt health fixture and wait: adds 1 s or more to every attempt.
- `flat_chance_rate` with a dummy health fixture: its events are cast or owned-creature counts and its trial read on
  500434 counts the repeats too (lot A design 1 for claim 198, refused on paper).
- An opt-in `procs` field that sets the dummy below the gate once per part, waits, and reads the state at the start
  and after the last attempt.

## Decision

A `procs` entry takes `target_state_before_trials` `{"wait_ms": 1000-5000}` for a `cast` trigger at the dummy in one
stream whose rank has a health `TargetAuraState` (2 or 13). Each part sets the dummy once to the existing
`values.TARGET_HEALTH_FIXTURES` percentage (15% or 30%) before its first trigger cast (baseline included), waits
`wait_ms`, and reads `has_aura_state` on the dummy (as ADR 1414 does) there and after the last attempt. A read that is
absent, zero or missing in a counted part makes the proc rate `unmeasured`; otherwise the judgement is unchanged. The
wait counts in the part budget. The chance roll is not forced. Another trigger, a stream count above 1, a malformed
value or a trigger without a health state is refused at generation.

## Consequences

- Module `proc_target_state.py`; tests `test_proc_target_state.py` (run through `test_procs.py`): placement of the
  fixture, wait and reads, the budget, no change without the field, refusals, `unmeasured` on an absent or unread state,
  `alert` kept for a wrong rate.
- Finished-class entries do not set the field; their scenarios and snapshot digests do not move.
- Documented in `apps/coa-gameplay-test/conformance/docs/proc-rates.md`.
- Claim 198 (lot A, not generated here): `trigger` cast 500434, `proc_spell` 500434, `event_metric`
  `spell_cast_count`, `events_exclude_trigger_casts`, `target_state_before_trials` `{"wait_ms": 1600}`, `band`.
  `spell_cast_count` counts triggered casts too (CoAGameplayTest.cpp:831-853), so the trials must not count the
  repeats; a `trial_readings` entry with `trials_metric` `spell_cast_count` and `minus_events` is the existing way.
  The dummy's 50,000,000 health at 30% leaves 15,000,000 per part for the trials. Not runtime-confirmed: no exploratory
  run (the tool worktree has no build).
