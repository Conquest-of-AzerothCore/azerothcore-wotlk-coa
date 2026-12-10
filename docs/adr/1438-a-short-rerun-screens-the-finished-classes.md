# 1438. A short rerun screens the finished classes

- Status: accepted (provisional number, renumbered at merge); owner question O-1 answered by ADR 1705
- Date: 2026-12-01
- Decided by: the owner (budget of 1,500 trials per rate family and the go to build the screen as tooling only,
  2026-12-01; more trials for low-chance proc families, 2026-12-01) and the mentor of this work (design and plan
  rulings, and this record); the 14.5 switch, owner question O-1, stays with the owner

## Context

After a shared engine change, section 14.5 of `docs/coa/class-conformance.md` (ADR 0591, ADR 1437) asks for the long
rerun of every finished class. Most of its time is rate families: scenarios repeated part after part to count a
chance by repetition.

Standing owner rulings (`design.md`, section 6). `design.md`, `short-rerun-design.md` (the "design" below) and
`low-n-screen/` live in `.agents/plans/faster-test-execution/`, which is gitignored and not in the repository; `C1`
and `C3` are two full long reruns of the measurement worktree (`.cache/phase1/control-1` and
`.cache/phase1/control-3-quiet`), also outside the repository.

- `design.md:270`: "Phase 2 is a regression screen only; counts of record keep the long method."
- `design.md:280`: "The scheduled full run of all finished classes is weekly, not nightly: the owner cannot afford a
  nightly run."
- `design.md:318-321`, owner decisions after the counter-reviews (2026-12-01, afternoon): "After the measured
  experiment (`low-n-screen/results.md`: Necromancer gameplay 239.9 s long, 110.0 s at 500 trials per rate family,
  122.3 s at 1,500; injected regressions flagged 5 of 7 and 7 of 7), the owner chose the budget of 1,500 trials per
  rate family and gave the go to build the screen as tooling only (generator and judge; no change to code the game
  server runs)."

The experiment (`low-n-screen/results.md`, Necromancer, one binary, nine runs, every quiet-machine gate passed):

- Gameplay stage, measured: long 239.864 s and 239.925 s; 1,500 budget 121.691 s and 122.910 s (2,175 of 3,734
  cases); 500 budget 110.737 s and 109.344 s. Ratio to the long mean 0.510 at 1,500 and 0.459 at 500 (derived from
  the measured times).
- Injected regressions (single draws, measured): at 1,500, 7 of 7 flagged (four -50%, two -20%, one -10%); at 500,
  5 of 7 (missed: `92122` -20%, `704724` -10%).
- False alerts: 0 of 74 live checks at 1,500 on identical code (measured); 8 of 422 family-windows = 1.90% pooled in
  virtual screens cut from the two long runs (derived).
- Nine-class rerun at 1,500: 36.6 to 38.2 min against 52.70 min (projection, superseded by the measurement: run
  S9-1 took 30.47 min, Consequences, Measured runs; additive model of `low-n-screen/protocol.md` 5.8). The design's
  own figure, about 30.6-32 min on `C3`'s phases before the parts this revision keeps long, is review-derived.

## Options

- **Long rerun only** (today, ADR 1437): every family runs every part; no screen error; costs the full time after
  each engine change.
- **The roll observer** (Phase 2 as first designed, D1-D7): parked by the owner, `design.md:314-315`: "The roll
  observer (Phase 2 as designed above, D1-D7) is parked: its commit `7c8e80fc98` on `feat/roll-observer-screen` stays
  unbuilt and unpushed. A statistical screen with no game code is tried first." It needs game-code seams.
- **The short rerun** (this ADR): the same scenario files with fewer whole parts per rate family, judged against the
  count of record, flagged families rerun in their long form in the same command; Python tooling only.

## Decision

The short rerun, `conformance.py rerun --short [--generated DIR]` (design sections 2-8, revised after
`counter-review-neon-short-rerun.md`). At this tree (derived, read-only scan of the generated manifests of a full
rerun of this tree, `C1` in the plan): 167 rate families, 138 screened, 29 not (24 `within_budget`, 3 `small_delta`,
2 `miss_exclusion`); a short pass runs 19,393 of 29,113 cases. Of the 31 screened proc families stating less than
15%, all banded, the budget by chance gives 7 (all at 10%) their scaled target: 12 more kept parts and cases, and kept
rate trials 246,966 to 254,221 (x1.029; Necromancer 39,935 to 40,931, x1.025). 8 keep 1,500 because the scaled target
flags a 20% drop no more often (`no_power_gain`), 16 because their short judge path is not modelled
(`power_not_modelled`). The 4 unbanded proc families below 15% run every part at either budget (`within_budget`).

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
  - Budget by chance (owner, 2026-12-01; sized by detection power after the T3 review): at 1,500 trials a 20%
    relative drop of a 15% chance is flagged by one short run in 77.6% of runs but a 5% one in 19.7%. A proc family
    stating p < 0.15 (`chance_pct` / 100, the rate the judge compares against) has a scaled target `chance_target` =
    ceil(1500 x ((1 - p) / p) / (0.85 / 0.15)) trials, kept as the fewest whole parts reaching it, ceil(target /
    part trials). `family_target` computes with `drop_detection` (the judge's rule: Wilson 99%, then
    `compare.banded_rate` for a banded model; a `most_procs_per_trigger` model is judged without the band) the chance
    that one short run flags a 20% relative drop on the kept parts at 1,500 and at the scaled target, and takes the
    scaled target only when it flags the drop more often (`scaled_by_chance`); otherwise the family keeps 1,500
    (`no_power_gain`: at 5% a banded model's band absorbs the drop at the scaled target). A banded family keeping 10
    parts or more at either budget is judged by the between-part t interval, which `drop_detection` does not model:
    it keeps 1,500 (`power_not_modelled`) and no figure is recorded for it. A chosen target reaching the long trial
    count keeps the family long (`chance_budget`). Families at 15% or more and rate hit ratios keep 1,500 and the
    rounding above.
  - A family stays long, first match: `no_proc_entry`, `ambiguous_trials` (no or several class-file entries carry the
    label), `missing_parts` (fewer entries than `parts`), `shared_entries` (an entry holds a check other than the
    rate's and `proc_energize_amount`, which rides along), `miss_exclusion` (the proc model's miss exclusion would
    alert on a healthy server with one part), `small_delta` (a hit ratio stating a bonus of at most `bonus.POINT_BAND`
    2.0 points, which a short run cannot tell from a total breakage; owner question, long by default),
    `chance_budget` (the chosen chance target reaches the long trial count), `within_budget` (the kept parts are all the
    parts).
  - `short_manifest` drops the parts after the kept ones and adds a top-level `short_rerun` block: `budget`, per
    screened family `check`, `parts`, `kept`, `part_trials`, `target` (the chosen trials), `target_reason`,
    `scaled_target`, `power_at_budget`, `power_at_scaled` (`null` where not computed), `kept_trials`, `keys` of the
    kept parts, and `unchanged` (label to reason); `screen.md` and `rerun.json` show the target and kept trials from
    it without recomputing them. Kept entries are the long ones, so their `sha256` stays valid; a short manifest is
    never shortened again. `confirm_manifest` keeps every part of the named families and nothing else;
    `family_labels` names the labels a family's entries hold.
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
- Every other label is diffed as the long rerun diffs it, with two exceptions: the screened (label, check) pairs are
  judged by the rules above only (a verdict carrying a screened label under another check is diffed like any other
  label), and a verdict carrying `linked_from` whose references name a screened label is compared on its own status on
  both sides, so a linked label turning from `closed` to `unmodelled` because the rate label reads `measured` is not
  listed. `compare/<class_name>-<generation>/screen.md` lists every screened family, `impact.md` the other labels.
- A flagged family is confirmed by one fresh long-form run of all its parts, never a vote and never the screen's data.
  `screen.confirmation`, first match: `not_judged` when a part of the family failed or has no result; `confirmed` when
  one of the family's labels (the rate label and a riding energize label), matched on (label, check), exists on one
  side only, changes status, or moved: `shifted` is not `False` for a rate hit ratio (statistical, not the 1.0
  deterministic tolerance that lists `felsworn-all 707902 melee_crit` 50.46 to 49.31 between two runs of one tree),
  `diff.significance` says moved or not judged for the other checks; otherwise `not_confirmed`. A confirmation
  that holds no verdict of the family's labels is `not_judged`, never `not_confirmed`.
- Each screened family falls in exactly one category: `nothing_flagged` (quiet), or its confirmation (`confirmed`,
  `not_confirmed`, `not_judged`; a flagged family without a confirmation counts as `not_judged`). Nothing is reported
  as cleared: a `not_confirmed` family keeps the reason it was flagged for, and case failures (`cases`) and void
  checks (`void`, `one_side`) are told apart from the statistical flags.
- `rerun --short` (`rerun.py`) needs a count of record for every selected generation: otherwise it refuses before
  anything runs, with one `rerun:` line on stderr naming the generations, exit 2 and no `rerun.json`. Every compare
  directory of a short rerun and of its confirmation run gets a `.short-rerun` marker before its compare starts, so a
  stop before `screen.md` is written still marks it. A record directory holding that marker or `screen.md`, or under
  `confirm/compare/`, is refused as a record, with or without `--short`. It generates (or, with
  `--generated DIR`, takes `DIR/<generation>/manifest.json` and its scenario files), writes
  `short/<generation>/manifest.json`, runs `verify_all.py` once on all short scenarios, compares each
  generation on its short manifest and screens it against its record. Failed and missing keys of a screened family
  count as that family's problems, not as the generation's.
- The confirmation runs in the same command: every part of every flagged family of every generation, from the same
  generated files (`confirm/<generation>/manifest.json`), in one more `verify_all.py` run (`confirm/verify-all/`),
  then one `compare` per generation with flags. A confirmation run on another worldserver build stops the command
  (exit 2) and its flagged families could not be judged.
- Output and exits. A generation's state, first match: `error`; `incomplete` (failed or missing cases outside the
  screened families, a family flagged for `cases` whatever its confirmation, a family that could not be judged, or
  batch failures of the short run, or of the confirmation run for a generation it confirmed);
  `review` (an unintended listed change of another label, or a confirmed family); `clean`. Exits unchanged
  (`RERUN_EXITS`): 0 clean, 1 review or incomplete, 2 failed. Each rate family falls in exactly one category (`nothing
  flagged`, `flagged and confirmed`, `flagged and not confirmed` with its case failures and void checks, `could not be
  judged`, `not screened (long form run instead)`); a generation whose short compare ended in `error` counts every
  screened family as could not be judged, and a judgement error after a compare that exited 0 (another class in the
  record, two verdicts for one pair, scenario drift) is named `short judgement error`. Each generation line gains its
  screened, flagged, confirmed, not confirmed, could-not-be-judged and not-screened counts (an `error` generation: its
  screened families that could not be judged, with why, and its not-screened count); `note:` lines name case failures
  and void checks not reproduced and families that could not be judged, with why; one `SHORT:` line states the
  categories and ends with the confirmation's case count or `no confirmation run`. `rerun.json` keeps schema 1 and its
  keys and adds `short` and per-generation `screen`.
- Rule 14.5 is not switched here (plan T6, owner questions O-1, O-4, O-5). Until the owner decides O-1, `rerun
  --short` does not replace the long rerun that 14.5 prints and asks for.

## Consequences

The status on unchanged code. The command currently ends `RERUN: REVIEW`, exit 1, on unchanged code: labels outside
the screen differ from the record as they do between two long runs. Measured: run W (Necromancer) 22 unintended
listed changes; run S9-1 (nine classes) 13 to 63 per generation, plus 4 generations `incomplete` from failed cases;
the long rerun `C3` against its own records 11 to 59 per generation it diffed (`rerun.json` of each run). What to read
is the `SHORT:` line: `flagged and confirmed` is the screen's regression signal; then the `incomplete` generations
with their `note:` lines, and `impact.md` set against the long-vs-long noise. Exit 0 does not prove the absence of a
regression (limits below, item 1).

Limits, in plain terms (design 10); the planned weekly long pass would be the net for all of them, and it is not
installed (`docs/coa/class-conformance.md`, rule 14.5):

1. Small rate shifts. Chance that one short run flags a 20% relative drop of a proc chance (derived by
   `short.drop_detection`: exact binomial through `compare.rate_judgement` and `compare.banded_rate`, Wilson 99%, a
   record reading `ok`; the between-part t interval of a banded family keeping 10 parts or more is not modelled):

   | stated chance | 1,500 trials | scaled target, no band | scaled target, banded |
   |---|---|---|---|
   | 15% | 77.6% | 77.6% (1,500) | 77.6% (1,500) |
   | 10% | 52.4% | 77.3% (2,383) | 77.3% (2,383) |
   | 8% | 36.1% | 78.5% (3,045) | 78.5% (3,045) |
   | 5% | 19.7% | 77.2% (5,030) | 8.8% (5,030): the family keeps 1,500 |
   | 5% halved to 2.5%, banded | 99.4% | | |

   "30% to 27%" is flagged in 49.0% and "40% to 35%" in 92.4% of runs at 1,500 trials, a healthy family in about
   1.0% (derived). The long form judges a banded family with a `residual` key at its residual z (3.481 in `C1`),
   another banded family with 10 parts or more by the between-part t interval (not modelled). For the 31 screened
   proc families of `C1` stating less than 15%, all banded, at their own trial counts (derived; a range covers the
   families whose figure the function computes):

   | chance | families (`target_reason`) | long form flags the drop | one short run, 1,500 (before) | after this rule |
   |---|---|---|---|---|
   | 10% | 7 (`scaled_by_chance`) | 99.5% to 100.0% (5 of 7) | 41.5% to 66.8% | 77.9% to 88.0% |
   | 10% | 8 (`power_not_modelled`) | 99.9% to 100.0% (3 of 8) | 52.8% to 53.7% (7 of 8) | unchanged |
   | 10% | 3, one part of 8,960 trials (`no_power_gain`) | 100.0% | 99.4% | unchanged |
   | 8% | 3 (`power_not_modelled`) | 93.3% and 96.8% (2 of 3) | 34.7% and 35.2% (2 of 3) | unchanged |
   | 6% | 1 (`power_not_modelled`) | 27.3% | 26.4% | unchanged |
   | 5% | 5 (`no_power_gain`) | 4.2% (1 of 5) | 27.2% to 27.5% | unchanged (5.2% to 5.4% at the scaled target) |
   | 5% | 4 (`power_not_modelled`) | 4.0% and 31.9% (2 of 4) | 19.1% to 20.5% (3 of 4) | unchanged |

   At 8% and 10% the long form flags a 20% drop that one short run can miss: after this rule a scaled 10% family
   misses it in 12.0% to 22.1% of short runs, a 10% family left at 1,500 in 46.3% to 47.2%, an 8% family in 64.8% to
   65.3% (where computed). At 5% and 6% the band absorbs most of the drop in the long form too (4.0% to 31.9% where
   computed); a short flag that the long form does not repeat reads `flagged and not confirmed`. The 16
   `power_not_modelled` families (3 keep 10 parts or more at 1,500, 13 would at the scaled target) keep 1,500 until
   the between-part path is modelled. Only a long rerun catches the drifts one short run misses; the weekly one is not
   installed.
2. Rate hit ratios keep the 1,500 budget: a family stating +3.0 or +5.0 crit or hit points that breaks completely is
   caught by one short run in 66% to 99% of runs, a halved +3.0 bonus in only about 16% to 23% (review-derived,
   normal approximation); families stating +2.0 or less are not screened.
3. Anything after the kept parts: late power exhaustion, stack or charge wraparound, rare failures in later parts.
4. A proc record at the edge of its band: a conformant record is compared with the tooltip, not with itself, so a
   move from one edge of the band to the other is not flagged.
5. Crit shifts were never injected in a measurement (no crit-chance op in `SPELL_MOD_OPS`); the crit rule's power is
   computed, not measured.
6. A borderline real shift that flags by chance and stays under the long form's own detection reads `flagged and not
   confirmed`, as a single long rerun would miss it.
7. Void checks and case failures that do not repeat read `not confirmed` and are named; a case failure still leaves
   its generation `incomplete` (exit 1).
8. No generation without a record can be screened: refused, exit 2.
9. Families not screened (`flat_chance_rate`, `cooldown_reset_rate` and the 29 above) cost their full time; the budget
   by chance adds none at this tree (the same 29; no chosen target reaches a long trial count).
10. It is never a count of record; its compare outputs are refused as records.
11. A linked derivative label is compared on its own status; its flip that only mirrors a rate label reading
    `measured` is not listed; the rate label itself is screened.
12. Families with zero-hit parts can void by chance; each void costs its long form as confirmation (Necromancer
    `300958 frozen_crit_rate` voided in runs W and M and not in S9-1; in W its 260-part long form was the whole
    confirmation, 55.674 s of gameplay; measured).

Further consequences:

- Expected false flags: about 1% per screened family, 1.4 to 2.6 per nine-class pass of 138 families at 1.0% to 1.9%
  (derived); a flag costs confirmation time, never a verdict. Confirmation cost about 1.5 min per pass with one or
  two flags (review-derived; measured 60.99 s in run W with one flag, 65.404 s in S9-1 with two).
- Rule 14.5 (design 11, plan T6, not started without the owner's go): the source stage would print
  `conformance.py rerun --short --records <count-of-record map>`, with the weekly long `rerun` as the safety net and
  counts of record on the long method. Preconditions, both owner questions: a count-of-record map naming all 10
  generations at a fixed path (O-4; `FT/.cache/phase1/records/records.json` names 5 of 10 today, read), and who runs
  the weekly long pass and where it is recorded (O-5).
- Owner questions with the default the plan builds: O-1 the 14.5 switch [not done]; O-2 D6's five reruns do not bind
  this screen [one fresh long run, no vote]; O-3 the three +2.0 hit-ratio families stay long [long]; O-4 [none, T6
  waits]; O-5 [none, T6 waits].
- Not verified (design 13): whether the true false-flag rate per screened family is nearer 1.0% or 1.9%; that
  streamed families' per-part isolation checks behave the same with fewer parts; whether
  `C3` ran on a quiet machine (start load 9.32); the review-derived hit-ratio power figures and miss-exclusion alert
  shares; the power of the between-part t interval (16 `power_not_modelled` families and 14 long forms of the table
  above);
  that `bonus.expected` equals the manifest's `expected_delta` for every rate hit ratio.
- Measured runs, 2026-12-01, all on one worldserver binary (sha256 `59a393e6...cf5`), tree `c29d250694` (this
  branch merged into the measurement worktree), simulated clock, 4 gameplay jobs, each started after a passed
  quiet-machine gate; the records are the `C3` compare outputs. Run outputs: `.cache/short-rerun/runs/<run>/` of the
  measurement worktree (not in the repository).
  - Run W, Necromancer, unchanged code, `--class 23 --short` (measured): main gameplay 122.746 s against 241.353 s,
    the mean of five same-day long Necromancer gameplay stages (ratio 0.509); main plus confirmation gameplay
    178.420 s (0.739). Total `seconds` 237.078 for 2,176 cases, with a 260-case confirmation; no same-day long
    Necromancer rerun gives a total to compare. 1 family flagged (`300958 frozen_crit_rate`, void), not confirmed.
    Status `review`, exit 1, from 22 unintended labels outside the screen.
  - Run M, Necromancer with seven injected rate regressions (measured): 6 of 7 flagged and 6 confirmed; missed
    `704724` at -10% (reference chance of an alert 0.483). The four -50% families flagged `alert` and were confirmed.
    Total `seconds` 245.281, confirmation 700 cases.
  - Run S9-1, nine classes, `--short` (measured): total `seconds` 1828.288 (30.47 min) against 2914.967 (48.58 min)
    for the long `C3`, ratio 0.627; main gameplay 1596.407 s against 2724.627 s, ratio 0.586. `C3` itself started at
    load 9.32 (not verified as quiet), so these ratios may be optimistic. 19,393 cases against 29,113. 2 families
    flagged, both Felsworn (`300490 proc_rate` alert, `300489 crit_energy_half` shift), neither confirmed
    (confirmation 385 cases, all passed). 4 failed cases set 4 generations `incomplete`; their cause is the lane leak
    of the Cultist ritual case `804777` (an unowned summon left in combat on the lane), which predates this branch and
    also failed one case of `C3`; no kept part of a screened family is involved. Two `e0` labels outside the screen
    moved `closed` to `unmodelled` (templar `520017`, sun_cleric `680663`); not investigated.
  - Plan pass rules: R_total <= 0.80 passed (0.627); the flag caps passed (W 1 of at most 3, M 1 unmutated of at most
    2, S9-1 2 of at most 7); the plan's rule of no vocabulary change failed in S9-1 (the two `e0` moves above).

Built and guarded:

- Without `--short` and without a `short_rerun` block nothing changes: `scaled_manifest` returns its argument
  (`test_a_manifest_without_the_short_block_is_judged_unchanged`), a long rerun writes the same `rerun.json` keys
  (`test_a_long_rerun_json_keeps_its_keys`), and generation stays byte-identical, guarded by `snapshots.py check` of
  every finished class in the source stage.
- Tests: `test_short.py`, `test_screen.py` and `ShortRerunTest` in `test_rerun.py` (new),
  `test_attempt_trials_count_strikers_of_an_avoided_proc_and_trials_per_attempt_otherwise` and
  `test_a_short_manifest_judges_its_kept_parts_against_the_scaled_minimum` in `test_procs.py`,
  `test_a_short_pooled_family_is_judged_on_its_kept_parts` and
  `test_a_short_pooled_family_missing_a_kept_part_stays_unmeasured` in `test_compare.py`.
