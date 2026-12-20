# Primalist conformance ADRs

The Primalist's (class 31) own conformance decisions: its fixes, their regressions and its class-scoped method choices.
They are numbered inside this folder from 0001, cited as "Primalist ADR 00NN" (in JSON strings without a link), and
never renumbered once published. Decisions that bind every class stay in `docs/adr/` with the shared numbers
([ADR 0583](../../0583-class-conformance-adrs-live-in-a-per-class-folder.md)).

| ADR | Title | Note |
|---|---|---|
| [0001](0001-primalist-weapon-sets.md) | Primalist weapon sets | accepted |
| [0002](0002-primalist-base-spells-in-extra-spells.md) | Primalist base spells in extra_spells | accepted |
| [0003](0003-primalist-spell-power-and-deflection-in-unit-cpp.md) | Primalist spell power and deflection exceptions in Unit.cpp | accepted |
| [0004](0004-primalist-earth-tooltip-contract-fixes.md) | Primalist earth tooltip contract fixes | accepted |
| [0005](0005-owner-ruling-od-05-primalist-native-parry.md) | Owner ruling OD-05: native Parry (3127) | accepted |
| [0006](0006-owner-ruling-od-07-o-37-judgement-and-mountain-fury.md) | Owner ruling OD-07: O-37 on Judgement and Mountain Fury helpers | accepted |
| [0007](0007-owner-ruling-od-10-totemic-smash-radius.md) | Owner ruling OD-10: Totemic Smash radius 8 yd, uncapped | accepted |
| [0008](0008-owner-rulings-od-11-od-12-tooltip-radii.md) | Owner rulings OD-11 and OD-12: Elemental Cascade and Seismic Wave radii | accepted |
| [0009](0009-owner-ruling-od-13-heavy-handed-total-armor.md) | Owner ruling OD-13: Heavy Handed total armor | accepted |
| [0010](0010-owner-ruling-od-15-volcanic-blast-rank-2-chance.md) | Owner ruling OD-15: Volcanic Blast rank 2 at 100% | accepted |
| [0011](0011-owner-ruling-od-17-seismic-tremor-ramp.md) | Owner ruling OD-17: Seismic Tremor ramp | accepted |
| [0012](0012-eternally-chosen-spirits-target-the-nearest-real-ally.md) | Eternally Chosen spirits target the nearest real ally | accepted |
| [0013](0013-primal-rush-moves-the-pet-with-spirit-beast-master.md) | Primal Rush moves the pet with Spirit Beast Master | accepted |
| [0014](0014-natures-call-redirects-up-to-three-attackers-of-the-ally.md) | Nature's Call redirects up to three attackers of the ally | accepted |
| [0015](0015-boon-of-the-lion-dispels-one-effect-per-mechanic.md) | Boon of the Lion dispels one effect per mechanic | accepted |
| [0016](0016-rylaks-bite-and-bring-me-their-bones-follow-the-spellbook-base.md) | Rylak's Bite and Bring Me Their Bones follow the spellbook base | accepted |
| [0017](0017-spirit-beast-communion-passive-cleaned-and-beastmasters-recall-consumed.md) | Spirit Beast Communion passive cleaned and Beastmaster's Recall consumed | accepted |
| [0018](0018-bearskin-shortens-root-stun-and-incapacitate-effects.md) | Bearskin shortens root, stun and incapacitate effects | accepted |
| [0019](0019-primalist-client-text-corrections.md) | Primalist client text corrections (OD-10, OD-18, OD-19, OD-20) | accepted |
| [0020](0020-primalist-ledger-alignment-for-corrected-texts.md) | Primalist ledger alignment for the corrected client texts | accepted |
| [0021](0021-owner-ruling-od-16-earthmaker-keeps-its-four-spell-subset.md) | Owner ruling OD-16: Earthmaker keeps its four-spell subset | accepted |
| [0022](0022-primalist-fix-wave-ledger-completion.md) | Primalist fix-wave ledger completion | accepted |
| [0023](0023-owner-rulings-pet-lithic-lance-primal-rush-and-mend-scaling.md) | Owner rulings: pet, Lithic Lance, Primal Rush and Mend Animal Spirit scaling | accepted |
| [0024](0024-owner-ruling-hand-of-a-god-follows-its-dbc-mask.md) | Owner ruling: Hand of a God follows its DBC mask | accepted, supersedes PR #15121 |
| [0025](0025-owner-ruling-primalist-parry-rating-from-strength.md) | Owner ruling: parry rating from 25% of Strength (818049) | accepted |
| [0026](0026-owner-ruling-primal-rush-rage-per-enemy-hit.md) | Owner ruling: Primal Rush grants its Rage once per enemy hit | accepted |
| [0027](0027-owner-ruling-primal-rush-enters-combat-on-cast.md) | Owner ruling: casting Primal Rush puts the caster in combat | accepted |
| [0028](0028-owner-ruling-spiritual-frenzy-strikes-are-pet-spell-707370.md) | Owner ruling: Spiritual Frenzy strikes are the pet spell 707370 | accepted |
| [0029](0029-owner-ruling-primalist-thrown-weapons-and-no-shields.md) | Owner ruling: Primalists equip thrown weapons and no shields | accepted |
| [0030](0030-owner-ruling-dreamway-exit-ignored-by-monsters.md) | Owner ruling: monsters ignore a Dreamway traveller for 20 seconds | accepted |
| [0031](0031-owner-ruling-grovekeeper-live-parity.md) | Owner ruling: Grovekeeper Primalist live-parity damage and support fixes | accepted, supersedes 0003 (500693) and 0004 (520412) |
| [0032](0032-primalist-live-parity-wildwalker-mountain-king-geomancy.md) | Primalist live-parity fixes for Wildwalker, Mountain King, and Geomancy | accepted, supersedes 0011 (680442) and 0031 (520412 dot_bonus only) |

## Count of record

Pair `final02` (runs `20261129-181149` and `20261129-183427`): 795 of 799 claims final. Status 1: 794, status 4: 1
(806143 Earth's Embrace, not observable on the server, ADR 1264), not final: 4 (the pair has 2 flips; see
`final02-status.md` in the set), lost: 0.

The re-auditable verdict set is `final02-verdict-set.tar.zst` in this folder (953 KB compressed, 51 MB unpacked; unpack
with `zstd -dc final02-verdict-set.tar.zst | tar -x`). It holds both `compare` outputs (`verdicts.json`, `report.md`,
`alerts.tsv`, `questions.md`), `manifest.json`, the coverage files, `final02-status.json` and `.md`, the class file and
clause ledger used, the two verify_all `report.json` stamps and `BUILD.txt`, which names the `compare --build` id
(`1acfd9a9431d9ed1d799fed11e5072471147fee0134d212394429ebd8a82e5fa`), the generation commit (`210dd1b499`) and the
re-audit command.
