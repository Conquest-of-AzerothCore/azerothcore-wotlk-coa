# ADR 1685 — A health-gated cast waits after the target health step

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** owner request to fix the checks that alerted on every run of the PR #15026 short rerun
- **Extends:** the 1000 ms wait of `values.required_target_health_steps`

## Context

- `Unit::Update` sets the health aura states (`AURA_STATE_HEALTHLESS_35_PERCENT` and others). A cast issued right
  after `set_health_pct` finds the state only if the target was updated in between.
- `metric_delta` scenarios emitted the health step and the cast with no wait (`target_health_pct` and
  `phase_target_health_pct`). Stake 681350 `damage_base` was refused with `SPELL_FAILED_TARGET_AURASTATE` (111) in
  every run on 2026-12-08, alone as well as in a batch, on the simulated and on the real clock, while its count of
  record of 2026-12-06 has the same scenario passing with 878 damage.
- The spell script that checks the health directly (`spell_ascension_witch_hunter_stake`) does not pass `Validate()`,
  so Stake is gated by the aura state.

## Options

1. Wait after the health step only when the following cast has a DBC `TargetAuraState` with a health fixture.
2. Wait after every `set_health_pct` of `metric_delta`: changes scenarios whose cast does not need the state.
3. Add a wait option to each affected class entry: leaves the next entry with the same shape unstable.

## Decision

- Option 1: `behaviours.settled_health_gates` inserts `TARGET_HEALTH_WAIT_MS` after the health step.

## Consequences

- Scenarios of Barbarian, Felsworn, Guardian, Ranger, Reaper, Stormbringer and Witch Hunter change; their snapshot
  digests are rewritten. The wait comes before the cast, so the times measured from the cast are unchanged.
- Not changed here: Stake `flames_extension_present` and `flames_extension_absent` stay in alert, as in the count of
  record. A probe after one Stake read Flames of Sin 803422 at 2941 ms remaining 50 ms after the cast and at
  16982 ms after 1000 ms, so it is still up at 4550 ms. The source of the added time was not investigated. The
  `absent` control read, 0 in the record, is now 1.
- Not changed here, and fixed separately: `spell_ascension_witch_hunter_stake` is not attached because `IsStakeInfo`
  requires family flags `(0, 0, 1024)` while `Spell.dbc` has `(8, 0, 1024)`. The ranks above 1 then keep the 680548
  trigger, which adds 15000 ms to Flames of Sin 803422 after the 3000 ms grant of the flame script. This is why Stake
  `flames_extension_present` and `flames_extension_absent` stay in alert here, as in the count of record, and why the
  `absent` control read, 0 in the record, is now 1.
