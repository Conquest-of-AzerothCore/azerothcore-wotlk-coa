# 0002. Primalist base spells in extra_spells

- Status: accepted (provisional number, numbered at merge)
- Date: 2026-11-27

## Context

`CharacterAdvancement.dbc` gives Primalist (class 31, `CLASS_WILDWALKER`) 221 spells (288 ranks at level 60; 296 ranks
total). Outside `CharacterAdvancement.dbc`, server acquisition tables (`AscensionCompatData::ClassSpells` in
`src/server/coa/AscensionCustomClassData.h:782-1190`, `AscensionLiveBaseline::Spells`,
`AscensionTaughtAbilityData.h:37-45`, and `trainer_spell`) grant 48 additional candidate base spells at level <= 60:
7 shared stock skills (`81` Dodge, `107` Block, `674` Dual Wield, `2764` Throw, `3018` Shoot, `5019` Wand, `6603` Auto
Attack), 2 name-colliding `unchained_ranks` (`800146` Nature's Call and `300716` Spirit Beast Master), and 38
`unaccounted` spells (37 Primalist baseline/pet/portal spells plus `552011` Resilient Constitution and `574306` Animal
Spirit Visual Aura).

Under [ADR 0016](../../0016-conformance-class-spells-beyond-character-advancement.md) and ADR 1327 (`audit-extra` strict
pre-ledger gate), every non-stock server-granted spell must be accounted for in either `extra_spells` (with a verified
combat-log event from a player who also casts a `CharacterAdvancement` active of the class, a live `ascensionsidekick`
`coaKits` kit listing, or an owner ruling) or `excluded_extra_spells` (with a documented reason) before generating the
first ledger.

## Options

- Keep `extra_spells` empty (`CharacterAdvancement` only). Rejected: fails the ADR 1327 `audit-extra --strict` gate with
  38 unaccounted spells and omits the core Primalist baseline kit (`Wildclaw`, `Geode Barrage`, `Earthquake`,
  `Hand of the Earthmother`, `Seismic Crash`, `Seismic Spike`, `Ursoc's Bellow`, Boons, Instincts, Spirit Beast controls,
  and `Nature's Call`).
- Add all 48 server-granted candidates indiscriminately, including the 7 shared stock skills and internal visual aura
  `574306`. Rejected: stock generic skills carry no class-specific claims, `574306` has an empty tooltip, and `300716`
  duplicates `92148` Spirit Beast Master.
- Add 38 spells to `extra_spells` (30 with verified same-log combat-log citations, 7 zero-log kit-cited spells, and
  `552011` under owner ruling `Q-n1`), exclude `574306` in `excluded_extra_spells`, and leave `300716` covered under
  `92148` and the 7 stock skills out. Chosen (D-3).

## Decision

Add 38 spells to `extra_spells` and 1 spell (`574306`) to `excluded_extra_spells` in
`apps/coa-gameplay-test/conformance/classes/primalist.json`:

| Base spell | L60 rank (ranks) | Clauses | Citation | Evidence (`coa-history`, 186 logs / sidekick `coaKits` / ruling) |
|---|---:|---:|---|---|
| `500402` Geode Barrage | `502776` (10) | 2 | `2026-08-31 19:09:43.329, spell 502776 Geode Barrage, Ascension combat log, private archive` | 6,270 cast / 11,768 other events across chain; same-log CA active verified |
| `500860` Recall Animal Spirit | `500860` (1) | 1 | `2026-08-16 20:20:19.016, spell 500860 Recall Animal Spirit, Ascension combat log, private archive` | 4 cast / 8 other events; same-log CA active verified |
| `500935` Boon of the Turtle | `500935` (1) | 3 | `2026-08-31 19:10:56.362, spell 500935 Boon of the Turtle, Ascension combat log, private archive` | 107 cast / 217 other events; same-log CA active verified |
| `500939` Boon of the Bear | `500939` (1) | 2 | `2026-08-31 19:10:55.065, spell 500939 Boon of the Bear, Ascension combat log, private archive` | 70 cast / 134 other events; same-log CA active verified |
| `500943` Boon of the Hawk | `500943` (1) | 4 | `2026-08-08 22:32:33.691, spell 500943 Boon of the Hawk, Ascension combat log, private archive` | 1 cast / 3 other events; same-log CA active verified |
| `503736` Therazane's Rage | `503736` (1) | 4 | `2026-08-31 19:00:47.196, spell 503736 Therazane's Rage, Ascension combat log, private archive` | 782 cast / 1,564 other events; same-log CA active verified |
| `504856` Boon of the Lion | `504856` (1) | 4 | `2026-08-31 19:10:44.535, spell 504856 Boon of the Lion, Ascension combat log, private archive` | 15 cast / 28 other events; same-log CA active verified |
| `520412` Earthquake | `520745` (6) | 3 | `2026-08-31 19:09:45.526, spell 520745 Earthquake, Ascension combat log, private archive` | 4,683 cast / 61,136 other events across chain; same-log CA active verified |
| `520841` Soothing Touch | `520841` (1) | 1 | `2026-08-30 20:32:28.788, spell 520841 Soothing Touch, Ascension combat log, private archive` | 15 cast / 17 other events; same-log CA active verified |
| `552011` Resilient Constitution | `552011` (1) | 2 | `owner ruling Q-n1, 2026-11-13` | 0 log events; Necromancer ADR 0540 precedent (`Unit::ApplyResilience`) |
| `570335` Mend Animal Spirit | `570335` (1) | 1 | `2026-08-10 21:50:06.192, spell 570335 Mend Animal Spirit, Ascension combat log, private archive` | 6 cast / 32 other events; same-log CA active verified |
| `570752` Earthen Endurance | `570755` (4) | 3 | `2026-08-10 21:17:11.479, spell 570754 Earthen Endurance, Ascension combat log, private archive` | 28 cast / 52 other events across chain; same-log CA active verified |
| `570756` Greater Earthen Endurance | `570756` (1) | 3 | `2026-08-31 19:03:51.561, spell 570756 Greater Earthen Endurance, Ascension combat log, private archive` | 82 cast / 91 other events; same-log CA active verified |
| `572810` Grove Instinct | `572815` (6) | 2 | `ascensionsidekick data.js coaKits Primalist Grovekeeper kit, fetched 2026-09-18` | 0 log events; sidekick Grovekeeper kit + `skill_line_ability.csv` line 114 |
| `572817` Greater Grove Instinct | `572817` (1) | 1 | `ascensionsidekick data.js coaKits Primalist Grovekeeper kit, fetched 2026-09-18` | 0 log events; sidekick Grovekeeper kit + `skill_line_ability.csv` line 114 |
| `574302` Call Animal Spirit | `574302` (1) | 1 | `2026-08-17 21:45:30.840, spell 574302 Call Animal Spirit, Ascension combat log, private archive` | 62 cast events; same-log CA active verified |
| `574303` Dismiss Animal Spirit | `574303` (1) | 1 | `2026-08-17 22:19:09.401, spell 574303 Dismiss Animal Spirit, Ascension combat log, private archive` | 5 cast events; same-log CA active verified |
| `581314` Essence of Nature | `581315` (2) | 2 | `2026-08-10 21:19:17.918, spell 581314 Essence of Nature, Ascension combat log, private archive` | 12 cast / 22 other events across chain; same-log CA active verified |
| `582261` Greater Essence of Nature | `582261` (1) | 2 | `2026-08-31 19:08:45.542, spell 582261 Greater Essence of Nature, Ascension combat log, private archive` | 46 cast / 1,490 other events; same-log CA active verified |
| `680310` Greater Primal Instinct | `680310` (1) | 1 | `2026-08-31 19:01:43.224, spell 680310 Greater Primal Instinct, Ascension combat log, private archive` | 141 cast / 2,793 other events; same-log CA active verified |
| `680448` Stoneshard | `681536` (9) | 2 | `2026-08-15 04:54:05.199, spell 681536 Stoneshard, Ascension combat log, private archive` | 2 cast / 1 other events across chain; same-log CA active verified |
| `704101` Ursoc's Bellow | `707735` (5) | 1 | `2026-08-31 20:23:43.091, spell 707735 Ursoc's Bellow, Ascension combat log, private archive` | 85 cast / 558 other events across chain; same-log CA active verified |
| `800135` Hand of the Earthmother | `502808` (8) | 1 | `2026-08-31 19:00:48.276, spell 502808 Hand of the Earthmother, Ascension combat log, private archive` | 1,082 cast / 1,448 other events across chain; same-log CA active verified |
| `800137` Boon of the Wolf | `800137` (1) | 3 | `2026-08-31 18:51:31.767, spell 800137 Boon of the Wolf, Ascension combat log, private archive` | 131 cast / 266 other events; same-log CA active verified |
| `800140` Wildclaw | `520566` (8) | 1 | `2026-08-31 19:09:41.020, spell 520566 Wildclaw, Ascension combat log, private archive` | 16,827 cast / 19,162 other events across chain; same-log CA active verified |
| `800146` Nature's Call | `800146` (1) | 1 | `2026-05-17 10:56:12.927, spell 800146 Nature's Call, Ascension combat log, private archive` | 7 cast events (+ 11 `680430` taunt applies); promoted from `unchained_ranks` |
| `800197` Primal Instinct | `573349` (7) | 2 | `2026-08-11 17:43:12.693, spell 803319 Primal Instinct, Ascension combat log, private archive` | 59 cast / 95 other events across chain; same-log CA active verified |
| `801794` Return to Life | `803610` (8) | 3 | `2026-08-17 20:17:18.872, spell 803610 Return to Life, Ascension combat log, private archive` | 5 cast / 4 other events across chain; same-log CA active verified |
| `803981` Seismic Crash | `503264` (8) | 4 | `2026-08-31 20:24:20.511, spell 503264 Seismic Crash, Ascension combat log, private archive` | 678 cast / 4,220 other events across chain; same-log CA active verified |
| `804433` Seismic Spike | `582532` (7) | 5 | `2026-08-23 21:33:47.272, spell 582532 Seismic Spike, Ascension combat log, private archive` | 794 cast / 2,910 other events across chain; same-log CA active verified |
| `804664` Fae Dust | `804664` (1) | 2 | `2026-08-16 21:16:21.164, spell 804664 Fae Dust, Ascension combat log, private archive` | 2 cast / 4 other events; same-log CA active verified |
| `805919` Gaze of Theradras | `805919` (1) | 2 | `2026-08-31 19:14:26.836, spell 805919 Gaze of Theradras, Ascension combat log, private archive` | 257 cast / 506 other events; same-log CA active verified |
| `807432` Seismic Grasp | `807432` (1) | 3 | `2026-06-06 22:50:06.944, spell 807432 Seismic Grasp, Ascension combat log, private archive` | 1 cast / 2 other events; same-log CA active verified |
| `807734` Heart of the Mountain | `807734` (1) | 1 | `ascensionsidekick data.js coaKits Primalist Mountain King kit, fetched 2026-09-18` | 0 log events; sidekick Mountain King kit + `skill_line_ability.csv` line 496 |
| `809935` Dreamway: Dream Bough | `809935` (1) | 2 | `ascensionsidekick data.js coaKits Primalist Grovekeeper kit, fetched 2026-09-18` | 0 log events; `skill_line_ability.csv` line 114 + `#11514` live GO `376296` |
| `809936` Dreamway: Bough Shadow | `809936` (1) | 2 | `ascensionsidekick data.js coaKits Primalist Grovekeeper kit, fetched 2026-09-18` | 0 log events; `skill_line_ability.csv` line 114 + `#11514` live GO `376297` |
| `809937` Dreamway: Twilight Grove | `809937` (1) | 2 | `ascensionsidekick data.js coaKits Primalist Grovekeeper kit, fetched 2026-09-18` | 0 log events; `skill_line_ability.csv` line 114 + `#11514` live GO `376298` |
| `809938` Dreamway: Seradane | `809938` (1) | 2 | `ascensionsidekick data.js coaKits Primalist Grovekeeper kit, fetched 2026-09-18` | 0 log events; `skill_line_ability.csv` line 114 + `#11514` live GO `376299` |

Evidence, exclusions and nuances:

- Combat-log verification (30 spells): every cited event is a `SPELL_CAST_SUCCESS` or `SPELL_CAST_START` line from a
  dated archive log by a player who also cast a Primalist `CharacterAdvancement.dbc` active in the same log, and every
  logged spell ID belongs to its base spell's `AscensionSpellProgressionData.h` chain with matching `Spell.dbc`
  `SpellName[enUS]`. Per ADR 0016 D2, tracked files carry no character names and no raw combat log lines.
- `800146` Nature's Call (promoted from `unchained_ranks`): collided by name only with the Grovekeeper passive healing
  talent `706150`/`707807` (`CharacterAdvancement.dbc`). `800146` is a distinct level-16 active AoE taunt
  (`ClassSpells(L16)`, `trainer_spell(L16)`, `Effect[0]` `SPELL_EFFECT_DUMMY`, triggers 3 s taunt `680430`), confirmed in
  combat logs (7 casts + 11 `680430` applies), `ascensionsidekick` shared kit, and `skill_line_ability.csv` line 496. It
  currently lacks a `SpellScript` binding on our server (`gap=script_only`).
- `552011` Resilient Constitution (included via `owner ruling Q-n1, 2026-11-13`): ADR 1327 keeps `552011` out of
  `STOCK_GENERIC_SPELLS` so each class decides explicitly. Primalist follows the Necromancer ADR 0540 precedent (`Q-n1`)
  so `Unit::ApplyResilience` is tested directly under class 31.
- `572810` Grove Instinct, `572817` Greater Grove Instinct, and `807734` Heart of the Mountain: zero combat-log events,
  all three confirmed verbatim in `ascensionsidekick data.js` `coaKits` (`Grovekeeper` and `Mountain King`) and
  `skill_line_ability.csv` (`114` / `496`).
- `809935`–`809938` Dreamway portals (kit citation nuance and DBC typo): the 4 level-60 party-portal spells
  (`ClassSpells(L60)`, `trainer_spell(L60)`, `SPELL_EFFECT_TRANS_DOOR` spawning GameObjects `376296`–`376299`) are
  confirmed live by `skill_line_ability.csv` (line 114) and AscensionDB live client GO captures in
  `rev_20261107_04_primalist_dreamway_portals.sql` (`#11514`). The `ascensionsidekick` Grovekeeper kit lists all four
  destinations but pulls the self-teleport descriptions of `804741`–`804744` and writes `"Dreamway: The Twilight Grove"`
  (`804742`) instead of `"Dreamway: Twilight Grove"` (`809937`). In server `Spell.dbc`, both `809937` (Duskwood) and
  `809938` (The Hinterlands) also carry a copy-paste tooltip typo writing `"Bough Shadow"` instead of `"Twilight Grove"`
  and `"Seradane"`; recorded here for claim triage.
- `300716` Spirit Beast Master (`Spec Passive`, left covered under `92148`): hidden passive (`Attributes = 0xc0`,
  `PASSIVE | DO_NOT_DISPLAY`) taught automatically by `92148` (`AscensionTaughtAbilityData.h:43`). Its description is
  word-for-word identical to `92148` (including `@s:574301:0@`) minus the Level 10 Passive header, and it carries the
  engine backing auras `SPELL_AURA_ALLOW_TAME_PET_TYPE` (`146`) and `SPELL_AURA_MOD_PET_TALENT_POINTS` (`145`, +6).
  Leaving it covered avoids duplicating `92148`'s ledger claims.
- `574306` Animal Spirit Visual Aura (excluded in `excluded_extra_spells`): passive taught by `92148`
  (`AscensionTaughtAbilityData.h:42`) with empty `Description[enUS]` and `ToolTip[enUS]`, zero-magnitude summon overlay
  auras (`AscensionPrimalistSpiritBeast.cpp:50-57,169-182`), 0 combat-log events, and no kit entry; there is no tooltip
  claim to conform.
- Shared stock spells left out (7 spells): `81` Dodge, `107` Block, `674` Dual Wield, `2764` Throw, `3018` Shoot, `5019`
  Wand, and `6603` Auto Attack remain in `STOCK_GENERIC_SPELLS`.
- Weapon requirements & streamed text: none of the 38 `extra_spells` (113 ranks) requires a non-default weapon set
  (`Wildclaw` `800140` fits default `Wildwalker`, and all other 37 have `EquippedItemClass = -1`). None of the 38 has a
  row in `coa_client_spell_description`; the only streamed Primalist spells are `CharacterAdvancement` spells `537218`
  Primal Weapons, `680936` Focus Strength, and `681477` Focus Strength (9 ledger rows, all `align_to_server` matching
  server `Spell.dbc` verbatim).

## Consequences

- `conformance.py audit-extra --class 31 --strict` exits `0` (`advancement=221 extra=38 excluded=1 stock=7 unchained=1
  unaccounted=0`).
- `classes/primalist.json` covers 259 spells (221 `CharacterAdvancement` + 38 `extra_spells`; 398 ranks at level 60; 409
  ranks total).
- `classes/primalist_clauses.json` initializes with 564 rows across 259 spells: 549 claim rows (442 labelled, 107
  unlabelled), 15 `no_claim` rows, and 9 streamed rows (including 82 claim rows across the 38 `extra_spells`: 62
  labelled, 20 unlabelled, 0 `no_claim`, 0 streamed).
- `conformance.py generate --class 31` produces 496 generated scenarios (190 entries without a scenario).
