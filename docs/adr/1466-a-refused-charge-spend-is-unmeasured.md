# ADR 1466 — A refused charge spend is unmeasured

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02
- **Decided by:** Starcaller tool lane T7 (T7-1, Starcaller tool gap 11); shared tool change under O-12
- **Amends:** ADR 1447 (flat chance charge slots) and ADR 1463 (charge spends are their own trials)

## Context

- Star-Guided Arrows 524642 (claim 70), `flat_chance_rate` with `charge_slots.own_trials`: lot S run h08 read 50
  restored charges in 100 trials without the talent and 429 in 600 with it (25% stated), in both runs.
- The run's own result explains it: `cast_failures` lists 350 refusals of Trueshot 520590 with
  `SPELL_FAILED_TARGET_AURASTATE` (111), at cast counts 2, 4, 6, ...: the second spend of every cycle (50 unlearned and
  300 treatment cycles) was refused. A refused spend keeps its charge, the end read finds 1 charge instead of 0, and
  `end - start + spend` counts it as one restore per cycle.
- The judge never looked at the refusals, so the control read as an `alert` of the talent instead of a fixture failure.

## Options

- A: an opt-in key that makes the judge read the refusals.
- B: the judge of every `charge_slots` entry reads the refusals of the charge spell.
- C: a `cast_failure` read per spend in the scenario.

## Decision

- Option B. Any refused cast of the charge spell in a part (`Run.cast_failures`, reasons other than 0) makes the
  verdict `unmeasured`, naming the count and the reasons. The contract states it. No scenario step and no model field
  changes. No class file has a `charge_slots` entry, so no opt-in key is needed.
- C is not needed: the harness already records every native cast failure with its cast count.

## Consequences

- Tests (`kinds/test_flat_chance_rate.FlatChanceOwnTrialsTests`): the h08 reads (start 2, two trials, end 1 in every
  cycle) alert without refusals and are `unmeasured` with 350 refusals of 520590 (111); refusals of another spell
  or reason 0 do not void the part.
- The 524642 entry stays parked: its second spend needs a star the first Trueshot's hit has not consumed yet (lot T7
  draft notes in the Starcaller plan folder). The check only makes the cause visible.
- Documented in `apps/coa-gameplay-test/conformance/docs/kinds/flat_chance_rate.md`.
