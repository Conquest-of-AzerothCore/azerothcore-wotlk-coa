# ADR 1710 — Global smart-healing target priority

- **Status:** accepted
- **Number:** provisional; the owner assigns the final shared number at merge (class-conformance 14.3, 14.4)
- **Date:** 2026-12-17
- **Decided by:** owner ruling 2026-12-17 approving Option 1 (global smart-healing target priority across the server, with minimal runtime overhead) as an intentional QoL and balance divergence from archived Ascension live logs
- **Supersedes:** owner ruling G5 (2026-12-13) on #13957 ("Seismic Wave heals players only", `spell_ascension_seismic_wave::HealPlayersOnly` in commit `1850baa8a1`)
- **Related:** #13957, #13131, #3991, ADR 1705

## Context

- Issue #13957 resolved Seismic Wave hitting pets by adding `HealPlayersOnly` to `spell_ascension_seismic_wave` under owner ruling G5, matching archived May–August 2026 Ascension live combat logs (20,215 Seismic Wave heals, all on players).
- Player feedback on #13957 noted that in 5-player parties an 8-target cap leaves up to 3 healing slots unused when pets and guardians are filtered out unconditionally, and requested a 4-tier priority order so injured players are always protected first while unused slots overflow to injured pets/guardians, full-HP players, and full-HP pets/guardians.
- A codebase and `Spell.dbc` audit showed that patching only `Spell.cpp` (`SelectImplicitConeTargets` and `SelectImplicitAreaTargets`) misses roughly half of CoA's capped heals:
  - 26 of 189 CoA (`SpellFamilyName >= 18`) capped area/cone heal rows (25 of 58 distinct conformance-referenced names) are rewritten to `TARGET_UNIT_TARGET_ALLY` and route through 6 copy-pasted `Allies()` helpers (51 call sites) across `AscensionCultist.cpp`, `AscensionPyromancer.cpp`, `AscensionSunCleric.cpp`, `AscensionTinker.cpp`, `AscensionVenomancer.cpp`, and `AscensionWitchDoctorCompletion.cpp`, bypassing `Spell::SelectImplicitAreaTargets`.
  - All 7 WotLK smart-heal `SpellScript` hooks (`spell_pri_circle_of_healing`, `spell_pri_divine_hymn`, `spell_dru_wild_growth`, `spell_dru_t10_restoration_4p_bonus`, `spell_pal_glyph_of_holy_light`, `spell_sha_ancestral_awakening_proc`, `spell_item_echoes_of_light`) filter and truncate inside `OnObjectAreaTargetSelect` or already carry `MaxAffectedTargets == 0` in DBC.
  - Chain heals (`Spell::SearchChainTargets`), Prayer of Mending (`Unit::HandleAuraRaidProcFromChargeWithValue`), `Spell::EffectAscensionSpreadAura` (`friendly && preserveState`), and CoA custom loops (`Aspect of the Goddess` `801401`, `Dark Liturgy` `572575`/`800781`, `MostInjuredAllies`, `FilterInjuredAllies`, `Synchronize`, `Atonement`, `ReconstructionAllies`, `spell_ascension_pet_lowest_health_allies`) each ran separate sorting or shuffling logic without a unified player-vs-pet tiering rule.
  - `Allies()` carried pre-existing bugs: `center->IsAlive()` null-pointer dereference risk in 5 of 6 copies, missing totem exclusion in 5 of 6 copies, and ignoring `SPELL_ATTR3_ONLY_ON_PLAYER` (wasting cap slots on `805403` Healing Ward, `706255` Rejuvenating Gas, and `806743` Inferno).
  - Replacing `Acore::Containers::RandomResize` and `std::list::sort` (`HealthPctOrderPred`) with naive `std::list::sort` + `std::shuffle` in hot combat ticks would add unnecessary heap allocations, pointer chasing, and RNG calls.

## Options

- **Option 1 (chosen):** Introduce one shared, low-overhead O(N) smart-heal selector in `src/server/game/Spells/` (`AscensionSmartHealPolicy.h`, `AscensionSmartHeal.h`, `AscensionSmartHeal.cpp`), wire it into `Spell.cpp` cone/area/chain selection, `SpellEffects.cpp`, `Unit.cpp`, the WotLK heal scripts, and CoA scripts/unifications (`CollectRaidAllies`), remove `HealPlayersOnly` from `spell_ascension_seismic_wave`, keep an explicit spell opt-out list, and update impacted tests and ADR 1710.
- **Option 2 (engine-only):** Modify only `Spell.cpp`. Leaves ~43% of conformance CoA heals, all WotLK smart-heal scripts, chain heals, Prayer of Mending, and the 6 `Allies()` helpers on different rules. Rejected.
- **Option 3 + 4 (opt-in helper + live-parity status quo):** Add an opt-in CoA helper while keeping `Spell.cpp` untouched and keeping `Seismic Wave` players-only. Rejected by the owner ruling in favor of consistent QoL behavior across heals.

## Decision

- **Module placement without dependency cycles:** Because `src/server/CMakeLists.txt` builds `game` before `coa` and `scripts`, and neither `game` nor `scripts` links `coa`, the shared implementation lives in `src/server/game/Spells/AscensionSmartHealPolicy.h` (pure C++20 header testable without `worldserver`), `src/server/game/Spells/AscensionSmartHeal.h`, and `src/server/game/Spells/AscensionSmartHeal.cpp` (following `AscensionPooledVitality.h` and `AscensionMergedAuraIcons.h`). Internal helpers in `AscensionSmartHeal.cpp` sit in `namespace AscensionSmartHeal::detail` for unity-build safety.
- **Eight-tier target classification (`AscensionSmartHeal::Tier`):**
  - `0 — InjuredPlayer`: `unit->IsPlayer()` with `maxHealth > 0 && health < maxHealth`.
  - `1 — InjuredPetOrGuardian`: player-owned pet/guardian/summon (`IsPet()`, or `IsGuardian()`/`IsSummon()` with player `OwnerGUID` or `TempSummon::GetSummonerGUID`) or raid-flagged assistable NPC (`CREATURE_TYPE_FLAG_TREAT_AS_RAID_UNIT`), when injured, excluding totems, non-combat pets, and `ClassDevice` entries.
  - `2 — FullHealthPlayer`: full-HP players (including degenerate `maxHealth == 0` defensive handling).
  - `3 — FullHealthPetOrGuardian`: full-HP player pets/guardians and `CREATURE_TYPE_FLAG_TREAT_AS_RAID_UNIT` creatures.
  - `4 — InjuredFriendlyNpc`: other injured friendly NPCs (escorts, guards, friendly world NPCs).
  - `5 — FullHealthFriendlyNpc`: full-HP other friendly NPCs.
  - `6 — InjuredClassDevice`: injured totems, `ClassDevice::IsDeviceEntry` turrets/beacons/wards/standards, and non-combat pets/minipets.
  - `7 — FullHealthClassDevice`: full-HP totems, class devices, and minipets.
- **Within-tier ordering and tie-breaking:**
  - Injured tiers (`0, 1, 4, 6`) order by lowest health percentage first using exact `uint64_t` cross-multiplication (`healthA * maxB < healthB * maxA`, normalizing `maxHealth == 0` to `1/1`) to avoid floating-point drift and overflow.
  - `TieBreak::Random` avoids target starvation on equal-HP players or full-HP tiers (necessary for raid QoL and conformance witness distribution on `bloodmage` `681026`, `bloodmage` `572575`, and `witch_doctor` `567736`).
  - `TieBreak::Deterministic` orders ties by ascending `GUID` raw value and is preserved where deterministic selection is required (`AscensionStarcaller.cpp` `Aspect of the Goddess` `801401` and `Spell::EffectAscensionSpreadAura` `friendly && preserveState`).
- **O(N) zero-heap algorithm (`AscensionSmartHealPolicy.h`):**
  - Fast exit before allocation when `maxTargets > 0 && total <= maxTargets` (for unordered `SelectTargets`, 0 sort work and 0 RNG calls).
  - Counting sort into the 8 tier buckets using fixed `std::array` stack storage up to `InlineCapacity = 128` candidates (`heapStorage` fallback only above 128), rewriting `std::list` target nodes in place and erasing the tail (zero `std::list` node allocations).
  - Full buckets fitting within remaining capacity are copied directly with 0 sorting and 0 RNG calls.
  - Only the single boundary bucket (`count > remaining`) is partitioned: `std::nth_element` finds the cutoff HP ratio on injured buckets, partitions strictly-worse vs. tied candidates in O(N), and runs partial Fisher–Yates (`TieBreak::Random`) or `std::partial_sort` (`TieBreak::Deterministic`) solely on the boundary tie slice (`std::min(remaining, tieCount)` RNG calls, vs. N calls in `RandomResize` and O(N log N) list sorts).
- **Engine integration and safety guards:**
  - `Spell::SelectImplicitConeTargets` and `Spell::SelectImplicitAreaTargets` (`src/server/game/Spells/Spell.cpp`) clamp signed `SPELL_AURA_MOD_MAX_AFFECTED_TARGETS` modifiers at `>= 0` (fixing unsigned underflow) and invoke `AscensionSmartHeal::SelectTargets(targets, maxTargets)` only when `IsPlayerOwnedCaster(m_caster)` (`IsPlayer()`, `IsCharmedOwnedByPlayerOrPlayer()`, or `TempSummon` summoner is a player) AND `IsSmartHealSpell(m_spellInfo, effMask, targetType)` holds.
  - `IsSmartHealSpell` requires `targetType.GetCheckType()` to be friendly (`TARGET_CHECK_ALLY`, `TARGET_CHECK_PARTY`, `TARGET_CHECK_RAID`, or `TARGET_CHECK_RAID_CLASS`) and scans all bits of `effMask` for `SPELL_EFFECT_HEAL`, `SPELL_EFFECT_HEAL_MAX_HEALTH`, `SPELL_EFFECT_HEAL_MECHANICAL`, `SPELL_EFFECT_HEAL_PCT`, `SPELL_EFFECT_ASCENSION_RESTORE_BASE_HEALTH_PCT`, `SPELL_AURA_PERIODIC_HEAL`, or `SPELL_AURA_OBS_MOD_HEALTH`. Absorbs (`SPELL_AURA_SCHOOL_ABSORB`) and persistent/area-auras (`SpellAuras.cpp`) are excluded to avoid redirecting turret buffs (`800994` Flak Guns) and non-heal area auras.
  - Explicit opt-out IDs (`detail::OptOutSpellIds`, sorted): `280831` (`Rejuvenating Venom`), `560354` (`Sand Bomb`), `630869` (`Rejuvenating Venom`), `800994` (`Flak Guns`), and `806646` (`King of the Jungle`).
  - `Spell::SearchChainTargets` (`src/server/game/Spells/Spell.cpp`) uses `AscensionSmartHeal::IsBetterChainHealTarget` for player-owned chain heals, prioritizing lower `Tier` before higher raw HP deficit while continuing to skip full-HP units (`health < maxHealth`).
  - `Spell::EffectAscensionSpreadAura` (`src/server/game/Spells/SpellEffects.cpp`) uses `SelectUnits(..., TieBreak::Deterministic, true)` for `friendly && preserveState` (`MiscValue == 5`) when player-owned; `healingBounce` (`MiscValue == 7`) retains nearest-distance priority.
  - `Unit::HandleAuraRaidProcFromChargeWithValue` (`src/server/game/Entities/Unit/Unit.cpp`, Prayer of Mending) selects 1 target via `SelectUnits(nearMembers, 1, TieBreak::Random, true)`.
- **WotLK & CoA script wiring and `Allies()` unification:**
  - Updated WotLK smart-heal hooks in `spell_priest.cpp` (`spell_pri_circle_of_healing`, `spell_pri_divine_hymn`), `spell_druid.cpp` (`spell_dru_t10_restoration_4p_bonus`, `spell_dru_wild_growth`), `spell_paladin.cpp` (`spell_pal_glyph_of_holy_light`), `spell_shaman.cpp` (`spell_sha_ancestral_awakening_proc`), and `spell_item.cpp` (`spell_item_echoes_of_light`).
  - Removed `HealPlayersOnly` from `spell_ascension_seismic_wave` (`src/server/coa/AscensionPrimalistSecondary.cpp`).
  - Updated `spell_ascension_bloodmage_dark_liturgy::PrioritizePlayers` (`AscensionBloodmageSecondary.cpp`) to call `SelectTargets(targets, maxTargets, TieBreak::Random, GetExplTargetUnit())`, preserving explicit-target first priority and `_selectedGuids` cross-effect consistency.
  - Unified the 6 copy-pasted `Allies()` helpers (`AscensionCultist.cpp`, `AscensionPyromancer.cpp`, `AscensionSunCleric.cpp`, `AscensionTinker.cpp`, `AscensionVenomancer.cpp`, `AscensionWitchDoctorCompletion.cpp`) onto `AscensionSmartHeal::CollectRaidAllies`, fixing null `center` handling, uniform totem filtering (`excludeTotems`, with Witch Doctor passing `cap > 0` so uncapped `Spirit Idol` `500961` pulses retain existing cast-count parity), using `TieBreak::Deterministic` when `count == 0` (preserving deterministic tie ordering for uncapped callers such as Cultist `502241` Black Blood and `570249` Infusion without wasting RNG), and passing `SpellInfo const*` at the 3 `SPELL_ATTR3_ONLY_ON_PLAYER` cap-slot waste call sites (`805403` in `AscensionWitchDoctorSummons.cpp`, `706255` in `AscensionTinkerAbilities.cpp`, `806743` in `AscensionPyromancerAuras.cpp`).
  - Wired remaining CoA smart-heal helpers in `AscensionStarcaller.cpp`, `AscensionDummySystemHealing.cpp`, `AscensionDummyFixPaladin.cpp`, `AscensionDummySystemTime.cpp`, `AscensionMysticEnchantScripts.cpp`, `AscensionTaming.cpp`, and `AscensionWildcardReconstruction.cpp`.

## Consequences

- **Gameplay behavior:** Injured players are healed ahead of injured pets/guardians, full-HP players, full-HP pets/guardians, neutral/quest NPCs, and class devices/totems/minipets, while unused cap slots on Seismic Wave and other AoE heals now benefit pets and guardians instead of going wasted in small groups.
- **Intentional live divergence:** Spells whose archived May–August 2026 live behavior was players-only (`Seismic Wave`) or non-smart (`Radiance`, `Vitality for Later`, `Healing Ward` HP ordering, `Revitalise`) now use 8-tier smart healing. Spells that share `effMask` with secondary friendly effects also route those effects through the same smart-heal selection.
- **Performance:** Zero heap allocation up to 128 candidates, zero extra work when `targets.size() <= maxTargets` for unordered selection, and zero sorting of full non-boundary buckets; avoids `std::list::sort` pointer chasing and reduces RNG calls vs. `RandomResize`.
- **Conformance & tests:**
  - `apps/coa-gameplay-test/conformance/kinds/heal_sum.py` gains optional `caster_health: [health, max]` (disabling caster health regeneration when set, matching `allies` health fixtures) so `primalist.json` `572878` `heal_cap_8` places the caster on equal Tier 0 footing with the 9 wounded allies; unit-tested in `apps/coa-gameplay-test/conformance/kinds/test_heal_sum.py`.
  - Replaced `primalist-seismic-wave-heals-players-only-13957.json` with `primalist-seismic-wave-smart-healing-13957.json`, added `smart-healing-allies-and-scripts.json` (covering `Circle of Healing` `34861` and `Healing Ward` `805403` `SPELL_ATTR3_ONLY_ON_PLAYER`), and added `src/test/server/game/Spells/SmartHealPolicyTest.cpp`.
  - Changes shared engine files (`Spell.cpp`, `SpellEffects.cpp`, `Unit.cpp`), WotLK spell scripts, and shared CoA files across multiple classes: triggers **Tier 2** under class-conformance 14.5 (`conformance.py rerun --short --records ~/Projects/coa-conformance-records-repo/records.json`) before merging/opening a PR.
- **Rollback:** Reverting the commit (and restoring `HealPlayersOnly` in `AscensionPrimalistSecondary.cpp`) restores the prior G5 behavior and Ascension live parity with no database migrations involved.
