# 0015. Tinker client texts aligned to the owner rulings of 2026-12-06

- Status: accepted (owner rulings Q-tk-1 A, Q-tk-2 A, Q-tk-8 A and Q-tk-9 A of 2026-12-06)
- Date: 2026-12-06
- Mentor rulings: M-10-2 (client text rows, lab render first), M-10-3 (ledger consequences)

## Context

Four Tinker (class 28) tooltips disagree with the server value the owner kept on 2026-12-06. Each current string is
the `Description[enUS]` of `/srv/coa/server-data/dbc/Spell.dbc` (sha256 `4e4ed9ba...`); `coa-dbc-viewer compare`
against the Spell.dbc that the lab client loads (`patch-ZG.MPQ` from `/mnt/steam/Games/CoA`, sha256 `e264f685...`)
found no difference on any of the spells below or their helpers (801256, 801385, 503549, 806763, 803804 to 803808).

- Goblin Depravity `806762` (claim 421, Q-tk-1 A): `${$806763m1+$806763ppl1+$spn*0.11+$AP+.1}` adds the whole attack
  power plus 0.1. The server applies 0.10 attack power; the owner kept the server and asked for the text fix.
- I'm The Creator Now `503534` (claim 57, Q-tk-2 A): `${$503549m1}` prints the base 9. `503549` Effect[0] has
  BasePoints 8, DieSides 1 and 0.25 points per level from BaseLevel 15 to MaxLevel 60, so the server applies
  9 + 0.25 x 45 = 20.25 (20) at level 60. The owner kept 20.
- Build: Shield Beacon ranks 2 to 6 `803799` to `803803` (claim 343 is rank 5, Q-tk-8 A): every rank prints
  `${$801256m1+$801256ppl1}`, the 220 armor of rank 1's beacon aura `801256`, while each rank's beacon applies its own
  aura `803804` to `803808` (BasePoints 369, 503, 634, 759, 900; no per-level points). The owner kept the server
  values and asked for the text fix now. Rank 1 `801799` already names `801256`.
- Build: Mechsuit `801384` and its Mounted rank `803451` (claim 10, Q-tk-8 A): `${$801385m1+$801385ppl1}`.
  `801385` Effect[0] has BasePoints 99, DieSides 1 and 14 points per level from BaseLevel 10 to MaxLevel 60: the
  server applies 100 + 14 x 50 = 800. Mentor decision M-7 had read `$ppl1` as one level (114); M-10-2 required a lab
  render before any row.
- Strength Bionics `510176` (claim 92, Q-tk-9 A): the healing-taken bonus follows the heal's cast time through the
  default coefficient (`Unit.cpp:11165-11198`, +107 on a 2.5 s Repair Shot). The owner kept the server and asked for
  no text change.

## Options

- Keep every text and carry the differences as ledger rulings only. Rejected by the owner for Q-tk-1, Q-tk-2 and
  Q-tk-8 ("fix the client text").
- Stream corrected `Description` rows through `coa_client_spell_description`, each the Spell.dbc string with only the
  ruled token changed and `ToolTip` NULL, as Cultist ADR 0035 and Venomancer ADRs 0026 and 0034 did, and ship only the
  rows the lab client renders with the expected number (chosen).

## Decision

`data/sql/updates/pending_db_world/rev_20261206_20_tinker_client_texts.sql` streams seven `Description` rows
(`DELETE` + `INSERT`, `ToolTip` NULL):

| Spell | Old token | New token |
|---|---|---|
| `806762` Goblin Depravity | `+$AP+.1}` | `+$AP*.1}` |
| `503534` I'm The Creator Now | `${$503549m1}` | `${$503549m1+$503549ppl1}` |
| `803799` Build: Shield Beacon rank 2 | `${$801256m1+$801256ppl1}` | `${$803804m1}` |
| `803800` rank 3 | same | `${$803805m1}` |
| `803801` rank 4 | same | `${$803806m1}` |
| `803802` rank 5 | same | `${$803807m1}` |
| `803803` rank 6 (level 64) | same | `${$803808m1}` |

The owner rulings authorize these rows only (Cultist ADR 0035 wording); the pull request still needs the maintainer's
`sql-change-authorized` label.

No row for Build: Mechsuit `801384` or `803451`: the lab client renders 800, the server value, from the current text.
No row for Strength Bionics `510176` (Q-tk-9 A: status 2 by ruling, server kept, text unchanged). No row for Overload
`707403`: ruling Q-tk-3b A keeps 30% and 30%, which the current `$s2%` text already says.

## Consequences

- Lab render (2026-12-06, slot 3 on `feat/tinker-conformance-lane-x1` with this file applied; `coa-client-lab
  preflight 3` PASS with an expectations file that lists, record by record, the 16045 records of 14 DBC tables in
  which the user's current client is newer than the server set, none of them a spell above). Level 60 Human Tinker,
  sheet AP 285 / fire SP 0 naked and AP 1285 / SP 0 with a +1000 attack power ring:
  - `806762`: 232 (expected 203 + 28.5 = 231.5) and 332 (expected 203 + 128.5 = 331.5); the Spell.dbc text would
    print 488 and 1488.
  - `503534`: 20 (expected 20.25).
  - `803799` to `803803`: 370, 504, 635, 760, 901 in the spellbook; rank 1 `801799` still 220.
  - `801384` (spellbook) and `803451` (spell tooltip): "your armor by 800": the client reads `$ppl1` as the points of
    every level above BaseLevel, like the conformance tooltip reader and Venomancer ADR 0034.
- Class file: the `tinker.json` quotes of `503534` (`creator_amount`, `creator_sp`, the proc entry's `tooltip`) and of
  `803802` (`beacon_armor`) follow the streamed words, since the tooltip reader prefers the streamed text; their
  scenario digests change and they are proved again at the next counted pair.
- Conformance: claims 421, 57 and 343 take `text_source` (basis `owner_ruling`) with `dbc_clause` keeping the
  Spell.dbc words and enter `decisions.json` `text_changed`; claim 10 keeps its words with the ruling as `reason`;
  claim 92 is a `decisions.json` ruling at status 2.
- The same strings still need to reach `patch-ZG.MPQ` (`Spell.dbc`) in the client repository; this repository ships
  only the server rows.
