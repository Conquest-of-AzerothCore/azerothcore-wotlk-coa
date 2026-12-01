# 1337. The gameplay harness admits sixteen creatures

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-29
- Supersedes: the "Twelve, no higher" limit of [ADR 0221](0221-the-gameplay-harness-admits-twelve-creatures.md)

## Context

Primalist Mountain Fury 806185, claim part [523.1]: "to up to $806186i enemies" (806186 MaxAffectedTargets 12). A cap
is shown only by more candidates than the cap in one cast: the primary, the eleven others the cap admits and at least
one beyond it. ADR 0221 raised the harness from eight to twelve creatures ("Twelve, no higher") for Norgannon's Wrath
(cap 10), which leaves no candidate beyond a cap of 12. The limit sits in three places: `CoAGameplayTest.cpp`
`MaximumCreatures`, `run.py`'s schema check and `metric_delta_options/area_dummies.py` `MAX_AREA_DUMMIES` (the primary
plus that many). The controller approved the raise as a harness-only change with no in-game effect, provided every
finished class's `snapshots.py check` stays green (fix-wave rulings, G-39 B1).

## Options

- Keep twelve: part [523.1] stays a tool gap.
- Thirteen, the smallest count that shows a cap of 12: no headroom for the `fixed_count` default (`COUNT_HEADROOM`)
  or for a far dummy beyond the radius.
- Sixteen: a cap of 12, the primary and three more candidates, the same headroom ADR 0221 gave Norgannon's Wrath.

## Decision

Sixteen in `CoAGameplayTest.cpp` (`MaximumCreatures`), `run.py` (`len(creatures) <= 16`) and `area_dummies.py`
(`MAX_AREA_DUMMIES = 15`), and in the README and `conformance/docs/behaviour-scenarios.md`. No generator default
changes: an entry places sixteen creatures only when it asks for them.

## Consequences

- Generation of every class is unchanged: the digests of `conformance/snapshots/` match (`snapshots.py check` in the
  source stage), and Templar's twelve-creature `templar-norgannons-wrath-counts-include-target` still passes.
- An exploratory sixteen-creature scenario (Primalist fix wave P1, not in the catalog) reads all sixteen training
  dummies alive within 60 yd.
- Every worktree that runs a scenario of more than twelve creatures needs a worldserver built with this change.
- `proc_gate_interval.py` keeps its own `MAX_DUMMIES = 11`; it is not tied to this limit and is not changed here.
