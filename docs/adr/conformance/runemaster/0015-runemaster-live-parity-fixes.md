# 0015. Align Runemaster live parity across resolved copies, periodic crits, engravings, Wild Steam, Air, and Leyfrost

- Status: accepted (Ascension live combat logs from August 2026 Patch M in `~/Projects/coa-log-history` vs Rexxar production logs)
- Date: 2026-12-20
- Decided by: Runemaster live-parity audit (matches latest Ascension live behavior)

## Context

Comparing Runemaster (class 32, `SpellFamilyName = 38`) between Ascension live combat logs (August 2026 Patch M: `Sisaroth`, `Reactxd`, `Mypur`, `Bauro`, `Dezmadora`, `Thaumooturgy`, `Juune`, `Raidleder`, `Bogdanovinha`, `Jomako`, `Runethatass`) and our Rexxar production server (`Vadd Solus`, `Sunraku`, `Runemaster Hvln`, `Tahlen Majiir`) exposed seven distinct defects causing both strong over-performance and strong under-performance across Glyphic (62), Engravement (61), and Riftblade (63):

1. **PvE/PvP Power double-dipping on resolved copies (+20% to +35% over-performance)**: `AscensionPvePower.cpp` and `AscensionPvpPower.cpp` only skip Power scaling on player-cast spells when `AscensionInheritsPowerScaling` is set. Runemaster only set it on `803282` (`Ley Power`), omitting it on all other resolved copies (`706457`, `712298`, `807012`, `807825`, `807818`, `807819`, `500474`, `500502`, `572338`, `653226`, `712491`, `712492`, `712493`). On Rexxar (`Vadd Solus 42005`, +24.73% PvE Power), `Palm Sigil: Fire` dealt `1.497x` (live `1.2000x`) and `Windsage` dealt `0.935x` (live `0.7500x`).
2. **Missing periodic crits on `Weapon Engraving: Fire` (`653210`) and `Unleashed Flame Glyph` (`520097`)**: Live logs record `16.7%` periodic crits (`1,814 / 10,842`) on `653210` across all specs and `27.4%` (`2,291 / 8,362`) on `520097` periodic ticks (matching its `26.5%` direct crit), while controls `520107` (`Overloaded Flame Glyph`, `0 / 4,474`) and `525302` (`Manuscription`, `0 / 1,212`) never crit periodically. On Rexxar, both `653210` (`0 / 2,524`) and `520097` periodic ticks (`0 / ~2,435`) never crit because `AuraEffect::CalcPeriodicCritChance` lacked an inherent entry for them.
3. **Fake 5-second proc ICD on `Arcane Engraving` (`653267` -> `653263`)**: `rev_1791413036945056623.sql` set `Cooldown = 5000` on `spell_proc` `653267`. Live logs show no 5 s ICD (`Sisaroth 368`: 79 hits in 211 s, `dt = 67 ms, 81 ms, 93 ms...`; `Reactxd 2792`: 198 hits in 262 s, 21.4% of total DPS).
4. **`Wild Steam` (`803737` via `Earth, Wind, and Fire` `706531`) capped at one wave**: `AscensionRunemasterTalentEffects.cpp` checked `_struck.size() == 5`. Live logs (`Bauro`, `Dezmadora`, `Bolesnik`) fire strictly `floor(N / 5)` waves per `Runic Explosion` cast (`5..9 -> 1`, `11..14 -> 2`, `15..19 -> 3`, `20..22 -> 4`, `26..28 -> 5`, `31 -> 6`; `4 + 4 -> 0`).
5. **All six Weapon Engravings blocked triggered direct-damage spells**: `spell_proc` rows `653211`, `653216`, `653221`, `653225`, `653266`, and `653267` lacked `PROC_ATTR_TRIGGERED_CAN_PROC` (`2`). On live, triggered spells (`712324`, `806997`, `800729-800731`, `520111`, `520096-520098`, `572338`, `706457`, `807012`, `712298`, `803737`, `500474`, and external procs) drive 50%–75% of engraving procs, without engraving-to-engraving infinite loops under `Zenith`.
6. **`Weapon Engraving: Air` (`653226`) blocked from engraving spellmods**: `SPELL_ATTR3_IGNORE_CASTER_MODIFIERS` correctly prevents double-dipping Class Tuning (`887090`), `Elemental Acuity` (`706671`), and `Runic Power` (`300944`), but also blocked `Forbidden Engraving` (`705543`, +20%), `Sigilist` (`706525`, +20%), `Runelord` (`807379`, +30%), and `Ignis` (`712859`, +10%), all of which live logs prove multiply `653226`.
7. **`Leyfrost` (`712464`) missing `Fracture` (`803018`)**: Live logs show `Fracture` consuming `712464` and critting `95.9%` (`588 / 613`) on raid bosses, whereas Rexxar (`Sunraku 42562`) had `21.1%` (`4 / 19`) because `0x04000000` (`67108864`) was orphaned on unapplied `712487` and `runemaster_fracture_frozen_critical` did not check `spell->GetScriptValue(712464)`.

## Decision

- Set `AscensionInheritsPowerScaling = true` on `706457`, `712298`, `807012`, `807825`, `807818`, `807819`, `500474`, `500502`, `572338`, `653226`, `712491`, `712492`, and `712493`.
- In `AuraEffect::CalcPeriodicCritChance` (`src/server/game/Spells/Auras/SpellAuraEffects.cpp`), enable periodic crits for family `38` spells `653210` and `520097` only.
- In `data/sql/updates/pending_db_world/zzzz_rev_20261220_20_runemaster_live_parity.sql`:
  - Set `AttributesMask = AttributesMask | 2` on `spell_proc` rows `653211`, `653216`, `653221`, `653225`, `653266`, `653267`.
  - Set `Cooldown = 0` on `spell_proc` row `653267`.
  - Set `SpellFamilyMask2 = SpellFamilyMask2 | 67108864` on `spell_proc` row `712464`.
- At the top of `RunemasterEngravingRollsForDamageHand` (`src/server/coa/AscensionRunemasterBrand.cpp`), reject `500502` (`Genesis` release, which already invokes `TriggerRunemasterWeaponEngravings` directly) unconditionally, and reject weapon engraving payload spells (`653210`, `653217`, `653226`, `653261`, `653263`, `653272`, `712492`, `712493`) and `560241` (`Convergence` damage) whenever triggered (or spell-less) before the cast-item early return so triggered engraving and `Convergence` procs cannot recurse into each other even under `Zenith` while preserving non-triggered harness casts.
- In `spell_ascension_runemaster_earth_wind_and_fire::CountStruckEnemy`, trigger `Wild Steam` (`803737`) when `_struck.size() % 5 == 0`.
- Keep `SPELL_ATTR3_IGNORE_CASTER_MODIFIERS` on `653226`, carve out pct `SPELLMOD_ALL_EFFECTS` (`705543`, `706525`, `712859`) and pct `SPELLMOD_DAMAGE` (`807379`) for `Id == 653226 && SpellFamilyName == 38` in `SpellInfo::IsAffectedBySpellMod` (`src/server/game/Spells/SpellInfo.cpp`) so `CalcValue` applies `SPELLMOD_ALL_EFFECTS`, and apply `SPELLMOD_DAMAGE` (`807379`) inside `aura_ascension_runemaster_air_engraving::CopyDamage`.
- Add `0x04000000` to `712464`'s `Effect[0].SpellClassMask[2]` in `runemaster_ley_power_metadata` and honor `spell->GetScriptValue(712464)` in `runemaster_fracture_frozen_critical`.

## Out of scope: ADR 0009 / ADR 0012 dual-wield note

August 2026 live logs also show melee swings rolling both engravings and two same-element engravings rolling independently (`Mypur` Fire+Fire, `Bauro` Ice+Ice, `Reactxd` Arcane+Arcane). Because Runemaster ADR 0009 is an accepted owner ruling (`#15349`) and Runemaster ADR 0012 (`proposed`) intentionally preserved melee hand-binding and the same-element 50/50 draw, that safeguard is left untouched here for a separate owner decision.

## Consequences

- Regressions:
  - Updated `apps/coa-gameplay-test/scenarios/runemaster-arcane-engraving-native-activation-6088.json` (no 5 s ICD).
  - Updated `apps/coa-gameplay-test/scenarios/runemaster-explosive-runes.json` (Firebrand periodic crit contract).
  - Updated `apps/coa-gameplay-test/scenarios/runemaster-frigid-fusion-5617.json`, `apps/coa-gameplay-test/scenarios/runemaster-windsage.json`, and `apps/coa-gameplay-test/scenarios/runemaster-genesis.json` (`823764` spell penetration to neutralize `CoA.MonsterResistance` enabled by `#8888`, matching Bloodmage `#16461`).
  - Added `apps/coa-gameplay-test/scenarios/runemaster-live-parity-power-scaling.json`.
  - Added `apps/coa-gameplay-test/scenarios/runemaster-live-parity-periodic-crits.json`.
  - Added `apps/coa-gameplay-test/scenarios/runemaster-live-parity-engravings-and-leyfrost.json`.
- Touching `src/server/game/Spells/Auras/SpellAuraEffects.cpp` (`SpellFamilyName == 38` and explicit IDs `653210`, `520097`) and `src/server/game/Spells/SpellInfo.cpp` (`Id == 653226 && SpellFamilyName == 38`) qualifies for a Tier 1 targeted conformance rerun for Runemaster (`conformance.py rerun --class 32 --short --records ...`) under Rule 14.5 / ADR 1705 because both hunks are strictly bounded to 1 finished class (class 32, Runemaster).
