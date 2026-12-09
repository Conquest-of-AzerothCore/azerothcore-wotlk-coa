# ADR 1632 — The count-of-record map lives in the coa-conformance-records repository

- **Status:** accepted (provisional number, renumbered at merge)
- **Date:** 2026-12-07
- **Decided by:** the owner (2026-12-07), answering owner question O-4 of ADR 1438
- **Refines:** ADR 1437 (records map format), ADR 1438 (O-4), ADR 1439 (advisory class rerun)

## Context

- `conformance.py rerun --records <count-of-record map>` (ADR 1437) compares each finished generation with its count
  of record. The source stage prints that command after a shared engine change, a shared CoA file change or a
  finished class's own file change (ADR 1437, ADR 1439), and `rerun --short` refuses to start while a selected
  generation has no record (ADR 1438).
- ADR 1438 left open where the map lives (owner question O-4: a map naming every finished generation at a fixed path).
  Each finishing session kept its own map in a gitignored plan or cache folder (for example
  `.agents/plans/runemaster-conformance/final/records-map.json`), naming only the classes that session had at hand.
  A contributor without that workstation had no map, so every rerun printed `no_record` and `--short` needed
  `--class` filters.
- Compare outputs are large (a `verdicts.json` is up to 7.5 MB per generation; the 17 generations of 2026-12-07 hold
  66 MB) and are measurement records, not server source.

## Considered options

1. A map inside this repository: every class end adds megabytes of compare output to the server history.
2. Keep per-workstation maps: the status before this ADR, unusable by other contributors.
3. A separate public repository holding only `records.json` and the compare outputs it names. Chosen.

## Decision

- The count-of-record map is `records.json` at the root of
  [Conquest-of-AzerothCore/coa-conformance-records](https://github.com/Conquest-of-AzerothCore/coa-conformance-records),
  branch `main`. Its entries map `<class_name>/<generation>` to `records/<class_name>-<generation>/`, resolved against
  the map's folder (ADR 1437). On 2026-12-07 it names all 17 finished generations.
- To rerun finished classes, clone or pull that repository and pass its map:
  `python -B apps/coa-gameplay-test/conformance/conformance.py rerun --records <clone>/records.json`
  (with `--short` or `--class N` as the guide asks).
- A class end adds or refreshes its generations in that repository, following its `CLAUDE.md` and `README.md`:
  compare outputs copied byte for byte, no short-rerun or confirmation output, `SHA256SUMS` regenerated,
  `rerun.check_records` passed, coverage table and provenance hashes updated. The class PR names the records
  repository commit that holds its record.
- Which compare output becomes a class's record stays the owner's call, as before (ADR 1438); the records repository
  states the choice and its provenance per generation.

## Consequences

- Any contributor can run the long rerun and `rerun --short` over every finished class without a private map; the
  printed `<count-of-record map>` placeholder resolves to one documented file.
- The map and a checkout can disagree: a record added for a class finished after the checkout's base makes that
  checkout's reruns refuse the map until the branch merges `origin/main` or uses an older records commit, and a class
  finished before its record is added has no record yet. The conformance `README.md` gives both procedures.
- The records repository has its own history and checksums; a record refresh does not touch this repository.
- Its known caveats (for example a record older than its class's last fixes) are listed in its `README.md`; a diff
  against such a record can list intended changes, and the PR that refreshes the record says so.
- Owner questions O-1 (switching rule 14.5 to `--short`) and O-5 (the weekly long pass) are not decided here.
