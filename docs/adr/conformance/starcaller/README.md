# Starcaller conformance ADRs

The Starcaller's (class 26) own conformance decisions: its fixes, their regressions and its class-scoped method
choices. They are numbered inside this folder from 0001, cited as "Starcaller ADR 00NN" (in JSON strings without a
link), and never renumbered once published. Decisions that bind every class stay in `docs/adr/` with the shared
numbers ([ADR 0583](../../0583-class-conformance-adrs-live-in-a-per-class-folder.md)).

| ADR | Title | Note |
|---|---|---|
| [0001](0001-starcaller-base-spells-in-extra-spells.md) | Starcaller base spells in extra_spells | accepted |
| [0002](0002-starcaller-weapon-sets.md) | Starcaller weapon sets | accepted |
| [0003](0003-moonlit-slumber-breaks-on-damage-not-on-its-drain.md) | Moonlit Slumber breaks on damage, not on its own mana drain | accepted (mentor M-3-1, decisions C-18 and C-19, 2026-12-02) |
| [0004](0004-starfire-burn-keeps-its-dbc-duration.md) | The Starfire burn keeps its DBC duration | accepted (mentor M-3-2, 2026-12-02) |
| [0005](0005-celestial-strike-energize-casts-its-dbc-donor.md) | Celestial Strike energizes through its DBC donor 562714 | accepted (mentor M4-1, 2026-12-02) |
| [0006](0006-avatar-of-vengeance-keeps-its-unit-target.md) | Avatar of Vengeance keeps its unit target | accepted (mentor M4-2, 2026-12-02) |
| [0007](0007-arrow-of-the-goddess-applies-scattered-stars.md) | Arrow of the Goddess applies Scattered Stars | accepted (mentor M8-1, 2026-12-02) |
| [0008](0008-umbral-blade-attack-power-coefficient-per-rank.md) | Umbral Blade takes its attack power coefficient per rank | accepted (mentor M9-1, 2026-12-02) |
| [0009](0009-maievs-guard-strikes-inherit-the-resolved-hit.md) | Maiev's Guard strikes inherit the resolved Astral Blade hit | accepted (mentor M9-2, 2026-12-02) |
| [0010](0010-scattering-blades-chance-counts-its-modifier-once.md) | Scattering Blades adds its chance to Aspect of the Warden once | accepted (mentor M10-1, 2026-12-02) |
| [0011](0011-moonwell-factors-follow-the-aspect-amounts.md) | Aspect of the Moonwell multiplies by its DBC amounts | accepted (mentor M10-3, 2026-12-02) |
| [0012](0012-moonflow-consumes-within-its-dbc-radius.md) | Moonflow under Lunar Eclipse consumes Scattered Stars within its DBC radius | accepted (mentor M12-2, 2026-12-02) |
| [0013](0013-flow-of-waters-owl-on-every-critical-moon-arrow.md) | Flow of Waters sends the Owl on every critical Moon Arrow | accepted (mentor M12-1, 2026-12-02) |
| [0014](0014-new-moon-carries-the-moonwell-cooldown-cut.md) | New Moon carries New Moon Hidden, the Moonwell cooldown cut | accepted (mentor M16-2, 2026-12-02) |
| [0015](0015-second-moon-keeps-its-two-dbc-damage-tiers.md) | Second Moon keeps its two DBC damage tiers | accepted (mentor M16-3, 2026-12-02) |
| [0016](0016-starburst-scales-with-block-value-and-five-percent-of-maximum-mana.md) | Starburst scales with block value and 5% of maximum mana | accepted (owner rulings Starcaller Q-sc-1 and Q-sc-7, 2026-12-02) |
| [0017](0017-hunters-sight-keeps-three-percent-hit.md) | Hunter's Sight keeps its +3% hit chance under Aspect of the Huntress | accepted (owner ruling Starcaller Q-sc-2, 2026-12-02) |
| [0018](0018-lunar-combatant-adds-all-spell-power-to-weapon-damage.md) | Lunar Combatant adds all spell power to weapon damage | accepted (owner ruling Starcaller Q-sc-3, 2026-12-02) |
| [0019](0019-starfire-shot-moonblade-and-celestial-strike-add-flat-damage-after-weapon-percent.md) | Starfire Shot, Moonblade and Celestial Strike add their flat part after the weapon percent | accepted (owner ruling Starcaller Q-sc-5, 2026-12-02) |
| [0020](0020-lunar-charge-takes-its-distance-bonus-from-shooting-star-stacks-only.md) | Lunar Charge takes its distance bonus from Shooting Star stacks only | accepted (owner ruling Starcaller Q-sc-6, 2026-12-02) |
| [0021](0021-warden-and-sentinel-live-parity.md) | Restore Warden and Sentinel live parity mechanics | accepted (live vs Rexxar parity, 2026-12-19) |

## Count of record

477 claims: status 1 = 476, 2 = 1 (row 325, Sentinel Glaive 800506), 3 = 0, 4 = 0, 5 = 0, none left without a final
status. Fifteen claims carry a status-2 record in the working record's `decisions.json`; fourteen of them also have
the behaviour proof of the server value they keep (read as the Reaper counts its status-2 parts: 462 status 1 and
15 status 2). One worldserver build holds the record, `9b4b47555cd13974b496c99318a4f12c5e1c92edcbebc6428f4b63c9351876c8`
(built from `bcf95c0424`), each part judged with `compare --build` on it:

| Part | Runs | Generated at | Claims it settles |
|---|---|---|---|
| P-1: class-end pair | 20261202-120841, 20261202-122705 (2065 scenarios each, all passed) | `bcf95c0424` | 471 claims behaviour; 6 left (rows 109, 161, 291, 325, 391, 421) |
| R-1: flips and ledger drift | 20261202-125455, -125614, -125654, -125733, -125813 (5 scenarios each) | `7e5fb6cd4d` | 109, 291, 421 (fixture causes), 161 and 391 (ledger), every label ok 5 of 5 |
| F-1: named risks | 20261202-130746, -130825, -130905, -130944, -131024 (3 scenarios each) | `8858a4f653` | no status change: 704759 moonflow_ratio and 805356 drain_count stabilised, drain_amount rerun; ok 5 of 5 |

The audit merges P-1 run 1, P-1 run 2, the five R-1 and the five F-1 focused sets in that order: 477 claims, 476
behaviour, 0 data, 1 unproven (row 325, settled by its status-2 record), not_measured 0, tool_gaps_pending 0. The
[class report](report.md) gives the coverage by status, the status-2 records, the server fixes with their evidence,
the owner rulings, the tool changes, the cost and what could not be verified.

Class 26 is registered in `FINISHED_CLASSES` and `GENERATIONS` with its digest file `snapshots/starcaller.json`
(2066 generated files).

## Re-auditable verdict set

The set (guide 9.9) is not in the repository: each generation's manifest is 34 MB, as for the Ranger and the Reaper
(owner answer Q-r43-1, 2026-11-29). It lives in `~/coa-resources/conformance-archives/starcaller/` on the
workstation; the owner copies the folder to the `conformance-archives/starcaller/` folder of his USB coa-resources
drive himself.

| File | Bytes | SHA-256 | Contents |
|---|---|---|---|
| `starcaller-p1-verdict-set.tar.zst` | 1490049 | `91253dd2e441e590cc65d8fee3837270d5c1f5f3f34a10d7240702cfc4618ad1` | `starcaller-record/`: `p1/` the pair's `compare` outputs (`verdicts.json`, `report.md`, `alerts.tsv`, `questions.md`) and manifest; `r1/` and `f1/` the rerun `compare` outputs (full and `-focused`), manifests and scenario lists; `stamps/` the twelve verify_all `report.json`; `audit/` `coverage.json`, `coverage-r1.json`, `coverage-f1.json` (the record); `ledger/` the class file and ledger at `8858a4f653`; `plan/` `decisions.json`, the pair and rerun reports, the closing check, the closing alerts, the text-align list and `cost.json`; `BUILD.txt`; `README.md` |

`sha256sum -c starcaller-p1-verdict-set.tar.zst.sha256` from the folder checks it. A re-audit needs the server DBC
set whose Spell.dbc sha256 starts `4e4ed9ba`. Unpack with `zstd -dc starcaller-p1-verdict-set.tar.zst | tar -x` and
run, from the repository root (`A` is the unpacked `starcaller-record` folder):

```
python -B apps/coa-gameplay-test/conformance/conformance.py audit --class 26 \
  --clauses $A/ledger/starcaller_clauses.json \
  --results $A/p1/compare-run1 $A/p1/compare-run2 $A/r1/run{1..5}-focused $A/f1/run{1..5}-focused \
  --build 9b4b47555cd13974b496c99318a4f12c5e1c92edcbebc6428f4b63c9351876c8 \
  --manifest $A/f1/manifest.json --out coverage.json
```

It reproduces 477 claims, 476 behaviour, 0 data, 1 unproven (checked on 2026-12-02 from the unpacked archive).
