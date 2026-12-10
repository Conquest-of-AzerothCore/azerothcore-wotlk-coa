# 0003. Runemaster owner rulings Q-rm-1 to Q-rm-12

- Status: accepted (owner answers of 2026-12-06 on the Runemaster question page)
- Date: 2026-12-06
- Decided by: the owner, during the Runemaster (class 32) conformance pass
- Mentor rulings: M-1-4 (Q-rm-2), M-2-4 (Q-rm-3), M-4-6 (Q-rm-5), M-5-1 (Q-rm-6), M-8-1 (Q-rm-8), M-10-6 (Q-rm-10),
  M-14-2 (this record)

## Context

The Runemaster pass met twelve points that the rules in `docs/coa/class-conformance.md` and
`docs/coa/class-conformance-rulings.md` do not decide: a spell attribute the tooltip does not mention, a dormant
resource, five coefficients and a proc row the data lacks, a Runeblade recharge the server forced against the DBC, an
area cap that live ignores, a jump count, and which client texts to align. Each was put to the owner as a card (title,
tooltip, server measurement, live evidence, origins, options A/B, recommendation) on an artifact page. The cards and
answers are plan files (`.agents/plans/runemaster-conformance/questions/cards-m*.json`, `decisions.md` entries O-g,
O-h, O-i and C-52), which are gitignored; this ADR is their durable record. The expected-value order applied
throughout is the owner rule of 2026-11-30, live logs, then DBC values, then tooltip text
([Reaper ADR 0029](../reaper/0029-trust-order-live-logs-then-dbc-then-tooltip.md), proposed common ruling G-44 in
`docs/coa/class-conformance-rulings.md`).

## Decision

Each row is the owner's answer, what it changed in the repository, and the grouped fix of
[ADR 0004](0004-runemaster-server-fixes-f-1-to-f-21.md) that carries it.

| Card | Question | Answer | Effect | Fix |
|---|---|---|---|---|
| Q-rm-1 | Does Fracture `803018` break Runeshroud `500288`? | A, keep the DBC | None. Fracture carries `SPELL_ATTR1_ALLOW_WHILE_STEALTHED` in `Spell.dbc`, as in the live export of 2026-09-13; the player report #14927 is closed with this explanation. | none |
| Q-rm-2 | Are the Fire, Frost and Arcane Sigil resources (`500271`, `500285`, `500282`) abandoned? | A, dormant resource | None. No generator test for the sigils; one observation read (0 Fire Sigil after Smolder). | none |
| Q-rm-3 | SQL for Unleashed Flame Glyph `520097` direct hit 0.65 to 0.35 spell power? | A, authorized | `spell_bonus_data` row 0.35 direct, 0.1 periodic. | F-3 |
| Q-rm-4 | SQL for Primordial Pulse `520111` (0.3 spell power) and Hoarfrost `801104` (0.33 attack power)? | A, authorized | Two `spell_bonus_data` rows. | F-7, F-8 |
| Q-rm-5 | Runeblade recharge 5 s (DBC `SpellChargesCategory` 110) instead of 6 s (text)? | A, 5 s and the text realigned to 5 s | The server override of 6000 ms is removed; client description of the 11 ranks reads "5 sec recharge". | F-6 |
| Q-rm-6 | SQL row so that Sky and Stone `560053` procs? | A, authorized | `spell_proc` row for `560053`. | F-10 |
| Q-rm-7 | SQL for Frigid Blast `500118`, Ice `653217` and Arcane `653263` engraving coefficients? | A, authorized | Three `spell_bonus_data` rows. | F-14a, F-14b |
| Q-rm-8 | Power Engraving `500296` limited to 5 allies (one script binding)? | A, authorized | `spell_script_names` row and an aura script. | F-15 |
| Q-rm-9 | Primordial Pulse keeps hitting every enemy in the area (as live) and only the text "up to 5" changes? | A | No game change; the text gap goes to the PR list of Q-rm-12. | none |
| Q-rm-10 | Primordial Fury `806543`: Runeblade strikes 5 in all (DBC) or 6 in all (text, "5 additional")? | B, 6 in all | Server change against the DBC, see below. | F-21 |
| Q-rm-11 | SQL for Convergence `560241` (0.3 spell power, 0.2 attack power)? | A, authorized | One `spell_bonus_data` row. | F-17 |
| Q-rm-12 | Align the client texts that contradict the server in this PR? | B, list only | No text SQL in this PR; the text gaps are listed in the PR and fixed in a separate text PR. | none |

Q-rm-5 A is the only text change in this branch: `rev_20261206_04_runemaster_runeblade_recharge_text.sql`
(`coa_client_spell_description` rows for 707141, 707143-707148, 573444-573447).

### Q-rm-10 B is an owner exception to the DBC rule

Q-rm-10 B is an explicit exception to the owner rule of 2026-11-30 and to G-44, which make the server follow the DBC
when the text diverges. It is recorded as such and is not a precedent for other classes.

- DBC: `806543` Effect[2] is `SPELLMOD_JUMP_TARGETS` on Runeblade (class mask word 2 `0x40000`) with BasePoints 4,
  which `Spell::SelectImplicitChainTargets` (`src/server/game/Spells/Spell.cpp`) reads as a jump count that includes the
  primary target: five enemies in all while Primordial Fury lasts.
- Text: "causing Runeblade to strike up to $s3 additional enemies", `$s3` = 5, read as five additional, six in all.
- Live: no event of `806543` and no "Primordial Fury" line in the 186 indexed live logs. There is no live evidence on
  either side, so the order live, DBC, text would have kept the DBC.
- Ruling: six in all. The server raises Effect[2] BasePoints from 4 to 5 in `runemaster_primordial_fury_metadata`
  (`src/server/coa/AscensionRunemasterTalentMechanics.cpp`, the hook refuses any record that is not Runeblade's
  `SPELLMOD_JUMP_TARGETS`), and the class file records the same value in `effect_overrides` for `806543` effect 2
  (`apps/coa-gameplay-test/conformance/classes/runemaster.json`), so the generated expectations read 6.
- The client `Spell.dbc` keeps BasePoints 4; whether the client tooltip then shows "5" for `$s3` after the change is
  not checked against the client set.
- PR text: the description carries a "server against the DBC" line for `806543` next to the owner-ruling list.

### Q-rm-12 B: text gaps listed in the PR

The list the PR carries (mentor M-14-3, from M-13-4), none of it changed here:

- 424 Glacial Rune `807842` explosion: the text counts the per-level points twice (DBC 128.9 at level 60).
- 289 Smolder `502628`: text follows another effect order than the DBC.
- 257 / clause 23: "1.65" against a coefficient of 0.975.
- 103 Sky and Stone: "next 10 attacks" against an aura of 10 s without charges.
- `803785` Runic Tattoos: Water: `$?s500309[...Primordial Blast restores...]` is unconditional since F-20 (the energize
  does not need Frost Glyph); `$/2;s2%` shows 10% where `300581` `$s2` gives 250%.
- `502827` and `502834`: `$?s500309[ and generates a Glyph]` should test `92152`.
- Primordial Pulse (Q-rm-9 A): "to up to $520111i enemies inside" becomes all enemies inside; the server and live
  hit all of them.

Not on the list: the Q-rm-10 text (B chose the server value), the Q-rm-11 text (A chose the server data) and Runeblade
"6 sec" (aligned by Q-rm-5).

## Consequences

- The PR needs the `sql-change-authorized` label for the SQL of Q-rm-3, 4, 5, 6, 7, 8 and 11; the authorization of the
  task is the owner's answers above.
- A later change to any of these values updates this ADR or supersedes it with a new one; it is not rewritten.
- Q-rm-10 B changes game behaviour against the DBC without live proof. If a live log of `806543` shows five in all, the
  fix reverts through a new ADR that supersedes this decision, and `effect_overrides` for `806543` goes with it.
- No finished-class guard is touched: F-21 changes only Runemaster-owned files (mentor M-14-2).
