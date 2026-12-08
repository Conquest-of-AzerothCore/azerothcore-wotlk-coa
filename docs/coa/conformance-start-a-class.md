# Start a class from files alone

The ordered checklist for a fresh session that takes the next class through conformance. The guide is
[class-conformance.md](class-conformance.md); section numbers below are its own. `CONF` is
`apps/coa-gameplay-test/conformance/`; `conformance.py --help` lists every command.

## Environment

`tools/verify_all.py` alone is enough: it runs the source stage, the build and the gameplay runs this checklist needs
(`docs/coa/verification.md`), and `git worktree remove` cleans up. `coa-verify`, its in-RAM MySQL route, `coa-slot`
and `coa-worktree-cleanup` are optional local helpers from the separate coa-server-guide project, outside this
repository (guide 9). Where a step names `coa-verify`, the matching `verify_all.py` selection does the same work; a
cycle file then keeps the default `gameplay_runner` and drops the in-RAM MySQL disk check. `conformance.py cost` reads
Claude Code transcripts (session `.jsonl` files and their subagent `agent-*.jsonl` files) and sorts agents into roles
by keywords of their description and first prompt, the rules of the Necromancer retrospective (ADR 0656). It expects
that layout; without such transcripts the checkpoint reads "not recorded".

## Steps

1. Get the owner's go for the class and for a worktree and branch of your own, created from freshly fetched
   `origin/main` (guide 9.0, `.agents/rules/git-safety.md`). Ask the developer whether a mentor session exists (guide
   12). The mentor is optional: the guide's rules and the standing rulings (guide 11.1) decide alone, and without a
   mentor a case they do not decide goes to the owner as a question (guide 9.0).
2. Read the guide: sections 1 to 3 (what counts as proof), 7 (what you may fix), 8 (owner questions), 9 (the workflow),
   11.1 (standing rulings) and 14 (ownership, ADR numbers, guards).
3. Read [conformance-dispatch-rules.md](conformance-dispatch-rules.md): every agent brief and the controller follow it
   (rule 00 on top of each brief; model and effort per task; the cadence).
4. Read [class-conformance-rulings.md](class-conformance-rulings.md) by grep for the G-n a task cites, never whole.
5. Scaffold the class file: `conformance.py scaffold --class N --out FILE --config WORLDSERVER_CONF --mysql MYSQL`
   (`CONF/docs/scaffolding.md`).
6. Class map, aura 354 and extra-spells audit: guide 9.1 and 9.2 (`conformance.py aura354 --class-map OUT/class-map.json --class N`,
   `conformance.py audit-extra --class N --class-file "$FILE" --strict`); populate `extra_spells` and `excluded_extra_spells` until zero unaccounted spells remain (ADR 1327).
   - `unaccounted=0` only means every spell is listed somewhere; it does not mean the lists are right. Each
     `extra_spells` entry carries a citation you checked yourself; each `excluded_extra_spells` entry carries a
     verifiable reason (grant rows, skill line, class-neutral text). The absence of log events alone never justifies an
     exclusion (check the DBC `SPELL_ATTR0_DO_NOT_LOG` bit before reading anything into silence).
   - Decide shared stock passives (Resilient Constitution 552011 and the like) explicitly, with the reason written.
   - Read `missing_dbc` and the unchained ranks in the audit output, not only the counts, and list missing ranks.
   - The lists are living data: whenever a ruling moves a spell in or out of scope, update `extra_spells` /
     `excluded_extra_spells` and the class's first ADR in the same step. A spell that has ledger clauses must never
     stay in `excluded_extra_spells` (Reaper: Dominion 807735 was ruled in scope and proven, yet stayed excluded until
     the closing check).
7. Write the first ledger: `conformance.py ledger` (guide 9.4, `CONF/docs/clause-ledger.md`); it refuses if
   `audit-extra` still reports unaccounted spells unless `--allow-unaccounted-extra` is passed. Review its output before the first batch.
8. Generate, run, compare: `conformance.py generate --class N --out DIR`, then the runs through `tools/verify_all.py`
   or `coa-verify` selections only (guide 9.5).
9. Work in batches and cycles (guide 9.6): write each cycle's plan (claims taken, target count) first; fresh agents
   only; no clock. When a batch adds a C++ file under `src/server/coa/`, classify it (guide 14.5, ADR 1439): a file
   named with its class's prefix (the prefix of `CLASS_FILE_PREFIXES` in `tools/check_source.py`, followed by an
   upper-case letter or `.`; it can differ from the class constant, for example `AscensionXoroth` for
   `CLASS_FLESHWARDEN`) is classified automatically;
   any other new file (a shared mechanic, a helper several classes use) is added to `tools/coa_file_classes.json`,
   to `shared` (a sorted list of paths), or to `no_effect` (path to a one-line reason) only when it cannot change a
   class's measurements. An unclassified file fails the `class-files` suite of the source stage with
   `<path>: in no category`; until it is listed, the rerun printed by the source stage treats it as shared.
10. After each merged pair, record the cost first: `python3 -B conformance.py cost --transcripts DIR --since ISO --out
    cost.json` (ADR 0656), and name that file in the `cost` field of `cycle.json`; the cycle copies it into the
    checkpoint it writes (without transcripts, leave `cost` out: the checkpoint reads "not recorded").
11. Then run `python3 -B conformance.py cycle --config cycle.json` (guide 9.8, ADR 0655). Agents are needed only where
    it stops. Compact the controller's context and send the checkpoint to the mentor.
    Before the class-end pair, run the extra-spell and resource closing check on the final class file:
    - `audit-extra --strict` again: `unaccounted=0` and `missing_dbc=0`, and no spell that has ledger clauses sits in
      `excluded_extra_spells`.
    - Every extra spell has ledger clauses, each with a final status and a behaviour label judged against its tooltip
      (a data readback alone is not enough).
    - Every resource generator a tooltip announces (Runic Power, souls, fragments, any class resource) has a label that
      measures the exact expected amount and the exact number of gains per cast, taken from the tooltip or the DBC
      donor spell (Effect 30 energize). Never "> 0", "at least 1", or the amount the current code gives. A generator
      with no label at all is a gap (Reaper: Withering Touch granted nothing and Tormented Souls gave one gain for
      three souls; neither was caught until the closing check). When neither the tooltip, the DBC nor live logs give an
      amount, ask the owner before proving; a code constant is not an expectation (Reaper: the "15 Runic Power" was a
      code placeholder; the owner ruled Reap and Dirge to the DBC donor 355461, whose Rank reads "Reap", and the Soul
      Infusion spenders to a 20..30 roll, Reaper ADRs 0032 and 0034).
12. Before a PR: `python -B tools/verify_all.py --stages source --base origin/main`, the codestyle linters on changed
    C++ and SQL, class ADRs under `docs/adr/conformance/<class>/` (guide 14.4).
13. Finishing the class (guide 9.9, 14.5, ADR 1438, ADR 1439): the commit that records the count adds the class to
    `FINISHED_CLASSES` and `GENERATIONS` in `CONF/snapshots.py`. The short rerun
    (`conformance.py rerun --short --records FILE`, `CONF/README.md`, Short rerun) judges each generation against its
    count of record and refuses to start when one is missing: nothing runs, no `rerun.json` is written, exit 2, and
    stderr reads `rerun: --short needs a count of record for every selected generation; none for
    <class>/<generation>, ...: add each to the --records map as a compare/<class_name>-<generation> directory of a
    long rerun (rerun without --short), or select only generations that have one with --class`. So the finishing
    session records, for every generation of the class in `GENERATIONS`, a compare output of the long method holding
    `verdicts.json`. The command accepts any such directory of the class, for example the compare output of the
    final merged pair archived under guide 9.9, or the `compare/<class_name>-<generation>/` directory of a long
    `rerun` (without `--short`); which one is the record is the owner's call (owner question O-4, ADR 1438): ask,
    and state in the PR which one you recorded, so that no extra long `rerun` is run without need. Add one entry per
    generation to the records map, a JSON object `{"<class_name>/<generation>": "<that directory>"}` (relative paths
    resolve against the map's folder). A short rerun's `compare/` output (it holds `screen.md`) is refused as a
    record. The records map is `records.json` of
    [coa-conformance-records](https://github.com/Conquest-of-AzerothCore/coa-conformance-records) (ADR 1632): add the
    class's generations there as its `CLAUDE.md` describes, and state in the PR the records commit that holds them.
    Once the class is in `FINISHED_CLASSES`, the source stage
    prints the advisory rerun of that class by itself (`rerun --records <count-of-record map> --class N`) whenever a
    diff touches a file the class owns; nothing else is needed.
    Warning: adding the class to `FINISHED_CLASSES` makes the `class-files` suite fail for any file owned by another
    class that names it (an include of its header, its namespace or its class constant). Known case today:
    `src/server/coa/AscensionWitchDoctorSummons.cpp:281` tests `CLASS_REAPER`, so finishing the Reaper (30) fails the
    suite on that file. Move each such file to `shared` in `tools/coa_file_classes.json` in the same commit.

## What the owner decides

Server fixes outside the four criteria of guide section 7, text changes to client descriptions, engine-behaviour
rulings that no G-n covers, a G-39 harness C++ change, and the go to push or open a PR. Ask these as owner questions
(guide section 8); do not decide them alone.
