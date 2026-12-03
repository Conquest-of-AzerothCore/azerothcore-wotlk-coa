# ADR 1454 — Cast applies aura sets fixture auras on the dummy

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02

## Context

- On The Hunt 504006: "Starfire Shot now increases the damage the enemy takes from your Huntress Shot by
  $680811s1% for $680811d, stacking $680811u times." The script casts 680811 on the target at a Starfire Shot 804469
  hit only when the target carries a Scattered Star 804378.
- `cast_applies_aura` had no way to put that state on the dummy, so lot S's 8 s entry read "no measurement before
  expiry" in both runs of counted pair f01 (claim 46). `hit_ratio`, `crit_rate` and `cost_gate` already take
  `target_auras`.

## Decision

- `cast_applies_aura` takes an optional `target_auras` (`[[aura, stacks], ...]`, positive whole numbers). Right before
  every cast of the cast spell, after the absent read, the caster sets them on the dummy with `caster` = the caster,
  in the readback and in the expiry pair (both build their casts with `cast_applies_aura_steps`).
- Refused: a malformed pair and a cast that does not target the dummy.
- The contract states it. Labels, readings and the judge are unchanged.

## Consequences

- No harness change. Entries without the key generate unchanged; the source stage regenerates the finished classes
  against their digests.
- Tests: `test_cast_applies_aura_target_auras.CastAppliesAuraTargetAurasTests`.
