# Reaper conformance ADRs

The Reaper's (class 30) own conformance decisions: its fixes, their regressions and its class-scoped method choices.
They are numbered inside this folder from 0001, cited as "Reaper ADR 00NN" (in JSON strings without a link), and
never renumbered once published. Decisions that bind every class stay in `docs/adr/` with the shared numbers
([ADR 0583](../../0583-class-conformance-adrs-live-in-a-per-class-folder.md)).

| ADR | Title | Note |
|---|---|---|
| [0001](0001-reaper-base-spells-in-extra-spells.md) | Reaper base spells in extra_spells | accepted |
| [0002](0002-reaper-weapon-sets.md) | Reaper weapon sets | accepted |
| [0003](0003-reaper-power-coefficients.md) | Reaper attack power coefficients from the tooltips | accepted |
| [0004](0004-ethereal-guard-joins-the-raid-damage-reduction-group.md) | Ethereal Guard joins the raid damage reduction group | accepted |
| [0005](0005-doomrend-on-a-ruin-target-grants-ruinous-frenzy.md) | Doomrend on a Ruin target grants Ruinous Frenzy | accepted |
| [0006](0006-painmail-keeps-only-the-hit-handler.md) | Painmail keeps only the hit handler | accepted |
| [0007](0007-between-shadows-grants-through-its-proc-only.md) | Between Shadows grants its Reaped Soul through its proc only | accepted |
| [0008](0008-tormented-soul-heal-follows-its-tooltip.md) | Tormented Soul heal follows its tooltip | accepted |
| [0009](0009-dirge-dagger-factor-with-a-dagger-in-either-hand.md) | Dirge dagger factor with a dagger in either hand | accepted |
| [0010](0010-deathstalker-applies-anxiety-only-to-humanoids.md) | Deathstalker applies Anxiety only to Humanoids | superseded by 0020 |
| [0011](0011-soulslam-generates-its-runic-power.md) | Soulslam generates its Runic Power | accepted |
| [0012](0012-darkrend-scythe-stacks-without-refreshing.md) | Darkrend Scythe stacks without refreshing | accepted |
| [0013](0013-reliquary-launches-one-soul-bolt-per-stored-soul.md) | Reliquary of the Lost launches one Soul Bolt per stored soul | accepted; launch timing superseded by the owner design of 2026-12-28 |
| [0014](0014-masochistic-rage-self-damage-scales-with-attack-power.md) | Masochistic Rage self damage scales with attack power | accepted |
| [0015](0015-deathstalker-breaks-when-the-reaper-deals-damage.md) | Deathstalker breaks when the Reaper deals damage | accepted |
| [0016](0016-spectral-summon-threat-goes-to-the-reaper.md) | Spectral Warden and Spectral Scythe threat goes to the Reaper | accepted |
| [0017](0017-reliquary-consumes-shattered-blood.md) | Reliquary of the Lost consumes Shattered Blood | accepted |
| [0018](0018-spectral-summons-get-warden-of-the-lost-on-arrival.md) | Spectral summons get Warden of the Lost on arrival | accepted |
| [0019](0019-soul-strike-sends-the-spectral-scythes-to-its-target.md) | Soul Strike sends the Spectral Scythes to its target | accepted |
| [0020](0020-deathstalker-applies-anxiety-to-every-creature-type.md) | Deathstalker applies Anxiety to every creature type | accepted |
| [0021](0021-decimate-damage-reaches-its-8-yard-cone.md) | Decimate damage reaches its 8 yard cone | superseded by the owner design of 2026-12-27 |
| [0022](0022-jailers-call-scales-with-attack-power.md) | The Jailer's Call scales with attack power | accepted |
| [0023](0023-deathstalker-speed-only-within-range-of-the-mark.md) | Deathstalker speed only within range of the mark | accepted |
| [0024](0024-spiritual-reflexes-dodge-through-its-aura.md) | Spiritual Reflexes grants its dodge through its aura | accepted |
| [0025](0025-wraithblade-shadow-part-scales-with-attack-power.md) | Wraithblade's Shadow part scales with attack power | accepted |
| [0026](0026-wraithblade-ignores-resistances-and-absorption.md) | Wraithblade ignores resistances and absorption | accepted |
| [0027](0027-gravesite-scales-with-attack-power.md) | Gravesite scales with attack power | accepted |
| [0028](0028-harvesting-grounds-pulls-back-at-the-radius-it-leaves.md) | Harvesting Grounds pulls back at the radius it leaves | accepted |
| [0029](0029-trust-order-live-logs-then-dbc-then-tooltip.md) | Trust order: live logs, then DBC values, then tooltip text | accepted for the Reaper; G-44 proposed |
| [0030](0030-soul-infusion-spenders-energize-through-355461.md) | Soulrend, Doomrend, Requiem and Withering Touch energize through Energize Runic Power 355461 | accepted (owner, Q-ex-1); amount superseded by 0032 |
| [0031](0031-tormented-souls-energizes-per-reaped-soul.md) | Tormented Souls energizes Runic Power once per consumed Reaped Soul | accepted (owner, F-ex-1) |
| [0032](0032-reap-and-soul-infusion-spenders-runic-power-amounts.md) | Reap grants 20 Runic Power and the Soul Infusion spenders roll 20 to 30 | accepted (owner, player recollection); Backswing note amended by 0033; Reap part superseded by 0034 |
| [0033](0033-backswing-reaches-only-reap-and-dirge.md) | Backswing raises the Runic Power of Reap and Dirge only | accepted (owner ruling) |
| [0034](0034-reap-energizes-through-355461.md) | Reap energizes through Energize Runic Power 355461 | accepted (owner ruling) |
| [0035](0035-reaper-client-texts-state-the-server-values.md) | Reaper client texts state the server values | accepted (owner ruling) |
| [0036](0036-reaper-live-parity-fixes.md) | Reaper live-parity fixes | accepted |

## Count of record

394 parts (383 claims): status 1 = 379, 2 = 15, 3 = 0, 4 = 0, 5 = 0, none left without a final status (guide 9.9,
ADR 0590). No single pair holds the record: it layers the verdicts of nine parts (A-I) run on ten worldserver builds,
each judged with `compare --build` on the build it ran on. The status counts come from the `retally.sh` re-tally of
A-F (layer order per run: A, then B/C, then D, then E, then F; a later verdict of the same label replaces the earlier
one). G, H and I rerun labels of claims already at status 1 after the three Runic Power rulings (Reaper ADRs 0032,
0033, 0034); every ledger label they read is ok in both runs of each pair and in each rerun, so no status changes, and
they were not re-tallied:

| Part | Build (worldserver sha256) | Runs | Generated at | Claims it settles |
|---|---|---|---|---|
| A: class-end pair final01 | 7c0d42b3...94c4 (head 453df60305) | 20261130-194357, 20261130-200137 (1681 scenarios each) | 453df60305 | 352 parts alone (340 status 1, 12 status 2); 32 more with B or C |
| B: focused pair after the pair | f19129f3...ecbf3 (c34aa7cc3a, same source as A) | 20261130-203037, -203333, -203512 | 76998db284, 45dea42a49 | 276, 326, 349.2 alone; 31 parts with A |
| C: value-803985 x5 | f19129f3...ecbf3 | 20261130-203654 .. -203919 (-203654 and -203731 layered) | fa586c6e75 | 282 with A |
| D: final close batch | bf314466...575a (source tree da34e7e002, final server source before F) | 20261130-212541, 20261130-212640 (43 scenarios each) | df5af90bb5 | 96, 142, 195, 196, 197 |
| E: row E focused pair | 93b81dcf...a79b (b358f083d3, same server source as D) | 20261130-214441, 20261130-214614 (16 scenarios each) | 915bf63819 | 30, 96 (soul_strike_damage), 140 (spell_pen) |
| F: extra-spell pairs and Runic Power fix pair | b5bfbae0...81c6 (227138f746); b20a7ffc...ae2f (6389b75bb223, the server source of F; G, H and I change it) | 20261130-220920, -221033; 20261130-221228, -221335 (Thresh); 20261201-084757, -084914 (RP fix) | c0a7f2bdb1, 26cfdf4bd1, 6389b75bb2 | labels added, no status change: 27, 91, 94, 272, 382; 37, 157, 161, 249, 359 |
| G: Runic Power recollection pair (ADR 0032) | pair: 0258b112... (built from an uncommitted tree at 24595ce5e321 whose content equals 19deb15fbf / a18bf74a37); reruns: 59bc1afc...0c66 (clean 0947ef7c35) | pair 20261201-093028 (30/31; the #2177 recast resisted by the dummy, not the energize), -093146 (31/31); reruns 20261201-094154, -094244, -094330, -094420, -094506 (31/31 each); compare 21/21 ok per pair run | a18bf74a37 | label changes, no status change: 27, 157, 161, 225, 249, 359 |
| H: Backswing reach pair (ADR 0033) | ab69cc0a2fe4... (built from an uncommitted tree at 99f4e49b46f8 whose C++ equals 5cc6ab54a2) | pair 20261201-101919, -102033 (16/16 each, compare 13/13 ok); reruns 20261201-102156, -102311, -102425, -102540, -102654 (16/16 each, compare 65/65 ok) | 25835025d2 | labels added, no status change: 225 (+8) |
| I: Reap on 355461 pair (ADR 0034) | 61efc40bac56... (clean 3c54b28c14) | pair 20261201-113214, -113412 (69/69 each: 59 generated + 10 catalog; every ledger label ok); reruns 20261201-113545, -113659, -113816, -113930, -114049 (6/6 each, compare 25/25 ok) | 3c54b28c14 | label changes, no status change: 27, 225; every other Runic Power label of the class rerun on this build (37, 84, 91, 157, 161, 249, 272, 359) |
| J: combined head (ADR 0034 with the ADR 1424 reflection fix) | 5dc108ca... (clean ae135d929b) | 20261201-124210, -124345 (72/72 each: 58 generated + 10 Runic Power catalog + 4 resilience catalog; compare 58 ok, 0 alert, 1 unmodelled) | 372059c5ae | no status change: row I's labels rerun on the combined build; Backswing 706790 effect 0 static reads unmodelled by ADR 0033 |

Claims 45.1 and 61 are status 2 by ruling, without a label. Every compare reports 0 results refused as another build;
flips 0 in every pair and 0 against the record. The server changes after A's head reach only 705413 (Reaper ADR 0028)
and 300979 (Reaper ADR 0027), both settled in D, and the Runic Power gains of Soulrend, Doomrend, Requiem, Withering
Touch and Tormented Souls (Reaper ADRs 0030 and 0031), settled in F, and the Reap and spender amounts of ADR 0032
(`AscensionReaperRunicPowerGains.cpp`, 359504), settled in G, the Backswing reach of ADR 0033, settled in H, and
Reap's return to 355461 (ADR 0034), settled in I, whose pair reruns every Runic Power label of the class on a clean
build of the final server source. Row J reruns that selection and the resilience scenarios of ADR 1424 on the
combined build of the final server source (the reflection fix joins it). The [class report](report.md) gives the
per-label origin, the coverage by status, the server fixes with their evidence, the owner rulings, the tool gaps and
what could not be verified.

Class 30 is registered in `FINISHED_CLASSES` and `GENERATIONS` with its digest file `snapshots/reaper.json` (1749
generated files); the ten finished classes match their digests.

## Re-auditable verdict set

The set (guide 9.9) is not in the repository, as for the Ranger (owner answer Q-r43-1, 2026-11-29). It lives in
`~/coa-resources/conformance-archives/reaper/` on the workstation; the owner copies the folder to the
`conformance-archives/reaper/` folder of his USB coa-resources drive himself.

| File | Bytes | SHA-256 | Contents |
|---|---|---|---|
| `reaper-final01-record-layers.tar.zst` | 1914369 | `8a053983003fc8d422b09fd15f5b2959baa4a79d3dd20cdc2e850be836a44bf3` | `reaper-record/archive-layers/`: every layer of the record (`A/`, `B-C/`, `D/`, `E/` with their `compare` outputs, manifests and ledgers), `scripts/retally.sh` with `cycle-final.json` (part D step) and `scripts/rowE/retally.sh` with `cycle-rowE.json` (the record), `tally/` (status, `decisions.json`, checkpoint), `README.md`; `reaper-record/archive/`: the pair's `compare` outputs, coverage audits, `final01-status`, both verify_all `report.json`, `manifest.json`, ledger, `BUILD.txt`; `reaper-record/pair-out/`: the cycle's output (gate, logs, checkpoint, cycle summary) |
| `reaper-final01-record-layer-F.tar.zst` | 567754 | `65a866b8d2816f3c492373cf5b3c22a1dd165137af49a014964e6dc9c3a5e388` | `reaper-record/archive-layers-F/`: layer F (`F/extra/` the extra-spell and Thresh pairs, `F/fixex/` the Runic Power fix pair, with their `compare` outputs and focused manifests; `F/manifest-a6050b2740.json`, the audit manifest), `scripts/rowF/retally.sh` with `cycle-rowF.json` (the record), `tally/` (status, coverage, `decisions.json`, checkpoint), `ledger-a6050b2740/` (class file and ledger), the generator table, fix notes, owner questions and the `audit-extra` line, `README.md` |

Each archive has its `.sha256` (`sha256sum -c` from the folder). Six builds hold the record, so every layer is
archived with its re-tally scripts and configs; the second archive adds layer F to the first. A re-audit needs the
server DBC set whose Spell.dbc sha256 starts `4e4ed9ba` (`profile.require_server_sha` refuses verdicts of another
set). Unpack with `zstd -dc reaper-final01-record-layers.tar.zst | tar -x` and follow
`reaper-record/archive-layers/README.md` (`scripts/rowE/retally.sh` with `E1=20261130-214441 E2=20261130-214614`),
then unpack `reaper-final01-record-layer-F.tar.zst` the same way and run
`reaper-record/archive-layers-F/scripts/rowF/retally.sh` for the record. The scripts name the working-record paths of
the class branch's worktree (`P=` and `CONF=` at their top): point them at the unpacked folders and the conformance
tool first.
