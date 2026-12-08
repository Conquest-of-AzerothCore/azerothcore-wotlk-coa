# 0024. Pyromancer Cataclysmic Power adds its bonus per periodic effect

- Status: accepted
- Date: 2026-12-07
- Mentor approval: M-2g-2 (lot N1 fix note 804617, claims 341, 391 and 392)

## Context

Cataclysmic Power (ranks 804617, 807882, 807912) reads "Increases the damage of Flare Bolt by `$s1`% for each
periodic effect you have on the target." (3, 6 and 9%). In Spell.dbc (`/srv/coa/server-data/dbc`, sha 4e4ed9ba) each
rank is aura 107, a flat modifier: the data adds points. Combustion 520884 uses the same wording ("by 15% for each of
your ... periodic effects") and the same file adds for it (claim 91 proved).

`Cataclysmic()` in `AscensionPyromancerContracts.cpp` returned `(1 + pct / 100) ^ count`. Lot N1 measured 1.1237
and 1.1879 against 1.12 and 1.18 for two effects, twice. With four periodic effects at rank 3 the compounding gives
+41.2% instead of +36%. Live logs cannot separate the two under unknown spell power.

## Options

- Keep the power: contradicts the text's "for each" and the DBC's flat modifier.
- Return `1 + count * pct / 100`, the reading Combustion already uses.

## Decision

The second option, one expression in the class file. The unused `<cmath>` include goes with it.

Regression: `scenarios/pyromancer-cataclysmic-power-adds-per-effect.json`, level 60, 100000 spell power, crits off.
Against a reference Flare Bolt without the talent, rank 3 gives x1.00, 1.09, 1.18 and 1.27 with 0, 1, 2 and 3 of the
caster's periodic effects (band 0.004; compounding gives 1.1881 and 1.2950), rank 1 gives x1.06 with two, and two
periodic effects of another Pyromancer do not count.

## Consequences

- Claims 341, 391 and 392 are judged against an additive bonus; lot G1 re-proves `two` and adds `three`.
- No text change; no engine file and no other class.
