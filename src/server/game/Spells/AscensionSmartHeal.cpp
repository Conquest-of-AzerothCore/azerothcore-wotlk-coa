/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionSmartHeal.h"
#include "CellImpl.h"
#include "ClassDeviceTargeting.h"
#include "Creature.h"
#include "DBCStructure.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Player.h"
#include "Random.h"
#include "SharedDefines.h"
#include "SpellAuraDefines.h"
#include "SpellInfo.h"
#include "TemporarySummon.h"
#include "Unit.h"
#include <algorithm>
#include <array>
#include <vector>

namespace AscensionSmartHeal::detail
{
inline constexpr std::array<uint32, 5> OptOutSpellIds =
{
    280831,
    560354,
    630869,
    800994,
    806646
};

inline uint32 NextRandomIndex(uint32 bound)
{
    return bound > 1 ? urand(0, bound - 1) : 0;
}

inline Candidate MakeCandidate(WorldObject const* object)
{
    Unit const* unit = object ? object->ToUnit() : nullptr;
    if (!unit)
        return Candidate{ 0, 0, object ? object->GetGUID().GetRawValue() : 0, Tier::FullHealthClassDevice };

    return Candidate
    {
        unit->GetHealth(),
        unit->GetMaxHealth(),
        unit->GetGUID().GetRawValue(),
        ClassifyUnit(unit)
    };
}

template <typename PtrType, typename Fn>
void ApplySelection(std::list<PtrType*>& targets, uint32 maxTargets, TieBreak tieBreak, bool keepOrder,
    PtrType* priorityFirst, Fn&& selector)
{
    std::size_t const total = targets.size();
    if (total == 0)
        return;

    std::size_t const effectiveLimit = maxTargets == 0 ? total : std::min<std::size_t>(maxTargets, total);
    if (!keepOrder && maxTargets > 0 && total <= maxTargets)
        return;

    std::array<PtrType*, InlineCapacity> inlineObjects{};
    std::array<Candidate, InlineCapacity> inlineCandidates{};
    std::array<std::size_t, InlineCapacity> inlineIndices{};
    std::vector<PtrType*> heapObjects;
    std::vector<Candidate> heapCandidates;
    std::vector<std::size_t> heapIndices;

    PtrType** objects = inlineObjects.data();
    Candidate* candidates = inlineCandidates.data();
    std::size_t* outIndices = inlineIndices.data();
    if (total > InlineCapacity)
    {
        heapObjects.resize(total);
        heapCandidates.resize(total);
        heapIndices.resize(total);
        objects = heapObjects.data();
        candidates = heapCandidates.data();
        outIndices = heapIndices.data();
    }

    bool hasPriority = false;
    std::size_t count = 0;
    for (PtrType* obj : targets)
    {
        if (!obj)
            continue;
        if (priorityFirst && obj == priorityFirst)
        {
            hasPriority = true;
            continue;
        }
        objects[count] = obj;
        candidates[count] = MakeCandidate(obj);
        ++count;
    }

    std::size_t const remainingLimit = hasPriority && effectiveLimit > 0 ? effectiveLimit - 1 : effectiveLimit;
    std::size_t selected = 0;
    if (remainingLimit > 0 && count > 0)
        selected = selector(std::span<Candidate const>(candidates, count), remainingLimit, tieBreak,
            NextRandomIndex, std::span<std::size_t>(outIndices, count));

    auto keepIt = targets.begin();
    if (hasPriority && effectiveLimit > 0)
    {
        *keepIt = priorityFirst;
        ++keepIt;
    }
    for (std::size_t i = 0; i < selected; ++i, ++keepIt)
        *keepIt = objects[outIndices[i]];
    targets.erase(keepIt, targets.end());
}
}

namespace AscensionSmartHeal
{
Tier ClassifyUnit(Unit const* unit)
{
    if (!unit)
        return Tier::FullHealthClassDevice;

    bool const isPlayer = unit->IsPlayer();
    bool isClassDevice = unit->IsTotem();
    bool isNonCombatPet = false;
    bool isRaidUnitNpc = false;
    bool isPetOrGuardian = false;

    if (!isPlayer)
    {
        if (Creature const* creature = unit->ToCreature())
        {
            CreatureTemplate const* proto = creature->GetCreatureTemplate();
            isClassDevice = isClassDevice || creature->GetCreatureType() == CREATURE_TYPE_TOTEM ||
                ClassDevice::IsDeviceEntry(creature->GetEntry());
            TempSummon const* summon = creature->ToTempSummon();
            isNonCombatPet = creature->GetCreatureType() == CREATURE_TYPE_NON_COMBAT_PET ||
                (summon && summon->m_Properties && summon->m_Properties->Type == SUMMON_TYPE_MINIPET);
            isRaidUnitNpc = proto && (proto->type_flags & CREATURE_TYPE_FLAG_TREAT_AS_RAID_UNIT) != 0;
        }

        TempSummon const* summon = unit->ToTempSummon();
        bool const ownedByPlayer = unit->GetOwnerGUID().IsPlayer() ||
            (summon && summon->GetSummonerGUID().IsPlayer());
        isPetOrGuardian = unit->IsPet() || (ownedByPlayer && (unit->IsGuardian() || unit->IsSummon()));
    }

    return ClassifyTier(isPlayer, isPetOrGuardian, isRaidUnitNpc, isClassDevice, isNonCombatPet,
        unit->GetHealth(), unit->GetMaxHealth());
}

bool IsPlayerOwnedCaster(Unit const* caster)
{
    if (!caster)
        return false;
    if (caster->IsPlayer() || caster->IsCharmedOwnedByPlayerOrPlayer())
        return true;
    TempSummon const* summon = caster->ToTempSummon();
    return summon && summon->GetSummonerGUID().IsPlayer();
}

bool IsSmartHealSpell(SpellInfo const* spellInfo, uint32 effMask, SpellImplicitTargetInfo const& targetType)
{
    if (!spellInfo)
        return false;

    SpellTargetCheckTypes const checkType = targetType.GetCheckType();
    if (checkType != TARGET_CHECK_ALLY && checkType != TARGET_CHECK_PARTY &&
        checkType != TARGET_CHECK_RAID && checkType != TARGET_CHECK_RAID_CLASS)
        return false;

    if (std::binary_search(detail::OptOutSpellIds.begin(), detail::OptOutSpellIds.end(), spellInfo->Id))
        return false;

    for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
    {
        if ((effMask & (1u << i)) == 0)
            continue;

        SpellEffectInfo const& eff = spellInfo->Effects[i];
        if (eff.Effect == SPELL_EFFECT_HEAL || eff.Effect == SPELL_EFFECT_HEAL_MAX_HEALTH ||
            eff.Effect == SPELL_EFFECT_HEAL_MECHANICAL || eff.Effect == SPELL_EFFECT_HEAL_PCT ||
            eff.Effect == SPELL_EFFECT_ASCENSION_RESTORE_BASE_HEALTH_PCT ||
            eff.IsAura(SPELL_AURA_PERIODIC_HEAL) || eff.IsAura(SPELL_AURA_OBS_MOD_HEALTH))
            return true;
    }

    return false;
}

void SelectTargets(std::list<WorldObject*>& targets, uint32 maxTargets, TieBreak tieBreak,
    WorldObject* priorityFirst)
{
    if (maxTargets == 0)
    {
        targets.clear();
        return;
    }

    detail::ApplySelection(targets, maxTargets, tieBreak, false, priorityFirst,
        [](std::span<Candidate const> candidates, std::size_t limit, TieBreak mode,
            auto&& rng, std::span<std::size_t> out)
        {
            return SelectTopIndices(candidates, limit, mode, rng, out);
        });
}

void SelectUnits(std::list<Unit*>& targets, uint32 maxTargets, TieBreak tieBreak, bool keepOrder)
{
    if (!keepOrder && maxTargets == 0)
    {
        targets.clear();
        return;
    }

    if (keepOrder)
    {
        detail::ApplySelection(targets, maxTargets, tieBreak, true, static_cast<Unit*>(nullptr),
            [](std::span<Candidate const> candidates, std::size_t limit, TieBreak mode,
                auto&& rng, std::span<std::size_t> out)
            {
                return SelectOrderedIndices(candidates, limit, mode, rng, out);
            });
        return;
    }

    detail::ApplySelection(targets, maxTargets, tieBreak, false, static_cast<Unit*>(nullptr),
        [](std::span<Candidate const> candidates, std::size_t limit, TieBreak mode,
            auto&& rng, std::span<std::size_t> out)
        {
            return SelectTopIndices(candidates, limit, mode, rng, out);
        });
}

std::list<Unit*> CollectRaidAllies(Player* player, Unit* center, float range, uint32 count,
    bool requireLos, SpellInfo const* spellInfo, TieBreak tieBreak, bool excludeTotems)
{
    std::list<Unit*> result;
    if (!player || !center || !center->IsInWorld() || !center->FindMap() || !player->IsInMap(center))
        return result;

    Acore::AnyUnitInObjectRangeCheck check(center, range);
    Acore::UnitListSearcher<Acore::AnyUnitInObjectRangeCheck> searcher(center, result, check);
    Cell::VisitObjects(center, searcher, range);

    if (center->IsAlive() && std::find(result.begin(), result.end(), center) == result.end())
        result.push_back(center);

    bool const onlyPlayers = spellInfo && spellInfo->HasAttribute(SPELL_ATTR3_ONLY_ON_PLAYER);
    bool const notPlayerControlledNpc = spellInfo && spellInfo->HasAttribute(SPELL_ATTR5_NOT_ON_PLAYER_CONTROLLED_NPC);

    result.remove_if([player, center, requireLos, onlyPlayers, notPlayerControlledNpc, excludeTotems](Unit* unit)
    {
        return !unit || !unit->IsAlive() || !center->InSamePhase(unit) || !player->InSamePhase(unit) ||
            (unit != player && !player->IsInRaidWith(unit)) || !player->IsFriendlyTo(unit) ||
            (excludeTotems && (unit->IsTotem() || unit->GetCreatureType() == CREATURE_TYPE_TOTEM)) ||
            (onlyPlayers && !unit->IsPlayer()) ||
            (notPlayerControlledNpc && !unit->IsPlayer() && unit->IsControlledByPlayer()) ||
            (requireLos && !center->IsWithinLOSInMap(unit));
    });

    TieBreak const effectiveTieBreak = count == 0 ? TieBreak::Deterministic : tieBreak;
    SelectUnits(result, count, effectiveTieBreak, true);
    return result;
}

bool IsBetterChainHealTarget(Unit const* candidate, Unit const* best)
{
    if (!candidate || !best)
        return candidate != nullptr;

    uint32 const candidateDeficit = candidate->GetMaxHealth() > candidate->GetHealth()
        ? candidate->GetMaxHealth() - candidate->GetHealth() : 0;
    uint32 const bestDeficit = best->GetMaxHealth() > best->GetHealth()
        ? best->GetMaxHealth() - best->GetHealth() : 0;
    if (candidateDeficit == 0)
        return false;
    if (bestDeficit == 0)
        return true;

    Tier const candidateTier = ClassifyUnit(candidate);
    Tier const bestTier = ClassifyUnit(best);
    if (candidateTier != bestTier)
        return static_cast<uint8>(candidateTier) < static_cast<uint8>(bestTier);

    return candidateDeficit > bestDeficit;
}
}
