# 1691. Class files are parsed once per process

- Status: proposed (provisional number, renumbered at merge)
- Date: 2026-12-08
- Decided by: Chronomancer cycle 1 tool lane T5
- Builds on: ADR 0580, ADR 1365

## Context

The source stage runs `apps/coa-gameplay-test/conformance/test_kinds.py` under the 240 s heavy timeout (ADR 1365).
On the Chronomancer branch it took 230.8 s in one passing run, then timed out at 240 s in three runs (machine load 45,
24 to 17, and 16 to 8).

A profile of the suite (2,248 tests) put about 59% of its time in `profile.class_file_among`, nearly all of it in
`json.loads`. `load_class_file(id)` and `load_fixture_class_file(id)` parsed every class file in sorted order until
the one with that `class_id`, on every call. The suite makes 4,915 such calls (2,612 for the fixture class 23, 909
for the fixture class 19, 1,394 for 17 classes of `classes/`), which parsed 21,510 files, about 29 GB of JSON. The
fixture `necromancer.json` (1.1 MB) was parsed on all 3,521 fixture calls, because it sorts before `templar.json`.
The live files that sort first (`bloodmage.json`, `chronomancer.json`, `cultist.json`, 0.3 to 2.0 MB each) were
parsed about 1,380 times each.

## Options

1. Raise `HEAVY_TIMEOUT`: the work is not irreducible, and every new kind test would add to it again.
2. Cache the parsed dictionary by file modification time and return it as is: callers may change the dictionary they
   receive, and a file rewritten within the timestamp granularity would be read stale.
3. Cache each file's parse by its text and return a new copy on every call.

## Decision

Option 3. `profile.parsed_class_file(path)` reads the file, and when its text differs from the cached text (or none is
cached) parses it and keeps the text, its `class_id` and a pickle of the parse. `class_file_among` compares the cached
`class_id` and returns `pickle.loads` of the matching file's pickle, a new object on every call, then runs the same
checks as before. The cache lives for one process (`PARSED_CLASS_FILES`).

## Consequences

- Same results: a rewritten file is parsed again, the first listed file of the class still wins, the checks still run
  on every load and every caller gets its own copy. The 18 finished classes generate byte-identically (`diff -rq` of
  the generated trees, 52,915 files, differs only in the log lines that name the output directory).
- `test_kinds.py` in the same container with the original and the new loader: 200.2 s and 261.4 s before, 99.0 s and
  75.2 s after (machine load between 6 and 25 during the runs, so the figures are indicative, not a benchmark).
- Every file is still read from disk on each call that reaches it; only the parse is saved.
- The largest remaining costs of `test_kinds.py` are deliberate simulations (`kinds/test_proc_gate_interval.py`,
  `kinds/test_power_term_direction.py` null pairs); they are unchanged.
- Tests: `test_profile.py` `ClassFileAmongTest` (one parse per unchanged file, a copy per load, a rewritten file,
  first file wins and the checks still run).
