# 1385. Bounce amounts can read a jump multiplier talent

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-28
- Extends: [ADR 0587](0587-a-bouncing-spell-is-judged-by-its-amount-per-enemy-struck.md) (bounce amounts)

## Context

Ranger Hunting with Precision 524867 (claim 90): "Your Hunting Shot now deals $s1% increased damage for each
subsequent target it ricochets to." Its Effect[0] is `SPELL_AURA_ADD_PCT_MODIFIER` with `SPELLMOD_DAMAGE_MULTIPLIER`
(20), +25, on Hunting Shot 547205 (`EffectChainTarget` 3, `EffectDamageMultiplier` 1.0).
`SpellEffectInfo::CalcDamageMultiplier` applies it to the jump multiplier and `Spell.cpp:8686-8687` multiplies each
further target's damage by the running product, so the bounces take 1.25 and 1.5625 of the primary's hit.
`bounce_amounts` (ADR 0587) judged `EffectDamageMultiplier` alone and required the control to strike the primary only
(a talent that adds jumps, Crypt Keeper 560596), so a talent on a spell that already bounces could not be read
(tool12 U18).

## Decision

- `modifier: "damage_multiplier"` (the only value): the expected ratios are `(m (1 + s / 100))^k` for the treatment
  and `m^k` for the control, s read from the entry's single `SPELLMOD_DAMAGE_MULTIPLIER` percent effect (refused
  without exactly one, or with a rolled die).
- `casts` (default 1, more only with a modifier): each arm casts that many times; the reads count non-critical hits.
- Judge: both arms strike every dummy in reach and never the far one; the bounces' per-hit means over the primary's,
  ordered by their distance from 1 (the cast target anchored as the primary, the bounce order left free), lie within
  5% (G-19) of the control and treatment ratios. Evidence stays behaviour.

## Consequences

- Entries without `modifier` generate and judge as before (no new model keys): classes 13, 14, 15, 19 (and 19 with
  `--stack`), 23, 25 and 27 regenerate byte-identically (tool16).
- A reading of 1 + 0.25 per jump (1.5 for the third target) also lies within 5% of 1.5625, so the claim does not
  separate a compounding from an additive reading of the tooltip; both are conformant.
- Tests (`kinds/test_bounce_amounts.py` `BounceAmountsModifierTests`): eight casts per arm, non-critical reads, the
  stated ratios; the stated multiplier passes in either bounce order, and the mutants (no talent effect, half the
  modifier, a control already boosted, an unbounced control, a far dummy struck) alert; malformed entries refused; a
  plain entry keeps its model.
- Ranger tool16 prove-06: see `flow/tool16/progress.md` (entry `flow/tool16/entries-hunting-precision.json`).
