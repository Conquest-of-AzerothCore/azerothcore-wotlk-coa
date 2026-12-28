# 0046. Piety live parity: stances, Holyfire crit, Dawn, Duality, Rapture, and scaling

- Status: accepted (owner decision, 2026-12-19)
- Date: 2026-12-19
- Supersedes:
  - [0003](0003-rapture-spell-power-coefficient-from-tooltip.md) (`Rapture` SP coefficient `1.03734` -> `2.0`)
  - [0026](0026-dawnsear-and-daybreak-coefficients-follow-the-tooltip.md) (`Dawnsear` SP coefficient `0.765222` -> `1.0`; `Daybreak` `503625` healing `0.7` is unchanged)
  - [0045](0045-extra-spells-owner-rulings-and-fixes.md) section 2 (`Q-sc-ex-2`, `Sunflare` SP coefficient `0.0` -> `2.5 / 3.5`)
  - Owner ruling `O-19` (`Struck by the Sun` `300723` `+30%` damage done -> native DBC aura `174`, `+30%` of Intellect as Holy/Fire SP)

## Context

Server combat logs (Rexxar, `coa-logs`) showed Piety Sun Cleric substantially underperforming compared to archived Ascension live logs (`~/Projects/coa-log-history`: `Suture`, `Martels`, `Aridan`, `Braun`, `Nethea`). Root-cause verification against the installed final `Spell.dbc` and raw combat logs identified:

1. **Sunrise/Sunset lockouts and Holyfire (`92135`, `500477`, `500511`, `500512`, `500596`):** `SpendDawn` checked `school == SPELL_SCHOOL_MASK_FIRE`, trapping Holyfire (`SchoolMask 6`) casters in Sunrise (0% Sunset uptime), never removed the prior stance when casting `Dawn`, and never applied or honored the lockout auras `500512` / `500596`.
2. **Dual-school magic crit (`Unit::SpellDoneCritChance`):** `Unit.cpp` read only `GetFirstSchoolInMask(schoolMask)`, depriving Holyfire (`Radiant Flame 807058`, `Solar Flare 807175`) of Sunset's `+20%/+24%` Fire crit chance.
3. **`Rapture` (`806477`/`807367..807372`) AoE decay:** `spell_ascension_sun_cleric_ability::Hit` applied `std::pow(.85f, hitIndex++)` on top of the WotLK 10-target AoE cap. Live logs (`Suture` N=1..30, `Martels` N=4) show equal hits with only the standard 10-target cap.
4. **`Dawn` (`807440`) Fulfillment and `Herald of Dawn` (`804630`):** the 1 s Fulfillment ICD dropped hastened `Radiant Flame` ticks to 25% instead of 50%, triggered `Solar Flare` (`807175`) and `Radiance` (`800038`) did not fulfill under Dawn, and `Dawnsear` (`500146`) lacked `SPELL_ATTR3_NOT_A_PROC` so `Herald of Dawn`'s triggered second cast could not proc Vows.
5. **`Learning Light` (`301265`):** consumed charges on instant casts; live `Suture` logs consume charges only on spells with a cast time (`CalcCastTime() > 0`).
6. **`Duality of Light` (`806116`, `807061`, `807077`):** live `Suture` logs keep `Twin Flames` / `Sun Power` for the full 15 s duration instead of consuming them on cast, and `Vow of Radiance` (`803490`, Holyfire) stacks them.
7. **Spell power coefficients and `Struck by the Sun` (`300723`):** live regression across 5 Ascension players matches `Sunflare 2.5/3.5`, `Dawnsear 1.0`, `Rapture 2.0`, and native `300723` Effect[2] aura `174` (`+30%` Intellect as Holy/Fire SP).

## Decision

Align Piety Sun Cleric with Ascension live across all seven items above. Keep `Daybreak` `503625` (`0.7` healing) and all other Sun Cleric rulings unchanged.

## Consequences

- `Unit.cpp` adds single-school crit modifiers from non-first schools in `schoolMask` without double-counting auras whose `MiscValue` includes the first school.
- `AscensionSunClericData.h` updates `Dawnsear` (`1.0`), `Sunflare` (`0.71428571f`), and `Rapture` (`2.0`), and moves `807061`/`807077` from `SunClericFinite` to `SunClericDrivers` so aura `354` stays dummied without consuming stacks on cast.
- `AscensionSunClericContracts.cpp` adds `Named(info, 500146)` to `SPELL_ATTR3_NOT_A_PROC` and drops the `300723` Effect[2] rewrite.
- `AscensionSunCleric.cpp`, `AscensionSunClericAbilities.cpp`, and `AscensionSunClericEvents.cpp` implement stance lockouts/reset, `Radiant Flame`/`Solar Flare`/`Radiance`/triggered `Dawnsear` Fulfillment under Dawn, cast-time-only `Learning Light` consumption, `Duality of Light` stacking on `803490` and persistence across casts, and removal of `Rapture`'s `0.85^hitIndex` decay.
- `sun_cleric.json`, `sun_cleric_clauses.json`, `snapshots/sun_cleric.json`, `sun-cleric-rapture-spell-power-coefficient.json`, and `sun-cleric-grace.json` are updated accordingly; four new Piety live-parity scenarios guard the fixes.
