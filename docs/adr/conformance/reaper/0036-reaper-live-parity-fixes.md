# 0036. Reaper live-parity fixes

- Status: accepted
- Date: 2026-12-20
- Decided by: owner-requested live-parity audit of Reaper (class 30) against Ascension live logs
- Amended: owner design of 2026-12-31. `500486`, `500489` and `500492` no longer carry `SPELL_ATTR2_CANT_CRIT`; they roll
  the owner's melee critical strike chance and scale with 15%, 14% and 22% of the owner's attack power.

## Context

Rexxar combat logs showed Reaper over-performing in Harvest/Soul proc copies and under-performing in boss spell hit,
Deathchaser critical strikes and Ghostly Weapon interaction, Soulrot expiry and Weakened Souls bonus damage, and
spectral guardian scaling (`Spectral Scythe`, `Spectral Warden`, `Spectral Reaper`). Auditing `coa-log-history`
(`~/Projects/coa-log-history/data/history.sqlite` and raw logs) and comparing `/srv/coa/server-data/dbc/Spell.dbc`
against `ascension-final-2026-09-03/Spell.dbc` (0 mechanic diffs across 1,023 Reaper spells) isolated both the
over-performance and under-performance defects, all fixable inside Reaper-owned C++ files with zero SQL or shared
engine changes.

## Confirmed Defects and Fixes

### Over-performance fixes

1. **`Ghostly Weapon` (`804474`)** (`src/server/coa/AscensionReaperSecondary.cpp`):
   Live (`coa-log-history` aggregate: 4,203 hits, 0 crits) deals an unresisted non-critting resolved share with no
   PvE Power or target modifier double-dip. `804474` only set `AscensionInheritsResolvedAmount = true`. It now also
   sets `AscensionInheritsPowerScaling = true`, `SPELL_ATTR2_CANT_CRIT`, `SPELL_ATTR3_IGNORE_CASTER_MODIFIERS |
   SPELL_ATTR3_SUPPRESS_CASTER_PROCS`, `SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS`, `SPELL_ATTR5_NO_PARTIAL_RESISTS`,
   and `SPELL_ATTR7_NO_ATTACK_MISS | SPELL_ATTR7_NO_ATTACK_DODGE | SPELL_ATTR7_NO_ATTACK_PARRY` (replacing
   `SPELL_ATTR3_ALWAYS_HIT`, which would bypass `IsImmunedToSpell`, `IsEvadingAttacks()`, and aura immunities).
2. **`Souls for the Slaughter` (`575847`)** (`src/server/coa/AscensionReaperSpellContracts.cpp`):
   Live (`coa-log-history`: 16,342 hits, 0 crits) deals a resolved share of the melee hit with no double-dip or
   partial resists. It now carries the same resolved-copy attribute set as `804474` plus `SPELL_ATTR1_NO_REFLECTION`.
3. **`Anima Ambush` (`705425`)** (`src/server/coa/AscensionReaperSpellContracts.cpp`):
   Live (`coa-log-history`: 35 periodic ticks, 0 crits) deals a resolved periodic copy without double-dip or partial
   resists. It now carries the same resolved-copy attribute set as `804474` plus `SPELL_ATTR1_NO_REFLECTION`.
4. **Resolved-copy heals (`500522`, `504306`, `504565`, `520419`, `807420`, `807545`)**
   (`src/server/coa/AscensionReaperSpellContracts.cpp`):
   All six spells receive an already-resolved heal amount from damage dealt; setting
   `AscensionInheritsPowerScaling = true` removes PvE Power double-dip while preserving healing-taken modifiers.
   `500522` keeps both the leech and missing-health parts expected by `reaper.json`.
5. **`Limbo` (`800845`, issue `#15993`)** (`src/server/coa/AscensionReaperSpellContracts.cpp`):
   `coa-log-history` shows `SPELL_HEAL` on 212 of 212 casts from `2026-07-12` through `2026-08-21`, and 0 of 70 casts
   from `2026-08-22` through `2026-08-31` (only `SPELL_ENERGIZE` +30% Runic Power and the immunity aura). Live
   `Spell.dbc` has `Effect[0] = SPELL_EFFECT_DUMMY`; the server override restoring `SPELL_EFFECT_HEAL_PCT` is removed.

### Under-performance fixes

6. **`Reaper Passive` (`805684`)** (`src/server/coa/AscensionReaperSpellContracts.cpp`):
   Learned at level 1 by every Reaper (`AscensionCustomClassData.h:1120`). DBC carries `Attributes = 0x180` (missing
   `SPELL_ATTR0_PASSIVE`), `DurationIndex = 0`, `Effect[0] = APPLY_AURA`, `SPELL_AURA_DUMMY`, `BasePoints = 14`
   (+15%), and `MiscValue = 126` (`SPELL_SCHOOL_MASK_MAGIC`). Setting `SPELL_ATTR0_PASSIVE` ensures `Player::addSpell`
   auto-casts it at learn/login with permanent (`-1`) duration (`SpellAuras.cpp:864`), and rewiring `Effect[0]` to
   `SPELL_AURA_MOD_INCREASES_SPELL_PCT_TO_HIT` grants +15% magic spell hit in `Unit::MagicSpellHitResult` without
   altering `m_modSpellHitChance` (preserving `reaper.json` `560917`/`560490`/`561338` baseline checks) or changing
   `DmgClass = 1` spell crit behavior.
7. **`Deathchaser` periodic crits (all 8 ranks: `805190, 560428, 560429, 561032, 561033, 561034, 573052, 573053`)**
   (`src/server/coa/AscensionReaperTalents.cpp`):
   Live logs show `573053` at 299/1,100 crits (27.2%) and `561034` at 35/193 crits (18.1%). `OnAuraApply` now sets
   `effect->SetCritChance(...)` from `SpellDoneCritChance` and `SpellTakenCritChance` using `BASE_ATTACK` (matching
   `Deathchaser`'s `DmgClass = SPELL_DAMAGE_CLASS_MELEE`).
8. **`Ghostly Weapon` (`803997`) on `Deathchaser` periodic ticks** (`src/server/coa/AscensionReaperSecondary.cpp`):
   Added `reaper_ghostly_weapon_periodic` (`UNITHOOK_ON_PERIODIC_DAMAGE_RESULT`) so `Deathchaser` ticks trigger
   `804474` for `ghostly->GetAmount()`% while `803997` is active (no double-proc because `aura_ascension_ghostly_weapon`
   excludes `DOT`, zero SQL changes).
9. **`Weakened Souls` (`92146` `Effect[1]` -> `807085 Soulrot`)** (`src/server/coa/AscensionReaperSecondary.cpp`,
   `AscensionReaperSpellContracts.cpp`):
   DBC defines `92146` `Effect[1]` as aura 354 (`BasePoints = 29`, 30%) triggering `807085`. Although `807085` DBC
   `Effect[1]` triggers `805077 Soul Fragment`, live logs (`2026-08-05` `Bingchilling`: 1/136 same-timestamp
   `805077`, `2026-08-12` `Evea`: 0/3) show `807085` does not grant extra `Soul Fragment` stacks, so `Effect[1]` is
   cleared on `807085`. Live logs record 166 non-critting `807085` hits fired once per cast by `Murder`,
   `Wraithblade`, `Soulrend`, and `Soulslam` against targets carrying the caster's `804660 Soulrot` (`Bingchilling`:
   `504622` 117/119, `806823` 12/12 casts, `572342` 5/6, `504014` 2/2). `reaper_secondary_hits::OnSpellHitResult` now
   fires `807085` once per non-triggered cast of those four chain roots (`500376`, `805258`, `573316`, `504014`) for
   30% of hit damage when the target carries the caster's `804660 Soulrot`. `807085` carries the full resolved-copy
   attribute set (with `SPELL_ATTR1_NO_REFLECTION` and
   `SPELL_ATTR7_NO_ATTACK_MISS | SPELL_ATTR7_NO_ATTACK_DODGE | SPELL_ATTR7_NO_ATTACK_PARRY` instead of
   `SPELL_ATTR3_ALWAYS_HIT`).
10. **`Soulrot` (`804660`) expiry AP scaling** (`src/server/coa/AscensionReaperTalents.cpp`):
    Live raw log `2026-07-12-16.05.10 WoWCombatLog.txt` (`Nanashi`, 8 events, 0 crits) pairs 4 stacks with `1710`
    (`427.5/stack` unbuffed), `1881` (`470.25/stack`, +10%), and `2052` (`513.0/stack`, +20%), and 8 stacks with
    `3762` (`470.25/stack`, +10%) and `4104` (`513.0/stack`, +20%). `2026-08-05-19.04.19 WoWCombatLog.txt`
    (`Bingchilling`, 57 events, 10 crits, 2,466–13,436) additionally confirms `804660` expiry can crit at 1.5x on
    live and remains consistent with `0.20 * AP` per stack. `ModifySpellEffectBaseValue` now adds `0.20 * AP` per
    stack to `804660` `Effect[1]` before `AuraEffect::CalculateAmount` multiplies by stacks.
11. **`Spectral Scythe` (`250305`) `500486 Spectral Sweep` + `500489 Scythe Sweep` + `500492 Spectral Smash`**
    (`src/server/coa/AscensionReaperSpectralScythe.cpp`, `AscensionReaperTalents.cpp`,
    `AscensionReaperSpellContracts.cpp`):
    Live logs show 0 crits across all three guardian spells (`500486` with `source = 'Spectral Scythe'`: 15,385/0;
    `500489`: 46,485/0; `500492` with `source = 'Spectral Warden'`: 4,719/0). All three now carry
    `SPELL_ATTR2_CANT_CRIT`. `SendAscensionReaperScythesToSoulStrikeTarget` snapshots living `Spectral Scythe` GUIDs
    from `owner->m_Controlled` and triggers `500486 Spectral Sweep` on `Soul Strike` hit immediately when inside
    `500486`'s actual radius (`5.0 yd`, plus non-player combat reach), otherwise queueing `_pendingSweepTarget`
    (cleared on `EnterEvadeMode` and evaluated only after victim/`AssistOwner()` validation) until the Scythe closes
    within range. Owner AP scaling is added:
    `+0.08 * ownerAP` on `500489` (applied after creature-level scaling in `ScaleWithScytheLevel`),
    `+0.085 * ownerAP` on `500486`, and `+0.15 * ownerAP` on `500492`. All three Reaper guardians inherit owner
    melee/ranged/spell hit, including Shadow magic spell hit (`SPELL_AURA_MOD_INCREASES_SPELL_PCT_TO_HIT` filtered by
    `SPELL_SCHOOL_MASK_SHADOW`, covering `805684` without pulling unrelated single-school hit buffs).
12. **`Spectral Reaper` (`850000`) owner weapon/AP/Dirge scaling** (`src/server/coa/AscensionReaperTalents.cpp`,
    `src/server/coa/AscensionReaperTalents.h`, `src/server/coa/AscensionReaperDirge.cpp`):
    Because `850000` is a `Guardian` outside `AscensionLevelDamageSummons`, `Guardian::UpdateAllStats()` overwrites
    `UNIT_MOD_ATTACK_POWER` `BASE_VALUE` back to `2 * Str - 20`. `reaper_spectral_guardian_stats` now runs
    `UpdateAllStats()` first, preserves owner AP (floored at level `CreatureBaseStats::AttackPower`) via
    `UNIT_MOD_ATTACK_POWER` `TOTAL_VALUE`, calls `UpdateAttackPowerAndDamage(false)`, configures `SetCanDualWield`,
    stores per-swing MH/OH weapon ranges directly in `SetBaseWeaponDamage` (without a one-time
    `UNIT_FIELD_MINDAMAGE`/`MAXDAMAGE` override, so native `Guardian::UpdateDamagePhysical(BASE_ATTACK)` preserves
    main-hand damage across subsequent AP/stat updates), keeps off-hand white damage synchronized via
    `SyncOffhandDamage()` (multiplying by `guardian->GetPctModifierValue(UNIT_MOD_DAMAGE_OFFHAND, TOTAL_PCT)`, `0.5f`),
    and copies Shadow spell crit chance (affecting `504622 Murder`, `DmgClass = 1`; `801311 Dirge` has `DmgClass = 2`
    and uses creature base melee crit, matching live `11/194 = 5.7%`). `npc_ascension_reaper_spectral_reaper`
    snapshots owner dagger eligibility at summon (`HasAscensionReaperSpectralReaperDagger`), and
    `AscensionReaperDirge.cpp` computes `850000` `Dirge` hits directly from those per-swing ranges using that
    snapshot (keeping the `1.85x` dagger multiplier consistent with the captured weapon damage).

## Disproved Suspects (Unchanged)

- **`Blood Frenzy` (`530295`/`530296`, issue `#16036`)**: Live log `2026-08-18-00.58.37 WoWCombatLog.txt`
  (`Felaeria`) confirms `530295` fires every ~1.0s and `530296` fires at `01:05:59.018` (~7.4s after apply).
- **`DmgClass = 1` spell crit multiplier**: Kept as spell crit (1.5x base) rather than converting to melee crit.
- **`Dirge` dagger factor on both hands**: Unchanged per Reaper ADR 0009.

## Consequences

- `apps/coa-gameplay-test/conformance/classes/reaper.json` updates `behaviours[325]` (`Soulrot` 1 stack: `115` ->
  `193`, tolerance `2`) and `behaviours[326]` (`Soulrot` 4 stacks: `460` -> `772`, tolerance `4`), and
  `snapshots/reaper.json` is regenerated.
- `apps/coa-gameplay-test/scenarios/reaper-limbo-instant-health.json` asserts no heal, +300 Runic Power, and aura
  `800845`.
- `apps/coa-gameplay-test/scenarios/reaper-live-parity.json` covers `805684` aura/amount and guardian Shadow hit
  inheritance, `804660` AP scaling, `92146 -> 807085` 30% bonus (on both `Murder` and `Soulrend`, verifying no extra
  `805077 Soul Fragment`), `Deathchaser` periodic crits and `Ghostly Weapon` procs, `500486`/`500489`/`500492`
  scaling, remote `_pendingSweepTarget` approach, and forced-crit `CANT_CRIT` checks (via `21183`), and `850000` AP,
  single-cast MH+OH `Dirge` isolation (2 helper hits within `1000 ms` with `owned_creature_spell_cast_count` `803839 == 1`),
  and `Murder` scaling.
