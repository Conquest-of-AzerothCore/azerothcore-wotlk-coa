# 0021. Restore Warden and Sentinel live parity mechanics

- Status: accepted
- Date: 2026-12-19

## Context

Live-versus-Rexxar combat-log comparisons for Starcaller (class 26, `SpellFamilyName == 32`) showed Warden and Sentinel
underperforming against Ascension live logs (`Anyndra`, `2026-09-02-01.30.27 WoWCombatLog.txt`) and Rexxar logs
(`La Pur` fight `39428`, `Faust` fights `38277`/`38414`, `Lassa` fight `39391`). Investigation isolated five defects,
all within `src/server/coa/AscensionStarcaller*.{h,cpp}` with no core-engine or SQL edits:

1. **Warden's Precision (`680213` -> `680214`) lost blades on reapply and starved during rapid Mandate chains.**
   - `La Pur` (`39428`) recorded 120 `Warden's Blade` (`806816`) completions but only 101 `Warden's Precision`
     (`680214`) completions (0.84 per cast vs 2 expected).
   - First, `aura_ascension_starcaller_lifecycle::Apply` never reset `_ticks = 0` on reapply, and `680213` lives on
     the enemy target rather than the caster, so any refresh after tick 1 left only 1 tick remaining.
   - Second, `AuraEffect::CalculatePeriodic` (`SpellAuraEffects.cpp:753-755`) sets `resetPeriodicTimer = true` on
     reapply for all non-DoT periodic auras, including `680213`'s `SPELL_AURA_PERIODIC_DUMMY`. Rapid `Shadowsong's
     Mandate` procs (`100-400 ms` apart) pushed `m_periodicTimer` back to `499 ms` on every refresh (`La Pur`
     `225571..226573`: `1002 ms` gap with 0 ticks across 3 casts). Live Ascension `Anyndra`
     (`2026-09-02-01.30.27`) shows 173 same-target `680214` intervals with median `503 ms` and minimum `396 ms`,
     confirming the periodic timer keeps running across refreshes while the 2-tick budget resets.
2. **Aspect of the Warden (`801128` -> `801129`) and Aspect of the Huntress (`805356` -> `805357`) ignored
   `SPELLMOD_ALL_EFFECTS` modifiers.**
   - Both `801128` (`Effect[0]` base `99`, `100%`) and `805356` (`Effect[0]` base `24`, `25%`) are scaled by
     `Aspect Mastery` (`704389`/`572416`, `+10%`/`+20%`) and `Moonblessed Aspects` (`706232`, `+15%`).
   - Because `801129` and `805357` belong to `StarcallerCopies` (`SPELL_ATTR3_IGNORE_CASTER_MODIFIERS`),
     hardcoding `damage + manaBonus` and `damage / 4` dropped up to `+35%` damage on `801129` (additive
     `SPELL_AURA_ADD_PCT_MODIFIER`: `+20%` + `+15%`; `La Pur` `39428`: `214099` damage across `250` hits).
3. **Starfire Barrage (`802682`) missed all five scripted `Starfire Shot` (`801978`) modifiers.**
   - `802682` promises *"Scales with modifiers to Starfire Shot."* Native DBC masks (`0x800`) already reach `802682`,
     but five script checks tested `Named(info, 801978)` only: `Lunar()` (`500205`), `BurningBonus()` (`707751`;
     `Faust` showed Starfire Shot `60.2%/66.7%` crit vs Barrage `22.4%/27.0%`), `OnSpellHitResult` (`500205` Burn
     `561122`), `OnSpellHitResult` (`504006` `680811` and `704740` free `680220`; `Faust` `38414` had `0` procs on
     `67` Barrages), and `OnSpellCast` (`707639` `807673`).
4. **Over-broad `State(player).event = true` blocked legitimate secondary proc chains.**
   - Holding `State(player).event = true` across synchronous follow-up casts inside `OnSpellHitResult` blocked
     `StarcallerEvents` procs (`801145` `Astral Blessing` CDR, `560440` `Enduring Moon`, `504786`, `801231`,
     `706575`, `561022`, `804733`, and `805439`) on `Warden()`'s synchronous `805511` (`Warden's Strike`),
     `520481`'s synchronous `805548` (`Arrows In The Night`), and `704740`'s free `680220` synchronous
     `OnSpellCast` `MarkedHeal` (`704232` -> `804733`). Restoring `State(player).event = old` around the delayed
     missile launches (`805439`'s `805508` and `704740`'s `680220`) also keeps cast-phase hooks consistent.
5. **Trueshot (`520590`/`520737`/`520738`/`520739`) aborted mid-cast when its Scattered Star expired.**
   - Mirroring commit `ace89542fd` for `Starfire Shot`, all four ranks carry `TargetAuraSpell = 804378`, which
     `Spell::_cast` re-checks on completion (`CheckCast(false)`).

### Ruled Out (Verified Unchanged)

- `804995` Scattered Star formula, `574348` Celestial Shot, and `804716` immediate tick match live `Anyndra`
  within `1%`.
- `680813` Lunar Amplification (`ta=6`), `680214` school mask stripping (`SpellMgr.cpp:3976-3978`), `680775` Wrath of
  the Moon crit damage hook (`Unit.cpp:1842`), and `805563` Astral Blade crit rate (~`15%` live vs `14.8%` Rexxar;
  in-combat weapon swaps reduce vanilla `CreatureVictimCritModifier` via weapon skill).
- `801978` tracker counter `572318` (must not increment on `802682`), `802682` `TargetAuraSpell` (none), and `801977`
  flat override in `Contracts.cpp:319` (must not replace `802682`'s coefficients).
- `800510`/`803887`/`803888` (`Aspect of the Stars`) and `801123` (`Aspect of the Cosmos`).
- `SPELLMOD_ALL_EFFECTS` scaling `805356` Effect[2] (`-25%` -> `-33%` damage done) when `572416` and `706232` are
  learned: pre-existing DBC/engine interaction left untouched.

## Decision

1. Reset `_ticks = 0` for `680213` in `aura_ascension_starcaller_lifecycle::Apply` before the `GetTarget() != player`
   return, and preserve `m_periodicTimer` (when `0 < timer < eff->GetAmplitude()`) across refreshes in
   `AscensionStarcallerAbilities.cpp` `OnSpellCast`.
2. In `AscensionStarcaller::Aspect`, compute `801128` as `uint32(uint64(damage) * percent / 100) + manaBonus` and
   `805356` as `uint32(uint64(damage) * uint32(std::max(0, Amount(id, 0, player))) / 100)`. Keeping `25` yields exact
   equality with `damage / 4`.
3. Add `AscensionStarcaller::IsStarfireShot(SpellInfo const*)` matching
   `Named(info, 801978) || (info && info->Id == 802682)` and use it at the five scripted sites listed above while
   leaving `572318` unchanged.
4. Add `bool mandate = false;` to `StarcallerState` to block both 1-hop (`805439 -> 805508 -> 805439`) and 2-hop
   (`805439 -> 805508 -> 805511 -> 805439`) Mandate self-loops while preserving `GetTriggeredByAuraSpellInfo()` and
   `GetEffect(EFFECT_2)` inside `case 805439:` (`tools/coa_proc_audit.py:877-883`). Because `805508` has a missile
   flight time (`Speed = 50`), also propagate `805508`'s `GetTriggeredByAuraSpellInfo()` (`805439`) on hit to
   `Warden()`'s `805511` (`State(player).mandate = true` and `triggeredByAura = player->GetAuraEffect(805439,
   EFFECT_2)`).
   Temporarily restore `State(player).event = old;` around `805439`'s `805508`, `Warden()` when
   `player->HasAura(801128)`, `704740`'s free `680220`, and `520481`'s `805548`.
5. Clear `TargetAuraSpell` on `Any(info, {801978, 520590})` in `ApplyContracts` and enforce `804378` under `strict`
   in `OnSpellCheckCast`.

## Consequences

- Five deterministic gameplay regression scenarios cover each fix:
  - `starcaller-wardens-precision-reapply-ticks.json`
  - `starcaller-aspect-warden-huntress-mastery.json`
  - `starcaller-starfire-barrage-starfire-modifiers.json`
  - `starcaller-proc-chains-mandate-warden-focus.json`
  - `starcaller-trueshot-survives-star-consumption.json`
- No shared core-engine or SQL files are modified.
