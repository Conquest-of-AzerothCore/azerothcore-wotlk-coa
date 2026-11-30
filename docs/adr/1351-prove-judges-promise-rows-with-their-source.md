# 1351. prove judges a promise_of row with its source clause

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-11-27
- Rulings: G-39; Ranger flow a2 gap G3; extends ADR 0707 and ADR 0121

## Context

`promise_of` (ADR 0707) lets a clause such as "Does not stack with similar effects." take the state its earlier
clause names. `prove` judges only the ledger rows whose labels all run, and `clause_coverage` refuses a row whose
promise source is not an earlier entry of the judged list (`require_promise_sources`). A prove of a "does not stack"
entry never runs the source clause's value labels, so a `promise_of` row could not be proven: the source was missing
from the judged list, and `prove` stopped after the runs without writing a fragment. The a2 author therefore left
`promise_of` out, and Wild Blessing 681539, Battle Screech 706399 and Defense of the Ancients 705094 came out `data`.

## Decision

- `prove_ledger.ledger_evidence` puts each row's promise source in front of the judged rows as a `no_claim` entry
  (spell and text only), unless the source is itself a judged row. The source gets no evidence and no fragment row.
- A fragment row keeps its `promise_of`.
- `ledger_rows` checks the promise sources against the whole ledger, so a wrong source is refused before any run.

## Consequences

- Prove WT/.agents/plans/ranger-conformance/tool3/prove-01 (2 runs, exit 0, 9 ok each run, a working ledger with
  `promise_of` on the three rows): 681539 (claim 181) and 705094 (claim 234) come out `behaviour`; 706399 (claim 220)
  stays `data`, because its source "increasing their attack or spell power" does not name the attack power its
  no_stack reading measures.
- Prove output only: generation, the snapshot digests and the audit are unchanged.
- Mutant: without the source entries the judged rows are refused ("no earlier clause"), as before the change.
- Tests: `test_prove.PromiseOfRowTests`.
