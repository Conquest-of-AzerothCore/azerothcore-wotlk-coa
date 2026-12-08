# Stormbringer conformance ADRs

The Stormbringer's (class 16) own conformance decisions: its fixes, their regressions and its class-scoped method
choices. They are numbered inside this folder from 0001, cited as "Stormbringer ADR 00NN" (in JSON strings without a
link), and never renumbered once published. Decisions that bind every class stay in `docs/adr/` with the shared
numbers ([ADR 0583](../../0583-class-conformance-adrs-live-in-a-per-class-folder.md)).

| ADR | Title | Note |
|---|---|---|
| [0001](0001-stormbringer-base-spells-in-extra-spells.md) | Stormbringer base spells in extra_spells | accepted |
| [0002](0002-stormbringer-weapon-sets.md) | Stormbringer weapon sets | accepted |
| [0003](0003-arm-of-thorim-static-scaling.md) | Arm of Thorim scales with the Static held at cast start | accepted (Q-sb-4 B, log-read hypothesis) |
| [0004](0004-water-spells-higher-school-spell-power.md) | Brine, Torrential Wrath and Deluge take the higher of Frost and Nature spell power | accepted (Q-sb-5 A) |
| [0005](0005-brine-takes-shock-modifiers.md) | Brine takes the Shock-only modifier talents | accepted (Q-sb-6 A) |
| [0006](0006-static-scales-talent-chances-by-its-modifier.md) | Static raises Electrocutioner and Lightning Rod chances through its DBC modifier | accepted (Q-sb-7 A) |
| [0007](0007-shocking-aegis-lowers-crit-taken.md) | Shocking Aegis lowers the chance to be critically struck, against its DBC sign | accepted (Q-sb-8 A, owner exception) |
| [0008](0008-two-school-term-for-triggered-hits.md) | Eye of the Storm, Drown's burst and Conduction take the higher-school spell power term | accepted |
| [0009](0009-eye-of-the-storm-end-hit-amount.md) | Eye of the Storm's end hit moves its triggered amount to the damage effect | accepted |
| [0010](0010-call-of-the-maelstrom-player-limit.md) | Call of the Maelstrom lasts eight seconds against players | accepted (engine file `SpellMgr.cpp`) |
| [0011](0011-thunder-wave-volt-damage-bonus.md) | Thunder Wave's bonus against Volt is applied at damage time | accepted |
| [0012](0012-raging-zephyr-lifetime-in-combat.md) | Raging Zephyr lasts its duration in combat too | accepted |
| [0013](0013-skyfall-marker-on-the-flurry-route.md) | Skyfall's marker strikes on the Air Elemental's next damage | accepted |
| [0014](0014-overload-mechanical-player-duration.md) | Overload Mechanical lasts 8 sec on a player | accepted |
| [0015](0015-never-strikes-twice-after-electrocutioner.md) | Never Strikes Twice? strikes again after an Electrocutioner cast | accepted (Q-sb-10 A) |
| [0016](0016-air-elemental-casts-count-the-level-term-once.md) | The Air Elemental's Flurry and Skyfall casts count the level term once | accepted |
| [0017](0017-storm-barrier-makes-ranged-attacks-miss.md) | Storm Barrier makes ranged attacks miss past the 60% clamp | accepted (Q-sb-13 A, engine file `Unit.cpp`) |
| [0018](0018-flurry-curse-raises-magic-damage-taken.md) | The Flurry curse raises Magic damage taken, against its DBC sign | accepted (Q-sb-12 A, owner exception) |
| [0019](0019-unbound-elementalist-applies-once-the-air-elemental-exists.md) | Unbound Elementalist applies once the Air Elemental exists | accepted |
| [0020](0020-the-air-elemental-casts-the-aurat-scripts-empowerment.md) | The Air Elemental casts the Aurat Scripts empowerment | accepted |
| [0021](0021-stormbringer-owner-rulings-q-sb-1-to-q-sb-13.md) | Stormbringer owner rulings Q-sb-1 to Q-sb-13 and owner rules O-a to O-g | accepted |
| [0022](0022-stormfury-spends-its-static-while-casting.md) | Stormfury spends its Static while another spell is being cast | accepted (shared CoA file `AscensionCompat.cpp`) |
| [0023](0023-kiss-of-the-clouds-shield-adds-intellect.md) | Kiss of the Clouds' shield adds the caster's Intellect | accepted |
| [0024](0024-kinetic-energy-keeps-its-first-duration.md) | Kinetic Energy keeps the duration of its first application | accepted |
| [0025](0025-crushing-pressure-applies-its-fields.md) | Crushing Pressure applies its fields 803567 and 803569 | accepted |
| [0026](0026-avianas-blessing-lowers-threat.md) | Aviana's Blessing lowers the threat generated | accepted |
| [0027](0027-fast-as-lightning-reaches-the-electrocute.md) | Fast as Lightning reaches the Electrocute that uses up Electrocutioner | accepted |
| [0028](0028-critical-circuit-refunds-after-the-spend.md) | Critical Circuit refunds its Static after the spender's cost | accepted |
| [0029](0029-calm-the-storm-spends-ten-static.md) | Calm the Storm spends 10 Static | accepted (shared CoA file `AscensionCustomResourceData.h`) |
| [0030](0030-crushing-pressure-lengthens-crowd-control-of-every-caster.md) | Crushing Pressure lengthens the crowd control of every caster on a target in its field | accepted (class-end ADR, M-4-4) |

## Count of record

418 claims: 418 behaviour, 0 data, 0 unproven; not_measured 16, tool_gaps_pending 0. All runs of the record ran on one
build, worldserver sha256 `0e302eb9361b18479c10487681c62bf4ca6a76e369d639d4be1f679a72ea18ce`, built at `3d10532463`
(the branch after the merge of `origin/main` `cc07575079`); the later commits of the record changed the class file and
the ledger only. Server DBC set: Spell.dbc sha256 `4e4ed9ba...`. The audit merges, in order:

| Part | Runs | Claims it settles |
|---|---|---|
| P-1: class-end pair | 20261208-134500, 20261208-135824 (3100 generated scenarios each, all passed) | 407 behaviour, 11 unproven |
| R-1: unproven claims and flips | 20261208-144353 to -151226 (662 scenarios, five times, all passed) | the eleven claims (48, 88, 195, 288, 310, 313, 316, 319, 345, 376, 415) |
| F-1 step 0: one thin label resized | 20261208-152158 to -153349 (390 scenarios, five times, all passed) | none moved; `705663 low_health_crit_30` at 280 parts |
| I-4 (O-g review): claim 151 by a real cast | 20261208-162951 to -163253 (7 scenarios, five times, all passed) | none moved; `681110 magic_taken_cast` added to claim 151 |

P-1 alone read 407 / 0 / 11. Seven claims lacked a landed hit at spell power after the `spell_bonus_data` rows of the
branch (the earlier audits had kept a value verdict judged before those rows), three hit-ratio entries were sized
below their proved size, and one fixture could miss; the [class report](report.md), section 2, gives each cause and
fix. No server change was made after P-1.

Class 16 is registered in `FINISHED_CLASSES` and `GENERATIONS` with its digest file `snapshots/stormbringer.json`
(3351 digest entries, the manifest included). The record `stormbringer/all` of the `coa-conformance-records`
repository is the P-1 run 1 compare output (owner rule O-e).

## Re-auditable verdict set

The set (guide 9.9) is not in the repository: it is 251 MB unpacked (the two generated manifests alone are 129 MB),
as for the Runemaster. It lives in `~/coa-resources/conformance-archives/stormbringer/` on the workstation; the owner
copies the folder to the `conformance-archives/stormbringer/` folder of his USB coa-resources drive himself.

| File | Bytes | SHA-256 | Contents |
|---|---|---|---|
| `stormbringer-final-verdict-set.tar.zst` | 1886600 | `153cba7053b3b3c36a720dac445f845440b71c8c131e6324785827492af4fc8f` | `stormbringer-record/`: `p1/` the pair's two compare outputs, manifest and list; `r1/` and `f1/` the five reruns of each, manifests and lists; `i4/` the five I-4 compare outputs (O-g review), manifest and list; `stamps/` the seventeen verify_all `report.json`; `audit/` `coverage.json` (P-1 alone), `coverage-r1.json` (the record before I-4) and `coverage-i4.json` (the record with the I-4 runs); `ledger/` the class file and ledger at `52382af552`; `ledger-i4/` the class file and ledger at `785549e6aa`; `manifests/` the full generations used by the audits; `plan/` the decisions log, P-1, R-1 and K-1 reports, mentor M-19, `cost.json`; `BUILD.txt`; `README.md` |

`sha256sum -c stormbringer-final-verdict-set.tar.zst.sha256` from the folder checks it. Unpack with
`zstd -dc stormbringer-final-verdict-set.tar.zst | tar -x` and run, from the repository root at `52382af552` or later
(`A` is the unpacked `stormbringer-record` folder):

```
python -B apps/coa-gameplay-test/conformance/conformance.py audit --class 16 \
  --clauses $A/ledger/stormbringer_clauses.json \
  --results $A/p1/compare-run1 $A/p1/compare-run2 $A/r1/run1 $A/r1/run2 $A/r1/run3 $A/r1/run4 $A/r1/run5 \
    $A/f1/run1 $A/f1/run2 $A/f1/run3 $A/f1/run4 $A/f1/run5 \
  --manifest $A/manifests/full-manifest-f1.json \
  --build 0e302eb9361b18479c10487681c62bf4ca6a76e369d639d4be1f679a72ea18ce --out coverage.json
```

It reproduces 418 claims, 418 behaviour, 0 data, 0 unproven (checked on 2026-12-08 from the unpacked archive).
The archive also holds the I-4 change of the O-g review (the `681110 magic_taken_cast` entry in `ledger-i4/`, its
label and the five I-4 compare outputs in `i4/`); its own README gives the second audit command, which reproduces
418 / 0 / 0 with that label ok (checked on 2026-12-08 from the repacked and unpacked archive). The count is the same
with or without them.
