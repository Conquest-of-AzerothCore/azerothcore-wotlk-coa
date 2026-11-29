# 0045. Ranger client texts say Nature where the spell deals Nature damage

- Status: accepted (owner answers Q-t18-1 and Q-t19-1, nature_fix_text, 2026-11-29; mentor decision M-r45 section 1.6;
  extended by owner answers Q-rg-21 and Q-r47-1 through mentor decision M-r48 sections 4.3 and 7b)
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

Two other descriptions state the damage of a periodic effect through the bare token of the effect's spell, which shows
the stock value, while the owner asked for a calibrated ranged-attack-power term on that damage:

- Poison Quiver `800260`: "... dealing $500104o1 Nature damage over $500104d, stacks $500104u times." Owner ruling
  Q-rg-21 (calibrated on ranged attack power, Ranger ADR 0043): 0.03 per tick on ranged attack power, 5 ticks over the
  15 s duration (claim 292).
- Barbed Quills `800077`, the same sentence as the Physical word above: "... bleed for $801472o1 ...". Owner answer
  Q-r47-1 (`live_calib`, Ranger ADR 0046): 0.045 per tick on ranged attack power, 4 ticks (claim 262).

The coefficients and the server side of each (the damage the text describes) are decided in ADRs 0043 and 0046,
not here.

## Options

- A. Add `coa_client_spell_description` rows whose `Description` is the Spell.dbc string with the one word changed,
  `ToolTip` NULL so the client keeps its own. Chosen: it is how earlier classes shipped text corrections (Templar,
  Cultist ADR 0035, Bloodmage ADR 0041).
- B. Change the school of `801472` and `557328` to Physical. Rejected: it contradicts the data and the live log, and
  changes damage mitigation.
- C. Leave the texts. Rejected by the owner's answers.

## Decision

Option A. `rev_20261129_04_ranger_client_texts.sql` deletes and re-inserts the IDs of its four rows. Each
`Description` is copied from Spell.dbc 4e4ed9ba, read with `coa-dbc-viewer`, with the one change named below and
nothing else:

| Spell | Change to the Spell.dbc string | Basis |
|---|---|---|
| `800077` Barbed Quills | `Physical` to `Nature`; `$801472o1` to `${$801472o1+$RAP*0.045*4}` | Q-t18-1, Q-r47-1 |
| `800260` Poison Quiver | `$500104o1` becomes `${$500104o1+$RAP*0.03*5}` | Q-rg-21 (ADR 0043) |
| `557325` Outmaneuver | `Physical` becomes `Nature` | Q-t19-1 |
| `557328` Decoy Strike! | `Physical` becomes `Nature` | Q-t19-1 |

The `800260` text keeps the Spell.dbc line breaks (`\n\r\n`, `\r\n\r\n`) and the `@ext:...:ext@` part, and its
`ToolTip` is NULL. Its formula has the shape of the shipped Spell.dbc text of `277581`,
`${$277581o1+$SP*0.12*7+$AP*0.12*7}` (a foreign periodic total plus a per-tick coefficient times the tick count); the
untuned coefficient is shown, as in the other Ranger texts (the creature tuning applies against creatures only).

The conformance tooling follows the streamed text. In `classes/ranger_clauses.json` every clause of `800077`,
`800260` and `557325` carries a `text_source` (`basis` owner_ruling, naming the answers), because
`require_text_sources` refuses a clause of a streamed spell without one. The three clauses whose words changed (claims
262, 292 and 101) read the streamed text and keep the Spell.dbc wording in `dbc_clause`. Four `quote` fields of
`classes/ranger.json` that quote the changed words follow them, and the bleed quote follows the new `800077` token;
the `expected_source` prose of the existing entries is not edited.

## Consequences

- Players read Nature once the streamed rows reach the client. `AscensionCompat::BuildSpellPatchRows` streams the rows
  of the table; whether the installed `patch-ZG` MPQ must be rebuilt for the text to show is a release step outside
  this change and was not verified.
- No gameplay change. Regenerating the class (`conformance.py generate --class 21`) changes only `manifest.json`
  against the digests of `snapshots/ranger.json`; no scenario file differs. The snapshot is rewritten with the next
  record.
- Claims 262 and 292 now read a text that states the calibrated ranged-attack-power term. Whether the client counts 3
  or 4 ticks for its own `$801472o1` is not verified, and the lab render of the four texts was not run here.
- Claim 101 reads its Nature school indirectly already (Nature resists removal as a precondition of its proof). Claim
  262's value label (`800077 effect_value #4`) is a value question, not a school question; this text change does not
  close it, the value link of the author lane does.
- Other text corrections listed as not done in the class report (section 4.3) stay listed: this ADR covers the four
  rows above only.

## References searched

- Spell.dbc 4e4ed9ba records of 800077, 800260, 557325 and 557328 (`coa-dbc-viewer record`), and of 277581 for the
  formula shape.
- Owner answers Q-t18-1, Q-t19-1, Q-rg-21 and Q-r47-1, 2026-11-29; mentor decisions M-r45 section 1.6 and M-r48
  sections 4.3 and 7b.
- `rev_20261125_01_cultist_client_texts.sql` and `rev_20261127_04_bloodmage_client_texts.sql` as precedents.
