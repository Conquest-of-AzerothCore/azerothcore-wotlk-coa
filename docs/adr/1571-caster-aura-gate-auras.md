# ADR 1571 — `caster_aura_gate` sets companion auras with the gate aura

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-06
- **Decided by:** Tinker mentor decision M-4-6 and designs-m4 (lane T2 item T2-h, the M-ref form gate); shared tool
  change under O-12
- **Extends:** the `caster_aura_gate` kind and its `blocked_reason`

## Context

- Mechsuit abilities (Laser Beam 807291, Combustion 803444, CasterAuraSpell 801384) are refused outside the suit with
  SPELL_FAILED_ONLY_MOUNTED 91 (`AscensionTinkerAbilities.cpp:81-88`). Lot M2 read 91 in both arms: the allowed arm
  set 801384 alone and the suit ejected its wearer at 0 Scrap (801816). The `metric_delta` route sets the
  CasterAuraSpell before every cast (`required_aura_steps`), so it has no refusal arm. Two designs failed for this
  reason (M-4-6).

## Considered options

1. A `metric_delta` switch that skips `required_aura_steps`: the suit would still eject without Scrap.
2. `phase_auras` in `metric_delta`: no refusal read.
3. `gate_auras` in `caster_aura_gate`: companion `[spell, stacks]` auras cleared in the blocked arm and set right
   before the CasterAuraSpell in the allowed arm. Chosen.

## Decision

- `gate_auras` is a list of distinct `[spell, stacks]` pairs with stacks at least 1, never the CasterAuraSpell, and
  not with an earned arm. The contract names them.

## Consequences

- Laser Beam 807291 and Combustion 803444 get `suit_gate` entries (blocked 91, allowed 0) for the M-ref form gate.
- Without `gate_auras` the steps, contract and model are unchanged; finished classes regenerate byte-identical.
- Tests: `kinds/test_caster_aura_gate.py` `CasterAuraGateAurasTests`.
