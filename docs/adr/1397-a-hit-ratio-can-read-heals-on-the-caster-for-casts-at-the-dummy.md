# 1397. A hit ratio can read heals on the caster for casts at the dummy

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, under mentor batch M-r3 (tool task T4, claim 323); shared tool change under O-12

## Context

Harvester's Scythe 805188 (Reaper claim 323): "Increases the amount leeched by Soul Strike by $s1%." Soul Strike
500646 is cast at the dummy and heals its caster through 500522 (AscensionReaperSoulStrike.cpp:56-79). A `hit_ratio`
entry with `metric` `spell_heal_total` reads heals whose target is the cast target, so it counted 0 heals in both runs
of lot D prove-09. `cast_leech_ratio` needs a control arm that heals nothing, which Soul Strike Heal Passive 573293
(known to the reference character) prevents (lot D prove-05).

## Options

- A `cast_leech_ratio` control without 573293: the reference character knows it, and removing it changes the fixture.
- Opt-in `read_target` on `hit_ratio`: the heal reads select another unit than the cast target.

## Decision

`hit_ratio` takes `read_target`, `"caster"` only, with `spell_heal_total`, the caster casting and reading, a target
other than the caster, no `rate` and no `caster_entry`. It replaces the `target` of the heal total and count reads
only; the casts, arms, sizing and judge are unchanged. `crit_rate` refuses it. Without the field the scenario and
expectation are unchanged.

## Consequences

- Tests (test_behaviours.py, `HitRatioReadTargetTests`): the heal reads on the caster while the casts go to the dummy,
  the scenario otherwise identical without the field, and invalid uses refused.
- Finished-class entries do not set the field; their generation and snapshot digests do not move.
- Documented in `apps/coa-gameplay-test/conformance/docs/behaviour-scenarios.md` (hit ratio heals).
