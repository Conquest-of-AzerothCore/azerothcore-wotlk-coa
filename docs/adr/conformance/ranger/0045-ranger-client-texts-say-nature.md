# 0045. Ranger client texts say Nature where the spell deals Nature damage

- Status: accepted (owner answers Q-t18-1 and Q-t19-1, nature_fix_text, 2026-11-29; mentor decision M-r45 section 1.6)
- Date: 2026-11-29

## Context

Three player-facing descriptions in the server Spell.dbc (sha256 `4e4ed9ba`) call Nature damage "Physical":

- Barbed Quills `800077`: "... causing them to bleed for $801472o1 Physical damage over $801472d ...". The bleed
  `801472` has SchoolMask 8 (Nature); the live log's 19,957 bleed ticks are all school 8.
- Outmaneuver `557325`: "... deals ${$557328m1+$AP*.55} Physical damage to your target ...".
- Decoy Strike! `557328`: "... deals ${$557328m1+$557328ppl1+$AP*0.55} Physical damage to your target ...". The
  spell has SchoolMask 8 in the client data.

The owner chose to correct the text and keep the spells as they are: Q-t18-1 for `800077` ("corriger « Physical » en
« Nature » dans le texte du talent") and Q-t19-1 for `557325` and `557328` ("dans les deux textes").

## Options

- A. Add `coa_client_spell_description` rows whose `Description` is the Spell.dbc string with the one word changed,
  `ToolTip` NULL so the client keeps its own. Chosen: it is how earlier classes shipped text corrections (Templar,
  Cultist ADR 0035, Bloodmage ADR 0041).
- B. Change the school of `801472` and `557328` to Physical. Rejected: it contradicts the data and the live log, and
  changes damage mitigation.
- C. Leave the texts. Rejected by the owner's answers.

## Decision

Option A. `rev_20261130_04_ranger_client_texts.sql` deletes and re-inserts the three IDs. Each `Description` is copied
from Spell.dbc 4e4ed9ba, read with `coa-dbc-viewer`, with `Physical` replaced by `Nature` and nothing else.

The conformance tooling follows the streamed text. In `classes/ranger_clauses.json` every clause of `800077` and
`557325` carries a `text_source` (`basis` owner_ruling, naming the two answers), because `require_text_sources`
refuses a clause of a streamed spell without one. The two clauses whose words changed (claims 262 and 101) read
"Nature" and keep the Spell.dbc wording in `dbc_clause`. Four `quote` fields of `classes/ranger.json` that quote the
changed words follow them; the `expected_source` prose of the existing entries is not edited.

## Consequences

- Players read Nature once the streamed rows reach the client. `AscensionCompat::BuildSpellPatchRows` streams the rows
  of the table; whether the installed `patch-ZG` MPQ must be rebuilt for the text to show is a release step outside
  this change and was not verified.
- No gameplay change. Regenerating the class (`conformance.py generate --class 21`) changes only `manifest.json`
  against the digests of `snapshots/ranger.json`; no scenario file differs. The snapshot is rewritten with the next
  record.
- Claim 101 reads its Nature school indirectly already (Nature resists removal as a precondition of its proof). Claim
  262's open label (`800077 effect_value #4`, "unreadable: $801472o1") is a value question, not a school question, and
  is not settled by this text change.
- Other text corrections listed as not done in the class report (section 4.3) stay listed: this ADR covers the three
  rows above only.

## References searched

- Spell.dbc 4e4ed9ba records of 800077, 557325 and 557328 (`coa-dbc-viewer record`).
- Owner answers Q-t18-1 and Q-t19-1, 2026-11-29; mentor decision M-r45 section 1.6.
- `rev_20261125_01_cultist_client_texts.sql` and `rev_20261127_04_bloodmage_client_texts.sql` as precedents.
