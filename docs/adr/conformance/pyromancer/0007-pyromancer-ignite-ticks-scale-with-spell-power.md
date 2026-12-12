# 0007. Pyromancer Ignite ticks add 0.09 x Fire spell power

- Status: accepted
- Date: 2026-12-07
- Owner ruling: O-h, card Q-py-3, answer B (mentor recommendation M-1b-3, issue #14152)

## Context

Ignite (800791 and ranks 502020-502031) reads "Burn an enemy, inflicting `$o` Fire damage over `$d`." with no
spell-power term. Rank 11 502029 (Spell.dbc, `/srv/coa/server-data/dbc`, sha 4e4ed9ba): periodic damage, BasePoints
181, DieSides 57 (182..238 per tick), 7 ticks of 3 s. `EffectBonusMultiplier[0]` is 0.09 on 800791 and 0 on the other
ranks; 800791's value is cleared at load (`AscensionStockCoefficients.cpp`), and Ignite had no row in
`PyromancerCoefficients`, so the server gave it no spell-power scaling. Live logs (R-1, mentor M-1b-3): a pairing
test of Ignite ticks against Blaze ticks of the same target fits 0.09-0.10 per tick on one player, and R-1's fit over
seven strata gives 0.09-0.14. The owner chose 0.09 per tick.

## Options

- `spell_bonus_data` SQL rows: the class already carries its coefficients in C++, and SQL would add a second path.
- Restore the DBC `BonusMultiplier`: it exists on Rank 1 only, and the spell-parity guide does not treat that column
  as a CoA source.
- Thirteen rows in `PyromancerCoefficients` (`AscensionPyromancerData.h`), the class coefficient path that Blaze and
  every other Pyromancer spell use.

## Decision

The third option: `{id, 0, 0.09, 0, 0}` for 800791 and 502020-502031. `pyromancer_scaling::ModifySpellEffectBaseValue`
(`AscensionPyromancerContracts.cpp`) adds 0.09 x Fire spell power to effect 0's base value when the aura is applied,
so every tick carries it; the class tuning aura (x0.8 at level 60) and the other damage modifiers still apply after.
The dispel backlash and Ignite's dummy effect 1 are unchanged.

Regression: `scenarios/pyromancer-ignite-spell-power-per-tick.json`, level 60, two Pyromancers on their own dummy.
Without spell power every noncritical tick reads 145..191 ((182..238) x 0.8). With aura 10030 (+1000 Fire spell
power) it reads 217..263 ((272..328) x 0.8): +90 per tick before the class aura, +72 after. Before the change both
arms read 145..191.

## Consequences

- Claim 264 measures the growth per tick with aura 10030 against 0.09 x spell power.
- Ignite's description gains its spell-power term in the class-end client text lane (`coa_client_spell_description`),
  after the owner's go; the server change does not wait for it.
- Only Pyromancer class files change; no engine file, no SQL and no other class.
