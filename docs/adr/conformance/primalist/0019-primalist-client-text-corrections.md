# 0019. Primalist client text corrections (OD-10, OD-18, OD-19, OD-20)

- Status: accepted (provisional number, numbered at merge; owner decisions OD-10 A, OD-18 A, OD-19 A, OD-20 A,
  2026-11-29)
- Date: 2026-11-29

## Context

The Primalist (class 31) conformance pass found client texts that disagree with the server and with live Ascension
while the mechanics are right (or, for OD-10, become right with the radius change of the same fix wave). The owner
chose to keep the mechanics and correct the texts:

| Decision | Spells (rows) | Spell.dbc text | Corrected text |
|---|---|---|---|
| OD-10 A | Totemic Smash 800178, 803914, 802553-802557 (7) | `damage to up to $500945i enemies within $500945a1 yds.` | `damage to enemies within $500945a1 yds.` (controller ruling OQ-2) |
| OD-18 A | Earth's Rage 806068 (1, Description and ToolTip) | `and haste by ${$m2}%`, `and haste increased by ${$w2}%` | `and melee haste by ${$m2}%`, `and melee haste increased by ${$w2}%` |
| OD-19 A | Primal Shred 500940, 502725-502733 (10) | `${($NNNd*1000/$NNNt1)*(...)}` (7 ticks) | `${(($NNNd*1000/$NNNt1)+1)*(...)}` (8 ticks) |
| OD-20 A | Mountain Thane 681479 (1) | `to stack 1 additional times.` | `to stack 2 additional times.` |
| OD-20 A | Mountain Hammer 681130, 681420-681424 (6) | `$?s680405[` (Everythings A Nail) | `$?s681435[` (Hammer Time!) |
| OD-20 A | Seismic Spike 804433, 560171-560175, 582532 (7) | `up to $?s706173[6][4] nearby enemies` | `up to 4 nearby enemies` |
| OD-20 A | Dreamway: Twilight Grove 809937, Dreamway: Seradane 809938 (2) | `Bough Shadow` | `The Twilight Grove`, `Seradane` |

Evidence, from the installed `/srv/coa/server-data/dbc` and the owner cards:

- Totemic Smash 802557 has `MaxAffectedTargets` 0; only the helper 500945 carries 5. Live logs show 6 to 31
  targets per cast.
- Earth's Rage 806068 e1 is aura 138 `SPELL_AURA_MOD_MELEE_HASTE` (+3%); Stonefaced's own helper 573215 already
  says "melee haste". Blessed by the Earth 300695 and Stonefaced 706201 embed 806068 with `@s:806068:0@`, so they
  follow without rows of their own.
- Every Primal Shred bleed (504669-504676, 504684) has `AttributesEx5` 0x8200, which includes 0x200
  `SPELL_ATTR5_EXTRA_INITIAL_PERIOD`: 21 s / 3 s gives 7 periodic ticks plus the initial one. Live logs show 8
  ticks (648/648 immediate ticks), as in Witch Hunter D-143. The new formula is the extra-tick form Seismic Crash
  503264 already uses. Rank 10 (502733, BaseLevel 68, bleed 504669, `$AP*0.08`) is included (controller ruling
  OQ-3a). Rank 502728 also read `$5046731` instead of `$504673t1`, which is a broken token. It is corrected in the
  same row as a text-only fix found while editing (OQ-3c).
- Mountain Thane rank 2 681479 e1 is `SPELLMOD_MAX_STACKS` +2 (BasePoints 1, DieSides 1). Rank 1 680404 (+1) says
  "1 additional time". Live shows 7 stacks.
- Hammer Time! 681435 gives Mountain Hammer its jump targets. Everythings A Nail 680405 only adds damage.
- Terrasmash 706173 is not obtainable (DurationIndex 0, not passive). The obtainable Terrasmash is 706220.
- GO 376298 and 376299 teleport to The Twilight Grove in Duskwood and to Seradane in The Hinterlands
  (`rev_20261107_04_primalist_dreamway_portals.sql`).

## Options

- Ship the texts through the `patch-ZG.MPQ` client archive only, as the owner card worded it. Rejected (controller
  ruling OQ-8): since #13604 the server streams `coa_client_spell_description` at login (opcode 2346,
  `AscensionCompat::BuildSpellPatchRows`), and that is the delivery path Templar, Cultist and Bloodmage use.
- Write the corrected texts with literal values (`5 enemies`, `8 ticks`). Rejected: the formulas would no longer
  follow the DBC values. Every new text keeps the DBC tokens. Only the replaced words change.
- One `coa_client_spell_description` file with all 34 rows (`DELETE` + `INSERT`, `ToolTip` `NULL` except for
  806068), plus `apps/coa-spells/primalist_tooltips.py`, which writes the same texts into a separate `Spell.dbc`
  candidate for an optional MPQ. Chosen.

## Decision

- `data/sql/updates/pending_db_world/rev_20261129_40_primalist_client_texts.sql` holds the 34 rows. A NULL ToolTip
  keeps the DBC tooltip.
- `apps/coa-spells/primalist_tooltips.py --input <Spell.dbc> --output <candidate>` applies the same texts. It
  refuses any row whose current text is neither the DBC text nor the corrected one. It never touches an installed
  client and never packages an MPQ. `apps/coa-spells/test_primalist_tooltips.py` checks that the tool and the SQL
  file hold the same texts.
- `apps/coa-gameplay-test/scenarios/primalist-ruling-client-texts.json` proves on opcode 2346 that every row carries
  its new words and no longer carries the replaced ones.

## Consequences

- Players read the corrected texts at login with no client patch. An MPQ candidate built from
  `primalist_tooltips.py` and its client-lab check are optional and belong to a separate deployment step.
- Conformance reads these spells' streamed texts. Their ledger rows carry `text_source` (`basis: "owner_ruling"`)
  and keep the DBC words in `dbc_clause` ([0020](0020-primalist-ledger-alignment-for-corrected-texts.md)).
