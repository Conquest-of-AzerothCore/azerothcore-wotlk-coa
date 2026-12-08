# 0027. Skulltaker Demonfire scaling follows Spell.dbc 500906 and post-June 2026 live logs

- Status: accepted (live combat logs and DBC, 2026-12-08)
- Date: 2026-12-08

## Context

`Skulltaker` (`800168`–`803900`) consumes up to 6 stacks of `Demonfire` (`500906`) for increased damage, without stating a per-stack percentage in its tooltip. Two sources conflicted:

1. **Archived changelog (`2025-12-22`)**: Ascension changelog record `66622` (realm 4) reduced Skulltaker and Warbringer Demonfire scaling to `20%/18%` per stack (from `35%/25%`). The changelog archive ends on `2026-06-14`. Prior conformance work (`knight-of-xoroth-demonfire-spender-scaling.json`, `knight_of_xoroth.json` entry `803900 demonfire`) enforced `1 + 0.20 * fire` (`1.8333x` for 6 vs 1 stack).
2. **Client `Spell.dbc` and post-June 2026 live Ascension logs**:
   - In `Spell.dbc` (`/srv/coa/server-data/dbc`, sha256 `4e4ed9ba`), `Demonfire` (`500906`) `Effect[1]` is `SPELL_AURA_ADD_PCT_MODIFIER` (`108`) with `EffectBasePoints[1] = 99`, `EffectDieSides[1] = 1` (`+100%` per stack on Skulltaker's mask).
   - Live Ascension CoA combat logs in `~/Projects/coa-log-history` establish the timeline around the `2026-06-14` changelog cutoff:
     - **`2026-05-25` (`Cattus`, `802416` Rank 2, pre-cutoff)**: non-crit Skulltaker on `Mutanus the Devourer` hit `75` at ~2 DF, `103.5` mean (`[107, 100]`) at 4 DF, and `135` at 6 DF (6-DF overall mean `118.0` vs melee non-crit mean `63.6` = `1.855x`), matching `+20%/stack`.
     - **`2026-07-12` to `2026-09-02` (post-cutoff, 16 KoX players across levels 24–60)**: non-crit same-target ratios jump to `+100%/stack` (`(1 + k) / (1 + j)`):
       - `2026-08-29 Castard` (`802417` Rank 3, melee non-crit mean `62.8`): `366.2` mean at 6 DF (`n = 8`, `5.83x` melee mean).
       - `2026-08-03 Lightluz` (`802420`): `Rhahk'Zor` `583` (~2 DF) / `947` (4 DF, `1.624x`, theory `5/3 = 1.667x`) / `1291.5` (6 DF, `2.215x`, theory `7/3 = 2.333x`; `6/4 = 1.364x`, theory `7/5 = 1.400x`); `Mr. Smite` `545` (~2 DF) / `876` (4 DF, `1.607x`) / `1313.0` (6 DF, `2.409x`); `Lord Pythas` `627` (~2 DF) / `1378` (6 DF, `2.198x`); `Edwin VanCleef` `846` (4 DF) / `1159.5` (6 DF, `1.371x`).
       - `2026-08-16 Tryllia` (`802419`): `Phalanx` `299` (~2 DF) / `479` (4 DF, `1.602x`) / `670.0` (6 DF, `2.241x`; `6/4 = 1.399x`); `Magmus` `309` (~2 DF) / `484` (4 DF, `1.566x`) / `763` (6 DF, `2.469x`).
       - `2026-09-02 Ersaxolrtr` (`803899`): `The Deceiver's Presence` `704` (3 DF) / `1293` (6 DF, `1.837x`, theory `7/4 = 1.750x`); `Darkandle Kobold` `594` (~2 DF) / `1246` (6 DF, `2.098x`).

## Options

1. Keep `1 + 0.20 * fire` based on the `2025-12-22` archived changelog record `66622`.
2. Restore `1 + float(fire)` (`+100%` per Demonfire stack) to match client `Spell.dbc` `500906` `Effect[1]` and the post-June 2026 live Ascension logs, leaving `Warbringer` (`802581`–`802586`) at `+18%` per stack.

## Decision

Keep `Skulltaker` (`800168`–`803900`) at `+100%` per Demonfire stack (`factor *= 1 + float(fire)` in `src/server/coa/AscensionXorothAbilities.cpp:380`), matching `Spell.dbc 500906 Effect[1]` and the post-`2026-06-14` live Ascension combat logs. Keep `Warbringer` (`802581`–`802586`) at `+18%` per stack (`factor *= 1 + .18f * fire`), as live `2026-08-11 Doritoes` Warbringer logs confirm it did not revert to `+100%`/stack.

## Consequences

- `src/server/coa/AscensionXorothAbilities.cpp:379-380`: `Skulltaker` multiplies damage by `1 + float(fire)` (`2.0x` at 1 DF, `7.0x` at 6 DF; `6/1` ratio `3.5`).
- `apps/coa-gameplay-test/conformance/classes/knight_of_xoroth.json`: `803900 behaviour_hit_ratio demonfire` expects `3.5` (replacing `1.8333`).
- `apps/coa-gameplay-test/conformance/classes/knight_of_xoroth_clauses.json`: `803900 hit_mean` note updated for `2.0` at 1 Demonfire.
- `apps/coa-gameplay-test/scenarios/knight-of-xoroth-demonfire-spender-scaling.json`: `6/1` Skulltaker ratio band updated to `3.35..3.65` (`3.5x`), while keeping the `#1402` DBC rank checks and `Flames of Xoroth` `+50%`/stack (`2.667x`) check.
- `apps/coa-gameplay-test/scenarios/knight-of-xoroth-skulltaker-and-bloodied-blade-rage.json`: validates `3.50x` Skulltaker `6/1` ratio at level 60 alongside `Bloodied Blade` Rage generation.
