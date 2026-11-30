# 1402. A behaviour entry can refresh stats after its skills

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, mentor ruling M-r5-4 (Reap crit cause is a test fixture, Python only); shared tool
  change under O-12
- Extends: ADR 1366 (a behaviour entry can name its weapon set)

## Context

Reap 573303 read 0 crits of 300 hits without Spirit Chaser while the sheet melee crit of the same character is 7.53%
(Reaper lot B prove-09, `note-reap-crit-cause.md`). `profile.base_steps` equips the weapons before its `set_skill` steps
(`profile.py:242-247`), the `set_skill` action calls `Player::SetSkill` and recomputes stats only with `refresh_stats`
(`CoAGameplayTest.cpp:9834-9835`; `run.py` accepts the key), and `Player::UpdateCritPercentage` (`StatSystem.cpp:838-850`)
folds the equip-time weapon skill into the stored crit and clamps it at 0. `pick_effect` already sets `refresh_stats` on
the base `set_skill` steps (`kinds/pick_effect.py:135`).

## Decision

A behaviour entry may set `refresh_stats: true`. `add_behaviour` then sets `refresh_stats` on every `set_skill` step of
its scenario (and of its expiry scenario) whose skill is one of the entry's class-file `skill_lines` (the base steps),
and the contract says so. Any other value, or a scenario without such a step, is refused. The judges are unchanged.

## Consequences

- Tests (`test_behaviours.py`, `RefreshStatsEntryTests`): every base `set_skill` step of a written Reaper scenario
  carries `refresh_stats` after the equips, the contract names it, the written scenario is unchanged without the field,
  and a non-true value is refused.
- Only entries that set the field change their scenario and digest; finished-class entries do not set it, so their
  snapshot digests do not move. All eleven class files use `skill_lines`, so their stored crit reads may carry the same
  clamped base; that is an observation for the class reports, not a rerun.
- Hit and trigger scenarios (outside `behaviours`) are not covered by the field.
- Documented in `apps/coa-gameplay-test/conformance/docs/reference-character.md`.
