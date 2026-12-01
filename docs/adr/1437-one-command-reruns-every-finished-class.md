# 1437. One command reruns every finished conformance class

- Status: accepted (provisional number, renumbered at merge); supersedes the four per-class commands printed by ADR
  0591 (its decision to print, never to fail, stays)
- Date: 2026-11-30
- Decided by: the mentor of this work, on the shared ADR draft and tool note (`docs/coa/class-conformance.md` 14.3)

## Context

ADR 0591 makes the source stage print, for each finished class and generation, four commands: `generate`,
`verify_all.py --stages build,gameplay --scenario <dir>/scenarios/*.json`, `compare` and `diff`
(`tools/check_source.py`). Run per class, each generation pays its own build check, server startups and queue tail,
and the gaps between runs are unexplained. The sum of the gameplay wall times of the latest full run of each of 8
finished classes (Ranger not included) is 6,764 s = 112.7 min for 26,833 cases under shared load (read from the
rerun anatomy study, table 1, measured from the `gameplay.json` files on disk); derived, 4.20 min per 1,000 cases.
The design (`.agents/plans/faster-test-execution/design.md`, section 5 Phase 0) asks for one command that reruns
every finished class in one invocation and records its wall time and the machine load, so later phases can be
compared with it.

At this tree `snapshots.py` lists 9 finished classes (Ranger included) and 10 generations (the Templar has `all` and
`stack`). Three facts read in the code decide the shape:

- `compare` accepts results holding other classes' cases. `load_runs` walks only the manifest's entries and opens
  `gameplay/exploratory/<entry key>`, falling back to a scenario hash index; other folders are never loaded, so their
  builds cannot trigger `BuildMismatch`. Keys start with `conformance-<class name>-`; the committed digests
  (`snapshots/*.json`, the `scenarios/` files of the 10 generations) list 29,113 scenario files, all distinct.
- Oversized command line: `fits_command_line` in `tools/verify_all.py` was always true outside Windows, so every path
  went inline to `batch.py`. `getconf ARG_MAX` prints 2097152 here; the 29,113 absolute paths under
  `<worktree>/.cache/conformance/rerun/<stamp>/generated/<class>-<generation>/` come to 6,223,661 bytes with their
  terminating NUL bytes (computed from the digest file names for a 74-byte worktree path; the figure grows with the
  path). Derived: the single run would fail with "Argument list too long".
- `scenario_file` resolved every catalog row's path for every selected file: the catalog holds 5,498 rows, and a
  `Path.resolve()` took 23.3, 23.4 and 38.6 µs in three measurements here (shared load, 1-minute load average 15 to
  16 on 32 CPUs). Derived: 29,113 x 5,498 x 23.4 µs = about 62 min (about 103 min at 38.6 µs) before the first stage,
  outside `report.json` `seconds`. A hypothesis, not proved, is that this explains part of the gaps between chained
  class runs.

## Options

- Keep printing four commands per class: every class pays its own build check, startups and tail; no wall time is
  recorded.
- A shell loop over the four commands: the same costs, and no per-generation judgement against the count of record.
- A new `conformance.py rerun` subcommand, beside `cycle` (ADR 0655), that generates every finished generation, runs
  `verify_all.py` once, then runs `compare` and `diff` per generation. `check_source.py` only prints it.
- Make `check_source.py` run the rerun: rejected, it imports nothing from the conformance tool and ADR 0591 prints
  only.

## Decision

`conformance.py rerun [--class N]... [--records FILE] [--out DIR] [--gameplay-jobs N] [--gameplay-db-workers N]
[--settings FILE]` (module `rerun.py`, built on `cycle.tool`, `cycle.run_logged`, `cycle.verify_report` and
`cycle.head_sha`):

- It generates every generation of `snapshots.FINISHED_CLASSES` (or those of the given classes; an unfinished id is
  refused), reads the manifests, refuses duplicate scenario keys before the run, writes one `@` list file and calls
  `verify_all.py --stages build,gameplay` once with `--gameplay-jobs` (default `RERUN_GAMEPLAY_JOBS = 2`, the setting
  of every run behind the 112.7 min figure; stock MySQL fits two servers).
- Per generation it runs `compare` with the run's binary hash, counts verdicts, counts missing and failed cases, and
  calls `diff_directories` against the generation's count of record and `write_impact` in-process. `compare.py`,
  `diff.py` and the generators do not change: no tolerance moves.
- The records map is a JSON file `{"<class_name>/<generation>": "<compare output dir>"}`, relative paths resolved
  against the file's folder; unknown keys and directories without `verdicts.json` are refused before generation. A
  generation without an entry ends `no_record`; the tool never guesses a record.
- Entry states, first match wins: `error` (compare failure, `ScenarioDrift`, or a record `diff` refuses),
  `incomplete` (failed or missing cases, or batch failures in `gameplay.json` such as a worldserver that failed to
  start or stop), `no_record`, `review` (unintended listed changes), `clean`. The `VERIFY ALL: INCOMPLETE` of an
  exploratory-only run is the normal outcome and changes no state. Run status `failed` on a generate or verify stop,
  an `error` entry or an interrupt; `review` when any entry is not `clean`; else `clean`. Exits 0, 1, 2. A
  `verify_all.py` run without a gameplay result stops before `compare`.
- `<out>/rerun.json` (schema 1) holds total and per-phase wall time, cases, minutes per 1,000 cases, the gameplay
  settings, the `machine` block and every entry's state; it is written in a `finally` around generation,
  verification and comparison, so an interrupt there still leaves it (an interrupt while reading HEAD or creating the
  output directory, just before, leaves none). A refusal before generation (selection, records, `--out`) exits 2
  without it.
- `verify_all.py` changes that make a 29k-file selection practical: catalog paths resolved once per selection;
  oversized POSIX selections go through the `@FILE` list file (half of `ARG_MAX`, a deliberate conservative
  margin); `report.json` gains `machine` (load average, running worldservers and CPU count at start and end).
- Source stage: `check_source.py` prints the one command (`rerun_invocation`) instead of four commands per class;
  it stays advisory, as ADR 0591 decided.
- A written scaling protocol measured 2 and 4 simulated servers on Necromancer on 2026-11-30 (8 were not measured, see
  Consequences). `RERUN_GAMEPLAY_JOBS` stays 2 in this change; the first one-invocation rerun was run with
  `--gameplay-jobs 4`, and the default changes only in a later change.
- The gameplay runner can spread its simulated worldservers over the CPU's L3 cache groups: `batch.py --cpu-spread`
  (opt-in, Linux, simulated clock) reads the groups from `/sys/devices/system/cpu/cpu*/cache/index*/` (`level` 3,
  `shared_cpu_list`), keeps the CPUs the runner may use, orders them by lowest CPU and starts the worldserver of slot
  `k` with the affinity of group `k` mod the group count. `verify_all.py --gameplay-cpu-spread` passes it on the
  simulated clock and is refused with the real clock; `rerun` always passes it, and `rerun.json` records
  `cpu_spread` and each server's `cpu_affinity`. Fewer than two groups, another platform, an unreadable topology or a
  failed call to set the mask pin nothing. A failed restore of the runner thread's mask leaves that server pinned and
  the thread on the group, so later servers it starts for that slot inherit the mask (`cpu_affinity_error`). Neither
  failure fails the run. Only the test runner's own servers are placed: the game
  server's code, configuration and binary do not change.

## Consequences

- Tests: `test_rerun.py` (new; 15 tests with a fake runner, among them the mutant
  `test_an_unintended_status_change_needs_review`: a record `ok` against a run `alert` ends `review`, exit 1), the pin
  `test_results_holding_other_classes_cases_give_the_same_verdicts` in `test_compare.py`, and in
  `tools/test_verify_all.py` `test_scenario_files_resolve_each_catalog_path_once`,
  `test_posix_selections_beyond_the_argument_limit_pass_through_a_list_file`,
  `test_report_records_machine_state_at_start_and_end` and `test_worldserver_count_reads_process_names`; two tests in
  `tools/test_source.py` come with the source-stage change.
- A class without a usable archived verdict set ends `no_record` in the baseline run; that run, made on unchanged
  `origin/main`, becomes its regression reference for later reruns. It is not a count of record and changes none.
- The 112.7 min reference covers 8 classes and 26,833 cases, the one-invocation rerun 9 classes and 29,113 files: the
  two are compared by minutes per 1,000 cases. The measured wall time of the first one-invocation rerun is below.
- Scaling and L3 spread, on a Ryzen 9 5950X (32 CPUs, two chiplets, one 32 MiB L3 each), Necromancer (3,734 cases),
  measured on 2026-11-30 on a workstation kept quiet
  (`.agents/plans/faster-test-execution/scaling/results.md`, `scaling/diagnosis.md`,
  `measurements/baseline-results.md`). Gameplay seconds of full reruns:

  | servers | gameplay s | speed over the 2-server mean (618.6 s, derived) |
  |---|---|---|
  | 2 | 609.6 and 627.6 (measured) | 1.015 and 0.986 |
  | 4, unpinned | 537.9 and 521.0 (measured) | 1.15 and 1.19 |
  | 4, spread over the two L3 groups by `--cpu-spread` | 360.8 (measured, one run) | 1.71 |

  - The spread run is 1.47x faster than the 4 unpinned runs' mean of 529.5 s (derived). It ran at a lower start load
    than the scaling runs (2.18 against 6.35 for the first 2-server run, 5-minute load) and was not repeated; the
    repeats at 2 and 4 servers differ by 2.9% and 3.2% (derived). The affinity of each server was read back from `gameplay.json` and from `taskset -cp` on the host.
  - Cause, measured in the diagnosis: the kernel kept 96-100% of the world-thread samples on one chiplet, and across
    the full reruns each tick took 1.708x as long at 4 unpinned servers as at 2 (derived). Instructions per cycle per
    world thread, measured live on a 934-case subset (not the full reruns): 1.33 at 2 servers, 0.745 at 4 unpinned,
    1.24 at 4 pinned two per chiplet from outside the runner (`taskset`); on that subset the per-tick slowdown at 4
    unpinned servers was 1.80x. The subset went from 159.4 to 113.9 s of gameplay (-28.5%) pinned. That the scheduler's
    core ranking causes the packing is a hypothesis; the placement and the ranking are measured.
  - Derived: with two L3 groups, more than 4 servers put 3 or more world threads on one L3 again. 8 servers were not
    measured: the scaling protocol's stop rule fired at 8,078 prepared statements per server (measured), 64,624 for 8
    against the 65,528 `max_prepared_stmt_count`; each L3 group would carry four world threads (derived).
  - Tests: `CpuTopologyTests` and the `cpu_spread` tests in `test_batch.py`,
    `test_cpu_spread_reaches_the_simulated_runner_only` in `tools/test_verify_all.py`, and the `--gameplay-cpu-spread`
    assertions in `test_rerun.py`.
- First one-invocation rerun of every finished class, measured on 2026-11-30 on the same workstation, quiet, with 4
  spread servers (`measurements/baseline-results.md`; `rerun.json` `phases`): 29,113 cases of 9 classes (10
  generations), 4,922.4 s = 82.0 min in total (derived minutes); gameplay 3,994.9 s = 66.6 min, 2.29 min per 1,000
  cases of gameplay (`rerun.json`; 2.82 per 1,000 on the total, derived). The earlier sum of per-class runs is 112.7
  min of gameplay for 26,833 cases of 8 classes, 2 servers and shared load, 4.20 min per 1,000 cases (derived). The two
  differ in classes, cases, server count and load, and the earlier runs used older trees: only the per-1,000-cases
  figures compare, and the 1.84x between them (derived) mixes the server count, the L3 spread and the load.
  - Phases in seconds: generate 366.7, verify preparation 231.7, build 4.0, gameplay 3,994.9 (case selection in
    `batch.py` 285.1, server preparation 7.7, boot 24.0-24.3, cases 3,667.1, stop and cleanup 6.8), compare 267.6, diff
    0.07 (derived from `baseline-anomalies.md`; the 285.1 s is an interval between two file times, build end and the
    creation of `gameplay/`, and includes the `batch.py` process start, imports and catalog load).
  - Start delay, from the start of `verify_all.py` to the first case: 554.1 s (derived from file times), of which
    516.7 s was two sequential validations of the 29,113 files: 231.6 s of `verify_all.py` preparation (`rerun.json`
    `verify_overhead`) and the 285.1 s above. Each file was validated three times with the generator.
  - Result of the run: 29,106 cases passed, 7 failed; four generations without a record ended `no_record`, five
    `incomplete`, `necromancer-all` `review` (32 unintended changes against the 2026-11-14 record, not investigated).
- Each selected scenario file is validated once before the servers start: `verify_all.py` validates the files in
  `--jobs` worker processes (sequentially below 64 files) and writes `validated-scenarios.json`, the SHA-256 of each
  validated file; `batch.py --validated` skips `run.validate` only for a file whose current bytes match its entry, and
  keeps one running set of exploratory keys instead of a union per file. Effect on the pre-case path of the same
  29,113 files (`measurements/baseline-anomalies.md`, anomaly 1; the implementer's report), scopes unlike:
  - before: 231.6 s (the whole `verify_all.py` preparation, measured in that run, container, Python 3.12) and 285.1 s
    (the `batch.py` interval above, derived from file times, containing process start and catalog load), 516.7 s in
    all;
  - after: 23.2 s (`resolve_scenarios` alone) and 68.1 s (`select_cases` alone), 91.3 s in all, measured by calling
    them directly on the same files, with no gameplay run, on the host (Python 3.14, 32 workers, load average 0.38 at
    the start and 8.32 after the parallel phase), without the preparation overhead and process start the before
    figures contain; derived: about 425 s (82%) less, an upper bound of the gain, and not a rerun of the whole
    pipeline;
  - a later full run on a sibling branch saw a start delay of 109.7 s (figure relayed to the author of this change,
    measured on that branch; no measurement file for it is in this tree);
  - measured on a 1,000-file sample, the remaining selection cost is reading the files: JSON decoding 0.99 ms and the
    catalog-duplicate fingerprint 0.55 ms per file; it is left for a later change.
  Tests: `test_parallel_validation_reports_the_first_invalid_file_like_the_sequential_path`,
  `test_receipt_lists_each_selected_file_with_the_hash_of_its_validated_bytes` and their neighbours in
  `tools/test_verify_all.py`; `test_a_receipt_entry_matching_the_current_bytes_skips_only_that_validation` and its
  neighbours in `test_batch.py`.
- Known limits found by the first real runs:
  - the verdicts of two identical runs differ by a few labels (3 status changes between the two 2-server repeats),
    because some checks rest on random rolls, so a rerun cannot promise identical labels;
  - a full rerun writes about 15 GB (15,263,193,351 B for the 9-class run, 1,057,312,203 B for Necromancer);
  - inside the verification container `machine.worldservers` counts only the container's processes (0 in every run
    while the host showed 2 to 4);
  - 8 servers were not measured (see above);
  - six of the seven failed cases came from one Cultist scenario
    (`conformance-cultist-behaviour-804777-gossip-ritual-gossip-ritual`) leaking an unowned summon onto its lane; the
    seventh is a Templar striker without a hit bonus (hypothesis). Neither is fixed here.
- `--tool-jobs N` (default: the generation count, at most half the CPU count) runs the per-generation `generate` and
  `compare` commands concurrently in threads, because the two loops ran one after the other; `1` keeps that serial
  order. Each command writes only under its own `--out` and log, and the entries, the diff and `rerun.json` keep the
  selection order; tests in `test_rerun.py` (`ToolJobsTest`).
- Phase 3 of the design reuses `rerun_entries`, `RerunOptions` and `rerun_invocation` to narrow the selection.
- The `docs/coa/class-conformance.md` 14.5 rule, `docs/coa/verification.md` and the conformance README name the one
  command.
