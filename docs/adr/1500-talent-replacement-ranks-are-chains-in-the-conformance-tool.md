# ADR 1500 — Talent replacement ranks are chains in the conformance tool

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02
- **Decided by:** Knight of Xoroth mentor ruling M-1-B (tool extension, guide 9.7); shared tool change under O-12
- **Amends:** ADR 0013 (spell markup expansion), ADR 0094 (triggered rank chains)

## Context

- `classes.progression_chains` read rank chains only from `AscensionSpellProgressionData.h` and the chains their cast
  ranks trigger.
- Knight of Xoroth's Warbringer and Shieldgore are multi-rank rows of `AscensionTalentReplacementData.h`
  (`TalentReplacements`): talent 570727 swaps Flames of Xoroth 801059 for 802581, then 802582..802586 at levels
  18/28/36/44/52; talent 301302 swaps Infernal Strike 801016 for 804353, then 806869..806874 at levels 18..58.
  `SynchronizeTalentReplacements` teaches the highest reached rank and swaps it in, so a level 60 Knight casts 802586
  and 806874.
- The talents' tooltips embed `@s:802581:0@` and `@s:804353:0@`. The tool read Rank 1 there: `${$m1+0}` read 2 instead
  of 83 (802586), `${$m2+0+$AP*.35}` 23 instead of 171 (806874). `audit-extra` listed the eleven higher ranks as
  `UNCHAINED_RANK`.
- Header rows `{17, 802581, 80258x, L}` were rejected (M-1-B): every consumer of `AscensionProgression::Ranks` would
  change the server.
- Finished class files hold only single-rank replacement rows (14, 15, 20, 30, 32 and 12 are single-rank).

## Decision

- `classes.talent_replacement_chains` reads the `TalentReplacements` rows with more than one rank from
  `AscensionTalentReplacementData.h` next to the progression header, as chains keyed by the first replacement rank
  (802581 -> 802582..802586, 804353 -> 806869..806874). A single-rank row never chains.
- `progression_chains` merges them under the header chains; a header row wins over a replacement chain of the same
  first rank. A missing replacement header adds nothing.
- `CasterStats.replacement_ranks` holds, for the class and level of the class file, each first replacement rank and
  the rank reached at that level (`classes.reached_replacement_ranks`, through `profile.character_of`). An embedded
  `@s:<first rank>:<flags>@` expands the reached rank (`Tooltip.expansion`), and the clause ledger unfolds the same
  rank (`ledger.pulled_clauses`).
- No opt-in key: the reading is multi-rank only, and no finished class has a multi-rank replacement row.

## Consequences

- Class 17 at level 60 judges Warbringer at 802586 and Shieldgore at 806874: the 570727 and 301302 value
  scenarios read and assert the reached rank, and the spell modifier passives that name them (300390, 520290, 705000,
  804354) resolve the named spell to the reached rank, as for header chains.
- `audit-extra --class 17 --strict` reports `unchained=0` (was 11).
- Classes 16 and 22 gain their multi-rank replacement chains when they are scaffolded.
- No `trigger_spell` in `Spell.dbc` or in the class 17 file names 802581 or 804353 today; a class-file entry names the
  reached rank directly.
- Finished classes regenerate unchanged (snapshot check of the source stage).
- Tests: `test_classes` (fixture chains, header precedence, missing header, reached rank by level, the class 17
  chains, single-rank rows, no finished class reads a chain), `test_tooltip`
  `ReplacementRankTooltipTest` (Rank 1 numbers are the alerting mutant), `test_ledger`
  `test_a_pulled_replacement_unfolds_at_its_reached_rank`.
