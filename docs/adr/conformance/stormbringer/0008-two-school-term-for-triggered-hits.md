# 0008. Eye of the Storm, Drown's burst and Conduction take the higher-school spell power term

- Status: accepted
- Date: 2026-12-08
- Owner rulings: Q-sb-3 A and Q-sb-5 A (2026-12-07); mentor M-10 (F-20)

## Context

Four more Stormbringer hits quote the two-school form `$cond($gt($spfr, $spn), ... $spfr*A, ... $spn*B)`: Eye of the
Storm's tick 806308 (0.42 / 0.42) and end hit 806455 (0.64 / 0.64), Drown's burst 806408 (1 / 1) and Conduction
567560 (Frost 0.585 / Nature 0.35). None has an `EffectBonusMultiplier`, a `spell_bonus_data` row or a script term,
so at +20000 spell power they read their flat amounts (lot X fix notes 03 and 05). Q-sb-3 A left two-school spells to
a separate question; Q-sb-5 A answered it for Deluge with the class hook of ADR 0004, whose coefficients are equal
like Drown's and Eye of the Storm's.

Three of the four are triggered with a value: 806308 and 806455 by Eye of the Storm's aura 227 effects, 806408 by
Drown's. 806455 keeps its damage in Effect[1], while ADR 0004's hook acts on Effect[0] only.

## Options

- One `spell_bonus_data` row per spell at the Nature coefficient: wrong for Conduction's Frost coefficient and for a
  Frost-heavy caster.
- The ADR 0004 hook with four more rows and a damage effect index per row.

## Decision

The second option. `HIGHER_SCHOOL_SPELL_POWER_TERMS` in `AscensionStormbringerWaterSpellPower.cpp` gains the four rows
and a `DamageEffect` field (Effect[1] for 806455, Effect[0] otherwise); the hook adds the term only on that effect
and only when it is a school-damage effect.

Checks made in the code:

- A value passed by `SPELLVALUE_BASE_POINT0` reaches the hook: `SpellEffectInfo::CalcValue` calls
  `ModifySpellEffectBaseValue` whether or not base points were passed (only `RankCatchUpBasePoints` is skipped).
- Conduction's level scaling (`AscensionScalingBase`, Effect[0] of 567560) multiplies `$m1` only: both are hooks of
  the same type, the scaling script is registered first in `AddCoAScripts`, and hooks run in registration order, so
  the scaling sees the base before the term is added, as the tooltip's `$567560m1*$<scalingbp>+$spn*.35` states.
- The term is counted once, for the reasons ADR 0004 gives (no row, no client multiplier).

## Consequences

- Scenario `stormbringer-two-school-spell-power-eye-drown-conduction` reads the four terms at equal powers, Frost
  only, Nature only and Frost 3000 over Nature 1000; the class file holds lot X's landed-hit arms (tick_sp_total,
  conduction_sp0, burst_sp).
- A later `spell_bonus_data` row for any of these ids would double the term.
