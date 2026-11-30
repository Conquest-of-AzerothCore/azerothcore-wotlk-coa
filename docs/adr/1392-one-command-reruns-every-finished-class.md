# 1392. One command reruns every finished conformance class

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
  `incomplete` (failed or missing cases), `no_record`, `review` (unintended listed changes), `clean`. Run status
  `failed` on a generate or verify stop, an `error` entry or an interrupt; `review` when any entry is not `clean`;
  else `clean`. Exits 0, 1, 2. A `verify_all.py` run without a gameplay result stops before `compare`.
- `<out>/rerun.json` (schema 1) holds total and per-phase wall time, cases, minutes per 1,000 cases, the gameplay
  settings, the `machine` block and every entry's state; it is written in a `finally`, so an interrupt still leaves it.
  A refusal before generation (selection, records, `--out`) exits 2 without it.
- `verify_all.py` changes that make a 29k-file selection practical: catalog paths resolved once per selection;
  oversized POSIX selections go through the `@FILE` list file (half of `ARG_MAX`, a deliberate conservative
  margin); `report.json` gains `machine` (load average, running worldservers and CPU count at start and end).
- Source stage: `check_source.py` prints the one command (`rerun_invocation`) instead of four commands per class;
  it stays advisory, as ADR 0591 decided.
- A written scaling protocol measures 2, 4 and 8 simulated servers on Necromancer with the machine free; the default
  `RERUN_GAMEPLAY_JOBS` changes only from that curve, in a later change unless the window comes before publication.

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
  two are compared by minutes per 1,000 cases. The measured wall time of the first one-invocation rerun is added here
  when measured.
- Phase 3 of the design reuses `rerun_entries`, `RerunOptions` and `rerun_invocation` to narrow the selection.
- The `docs/coa/class-conformance.md` 14.5 rule, `docs/coa/verification.md` and the conformance README name the one
  command.
