# ADR 1594 — script_hit for a creature-cast hit without the class known auras

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker designs-m7, lane T5 item T5-g (claims 45 and 51, amount halves); shared tool change under O-12
- **Extends:** `script_hit` `caster_entry` (minion hits)

## Context

- The Tinker class tuning aura 887016 (-20% damage and healing done) applies to damage the player is credited with,
  never to a creature's own cast (M-5-1). `script_hit` built its model from every class `known_auras`
  (`hits.reference_script_hit_model`, `measured_hit_model`), so a hit cast by a Spider Bomb 226012 (801982) or a Firepot
  Drone 226112 (500601) was modelled at 0.8 of the tooltip: lot L-OTH measured 291 and 221 (the tooltip means 291.98
  and 221.01) against modelled 232 and 176 (L-OTH gaps.md).
- Older Tinker creature-hit entries offset this with `multiplier: 1.25`, which rescales the modelled mean after the
  integer steps of the 0.8 fold and states a factor the tooltip does not.

## Considered options

1. `multiplier: 1.25` on each entry: inexact (floor before the rescale) and reads as a stated factor.
2. A boolean `creature_cast` that drops the known auras from both models. Chosen.

## Decision

- `script_hit` takes `creature_cast: true`, which needs `caster_entry` and refuses `multiplier`. The reference model
  and the measured model then leave out the class `known_auras` (`model_auras` stay); the expectation record carries
  `creature_cast` and the rule says so.

## Consequences

- Claims 45 and 51 get `500535 script_hit 801982 bomb_hit` (291) and `500600 script_hit 500601 drone_hit` (221),
  prove g3 (16 trials each), ok in both runs; their radius halves were already behaviour.
- Entries without the flag generate unchanged; finished classes regenerate byte-identical. The existing Tinker
  `multiplier: 1.25` creature entries are unchanged (a later lot may convert them, with a new prove).
- Tests: `test_behaviours.py` (`ScriptHitCreatureCastTests`).
