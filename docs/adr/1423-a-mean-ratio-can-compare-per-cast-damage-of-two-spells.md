# 1423. A mean ratio can compare per-cast damage of two spells

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, batch 6 (claim 349 part 4, lot A design
  `.agents/plans/reaper-conformance/flow/lot-a/design-349-part4.md`); shared tool change under O-12
- Extends: ADR 1374 (`hit_ratio` `mean_ratio`)

## Context

Shudder Scythe 805708 "deals increased damage" against Murder: the stated quantity is the damage of one Shudder Scythe
cast (five 801322 strikes, 40% weapon damage each) over one Murder 504622 hit, 1.0759 at 1374 AP (the 35785 fixture),
derived from the DBC before any run. `mean_ratio` compares two `hit_ratio` entries but refuses a partner observing
another spell (hit_ratio_mean_ratio.py, `check_partner`) and compares per-hit means; no other kind compares two spells.

## Options

- A new kind with two cast spells in one scenario: new step layout and sizing.
- An opt-in `per_cast` field on `mean_ratio`: each side's per-hit mean times its stated hits per cast, the partner may
  observe another spell, and the two entries must share the caster fixture.

## Decision

`mean_ratio` takes `per_cast` `{"hits", "of_hits", "source", "shared_auras"}`. The judge scales each pooled per-hit
sample (mean and variance of the mean) by its hits per cast and keeps the ADR 1374 Welch interval and hit_ratio band.
A trial with more landed hits than stated is unmeasured. Generation refuses a partner with another metric or critical
filter, a different `weapon_set`, `fixture`, `caster`, `caster_entry`, `level` or `target_entry`, or a compared arm
without every `shared_auras` entry, and an own entry that is not in the class file. Without `per_cast` nothing changes.

## Consequences

- Tests (`test_hit_ratio_mean_ratio.py`): per-cast contract and model, another observed spell refused without the
  field, fixture and shared-aura refusals, malformed fields, ok judgement on scaled means, the per-hit mutant alerts,
  an over-count unmeasured, a miss left out of the per-cast mean.
- Entries without the field keep their scenario and verdict; finished-class digests do not move.
- A missed strike lowers the landed count but not the per-hit mean: the ratio is of landed damage, as the DBC
  expectation is (no miss term). Critical hits must be filtered the same way on both sides (`critical: false`), since
  melee and spell crit chances differ.
