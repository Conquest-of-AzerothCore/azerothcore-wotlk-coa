# 0041. Timerend takes a spell power term of 0.19 per tick through spell_bonus_data

- Status: accepted
- Date: 2026-12-09
- Owner ruling: Q-ch-23 = C, answered 2026-12-09 (decisions C-165): the owner wrote no value, so the option's own
  value 0.19 per tick is taken; the owner is told and can correct it. The answer authorizes the SQL.
- Mentor rulings: M-8 (card Q-ch-23 table, row C: lane F47); live reading of M-7
- Claim: row 86 (Infinite Horizon 560528, "In addition, your Unmake and Timerend gain an additional $s2% bonus spell
  scaling."), Timerend half: entries `560528 timerend_r7_slope_base`, `timerend_r7_slope_horizon` (regressions),
  `timerend_slope_base`, `timerend_slope_horizon`

## Context

- Infinite Horizon gives Timerend bonus spell scaling. Timerend's own text (all seven ranks) states no power term.
- Server `Spell.dbc` (sha256 `4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7`): rank 1 `801291`
  `EffectBonusMultiplier[0]` 0.1, ranks 2-7 0. `801291` is in `AscensionStockCoefficientData.h`, so
  `AscensionStockCoefficients.cpp` clears the column at load (PR #4131). `spell_bonus_data` had no row for the chain
  (`801291`, `501831`-`501835`, `572578` in `spell_ranks`). The server applied no spell power term at any rank. Lot V2a
  read 11 per tick at +1000 and +3000 spell power, with and without the talent.
- Live (M-7, one rank-7 caster, 2026-08-15): Timerend ticks are about 1.6 to 1.65 times the nearest Unmake tick on the
  same target, across Unmake's whole range. With Unmake at its text's 0.12 per tick (`spell_bonus_data` `503784`), that
  ratio gives about 0.19 per tick. This is the card's estimate, not a data value.

## Options

- A: no term (talent text aligned later). Not chosen.
- B: 0.1 per tick, the rank-1 DBC value. Recommended, not chosen.
- C: another value, 0.19 per tick. Chosen.

## Decision

New file `data/sql/updates/pending_db_world/rev_20261209_03_chronomancer_timerend_spell_power.sql` (DELETE then INSERT):
`spell_bonus_data` (`801291`, direct_bonus 0, dot_bonus 0.19, ap_bonus 0, ap_dot_bonus 0).

- `Unit::SpellDamageBonusDone` takes the coefficient from the row when `SpellMgr::GetSpellBonusData` finds one, so the
  row replaces the cleared column. The lookup falls back to the chain head, so the row covers the seven ranks.
- `AscensionStockCoefficientData.h` and the clearing hook are not touched (M-8).
- `CalculateLevelPenalty` scales the term by rank: rank 7 `572578` (SpellLevel 52, MaxLevel 60) by 58/60 at level 60.
  Rank 1 (SpellLevel 4, MaxLevel 12) is scaled by (10/60) x 0.4 = 0.0667.

## Consequences

- Prove `k3-tr` runs 1 and 2 (`--behaviour 560528`), all ten entries `ok` twice:
  - `timerend_r7_slope_base`: +368 per tick for +2000 spell power, against 367.3 (0.19 x 58/60 = 0.183667 per point).
  - `timerend_r7_slope_horizon`: +454, against 454 (x 1.2).
  - Rank 1: +26 against 25.33 and +31 against 31.31 (0.012667 and 0.0152 per point).
  - The Unmake pair and the party damage, stack and group entries stay `ok`.
- The four Timerend entries divide out Infinite Horizon's party damage (`done_factor`), as the Unmake pair does.
- Level 60, rank 7: Timerend gains about 184 per tick for 1000 spell power (about 220 with Infinite Horizon). Without
  spell power nothing changes.
- Timerend's description gains its term in the text lane (Q-ch-19 lot).
- Reversible by deleting the row. A different owner value changes the row and the four expectations only.
