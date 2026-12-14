# 0024. Owner ruling: Hand of a God follows its DBC mask

- Status: accepted (owner ruling, 2026-12-14; provisional number, numbered at merge). Supersedes the decision of
  issue #15103 and PR #15121 (7e64601e5a), which was not recorded in an ADR.
- Date: 2026-12-14

## Context

Hand of a God 561208 (Grovekeeper talent) reads "Reduces the Rage cost of Hand of the Earthmother by $/10;s1." Its
only effect is aura 107 (`SPELL_AURA_ADD_FLAT_MODIFIER`), MiscValue 14 (`SPELLMOD_COST`), BasePoints -51 + DieSides 1
= -50 internal Rage (5 Rage), family 37, class mask `[0, 0x108, 0]` [DBC]. The family-37 records whose
`SpellFamilyFlags` meet that mask are:

| Bit | Spells | Base cost |
|---|---|---|
| `[1] 0x8` | Hand of the Earthmother 800135, 502802-502808 | 350 (35 Rage) |
| `[1] 0x100` | Seismic Wave 805462, 572873-572878 | 400 (40 Rage) |
| `[1] 0x100` | Lesser Primal Wave 926597 | 350 (35 Rage) |

Issue #15103 read the tooltip text alone, and PR #15121 narrowed the mask to `[0, 0x8, 0]` at spell load
(`primalist_grove_metadata` in `AscensionPrimalistGrove.cpp`), so Seismic Wave and Lesser Primal Wave kept their full
cost. Issues #15279 and #15378 then reported that Seismic Wave cost 5 Rage less with the talent on Ascension live; the
#15378 screenshot shows Seismic Wave usable at 29 Rage.

## Options

- Keep the narrowed mask and the tooltip text. Rejected by the owner.
- Follow the DBC mask and align the text so that it names Seismic Wave. Chosen by the owner.

## Decision

Owner ruling, 2026-12-14: follow the DBC, in the owner's ordering live evidence > DBC > tooltip text. Seismic Wave gets
its cost reduction from Hand of a God back, and the talent's client text names Seismic Wave too.

- C++: the mask narrowing of PR #15121 is removed; 561208 keeps its DBC mask `[0, 0x108, 0]`.
- Text: `rev_20261214_15279_coa_hand_of_a_god_seismic_wave_text.sql` streams "Reduces the Rage cost of Hand of the
  Earthmother and Seismic Wave by $/10;s1." through `coa_client_spell_description`.

## Consequences

- At level 80 Hand of the Earthmother 800135 and 502808 cost 300 instead of 350 and Seismic Wave 572878 costs 350
  instead of 400 with the talent. Lesser Primal Wave 926597 also returns to 300 with the talent (DBC mask); the
  text does not name it, and no class-31 entry or scenario covers it.
- Scenario: `primalist-hand-of-god` asserts both reductions as exact costs and restores them on unlearn; Mountain
  Hammer 681130 stays the unchanged control.
- Class file: the 561208 `rage_cost` entry quotes "Reduces the Rage cost of Hand of the Earthmother", and a new
  `561208 cost_gate 572878 seismic_wave` entry quotes "and Seismic Wave by $/10;s1."; the clause ledger's 561208
  clause follows the streamed text with an `owner_ruling` text source.
