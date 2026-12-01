# 1396. A short rerun screens the finished classes

- Status: accepted (provisional number, renumbered at merge)
- Date: 2026-12-01
- Decided by: the owner (budget of 1,500 trials per rate family and the go to build the screen as tooling only,
  2026-12-01) and the mentor of this work (design and plan rulings)

## Context

ADR 1392 reruns every finished class in one command; its first measured run took 82.0 min for 29,113 cases. Rate
families, `proc_rate` labels and `behaviour_hit_ratio` labels with a `rate`, are each sized for their long-form
interval over many parts: 167 families and 11,473 of the 29,113 cases at this tree (derived from the generated
manifests).

Owner rulings, quoted from `.agents/plans/faster-test-execution/design.md`:

- "After the measured experiment (`low-n-screen/results.md`: Necromancer gameplay 239.9 s long, 110.0 s at 500 trials
  per rate family, 122.3 s at 1,500; injected regressions flagged 5 of 7 and 7 of 7), the owner chose the budget of
  1,500 trials per rate family and gave the go to build the screen as tooling only (generator and judge; no change to
  code the game server runs)."
- Phase 2 is a regression screen only; counts of record keep the long method.
- The scheduled full run of all finished classes is weekly, not nightly.

## Options

- Long rerun only (ADR 1392): every engine change pays the full rerun.
- The roll observer (parked by the owner on 2026-12-01): hooks in the game code that read or force each roll; its
  commit stays unbuilt and unpushed.
- A short rerun: the same generated scenarios, of which each screened rate family keeps only its first whole parts,
  about 1,500 trials, judged against the count of record; a flagged family is rerun in its long form. No game code and
  no generator output change.

## Decision

The short rerun. The plan, the judge, the flag rules and the confirmation verdict are built; the
`conformance.py rerun --short` option that runs them comes in a later change and will be recorded here.

- `procs.attempt_trials(entry)` gives the trials of one attempt of a class-file proc entry: the strikers of an avoided
  proc, else `trials_per_attempt` (1 by default). `proc_plan` calls it; the generated scenarios do not change.
- `short.py` (new) plans the screen from a generated manifest:
  - A rate family is the set of entries with a scenario file that carry one rate label, in manifest order. The trials
    of one part are `part_attempts` x `attempt_trials` of the one non-delta, non-status class-file entry whose
    `procs.entry_proc_label` equals the label (matched by label, not by aura, so a cast and an avoided entry of one
    aura are two families), or `trials` (casts per arm) for a rate hit ratio.
  - Kept parts: round-half-up(`SHORT_BUDGET` 1500 / part trials), at least 1, at least 2 for a pooled hit ratio with
    two parts or more, at most the family's parts. Whole parts only, part 1 first: it holds the baseline and control
    arms.
  - A family stays long, first match: `no_proc_entry`, `ambiguous_trials` (no or several class-file entries carry the
    label), `missing_parts` (fewer entries than `parts`), `shared_entries` (an entry holds a check other than the
    rate's and `proc_energize_amount`, which rides along), `miss_exclusion` (the proc model's miss exclusion would
    alert on a healthy server with one part), `small_delta` (a hit ratio stating a bonus of at most `bonus.POINT_BAND`
    2.0 points, which a short run cannot tell from a total breakage; owner question, long by default),
    `within_budget` (the kept parts are all the parts).
  - `short_manifest` drops the parts after the kept ones and adds a top-level `short_rerun` block: `budget`, per
    screened family `check`, `parts`, `kept`, `part_trials`, `keys` of the kept parts, and `unchanged` (label to
    reason). Kept entries are the long ones, so their `sha256` stays valid; a short manifest is never shortened
    again. `confirm_manifest` keeps every part of the named families and nothing else; `family_labels` names the
    labels a family's entries hold.
- The judge scales its own minimums: `compare.evaluate` passes the manifest through `short.scaled_manifest`, which
  returns the manifest itself when it has no `short_rerun` block. Otherwise, in an in-memory copy, every model of a
  screened family's entries reads `parts` = kept, the family's proc model reads `minimum_trials` =
  max(1, minimum x kept // parts) and loses its `residual` key, so a screened residual family is judged at the banded
  99% intervals instead of the residual z sized for the long form. No tolerance moves; `diff.py` does not change.
- `screen.py` (new) judges each screened family against the count of record. Record and short verdicts are matched on
  (label, check), not on the scenario, which for a pooled hit ratio joins the parts that ran; two verdicts for one
  (label, check) of a family on a side are refused. Per family, first match:
  - `cases`: a kept part failed or has no result; `one_side`: the label exists on one side only;
  - `alert`: the short verdict is `alert` and the record's is not;
  - `void`: the short status is outside the short run's quiet set (`ok` and `measured` for `proc_rate`, `ok` and
    `insufficient_trials` for a rate hit ratio, the statuses a smaller sample reads on a healthy server) and differs
    from the record's;
  - `shift` or `shift_not_judged`: `screen.shifted` says moved or cannot tell. A rate hit ratio is always tested,
    whatever the record's status, because its band judge reads a total breakage of a +3.0 family as
    `insufficient_trials` in most short runs: moved when |short - record| > hypot of the two `detail.bonus.half`
    99% half-widths + `FLOAT_EPSILON` (`diff` would use the deterministic tolerance). A `proc_rate` is tested only
    when its record is outside the quiet set (a chronic alert), through `diff.significance`; a conformant proc record
    relies on `alert`. No interval on a side and different values cannot be told, and flag;
  - otherwise `quiet`.
- Every other label is diffed as the long rerun diffs it, with two exceptions: the screened labels are judged by the
  rules above only, and a verdict carrying `linked_from` whose references name a screened label is compared on its own
  status on both sides, so a linked label turning from `closed` to `unmodelled` because the rate label reads
  `measured` is not listed. `compare/<generation>/screen.md` lists every screened family.
- A flagged family is confirmed by one fresh long-form run of all its parts, never a vote and never the screen's data.
  `screen.confirmation`, first match: `not_judged` when a part of the family failed or has no result; `confirmed` when
  one of the family's labels (the rate label and a riding energize label), matched on (label, check), exists on one
  side only, changes status, or moved: `shifted` is not `False` for a rate hit ratio (statistical, not the 1.0
  deterministic tolerance that lists `felsworn-all 707902 melee_crit` 50.46 to 49.31 between two runs of one tree),
  `diff.significance` says moved or not judged for the other checks; otherwise `not_confirmed`.
- Each screened family falls in exactly one category: `nothing_flagged` (quiet), or its confirmation (`confirmed`,
  `not_confirmed`, `not_judged`; a flagged family without a confirmation counts as `not_judged`). Nothing is reported
  as cleared: a `not_confirmed` family keeps the reason it was flagged for, and case failures (`cases`) and void
  checks (`void`, `one_side`) are told apart from the statistical flags.

## Consequences

- Without a `short_rerun` block nothing changes: `scaled_manifest` returns its argument
  (`test_a_manifest_without_the_short_block_is_judged_unchanged`), and generation stays byte-identical, guarded by
  `snapshots.py check` of every finished class in the source stage.
- At this tree, the generated manifests of the nine finished classes (10 generations) hold 167 rate families: 138 are
  screened and 29 stay long; the short manifests keep 1,741 rate parts and 19,381 of 29,113 cases. For Necromancer the
  plan equals the measured experiment's (27 families, 2,175 cases). Derived with a read-only script on the manifests
  of a full rerun of this tree.
- At 99% per test, about 1% of screened families flag on a healthy server: 1.4 to 2.6 flags per nine-class pass of
  138 families, from the nominal 1.0% to the experiment's pooled 1.9% per family. A flag costs a long-form run, never
  a verdict.
- Limits: a short run sees small rate shifts less often than the long form (15% to 12% in about 3 runs of 4), a total
  breakage of a +3.0 to +5.0 crit family in 66% to 99% of runs (review-derived), nothing after the kept parts, nor a
  conformant proc record moving inside its band. Crit shifts were never injected in a measurement: that power is
  computed. A borderline real shift can read `not_confirmed`; void checks and case failures that do not repeat read
  `not_confirmed`. A linked label is compared on its own status. It never makes a count of record; the weekly long
  pass stays the net.
- Tests: `test_short.py` and `test_screen.py` (new),
  `test_attempt_trials_count_strikers_of_an_avoided_proc_and_trials_per_attempt_otherwise` and
  `test_a_short_manifest_judges_its_kept_parts_against_the_scaled_minimum` in `test_procs.py`,
  `test_a_short_pooled_family_is_judged_on_its_kept_parts` and
  `test_a_short_pooled_family_missing_a_kept_part_stays_unmeasured` in `test_compare.py`.
