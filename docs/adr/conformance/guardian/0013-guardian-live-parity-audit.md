# 0013. Guardian live-parity audit (Gladiator, Inspiration, Vanguard)

- Status: accepted
- Date: 2026-12-19

## Context

Rexxar combat logs showed Guardian both over-performing (notably Gladiator burst and Vanguard bleeds) and
under-performing (notably Inspiration magic damage and Vanguard Shieldlord's Strength scaling) relative to Ascension
live combat logs (`~/Projects/coa-log-history`). Comparing server `Spell.dbc`, `src/server/coa/`, Rexxar logs
(`coa-logs`), and Ascension live logs isolated eight defects:

1. **Grand Entrance double-cast (`802871` -> `802874`)**: `GuardianLanding::Execute` in
   `AscensionGuardianAbilities.cpp` casts `802873` (slam visual, #4165) and `802874` on landing, while `802871`
   Effect[1] (`SPELL_EFFECT_ASCENSION_TRIGGER_SPELL_DELAYED` variant 193, `amp=499, bp=499`) also fired a second `802874`
   mid-air (800% weapon damage total on Rexxar `Datura` fight `39428`). Live logs (`Konkelberry`) fire exactly one
   `802874` per leap, and confirm `802874` ignores armor (`Ghamoo-ra` vs `Twilight Shadowmage`).
2. **Calculated Strike pre-cost Energy (`705341` -> `705342`)**: `spell_ascension_guardian_ability::Before` read
   Energy in `BeforeCast`, before `Spell::TakePower()` deducted Broad Sweep's or Spear Throw's cost (`Spell.cpp:4137`).
   On live (`Beastg`, `Konkelberry`), non-free Broad Sweep casts scale `705342` off remaining post-cost Energy while
   free casts under Heroism (`707822`) use the full pool, and Reprisal (`802744`) fires `705342` before `500175`
   restores Energy.
3. **Bleed rollover and taken-modifier double-dip (`706808`, `705380`, `524091`, `575831`)**:
   - `CarryBleed` in `AscensionGuardianEvents.cpp` was a local reconstruction rolling unpaid ticks forward on refresh.
     Across 540 live refreshes (`Beastg` 333, `Konkelberry` 129, `Mareguard` 71, `Hornydwarf` 7), zero rollover
     occurs; refreshes overwrite the tick amount with `floor(damage * pct / 100)`.
   - `AscensionGuardianCompletion.cpp` set `SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS` without
     `AscensionInheritsResolvedAmount`, which `Unit::SpellDamageBonusTaken` only honors for `SpellFamilyName == 18`
     (`Unit.cpp:10480`). On Rexxar (`Caliga` `39965`), `Bring Down The Hammer!` (`705380`) ticked `24.9%` instead of
     `20.0%` of the parent Heavy Blow hit. `AscensionPvePower.cpp:51-60` and `AscensionPvpPower.cpp:57` also only
     skip player PvE/PvP Power scaling when `AscensionInheritsPowerScaling` is set, causing derived hits (`803906`,
     `706808`, etc.) to double-dip equipped PvE/PvP Power (e.g. `Jeweled Halberd` `30396` grants `96` PvE Power =
     `+4.80%` in `ItemAddon.dbc`). Additionally, `803906` kept `SpellFamilyFlags[2] = 2048` (allowing
     `ApplyEffectModifiers` to reapply Centurion Strike modifiers) without `SPELL_ATTR3_SUPPRESS_CASTER_PROCS`
     or `SPELL_ATTR3_ALWAYS_HIT` (live logs show 0/1,674 miss/dodge/parry/block on `803906`).
4. **Centurion Strike (Polearm) (`802738` -> `803906`)**: `AddGuardianCenturionPolearmTargets` added cleave targets
   directly to `802738`, causing extra independent crits, Deadly Blow procs, and Favor stacks, while dealing raw
   `Unit::DealDamage` as `802738` on the primary target. Live logs (`Beastg`, `Konkelberry`, `Impenetrable`,
   `Sporkling`) show `802738` hits only the primary target and then casts `803906` (`TARGET_UNIT_CONE_ENEMY_54`,
   radius index 14 = 8 yd) with the exact resolved primary damage, hitting 204/204 surviving primary targets and
   enemies behind them under the standard 10-target AoE cap, with no crit, no miss/dodge/parry/block, and no
   follow-up procs.
5. **Glory periodic Axe/Mace spam (`92106`)**: `92106` Effects 1 and 2 periodically cast `542238` (+100% crit and
   +25% crit damage on Centurion Strike) and `542265` (-50% armor on Centurion Strike) every 10 seconds regardless
   of equipped weapon (`Datura` held them 62% of the time with a polearm on Rexxar vs 0 applications on live).
   `PrepareAscensionClassMechanicsCast` already applies and removes `542238`/`542265` per equipped weapon on cast.
6. **Echoes of War AoE echo multiplication (`801778` -> `575831`)**: `ApplyGuardianEcho` echoed every target hit by
   an AoE spell instead of consuming the echo on the first valid target hit. Across 1,768 live hits (`Tankcoeur`,
   `Evolution`), AoE casts echoed only once.
7. **Ballads, Echoes of War, and Inspiring Presence partial resists**: Ballad of the Conqueror (`801776`,
   `501068`–`501074`, `574340`) and Ballad of the Dragonslayer (`801772`, `501066`–`501067`, `572717`–`572719`,
   `574341`, `574363`–`574364`) state "ignoring resistances" in their tooltips. Live logs show 0 resists across
   5,263 Ballad hits, 1,768 `575831` hits, and 912 `573275` hits (`Evolution`, `Tankcoeur`, `Swify`, `Plopyi`), while
   Rexxar logs (`Wes Craven` `38996`, `Bruenor Battlehammer` `38990`) lose 9%–15% to partial resists.
8. **Shieldlord's Strength Stamina scaling (`803738` -> `807794`)**: `DynamicAmount` used a local-policy guess of
   `0.2f * Stamina`. Live `Mareguard` (`2026-08-24` UBRS) logs show `Heavy Blow` and `Hammer of the Law` gaining
   `+550..770` raw flat damage after Shieldlord's Strength is active on identical mobs while `Broad Sweep`, `Ram`,
   `Pulverize`, and auto-attacks remain unchanged, calibrating the multiplier at `~1.0x` Stamina.

## Options

- Keep local reconstructions from `docs/coa/guardian-completion.md`. Rejected: contradicts live combat logs on all
  eight points.
- Use `AscensionIgnoreAbsorbAndResistance` on Ballads, `573275`, and `575831`. Rejected: that flag also bypasses
  absorb shields (`Unit.cpp:2769`).
- Fix all eight items directly in Guardian CoA files using existing engine flags (`AscensionInheritsResolvedAmount`,
  `SPELL_ATTR5_NO_PARTIAL_RESISTS`) and existing spell `803906`, with zero `src/server/game/` or SQL changes.

## Decision

Adopt the Guardian-only C++ fixes:

- `AscensionGuardianCompletion.cpp`: set `807794` to `1.0x` Stamina; set `AscensionInheritsResolvedAmount = true`
  and `AscensionInheritsPowerScaling = true` (preventing damage-taken, resilience, and PvE/PvP Power double-dipping)
  on `706808`, `705380`, `524091`, `575831`, and `803906`; set `SPELL_ATTR3_SUPPRESS_CASTER_PROCS`,
  `SPELL_ATTR3_ALWAYS_HIT`, and `SpellFamilyFlags = flag96()` on `803906`; set `SPELL_ATTR5_NO_PARTIAL_RESISTS` on
  `575831`, `573275`, and `AscensionGuardian::Ballad(id)` (all 9 ranks each of Ballad of the Conqueror and Ballad of
  the Dragonslayer); clear `802871` Effect[1], `92106` Effects 1–2, and `803906` Effect[1]; retain
  `SPELL_ATTR0_CU_IGNORE_ARMOR` on `802874`.
- `AscensionGuardianAbilities.cpp`: capture Energy in `OnEffectLaunch` (`EFFECT_0`) once per cast (`_energyCaptured`)
  so both instant (`Broad Sweep`, `Reprisal`) and delayed (`Spear Throw`) casts snapshot post-cost launch-time Energy,
  and skip `705342` when `_energy == 0`.
- `AscensionGuardianEvents.cpp`: replace `CarryBleed` with direct overwrite `ApplyBleed`, and in
  `ApplyGuardianEcho` check `amount <= 0` before clearing `spell->SetScriptDamageEchoPercent(0)` on the first valid
  damaging hit.
- `AscensionClassMechanics.cpp`: remove `AddGuardianCenturionPolearmTargets` (and unused grid headers) and replace
  the raw `Unit::DealDamage` polearm extra hit with a triggered `803906` cast carrying `SPELLVALUE_BASE_POINT0 = damage`
  targeted at `target->IsAlive() ? target : player`; in `PrepareAscensionClassMechanicsCast`, add a surviving valid
  hostile `spell->GetOriginalTarget()` to `803906` so off-axis or extended-range primaries are always included.

## Consequences

- Verified non-bugs left untouched: `802874` armor ignore, `Legionnaire` (`504730`/`504883`) crit damage mask,
  `Ram` (`573211`) 100% Shield Block Value scaling, `Spiked Reinforcement` (`803131`) no-crit flag, and `Standard of
  Valiance` (`800335`).
- `Shieldlord's Strength` `1.0x` Stamina is an empirical calibration from live `Mareguard` combat logs (with
  `Honorable Demeanor` stacks), not a recovered official coefficient formula.
- Updated `guardian-grand-entrance-landing-visual-4165`, `guardian-centurion-polearm-extra-strike-10014`,
  `guardian-shieldlords-strength-stamina-6632`, and `apps/coa-gameplay-test/conformance/classes/guardian.json`.
- Added regression scenario `apps/coa-gameplay-test/scenarios/guardian-live-parity.json`.
