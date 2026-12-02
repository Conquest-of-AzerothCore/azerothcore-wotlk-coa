# 1478. A class can opt into the per-level MaxLevel cap

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Amends: [ADR 1472](1472-a-class-can-opt-into-client-token-reads.md) (adds one `token_reads` name) and the
  `$pplN` reading of [ADR 0031](0031-ppl-tokens-scale-by-actual-level-not-skill-rank.md)

## Context

`Tooltip.per_level_points` reads `$pplN` as `EffectRealPointsPerLevel[N-1] x max(0, caster level - BaseLevel)`. The
server caps the level at the spell's `MaxLevel` when it is above 0 (`SpellEffectInfo::CalcValue`,
`SpellInfo.cpp:489-490`), so a low rank read at level 60 expects more than the server deals.

Serpent's Fang 552783 heals for `${$560202m1+$560202ppl1+$bh*0.42}`. 560202 has `BaseLevel` 4, `MaxLevel` 10,
`EffectRealPointsPerLevel[0]` 1.89 and `EffectBasePoints[0]` 44 (`EffectDieSides` 3). At level 60 the reader expected
45 + 1.89 x 56 = 150.84 to 152.84; the server healed 58, which is 45 to 47 + 1.89 x 6 = 56.34 to 58.34.

Applying the cap to every class moves the Sun Cleric (27) generation: three value scenarios of Solar Invocation:
Ascension (500152, 502440, 502441, `MaxLevel` 36, 46, 54) lower their per-level term (187.2 to 37.44, 128.92 to
46.88, 120.96 to 60.48). Their labels are in no Sun Cleric ledger row, but the class snapshot digest would move,
and a finished class must regenerate byte-identically (mentor decision D-13).

## Options

- Cap for every class. Rejected: moves the finished Sun Cleric generation (D-13).
- Leave the reader uncapped and close Serpent's Fang by an alert. Rejected: the server value is right (D-11), the test
  is wrong.
- A `token_reads` name that switches the cap on for the class that lists it. Chosen.

## Decision

- `token_reads` accepts `per_level_max_level`. With it, `Tooltip.per_level_points_level` uses the spell's `MaxLevel`
  when `0 < MaxLevel < caster level`, otherwise the caster level; `levels_above_base` is unchanged.
- Without it the reader keeps the caster level, as before.
- Venomancer (29) lists it; no finished class does.

## Consequences

- Classes 13, 14, 15, 19 (and 19 with `--stack`), 20, 21, 23, 25, 27 and 31 regenerate byte-identically against the
  base fb577e7a94.
- Venomancer: the manifest and eight value scenarios move, all the Serpent's Fang 560202 heal term (503931 to 503935,
  552781, 552783, 800946).
- Observation for the owner: with the cap, the three Sun Cleric Solar Invocation: Ascension ranks would expect the
  value the server deals (37, 46, 60 after truncation). Switching the Sun Cleric class on is an owner decision.
- Tests: `test_tooltip.py` reads Serpent's Fang's heal at level 60 without the switch (uncapped), with it (capped at
  `MaxLevel` 10) and at level 8 with it (below `MaxLevel`, uncapped).
