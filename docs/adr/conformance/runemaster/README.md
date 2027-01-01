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
| [0006](0006-runemaster-review-follow-up-i-1-to-i-3.md) | Runemaster review follow-up I-1 to I-3 | accepted (review RV-1 of PR #15180; its owner question answered by ruling O-p, appended) |
| [0007](0007-fracture-and-warp-break-stealth.md) | Fracture and Warp break stealth | accepted (owner ruling of 2026-12-08, supersedes ADR 0003 Q-rm-1) |
| [0008](0008-warpdagger-breaks-stealth-only-on-damage.md) | Warpdagger breaks stealth only on arrival damage | accepted (owner ruling of 2026-12-12, supersedes ADR 0007 for Warpdagger; owner exception against the DBC) |
| [0009](0009-weapon-engravings-roll-on-their-own-weapon.md) | Weapon engravings roll on their own weapon's hits; a spell from no hand draws one engraving | accepted (owner ruling of 2026-12-15, afternoon: the weapon enchantment model replaces the morning rule; supersedes the proc part of the #10466 precedent) |
| [0010](0010-phase-out-drops-combat-inside-dungeons.md) | Phase Out drops combat inside dungeons | accepted (owner ruling of 2026-12-15, a Runemaster exception to the stock sanctuary rule) |
| [0011](0011-only-the-transformed-button-casts-runic-obliteration.md) | Only the transformed button casts Runic Obliteration; a Primordial Blast request casts the top rank | accepted (owner rulings of 2026-12-15 and 2026-12-16, option B2; supersedes the #6381 cast redirect and the #15393 server-only redirect for `805742`) |
| [0012](0012-different-engravings-roll-independently-on-spells.md) | Two engravings of different elements roll independently on damage from no hand | proposed (ruling of 2026-12-19 from the CoA live game, for owner review; supersedes the ADR 0009 draw for different elements) |
| [0013](0013-unleashed-frost-glyph-scales-with-spell-power.md) | Unleashed Frost Glyph scales with 0.25 spell power | proposed (live combat logs reported 2026-12-19, for owner review; an exception to the tooltip) |
| [0014](0014-glyphic-ruin-consumes-glyphs-on-cast.md) | Glyphic Ruin unleashes the Glyphs when its cast completes | proposed (in-game report and live combat logs reported 2026-12-19, for owner review) |
| [0015](0015-runemaster-live-parity-fixes.md) | Align Runemaster live parity across resolved copies, periodic crits, engravings, Wild Steam, Air, and Leyfrost | accepted (Ascension Aug 2026 Patch M live logs vs Rexxar production logs) |
| [0016](0016-weapon-engravings-roll-independently-on-melee.md) | Two engravings of different elements roll independently on melee swings too | accepted (owner ruling of 2026-12-20, option 2; supersedes melee hand-binding of ADR 0009/0012; keeps same-element 50/50 draw) |
| [0018](0018-ice-engraving-deals-less-than-its-tooltip.md) | Ice Engraving uses 34% spell power and 21% attack power | proposed (contributor ruling of 2027-01-01) |
| [0019](0019-scroll-of-magic-raises-the-flame-glyph-periodic-damage.md) | Scroll of Magic raises the periodic damage of Unleashed Flame Glyph | proposed (contributor ruling of 2027-01-01) |
| [0020](0020-runic-obliteration-scales-with-attack-power.md) | Runic Obliteration missiles scale with attack power like Primordial Blast | proposed (contributor ruling of 2027-01-01) |

## Count of record

429 claims: 429 behaviour, 0 data, 0 unproven; not_measured 68, tool_gaps_pending 0. The owner asked for a behaviour
test of every data claim (O-j-3, 2026-12-07); this record supersedes the class-end count of 289 behaviour / 140 data
/ 0 unproven. `conformance.py audit --build` restamps every merged verdict with the record build
`4fbd3a994c32222a06ef927f9c7ea21df19beb51ecc5638b98d801fce8a65b61` (built at `11963344cb`; `2d1f13a4b5` changed
scenario JSON only); the stamp does not say which build measured a verdict (see below). The count merges 361 compare
outputs (the 359 of the final set and the two of the round 13 run) over the base `c0/compare`:

| Part | Runs | Claims it settles |
|---|---|---|
| P-1: class-end pair | 20261206-211212, 20261206-212139 (3104 generated scenarios each, all passed), build `1f7def36...` | 283 behaviour, 140 data, 6 unproven |
| R-1: flips and unproven claims | 20261206-214131 to -214559 (110 scenarios, five times, all passed), same build | the six claims (23, 99, 103, 127, 144, 239) |
| D-1: data-claim lots E, R, S, passes 2, 2b, 3 | counted pairs on the lot builds | the 140 data claims, one behaviour label each |
| Lane F rounds 10 to 13 | counted pairs on the lane F builds | fixes F-22 to F-26 (ADR 0005), 402 sized crit runs (Ice Engraving, and Icebound Momentum since review finding I-1, ADR 0006), 407 |
| I-16, I-17, I-18b | integration compares; I-18b pairs on the record build | `807823` radius, `801096 arcane_bonus_one/two` |

Where each set ran: the P-1 pair and the R-1 reruns ran on build `1f7def36...` at `a0e37b8d6a`, before the
`origin/main` merge (monster resistance) and before fixes F-22 to F-26. The D-1, pass and lane F verdicts ran on their
own lot or lane builds before the final integration; the round 13 run (`807496 momentum_firebrand_crit`) ran on the
lane F build of `da2a74c6bf` (worldserver sha256 `b8ebd7408f6829af...`), whose three Runemaster sources differ from
the record build's. Only the I-18b step e and its counted pairs ran on the record build itself. On the record
build, the 233 `runemaster-*` catalog scenarios ran once (225 passed, the 8 known failures of the report, section 7).
The [class report](report.md) gives the coverage by evidence, the server fixes with their evidence, the owner rulings,
the client texts to align, the tool changes, the cost and what could not be verified.

Class 32 is registered in `FINISHED_CLASSES` and `GENERATIONS` with its digest file `snapshots/runemaster.json`
(4440 digest entries at `da2a74c6bf`, the manifest included).

## Re-auditable verdict set

The set (guide 9.9) is not in the repository: it is 32 MB unpacked, as for the Ranger, the Reaper and the Starcaller
(owner answer Q-r43-1, 2026-11-29). It lives in `~/coa-resources/conformance-archives/runemaster/` on the workstation;
the owner copies the folder to the `conformance-archives/runemaster/` folder of his USB coa-resources drive himself.

| File | Bytes | SHA-256 | Contents |
|---|---|---|---|
| `runemaster-final-verdict-set.tar.zst` | 710465 | `a4aad127b438eb0584160c5a06d61576d7a30836847218be6f17c076c61c4029` | `runemaster-final-record/`: `results/NNN-*` the 359 compare outputs in merge order (`results-order.tsv` names each working path), including the P-1 pair and the R-1 reruns; `base/c0-compare`; `ledger/` the ledger and class file at `2d1f13a4b5`; `audit/coverage-final.json` (the record); `stamps/` the I-18 and I-18b verify_all `report.json`; `plan/` the decisions log, mentor batches M-15 to M-18, the I-16 to I-18b, D-X and lane F reports, `cost.json` and the 140 data-claim list; `BUILD.txt`; `README.md` |
| `runemaster-r13-supplement.tar.zst` | 50753 | `2da2e0ce75e99f0df068a8d8d75adbd501aeca12a4e776e5e9acde893fce4bab` | `runemaster-r13-supplement/`: `run1`, `run2` the two compare outputs of the sized Icebound Momentum crit run (prove `r13i1s`, lane F round 13), `audit-r13.json` the audit that merges them, `README.md` |
| `runemaster-p1-verdict-set.tar.zst` | 669080 | `1c4f16d96acbf5cf521c983c1916f4c4beba0ab841ce47f1be056525799bd34d` | the superseded P-1 + R-1 record (289 / 140 / 0 on build `1f7def36...`), kept |

`sha256sum -c <file>.sha256` from the folder checks each. A re-audit needs the server DBC set whose Spell.dbc sha256
starts `4e4ed9ba`. Unpack with `zstd -dc runemaster-final-verdict-set.tar.zst | tar -x` and run, from the repository
root at `da2a74c6bf` or later (`A` is the unpacked `runemaster-final-record` folder, `B` the unpacked
`runemaster-r13-supplement` folder; the ledger is the repository's, whose claim 402 row names the round 13 label):

```
python -B apps/coa-gameplay-test/conformance/conformance.py audit --class 32 \
  --clauses apps/coa-gameplay-test/conformance/classes/runemaster_clauses.json --base-results $A/base/c0-compare \
  --results $(ls -d $A/results/* | sort) $B/run1 $B/run2 \
  --build 4fbd3a994c32222a06ef927f9c7ea21df19beb51ecc5638b98d801fce8a65b61 --out coverage.json
```

It reproduces 429 claims, 429 behaviour, 0 data, 0 unproven, not_measured 68 (checked on 2026-12-07 from the unpacked
archives; `$A/ledger/` keeps the ledger of `2d1f13a4b5`, which reproduces the same count without `$B`).
