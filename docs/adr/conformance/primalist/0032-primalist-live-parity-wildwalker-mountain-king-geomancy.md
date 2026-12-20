# 0032. Primalist live-parity fixes for Wildwalker, Mountain King, and Geomancy

- Status: accepted (provisional number, numbered at merge)
- Date: 2026-12-20
- Supersedes: Primalist ADR 0011 for Seismic Tremor (`680442`) periodic ramp; Primalist ADR 0031 for Earthquake (`520412`) `dot_bonus` only

## Context

Live Ascension combat logs (`~/Projects/coa-log-history`) compared against Rexxar combat logs (`coa-logs`) showed large over- and under-performance gaps across the three non-Grovekeeper Primalist specializations (`CLASS_WILDWALKER = 31`, `SpellFamilyName = 37`): Wildwalker (`spec 59`), Mountain King (`spec 60`), and Geomancy (`spec 95`). Grovekeeper (`spec 58`, Primalist ADR 0031) stays unchanged for all Grovekeeper-specific spells and AP-only scaling.

1. **PvE/PvP Power double-dipping on resolved-amount copies (`681353`, `555732`, `561198`):**
   - `AscensionPvePower.cpp` checks `AscensionInheritsPowerScaling` before `AscensionInheritsResolvedAmount`. `Volcanic Blast` (`681353`), `Totem Warrior` (`555732`), and `Heavy Earth` (`561198`) set `AscensionInheritsResolvedAmount = true` without `AscensionInheritsPowerScaling = true`, applying PvE/PvP Power twice on Rexxar (`~49.4-49.9%` vs exact `40.0%` on Ascension live `Geonox` Log 484 / `Dother` Log 382 / `Alepov` Log 83).
2. **Totem Warrior (`555732`) proccing from Wildclaw (Offhand) (`504240`):**
   - Dual-wield live logs show `555732` copies only main-hand Wildclaw (`520566`): `Dother` Log 391 (`n=1534`, median `555732 / MH = 0.3997`, `p10=0.3992`, `p90=0.4000`; `same-ts MH+OH = 0.2910`) and `Grok` Log 197 (`n=3739`, median `555732 / MH = 0.3996`, `p10=0.3987`, `p90=0.4000`; `same-ts MH+OH = 0.2817`), and `Dother` Log 382 (`2393/2393` from MH, `0` from OH).
3. **Savage Frenzy (`806549` vs `807286`) owner damage bonus:**
   - Live Wildwalker logs (`Grok` Logs 189, 197, 209, 242, 248, 378, 385, 389, 404; `Dother` Logs 382, 391; `Haggys` Log 462) apply `806549` (`+20%` damage, `+30%` attack speed, `+30%` movement speed) to the pet and `807286` (`+30%` damage, `+30%` attack speed, `+30%` movement speed) to the owner. CoA previously rewrote `806549` to add `TARGET_UNIT_CASTER`, giving the owner `+20%` instead of `+30%`. `Spell.dbc` gives `806549` `SpellFamilyFlags = [0, 0x4000, 0]` and `807286` `SpellFamilyFlags = [0, 0, 0]`, so `Son of Ursoc` (`706176`, `EffectSpellClassMask = [0, 0x4000, 0]`) must also see flag `0x4000` on `807286`.
4. **Wildwalker pet Hit and Expertise scaling (`61017`):**
   - `spell_pet_hit_expertise_scalling` fell through to `POWER_MANA` (`m_modSpellHitChance / 17.0f`) for Primalist instead of melee hit (`m_modMeleeHitChance / 8.0f`). Live `Dother` Log 382 recorded `0` misses and `0` dodges across `4948` pet swings; Rexxar `707370` recorded `56` misses in `3858` hits (`1.45%`).
5. **Wildwalker pet critical strike inheritance (`Unit.cpp`):**
   - Rexxar Wildwalker pets lacked owner melee crit inheritance (`11.77%` average on `707370` and `7.1-13.3%` on `Hain` fight `41766` vs `34-62%` across live Wildwalker logs, including `44.8%` for `Hain` Log 96). All Wildwalker pet damage abilities (`504684`, `17261`, `3010`, `707370`, `55497`, `59884`, `806562`) are `SPELL_DAMAGE_CLASS_MELEE`.
6. **Earthquake (`520412`..`520745`) Nature spell power scaling:**
   - Primalist ADR 0031 zeroed both `dot_bonus` and `ap_dot_bonus` because AP-only specs showed base damage (`Bigormac` Log 479, `Gromi` Logs 538/541, `Grok` Log 532). Live Geomancy `Geonox` Log 484 and `Alepov` Log 192 show Nature SP scaling matching `dot_bonus = 0.30` (with `ap_dot_bonus = 0`). Grovekeeper (`Hopeless` fight `42584`) wears Str/AP plate (`0` Nature SP), so restoring `dot_bonus = 0.30` causes zero regression for Grovekeeper, Mountain King, or Wildwalker.
7. **Seismic Tremor (`680442`..`681114`) periodic Nature SP and stepped ramp:**
   - ADR 0011 had no live Seismic Tremor log event and used a linear `0.30..1.70` placeholder (the `dot_bonus = 0` row came from `rev_1789922390770829400.sql`). Live Patch M logs (`Earthbending` Log 307 `681117`, `Qrissa` Log 304 `681114`, `Geonox` Log 484 `681114`) show a 2-tick stepped ramp capped at step 3 (`T1==T2`, `T3==T4`, `T5==T6`, `T7+` plateau): `Earthbending` clean casts give `T3/T1 = 1.5417..1.5634` (`0.85 / 0.55 = 1.5455`), `Qrissa` hits a `T9 == T10 == 762` plateau (`T11 = 1143 = 1.500x` crit), and `Geonox` clean casts show `T3/T1 = 1.3345..1.3795` with a `T9 == T7` plateau. Modelling the ramp as multiplicative `0.55, 0.85, 1.15, 1.45` (exact 8-tick mean `1.0000`, preserving `$o2`) with `dot_bonus = 0.55` aligns `T1/Direct` and `T7/Direct` across all three live players (live adds the `-45%/-15%/+15%/+45%` ramp in the additive `%` pool while CoA scales the snapshotted periodic tick, yielding 1-4% parity on raid/solo totals without rewriting engine aura math).
8. **Stone Skin (`806583` / `573308`) parry rating scaling:**
   - `Unit.cpp` scaled Geode/Seismic spells by displayed `PLAYER_PARRY_PERCENTAGE` instead of raw parry rating (`CR_PARRY`). Live `Gromi` Log 541 and `Chc` Log 541 show flat parry-chance buffs (`503716`, `680472`) give `0%` bonus while parry rating changes from `Brutal Crusader` (`968767`, `+110` base Strength; dual-proc plus Strength% multipliers produce `+60.5` parry rating via `818049`'s 25% Strength-to-parry-rating conversion) move `Geode` and `Geode Barrage` by `~0.65%` per parry rating point.

## Decision

- `src/server/coa/AscensionPrimalistSecondary.cpp`:
  - Set `AscensionInheritsPowerScaling = true` on `681353` (`Volcanic Blast`) and `555732` (`Totem Warrior`).
  - Reject `504240` (`Wildclaw (Offhand)`) in `spell_ascension_totem_warrior::Load()`.
  - Remove the `TARGET_UNIT_CASTER` rewrite on `806549`, copy `SpellFamilyFlags[1] |= 0x4000` onto `807286` (only when `SpellFamilyFlags == flag96(0, 0, 0)`), and register `spell_ascension_savage_frenzy` on `806549` to gate casts via `OnCheckCast` (`SPELL_FAILED_NO_PET`, `SPELL_FAILED_TARGETS_DEAD`, `SPELL_FAILED_BAD_TARGETS`) and cast `807286` on the owner in `AfterHit` when `GetHitUnit()` is non-null.
- `src/server/coa/AscensionPrimalistHeavyEarth.cpp`:
  - Set `AscensionInheritsPowerScaling = true` on `561198` (`Heavy Earth`).
- `src/server/coa/AscensionPrimalistUrsoc.cpp`:
  - Bind `aura_ascension_son_of_ursoc` validation to `807286` instead of `806549`.
- `src/server/coa/AscensionPrimalistTremor.cpp`:
  - Replace the linear `0.30..1.70` ramp with `0.55f + 0.30f * clamp((max(1, tick) - 1) / 2, 0, 3)`.
- `src/server/game/Entities/Unit/Unit.cpp` (strictly `CLASS_WILDWALKER` / `SpellFamilyName == 37`, Tier 1 under ADR 1705):
  - `UsesPrimalistNatureSpellPower`: allow `680442` periodic `EFFECT_1` magic damage.
  - `GetUnitCriticalChance` and `SpellDoneCritChance`: inherit `std::max(0.0f, player->GetFloatValue(PLAYER_CRIT_PERCENTAGE) - 5.0f)` for `CLASS_WILDWALKER` `HUNTER_PET` pets.
  - `SpellPctDamageModsDone` (Stone Skin `806583`): replace `PLAYER_PARRY_PERCENTAGE` with `0.65f * float(player->GetUInt32Value(PLAYER_FIELD_COMBAT_RATING_1 + CR_PARRY))`.
- `src/server/scripts/Spells/spell_generic.cpp` (strictly `CLASS_WILDWALKER`, Tier 1 under ADR 1705):
  - Add `else if (modOwner->getClass() == CLASS_WILDWALKER)` using `m_modMeleeHitChance / 8.0f` before the `POWER_MANA` branch in `CalculateHitAmount`, `CalculateSpellHitAmount`, and `CalculateExpertiseAmount`.
- `data/sql/updates/pending_db_world/zzzz_rev_20261220_02_primalist_live_parity.sql`:
  - `spell_bonus_data`: `520412` `(0, 0.3, 0, 0)`, `680442` `(0.6, 0.55, 0, 0)`.
  - `spell_script_names`: remove `(504240, 'spell_ascension_totem_warrior')`, add `(806549, 'spell_ascension_savage_frenzy')`, move `aura_ascension_son_of_ursoc` from `806549` to `807286`.

Confirmed non-bugs left unchanged: `803140` Magma Geode `0.2` SP, `681353` Volcanic Blast DoT procs / >5 targets, `560169` Geomolding / `706208` Rupturer, `560313` Torn to Shreds, `707370` Spiritual Frenzy damage ratio, `681089` Raging Earth, `806552`/`806553` Bring Me Their Bones, `802557` Totemic Smash / `500937` Totemic Echoes / `547213` Totemic Crash, and DBC class/spec tuning auras.

## Consequences

- Existing scenarios and checkers updated: `primalist-totem-warrior.json` + `check_primalist_totem_warrior.py`, `primalist-savage-frenzy.json`, `primalist-son-of-ursoc.json`, `primalist-stone-skin.json` + `check_primalist_final.py`, `primalist-grovekeeper-live-parity.json`.
- New regression scenario `primalist-live-parity.json` covers all 8 fixes.
- `apps/coa-gameplay-test/conformance/classes/primalist.json` updates affected expectations for `806583`, `681114`, `520745`, `806549`, `706176`, and `704099`; `snapshots/primalist.json` is regenerated from the conformance generator.
- Verified at Tier 1 (`conformance.py rerun --short --class 31`) because every shared-file edit is strictly gated on `CLASS_WILDWALKER` / `SpellFamilyName == 37`.
