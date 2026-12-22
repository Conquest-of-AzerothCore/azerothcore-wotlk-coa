# 1711. Templar Zealot live-parity fixes for procs, Divine Fury, Heaven's Finest, Devotion of Khaz'goroth, and Blessing of Aggramar

- Status: accepted
- Date: 2026-12-18

## Context

Comparing local server Templar Zealot combat logs (`Uldreign`, `Wülfrick`, `Glandu`) against archived Ascension live combat logs (`~/Projects/coa-log-history`: Baron Geddon `2162`, Chromaggus `3114`, Nefarian `3126`) identified six mechanics gaps causing severe Zealot DPS underperformance:

1. **`Oath: Vindication` (`805332`) ignored periodic ticks:** `AscensionTemplarAbilities.cpp` only rolled `805332` on direct, non-periodic ability hits (`OnSpellHitResult`). Live logs show `Condemn` (`567539`) and `Blade of Faith` (`803880`) periodic ticks triggering `Zealotry` (`801450`) within melee range (96–100% at 5+ stacks).
2. **`Divine Fury` (`504107` / `563270` / `563269` / `500689`) stopped stacking and wiped stacks:** `OnSpellHitResult` blocked `563270` whenever `563269` was active, and casting `500689` removed both `563269` and `563270`. Live logs show `563270` continuing to stack while `563269` is up and surviving `500689` casts.
3. **`Deliverance` (`704116` -> `801456`) missed `Divine Fury` (`500689`) crits:** `aura_ascension_templar_event::Check` only matched `Righteous Lunge` (`801443`) and `Vindication` (`801446`). `500689`'s tooltip states *"Scales with modifiers to Vindication"*, and live logs show a 100% exact trigger match on `500689` critical strikes (85/85 on Baron Geddon `2162` and 77/77 on Chromaggus `3114`).
4. **`Heaven's Finest` (`806516` -> `805390` -> `806517`) froze `805390` duration and skipped DoT casts:** `aura_ascension_templar_event::Proc` and `aura_ascension_templar_lifecycle::Apply` preserved `805390`'s remaining duration instead of refreshing its 12 s window, while `806516` and `Unbroken Creed` (`804932`) required `damage > 0`, dropping zero-direct-damage landed casts of `Condemn` (`804906` ranks) and `Blade of Faith` (`803872` ranks). Live logs show `805390` refreshing naturally (while `806517` stays non-refreshing for 8 s), `Condemn` granting both `805390` and `807648`, and `Condemn`/`Blade of Faith` casts NOT triggering `Libram of Consecration` (`804148`, 0/3), `Libram of Grace` (`804150`, 0/7), or `Libram of Zeal` (`575328`).
5. **`Devotion of Khaz'goroth` (`560096` -> `560097`) used `-500 ms` on every Libram:** While `560096`'s tooltip displays `560097` `Effect[0]` (`-500 ms`), `Spell.dbc` `560097` defines `Effect[0] = -501` (`-500 ms`) for `801441` (`Libram of Consecration`) and `Effect[1]/Effect[2] = -2001` (`-2000 ms`) for `805423`/`801463`. Baron Geddon `2162` confirms `-0.5 s` per auto attack for `Libram of Consecration` (`803893`) and `-2.0 s` per auto attack for `Libram of Fervor` (`805423`), `Libram of Grace` (`801463`), `Libram of Zeal` (`801466`), and `Libram of Tenacity` (`801461`). Owner ruling (2026-12-18): live logs supersede the tooltip, updating the `2026-09-17` choice recorded in `docs/coa/templar-completion.md`.
6. **`Blessing of Aggramar` (`300502`) refreshed `Blade of Faith` without re-snapshotting:** `OnSpellCast` called `SetDuration` and `ResetTicks` only, leaving `Blade of Faith`'s damage, periodic crit chance, `EFFECT_1` aura 271 modifier, and `Might of Aggramar` (`803164`) tick rate stale. Live logs show refreshed `Blade of Faith` ticks reflecting the caster's current Oaths and buffs before Oaths clear.

## Decision

Keep all six fixes strictly inside Templar's CoA C++ component (`src/server/coa/AscensionTemplar*.{h,cpp}`) with no SQL changes and no shared core engine edits:

1. Hook `UNITHOOK_ON_PERIODIC_DAMAGE_RESULT` in `templar_scaling` (`AscensionTemplarContracts.cpp`) to roll `Oath: Vindication` (`805332` `EFFECT_0`) on damaging periodic ticks of Templar `Ability` spells (`Condemn` and `Blade of Faith` ranks) when within melee range, calling `Zealotry(player, target)`.
2. In `AscensionTemplarAbilities.cpp`, allow `563270` to keep stacking while `563269` is active and remove only `563269` when casting `500689`.
3. In `AscensionTemplarEvents.cpp`, include `info && info->Id == 500689` in `Deliverance` (`704116`) crit matching.
4. Remove the `805390` duration clamp from `AscensionTemplarEvents.cpp` and `AscensionTemplarAuras.cpp` while keeping `806517` gated on `!player->HasAura(806517)` (`templar-finest-of-heaven-no-refresh.json`). Allow landed non-periodic hits (`PROC_HIT_NORMAL | PROC_HIT_CRITICAL`) of `Condemn` (`804906` ranks) and `Blade of Faith` (`803872` ranks) with `damage == 0` to proc `806516` and `804932` (with `804932`'s existing `!Breaker(info)` guard excluding `Blade of Faith`). Keep `801441`/`803890`-`803893`/`801463`/`801466` requiring `damage > 0`.
5. In `spell_ascension_templar_ability::Devotion` (`AscensionTemplarAbilities.cpp`), reduce `Libram of Consecration` (`801441` chain) by `std::abs(GetEffectValue())` (`560097` `EFFECT_0`, `500 ms`) and reduce `801461`, `801463`, `801466`, and `805423` by `std::abs(Amount(560097, EFFECT_1, player))` (`2000 ms`).
6. In `templar_casts::OnSpellCast` (`AscensionTemplarAbilities.cpp`), skip `Blessing of Aggramar`'s refresh when casting `Blade of Faith` itself; collect matching owned `Blade of Faith` auras into a vector before mutation; and call `aura->RefreshTimers(false)`, `aura->RecalculateAmountOfEffects()`, and `AscensionTemplar::GrantBladeOfFaithPeriodicCrit(enemy, aura)` (exposed in `AscensionTemplar.h`) in that order before `ClearOaths(player)`. Calling `GrantBladeOfFaithPeriodicCrit` after `RefreshTimers(false)` is required because `CalculatePeriodicData()` resets periodic crit chance. Doing it in-place avoids spell-miss rolls from `Cast()`.

Explicitly left unchanged per owner rulings and existing contracts:
- `Unbroken Creed` (`807648`) continues to consume its stacks on Oath Breaker and `Divine Fury` casts (owner ruling, 2026-12-18).
- `Righteous Upheaval` (`807764`) remains Zealotry-only (`#5999`).
- `Oath: Retribution` (`804924`) remains outside `Combat Training` (`templar-oath-breaker-additive-modifiers.json`).
- `Oath: Holy Cleave` (`804903`) remains governed by ADR 1010 and `templar-blade-of-faith-consumed-oaths.json`.

## Consequences

- Modified C++ files: `src/server/coa/AscensionTemplar.h`, `AscensionTemplarContracts.cpp`, `AscensionTemplarAbilities.cpp`, `AscensionTemplarEvents.cpp`, `AscensionTemplarAuras.cpp`.
- Updated `docs/coa/templar-completion.md` and `apps/coa-gameplay-test/scenarios/templar-devotion-of-khazgoroth.json`.
- Added gameplay regressions: `templar-oath-vindication-periodic-ticks.json`, `templar-divine-fury-stacking-and-deliverance.json`, and `templar-heavens-finest-refresh-and-aggramar-snapshot.json`.
- Rule 14.5 conformance scope is restricted to Templar (`--class 19`).
