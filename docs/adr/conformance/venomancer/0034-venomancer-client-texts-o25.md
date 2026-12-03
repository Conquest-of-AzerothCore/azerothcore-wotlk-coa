# 0034. Venomancer client texts aligned under O-25 and lab render verification

- Status: accepted (owner rulings O-7, O-11, O-20 of 2026-12-01 and O-25 of 2026-12-02)
- Date: 2026-12-02

## Context

Five Venomancer client tooltips still disagreed with the server values that earlier owner rulings had kept:

- Widow's Kiss `504705` (pulled by `807600` with `@s:504705:0@`, ruling O-7 / Q-v-1): `${$m1+0+$sps*.5+$AP*0.3}` printed
  the base plus AP only (`162` at level 60, AP 238, SP 0) because `504705` has no `SkillLineAbility` row. The server adds
  per-level points (`5.6` per level above BaseLevel 10: `91 + 280 = 371`, `442.4` at AP 238 / SP 0).
- Weakening Venom `706000` (pulled by Pinch `704235` with `@s:706000:0@`, ruling O-7 / Q-v-1): `${-($m1+0)}` printed the
  base only (`23`). The server adds per-level points (`-4.4` per level above BaseLevel 12: `-234.2`), which `805778`
  Weakening Venom already prints as `${-($706000ppl1+$706000m1)}`.
- Decay `800910` and Suffocating Coil `707234` (pulled by `707233` with `@s:707234:0@`, ruling O-11 / Q-v-5): both
  printed Mushroom `504543` as `$504543m1+$504543ppl1` (`303..348`), omitting the CoA level curve `c(60) = 0.98743`
  (`299.19..343.63`, mean `321.41`) that `504543` itself applies (`$m1*$<scalingbp>`).
- Corrosive Toxin `807243` (ruling O-20 / Q-v-12): `${$807242m1*$<scalingbp>+$sps*0.725}` referenced `807242`
  ("Discombobulate!", base `0`) instead of Corrosive Toxin proc `807342` (base `495..514`, scaled `488.78..507.54`).

Ruling O-25 approved streaming these five texts through `coa_client_spell_description`, keeping only those verified to
render the expected numbers in the game client, and required a render check of the five rows already streamed by
`rev_20261201_40_venomancer_client_texts.sql` (Venomancer ADR 0026) and their `@s:504543:0@` pulls.

## Options

- Keep the five texts unchanged and carry the discrepancies as ledger rulings only. Rejected by O-25.
- Use `$504543m1*$<scalingbp>` on Decay `800910` as well as on Suffocating Coil `707234`. Tested in the lab client:
  `800910` has `SpellDescriptionVariableID = 0` in `Spell.dbc`, and the client resolves `$<scalingbp>` on the outer
  spell rather than on `504543`, rendering `0 Nature damage` on both `800910` and `706020` (Rotspreader). Rejected.
- Stream corrected rows in `rev_20261202_40_venomancer_client_texts_2.sql`, using `$<scalingbp>` where
  `SpellDescriptionVariableID = 182` (`707234`, `807243`) and inlining `SpellDescriptionVariables.dbc` ID 182 with `$pl`
  on `800910` (the precedent in `rev_20261115_16_witch_hunter_lesser_shadow_hound_scaled_text.sql`), and verify every row
  in the lab client (chosen). No gameplay change.

## Decision

`data/sql/updates/pending_db_world/rev_20261202_40_venomancer_client_texts_2.sql` streams five `Description` rows
(`ToolTip` unchanged as `NULL`), each the `Spell.dbc` string with only the ruled number token replaced:

| Spell | Old token | New token |
|---|---|---|
| `504705` Widow's Kiss (pulled by `807600`) | `${$m1+0+$sps*.5+$AP*0.3}` | `${$m1+$ppl1+$sps*.5+$AP*0.3}` |
| `706000` Weakening Venom (pulled by `704235`) | `${-($m1+0)}` | `${-($706000ppl1+$706000m1)}` |
| `707234` Suffocating Coil (pulled by `707233`) | `${$504543m1+$504543ppl1+$spn*.125}` | `${$504543m1*$<scalingbp>+$spn*.125}` |
| `800910` Decay (pulled by `706020`) | `${$504543m1+$504543ppl1+$spn*.25}` | `${$504543m1*(0.0267291844060354+0.0048541098014737*$pl+0.0001859597762293*$pl*$pl)+$spn*.25}` |
| `807243` Corrosive Toxin | `${$807242m1*$<scalingbp>+$sps*0.725}` | `${$807342m1*$<scalingbp>+$sps*0.725}` |

`807600` pulls `504705` with `@s:504705:0@` and needs no row of its own.

## Consequences

- **Lab render verification (2026-12-02, slot 3 on `226399b40b` + `rev_20261202_40_venomancer_client_texts_2.sql`)**:
  the lab client matched `/mnt/steam/Games/CoA` on `Ascension.exe`, `Extensions.dll`, and `Data/patch-{B,I,M,S,T,ZG}.MPQ`
  (0 drift in `coa-client-lab links-check`; preflight passed `server`, `db`, and `client_dbc`, with 13 unrelated client
  DBC tables newer than `/srv/coa/server-data/dbc` and 0 Venomancer spells among the 75 `Spell.dbc` text diffs). On a
  level 60 Human Venomancer (sheet stats `AP 238`, `SP 0` naked; `AP 238`, `SP 840`, `BH 840` with item `19879`, without
  `805238`):
  - `504705` and `807600`: `442` (SP 0, expected `442.4`), `862` (SP 840, expected `862.4`).
  - `706000`, `704235`, and `805778`: `234` (expected `234.2`).
  - `707234` and `707233`: `299` (SP 0, expected `299.19`), `404` (SP 840, expected `404.19`).
  - `800910` and `706020`: `299` (SP 0, expected `299.19`), `509` (SP 840, expected `509.19`). (Earlier try with
    `$<scalingbp>` rendered `0` on both and was replaced.)
  - `807243`: `489` (SP 0, expected `488.78`), `1098` (SP 840, expected `1097.78`).
  - ADR 0026 (`rev_20261201_40`) rows and pulls: `805431` Description rendered `30%` attack speed (buff-frame `ToolTip`
    not separately read because the 6 s aura expired during the reload-path `eval`); `502981` rendered `188` (BH 0) and
    `393` (BH 840, expected `393.44`); `504543` and its pulls `504855`, `804989`, `681056`, and `805238` all rendered
    `299` (SP 0) and `509` (SP 840, proving `.25` against `.35` = `593`); `573341` rendered `474 / 606 / 777 / 985 / 1327`
    (SP 0) and `946 / 1211 / 1552 / 1968 / 2650` (SP 840); `573342` rendered `756 / 968 / 1240 / 1573 / 2118` (SP 0) and
    `1229 / 1573 / 2015 / 2556 / 3441` (SP 840).
- **Conformance**: the `venomancer.json` quotes for `807243` (`end_damage`, `end_damage_sp`) and the five affected
  clauses in `venomancer_clauses.json` (`704235`, `707233`, `800910`, `807243`, `807600`) follow the streamed texts
  (with `text_source` on `800910` and `807243`, and `dbc_clause` preserving the Spell.dbc strings). Alerts `707233`,
  `800910`, and `807600` now pass `ok` in a counted pair; `704235 effect_value 706000e0 #3` moves from `alert` to
  `ambiguous_tooltip` (`+234.2` vs `-234.0`, the negated reduction sign under mentor decision D-8).
