# Runemaster conformance ADRs

The Runemaster's (class 32) own conformance decisions: its fixes, their regressions and its class-scoped method
choices. They are numbered inside this folder from 0001, cited as "Runemaster ADR 00NN" (in JSON strings without a
link), and never renumbered once published. Decisions that bind every class stay in `docs/adr/` with the shared
numbers ([ADR 0583](../../0583-class-conformance-adrs-live-in-a-per-class-folder.md)).

| ADR | Title | Note |
|---|---|---|
| [0001](0001-runemaster-base-spells-in-extra-spells.md) | Runemaster base spells in extra_spells | accepted |
| [0002](0002-runemaster-weapon-sets.md) | Runemaster weapon sets | accepted |
| [0003](0003-runemaster-owner-rulings-q-rm-1-to-q-rm-12.md) | Runemaster owner rulings Q-rm-1 to Q-rm-12 | accepted (owner answers of 2026-12-06; Q-rm-10 B is an owner exception against the DBC) |
| [0004](0004-runemaster-server-fixes-f-1-to-f-21.md) | Runemaster server fixes F-1 to F-21 | accepted (one grouped ADR, mentor M-14-2) |
| [0005](0005-runemaster-server-fixes-f-22-to-f-26.md) | Runemaster server fixes F-22 to F-26 and rulings Q-rm-13, Q-rm-14 | accepted (one grouped ADR, mentor M-18-5) |

## Count of record

429 claims: 289 behaviour, 140 data, 0 unproven; not_measured 68, tool_gaps_pending 0. One worldserver build holds
the record, `1f7def36e288f59cee88425b512e7599e8b71fa0af88ab728219961727923bf9` (built from `a0e37b8d6a`), each part
judged with `compare --build` on it:

| Part | Runs | Generated at | Claims it settles |
|---|---|---|---|
| P-1: class-end pair | 20261206-211212, 20261206-212139 (3104 scenarios each, all passed) | `a0e37b8d6a` | 283 claims behaviour, 140 data; 6 left (claims 23, 99, 103, 127, 144, 239) |
| R-1: flips and unproven claims | 20261206-214131, -214250, -214353, -214457, -214559 (110 scenarios each, all passed) | `b624f96204` | the six claims (trial sizing, fixture timing, one added spell power hit), every cited label ok 5 of 5 |

The audit merges P-1 run 1, P-1 run 2 and the five R-1 compare outputs in that order. The
[class report](report.md) gives the coverage by evidence, the server fixes with their evidence, the owner rulings,
the client texts to align, the tool changes, the cost and what could not be verified.

Class 32 is registered in `FINISHED_CLASSES` and `GENERATIONS` with its digest file `snapshots/runemaster.json`
(3134 generated files).

## Re-auditable verdict set

The set (guide 9.9) is not in the repository: it is 29 MB unpacked, the pair's manifest alone 11 MB, as for the
Ranger, the Reaper and the Starcaller (owner answer Q-r43-1, 2026-11-29). It lives in
`~/coa-resources/conformance-archives/runemaster/` on the workstation; the owner copies the folder to the
`conformance-archives/runemaster/` folder of his USB coa-resources drive himself.

| File | Bytes | SHA-256 | Contents |
|---|---|---|---|
| `runemaster-p1-verdict-set.tar.zst` | 669080 | `1c4f16d96acbf5cf521c983c1916f4c4beba0ab841ce47f1be056525799bd34d` | `runemaster-record/`: `p1/` the pair's `compare` outputs (`verdicts.json`, `report.md`, `alerts.tsv`, `questions.md`), manifest and scenario list; `r1/` the five rerun `compare` outputs, manifest and scenario list; `stamps/` the seven verify_all `report.json`; `audit/` `coverage.json` and `coverage-r1.json` (the record); `ledger/` the class file and ledger at `b624f96204`; `plan/` the decisions log, the pair and rerun reports, the closing check, mentor batches M-13 and M-14 and `cost.json`; `BUILD.txt`; `README.md` |

`sha256sum -c runemaster-p1-verdict-set.tar.zst.sha256` from the folder checks it. A re-audit needs the server DBC
set whose Spell.dbc sha256 starts `4e4ed9ba`. Unpack with `zstd -dc runemaster-p1-verdict-set.tar.zst | tar -x` and
run, from the repository root (`A` is the unpacked `runemaster-record` folder):

```
python -B apps/coa-gameplay-test/conformance/conformance.py audit --class 32 \
  --clauses $A/ledger/runemaster_clauses.json \
  --results $A/p1/compare-run1 $A/p1/compare-run2 $A/r1/run{1..5} \
  --build 1f7def36e288f59cee88425b512e7599e8b71fa0af88ab728219961727923bf9 --out coverage.json
```

It reproduces 429 claims, 289 behaviour, 140 data, 0 unproven (checked on 2026-12-06 from the unpacked archive).
