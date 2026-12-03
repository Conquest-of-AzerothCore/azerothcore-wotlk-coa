# ADR 1508 — A pet aura amplitude is a readback

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02
- **Decided by:** Knight of Xoroth mentor ruling M-5-B (tool item T4, Lesser Pestilence 300398); shared tool change
  under O-12
- **Extends:** ADR 1411 (a judged metric needs an evidence class at generation)

## Context

- Lesser Pestilence 300398: "and regenerates ${$m2+$ppl2} of its mana every $t2 sec." Casting Pestilence of
  Apocalypse 804786 with 300398 known puts 806962 on the Greater Imp (`AscensionXorothAbilities.cpp:599-606`);
  806962 Effect[1] is aura 24 PERIODIC_ENERGIZE with amplitude 5000 ms (`$t2`).
- The harness reads a pet aura's effect amplitude (`pet_aura_amplitude_ms`, `CoAGameplayTest.cpp`), but
  `coverage.METRIC_EVIDENCE` had no class for it, so `generate` refused lot H's entry (`c1/lot-h/p37.log`,
  EvidenceError).
- The read returns the stored amplitude of a live aura, like `aura_amplitude_ms` on the player (READBACK): it does not
  observe a tick.

## Decision

- `METRIC_EVIDENCE['pet_aura_amplitude_ms'] = READBACK`, next to `aura_amplitude_ms`.
- `classes/knight_of_xoroth.json`: `300398 behaviour_metric_delta lesser_interval` (the `lesser_damage` setup: Greater
  Imp summoned, Pestilence of Apocalypse cast; amplitude of 806962 effect 1 on the imp, 0 before the learn, 5000 after).

## Consequences

- `generate` accepts the entry; its verdict is data evidence. The behaviour proof of "every $t2 sec" is a count of the
  imp's energize ticks over time with an existing kind (lot H3, M-5-B).
- Finished classes regenerate byte-identical and audit unchanged (no entry reads the metric; the Primalist
  `pet_aura_amplitude_ms` read is a hand-written scenario, not a conformance entry).
- Test: `test_coverage.GeneratedMetricEvidenceTests.test_a_pet_aura_amplitude_reads_back_like_an_aura_amplitude`
  (the class equals `aura_amplitude_ms`, generation accepts it, a learned contrast stays data, refused without the
  class).
