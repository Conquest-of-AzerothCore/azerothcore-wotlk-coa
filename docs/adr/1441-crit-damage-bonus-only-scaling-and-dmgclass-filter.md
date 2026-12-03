# ADR 1441 — Critical strike damage modifiers scale the critical bonus only and honor Aura 163 EffectMiscValueB

- **Status:** proposed (provisional number, renumbered at merge)
- **Date:** 2026-12-02

## Context

In stock AzerothCore and prior CoA server behavior, critical strike damage percentage modifiers multiplied the entire critical hit (`1.50x` for Magic/`NONE` spells, `2.00x` for Melee/Ranged attacks and abilities) rather than only the critical bonus portion (`damage / 2` for Magic/`NONE`, `damage` for Melee/Ranged):

1. `Unit::SpellCriticalDamageBonus` and `Unit::CalculateSpellDamageTaken` initialized `crit_bonus` to the full critical total (`damage + damage / 2` or `2 * damage`), applied `AddPct(crit_bonus, crit_mod)` with `SPELL_AURA_MOD_CRIT_DAMAGE_BONUS` (Aura 163), `SPELL_AURA_MOD_CRIT_PERCENT_VERSUS` (Aura 169), `ASCENSION_CONDITIONAL_CRIT_DAMAGE` (Aura 112 selectors `20001`/`21006`/`21007`), and attacker crit-damage auras (Auras 203/204 in `CalculateSpellDamageTaken`), and only then subtracted `damage` before `ApplySpellMod(..., SPELLMOD_CRIT_DAMAGE_BONUS, crit_bonus)` and re-added `damage`.
2. `Unit::CalculateMeleeDamage` doubled `damageInfo->damages[i].damage`, added `SPELL_AURA_MOD_ATTACKER_{MELEE,RANGED}_CRIT_DAMAGE`, fetched `GetTotalAuraMultiplierByMiscMask(SPELL_AURA_MOD_CRIT_DAMAGE_BONUS, damageSchoolMask)` for melee swings only (compounding multiple Aura 163 sources multiplicatively; `CalculateMeleeDamage` only executes for `BASE_ATTACK`/`OFF_ATTACK` while ranged auto-attacks `75`/`5019`/`2764` run through `CalculateSpellDamageTaken`), and applied `AddPct` to the doubled total.
3. None of the three paths checked Aura 163's `EffectMiscValueB` (`1 << SpellDmgClass`), allowing Magic-only (`MiscValueB = 2`), Melee-only (`MiscValueB = 4`), or Ranged-only (`MiscValueB = 8`) crit-damage auras with wide `SchoolMask` (such as `127`) to leak into other damage classes.

Measurements across 186 live Ascension CoA combat logs (May–August 2026) establish that Ascension scales **only the critical bonus portion**, stacks Aura 163 / conditional crit / Aura 169 additively, applies this uniformly to both custom (`>= 100000`) and stock-range (`< 100000`) Aura 163 spell IDs, filters Aura 163 by `EffectMiscValueB`, keeps `SPELLMOD_CRIT_DAMAGE_BONUS` (Aura 108 MiscValue 15) scaling `crit_bonus` afterward, and leaves `Unit::SpellCriticalHealingBonus` unchanged (`1.50x`):

- Felsworn *Man'ari Teachings* (`705150`, +100%) + *Elemental Bane* (`704607`, +10%): Magic spells crit at `2.04–2.05x` (`1 + 0.50 * 2.10 = 2.05x`), not `3.15x`.
- Sun Cleric *Pious* (`300943`, +150%, `MiscValueB = 2`): Magic spells crit at `~2.25x` (`1 + 0.50 * 2.50`), not `3.75x`.
- Venomancer *Rotpriest* (`706209`, +100%, `MiscValueB = 2`, issue `#6980`): Nature spells crit at `~2.00x`, not `3.00x`.
- Necromancer *Frozen Power* (`301303`, +50%) + *Frigidness* (`704669`, +100% conditional vs Frozen): Frost spells crit at `2.25–2.30x` (`1 + 0.50 * 2.50 = 2.25x`).
- Reaper *Crimson Wraith* (`504880`, +20% Aura 163) + *Genocide* (`560924`, +10% `SPELLMOD_CRIT_DAMAGE_BONUS`) on *Slaughter* (`500434`, `DmgClass 2`): crits at `2.326x` (`1 + 1.00 * 1.20 * 1.10 = 2.32x`).
- Knight of Xoroth *Crusher* (`92100`, +25%, stock ID) + *Brute Strength* (`680723`, +10%): crits at `2.33x` (`1 + 1.00 * 1.35 = 2.35x`).
- `EffectMiscValueB` exclusions: *Pious* (`MiscValueB = 2`) leaves Melee/Ranged at `1.00x` bonus; *Heartless* (`680327`, `MiscValueB = 8`) boosts Ranged (`2.50x`) while excluding Melee (`~2.07x`) and Magic (`1.50x`); *Pestilence of Death* (`801054`, `MiscValueB = 4`) boosts Melee (`2.33x`) while excluding Magic procs (`1.50x`).

## Options

1. Gate bonus-only scaling to CoA spell IDs (`>= 100000`) and leave white auto-attacks or `EffectMiscValueB` untouched. Rejected: stock-range Aura 163 spells (*Crusher* `92100`, *Netherwind's Potency* `22013`), white auto-attacks, and `EffectMiscValueB`-masked talents all follow the live formula, and mixed custom/stock stacking would diverge.
2. Compute critical bonus scaling uniformly across `CalculateSpellDamageTaken`, `CalculateMeleeDamage`, and `SpellCriticalDamageBonus` using only `crit_bonus`, additive Aura 163 / conditional / versus / attacker stacking, `EffectMiscValueB` (`1 << SpellDmgClass`) filtering, and post-aura `SPELLMOD_CRIT_DAMAGE_BONUS`.

## Decision

Option 2:

1. Add `Unit::GetTotalCritDamageBonusAuraModifier(uint32 schoolMask, SpellDmgClass dmgClass) const` in `src/server/game/Entities/Unit/Unit.h` and `Unit.cpp`. For `SPELL_AURA_MOD_CRIT_DAMAGE_BONUS`, an aura matches when `(aurEff->GetMiscValue() & schoolMask) != 0` and `(miscB == 0 || (uint32(miscB) & dmgClassMask) != 0)` where `dmgClassMask = (uint32(dmgClass) < 32 ? (1u << uint32(dmgClass)) : 0u)`.
2. In `Unit::CalculateSpellDamageTaken`, `Unit::CalculateMeleeDamage`, and `Unit::SpellCriticalDamageBonus`, initialize `crit_bonus` to the bonus portion only (`damage` for `SPELL_DAMAGE_CLASS_MELEE`/`SPELL_DAMAGE_CLASS_RANGED`, `damage / 2` otherwise), accumulate Aura 163 via `GetTotalCritDamageBonusAuraModifier` plus `SPELL_AURA_MOD_CRIT_PERCENT_VERSUS`, `ASCENSION_CONDITIONAL_CRIT_DAMAGE`, and (in `CalculateSpellDamageTaken` / `CalculateMeleeDamage`) attacker melee/ranged crit damage additively into `crit_mod`/`mod`, apply `AddPct(crit_bonus, crit_mod)`, clamp `crit_bonus < 0` to `0`, apply `SPELLMOD_CRIT_DAMAGE_BONUS` (`ApplySpellMod`, clamping `< 0` again) in the spell paths, and return/add `damage + crit_bonus`.
3. Update the conformance engine checks (`apps/coa-gameplay-test/conformance/compare.py` removing the whole-hit Aura 163 exception in `delta_readings`, and `passives.py` filtering passive reference spell selection by `EffectMiscValueB` for Aura 163), add unit coverage in `test_compare.py` and `test_passives.py`, add the regression scenario `apps/coa-gameplay-test/scenarios/coa-crit-damage-bonus-only-and-miscvalueb.json`, and realign affected scenario and conformance expectations/snapshots.

## Consequences

- Critical damage scaling across Magic spells, Melee/Ranged abilities and ranged auto-attacks (`CalculateSpellDamageTaken`), and white Melee auto-attacks (`CalculateMeleeDamage`) now matches live Ascension CoA formulas and prevents cross-`DmgClass` leakage from `EffectMiscValueB`-restricted auras.
- `Unit.h` and `Unit.cpp` are core AzerothCore files, so this introduces a localized upstream merge surface in the three crit calculation methods and one new helper declaration/definition.
- Changing core `Unit` crit math requires regenerating snapshots for modified finished classes and running a finished-class conformance rerun per `docs/coa/class-conformance.md`.
