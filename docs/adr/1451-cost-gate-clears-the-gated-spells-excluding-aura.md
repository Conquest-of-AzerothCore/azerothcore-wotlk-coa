# ADR 1451 — Cost gate clears the gated spell's excluding aura

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02

## Context

- Star-Charged 500608 (Starcaller): "Reduces the cooldown of your Aspects by 5 sec." (Effect[0] SPELLMOD_COOLDOWN
  -5000 ms on class mask word 2 = 2048.)
- Every Aspect names itself as `ExcludeCasterAuraSpell` and leaves an infinite aura (DurationIndex 21), for example
  Aspect of the Warden 801128 and Aspect of the Moonwell 574360. Lot E's cooldown gates read `without` 67
  (`SPELL_FAILED_NOT_READY`), then `with` and `beyond` 22 (`SPELL_FAILED_CASTER_AURASTATE`): the aura of the earlier
  cast blocked the next one, so the gate never met the cooldown.
- The Aspects carry `SPELL_ATTR0_NO_AURA_CANCEL`, so the harness `cancel_aura` (the client opcode, used for
  `SPELL_ATTR0_COOLDOWN_ON_EVENT` in ADR 1364) cannot remove them.

## Decision

- A `resource: "cooldown"` cost_gate takes an opt-in `clear_excluding_aura: true`: right before every cast of the
  gated spell (each priming cast and each judged attempt), the caster's aura named by the gated spell's
  `ExcludeCasterAuraSpell` is removed with the harness `set_aura` at 0 stacks.
- The removal comes before the cast instead of after the priming cast: an instant spell with a global cooldown is
  cast on the next spell update, so a removal step right after the cast step could run before the aura exists. The
  waits are unchanged; the removal adds one step before each cast.
- Refused: a power gate, a gated spell with no `ExcludeCasterAuraSpell`, a cooldown that starts on aura removal
  (ADR 1364 already cancels that aura), and a non-boolean value.
- The contract states it. Arms, levels, labels and the judge are unchanged.

## Consequences

- No harness change. Entries without the key generate unchanged; the source stage regenerates the finished classes
  against their digests.
- Tests: `test_cost_gate_excluding_aura.CostGateExcludingAuraTests` (the removal before each of the six casts, the
  readings and other steps unchanged, refusals, the stated reads ok and a `with` arm still reading 22 alerts).
