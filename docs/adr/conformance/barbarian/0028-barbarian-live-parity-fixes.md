# 0028. Barbarian live-parity fixes for Honored Ancestor, Ale of The God-King, Clanlord's Totem, Frozen Tankard, and Decapitate

- Status: accepted
- Date: 2026-12-20

## Context

Comparing Rexxar combat logs against Ascension Live combat logs (`coa-log-history`) across Brutality, Headhunting, and
Ancestry identified six concrete parity defects:

1. **Honored Ancestor (`51265`) scaling (`804834 Ancestor's Call`).** The tooltip states the Honored Ancestor "scales
   with your Agility and attack power." The server only applied static `creature_classlevelstats` values
   (`AscensionSummonDamage.cpp`), leaving level 60 melee hits around ~52 with 0-5% crit and unscaled attack speed.
   Ascension Live (`2026-08-30-18.19.46`, `Zuggymcwkey`): non-critical `SWING` median `570` (`n=863`), non-critical
   `804756 Ancestral Whirl` median `593.0` (`n=294`), with owner melee crit, hit, and melee haste mirrored onto the
   Ancestor. Scaling `Pet_AP = creature_level_AP + 1.0 * owner_AP + 1.0 * owner_Agility` and syncing owner melee crit
   (auto-attacks and `SPELL_DAMAGE_CLASS_MELEE` spells), melee/spell hit, base spell crit (Arcane school), and
   `m_modAttackSpeedPct[BASE_ATTACK]` matches the live figures and also brings `804756 Ancestral Whirl` up to live
   parity automatically.
2. **Honored Ancestor (`51265`) pet spell kit.** `creature_template_spell` for `51265` was empty. In
   `2026-08-30-18.19.46`, the Honored Ancestor uses `800478 Crushing Blow` (4 s CD, autocast on; non-critical median
   `898.0`, `n=388`, matching `bp + 0.22 * Pet_AP`), `800477 Grab` (25 s CD, charge + root + `+30%` next Keg Smash or
   Breath of the North), and `800476 Odyn's Guidance` (120 s CD, `-20%` raid damage taken for 8 s, `DurationIndex = 31`). `800477` Effect[2]
   uses stock aura 271 (`SPELL_AURA_MOD_DAMAGE_FROM_CASTER`), which cannot match the Barbarian owner because the pet
   is the aura caster.
3. **Ale of The God-King (`805780`, `573224`, `573225`, `573064`, `573077`) and God-King's Might (`805785`, `573226`,
   `573227`, `573065`).** `spell_proc` restricted Ale to `ProcFlags = 4` (auto-attacks only) with no cooldown, and
   `aura_ascension_barbarian_event` hardcoded `805785` through `spell_ascension_barbarian_conversion`, which called
   `PreventHitDefaultEffect` and destroyed native 5-target chaining and `0.60` bounce falloff. In
   `2026-08-30-18.19.46`, `573065 God-King's Might` followed `SWING` (`2122`), `800478 Crushing Blow` (`715`), and
   `804756 Ancestral Whirl` (`237`), and chained across five targets at `19:33:01.729` (`828 -> 494 -> 384 -> 177 ->
   107`, all crits).
4. **Clanlord's Totem (`560529`) on Honored Ancestor (`51265`).** When the Barbarian owner carries `560530 Clanlord's
   Totem`, direct hits by the Honored Ancestor trigger `560529` from the Ancestor (`802` hits in `2026-08-30-18.19.46`,
   `116/801 = 14.5%` crit vs owner `299/1428 = 20.9%` crit), scaling from the owner's `560530` Effect[0] amount.
5. **Frozen Tankard (`805815`, `807806`–`807810`).** `EFFECT_1` Frost damage had no attack-power scaling (server base
   `378..384` at rank `807809`). In `2026-08-30-18.19.46`, unresisted non-critical `807809` hits had median `1381.5`
   (`n=8`), matching `base + 0.35 * owner_AP`.
6. **Decapitate (`804414`, `806905`–`806908`, `573228`) extra-Energy scaling.** The server only applied `+1.0%` per
   extra Energy against monsters and `0%` against players while still consuming up to 55 extra Energy. Live
   non-critical logs prove `+1.5%` per extra Energy against players (`2026-08-24` `Crshx` vs `Somepercs`: `614`, vs
   `Ryujiinn`: `620..693`, matching `1 + 55 * 0.015 = 1.825x`) and `+2.5%` per extra Energy against monsters
   (`2026-08-24` `Crshx` vs `General Drakkisath`: `1395..4068`, `n=14`; `2026-08-24-21.58.09` `Odgrub` vs `General
   Drakkisath`: `4702, 2814, 4163`; `2026-09-01-22.46.46` `Laetzgoo` vs `Scalebane`: `1545 / 658 = 2.348x`, matching
   `1 + 55 * 0.025 = 2.375x`).

Note on Throw Weapon (`804136`, `806876`–`806881`, `572614`): `SpellInfoCorrections.cpp` already restores
`CastTimeEntry = 5` (`2000 ms`) from PR #14940 (`eb375ef597`), confirmed by `barbarian-all` (`500060 throw_cast_cut`
measured control `2002.00 ms`, treatment `1602.25 ms`). No server change was needed for Throw Weapon.

## Options

- A: Fix all six verified parity gaps in Barbarian scripts, `AscensionSummonDamage.cpp` (skipping `51265` for
  Barbarians), `Unit.cpp` (extending the existing Tinker pet crit block in `GetUnitCriticalChance` and
  `SpellDoneCritChance`), and one `pending_db_world` migration (`spell_proc`, `spell_script_names`, and
  `creature_template_spell`).
- B: Leave `805785` hardcoded and skip `51265` crit inheritance to avoid updating `barbarian.json` and running the
  shared-engine conformance check.

## Decision

A. Keep each fix minimal and anchored to the Ascension Live data:

- Extend `Unit::GetUnitCriticalChance` and `Unit::SpellDoneCritChance` so `Honored Ancestor (51265)` inherits its
  Barbarian owner's `PLAYER_CRIT_PERCENTAGE`.
- Sync `51265` base damage, `level_AP + owner_AP + owner_Agility`, hit chances and Arcane base spell crit as deltas
  (preserving pet hit/crit auras), and melee haste (`m_modAttackSpeedPct[BASE_ATTACK]` clamped to `[0.1f, 1.0f]` so
  owner slows do not propagate) on init, world add, and a 500 ms `PLAYERHOOK_ON_UPDATE` throttle in
  `AscensionBarbarianCompletion.cpp`. Skip `51265` for Barbarians in `AscensionSummonDamage.cpp` so level-up
  `InitStatsForLevel` does not overwrite owner-scaled attack power back to level-only.
- Teach `800478 Crushing Blow` (`+0.22 * Pet_AP`), `800477 Grab` (Effect[2] converted to `SPELL_AURA_DUMMY` and
  consumed for `+30%` on the next Keg Smash or Breath of the North, matching the Grab caster GUID stored in
  `BarbarianGrabState` during `OnAuraApply` with a `player->GetPetGUID()` fallback so it still applies after
  `Pet::Update` removes a slain Ancestor and clears `GetPetGUID()`; `805809` primary splash keeps Effect[2] for
  `572331`), and
  `800476 Odyn's Guidance` through `creature_template_spell` in `zzzz_rev_20261220_01_barbarian_live_parity.sql`
  (native `SUMMON_PET` default spells), with default `800478` autocast enabled once when `CreatedFresh || PETSPELL_NEW`
  after `!pet->isBeingLoaded()` in `EnsureCrushingBlowAutocast` (`CreatedFresh` is recorded in `OnPetAddToWorld`
  because `Player::SummonPet` saves new pets and flips `PETSPELL_NEW` to `PETSPELL_UNCHANGED` before `OnSpellCast`).
- Extend `keepsPetCooldowns` in `Spell::EffectSummonPet` (`src/server/game/Spells/SpellEffects.cpp:4328`) for
  `CLASS_BARBARIAN` (matching Tinker `#10669`) so recalling `51265` with `804834 Ancestor's Call` preserves `Grab`
  (`800477`) and `Odyn's Guidance` (`800476`) cooldowns.
- Mirror `560530 Clanlord's Totem` onto `51265` via `Unit::AddAura` (avoiding `573255` Exhaustion and
  `SPELL_ATTR3_ONLY_ON_PLAYER` target filtering) when the Barbarian owner holds `560530`, syncing duration and
  Effect[0] amount so `560529` fires post-`DealDamage` through `aura_ascension_raid_damage_aura` and
  `Unit::ProcDamageAndSpell` (preserving duel safety, `AscensionPveProtection`, `.cheat god`, and proc filtering).
- Update `spell_proc` for `805780`, `573224`, `573225`, `573064`, and `573077` to `ProcFlags = 20` (auto-attacks plus
  `SPELL_DAMAGE_CLASS_MELEE` spells), `SpellTypeMask = 1`, `SpellPhaseMask = 2` (`PROC_SPELL_PHASE_HIT`, required by
  `SpellMgr::CanSpellTriggerProcOnEvent` for `PROC_FLAG_DONE_SPELL_MELEE_DMG_CLASS`), and `Cooldown = 250` ms, remove
  `spell_ascension_barbarian_conversion` from `805785`, set `SPELL_ATTR4_BOUNCY_CHAIN_MISSILES` on `805785`, `573226`,
  `573227`, and `573065` in `ApplyContracts` so chains bounce to nearby targets regardless of caster facing arc,
  exclude God-King's Might ranks from recursive procs, and cast each Ale rank's own child spell (`573065` for `573064`,
  keeping `805785` for ally `573077`).
- Add `+0.35 * owner_AP` to Frozen Tankard (`805815`, `807806`–`807810`) `EFFECT_1`.
- Scale Decapitate (`Family(info, 1, 2048)`) extra Energy by `0.025f` against non-player-controlled targets and
  `0.015f` against player-controlled targets.

## Consequences

- `apps/coa-gameplay-test/conformance/classes/barbarian.json` updates:
  - `573228 extra_energy`: expected ratio `1.27` -> `1.675` (`1 + 27 * 0.025`).
  - `573064 ale_hits`, `ale_charges`, `ale_ap`, and `705221 ale_procs`: observed spell `805785` -> `573065`.
- Existing scenarios `barbarian-honored-ancestor-level-attack-power-12357.json`,
  `barbarian-ale-god-king-minion-attribution.json`, `barbarian-ancestral-whirl-weapon-damage-15082.json`, and
  `coa-owned-creature-damage-metric-honored-ancestor.json` are updated to match the live-parity behavior, and
  `barbarian-live-parity.json` covers the new mechanics.
- Both hunks in `src/server/game/Entities/Unit/Unit.cpp`, the skip in `src/server/coa/AscensionSummonDamage.cpp`,
  and the `keepsPetCooldowns` check in `src/server/game/Spells/SpellEffects.cpp` are strictly guarded by
  `CLASS_BARBARIAN` (and creature entry `51265` for the scaling/crit hooks; 1 finished class <= 4),
  so under rule 14.5 (ADR 1705) strict-necessity triage classifies this as Tier 1 (`--class 12 --short`), alongside
  proving the five updated Barbarian conformance behaviours.
- Pending world SQL migration `data/sql/updates/pending_db_world/zzzz_rev_20261220_01_barbarian_live_parity.sql`
  sorts after `rev_20260908_06_barbarian_completion.sql` and replaces the Ale `spell_proc` rows via `DELETE` + `INSERT`
  for self-contained idempotency on fresh databases. Because `SUMMON_PET` persists template defaults into
  `character_pet_spell`, reverting the pet kit would also require removing `800478`, `800477`, and `800476` from
  `character_pet_spell` for affected pets.
