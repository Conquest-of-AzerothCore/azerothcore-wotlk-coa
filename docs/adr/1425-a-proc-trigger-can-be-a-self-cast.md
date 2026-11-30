# 1425. A proc trigger can be a self cast

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 7 (claim 18, lot B gap G-12); shared tool change under O-12
- Extends: the `procs` cast trigger (`docs/proc-rates.md`), ADR 1420

## Context

Beyond Death 301193 rolls on the Soul Bolt hits 500627 that Reliquary of the Lost 500631 launches. Reliquary is a self
cast: Effect[0] and Effect[1] are 6 (apply aura) with EffectImplicitTargetA 1 (caster) in the server DBC. A `procs`
cast trigger was either cast at the dummy, which must name an enemy target (procs.py `attempt_interval`, "is not cast
at an enemy"), or at the ally. Lot B's entry (trial_casts, events_exclude_trigger_casts) was refused at generation.

## Options

- Accept any non-passive spell at the dummy: hides a trigger that never reaches the dummy behind a cast count.
- Opt-in `"target": "self"` on the cast trigger, held to a self cast and to trials that do not need the trigger to hit
  the dummy.

## Decision

The cast trigger takes the opt-in `"target": "self"`. The spell must be active and name no enemy target (2, 6, 15, 16,
24) and no ally target (21), else `unmodelled`. The trials must be the completed casts (`trial_casts`) or the landed
hits of the spells it adds (`trigger_lands_no_hit`), else the entry is refused. The cast step carries no `target`,
which the harness casts on the caster (the `triggers` kind precedent for `self`). The trial rule names the completed
casts on the caster. Without the field nothing changes.

## Consequences

- Tests: `test_procs.py` `SelfCastTriggerTest`.
- Only entries that set `"target": "self"` generate other steps; finished-class digests do not move.
- Whether the Reliquary bolts reach the dummy when the cast has no explicit target is a gameplay fact the entry's run
  shows (its events and the baseline), not something this option checks.
