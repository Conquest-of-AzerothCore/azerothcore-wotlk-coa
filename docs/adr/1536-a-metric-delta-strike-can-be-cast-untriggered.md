# 1536. A metric delta strike can be cast untriggered

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-04

## Context

A `metric_delta` `strike` makes the striker creature cast a spell at the caster through the harness creature
`cast` step. That step defaults to `TRIGGERED_FULL_MASK` (`CoAGameplayTest.cpp`, creature cast). `Aura::GetProcEffectMask`
returns no effect for a triggered proc spell unless the aura has `SPELL_ATTR3_CAN_PROC_FROM_PROCS`, its `spell_proc`
row has `PROC_ATTR_TRIGGERED_CAN_PROC`, or the striking spell has `SPELL_ATTR3_NOT_A_PROC`.

Guardian Shield Unit 804891 ("Each time you take damage, you gain $s1% of the damage taken as attack power") has
none of these (`spell_proc` AttributesMask 0). Lot V pass 2 measured AP 408 -> 408 and no 572158 with Light of the
Naaru 41394 and with 92559, which read as a defect; the mentor ruling M-3-1a classified it as an incorrect test.
The harness creature `cast` already accepts a boolean `triggered`.

## Options

- A strike spell with `SPELL_ATTR3_NOT_A_PROC` (Speed Slash 2118233): Physical, 875-1000 damage, so the AP gain has
  to be divided by the damage taken (`ratio_to_metric`) instead of read exactly.
- A `strike` field `triggered` (boolean, default true) passed to every striker cast step. Chosen: a fixed 1100 Holy
  strike gives an exact expectation, and the harness needs no change.

## Decision

- `strike.triggered` is a boolean, default true. When false, every striker `cast` step of the strike carries
  `triggered: false` and the contract says the strikes are untriggered.
- The key is absent from the generated steps when the field is absent or true.

## Consequences

- Every existing `metric_delta` and `cost_gate` strike is byte-identical.
- Guardian claim 414: 804891 entries `ap_from_damage` (AP 408 -> 463) and `aura_from_damage` (572158 present) use
  an untriggered 41394; the same entry with a triggered strike reads 408, the control of the mechanism.
