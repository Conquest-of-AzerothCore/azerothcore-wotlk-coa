# 1413. A kill condition clause is proven by a condition contrast

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-30
- Decided by: Reaper tool lane 1, mentor ruling M-r6-9 (c) (Reaper lot D claim 314); shared tool change under O-12
- Extends: ADR 0548 (`coverage.CONDITION_WORDS`)

## Context

Soul Harvester 804312 (claim 314): "After killing an enemy you generate $/10;359018s1 Runic Power every $t2 sec." Lot D
read it with a `setup_only_after` corpse kill (kill_runic_power 200 at 13.5 s, kill_runic_power_mid 100 at 5.5 s, ok in
both runs of prove-12). One corpse makes a kill in both phases impossible, so the contrast is `condition`, and
`coverage.promised_state` accepts a condition contrast only for a clause starting with `while`, `whenever` or `as long
as`; the claim stayed data.

## Options

- A learned contrast with a kill in both phases: needs a second corpse and changes nothing the claim states.
- Accept "after killing" as a condition start: the condition contrast reads the state without and with the kill, the
  talent known in both phases, the same semantics as "while" a condition holds.

## Decision

`coverage.CONDITION_WORDS` adds `after killing`. A `setup_only_after` condition contrast is behaviour for a clause
starting with "After killing", as for "While", "Whenever" and "As long as"; other clauses starting with "After" are
unchanged, and the effect claim of the same sentence still needs its own promised read.

## Consequences

- Tests (test_coverage.py): a condition-contrast `power` read proves an "After killing" clause; an "After 5 sec" clause
  stays data.
- Only the Reaper ledger has a clause starting with "After killing" (804311, checked over the eleven clause ledgers),
  so no finished-class coverage moves; no scenario changes, so no digest moves.
- Documented in `apps/coa-gameplay-test/conformance/docs/clause-ledger.md`.
