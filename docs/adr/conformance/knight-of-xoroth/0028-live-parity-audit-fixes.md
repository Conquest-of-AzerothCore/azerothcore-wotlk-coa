# 0028. Live-parity audit fixes across War, Hellfire, and Defiance

- Status: accepted (Spell.dbc, live combat logs, and Rexxar logs, 2026-12-20)
- Date: 2026-12-20

## Context

A full forensic audit of Knight of Xoroth (class 17, `CLASS_FLESHWARDEN`, `SpellFamilyName == 23`) across War (spec 18), Hellfire (spec 16), and Defiance (spec 17) compared `Spell.dbc` (`/srv/coa/server-data/dbc`, confirmed 0 diffs vs `ascension-final-2026-09-03` and `ascension-last-live-patch-T`), server C++, Ascension live logs (`~/Projects/coa-log-history`), and Rexxar logs (`coa-logs` MCP). Thirteen concrete defects caused severe over-performance and under-performance.

### Over-performance defects (1–7)

1. **Permanent zero-duration auras (`Unleash Pestilence 801002`, `Skulltaker 800168`–`803900`, `Burning Blade 524919`)** — All three have `DurationIndex = 0` in `Spell.dbc`. In live logs, `801002` had 275 casts / 0 `SPELL_AURA_APPLIED`, Skulltaker had 680+ casts / 0 `SPELL_AURA_APPLIED`, and `524919` had 7,277 hits / 0 `SPELL_AURA_APPLIED`. On Rexxar, they stayed permanently applied (`Xaphan` 39721: `801002` `94.0%`, Skulltaker `100%`; `Startrader Paulus` 41371: `99.6%`; `Desdemona` 40710: `97.7%`; `524919`: `99.4%`). `Suffuse (801064)` and `Soul Furnace (706759)` do apply on live and were left untouched.
2. **Missing `AscensionInheritsResolvedAmount` and `AscensionInheritsPowerScaling` on `XorothCopies` (`681206, 680204, 704974, 802608, 802620`)** — `Unit.cpp` only exempted `SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS` in limited paths, allowing copied damage to double-dip target damage-taken modifiers, and `AscensionPvePower.cpp`/`AscensionPvpPower.cpp` only exempt player-cast spells when `AscensionInheritsPowerScaling` is set. `AscensionInheritsResolvedAmount` is enabled for `id != 681206` so Gore's self-heal HoT (`681206`) still honors healing-taken modifiers (e.g., Mortal Strike `-50%`), `Unit::SpellHealingBonusTaken` exempts `680204` (`Gorged` health leech) so its heal half also honors healing-taken modifiers while its damage half stays resolved, and all `XorothCopies` set `AscensionInheritsPowerScaling = true`. On live (`Xokgib` 230), `Hellfire Explosion (802620)` equals exact `50.00%` of `Hellmaw` periodic damage (0 crits / 290 hits); on Rexxar (`Desdemona` 40710), it hit `1.37x–1.77x` (`4,782` on `6,972`, max `9,725`), and `Gorged (680204)` (`Garil` 39175) double-dipped `1.287x` (`2.574x` instead of `2.0x`).
3. **`Gorged (680204)` N² re-trigger on AoE `Brimstone Bludgeon (520005)`** — `AscensionXorothAbilities.cpp` never guarded against re-triggering on subsequent targets of the same AoE cast (using a separate guard key `680204` so `680203` remains set until `ConsumeSelected` consumes the 3 Gorged stacks in `OnSpellCast`). Live (`Doritoes` 123, 22 bursts) fires once per cast; Rexxar (`Garil` 39175) fired 5 separate triggers for 23 hits (~180,000+ damage in 5 ms).
   - *Note on `Gorged` multiplier*: On live `Doritoes` 123, `680204` heals were ~`0.91x–1.33x` of `Brimstone Bludgeon` and `dmg0` was armor-mitigated physical (`0.46x–1.04x`). Because the tooltip explicitly states "leech an additional 200% of the damage dealt by it from up to 5 enemies" and existing conformance checks enforce `2.0x` per enemy (`10.0x` for 5), the `damage * 2` multiplier is kept unchanged.
4. **`Decimation (524913)` multiplied total crit damage instead of crit bonus** — `Spell.dbc 524913 Effect[1]` is `ADD_PCT_MODIFIER +100% SPELLMOD_CRIT_DAMAGE_BONUS`. Live (`Castard` 271 & 276, `2026-09-01/02`) shows `~3.3x–3.45x` non-crit (`~1.48x` normal crit) on `Avatar of Hakkar` and `Shade of Eranikus`. The old code multiplied total damage by `2.0x` (`1.25x` PvP), producing `4.0x–4.4x` non-crit.
5. **`Implosion (524897)` summoned `1 + fire` instead of `fire` Hellfire Imps** — `Spell.dbc 524897 Effect[0]` has `BasePoints = -1, DieSides = 1` (`0` base) plus `704217 Effect[1] = 1` per Demonfire. Live (all 4 Defiance tanks, 306 casts) summoned `DF=3..6 -> 3..6` imps (`max 6`).
6. **`Firebolt (800444)` could critically strike** — Live recorded 0 crits / 29,855 hits (`0.00%`); Rexxar (`Trasrem Poignebronze` 40675) recorded 30 / 219 crits (`13.7%`).
7. **`Hellfire Imp (50301)` melee damage ~2.7x–3.4x too high** — `Creature::CalculateMinMaxDamage` multiplied `weaponDamage` by `attackSpeedMulti = 2.0` (`BaseAttackTime = 2000`) and added native creature `AP / 14`. Live `Imp / player` melee ratio was `0.34x–0.45x` across all 4 Defiance tanks (`Gromikox` `167/424`, `Somepercs` `72/212`, `Dakonasse` `63/154`, `Glayna` `50/111`); Rexxar `Trasrem` averaged `403` (`1.13x–1.35x`).

### Under-performance defects (8–13)

8. **Missing Hellfire summon tuning aura `887094`** — `Spell.dbc 887094` (`MaxLevel=60, BaseLevel=10`) defines `Effect[0] = 190/341` (`RealPointsPerLevel = 0.75`, truncated by `SpellEffectInfo::CalcValue` as `int32(50 * 0.75f) = +37%` PvE at L60) and `Effect[2] = 190/322` (`RealPointsPerLevel = 0.10`, `+5%` PvP at L60), matching Houndmaster `887093` as a pet-applied tuning aura. Rexxar `Desdemona` 40710 showed `Greater Imp 561041` at `385/152` vs player `560817` at `527/213` (`385 * 1.375 = 529`).
9. **`Hellfire Embers (807669)` excluded `Greater Imp (510100)`** — `Spell.dbc 807669` uses `eff=190`. Live (`Xokgib` 230) showed `+30.0%` on `Greater Imp` Fire spells above 80% HP (`Burst` `939->1221`, `Burning Slap` `777->1011`, `Imp Rush` `782->1017`, `Unleash Apocalypse` `1772->2304`).
10. **`Doom (802608)` divided tick damage by `ticks` (`4`)** — `Spell.dbc 802608 Effect[0]` has `EffectDamageMultiplier = 0.08`, and live (`Xokgib` 230) shows exact `8%` of swing damage per tick per stack (`475->38`, `475+474->74`, `659->52`).
11. **Missing owner Hit & Expertise inheritance (`61017`) on `510100`, `50301`, `50375`** — Rexxar showed heavy misses (`Ksiedzu Parowa` 31588: 37 melee / 21 `Imp Rush` / 9 `Burst`; `Trasrem` 40675: 69 Imp melee). `spell_generic.cpp` already scales Rage owners via `m_modMeleeHitChance`.
12. **`Burning Blade (524920)` consumed charges on non-crit melee attacks** — Live (`Doritoes` 123: `12, 12, 12, 12, 12, 11` crits per 12-charge window ignoring `12–47` non-crits; `Castard` 276: ignoring `12–90` non-crits) consumes charges only on melee crits.
13. **`Hellfire Abyssal (50375)` melee ~3.3x too low and missing `Firebolt (800444)`** — Live (`Gromikox` 266, `Somepercs` 246) shows `AbyM / ImpM = 548/167 = 3.28x` and `234/72 = 3.25x`, and simultaneous same-target `AbyFB / ImpFB` ratios of `2.53x–2.62x` (`Gromikox`) and `2.28x–2.34x` (`Somepercs`), consistent with `3.25x` melee and `2.4x` Firebolt. `AscensionXorothSummons.cpp` also omitted casting `562029` on `50375`.

### Verified non-bugs (left unchanged)

- `Skulltaker` (`1 + 1.0 * fire`, see ADR 0027), `Warbringer` (`1 + 0.18 * fire`), and `Flames of Xoroth` (`1 + 0.50 * fire`) Demonfire scaling match live logs.
- `Gorged` single-target `leech_cap_5 = 10.0` remains unchanged because setting the `680204` guard key on the first hit still executes the full 5-target loop for that hit.

## Options

1. Apply partial patches only to War or Hellfire.
2. Fix all 13 proven defects together with updated conformance expectations, snapshot digests, and focused regression scenarios for all three specs.

## Decision

Apply all 13 proven fixes in one coordinated change:

- `src/server/coa/AscensionClassTuningData.h`: add `{ 887094, 17, 16 }` to `SummonEntries`.
- `src/server/game/Entities/Unit/Unit.cpp`:
  - Apply `Decimation (524913)` in `CalculateSpellDamageTaken` after `ApplySpellMod(SPELLMOD_CRIT_DAMAGE_BONUS)` (`+100%` PvE / `+25%` PvP to `crit_bonus` for `Skulltaker` and `Warbringer` chains, both verified `DmgClass = 2`, `Speed = 0.0`).
  - Include `887094` alongside `887093` in `GetAscensionNormalTuningDamageMultiplier` and `GetAscensionPvpTuningDamageMultiplier`.
  - Exempt `680204` (`Gorged` health leech) from the `AscensionInheritsResolvedAmount` early return in `SpellHealingBonusTaken` so its leech heal still honors healing-taken modifiers while its damage remains resolved.
- `src/server/coa/AscensionXorothContracts.cpp`:
  - Set `AscensionInheritsResolvedAmount = id != 681206` (preserving healing-taken modifiers on Gore's HoT `681206`) and `AscensionInheritsPowerScaling = true` on `XorothCopies`.
  - Remove bogus zero-duration auras on `801002` (`E0` dummy, `E1`/`E2` zeroed), all 9 `Skulltaker` ranks (`E1` rewritten to zero-value `SPELL_EFFECT_DUMMY` with `SPELL_AURA_NONE` so no aura is applied while `Effects[1]` remains valid for `spell_effect_value` checks), and `524919` (`E0` zeroed).
  - Add `SPELL_ATTR2_CANT_CRIT` on `800444`, scale `800444` by `2.4f` for `50375`, and include `510100` in `807669`.
  - Rewrite `887094` `Effect[1]` (a 0% no-op `ApplyAuraName = 87` effect) to `SPELL_EFFECT_APPLY_AURA` / `SPELL_AURA_DUMMY` so the owner holds `887094` like Houndmaster `887093` while `Effect[0]` and `Effect[2]` mirror via `190` onto `Greater Imp (510100)`.
  - Clear `SPELL_ATTR0_PASSIVE` on `562029` (`Defiance Pet Aura`).
- `src/server/coa/AscensionXorothAbilities.cpp`: remove the total-damage multiplier for `524913`, guard `Gorged` with separate per-cast script-value key `680204` (`!spell->GetScriptValue(680204)` / `SetScriptValue(680204, 1)`) so `680203` remains set for `ConsumeSelected`, and summon `fire` imps for `Implosion (524897)`.
- `src/server/coa/AscensionXorothEvents.cpp`: unify `800443`/`562029` proc checks with an `autoAttack` guard so delayed `Firebolt (800444)` projectiles cannot self-proc, consume `Burning Blade (524920)` only on melee crits, and compute `Doom (802608)` tick value using `Effects[EFFECT_0].DamageMultiplier` (`0.08f` fallback).
- `src/server/coa/AscensionXoroth.cpp` and `src/server/coa/AscensionXorothSummons.cpp`: apply `61017` to `510100`, `50301`, and `50375`; apply `562029` via `player->AddAura(562029, me)` and `SetCreatorGUID` to `50375`; zero `UNIT_MOD_ATTACK_POWER` / `UNIT_MOD_DAMAGE_MAINHAND` `BASE_VALUE` and scale `50301` (`perSwing = level * 0.25 + AP * 0.105`) and `50375` (`* 3.25`) divided by attack speed.

## Consequences

- `apps/coa-gameplay-test/conformance/classes/knight_of_xoroth.json`: updated `Decimation` (`[144]` Skulltaker: `2.0 -> 1.5`, `parts: 4 -> 6`; `[299]` Warbringer: `2.0 -> 1.5`, `parts: 3 -> 5`), `Implosion` (`[361]`–`[363]`: `2/2/4 -> 1/1/3`), removed bogus `target_auras: [[800168, 1]]` from `Boundless Fury (704954)` (`[288]`) and `Knight of Pestilence (704981)` (`[395]`), updated `Stoke the Flames (704973)` `fire_copy` (`[351]`: `expected: 0.324 -> 0.3`, `tolerance: 0.0162 -> 0.015`), and updated `Hellfire Reprimand (706565)` `trial_excluded_reason` to cite the `autoAttack` guard, with class-17 snapshot digests regenerated (`apps/coa-gameplay-test/conformance/snapshots/knight_of_xoroth.json`).
- Updated existing scenarios: `knight-of-xoroth-soul-furnace-imp-absorb-shield.json` (`1 -> 2` Demonfire stacks to match `fire` imps for the `2 x 37,500 = 75,000` shield), `knight-of-xoroth-implosion-imps-attack-13736.json` (`3 -> 2` imps at 2 DF, `relative_to: enemy_hp_after_implosion, max: -1`), `knight-burning-blade-visible-uses-5602.json` (forced crits, checks `524919` count `9` and zero lingering `524919` aura), and `knight-of-xoroth-hellfire-reprimand-firebolt-9057.json` (line 40 checks `relative_to: enemy_hp_imp_only, max: -1` because a level-11 live-parity imp dealt 30 damage instead of >= 101 against a 1,000,000 HP dummy).
- Added 3 focused regression scenarios: `knight-of-xoroth-live-parity-war.json` (also verifying Gorged `680203` stack consumption), `knight-of-xoroth-live-parity-hellfire.json`, and `knight-of-xoroth-live-parity-defiance.json` (using `Improved Scorch 22959` `+100%` spell crit taken on the target and 6 Abyssal waves for `>= 42` swings).
- Across the 66-part class-17 conformance confirmation run, the `autoAttack` guard on `800443`/`562029` restored the true `Hellfire Reprimand (706565)` proc rate to `19.96%` (`3,051 / 15,283` swings; `3,051 / 15,264 = 19.99%` excluding `800444`), exposing a pre-existing shared-harness bug in `apps/coa-gameplay-test/conformance/procs.py:299` (`entry` instead of `caster_entry` excludes only `40` of `3,051` Firebolts from despawned imps, reporting `0.1672` vs the prior `0.25 / 1.25 = 0.20` double-bug cancellation). Fixing `procs.py:299` is deferred to a dedicated conformance-tooling follow-up so this PR stays strictly scoped to Class 17.
