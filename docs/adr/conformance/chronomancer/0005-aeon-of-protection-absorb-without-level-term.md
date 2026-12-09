# 0005. Aeon of Protection's shield is half of the Epoch heal, without a level term

- Status: superseded
- Superseded by: [0008](0008-aeon-of-protection-keeps-the-dbc-level-term.md) (mentor M-1e-1, live absorb reads)
- Date: 2026-12-08
- Mentor rulings: M-1c-4 (confirmed defect, lane F7, no owner card)

## Context

Aeon of Protection `806292` (server `Spell.dbc`, sha256
`4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`) says Epoch "applies a damage absorption shield
equal to 50% of the amount healed" (50 = EffectBasePoints 49 + 1). `ApplyEpochAeon` casts Protection `560374` with
heal x 50 / 100 as its base point. `560374` has EffectRealPointsPerLevel[0] 1.0, EffectDieSides[0] 1, SpellLevel 1
and BaseLevel 1, and `SpellEffectInfo::CalcValue` adds (level - SpellLevel) x points per level to a custom base point
as well (`SpellInfo.cpp`): +59 at level 60.

Lot H1's kept runs read floor(heal / 2) + 59 every time: 464 for a heal of 810, 479 for 841, 466 for 814, 475 for 832,
and 462 for 806 on a full-health ally (the Aeon reads the heal with its overheal).

The same class contract already zeroes this term on the two sibling helpers: Oblivion `583921` and the Rapid
Acceleration heal `804500` (DBC 0.2 per level) set `RealPointsPerLevel = 0` in `ApplyTimeContracts`. Protection was
left out.

Live: not decidable. The 3.3.5 combat log does not carry the shield amount; the mentor's search found 10 consumed
single-application windows (absorbed damage summed between application and removal, logs of August 2026) and none
equals 50 % or 50 % + 59 of the heal. The tooltip's 50 % is the expected value
([G-37](../../../coa/class-conformance-rulings.md)).

The commit of #14820 (b23482d4b7, stop Protection stacking) wrote "Live Ascension combat logs confirm ... floor(0.50
* heal) + level base (+59 at level 60)" and pinned the +59 in `chronomancer-aeon-of-protection-no-stacking`. No log
reading backs the +59 part: the amount is not in the logs. Its no-stacking, replacement, duration and no-double
PvE Power findings are kept.

## Options

- Keep the level term. Rejected: it adds 59 points at level 60 that the tooltip does not state and no live data
  supports.
- Zero `RealPointsPerLevel` of `560374` effect 0 in the class contract, as for its two siblings. Chosen.

## Decision

`ApplyTimeContracts` sets `Effects[EFFECT_0].RealPointsPerLevel = 0.0f` on Protection `560374`, next to its existing
`AscensionInheritsPowerScaling`. The absorb is floor(heal x 50 / 100). Nothing else of `560374` changes (no stacking
since #14820, duration and Time Beacon, power scaling).

## Consequences

- Regression `chronomancer-aeon-of-protection-absorb-half-heal`: the ally's Protection amount ratio_to the gross
  Epoch heal of the same cast lies in [0.499, 0.501] on a damaged ally (two casts) and on a full-health ally.
- `chronomancer-aeon-of-protection-no-stacking` keeps its four findings with the bounds of the rule: 1.20 x 0.50 under
  Aura 317 ([0.595, 0.605]), the small Rank 1 heal by ratio ([0.55, 0.61]), 0.50 in Deadmines with PvE Power
  ([0.495, 0.505]; a second PvE Power multiplier would read 0.523).
- Claim 337 is readable with `aura_amount` against the heal; gap G-H1-3 closes.
- Reversible by deleting the line if a later reading shows a level term.
