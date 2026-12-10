# ADR 1686 — A listed spell counts its own points per level at the character level

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-08
- **Decided by:** owner ruling on Starsweep 806811: the tool takes the points into account
- **Extends:** the tooltip level model of `tooltip.client_spell_level`

## Context

- Starsweep 806811 has `EffectRealPointsPerLevel[0]` 1.0 and `BaseLevel` 58. The server adds 2 points at level 60.
- The tool reads the client level from the skill line of the spell. Starsweep has none for Starcaller, so the model
  adds no points and expects 258.1-261.1 where the server rolls 260-263. Two reads per run made the check alert in
  about three runs out of four.

## Options

1. A class file lists the spells whose own `$m` counts the points at the character level.
2. Count them for every spell without a skill line: changes expectations of other classes that no ruling covers.
3. Remove the points on the server: refused by the ruling.

## Decision

- Option 1: `character_level_points` in the class file, each entry with its citation. Only the spell's own tokens are
  concerned; a borrowed token keeps the existing rule (the displayed value prevails).

## Consequences

- Starcaller lists 806811. `806811 effect_value 804995e0 #2`, a borrowed token, stays as it is.
