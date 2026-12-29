# Ranger conformance ADRs

The Ranger's (class 21) own conformance decisions: its fixes, their regressions and its class-scoped method choices.
They are numbered inside this folder from 0001, cited as "Ranger ADR 00NN" (in JSON strings without a link), and
never renumbered once published. Decisions that bind every class stay in `docs/adr/` with the shared numbers
([ADR 0583](../../0583-class-conformance-adrs-live-in-a-per-class-folder.md)).

| ADR | Title | Note |
|---|---|---|
| [0001](0001-ranger-base-spells-in-extra-spells.md) | Ranger base spells in extra_spells | accepted |
| [0002](0002-ranger-weapon-sets.md) | Ranger weapon sets | accepted |
| [0003](0003-ranger-power-coefficients.md) | Ranger attack power coefficients from the tooltips | accepted |
| [0004](0004-ranger-dagger-in-either-hand.md) | Ranger dagger bonus with a dagger in either hand | accepted |
| [0005](0005-hunting-quiver-critical-chance-against-beasts-and-dragonkin.md) | Hunting Quiver raises critical strike chance against Beasts and Dragonkin | accepted |
| [0006](0006-toxic-dart-ranged-haste-on-period-and-duration.md) | Toxic Dart's ranged haste shortens its period and its duration | accepted |
| [0007](0007-adaptations-need-no-form.md) | The Adaptations need no form; Guise and Toxic Dart keep Elude | accepted; no server change |
| [0008](0008-studded-arrows-exact-quick-shot-percent.md) | Studded Arrows raises Quick Shot damage by exactly its percent | accepted |
| [0009](0009-searing-quiver-fire-share-counts-the-tuning-once.md) | Searing Quiver's Fire Arrows deal 15% of the shot the Ranger dealt | accepted |
| [0010](0010-headshots-only-stacks-from-ticks.md) | Headshots Only stacks only from periodic damage | accepted; no server change |
| [0011](0011-lethal-cunning-advantage-on-elude-entry.md) | Lethal Cunning grants an Advantage stack on entering Elude | accepted |
| [0012](0012-rapid-strikes-strikes-on-auto-attacks.md) | Rapid Strikes strikes again on melee and ranged auto attacks | accepted |
| [0013](0013-skirmisher-carries-its-toxic-dart-aura.md) | Skirmisher carries its Toxic Dart damage and tick rate aura | accepted |
| [0014](0014-horns-join-the-raid-critical-and-haste-groups.md) | Horn of War and Horn of Alacrity join the raid critical strike and haste groups | superseded by 0047 |
| [0015](0015-snatch-disarm-lasts-three-seconds.md) | Snatch's disarm lasts 3 seconds | accepted |
| [0016](0016-neurotoxin-silence-keeps-the-spent-advantage.md) | Neurotoxin Arrow's silence keeps the Advantage the arrow spent | accepted |
| [0017](0017-elven-enchantments-exact-searing-quiver-percent.md) | Elven Enchantments raises Searing Quiver's percent by exactly 25% | accepted |
| [0018](0018-marked-for-death-needs-a-target-below-35-percent.md) | Marked for Death needs a target below 35% health | accepted |
| [0019](0019-falconstrike-deals-ranged-weapon-damage.md) | Falconstrike deals ranged weapon damage | accepted |
| [0020](0020-serrations-poisoned-bonus-reaches-every-ability.md) | Serrations' poisoned bonus reaches every Ranger ability | accepted |
| [0021](0021-skirmishers-quiver-critical-damage-every-school.md) | Skirmisher's Quiver raises critical damage of every school | accepted |
| [0022](0022-horn-of-perseverance-emanates-from-the-ranger.md) | Horn of Perseverance emanates from the Ranger | accepted |
| [0023](0023-petals-reach-the-red-dream-flower.md) | Petals reach the red Dream Flower | accepted |
| [0024](0024-skydiver-lasts-for-woodland-stalker-rangers.md) | Skydiver lasts through Backstep's leap for Rangers who know Woodland Stalker | accepted |
| [0025](0025-skydiver-is-consumed-by-the-next-skullpiercer.md) | Skydiver is consumed by the next Skullpiercer or Precision Shot | accepted |
| [0026](0026-skullpiercer-at-full-advantage-and-skydiver-resets-backstep.md) | A Skullpiercer at full Advantage and 10 Skydiver stacks resets Backstep's cooldown | accepted |
| [0027](0027-beatdown-polearm-chance-needs-a-polearm.md) | Beatdown's polearm chance helper needs a polearm | accepted |
| [0028](0028-area-cap-excludes-the-primary-target.md) | Incendiary Shot and Fire Arrows count their cap past the primary target | accepted |
| [0029](0029-blackjack-saps-players-for-eight-seconds.md) | Blackjack saps players for 8 seconds | accepted |
| [0031](0031-freedom-frees-ten-in-all.md) | Freedom frees ten in all: the caster and its nine nearest allies | accepted |
| [0034](0034-corrosive-shot-doubled-against-poisoned-targets.md) | Corrosive Shot deals double damage to Poisoned targets | accepted |
| [0035](0035-whipvine-arrow-roots-players-for-eight-seconds.md) | Whipvine Arrow roots players for 8 seconds | accepted |
| [0036](0036-falconstrike-redirects-active-summons.md) | Falconstrike redirects the active summons to its target | accepted |
| [0037](0037-marked-for-death-needs-a-dagger.md) | Marked for Death needs a dagger in either hand | accepted |
| [0038](0038-dust-toss-forces-the-attackers-white-swings-to-miss.md) | Dust Toss forces the dusted attacker's white swings to miss | accepted |
| [0039](0039-barbed-quills-proc-row-follows-its-later-file.md) | Barbed Quills procs on Wild Strike, Flank and Quills: its spell_proc row follows the later file | accepted |
| [0040](0040-falconstrike-is-ready-after-the-fifth-quick-shot.md) | Falconstrike is ready after the fifth Quick Shot, not the fourth | accepted |
| [0041](0041-vipers-bite-strikes-are-nature-on-poisoned-targets.md) | Viper's Bite strikes are Nature damage on poisoned targets | accepted |
| [0042](0042-sharpshooter-adds-a-quarter-of-each-advantage-bonus.md) | Sharpshooter adds a quarter of each Advantage bonus | superseded by 0050 |
| [0043](0043-poison-quiver-ranged-attack-power-from-live-logs.md) | Poison Quiver ranged attack power calibrated on live logs | accepted; amended by 0048 |
| [0044](0044-owner-rulings-of-2026-11-29-that-keep-the-server.md) | Owner rulings of 2026-11-29 that keep the server as it is | accepted; no server change |
| [0045](0045-ranger-client-texts-say-nature.md) | Ranger client texts say Nature where the spell deals Nature damage | accepted; client text only (four rows, two of them with a calibrated RAP term); amended by 0048 |
| [0046](0046-barbed-quills-ranged-attack-power-from-live-logs.md) | Barbed Quills bleed ranged attack power calibrated on live logs | accepted; amended by 0048 |
| [0047](0047-horns-follow-the-cross-class-support-buff-categories.md) | Horn of War and Horn of Alacrity follow the cross-class support buff categories | accepted |
| [0048](0048-ranger-client-texts-valid-dot-formulas.md) | Client spell descriptions use valid DoT expressions without o1 | accepted; client text only (amends 0043, 0045, 0046) |
| [0049](0049-ranger-live-parity-fixes.md) | Ranger live-parity fixes across Archery, Farstrider, and Brigand | accepted |
| [0050](0050-sharpshooter-adds-flat-25-to-advantage-bonuses.md) | Sharpshooter adds flat +25 to Advantage bonuses (except Quills targets) | accepted |

## Count of record

419 claims: status 1 = 397, 2 = 21, 3 = 0, 4 = 1, 5 = 0, none left without a final status (guide 9.9, ADR 0590).
The record is the class-end pair final01, re-tallied with the decisions of the owner-answer round (2026-11-29), plus
the focused reruns that the mentor named after it (decisions M-r44 and M-r49). Each part is judged with `compare
--build` on the build it ran on:

| Part | Build | Runs | Generated at | Claims it settles |
|---|---|---|---|---|
| Pair final01 | b1a13351 | 20261129-134126, 20261129-142334 (2097 scenarios each) | bd589ce4f7 | 384 at status 1 (re-tally), plus the 22 rulings (21 at status 2, 1 at status 4) |
| Focused rerun x5 | b1a13351 | 20261129-150934, -151110, -151232, -151353, -151515 (57 scenarios each) | 21f9126e7e | 5, 97, 145, 216 |
| Focused rerun x2 | b1a13351 | 20261129-152904, -152948 (10 scenarios each) | b749006909 | 21 |
| Focused rerun x5 | B2 bd38d6ef | 20261129-201550, -203010, -204426, -205849, -211252 (548 scenarios each) | e10d8ef1a9 | 128, 164, 206, 207, 292, 293, 349 |
| Focused rerun x2 | B2 bd38d6ef | 20261129-214419, -214609 (12 scenarios each) | bec881f94a | 262 (with the five B2 runs) |

Builds: b1a13351 = worldserver sha256 `b1a13351cd1bffee157efc4eb83c500ba404e9fb8ec17890ddb318e8060b19f0`; B2 =
`bd38d6ef143539545c9b4a3c0958a645583485e0719afc1ff7a7fd4be678847d`. Spell.dbc `4e4ed9ba` for every part.

The class is in `FINISHED_CLASSES` of `apps/coa-gameplay-test/conformance/snapshots.py`, with its digests in
`snapshots/ranger.json`. The [class report](report.md) gives the coverage by status, the server fixes with their
evidence, the owner questions and their answers, the tool gaps and what could not be verified.

## Re-auditable verdict set

The set (guide 9.9) is not in the repository: the owner answered Q-r43-1 with usb (2026-11-29). It lives in
`conformance-archives/ranger/` on the owner's USB coa-resources drive (path relative to the drive root; the owner
copies the folder himself and the mount path is his). The comfort copy on the workstation is
`~/coa-resources/conformance-archives/ranger/`, with one `.sha256` file per archive. The blobs stay in this branch's
history; a squash merge keeps them out of `main`.

| File | Bytes | SHA-256 | Contents |
|---|---|---|---|
| `ranger-final01-verdict-set.tar.zst` | 658314 | `ac1839c72ba76a759dc2edf5465b665017e0993ef04ef91a8c15c25592abfcc9` | `archive/`: both `compare` outputs of the pair (`verdicts.json`, `report.md`, `alerts.tsv`, `questions.md`), both coverage audits, `final01-status.json` and `.md`, both verify_all `report.json`, the generation `manifest.json`, the ledger and class file at bd589ce4f7, `BUILD.txt` |
| `ranger-final01-reruns.tar.zst` | 469280 | `4bd63236ba70e86195d679683454171ad6eeea97062beb847a06633ce333f656` | `reruns/`: `flips/` (the five rerun `compare` outputs, their verify_all `report.json`, logs, `selected.txt`, `manifest.json`), `claim21/` (the two runs, same layout), the ledgers at 21f9126e7e and b749006909, `BUILD.txt` |
| `ranger-final01-reruns2.tar.zst` | 990950 | `d7da6eb7e8ca81e8dac7e390198133d38a003a7b0f6c139816fac5f1da458a39` | `reruns2/`: `b2/` (the five B2 rerun `compare` outputs, their verify_all `report.json`, logs, `selected.txt`, `manifest.json`), `runs262/` (the two claim 262 runs, same layout), the ledgers at e10d8ef1a9 and bec881f94a, `retally2/` (re-tally status and `decisions.json`), `record-b2.md`, `BUILD.txt` |

Each archive holds its own `BUILD.txt`; the `.sha256` files hold the archive digests (`sha256sum -c <file>.sha256`
from the folder). A re-audit needs the server DBC set whose Spell.dbc sha256 starts `4e4ed9ba`
(`profile.require_server_sha` refuses verdicts of another set). Unpack the archives side by side with
`zstd -dc <file> | tar -x`, then run from `apps/coa-gameplay-test/conformance/`:

```
python -B conformance.py audit --class 21 --clauses <dir>/archive/ledger/ranger_clauses.json \
    --results <dir>/archive/final01-cmp-<stamp> --manifest <dir>/archive/manifest.json \
    --build b1a13351cd1bffee157efc4eb83c500ba404e9fb8ec17890ddb318e8060b19f0 --out <file>
python -B conformance.py audit --class 21 --clauses <dir>/reruns/ledger-b749006909/ranger_clauses.json \
    --base-results <dir>/archive/final01-cmp-<stamp> \
    --results <dir>/reruns/flips/cmp-<stamp> <dir>/reruns/claim21/cmp-<stamp> \
    --manifest <dir>/reruns/claim21/manifest.json \
    --build b1a13351cd1bffee157efc4eb83c500ba404e9fb8ec17890ddb318e8060b19f0 --out <file>
```

The first command re-audits one run of the pair; the second re-audits the whole record (the pair run below, the reruns
on top).
A B2 run or a claim 262 run alone re-audits with its own ledger, manifest and build (from `reruns2/BUILD.txt`):

```
python -B conformance.py audit --class 21 --clauses <dir>/reruns2/ledger-bec881f94a/ranger_clauses.json \
    --results <dir>/reruns2/runs262/cmp-<stamp> --manifest <dir>/reruns2/runs262/manifest.json \
    --build bd38d6ef143539545c9b4a3c0958a645583485e0719afc1ff7a7fd4be678847d --out <file>
```
