# ADR 1462 — Heal sum prepares each phase

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02

## Context

- Aspect of the Goddess 802203 (Starcaller, claim 402): "consuming Scattered Stars now heals up to $801401i allies
  around the target". `Consume()` (AscensionStarcaller.cpp) casts 801401 on each valid unit within 15 yd of the star's
  target that is the caster or in its raid, nearest first (`Nearby()` sorts by distance, then GUID), and stops at
  MaxAffectedTargets 5. The consume needs a Scattered Star on a hostile dummy, Light of the Naaru 41394 at it, the
  Aspect and a Lunar Eclipse 800386 with Lunar Phase 802985 at 4 stacks, then Moonflow 575038 (the `heal_base` recipe).
- `heal_sum` (ADR 1118) sums heal counts over the caster and up to seven allies, but had no dummy, no setup casts, no
  fixture auras, and cast only at the caster or an ally. Its cap witness needs every unit healed in one window; with a
  nearest-first selection the farthest candidate is never healed while the cap is reached, so a cap of 5 among 7
  candidates could only read `unmeasured`.
- Moonwell Acuity 680809 (claim 204, "The Lunar Eclipse effect of Moonwell Splash now causes it to affect $s1
  targets") needs the same Eclipse preparation before a Moonwell Splash on grouped allies.

## Decision

- Optional `heal_sum` keys:
  - `dummy` (distance in yd, at most 40): the target dummy fixture along x, selected by the caster; not a read unit.
    Casts and phase auras may name it.
  - `phase_auras` (`[[aura, stacks, unit]]`): set by the caster at the start of each phase.
  - `setup_casts` (the `casts` format without probes, power reads or end waits): made at the start of each phase after
    the phase auras, before the start reads.
  - `"joins": "treatment"` on a grouped ally: grouped only before the treatment phase. Such an ally makes the entry run
    a control phase without a gate; every cap check then states `control_expected`.
  - Cap `witness: "either"`: each unit must take a heal in the control or the treatment window.
- A control phase with fewer candidates than the cap witnesses the farther units; the treatment adds the near ones and
  reads the cap.

## Consequences

- Entries without the keys build the same scenario, contract and model (the finished Witch Doctor entries are
  regenerated against their digests by the source stage).
- The control expectation depends on the layout (802203: the caster and two allies, 3 heals), which the entry states.
- Tests: `kinds/test_heal_sum.HealSumPreparedTests`: the join and preparation order, the dummy fixture and selection,
  a seeded ok (control 3, treatment 5), a sixth treatment heal alerting, an unreached unit `unmeasured`, the entry
  without the keys as one ungated phase, and the refused inputs.
