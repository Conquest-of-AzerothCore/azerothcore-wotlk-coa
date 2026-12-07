# ADR 1660 — Code-chained rank groups and lower-case Spirit in the conformance tool

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Pyromancer mentor ruling M-1-7 (tool lane T1, opt-in class-file key); shared tool change under O-12
- **Amends:** ADR 1500 (talent replacement ranks are chains in the conformance tool)

## Context

- Echo of Nozdormu has ten ranks (802174, 803407, 803408, 803409, 803410, 578307, 578308, 578309, 567589, 567590;
  DBC SpellLevel 11, 18, 24, 30, 34, 40, 44, 50, 56, 60). No spell chain, no `AscensionSpellProgressionData.h` row and
  no `AscensionTalentReplacementData.h` row links them. The server groups them in code: `PyromancerEchoRanks`
  (`AscensionPyromancerData.h:103-104`); `Refresh()` (`AscensionPyromancer.cpp:415-436`) teaches, while talent 520937
  is present, Rank 1 and every rank whose SpellLevel is at most the player level, and replaces Explode by the highest.
  A level 60 Pyromancer casts 567590.
- Talent 520937 embeds `@s:802174:0@`. The tool read Rank 1 there (`520937 effect_value 802174e0`), and
  `audit-extra --class 24` listed Ranks 2 to 10 as `UNCHAINED_RANK` (unchained=9).
- ADR 1500 expands an embedded first rank to the reached rank, but only for chains read from the server headers.
  Header rows were rejected for Knight of Xoroth (M-1-B): every consumer of `AscensionProgression::Ranks` would change
  the server. Parsing the C++ array would put class-specific parsing in a shared tool (M-1-7).
- Inferno Barrier 582764 and its five ranks write `${$m2+0+$spi*0.1}`. The tooltip reader resolved the effective
  stats `$STR $AGI $STA $INT $SPI` in upper case only, so the six reads stayed unreadable. The server adds
  `GetStat(STAT_SPIRIT) * .1f` to the retaliation damage (`AscensionPyromancerEvents.cpp:125`).

## Decision

- A class file may list `code_rank_chains`: `[{"first": <first rank>, "ranks": [<first rank>, <rank 2>, ...],
  "citation": "<server code that teaches the ranks>"}]`. Each rank's required level is its DBC `SpellLevel`, read
  through `classes.code_rank_chains`. A listed rank missing from `Spell.dbc`, ranks out of SpellLevel order, a
  repeated rank, a first rank that does not open `ranks`, fewer than two ranks or no citation is an error.
- `classes.progression_chains` merges the declared chains after the header and replacement chains; a declared rank
  that a server header already chains is an error. `class_spells` (through `generate`, `ledger` and `audit-extra`)
  and `audit-extra`'s rank collapse read the merged chains, so `audit-extra --class 24` reports `unchained=0`.
- `classes.reached_class_ranks` returns ADR 1500's reached replacement ranks plus, for each declared chain, the last
  rank whose SpellLevel is at most the class file level. `profile.character_of` (`CasterStats.replacement_ranks`,
  `Tooltip.expansion`) and `ledger.spell_entries` (`ledger.pulled_clauses`) use it: `@s:802174:0@` reads 567590 at
  level 60.
- `passives.modifier_targets` resolves named and mask targets through the same declared chains
  (`passives.class_code_chains`), as for header chains: a modifier naming Echo of Nozdormu targets the reached rank.
- The Pyromancer class file declares the Echo of Nozdormu chain (first rank 802174, the ten ranks in SpellLevel
  order, citation `AscensionPyromancerData.h:103-104`, `AscensionPyromancer.cpp:415-436`).
- `$spi` reads the effective Spirit like `$SPI` (`tooltip.EFFECTIVE_STATS`). No finished class ledger holds a `$spi`
  text (the `Spell.dbc` descriptions with `$spi` are Inferno Barrier, Heartbreak and Discovery), so the reader is not
  opt-in. Other lower-case stat names stay unreadable.

## Consequences

- Pyromancer generation changes nine scenarios: `value-520937` reads and asserts 567590 (`520937 effect_value
  567590e0 #0`); `passive-300956` (Alexstrasza's Gift) and `passive-707325` (Flames of Fate) assert the reached rank
  567590 instead of every Echo of Nozdormu rank and every same-named helper (the rule of `class_level_ranks` for a
  name with a chain); the six Inferno Barrier value scenarios (504380, 535650, 535651, 582762, 582763, 582764) read
  `$m2+$spi*0.1` with the measured Spirit.
- The Inferno Barrier `effect_value e1` and `aura_amount e1` labels then alert by the Spirit share (measured `$m2`,
  expected `$m2 + 13` at Spirit 130): the effect value holds `$m2` only, and the server adds the Spirit share when the
  retaliation hits. The claim is proved on the retaliation hit by a behaviour entry, not by the value label.
- The ledger rows of 520937 (claim index 94, label `520937 effect_value 567590e0 #0`) and of 582764 (claims 50 and 51,
  labels `582764 effect_value e1 #1`, `582764 aura_amount e1 #1`, `582764 aura_duration_ms #2`) are regenerated with
  `conformance.py ledger`; their quotes and indexes are unchanged.
- Finished classes regenerate unchanged: none lists `code_rank_chains` and none reads `$spi` (snapshot check of the
  source stage).
- Tests: `test_classes` `CodeRankChainTest` (Echo chain and SpellLevels, reached rank by level, invalid declarations,
  header overlap, no finished class declares a chain), `test_passives` `CodeRankChainTargetTest`, `test_tooltip`
  (`$spi` against `$SPI`, embedded code-chained rank).
