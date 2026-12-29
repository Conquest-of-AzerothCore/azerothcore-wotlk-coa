# 0035. Tyrant Felsworn live-parity fixes

- Status: accepted (owner go 2026-12-18)
- Date: 2026-12-18
- Supersedes: [0011](0011-grommashs-folly-raises-carve-crits-five-percent-per-step-under-inner-demon.md) in full;
  partially supersedes [0031](0031-owner-ruling-o-37-carver-falloff-keeps-its-floor.md) for *Hellfire Carver*
  (`707444` / `801312`) only. *Carve* (`800206` / `803715`) keeps its falloff and floor under ADR 0031.

## Context

Comparison of Rexxar live Tyrant Felsworn logs against the August 2026 Ascension live combat log archive surfaced six
defects causing severe tanking and DPS underperformance (plus a dead split-damage flag on *Sunder* that left `712399`
unsplit contrary to the tooltip and live logs).

## Evidence (Ascension live archive, August 2026; Rexxar combat log)

- **Agonizing Presence (`807727`) and Physical Stagger (`887201`)**:
  In `AbsorbAuraOrderPred`, all CoA shields fell through to `return false`, placing `807727` ahead of
  *Hateforged Barrier* (`707527`), *Illidari Barrier* (`300469`), and *Tyrannical Resolve* (`804823`). `PayStagger`
  also dealt damage with `NODAMAGE` directly, so shields absorbed `0 / 63,506` stagger damage on Rexxar versus
  `652 / 2,919` full absorbs on Ascension live. *Tyrannical Resolve* (`804823`) must ignore `PhysicalStagger` ticks so
  it does not double-absorb staggered hits or inflate *Felfire Blast* (`804825`) hit counts.
- **Sunder (`705121` -> `712399` and `556503`)**:
  DBC `707508` has `RadiusIndex 191` (4 yd), `712399` has `RadiusIndex 14` (8 yd), and `556503` has `RadiusIndex 8`
  (5 yd) with `MaxAffectedTargets = 5`. Live logs (`Tankerdead` fights `2950`/`2953`, `Halyaxx` `2780`, `Solhyfel`
  `2931`) show `556503` hitting all enemies and all three `712399` waves landing on melee targets. Server offsets
  `4.0 + 7.0 * index` (`4 / 11 / 18 yd`) missed wave 3 on melee bosses (Rexxar `Maskin` fight `34528`: 17 impacts
  across 9 casts, `-33%`). In addition, `SPELL_ATTR0_CU_SHARE_DAMAGE` on `712399` was a dead flag
  (`SpellEffects.cpp` only splits damage under `SPELLFAMILY_GENERIC`, whereas `712399` is `SpellFamilyName = 20`),
  so the previous conformance record `split_two_targets` measured `304.0` vs `304.0` (`1.0` ratio) instead of split
  damage. Live logs confirm `712399` **does** split damage among struck targets, matching `"split amongst all
  enemies struck"`: fight `2950` hits single-target *Warchief Rend Blackhand* for `390` non-crit / `585` crit
  (`15:38:18.754`, `15:38:28.761`) versus `292` crit on *Rend* when *Gyth* is also struck (`15:38:06.616`,
  `15:38:07.172`, `585 / 2 = 292.5`); fight `2953` hits 4-target packs for `87` non-crit (`15:42:17.703`); fight
  `2780` hits large packs for `24-28` non-crit (`22:26:30.641`).
- **Hellfire Carver (`707444` -> `801312` / `501288`)**:
  Live `Halyaxx` fight `2780` (`22:27:39.813` and `22:28:00.187`) hits 11 targets for `~1,008-1,368` non-crit each
  (0% falloff; single-target `2782` is `1,069-1,070`). In contrast, *Carve* (`800206` / `803715`) does fall off with
  target count on live (`337` avg at n=14, `237` at n=18, `152` at n=32 vs single-target `934-1,302`), so ADR 0031
  remains in force for *Carve*.
- **Grommash's Folly (`805236` / `807427`)**:
  DBC `807427` has `StackAmount = 12`, `EffectBasePoints[0] = 4`, `EffectDieSides[0] = 1` (`5%` per stack,
  `12 * 5% = 60%`). Live `Halyaxx` fight `2780` applies `807427` outside *Inner Demon* (`22:26:35.986`, after `804216`
  dropped) and builds stacks during *Carve*.
- **Felspill (`555742` / `706267`)**:
  `SpellInfo::ComputeIsCritCapable` returns `true` for `SPELL_EFFECT_HEALTH_LEECH`, and `Spell.cpp` executes crits and
  `ProcSkillsAndAuras`. Live `Halyaxx` fight `2780` confirms `555742` crits trigger `524898` (*Focused Hatred*, `+5`
  Energy, e.g. `22:26:24.152`, `22:26:31.291`, `22:26:32.368`, `22:26:38.321`). Previously `ApplyContracts` forced
  `SPELL_ATTR2_CANT_CRIT` on `555742`, and `Derived(info)` / `State(player).event` blocked all procs from `555742`.
- **Twin Slice (`547211` -> `803462` / `520243`)**:
  `547211` `EFFECT_0` (`SPELL_EFFECT_TRIGGER_SPELL_WITH_VALUE`) matched `Twin(info)` and double-applied *Felblade*
  (`574146`) and *Felcaked Blades* (`574145`) before `803462` `EFFECT_0` applied them again. Live OH/MH non-crit
  ratios are `72.7-79.4%` (`Halyaxx`), `68.1-68.4%` (`Tankerdead`), and `73.1%` (`Solhyfel`).
- **Expose (`300475`)**:
  `Unit.cpp` skips `SPELL_AURA_MOD_DAMAGE_FROM_CASTER` when `spellProto == nullptr`, leaving white melee attacks
  unbuffed against exposed targets.

## Decision

1. **Stagger ordering and absorb payout**:
   - In `src/server/game/Spells/Auras/SpellAuraEffects.h` (`AbsorbAuraOrderPred::operator()`), sort `807727` after
     other active absorb shields (`if (spellProtoA->Id == 807727 || spellProtoB->Id == 807727) return spellProtoA->Id
     != 807727;`).
   - In `src/server/coa/AscensionFelsworn.cpp` (`PayStagger`), run `Unit::CalcAbsorbResist(dmgInfo, true)` and
     `Unit::DealDamageMods(player, remaining, &absorb)` with `DOT` damage info, log `absorb` in
     `SendSpellNonMeleeDamageLog`, and deal only `remaining` HP loss.
   - In `src/server/coa/AscensionFelswornAuras.cpp` (`aura_ascension_felsworn_resolve::Absorb`), ignore ticks whose
     spell ID is `PhysicalStagger` (`887201`).
2. **Sunder geometry, damage splitting, and DoT patch**:
   - Change wave offsets in `AscensionFelswornAbilities.cpp` from `4.0f + 7.0f * index` to `2.2f + 4.0f * index`
     (`2.2 / 6.2 / 10.2 yd`) for the three progressive `712399` explosions (`t = 0 / 300 / 600 ms`).
   - Remove the dead `SPELL_ATTR0_CU_SHARE_DAMAGE` flag from `712399` in `AscensionFelswornContracts.cpp` and divide
     `712399` damage by the struck target count (`effectMask & 1`) in `OnSpellCalculatedTarget`
     (`AscensionFelswornAbilities.cpp`), matching the tooltip and live fights `2950`/`2953`/`2780`. Because
     `TARGET_UNIT_DEST_AREA_ENEMY` already receives the WotLK `10 / total` player AoE cap in `Spell.cpp` and
     `AreaShare` when `total > 10`, `OnSpellCalculatedTarget` compensates that factor on `hit.damage` (yielding
     `1 / count` instead of `10 / N^2`) while keeping `hit.damageBeforeTakenMods` scaled by `1 / count`, matching
     live `15T`/`19T`/`22T`/`35T` pulls without modifying `Spell.cpp`.
   - Cast `556503` once at `t = 0` at the `6.2 yd` midpoint with `Effects[EFFECT_0].RadiusEntry =
     sSpellRadiusStore.LookupEntry(13)` (10 yd, covering `-5.3..+17.7 yd` with `1.5 yd` creature combat reach) and
     `MaxAffectedTargets = 0` (defensive cleanup; `DynObjAura::FillTargetMap` does not enforce it). Casting three
     staggered overlapping DynamicObjects caused wave 2/3 to re-apply `556503` after wave 1 expired at `12.0 s`,
     producing a spurious 5th tick at `12.6 s` instead of the 4 ticks over 12 s observed on Ascension live (`2950`
     *Warchief Rend Blackhand*, `2780` *Scarshield Legionnaire*) and in the tooltip.
3. **Hellfire Carver**:
   - Remove the `Named(info, 801312)` per-target decay block in `AscensionFelswornAbilities.cpp`. Keep *Carve*
     (`803715`) falloff untouched.
4. **Grommash's Folly**:
   - Remove the `spell->GetScriptValue(804216)` (*Inner Demon*) gate in `AscensionFelswornAbilities.cpp` and scale
     `stacks = std::min<uint64>(folly->StackAmount, steps * folly->StackAmount / 10)` using
     `folly->Effects[EFFECT_0].CalcValue()`, yielding `+5%` at 1 step and `+60%` (`1.6x`) at 10 steps.
5. **Felspill crits and procs**:
   - Remove `SPELL_ATTR2_CANT_CRIT` on `555742` in `AscensionFelswornContracts.cpp`.
   - Keep `555742` in `Derived()` and `state.event = true` in `Generated()`. In `AscensionFelswornEvents.cpp`,
     bypass both guards only when `info->Id == 555742` and the proc aura is `681376` (*Chaotic*), `704606` (*Focused
     Hatred*), or `572889` (*Oblivion*). *Expose* (`300474`) remains handled directly in
     `AscensionFelswornAbilities.cpp`, *Annihilation* (`803904`) stays excluded via `Derived()`, and *Bane of Power*
     (`707902`) adds `&& !Derived(info)` so *Felspill* crits do not consume `+50%` crit charges.
6. **Twin Slice and Expose**:
   - Guard *Felblade* (`574146`) and *Felcaked Blades* (`574145`) additions on `Twin(info)` with
     `index == 0 && info->Effects[EFFECT_0].Effect == SPELL_EFFECT_NORMALIZED_WEAPON_DMG`.
   - Apply `300475` `EFFECT_0` in `DamageFactor` when `target && !info`.

## Conformance Tier Triage (ADR 1705 / section 14.5)

- **Tier 1**: The only shared engine edit is a spell-ID-guarded sort rule for `807727` inside
  `AbsorbAuraOrderPred::operator()` in `SpellAuraEffects.h`. All other edits are scoped to Felsworn files
  (`src/server/coa/AscensionFelsworn*.cpp`). Therefore
  `conformance.py rerun --short --class 14 --records <clone>/records.json` validates the change along with the
  targeted Felsworn gameplay scenarios.

## Consequences

- Conformance specs `805236` (`crit_inner`, `crit_no_inner`), `706267` (`leech_damage`, `leech_damage_ap`), `707444`
  (`target_order` -> `no_falloff`, clause `194`, with `player_spell_power: 10000`), `806235`
  (`duration_sunder_held`, `duration_sunder_gone`), and `705121` (`three_explosions`, `three_explosions_staged`,
  `explosion_*`, `split_two_targets`, `dot_*`, `no_inner_demon_control`, `inner_demon_held_19s`,
  `inner_demon_gone_21s`) are updated to match the corrected behavior and geometry.
- *Sunder* (`712399`) now actually splits damage evenly across struck enemies (`~152` each on 2 targets), matching the
  tooltip and August 2026 live logs (`2950`/`2953`/`2780`).
- *Felspill* no-crit conformance checks add fixture `984954` so deterministic leech damage checks remain isolated from
  random crits.
- Known tradeoff (review M-1): sorting `807727` after every other `SPELL_AURA_SCHOOL_ABSORB` also places it after
  external cheat-death absorb auras (e.g. *Timeguard*, *Cauterize*), which may trigger on a hit that staggering 25%
  would have kept non-lethal. A future unified priority tier (shields -> stagger -> cheat-death) can refine this if
  needed.
