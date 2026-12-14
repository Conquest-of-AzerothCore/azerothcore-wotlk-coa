# 1706. Fixture rows of a finished class's streamed text change

- Status: accepted
- Date: 2026-12-14
- Decided by: the owner, 2026-12-14
- Related: ADR 0580 (amended by this ADR), ADR 0583

## Context

ADR 0580 makes `conformance/fixtures/classes/` byte copies of the Templar and Necromancer class files. A class-file
edit no longer changes a tool test outcome, and a fixture changes only for a format change of the live files.
`docs/coa/class-conformance.md` 14.2 lists the fixtures as owner-owned, and 14.3 asks for a shared ADR draft before
an owner file changes.

Two tool paths still read the live `coa_client_spell_description` SQL (`streamed.py`, default `SQL_UPDATES`) while
they use the frozen fixtures:
- `test_ledger.py` `ClassLedgerTests` builds the Templar and Necromancer ledgers from the fixture class files. It
  takes each streamed spell's text basis from the fixture ledger by SQL file name (`templar_bases`).
  `ledger.spell_entries` raises `ValueError` for a streamed spell without a basis.
  `test_streamed_spells_carry_their_text_source` then requires `text_source` on exactly the spells the live SQL
  streams.
- `tooltip.Records.field` reads `streamed_field` with the live SQL. A fixture generation therefore checks each
  behaviour `quote` against the live streamed text (`behaviours.py:151-152`).

A new streamed text for a Templar or Necromancer spell therefore forces a content edit of the fixtures. The first
such edit is 4e337bfad5 (#15657, Mindless Fury 805674). The owner ruled on 2026-12-14 to keep the 10% spell haste
and fix the text. The commit added the new SQL file's `text_source`, the `dbc_clause` and the streamed clause words to
`fixtures/classes/necromancer_clauses.json`, and the two streamed quotes to `fixtures/classes/necromancer.json`. No
ADR came with it. The fixture history (`git log -- apps/coa-gameplay-test/conformance/fixtures/`) holds no earlier
content edit: every other streamed row of these two classes predates the copies.

## Considered options

1. Revert the fixture edit alone. Not possible: `ClassLedgerTests.setUpClass` raises for 805674, and a fixture
   generation that reaches 805674 refuses its quotes.
2. Amend ADR 0580: when a pending SQL file streams the text of a spell in a fixture class, the fixture rows of that
   spell follow it (`text_source`, the clause words, `dbc_clause` and the behaviour quotes) in the same commit, with a
   14.3 note in the PR. No tool change. This is the branch's current state.
3. Decouple the tests: the fixture tests read a frozen copy of the streamed SQL, as of the fixtures. That means
   `ledger(..., updates=...)` and `streamed_texts(updates)` in `test_ledger.py`, and the same directory for
   `tooltip.streamed_field` under `fixture_generate`. The fixtures then stay byte-frozen, and 4e337bfad5's fixture
   hunks are reverted. The live ledger keeps its own coverage (`coverage.require_text_sources`). This is a tool-test
   change and needs the tool note of 9.7.

## Decision

Option 2. When a pending SQL file streams the text of a spell in a fixture class, the fixture rows of that spell
follow it in the same commit: `text_source`, the clause words, `dbc_clause` and the behaviour quotes, and nothing
else. The PR carries the 14.3 note. This amends ADR 0580, whose format-change rule stays in force for every other
fixture edit. The fixture hunks of 4e337bfad5 stand.

## Consequences

- Each text ruling on a finished fixture class edits the owner-owned fixtures, and the frozen copies drift from the
  class files' state at the copy by those rows.
- No tool test changes. Option 3 stays available as a separate tool change if such text rulings become frequent.
