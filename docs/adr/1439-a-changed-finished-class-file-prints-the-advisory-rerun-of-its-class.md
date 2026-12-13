# 1439. A changed finished-class file prints the advisory rerun of its class

- Status: accepted (provisional number, renumbered at merge); extends ADR 0591; refined by ADR 1705
- Date: 2026-12-01
- Decided by: the mentor of this work, who approved the rule on 2026-12-01

## Context

ADR 0591 prints the rerun of every finished class when a shared engine file changes, and prints nothing for a change
to a CoA file, although a class's own files (`src/server/coa/Ascension<Class>*`, `docs/coa/class-conformance.md`
14.1) and the shared CoA files can move the measurements of a finished class as much as an engine file. Every
`.cpp` and `.h` file under `src/server/coa/` is classified (777 files at `cc8150d1b8`, all direct children), so a
path rule can say, for each of them, which finished classes to rerun. This ADR covers the classification and its
guard (part 1) and the printed rerun (part 2).

## Considered options

1. A file list per class kept in the tooling. Rejected: every new class file would need an edit of the owner-owned
   `tools/check_source.py`, and a list goes stale as classes are added.
2. A name prefix for the files a class owns, plus explicit lists of shared files and of files without conformance
   effect, consulted before the prefixes. Chosen.
3. Selection by the content of the diff (the spell ids or hooks a change reaches). Parked: it needs a diff parser and
   a lexer, and no ADR is written for it.
4. Print both classes for a class file that references another finished class. Rejected: it needs either a content
   read at selection or a per-file map that goes stale; the file moves to the shared list instead.

## Decision

Part 1: classification.

- `CLASS_FILE_PREFIXES` in `tools/check_source.py` maps the 21 CoA classes (12-32) to their file prefix and class
  constant. A file is owned by a class when it is a direct child of `src/server/coa/`, ends in `.cpp` or `.h`, is in
  neither list of the data file, and its name starts with the prefix followed by an upper-case letter or `.`.
  `AscensionTemplars.cpp` and `AscensionTemplar.txt` belong to no class; `AscensionWitchDoctor` and
  `AscensionWitchHunter` differ after `Witch`, so no prefix continues another at an upper-case letter.
- `tools/coa_file_classes.json` holds `shared` (sorted paths: files that reach several classes or the engine, 390
  today) and `no_effect` (path to one-line reason: logging, client lab relay, economy and store items, quest scripts,
  single world-object gossip and encounter scripts of four dungeons, 49 today). The lists are consulted before the
  prefixes. A new CoA file is shared by default; `no_effect` needs a reason. Today 338 files are owned, 390 shared and
  49 without effect.
- `AscensionGuardianTravel.cpp` and `AscensionGuardianTravelPolicy.h` match the Guardian prefix but implement
  summoned-guardian travel with Necromancer minion rules, so both are shared.
- Guard: the `class-files` suite (`tools/test_class_files.py`), selected by CoA sources, the data file and the
  snapshot files, fails on a file in no category or in both lists, a listed path that is not a file, a `no_effect`
  file whose name matches a class prefix, and an owned file that names another finished class (an include of its
  header, its namespace or its class constant). The last case moves the file to `shared`.

Part 2: the printed rerun.

- Categories and precedence: an `ENGINE_FILES` file prints today's rule for every finished class and generation; a
  shared entry, or an unclassified `.cpp`/`.h` under `src/server/coa/`, prints the all-class command as
  advisory; a file owned by a finished class prints the command for that class only (`--class N`, ids ascending when
  several classes changed); files owned by an unfinished class, `no_effect` entries and every other path print
  nothing. Precedence is engine over shared over class: with an engine file the result is not advisory and the
  command is the all-class one, and the shared and class files changed alongside are still listed.
- Printed text, in this header order, each line only when its list is non-empty: `Shared engine files changed:`,
  `Shared class files changed:`, `Finished-class files changed: <path> (<class_name> <id>)`, then the rule line (the
  engine rule, `SHARED_CLASS_FILE_RULE` or `CLASS_FILE_RULE`), the command and the `classes:` line. An engine-only
  change prints today's four lines. `report.json` keeps the same data under `conformance_reruns`
  (`engine_files`, `shared_class_files`, `class_files`, `advisory`, `enforced`, `rule`, `command`, `classes`).
- Advisory: nothing is enforced or blocked; `enforced` stays false and the stage status never depends on the rerun
  (ADR 0591).
- Condition for required, not implemented: the class rule becomes required for class N when the command printed by
  14.5, run for class N alone on a quiet workstation, records a total `seconds` under 300 in its `rerun.json`; the
  switch is a new owner-approved ADR that supersedes the advisory clause of this one, and needs the weekly full run
  installed first. No switch, set or flag for it exists in the tooling. The measurement that counts is the command
  14.5 prints at the time of the measurement: the long `rerun` today, `rerun --short` only after the owner switches
  14.5 (ADR 1438, owner question O-1). Measured, not a decision: the short Necromancer rerun `--class 23 --short`
  recorded 237.078 s (run W, ADR 1438, Measured runs); it does not meet the condition while 14.5 prints the long form.

## Consequences

- Tests: `tools/test_class_files.py` (8 tests, among them the seeded
  `test_classification_errors_find_each_defect` and the prefix-boundary table) and the selection and printing tests
  in `tools/test_source.py` (one class file, two classes, a shared file, shared plus class, engine over both, an
  unclassified file, nothing printed, the JSON result without a failing status).
- A new CoA file needs an entry in the data file or a class prefix before the source stage passes.
- Contributor-editable data (14.1) holds the lists; the prefix table and the code stay in owner-owned
  `check_source.py`.
- False negatives, outside the path rule on purpose: class SQL under `pending_db_*`; class JSON files (snapshot check
  only); engine files outside `ENGINE_FILES` that name finished classes (`Player.cpp`, `Pet.cpp`,
  `CreatureAISelector.cpp`); modules (`mod-spellbook`, `mod-item-recovery`).
- The path rule cannot see a class's rerun needed after a change in a file classified `no_effect` by mistake, or after
  a shared change that only some classes reach (all finished classes are printed). The weekly full run (not
  installed) is the net for what the path rule cannot see.
- Residual risks: the printed rerun is advisory, so a contributor can skip it; the `no_effect` reasons rest on the
  reviewer's check.
