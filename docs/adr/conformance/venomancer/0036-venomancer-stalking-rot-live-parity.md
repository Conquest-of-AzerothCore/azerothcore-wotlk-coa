# 0036. Stalking and Rot Venomancer live parity

- Status: accepted
- Date: 2026-12-19

## Context

Both Stalking Venomancer (class 29, spec 53) and Rot Venomancer (class 29, spec 54) substantially underperformed
against Ascension live combat logs (May–Aug 2026, `coa-log-history` logs `61, 84, 96, 99, 111, 112, 177, 184, 200, 225,
226, 240, 259, 260, 261, 269`) and Rexxar logs (`Kelissa`, BRD `39122`; `Widow`, `38479`). Investigation isolated
eight distinct server-side defects in `src/server/coa/AscensionVenomancer*.{cpp,h}`:

1. **Withering Venom (`706962`..`707090`) refresh zeroing**: `SetStackAmount(1)` on aura reapply invokes
   `EFFECT_1->CalculateAmount(caster)` after `Apply(EFFECT_0, REAPPLY)` copies the base amount into `EFFECT_1`,
   resetting `EFFECT_1` back to `0` (`BasePoints -1, DieSides 1`). On Rexxar `Kelissa`, 27 of 36 ticks dealt `0`.
2. **Nerubian Sting (`502911`) and Rotfang (`807602`..`807607, 578342`) `-1%` damage penalty and missing Widow's Kiss
   (`504705`) bridge**: `Nerubian Sting` rank 8 (`502911`) Effect 2 and `Rotfang` (`804977` chain) Effect 1 carry
   `BasePoints -1, DieSides 0`, producing a `-1%` damage modifier per stack on live-affected abilities; `Nerubian Sting`
   (`800882` chain) Effect 2 also lacked `SpellClassMask[0] |= 16`, omitting `Widow's Kiss` (`504705`) from
   `Nature Against Nature` (`680871`, `+8%` per stack). Previously, `680871` conformance tests (`fang_three_stacks`,
   `widowmaker_three_stacks`) passed only because `-3%` depressed both control (`0.97`) and treatment (`1.21`), giving
   `1.21 / 0.97 = 1.247`.
3. **Venomics (`705975`, `+30%`) verified (no code change required)**: initially suspected of omitting SP/healing
   scaling, testing showed `AscensionVenomancerVenomTalents.cpp:43` already maps `705975` Effect 0 to
   `SPELLMOD_ALL_EFFECTS` (`+30%`), which `SpellEffectInfo::CalcValue` (`SpellInfo.cpp:536`) applies after
   `ModifySpellEffectBaseValue` to the combined base, SP and healing value (`Blight Venom 805896` at SP 2000 moves
   from `498` to `647`). Adding `SPELLMOD_BONUS_MULTIPLIER` inside `ModifySpellEffectBaseValue` double-dipped SP to
   `1.69x` (`785`) and was reverted; `venomancer-stalking-live-parity.json` retains the `498 -> 647` assertion to guard
   against regression.
4. **Spiderling (`999298`) melee scaling**: `AscensionVenomancerSummons.cpp` used only `AP * 0.05..0.075` (`21.5` avg
   on Stalking `Kelissa` vs live `44–67`, median `53` normal at level 60 in logs `61, 96, 184, 259, 260, 261`, `29` at
   level ~54 in log `84`, and `12–15` at level ~34 in logs `25, 45`).
5. **Spore DoT and Wilt DoT lacked spell power scaling**: `AscensionVenomancerData.h` had no `EFFECT_0` SP coefficient
   for Spore ranks (`503983..503986, 572868, 572869, 804983, 807152`) or Wilt ranks (`620067..620072, 804982`). On
   Rexxar `Widow` (`SP = 932`), Spore DoT ticked for `381` and Wilt DoT for `464` vs Spore Direct `718`. On Ascension
   live (`Retox` log `269`, `Flokishadra` log `200`, `Adzurri` log `112`), `Spore DoT / Spore Direct = 1.01–1.06` and
   `Wilt R7 / Spore R7 = 1.19–1.25`, matching the stock 3 s tick DoT coefficient `0.20f` (`Widow`: `736 / 718 = 1.024`,
   matching `Retox` `631 / 616 = 1.024`). Existing conformance `572869 dot_total` and `620072 wilt_total` run at SP 0.
6. **Decay (`800910`) single Mushroom drop**: `AscensionVenomancerAbilities.cpp` dropped one Mushroom at the cast
   destination regardless of how many enemies Decay hit; live `Retox` (log `269`) spawned five Mushrooms on five
   dummies. Existing conformance `800910 mushroom_drop` hits one dummy.
7. **Spore (`807153` / `Named(804983)` Effect 2) hard-capped to one Mushroom per application**: `AscensionVenomancerAuras.cpp`
   stored a sentinel in `EFFECT_2` preventing subsequent 10 s periodic ticks from dropping additional Mushrooms. Live
   `Retox` dropped Mushrooms at both `age = 8.835 s` and `17.801 s`. Existing conformance `spore_delay` (`12.5 s`) and
   `spore_fuse` (`14 s`) finish before tick #2.
8. **Fungal Assailant (`504344`) / Fungarian (`45896`) attack model**: Across all live Rot logs (`99, 111, 177, 200,
   225, 226, 240, 269`), casting `504344` deals one player-sourced `503929` strike (`223.16 + 0.65 * SP`), while the
   summoned Fungarian (`45896`) performs melee swings (~`40–110` post-armor at level 60 scaling with owner SP) and
   maintains `Cloud of Rot` (`652702`, `SPELL_EFFECT_APPLY_AREA_AURA_ENEMY`, 5 yd, `MaxAffectedTargets = 5`, 2000 ms
   periodic Nature: `565` at level 60, `593` with `Lethargy 804979`, `734` with `Venoxis Rage 805431`, `770` with both
   — 9.6% of `Retox`'s total DPS). `Fungal Growth` / `Venom Saturation` do not apply to `652702` on live. Because
   `652702` is owned in `m_ownedAuras` rather than `m_appliedAuras`, it must be queried via `GetOwnedAura` and removed
   via `cloud->Remove()`; `#14760` stealth detection is preserved via `CanUnitAttack` plus two-pass removal in
   `UpdateAI`.

## Decision

Implement the seven server fixes in `src/server/coa/` plus one pending `spell_script_names` SQL binding (no shared core engine edits; item 3, Venomics `705975`, already works natively via `SPELLMOD_ALL_EFFECTS`):

- `AscensionVenomancerAuras.cpp`: in `Calculate`, copy `EFFECT_0->GetAmount()` into `slot == 1` for
  `Named(706962)` and keep `recalculate = false`; remove the one-Mushroom cap in `Tick` and dead reset in `Apply` for
  `807153` / `Named(804983)` Effect 2; update `aura_ascension_venomancer_target_cap::Check` (`DoCheckAreaTarget`) to
  enforce `MaxAffectedTargets = 5` before `_CreateAuraApplication` (avoiding 500 ms apply/remove churn and phantom
  `SPELL_AURA_REMOVED` logs) while reserving one slot for a creature caster's eligible, in-range primary victim on
  `Cloud of Rot` (`652702`), and `aura_ascension_venomancer_target_cap::Periodic` (`OnEffectPeriodic`) calls
  `PreventDefaultAction()` on `652702` when the Fungarian cannot `CanSeeOrDetect(target)` so an undetectable target
  cannot take a periodic tick before `UpdateAI` clears the application.
- `data/sql/updates/pending_db_world/rev_20261219_01_venomancer_cloud_of_rot_target_cap.sql`: bind `652702` to
  `aura_ascension_venomancer_target_cap` in `spell_script_names`.
- `AscensionVenomancerContracts.cpp`: for `Named(800882)`, add `SpellClassMask[0] |= 16` and normalize
  `BasePoints == -1 && DieSides == 0` to `DieSides = 1` on `EFFECT_2`; normalize `EFFECT_1` identically for
  `Named(804977)`; block Fungarian attacks on undetected targets in `CanUnitAttack`; in
  `OnAfterAuraEffectCalculateAmount`, compute level-scaled `652702` (`572.1924 * ScalingBase(level)`) plus
  `Spider Lord` (`704264`) and strip the bogus self-PvP tuning factor (`887117`, `-10%`) that
  `AuraEffect::CalculatePeriodicData` bakes into `m_pctMods` for an area aura whose owner is a player-owned creature;
  in `ModifyPeriodicDamageAurasTick`, skip player `DamageFactor` for `652702` when `caster != player`, apply the real
  target's PvE/PvP tuning multiplier, and apply the player's `Lethargy` (`804979`, `EFFECT_2`).
- `AscensionVenomancerData.h`: add `{spell, 0, 0.20f, 0.0f, 0.0f, 0}` for Spore (`503983..503986, 572868, 572869,
  804983, 807152`) and Wilt (`620067..620072, 804982`).
- `AscensionVenomancerAbilities.cpp`: in `Decay` (`800910`), drop one Mushroom per enemy struck with empty-ground
  fallback; in `SkipSummon`, fire one player-sourced `Cast(player, target, 503929)` for `504344`.
- `AscensionVenomancerSummons.cpp`: set live-matched weapon damage for `Fungarian` (`35 * scale + SP * 0.11..0.14`)
  and `Spiderling` (`15 * scale + max(AP, SP * 1.4) * 0.05..0.075`); enable `DoMeleeAttackIfReady()` for `Fungarian`;
  maintain `Cloud of Rot` (`652702`) via `GetOwnedAura`/`Remove`, dynamically call `CalculatePeriodicData()` and
  `RecalculateAmount(me)` when `Spider Lord` (`704264`) or `Venoxis Rage` (`805431`) toggles, and remove undetected
  targets (`#14760`) via a two-pass copy of `GetApplicationMap()`.

## Consequences

- Preserves the owner rulings on `Mushroom` (`504543`, `0.25` SP coeff, ADR 0026/0027), `Lethargy` (`804979`/`804990`,
  ADR 0032), and `Venom Saturation` (`804984` on `Poison(info)`).
- Three Venomancer conformance observers keep their labels and update their measured spell/caster to match live:
  - `504344 fungarian_damage`: player-sourced `503929` (no `caster_entry`, adds non-crit fixture `16255` at `-100%`).
  - `707224 fungarian_damage_bonus`: Fungarian `45896` `Cloud of Rot` (`652702`, `565 -> 734`, ratio `1.299`).
  - `704264 swarm_damage`: Fungarian `45896` `Cloud of Rot` (`652702`, `565 -> 734.5`, ratio `1.3`).
- `apps/coa-gameplay-test/scenarios/venomancer-fungarian-ignores-undetected-stealth-14760.json` now asserts `652702`
  instead of `503929`.
- Two regression scenarios are added: `venomancer-stalking-live-parity.json` and `venomancer-rot-live-parity.json`.
- `snapshots/venomancer.json` is regenerated with `snapshots.py write --class 29`.
