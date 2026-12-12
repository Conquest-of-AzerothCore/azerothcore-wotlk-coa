# ADR 1532 — A volley proc can judge short volleys on their logged trials

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-03
- **Decided by:** Knight of Xoroth mentor ruling M-11-A2 (tool item T10-1); shared tool change under O-12
- **Extends:** ADR 1531 (`taken_hit` `volley_icd`)

## Context

- Lot E7b ran the 92104 and 704971 volley entries (claims 5 and 136). Their volleys logged 8 to 10 of 10 strikes,
  and the judge refuses any volley that did not log all k trials, so both entries stayed unmeasured in both runs
  (`lot-e7b/questions.md` Q1). The cause of the missing logs is not proven.
- A strike that did not log either did not roll, which can only make "at most 1 event per volley" more likely and so
  the residual test more conservative, or it rolled unseen, and an event from it still counts against "at most 1".
  A short volley can therefore produce an alert, never a false ok.

## Considered options

1. Keep refusing short volleys: claims 5 and 136 stay unmeasured on a measurement gap.
2. Judge every volley on the trials it logged and recompute the residual odds from those counts (M-11-A2). Chosen,
   behind an opt-in key so that an entry without it keeps the ADR 1531 judge.

## Decision

- `volley_icd` takes `"logged_trials": true`. The generated steps are unchanged; the model carries the flag and the
  rule states the logged-trials judge.
- Judge: each volley's trial gain n_v is its logged trials. A gain below 0, above k or not a whole number is
  unmeasured (the read counted something other than the striker's strikes). From the logged counts and the tooltip
  chance p, P(every volley <= 1 | no cooldown) = prod_v [(1-p)^n_v + n_v p (1-p)^(n_v-1)] and
  P(no event) = prod_v (1-p)^n_v; both must be under 0.001 (`VOLLEY_RESIDUAL`), else unmeasured with both figures.
  A volley with n_v = 0 adds a factor 1, so it adds nothing to the odds. The product runs over every judged volley,
  the inside volleys included: without a cooldown every logged strike rolls on its own.
- The other rules stay: more than 1 event in a volley alerts, no volley with 1 event alerts, an event in an inside
  volley after its volley gave one alerts, and the block guards and the aura read keep their unmeasured cases.

## Consequences

- E8b can re-run the E7b p8 entries (`lot-e7b/procs_p8.json`) with `"logged_trials": true` added to their
  `volley_icd`. If they still fail on the measurement, 5 and 136 become status 3 with three designs written.
- Entries without the key are unchanged; no finished class sets `volley_icd`, so finished classes regenerate
  byte-identical.
- Tests: `test_taken_hit_volley.py` `TakenHitVolleyLoggedTrialsTest` (steps unchanged by the key, the per-volley
  formula, seeded short volleys ok, a mutant without the cooldown alerts on short volleys, too few logged trials or a
  count above k unmeasured).
