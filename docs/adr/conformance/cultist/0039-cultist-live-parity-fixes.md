# 0039. Cultist live-parity fixes for power scaling, Rift cleave, Tentacle of C'Thun, and procs

- Status: accepted
- Date: 2026-12-20

## Context

Live-parity comparison between Rexxar combat logs (`coa-logs`), archived Ascension live combat logs
(`coa-history`, 2026-05-16 to 2026-09-02), and server `Spell.dbc` (`/srv/coa/server-data/dbc`) identified eight
defects causing Cultist (class 25) specs (Corruption, Godblade, Heretic, Dreadnought) to strongly overperform or
underperform relative to Ascension live:

1. **Double- and triple-dipping PvE/PvP Power on `CultistCopies[]` (all specs, overperformance):**
   `AscensionPvePower.cpp:51-60` skips player attackers only when `SpellInfo::AscensionInheritsPowerScaling` is true
   (non-player attackers also check `AscensionInheritsResolvedAmount` at line 57), and heal/absorb hooks
   (`AscensionPvePower.cpp:114-129`, `AscensionPvpPower.cpp:57,105,112`) check `AscensionInheritsPowerScaling`.
   `ApplyContracts` set `AscensionInheritsResolvedAmount = true`
   on `CultistCopies[]` but never set `AscensionInheritsPowerScaling = true`. On Rexxar, derived copies multiplied
   already-scaled source amounts by PvE Power again (for example `520450` at `1.247x`, `807083` at `1.247x` of 80%,
   `500773` at `1.168x` of melee, and `500862 -> 301211` triple-dipping). Stand-alone heals `570263` (Dark Infusion)
   and `301983` (Void-Touched) are not derived from a scaled event and must keep PvE/PvP Power scaling.

2. **`807083` Rift stripped to single-target and `806250` consumed on miss (Godblade, underperformance):**
   In `Spell.dbc`, `807083` has `MaxAffectedTargets = 8`, `Effect[0].TargetA = 6` (`TARGET_UNIT_TARGET_ENEMY`),
   `TargetB = 54` (`TARGET_UNIT_CONE_ENEMY_54`), and `RadiusIndex = 14` (`8 yd`). Archived live logs record `1,802`
   hits across `32` logs cleaving the primary target plus up to `8` cone targets (up to `9` enemies total) at `80%` of
   Hammer of Twilight damage, and keeping `806250` when Hammer misses. `ApplyContracts` overwrote `TargetA`/`TargetB`
   for every `CultistCopies[]` spell, stripping the cone cleave, and `Finish()` unconditionally removed `806250`
   inside `OnSpellCast` even when Hammer missed, dodged, or parried.

3. **Spurious `570263` Dark Infusion heal on `804153` Black Blood apply (Heretic, overhealing):**
   In archived live logs (`Morzgoroth`, `Jimjonescult`, `Sworik`, `Benskalle`), Malevolence applies `804153` Black
   Blood without casting `570263`; the first heal is the periodic tick `3 s` later (`570263` fires only from Dark
   Infusion `500721` / `570254` stacks: `5,508` heals across `21` logs, `948` `570254` applications across `19`
   logs). `AscensionCultistAuras.cpp` cast `570263` on every `804153` apply/reapply.

4. **`500748` Blade of Yogg-Saron crits (Heretic, overperformance):**
   Archived live logs record `10,618` `500748` heals across `41` logs with **`0` critical heals** (`0.0%`).
   `ApplyContracts` cleared `SPELL_ATTR2_CANT_CRIT` on `500748` and left `AscensionInheritsPowerScaling` false.
   Setting `AscensionInheritsPowerScaling = true` prevents double-dipping the derived `35%`/`70%` Blade of the Empire
   share, while `ScaleFlatHealPower()` in `AscensionCultistEvents.cpp` preserves PvE/PvP Power scaling on the
   independent flat/SP/AP heal component before combining it with the derived share.

5. **Manifestation of Y'Shaarj (`397771`) casts `680769` instead of `681275` Void Drain (Dreadnought):**
   In archived live logs, `680769` (General of Y'shaarj, `1,005` heals across `2` logs, `0` crits) is cast by the
   player for `10%` of Twilight Shieldtoss damage, whereas `681275` (Void Drain, `2,653` heals across `43` logs,
   `0` crits) is cast by the Manifestation minion (`TARGET_UNIT_MASTER`, `SPELL_EFFECT_ASCENSION_RESTORE_BASE_HEALTH_PCT`
   `5%` of base health). `AscensionCultistSummons.cpp` called
   `Copy(player, player, 680769, player->GetCreateHealth() / 20)`. Because `Unit::HealBySpell` (`Unit.cpp:9685`) passes
   `(first=creature, second=player, recipient=player)`, `cultist_scaling` must also exclude `681275` from `Factor()`
   (preventing Herald `520326` `+15%` scaling) and override `ModifyHealReceivedFor()` so Vision of Doom (`520498`)
   blocks heals on `recipient` and `Herald`/`705106` resolve the true `caster`.

6. **`706908` Unrelenting Void skips Cultist summons (Corruption / all specs, underperformance):**
   `Unit.cpp:10515-10520` matches `SPELL_AURA_MOD_DAMAGE_FROM_CASTER` against `caster->GetGUID()`, so totem/summon
   spells (such as Tentacle of C'Thun `50272`) do not receive their owner's `706908` stacks even though live logs show
   `804999` scaling up with `706908`.

7. **`520450` / `520497` Vision of Doom crits (all specs, overperformance):**
   Although `520388`'s tooltip states "and the damage or healing done by this effect can critically strike.", archived
   Ascension live logs record **`0/591` crits** on `520450` (`12` logs) and **`0/784` crits** on `520497` (`11`
   logs). Under the project's live-reference rule (`ascension-live-is-reference`), Ascension live governs.

8. **`804999` Tentacle of C'Thun `2.0x` damage multiplier (all specs, underperformance):**
   Archived Ascension live logs record `15,276` minion `804999` hits across `60` logs (levels `18` through `60`).
   `573311` (Eldritch Command, cast by the same `50272` tentacle) matches `81 + 0.225 * SP + 0.10 * AP`, confirming
   normal owner tuning inheritance, while `804999` consistently hits `~1.8x–2.0x` above
   `65 * ScalingBase(level) + 0.08 * SP + 0.03 * AP` across every level bracket and spec (which also halved `806767`
   Twisted Sanity healing on Heretic). Under the live-reference rule, `804999` from entry `50272` receives a `2.0x`
   multiplier.

## Options

- Keep every fix strictly inside Cultist-owned files (`AscensionCultistContracts.cpp`,
  `AscensionCultistAbilities.cpp`, `AscensionCultistAuras.cpp`, `AscensionCultistSummons.cpp`), avoiding shared
  engine/CoA files (`Unit.cpp`, `Spell.cpp`, `AscensionPvePower.cpp`) and SQL. Chosen: minimal blast radius, no
  cross-class impact.
- Change `Unit.cpp:10517` for `SPELL_AURA_MOD_DAMAGE_FROM_CASTER` totem owner lookup. Rejected: touches shared engine
  code affecting all classes.
- Keep `520450`/`520497` crit and `804999` `1.0x` to match unpatched tooltip text. Rejected: contradicts overwhelming
  archived Ascension live evidence (`0/1,375` crits; `15,276` hits at `~1.8x–2.0x` across levels `18–60`).

## Decision

1. **`src/server/coa/AscensionCultistContracts.cpp` (`ApplyContracts`):**
   - Set `info->AscensionInheritsPowerScaling = id != 570263 && id != 301983;` for `CultistCopies[]`.
   - Preserve DBC `TargetA`/`TargetB` (`tA=6, tB=54`) on `807083`.
   - Keep `SPELL_ATTR2_CANT_CRIT` on `500748`, `520450`, and `520497`; only `570263` and `301983` clear `CANT_CRIT` and
     `AscensionInheritsResolvedAmount`. Keep `AscensionInheritsResolvedAmount = false` and `RealPointsPerLevel = 0.0f`
     on `500748`.
   - Configure `681275` with `CANT_CRIT`, `IGNORE_CASTER_MODIFIERS`, `IGNORE_DAMAGE_TAKEN_MODIFIERS`,
     `AscensionInheritsResolvedAmount = true`, and `AscensionInheritsPowerScaling = true`.
2. **`src/server/coa/AscensionCultistContracts.cpp` (`cultist_scaling::ModifySpellEffectBaseValue`):**
   - Multiply `value` by `2.0f` for `804999` (`EFFECT_0`, `caster->GetEntry() == 50272`) after `ScalingBase(level)` and
     `CultistCoefficients` (before `802048`).
3. **`src/server/coa/AscensionCultistContracts.cpp` (`cultist_scaling::Factor`, `ModifyHealReceivedFor`):**
   - Exclude `681275` in `Factor()` so Herald (`520326`) does not inflate its fixed `5%` base-health heal.
   - For non-healing, non-derived spells cast by tracked Cultist summons (`caster != player`), apply `target`'s
     `706908` `EFFECT_0` aura owned by `player` when the school mask matches.
   - Replace `ModifyHealReceived()` with `ModifyHealReceivedFor()`, checking `520498` on `recipient` and passing
     `caster = recipient == first ? second : first` into `Factor()`.
4. **`src/server/coa/AscensionCultistAbilities.cpp` (`Finish`, `OnSpellHitResult`):**
   - Skip `806250` in `Finish()` so misses/dodges/parries preserve the buff; consume `806250` (matching generation)
     inside `OnSpellHitResult` when Hammer of Twilight (`805116` chain) deals damage.
5. **`src/server/coa/AscensionCultistAuras.cpp` (`Apply`):**
   - Remove the spurious `570263` cast on `804153` Black Blood apply and remove the `SetCritChance` override on
     `520450`/`520497`.
6. **`src/server/coa/AscensionCultistEvents.cpp` (`ScaleFlatHealPower`, `case 524887/525078`):**
   - Apply PvE/PvP Power healing scaling (`PvePower::HealingMaps`/`HealingBasisPoints` and `PvpPower::HealingContext`)
     only to the independent base/SP/AP flat heal component of `500748` before adding `derived`.
7. **`src/server/coa/AscensionCultistSummons.cpp` (`cultist_summon_damage::OnDamage`):**
   - Replace `Copy(player, player, 680769, player->GetCreateHealth() / 20)` with `Cast(creature, player, 681275)`.

No SQL, DBC, shared engine, or other-class files are changed.

## Consequences

- Derived `CultistCopies[]` spells (`301211`, `302897`, `500748`, `500773`, `500862`, `520450`, `520497`, `525062`,
  `680769`, `706910`, `707185`, `707750`, `806767`, `807083`, `850002`) no longer double- or triple-dip PvE/PvP Power;
  stand-alone heals `570263` and `301983` keep power scaling and crit capability.
- `807083` Rift cleaves the primary target plus up to `8` enemies in its `54`-degree `8 yd` cone (up to `9` enemies
  total), and `806250` persists across misses.
- Malevolence (`502241`) no longer emits spurious `570263` heals on `804153` apply.
- `500748`, `520450`, and `520497` never critically strike, matching Ascension live; `500748`'s independent flat/SP/AP
  component retains PvE/PvP Power healing scaling while its derived damage share avoids double-dipping.
- Manifestation of Y'Shaarj (`397771`) heals its owner via `681275` Void Drain for exact `5%` base health per melee hit
  (unscaled by Herald `520326`, blocked by Vision of Doom `520498`).
- Cultist summons benefit from the owner's `706908` Unrelenting Void stacks without double-dipping player spells.
- `804999` Tentacle of C'Thun matches Ascension live damage (`2.0x`; `168`/`526`/`302` at reference/SP/AP conformance
  probes), restoring Heretic `806767` Twisted Sanity healing.
- Conformance behaviours `681425 attack_and_heal`, `560715 attack_and_heal`, `520388 damage_can_crit`,
  `520388 heal_can_crit`, and `801153 damage_base/damage_sp/damage_ap`, ledger rows in `cultist_clauses.json`, and
  `snapshots/cultist.json` are updated accordingly. Status 2 is recorded for `520388` crit and `801153` damage where
  Ascension live logs override the unpatched tooltip text.
