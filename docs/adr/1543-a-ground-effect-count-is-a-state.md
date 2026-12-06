# 1543. A ground effect count is a state

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-04

## Context

Glorious Arena 300983 "Create a $a1 yd ring beneath you for $d." is a `SPELL_EFFECT_PERSISTENT_AREA_AURA` with
DurationIndex 8 (15000 ms). The harness reads `dynamic_object_count` {spell} (`CoAGameplayTest.cpp`: the caster's
live ground effects of that spell), but `coverage.METRIC_EVIDENCE` had no class for it, so `prove` refused the
held / gone bracket on the ring (Guardian lot G3, gap G3-3: EvidenceError).

## Options

- `EVENT`: wrong, the read counts live objects at one moment, it does not count occurrences.
- `STATE` with a promise word, like `stunned` and `item_count`. Chosen.

## Decision

- `METRIC_EVIDENCE['dynamic_object_count'] = STATE`.
- `STATE_PROMISES['dynamic_object_count'] = r'ring|beneath you|on the ground'`.

## Consequences

- No finished class reads the metric, so every generated scenario and audit stays the same.
- Guardian 300983 `ring_held` (1 at 14300..14800 ms game time after the cast) and `ring_gone` (0 at 15300..15800 ms)
  are ok in a counted pair and make claim 26 behaviour evidence.
- Test: `test_coverage.EvidenceStatusTest.test_a_ground_effect_count_is_a_state_that_a_ring_beneath_you_promises`.
