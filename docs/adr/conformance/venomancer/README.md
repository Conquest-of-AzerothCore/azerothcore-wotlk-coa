# Venomancer conformance ADRs

The Venomancer's (class 29) own conformance decisions: its fixes, their regressions and its class-scoped method choices.
They are numbered inside this folder from 0001, cited as "Venomancer ADR 00NN" (in JSON strings without a link), and
never renumbered once published. Decisions that bind every class stay in `docs/adr/` with the shared numbers
([ADR 0583](../../0583-class-conformance-adrs-live-in-a-per-class-folder.md)).

| ADR | Title | Note |
|---|---|---|
| [0001](0001-venomancer-base-data-and-extra-spells.md) | Venomancer base data and extra_spells | accepted; data |
| [0002](0002-venomancer-weapon-sets.md) | Venomancer weapon sets | accepted; data |
| [0003](0003-venomancer-single-level-curve.md) | Venomancer base values take the level curve once | accepted |
| [0004](0004-venomancer-spindlebind-spell-power-coefficient.md) | Spindlebind takes its 40% spell power coefficient | accepted |
| [0005](0005-venomancer-toxic-expulsion-o37-damage.md) | Toxic Expulsion deals its displayed damage (O-37) | accepted |
| [0006](0006-venomancer-death-spray-keeps-its-passive.md) | Death Spray keeps its passive when its buff lands | accepted |
| [0007](0007-venomancer-serpents-embrace-rank-2-scaling.md) | Serpent's Embrace rank 2 raises Serpent's Fang's spell power scaling | accepted |
| [0008](0008-venomancer-venoxis-rage-reaches-the-fungarian.md) | Venoxis Rage reaches the Fungarian | accepted |
| [0009](0009-venomancer-self-heal-procs-roll-once.md) | Self-heal procs roll their chance once | accepted |
| [0010](0010-venomancer-serpents-fang-heal-stops-at-max-level.md) | Serpent's Fang heal expects the per-level term stopped at MaxLevel | accepted; no server change |
| [0011](0011-venomancer-slimy-pool-targets-the-attacker.md) | Slimy casts Beetle Slime at the attacker | accepted |
| [0012](0012-venomancer-lethargy-reduces-hit-chance.md) | Lethargy reduces the enemy's chance to hit | accepted |
| [0013](0013-venomancer-mycelial-ring-heals-at-its-end.md) | Mycelial Ring heals the allies inside at its end | accepted |
| [0014](0014-venomancer-withering-venom-casts-miasma-at-the-target.md) | Withering Venom casts Miasma at the target | accepted |
| [0015](0015-venomancer-miasma-strikes-at-most-eight-enemies.md) | Miasma strikes at most eight enemies | accepted |
| [0016](0016-venomancer-rotfang-pierces-resistances.md) | Rotfang pierces resistances | accepted |
| [0017](0017-venomancer-toxic-expulsion-casts-its-slime-at-the-target.md) | Toxic Expulsion casts its slime at the target | accepted |
| [0018](0018-venomancer-beetle-slime-strikes-at-most-ten-enemies.md) | Beetle Slime strikes at most ten enemies | accepted |
| [0019](0019-venomancer-brood-trap-roots-players-for-six-seconds.md) | Brood Trap roots players for six seconds | accepted |
| [0020](0020-venomancer-avatar-of-shadra-copies-a-self-heal-once.md) | Avatar of Shadra copies a self heal once | accepted |
| [0021](0021-venomancer-chrysalis-releases-twelve-heals.md) | Chrysalis releases twelve heals | accepted |
| [0022](0022-venomancer-weakening-and-blight-venom-scale-with-spell-power.md) | Weakening Venom and Blight Venom scale with spell power | accepted |
| [0023](0023-venomancer-toxic-expulsion-strikes-five-enemies-in-all.md) | Toxic Expulsion strikes five enemies in all | accepted |
| [0024](0024-venomancer-dispelling-lethargy-makes-the-dispeller-lethargic.md) | Dispelling Lethargy makes the dispeller Lethargic | accepted |
| [0025](0025-venomancer-a-fang-or-widows-kiss-ends-skulk.md) | A Venom Fang or Widow's Kiss ends Skulk | accepted |
| [0026](0026-venomancer-client-texts-follow-the-server-values.md) | Venomancer client texts follow the server values | accepted; client text only (five rows) |
| [0027](0027-venomancer-owner-rulings-recorded-in-the-ledger.md) | Venomancer owner rulings recorded in the ledger | accepted; no server change |
| [0028](0028-venomancer-class-rolls-apply-chance-of-success-modifiers.md) | Venomancer class rolls apply chance-of-success modifiers | accepted; inert in play |
| [0029](0029-venomancer-blightcap-ingestion-venom-bolt-applies-blightcaps.md) | With Blightcap Ingestion, Venom Bolt applies Blightcaps | accepted |
| [0030](0030-venomancer-lethargy-also-applies-from-miasma.md) | Lethargy also applies from Miasma | accepted |
| [0031](0031-venomancer-roll-helper-for-neurotoxins-and-spider-lord.md) | Venomancer Roll helper for Deadly Neurotoxins and Spider Lord melee | accepted; inert in play |
| [0032](0032-venomancer-lethargy-drops-sporelord-trigger.md) | Lethargy no longer triggers Sporelord | accepted |
| [0033](0033-venomancer-brood-mark-spenders-require-spider-form.md) | Brood Mark spenders require Spider Form | accepted |
| [0034](0034-venomancer-client-texts-o25.md) | Venomancer client texts aligned under O-25 and lab render verification | accepted |

## Count of record

832 claim slots across 554 `claim` rows (576 rows in `venomancer_clauses.json` including 22 `no_claim` rows): **815
behaviour / 10 data / 4 alert / 3 open** (strict pair intersection **814 / 10 / 4 / 4**, differing only on slot `265.0`
`706940` / `804980 pushback_game_time`, which passed 5/5 `ok` in `pair/flips-1..5`; slot `57.0` `504339` is `behaviour`
again after wave H5). All 4 `alert` slots and 2 of the 3 `open` slots are standing owner-ruled status 2 (O-7, O-11,
O-16); the remaining `open` slot (`104.0` `520307`) is client-controlled falling steering (status 4 candidate).

The record is composed of the class-end pair on `fdb123472c`, its focused 5x flip reruns, waves H1 to H4 plus the
337-scenario delta run on `2fd549a3d0`, and wave H5's focused two-run prove pair on `226399b40b`:

| Part | Build | Runs | Generated at | Slots it settles |
|---|---|---|---|---|
| Class-end pair (`pair/run1`, `pair/run2`) | `d389b146` | 2026-12-02 09:35, 09:49 (3,760 scenarios each) | `fdb123472c` | 802 strict behaviour, plus the 10 data, 4 standing alert and 3 open slots |
| Focused flip reruns x5 (`pair/flips-1..5`) | `d389b146` | 2026-12-02 10:05–10:08 (17 scenarios each) | `fdb123472c` | `265.0` (5/5 `ok`; also 5/5 `ok` on `131.0` and `424.0` before H1/H2) |
| Waves H1 to H4 + delta (`final/delta-verify`) | `d389b146` | 2-run prove pairs (`verdicts/H1`..`H4`) + 337-scenario delta | `5f42cda37e`..`2fd549a3d0` (4,077 total) | 16 added/changed slots (`57.0`, `77.0`, `131.0`, `183.1`, `185.0`, `246.0`, `266.0`, `278.0`, `397.0`, `399.2`, `422.0`..`426.0`, `501.0`) |
| Wave H5 (`verdicts/H5/prove`) | `b374f965` | `20261202-113831`, `20261202-115345` (170 scenarios each) | `226399b40b` | Re-proves `57.0` (`504339` real charges), `77.0`, `246.0`, `278.0`, `399.2`, `501.0` (0 C++ change; `GitRevision.cpp.o` relink only) |

Builds: `d389b146` = worldserver sha256 `d389b14651118c7765670167dfa314b0ee68b96161338b22dc99604a601ade8a`; `b374f965` =
`b374f9657b9f0163f2f627664d73dd9f8c4815f2b9700233565d5b9543af574b`. `Spell.dbc` sha256
`4e4ed9ba1c2e10089b543182da6836b2298fdeafd61f8602dc25f79fe5facfa7` for every part.

Class 29 is not yet listed in `FINISHED_CLASSES` of `apps/coa-gameplay-test/conformance/snapshots.py` and
`snapshots/venomancer.json` is not committed yet (pending the finalization commit, ADR 0590). The
[class report](report.md) gives the coverage breakdown, the server fixes with their evidence, the finished-class rerun
results, owner rulings O-1 to O-24, tool gaps, and what could not be verified.

## Re-auditable verdict set

The verdict set (guide 9.9) is **not in the repository**: it currently lives in the gitignored working plan folder
`.agents/plans/venomancer-conformance/` (which is excluded from Git and not pushed with the branch). No off-repository
`.tar.zst` archive has been packed yet; where the final archive lives is the owner's call.

Working-record locations inside `.agents/plans/venomancer-conformance/`:

- `pair/`: `run1-compare/`, `run2-compare/`, `flips-{1..5}-compare/`, `audit-run1.json`, `audit-run2.json`,
  `gen/manifest.json`, `run1/report.json`, `run2/report.json`, `tally-slots-pair.json`, `report.md`.
- `final/`: `delta-compare/`, `audit-delta.json`, `audit-run1-merged.json`, `audit-run2-merged.json`,
  `gen/manifest.json`, `delta-verify/report.json`, `tally-final.json`, `source/report.json`, `rerun/rerun.json`,
  `flags-5x-summary.json`, `report.md`.
- `verdicts/H1/` to `verdicts/H5/`: each wave's two-run prove summary, compare outputs, and `audit-run{1,2}.json`.

Any re-audit (`conformance.py audit --class 29 --clauses ... --results ... --manifest ... --build <sha256>`) requires
the server DBC set whose `Spell.dbc` sha256 starts with `4e4ed9ba` (`profile.require_server_sha` refuses verdicts from
another set).
