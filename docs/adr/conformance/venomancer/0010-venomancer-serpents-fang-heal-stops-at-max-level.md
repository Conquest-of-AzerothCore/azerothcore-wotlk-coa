# 0010. Serpent's Fang heal expects the per-level term stopped at MaxLevel

- Status: accepted (mentor decisions D-11 and D-13, 2026-11-30)
- Date: 2026-11-30

## Context

Serpent's Fang 552783: "and healing up to ... allies near them for ${$560202m1+$560202ppl1+$bh*0.42}." 560202 has
`BaseLevel` 4, `MaxLevel` 10, `EffectRealPointsPerLevel[0]` 1.89, `EffectBasePoints[0]` 44 and `EffectDieSides[0]` 3.
The reader expected 150.84 to 152.84 at level 60 (per-level term over 56 levels); the server heals 58, because
`SpellEffectInfo::CalcValue` stops the level at `MaxLevel` (45 to 47 + 1.89 x 6 = 56.34 to 58.34). D-11 ruled the
test wrong and the server right.

## Decision

`venomancer.json` lists `per_level_max_level` in `token_reads` (shared ADR 1478). No server change.

## Consequences

The value scenarios of every Serpent's Fang rank (503931 to 503935, 552781, 552783, 800946) expect the capped heal
term. Regression: the value scenario `552783 effect_value 560202e0 #2` passes with the capped expectation.
