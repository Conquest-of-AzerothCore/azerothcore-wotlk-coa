# 0001. Venomancer base data and extra_spells

- Status: accepted
- Date: 2026-11-30

## Context

The Venomancer is class 29 (`ChrSpecs.dbc` class token `PROPHET`). `ChrSpecs.dbc` gives it four specializations:
`52` `FORTITUDE`, `53` `STALKING`, `54` `VENOM` and `101` `VIZIER`. `CharacterAdvancement.dbc` lists their ranks on
tabs `78` Fortitude, `77` Stalking, `76` Venom and `92` Vizier, plus the class-wide tab `87`. The class file
`classes/venomancer.json` was scaffolded at level 60 (race 1) with a placeholder bow and mace; ADR 0002 replaces them.

`CharacterAdvancement.dbc` gives the class 218 spells. Outside it, the server grants further spells through
`AscensionCompatData::ClassSpells`, `AscensionLiveBaseline::Spells` and the class 29 `trainer_spell` rows.
`conformance.py audit-extra --class 29 --strict`
([ADR 1327](../../1327-conformance-audit-extra-spells-before-ledger.md)) reported 44 such spells that no class file entry accounted for, with 8 stock spells and no unchained rank or missing
`Spell.dbc` record.

Under [ADR 0016](../../0016-conformance-class-spells-beyond-character-advancement.md) and the kit-listing precedent
(`apps/coa-gameplay-test/conformance/docs/spell-sets.md`, Ranger ADR 0001), a spell outside `CharacterAdvancement.dbc`
enters the class spell set through `extra_spells` with a combat log event, a live class kit listing
(`ascensionsidekick data.js coaKits`) or an owner ruling.

## Options

- Add all 44 candidates to `extra_spells`. Rejected: Resilient Constitution `552011` is a class-neutral stock passive
  with no Venomancer evidence.
- Leave the candidates unaccounted. Rejected: `conformance.py ledger` refuses while `unaccounted` is non-empty
  (ADR 1327).
- List the 43 candidates with a combat log cast or a kit listing in `extra_spells`, and `552011` in
  `excluded_extra_spells` with its reason. Chosen.

## Decision

`classes/venomancer.json` gains 43 `extra_spells` entries. Each entry's id is the server grant `audit-extra` found; its
evidence is one of:

- a cast event in the owner's combat log archive (`SPELL_CAST_START` or `SPELL_CAST_SUCCESS`) of a spell inside the
  entry's progression chain, by a player who also cast a class 29 `CharacterAdvancement.dbc` active ability in the
  same log; the logged spell name equals the `Spell.dbc` name. The citation gives the event time and the logged id
  (`<date time>, spell <id> <name>, Ascension combat log, private archive`). Player names stay out of the class file.
- when no cast was logged, the kit listing `ascensionsidekick data.js coaKits Venomancer <kit> kit, fetched
  2026-09-18`.

| Entry | Name | Evidence |
|---|---|---|
| `503907` | Disciple of Shadra | kit: Fortitude kit, fetched 2026-09-18 |
| `504335` | Web Wrap | log 2026-05-16 11:14:53.402, spell 504335 |
| `520307` | Venomwing Form | log 2026-08-30 20:51:06.541, spell 520307 |
| `520681` | Prayer Beads | log 2026-07-13 00:10:46.038, spell 520848 |
| `570123` | Mantid Descent | log 2026-05-16 10:55:17.701, spell 570123 |
| `572304` | Myotoxin | log 2026-07-13 04:58:59.442, spell 572304 |
| `630868` | Rejuvenating Venom | log 2026-05-17 08:42:24.933, spell 630868 |
| `630872` | Remove Venoms | log 2026-08-30 19:39:27.177, spell 630872 |
| `680312` | Greater Spider Pheromones | log 2026-07-12 15:03:56.030, spell 680312 |
| `681443` | Shadra's Boon | kit: Rot kit, fetched 2026-09-18 |
| `707689` | Toxic Pheromones | log 2026-05-25 01:39:30.312, spell 707689 |
| `712459` | Greater Toxic Pheromones | log 2026-07-12 14:48:25.614, spell 712459 |
| `800841` | Spider Form | log 2026-05-16 10:57:31.639, spell 800841 |
| `800843` | Skulk | log 2026-05-27 21:35:03.482, spell 800843 |
| `800848` | Skitter | log 2026-05-16 11:14:50.228, spell 800848 |
| `800869` | Venom Bolt | log 2026-05-17 12:16:10.036, spell 502871 |
| `800870` | Shadra's Prayer | log 2026-05-17 12:21:00.866, spell 502939 |
| `800880` | Venom Fang | log 2026-05-27 21:35:00.109, spell 502899 |
| `800892` | Harden | log 2026-06-06 03:54:53.317, spell 800892 |
| `800905` | Antivenom | log 2026-05-17 05:50:58.390, spell 800905 |
| `800921` | Parasite | kit: Stalking kit, fetched 2026-09-18 |
| `800926` | Emerald Veil | log 2026-08-08 19:25:39.755, spell 800926 |
| `800946` | Serpent's Fang | log 2026-05-17 12:16:08.278, spell 503931 |
| `803177` | Spider Pheromones | log 2026-05-17 12:33:41.434, spell 803177 |
| `803183` | Beetle Form | log 2026-05-16 10:56:22.366, spell 803183 |
| `803193` | Hivebreak | log 2026-05-17 09:18:07.671, spell 503149 |
| `803198` | Claw Strike | log 2026-05-16 10:56:26.947, spell 503166 |
| `803199` | Carapace Crash | log 2026-08-03 03:12:17.619, spell 573062 |
| `803212` | Sea Serpent Form | log 2026-08-09 19:18:41.205, spell 803212 |
| `803525` | Brood Trap | log 2026-05-27 21:35:10.214, spell 803525 |
| `803570` | Chitin Rush | log 2026-06-06 03:53:45.359, spell 803570 |
| `803651` | Beetle Pheromones | log 2026-05-16 10:54:24.207, spell 803651 |
| `803657` | Greater Beetle Pheromones | log 2026-07-12 15:04:03.534, spell 803657 |
| `804687` | Venom Shield | log 2026-07-12 15:04:11.324, spell 804687 |
| `804970` | Arachnophobia | log 2026-08-25 22:01:21.432, spell 804970 |
| `805096` | Nullifying Toxin | log 2026-05-16 10:59:49.568, spell 805096 |
| `805097` | Vile Sting | log 2026-05-16 10:56:24.525, spell 805097 |
| `805141` | Wasp Form | kit: Fortitude kit, fetched 2026-09-18 |
| `805568` | Spawn | log 2026-07-12 15:38:59.322, spell 807675 |
| `805731` | Debilitating Venom | log 2026-08-02 21:03:15.879, spell 805731 |
| `805776` | Blight Venom | log 2026-07-12 16:05:31.136, spell 805776 |
| `805777` | Nullifying Venom | log 2026-05-17 08:42:23.673, spell 805777 |
| `807759` | Lure | log 2026-08-29 18:28:06.909, spell 807759 |

The four kit-only entries:

- Disciple of Shadra `503907` and Shadra's Boon `681443` are passives with no log event; `ClassSpells` and
  `trainer_spell` grant them, and their kit tooltips match the `Spell.dbc` tooltip.
- Parasite `800921` has only `SPELL_CAST_FAILED` events (11, in 4 logs) and is granted by `ClassSpells` at level 20.
- Wasp Form `805141` is granted by a level 60 `trainer_spell` row only, has no log event, and has class code
  (`AscensionVenomancerWasp.cpp`).

It gains one `excluded_extra_spells` entry: Resilient Constitution `552011`, the class-neutral PvP passive that
`AscensionCustomClassData.h`, `AscensionLiveBaseline` and a level 1 `trainer_spell` row grant to every custom class. It
has no Venomancer override in `src/server/` or `data/sql/`, no kit listing and no event in the log archive. Its proof
on Necromancer rests on owner ruling Q-n1 ([ADR 0540](../../0540-a-taken-hit-arm-may-unlearn-a-granted-passive.md)),
which is scoped to that class. Moving it to `extra_spells` under an owner ruling reverses this.

`conformance.py audit-extra --class 29 --strict` then reports
`advancement=218 extra=43 excluded=1 stock=8 unchained=0 unaccounted=0 missing_dbc=0` and exits 0.

## Consequences

- The generated class spell set spans 218 + 43 spells. The first ledger (`conformance.py ledger --class 29`) reads 261
  spells and writes 576 rows; 78 of them belong to `extra_spells` spells.
- A log citation is the strongest evidence short of an owner ruling. The four kit citations match by name only and
  would be replaced by a log event or a ruling.
- Resilient Constitution's clauses stay out of the Venomancer ledger.
