# 0020. Primalist ledger alignment for the corrected client texts

- Status: accepted (provisional number, numbered at merge; owner decisions OD-10 A, OD-18 A, OD-19 A, OD-20 A,
  2026-11-29)
- Date: 2026-11-29

## Context

`behaviours.py` requires every behaviour `quote` to be a substring of the text conformance reads, and that text is
the streamed `coa_client_spell_description` row when one exists. Once [0019](0019-primalist-client-text-corrections.md)
streams 34 Primalist rows, the class file and the clause ledger must follow it in the same change. Several entries
were written to reproduce the old texts as alerts, and two claims had been left unlabelled until the owner ruled
(mentor decisions D-8 and D-9).

## Options

- Keep the alert entries and only update their quotes. Rejected: they would then test texts nobody reads.
- Re-point each alert to the corrected claim, retire the alert whose clause is gone, re-link the claims that waited
  for a ruling, and record each streamed spell's `text_source`. Chosen.

## Decision

In `apps/coa-gameplay-test/conformance/classes/primalist.json` and `primalist_clauses.json`:

- `802557 aoe_target_cap` becomes `802557 aoe_uncapped`: 10 enemies in range, 10 struck (it was the old cap of 5).
  It labels the claim "to enemies". `aoe_base`, `aoe_ap` and `aoe_radius_edge` keep their expectations and take the
  new quote.
- `681479 earths_rage_stacks` expects 7 stacks (5 + 2), matching "to stack 2 additional times".
- `681424 nearby_enemies_680405` becomes `681424 nearby_enemies_681435`, gated on Hammer Time! 681435: 1 hit
  before and 5 after (cumulative 6), as the passing 681435 count entry predicts.
- `582532 terrasmash_706173_targets` is retired along with the `$?s706173[6]` conditional. `582532 target_cap_5`
  (1 + 4) proves the remaining clause.
- `809937`/`809938 literal_bough_shadow_alert` become `named_destination`. They start in Eastern Kingdoms and expect
  the named destination, which `portal_teleport` reaches from Kalimdor.
- `300695 haste` and `706201 haste` label the pulled claim "and melee haste by ${$m2}%" (OD-18, D-8).
  `502732 bleed_base` and `bleed_ap` label the 8-tick formula claim (OD-19, D-9).
- Every ledger row of the streamed spells 802557, 502732, 681479, 681424, 582532, 809937 and 809938 carries
  `text_source` (`basis: "owner_ruling"`, the decision in `ruling`). Changed clauses keep the DBC words in
  `dbc_clause`. The clause words and cuts equal what `conformance.py ledger` writes for the streamed texts.

## Consequences

- The clause guard sees rows whose clause text changed (`ledger_guard.py` "row missing"). This is expected for these
  seven spells and for the pulled Earth's Rage sentence of 300695 and 706201.
- `aoe_radius_edge` (802557) still alerts until the 8 yd radius change of the same fix wave lands.
- The class-end `decisions.json` lists OD-10, OD-18, OD-19 and OD-20 under `text_changed`.
