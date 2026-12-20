# 0050. Chronomancer Time and Artificer live parity: eight SQL-free fixes

- Status: accepted
- Date: 2026-12-20

## Context

Archived Ascension live combat logs (`coa-log-history`, May–August 2026) compared against Rexxar combat logs (`coa-logs`) and `/srv/coa/server-data/dbc` revealed eight parity defects across Chronomancer Time (healer, heavily underperforming on Rexxar) and Artificer (DPS, distorted on Rexxar):

### Time (healer)

1. **`Ripple` (`806298`) lacked Bonus Healing scaling**:
   - Live self-only heals across five Time healers (`Robyn` `0.806`, `Mothlight` `0.791–0.855`, `Aureoleomega` `0.769–0.835`, `Hilya` `0.814`, `Wandle` `0.811`) match the stock WotLK instant heal coefficient `(1.5 / 3.5) * 1.88 = 0.805714`.
   - Previously, `806298` had `Effect[0].BonusMultiplier = 0.0` and no `spell_bonus_data` row, leaving raw heals at mean `982` (max `1,701`) on Rexxar versus `2,380–3,271` (max `7,599`) on live.
2. **`Accelerated Recovery` instant heal (`804500`) could not crit**:
   - Live logs show `9.9%–26.3%` crit rates (`Mothlight 26.3%`, `Aureoleomega 22.8%/24.6%`, `Wandle 19.7%`, `Supercourge 9.9%`); `Spell.dbc` has `AttributesEx2 = 0x0`. The `1.80x` ratio (`0.15 * 15 * 0.80`, Chronomancer ADR `0034`) remains accurate on live.
   - Previously, `ApplyTimeContracts` set `SPELL_ATTR2_CANT_CRIT` on `804500` (`0 / 1,573` crits on Rexxar).
3. **`Infinite Shield` (`520458`) used `0.25 * BH` and `887010` (`-20%`) instead of `190 + 0.28 * SP`**:
   - Live self-only heals (`Supercourge`, log `451`, `BH = 443`, `SP = 224`) shift by `+17.0` exact on `+60 SP` (`60 * 0.28 = 16.8`, `190 + 0.28 * 224 = 252.7 -> 253`), and `Eana` (log `530`, `+6%` taken mod) shifts by `+18.0` exact (`60 * 0.28 * 1.06`). Raw `Spell.dbc` for `520458` states `${$m1+0+$SP*.28}`. Crits and target healing-taken modifiers apply normally.
   - Live log `514` confirms `887010` (`-20%`) did not apply to `520458` (`Proletariada` dropping `+80 SP` changes `520458` from `523` to `500`, `-23` vs `80 * 0.28 = 22.4`), whereas other caster `SPELL_AURA_MOD_HEALING_DONE_PERCENT` modifiers did apply proportionally: Ragnaros `Unbearable Heat` (`2108639`, `-7%` per stack) reduced `Proletariada`'s `422 / 446 / 500 / 523` heals to `244 / 258 / 290 / 303` at `6` stacks (`0.58x`) and `216` at `7` stacks (`0.51x`).
   - Previously, `rev_20261105_60` loaded `spell_bonus_data (520458, 0.25)` and `887010` applied `-20%`.

### Artificer (DPS) and shared modifier stacking

4. **`Singularity Core` (`804437`) added bogus `sp * 0.25f + rap * 0.12f` flat damage**:
   - Live Artificers show pure `50%` normalized wand damage (`Wandle` Ragnaros `0.464x` of `560134`, `+100 RAP = +14.3`, `+60 SP = +0.7`; `Aeliny` Baron Geddon `0.503x`, `5.1%` of DPS).
   - Previously, `chronomancer_time_scaling` added `sp * 0.25f + rap * 0.12f` with `AscensionFlatAfterWeaponPercent = true` (`Big` Azuregos on Rexxar: `1.29x` of `560134`, `23.9%` of DPS).
5. **`SPELLMOD_DAMAGE` multiplied instead of adding on `Shatter Echo` (`804503` chain) and `Ripple` (`806298`)**:
   - On live `Shatter Echo` (`572417` / `807953`), adding `30%` Pulse Driver + `20%` Conduction Burst (via `Singularity Core`) on top of `5` Echo Fragments (`+200%`) + `30%` Hyperwand (`3.30x` -> `3.80x`) yields `3.80 / 3.30 = 1.152x` (`Aeliny` Baron Geddon `1.161x`, `Clockclunt` `1.177x` — or `3.50 / 3.00 = 1.167x` without Hyperwand), versus multiplicative `1.30 * 1.20 = 1.560x` (total `3.00 * 1.30 * 1.30 * 1.20 = 6.084x` instead of `3.80x`, `1.60x` over).
   - On live `Ripple` (`806298`), adding `5` stacks of `Cadence` (`+50%`) on top of `19` stacks of `806297` (`+152%`) yields `3.02 / 2.52 = 1.198x` (`Mothlight` `1.196x`, `Aureoleomega` `1.177x`), versus multiplicative `1.500x`.
6. **`Thread of Eternity` explosion (`572168`) and `Hasty Strike` (`803706`) double-dipped caster PvE Power**:
   - Live ratios are exact copies (`Crankin` log `202`: `572168 / 520707 = 0.50000`; `Chronocoeur` log `541`: `803706 / trigger = 0.2998` and `0.2993`), while target damage-taken debuffs still apply. On Rexxar (`Big`, PvE Power `495` = `1.2475x`), `572168 / 520707` reached `0.6233`.
7. **`Splitting Time` (`555731`) proc missing on `Artificer's Wand` (`561064`) hits**:
   - Post-August 1 live logs show `555731` proccing on `~27–37%` of `561064` hits when `706130 Splitting Time` is learned (`Cindyrella`, log `302`, without `706130`, had `0 / 64` procs). `555733 Splitting Time SLS Passive` carries `ProcChance = 33`, and `555731` uses stock `Spell.dbc` (`DmgClass = 1 MAGIC`, `1.5x` crit, `75% BASE_ATTACK` melee weapon + base).
8. **`Wand of Time` (`520175..520707`) lacked `3.0 / 3.5` Spell Power scaling on `Effect[1]`**:
   - Across Time healers (lvl `18` to `60`, near-zero RAP, no Artificer talents) and Artificers, `Effect[1]` scales at `3.0 / 3.5 = 0.857143` SP (`Aeliny` Baron Geddon `3,522` vs predicted `3,501`; `Eana` `0.87`; `Aureoleomega` `0.85–0.87`). Previously `Effect[1].BonusMultiplier = 0.0`.

### Proven non-bugs (unchanged)

`561064` vs `560134` ratio, `804500` base `1.80x` ratio (ADR `0034`), `560131 / 560132 Pierce the Time` (`0` live events), `574308 Wand Expert`, `806201 Discovery`, `887010` (`-20%` heal), `887055` (`+21%` Artificer PvE), `560355 Renewal`, `560374 Protection`, `572360 Correct the Mistake`, and `706102 Carbon Dating`.

## Decision

Keep all changes SQL-free (matching ADR `0049` precedent so CI does not require `sql-change-authorized`):

- **`src/server/coa/AscensionChronomancerTime.cpp`**: remove `AscensionFlatAfterWeaponPercent = true` on `SingularityCoreTrigger` (keeping `RangeEntry`), remove `chronomancer_time_scaling` and its registration, remove `SPELL_ATTR2_CANT_CRIT` on `RapidAccelerationHeal`, set `AscensionInheritsPowerScaling = true` on `ThreadFluxEmitterExplosion`, and set `Effects[EFFECT_1].BonusMultiplier = 3.0f / 3.5f` on `WandOfTime` ranks.
- **`src/server/coa/AscensionChronomancerTalents.cpp`**: set `AscensionInheritsPowerScaling = true` on `SPELL_HASTY_STRIKE`, and add `chronomancer_splitting_time_proc` (`ALLSPELLHOOK_ON_HIT_RESULT`, no `!spell->IsTriggered()` guard because `561064` is triggered by periodic aura `561357`) rolling `555733->ProcChance` (`33%`) on every non-missed damaging `561064` hit when `706130` is active to cast `555731`.
- **`src/server/coa/AscensionChronomancerSecondary.cpp`**: set `Effects[EFFECT_0].BonusMultiplier = (1.5f / 3.5f) * 1.88f` on `SPELL_RIPPLE_HEAL`; set `SPELL_ATTR3_IGNORE_CASTER_MODIFIERS` on `SPELL_INFINITE_SHIELD_HEAL` (aura `16255` uses `SPELL_AURA_MOD_CRIT_PCT`, so crit suppression still works and `Unit::SpellDoneCritChance` still rolls crits) and register `chronomancer_infinite_shield_heal` (`ALLSPELLHOOK_ON_CALCULATED_TARGET`) to compute `base + 0.28 * SP * levelPenalty`, apply all caster `SPELL_AURA_MOD_HEALING_DONE_PERCENT` modifiers except `887010` (preserving BG/Arena Dampening `74411`/`74410` and raid debuffs like `Unbearable Heat 2108639`) plus `570759` and `SPELL_AURA_ASCENSION_MOD_HEALING_DONE_VERSUS_AURASTATE`, and apply `SpellHealingBonusTaken` (bypassing `spell_bonus_data 0.25` and `887010 -20%`, preserving crits, target healing-taken modifiers, and PvE Power).
- **`src/server/game/Entities/Player/Player.cpp`**: in `Player::ApplySpellMod`, add percent `SPELLMOD_DAMAGE` values strictly when `spellInfo->SpellFamilyName == 28 && (spellId == 806298 || sSpellMgr->GetFirstSpellInChain(spellId) == 804503)`.

## Deferred follow-up

Client tooltip override alignment in `coa_client_spell_description` for `520457`/`520458` (previously aligned to `0.25` + `887010` by `rev_20261209_05`, ADR `0048`) and `804438` (`Singularity Core`, `${$804437m1+$SP*0.25+$RAP*0.12}`) is deferred to a separate SQL-authorized PR so this PR remains SQL-free. Until that tooltip SQL is updated, the `804438 effect_value 804437e0 #1` (`5 -> 2`) readback remains an expected alert.

## Conformance updates

Update `apps/coa-gameplay-test/conformance/classes/chronomancer.json` and regenerate `apps/coa-gameplay-test/conformance/snapshots/chronomancer.json`:

- `520457 heal_amount`: `152 -> 190`; `heal_amount_sp`: `352 -> 470`.
- `804438 slope_core_sp`: ratio `1.0` across `+1000 SP` vs `+3000 SP` with `+3000 RAP` (`10031` effect 1) held constant in both arms (`80` trials, `parts` omitted so default `1` part, removed `stat_slope`); `slope_core_rap`: `0.22 -> 0.1`.
- `572127 paradox_shatter_ratio`: `1.25 -> 1.1786` (`1.65 / 1.40`, additive on top of 1 Echo Fragment `+40%`).
- `706071 hw_damage`: `1.3 -> 1.2143`; `hw_crit`: `1.495 -> 1.3964`.
- `706121 pd_se`: `1.3 -> 1.2143`.
- `804452 cb_core`, `cb_flux`, `cb_paradox`, `cb_aether`: `1.2 -> 1.1429`.
- `560397 cadence_ripple`: `1.1 -> 1.0385`.

Update existing scenarios `chronomancer-singularity-core-damage-12753.json`, `chronomancer-infinite-shield-heals-on-damage-11043.json`, and `chronomancer-rapid-acceleration.json`, and add focused regression scenarios `chronomancer-time-live-parity.json`, `chronomancer-artificer-live-parity.json`, and `chronomancer-artificer-pve-power-skip.json`.
