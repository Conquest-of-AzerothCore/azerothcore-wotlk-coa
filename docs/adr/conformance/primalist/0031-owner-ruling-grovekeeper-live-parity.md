# 0031. Owner ruling: Grovekeeper Primalist live-parity damage and support fixes

- Status: accepted (provisional number, numbered at merge)
- Date: 2026-12-19
- Owner rulings: A1 (Hammer of Life / Ancient of War), A2 (Boulder Dash / Earthquake)
- Supersedes: Primalist ADR 0003 for Boulder Dash (`500693`) only; Primalist ADR 0004 for Earthquake (`520412`/`520745`) only

## Context

Production combat logs (`coa-logs` fights `38761`, `38762`, `38932`, `38990`) reported excessive Grovekeeper Primalist (class 31, spec 58) damage and degraded support utility compared with Ascension live combat logs (`~/Projects/coa-log-history`, Logs 111, 123, 124, 179, 180, 183, 217, 221, 242, 266, 269, 277):

1. **Primordial Earth (`806536`)** had `Cooldown = 0` in `spell_proc`, spawning one Spirit of Life per simultaneous AoE crit. Live logs (660/660 matched spirits in Log 183; Log 242 Boulder Dash 43 crits to 19 spirits) show a 250 ms ICD.
2. **Lesser Spirit Charge (`572830`)** could critically strike (70.1% crit on production, 49.4% of DPS in fight `38990`). Live logs show 0 crits across 5,196 damage hits and 3,321 heals (0.00%).
3. **Hammer of Life (`803973`)** had `Cooldown = 0`, used `EFFECT_0` (20%) for both heal and damage, and `primalist_ancient_war_metadata` rewrote Ancient of War (`504222`) `EFFECT_1` from `SPELL_AURA_ADD_FLAT_MODIFIER` (+30) to `SPELL_AURA_ADD_PCT_MODIFIER` (+30%, giving 26%/26%). Live logs show a 100 ms ICD (2,608 procs across Logs 183, 242, 266), 20% heal (`806073`) / 30% damage (`807651`) baseline (`Bigormac` Log 242), and 50% heal / 30% damage during Ancient of War (`Gromi` Log 183). Live Log 242 also confirms `807651` scales with target magic damage-taken debuffs, so `AscensionInheritsResolvedAmount` is intentionally not set.
4. **Neptulon's Wrath (`807467` / `537250` -> `537252`)** procced from triggered `Boulder Dash` (`500693`) and `Wildclaw (Offhand)` (`504240`) because those spells carry `SPELL_ATTR3_NOT_A_PROC` to keep Hammer of Life and Primordial Earth working. Live logs show 0/556 `500693` hits and 0 `504240` hits proccing `537252`.
5. **Grove Guardian (`503721` -> `505208` / `504824`)** lost its 20-second `DynObjAura` after tick 1 (+5s) in nearly every raid/dungeon cast because `505209` and `504825` carry `RangeIndex = 3` (20 yd from caster) and `505209` failed `Unit::_IsValidAssistTarget` on untargetable/immune friendly minions; passing `triggeredByAura` triggered `Spell.cpp:3718` (`SetDuration(0)`).
6. **Boulder Dash (`500692` / `500693`)** scaled with `1.0 * SP` and `0.5 * AP` and used the stock 10-target cap. Four live measurements (`Bigormac` 242, `Gromi` 217, `Gromi` 183, `Dother` 183) show `0 SP`, `0.30 * AP`, and a 6-target AoE damage cap.
7. **Earthquake (`520412`..`520745`)** scaled with `0.30 * SP` and `0.15 * AP`. Live logs across 22 recordings show base damage only (`0 SP`, `0 AP`).

## Decision

- `rev_20261219_01_primalist_grovekeeper_live_parity.sql`:
  - `spell_proc`: `806536` `Cooldown = 250`, `803973` `Cooldown = 100`.
  - `spell_bonus_data`: `500693` explicit `(0, 0, 0.3, 0)`, `520412` explicit `(0, 0, 0, 0)` (explicit zeros block default fallback).
  - `spell_script_names`: bind `500693` to `spell_ascension_boulder_dash_damage`, and `504824` / `505208` to `aura_ascension_grove_guardian_pulse`.
- `AscensionPrimalistLifeSpirit.cpp`: add `primalist_life_spirit_metadata` setting `SPELL_ATTR2_CANT_CRIT` on `572830` (family 37).
- `AscensionPrimalistAncientWar.cpp`: remove `primalist_ancient_war_metadata` so `504222` `EFFECT_1` keeps its native DBC `SPELL_AURA_ADD_FLAT_MODIFIER (+30)` on `SPELLMOD_EFFECT1`.
- `AscensionPrimalistSecondary.cpp`: split `aura_ascension_hammer_of_life::Proc` so `EFFECT_0` (`20%` base, `50%` under `504222`) drives `806073` heal (keeping `~TRIGGERED_DISALLOW_PROC_EVENTS`) and `EFFECT_2` (`30%`) drives `807651` damage (`TRIGGERED_FULL_MASK`).
- `AscensionPrimalistNeptulonWrath.cpp`: reject `500693` and `504240` inside `aura_ascension_neptulon_wrath::Check`.
- `AscensionPrimalistGrove.cpp`: set `RangeEntry = SpellRange 13` (`Anywhere`) on `505209` and `504825`, add `SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_ASSIST_IMMUNE_PC` on `505209`, and add `aura_ascension_grove_guardian_pulse` (`EFFECT_1` `OnEffectPeriodic`) calling `caster->CastSpell(target, triggerSpell, TRIGGERED_FULL_MASK)` without `triggeredByAura`. Omitting `triggeredByAura` is an accepted trade-off that shifts `504825` PvP DR from `DIMINISHING_ROOT` to `DIMINISHING_CONTROLLED_ROOT` (`Spell.cpp:3263` -> `SpellMgr.cpp:304-305`) while keeping root DR active and preventing `Spell.cpp:3718` from terminating the persistent `DynObjAura`.
- `AscensionPrimalistBoulder.cpp`: add `spell_ascension_boulder_dash_damage` capping `500693` damage at 6 targets, compensating for stock `Spell.cpp:8826` 10-target reduction when `m_UniqueTargetInfo.size() > 10`.
- `Unit.cpp`: remove `case 500693:` from `UsesPrimalistNatureSpellPower` (strictly family 37 only; Tier 1 under ADR 1705).

## Consequences

- `primalist.json` updates 11 expectations (`803973 dmg_share_20`, `504222 hammer_heal_boost` / `hammer_dmg_boost`, `500692 damage_base` / `damage_ap` / `damage_sp_magic_aura`, `520745 damage_base` / `damage_sp` / `damage_ap`, `560510 earthquake_amp_control` / `earthquake_amp`), and `snapshots/primalist.json` is regenerated.
- Existing Primalist scenarios expecting 2 Hammer of Life procs per Wildclaw cast or Boulder Dash Nature SP scaling are updated to the live 100 ms ICD (with Wildclaw offhand `504240` firing first and taking the ICD) and `0 SP` / `0.30 AP` contract.
- New regression scenarios cover Primordial Earth 250 ms ICD, Lesser Spirit Charge 0% crit, Hammer of Life 100 ms ICD + 20%/30% -> 50%/30%, Neptulon's Wrath exclusions, Boulder Dash 6-target cap (1 vs 6 and 0 SP in `primalist-grovekeeper-live-parity`, 1 vs 12 in `primalist-boulder-dash-aoe-cap`; 0.30 AP in conformance `primalist.json` `500692 damage_ap`), Earthquake 0 SP / 0 AP, and Grove Guardian full 20-second survival beyond 20 yd from caster.
- Ring of Life (`804705`) / `spell_group 2113011` is tracked separately in shared ADR 1713.
