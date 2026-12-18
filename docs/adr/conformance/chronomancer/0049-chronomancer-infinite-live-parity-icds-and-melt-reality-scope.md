# 0049. Chronomancer Infinite live parity: Pure Chaos 3 s ICD, Shifting Chaos 1 s ICD, caster-only Melt Reality, and resolved power scaling

- Status: accepted
- Date: 2026-12-17

## Context

Archived Ascension live combat logs (`coa-log-history`, June–August 2026) compared against Rexxar combat logs (`coa-logs`) and `/srv/coa/server-data/dbc` revealed three Infinite specialization parity bugs and one derived-power scaling double-dip:

1. **Pure Chaos (`807569`) → Time Loop (`807571`)**:
   - On Ascension live (`Jubbe`, 2026-08-15, 40 Time Loops), `Pure Chaos` procs off both DoTs (`17/40` DoT-only, `14/40` both, `9/40` direct-only; `40/519 = 7.71%` at `ProcChance = 10`) and fires 4 base `Chromatic Shard` hits (`T+0, 1, 2, 3 s` via `SPELL_ATTR5_EXTRA_INITIAL_PERIOD`), **with a strict 3,000 ms internal cooldown from proc start** (`0/73` procs in `(end, start + 3,000 ms)` after early target deaths, `min start-to-start = 3,242 ms`), `0/40` mid-loop refreshes, and at most 1 enemy debuff at a time.
   - Previously, `807569` had `0 ms` ICD, so rapid hits or multi-target ticks refreshed `807571` mid-loop (`16` refreshes across `17` applications / `33` casts in fight `30014` on Rexxar), stacked simultaneous enemy debuffs in AoE, and re-triggered `SPELL_ATTR5_EXTRA_INITIAL_PERIOD` (`28/28` refreshes fired an immediate extra Shard).
   - **Why both an active-loop guard and a 3,000 ms ICD are needed:** `OnSpellPrepare` sets the 3,000 ms cooldown at `T=0`, whereas the triggered `SpellEvent` starts `807571` one world update later (`T=1..50 ms`). `ActiveTimeLoop` closes that 1-tick end-of-loop overlap window, while the 3,000 ms `AddProcCooldown` prevents re-procs inside 3,000 ms when an enemy dies early and cancels `807571` before 3 s.
2. **Shifting Chaos (`706059` → `801269`)**:
   - Live (`Jubbe` + `Pnvd`, 34 fights) enforces a shared per-caster **1,000 ms ICD** across both `Chromatic Shard` and `Anomaly Spike` (`min = 977–991 ms`; `241/244` non-proccing triggers fell inside 1,000 ms), keeps `MaxAffectedTargets = 8`, keeps 20% splash on both manual and triggered Shards, and applies 20.0% raw damage (`0.2000` median).
   - Previously, `ReplicateShiftingChaos` had `0 ms` ICD and `801269` lacked `AscensionInheritsPowerScaling = true`, causing `PvePower` / `PvpPower` to scale the already-scaled splash a second time (`~24.9%` at PvE Power cap).
3. **Melt Reality (`806335` chain / `504727` → `807570`)**:
   - Live across 5 logs (`97` multi-target intervals, `16,133` `807570` hits) replicated **only the Chronomancer's own periodic ticks** (`3,562/4,480 = 79.5%`, vs **`0/1,615 = 0.00%`** of other party members' isolated DoT ticks) with **`0 ms` ICD** (`227/228` simultaneous ticks, `44/44` in `1–49 ms`, `370/373` in `50–99 ms`).
   - Previously, `aura_ascension_melt_reality_replication::CheckProc` had no `event.GetActor() == GetCaster()` filter and `chronomancer_melt_periodic` replicated orphaned `attacker == nullptr` ticks, multiplying raid DoTs across nearby enemies, while `807570` also lacked `AscensionInheritsPowerScaling = true` (`~24.95%` / `~49.9%` at PvE Power cap).
4. **Aeon Rend (`583248`)**:
   - Confirmed on live (`Jubbe`, 2026-08-15) to proc on `Time Loop` `Chromatic Shard` hits (`26/126 = 20.63%` excluding same-ms pairs, `TL#36` `4×` in 3 s) with `0 ms` ICD; kept unchanged.

## Decision

Keep all changes SQL-free in `src/server/coa/AscensionChronomancerSecondary.cpp`:

- **`Pure Chaos` (`807569` → `807571`)**: In `chronomancer_time_loop_lock`, reject `807571` triggered by `807569` in `OnSpellCheckCast` (`strict == true`, `SPELL_FAILED_DONT_REPORT`) when `ActiveTimeLoop` is active or `807569` `IsProcOnCooldown`, and arm a `3,000 ms` `AddProcCooldown` in `OnSpellPrepare`. Retain DoT eligibility and `SPELL_ATTR5_EXTRA_INITIAL_PERIOD` (`4` base Shards per full loop).
- **`Shifting Chaos` (`706059` → `801269`)**: Compute non-zero damage first in `ReplicateShiftingChaos`, then gate on a `1,000 ms` `AddProcCooldown` on `706059`. Set `AscensionInheritsPowerScaling = true` on `801269`. Keep `20%` splash and `MaxAffectedTargets = 8` on all Shards and Anomaly Spikes.
- **`Melt Reality` (`806335` → `807570`)**: Require `caster && event.GetActor() == caster` in `aura_ascension_melt_reality_replication::CheckProc`, remove `chronomancer_melt_periodic` (`attacker == nullptr` fallback), keep `0 ms` ICD (live parity), and set `AscensionInheritsPowerScaling = true` on `807570`.

## Conformance updates

- Update `loop_active_hits` (`observe_source`), retarget `loop_rate` to direct single-hit `Wand of Time` (`520707`, `cast_wait_ms = 5500`, `16 x 8 x 80 = 10,240` trials) so the `3,000 ms` ICD does not alias multiple ticks inside one loop, shift `loop_holds_hand_shard` and `loop_hand_shard_lands` `delay_ms` from `4000` to `2600` inside the single non-refreshing `3,000 ms` loop, and update `apps/coa-gameplay-test/conformance/snapshots/chronomancer.json`.
- Update `apps/coa-tests/chronomancer_secondary/harness.cpp` and `apps/coa-gameplay-test/scenarios/chronomancer-aeon-rend-no-shifting-chaos-loop-14022.json` Phase 1 wait spacing (`1100 ms`), and add geared PvE-Power + ICD + caster-only regression scenarios.
