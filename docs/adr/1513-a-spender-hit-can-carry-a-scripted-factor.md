# ADR 1513 — A Spender hit can carry a scripted factor

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-7-B1 / M-7-D item 1 (tool item T6); shared tool change under O-12
- **Extends:** the hit model of `hits.py` (`hit_parts`, `measured_hit_model`), ADR 0049 (`self_stack_bonus`)

## Context

- Every C0 hit scenario of a Knight of Xoroth Spender sets Demonfire 500906 to one stack before each cast (the rank's
  `CasterAuraSpell`, checked by `AscensionXorothAbilities.cpp:273`). The class code then multiplies the hit by
  `1 + step x fire` (`AscensionXorothAbilities.cpp:377-392`, `OnSpellCalculatedTarget`): Implosion 524897 1.0,
  Flames of Xoroth 801059 0.5, Skulltaker 800168 0.2, Warbringer 802581 0.18, Hellmaw 806965 0.2 (its periodic amount
  by the same factor at :418-423).
- T5 measured 524897 at 1.98-1.99 times and 573448 at 1.49-1.50 times the model; the model folded 887005 but no
  scripted factor. The server is correct; the model was incomplete (M-7-B1).
- `superseded_hits` would drop the hit mean, which the formula claims 67, 256 and 227 need, and it needs a `D-n`
  ruling string.

## Considered options

1. Drop the hit means of the Spenders: loses the absolute amount the formula claims need.
2. A `known_auras` row: 500906 carries no damage modifier aura; the factor lives in class code.
3. A class-file key naming the scripted factor per root, folded into the hit model like the known modifiers. Chosen.

## Decision

- `classes/<class>.json` top-level `scripted_hit_factors`: `[{"root", "factor_per_consumed", "consumed", "source"}]`.
  `hit_parts` scales the hit model of every rank of `root` by `1 + factor_per_consumed x consumed` (mean, sigma and
  the engine model), adds the factor and its source to the rule and records `scripted_factor`; `measured_hit_model`
  applies the recorded factor at compare time. `consumed` must equal the `CasterAuraSpell` stacks the scenario sets
  before each cast; a duplicate root, other keys, a non-positive count or an empty source are refused.
- `classes/knight_of_xoroth.json`: the five Spender roots with their code lines. Skulltaker ranks of 800168 also join
  `weapon_percent_before_flat` (Effect[0] 31 before Effect[2] 121 in Spell.dbc, walked in that order at
  `SpellEffects.cpp:4750-4765`, ADR 0010).

## Consequences

- The C0 hit means of 524897, 573448 and 803900 are judged against the factor at one consumed Demonfire (prove
  `t6-1`).
- The tooltip tokens and `tooltip_mean` stay unscaled; the integer truncation of `int32(damage x factor)` (at most
  1 per hit before armor) is not modelled.
- Without the key nothing changes: finished classes regenerate byte-identical (snapshot suites).
- Test: `test_scripted_hit_factors.py` (factor arithmetic, refused shapes, generate and compare models with and
  without the key, a seeded wrong step).
