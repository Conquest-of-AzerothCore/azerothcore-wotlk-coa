# ADR 1567 — A crit_rate arm can cast its own spell at its own creature entry

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker mentor decision M-4-6 and designs-m4 (lane T2 item T2-e); shared tool change under O-12
- **Extends:** ADR 0173 (`crit_rate`), ADR 0498 (per-arm observed spells), ADR 1449 (`cast_spell`)

## Context

- Tinker claims 401 (Spanner Smash 805656 "Guaranteed to critically strike against Mechanicals") and 339 (Air Strike
  801744 "This ability always critically strikes") are unconditional: no aura or talent toggles them, so a
  `treatment_share` 100 verdict needs a control arm whose share lies below the treatment's.
- `OnSpellCritChance` sets the chance to 100 for a Spanner Smash rank at a `CREATURE_TYPE_MECHANICAL` target and for
  801745 (`AscensionTinkerAbilities.cpp:120-129`). The causal control of 401 is a non-Mechanical target; the natural
  control of 339 is another direct hit of the same damage class and school.
- `crit_rate` arms differ only by auras, learns and observed spell; `cast_spell` is shared by both arms and the dummy
  is always entry 36 (Harvest Golem, Mechanical). Lot C pass 2 recorded both claims as inexpressible.

## Considered options

1. The `crit_guarantee` kind: it swings auto attacks, not a cast.
2. Two entries with different dummies: the verdict compares arms inside one scenario.
3. Per-arm `cast_spell` and `target_entry` in `crit_rate`. Chosen: the judge, the reads and the parts stay.

## Decision

- An arm takes `cast_spell` (a positive spell id other than the arm's observed spell) and `target_entry` (a positive
  creature entry). The arm's cast is its own `cast_spell`, else the entry's, else its observed spell; the learned spells
  are every arm's cast when any arm names one. An arm `target_entry` adds one creature fixture per distinct entry
  (id `dummy_<entry>`, a copy of the dummy fixture); the arm casts at it, sets `target_auras` on it, takes its
  `TargetAuraState` fixture there and reads its hits there.
- The contract names each route; the model gains `cast_spells` and `target_entries` only when an arm names one. Two
  arms identical in auras, observed spell, cast spell and target entry are still refused.

## Consequences

- Claims 401 and 339 get `treatment_share` 100 entries with a causal (401) or natural-rate (339) control, 5 parts of
  32 casts per arm.
- Without the arm fields the steps, contract and model are unchanged; finished classes regenerate byte-identical.
- Tests: `test_crit_rate_cast_spell.py` `CritRateArmRouteTests`.
