# ADR 1445 — Value scenarios read the effect that carries the coefficients

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02

## Context

- A value scenario reads the effect a tooltip token names and compares it with the token's total. When the token is a
  formula with coefficient terms (`$POWER1`, `$SP`, `$BH`), the total is only reachable on the effect the server adds
  the coefficients to.
- Starcaller contracts add them on another effect or spell (`starcaller_scaling::ModifySpellEffectBaseValue`,
  `AscensionStarcallerContracts.cpp:318-335`). Huntress Shot 680589 shows `${$m2+$POWER1*0.0385+$spa*0.25}`: `$m2` is
  the weapon-damage effect 1 (read 1) while the Arcane effect 0 takes the coefficients. Starfire Shot 804469 shows
  `${$801977m1+$801977ppl1+$POWER1*.09}`: the scenario read 801977 effect 0 alone (128 against 358.76) while the server
  sets 804469 effect 0 from it and adds the coefficient there. Lot A worked around both with `metric_delta` entries.
- A generic rule (first SCHOOL_DAMAGE effect with a coefficient row) would need the C++ coefficient table in the tool
  and could change finished classes whose formulas carry the same terms.

## Decision

- A class file's `value_read_effects` (`{spell, token: [spell, effect], read: [spell, effect], reason}`) names, per
  rank, the token effect whose read moves and the effect read instead. The expectation label becomes
  `<rank> effect_value <read spell>e<read effect> #<ordinal>`; its model holds `effect_spell`, `effect` and
  `token_effect`. Compare is unchanged: it judges the read effect against the token's total.
- Generation refuses an entry whose token has no coefficient term, matches no token of the rank, reads an undefined
  effect or the token itself, or is listed twice.

## Consequences

- Without the key every scenario is byte-identical; the source stage regenerates the finished classes against their
  digests.
- A listed token changes one label per entry; the lot that takes the entry maps the old label in its ledger.
- Tests: `test_value_read_effects.ValueReadEffectsTests` (registered in `test_behaviours.py`).
