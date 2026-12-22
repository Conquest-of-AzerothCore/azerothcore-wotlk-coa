# 0047. Sunslam live parity: Vow of Dawn native chaining, no stun DR, and Dawn charges

- Status: accepted (owner decision, 2026-12-20)
- Date: 2026-12-20
- Supersedes:
  - [0027](0027-vow-of-the-valkyr-fulfils-once-per-ability-cast.md) (Sunslam portion only: Dawn charge consumption `1` -> `5` and Vow of the Valkyr swing count `4` -> `5` per full Sunslam; Glorious Execution and Gavel of Light O-12 rulings are unchanged)
  - [0045](0045-extra-spells-owner-rulings-and-fixes.md) (Sunslam `803493` bounce path only; `Q-sc-ex-6` non-Sunslam Vow of Dawn bounce count `2 -> 4` is unchanged)

## Context

Recent Rexxar combat logs (`coa-logs`: `41811`, `40927`) and open issues `#9189`, `#5765`, and `#11486` showed three Sunslam deficits compared to archived Ascension live logs (`~/Projects/coa-log-history`: 279 logs, 267 Sunslam casts across 22 logs, including `Lokylol`, `Foofiie`, and `Lobs`) and `/srv/coa/server-data/dbc` (`Spell.dbc`):

1. **Vow of Dawn (`803491` / `803492`) native chaining on Sunslam (`#9189`, `#5765`):**
   - `803492` (*Vow of Dawn (SLS)*) has `SPELL_AURA_ADD_FLAT_MODIFIER` `SPELLMOD_JUMP_TARGETS` (`+2`, doubled to `+4` under Dawn) matching both Sunslam channels (`805629`, `807970–807974`, `SpellFamilyFlags[2] = 0x01000000`) and tick damage `805639` (`SpellFamilyFlags[1] = 0x00200000`), plus `SPELL_AURA_ADD_PCT_MODIFIER` `SPELLMOD_DAMAGE_MULTIPLIER` (`-10%` per jump) matching `805639`.
   - Across all 279 archived Ascension logs, `803492` applied 1:1 with `803491` (187 times) while the manual copy spell `803493` had `0` events. Under `Vow of Dawn` + `Dawn`, Sunslam applied its debuff and stun (`807872`) to 5 enemies simultaneously, each tick `805639` chained natively across 5 enemies with 0.9x decay and crit capability (25 hits per tick wave, 100 hits per full channel), and the channel continued on surviving afflicted targets after the primary target died (`0/81` retargets to fresh mobs).
   - Current code dummied and stripped `803492`, falling back to non-critting `803493` copies on a single Sunslam target.

2. **Sunslam stun (`807872`) Diminishing Returns:**
   - `807872` carries `MECHANIC_STUN` and fell through `GetDiminishingReturnsGroupForSpell` (`SpellMgr.cpp`) to `DIMINISHING_STUN` (`DRTYPE_ALL`). In Rexxar log `41811`, tick 1 stunned for `1.0 s`, tick 2 for `0.52 s`, tick 3 for `0.27 s`, and tick 4 returned `IMMUNE`, leaving the mob stun-immune for 15 s.
   - Across all 279 Ascension logs, `807872` had `605` applications, `1320` refreshes, and `0` targets with both stun apply and stun miss (all `351` misses were on stun-immune bosses/creatures).

3. **Sunslam Dawn (`807440`) charge consumption and cast-time Fulfillment (`#11486`):**
   - Archived Ascension charge-depleted Dawn windows (`Foofiie`: `15` casts without Sunslam vs `9–11` with one Sunslam; `Lokylol`: `13` vs `7–8`) show Sunslam consumed `5` Dawn charges (`1` on cast + `4` tick waves). Across `267` Sunslam casts in `22` Ascension logs, `t = 0` triggered `Fervor of the Sun` (`680623`) on cast plus each of the 4 tick waves (`5` total), and under `Vow of the Valkyr` (`807749`), `84/91` casts triggered `506824` at `t = 0` (`5` MH + `5` OH per full channel).
   - When Dawn depleted mid-channel (`Lokylol` `00:29:53.251`), the channel continued ticking and the remaining `805639` casts immediately dropped from 5-target to 3-target chains (5 + 4x3 = 17 hits on that tick, then 3 targets per cast on subsequent ticks under base `Vow of Dawn`).

## Decision

Align Sunslam with Ascension live on all three items while keeping all non-Sunslam Vow of Dawn (`803491` / `803493`) and O-12 (`Glorious Execution` / `Gavel of Light`) behavior unchanged:

1. **Native Vow of Dawn chaining for Sunslam (`803492`):** Restore `803492` (removed from `SunClericDrivers`, the dummy list, and `Refresh()`'s strip list; marked `SPELL_ATTR0_CU_AURA_CANNOT_BE_SAVED`), synced dynamically with `803491` and `Dawn` (`+2` base / `+4` under Dawn) including synchronously inside `Remove` when the last Dawn charge is consumed. Route `803492` in `SpellInfo::IsAffectedBySpellMod` strictly to `root == 805629 || Id == 805639` for `SPELLMOD_JUMP_TARGETS` and `Id == 805639` for `SPELLMOD_DAMAGE_MULTIPLIER`. Add `SPELL_ATTR4_BOUNCY_CHAIN_MISSILES` to `805629` ranks and `805639` (360-degree 10 yd chaining around the source target), set `SpellRangeAnywhere` on `805639` and `807872` (matching Radiant Flame tick `807058`), and extend `Spell::UpdateChanneledTargetList` range by `+10.0f` for non-primary Sunslam targets so chained debuffs within +10 yd past base channel range from the caster survive (including after the primary target dies). Skip manual `803493` copies for `805639`.
2. **Exempt `807872` from Diminishing Returns:** Return `DIMINISHING_NONE` for `SpellFamilyName == 33 && Id == 807872` in `GetDiminishingReturnsGroupForSpell`. Stun-immune bosses/mobs remain immune via `IMMUNITY_MECHANIC`.
3. **Dawn charges per Sunslam cast and tick wave (`5` total) with wave deduplication:** Stop redirecting `805639` in `Origin()`, exempt Sunslam cast/ticks from the 1 s Dawn Fulfillment ICD (matching hastened `Radiant Flame` ticks under `Radiant Marks` `704947`), stamp a per-cast sequence on every applied Sunslam debuff, fire `t = 0` Fulfillment (and Valkyr `506821` when active) in `OnSpellCast`, and retain per-wave state keyed by `(castSeq, tickNum)` in `SunClericState` until the next Sunslam cast so each multi-target tick wave spends exactly `1` Dawn charge and triggers Fulfillment, Solar Power (post-Dawn), and Valkyr `506821` exactly once.

## Consequences

- **Engine triage (class-conformance.md 14.5):** Tier 1 — all three engine edits (`SpellInfo.cpp`, `Spell.cpp`, `SpellMgr.cpp`) are strictly guarded to `SpellFamilyName == 33` and Sunslam (`805629` / `805639` / `807872` / `803492`), affecting only class 27 (Sun Cleric).
- **Zero SQL changes** (`803491` and `807440` already bind `aura_ascension_sun_cleric_lifecycle`).
- **Conformance updates:** `sun_cleric.json` (`807749` `sunslam_fulfillment_main`: `4 -> 5`, `sunslam_fulfillment_off`: `4 -> 5`, `sunslam_dawn_charges`: `9 -> 5`), `sun_cleric_clauses.json`, and `snapshots/sun_cleric.json` are updated accordingly.
- **Scenarios:** `sun-cleric-vow-of-dawn-sunslam-fulfillment-10407.json`, `sun-cleric-vows-no-triggered-procs.json`, and `sun-cleric-vow-of-the-valkyr-swings-feed-champion-14574.json` are updated; `sun-cleric-sunslam-vow-of-dawn-mplus-9189.json` and `sun-cleric-sunslam-stun-no-dr.json` are added.
