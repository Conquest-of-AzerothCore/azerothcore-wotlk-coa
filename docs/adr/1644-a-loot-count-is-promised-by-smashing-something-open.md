# ADR 1644 — A loot count is promised by smashing something open

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** Barbarian conformance cycle 2, tool lane TL-B item T-1 (designs-2 batch C2-D, row 103); shared tool
  change under O-12
- **Extends:** [ADR 1378](1378-a-loot-count-is-a-state-read-promised-by-a-pocket-or-loot.md) (`loot_count` is a state
  read promised by its clause words)

## Context

- Barbarian Smash Lock 570122 ("Target a locked chest or item to smash them open!", row 103) is proved in game by the
  `smash_lock` `metric_delta` entry: a locked Steel Lockbox 4637 reads `loot_count` 0 without the cast and 1 after a
  real cast (`ok` at I-8, pair f3). The ledger row still grades it data: `loot_count` is a `STATE` read, and
  `coverage.STATE_PROMISES['loot_count']` (`pocket\w*|loot\w*|open\w*(?: \w+){0,2} locked`) does not match "smash them
  open".
- Grep of every `classes/*_clauses.json`: only `barbarian_clauses.json` has a clause with "smash" up to two words
  before "open".

## Options

1. Add `smash\w*(?: \w+){0,2} open` to the `loot_count` promise words.
2. A claim-scoped promise (`coverage.CLAIM_STATE_PROMISES`) on the Barbarian clause: that table takes only
   `casting`, and a ledger field for one clause hides a wording the table can name for every class.
3. Keep the row as data: the in-game proof would never count.

## Decision

Option 1. The words are opening words like the existing "open ... locked"; "smash" alone, or "smash" followed by
"opening" or by a comma, does not match. The row stays behaviour only in a learned or own-cast contrast (ADR 1378).

## Consequences

- Grading only: no generator reads `STATE_PROMISES` outside the `setup_only_after` contrast of a state metric, so
  `conformance.py generate` on the 18 class files (12-15, 17-21, 23, 25-31 and 19 with `--stack`) is byte-identical
  before and after (`diff -r`).
- Test (`test_coverage.py`): a learned `loot_count` read is behaviour for the Smash Lock clause, data for a plain
  "Smash the target" clause, for "Smash the target, opening a wound." and without the contrast.
- Barbarian row 103 (570122) moves from data to behaviour on the existing `smash_lock` verdicts.
