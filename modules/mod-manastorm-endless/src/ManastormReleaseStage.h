#ifndef MANASTORM_RELEASE_STAGE_H
#define MANASTORM_RELEASE_STAGE_H

#include "AscensionRaidGearData.h"
#include "AscensionRaidReleasePolicy.h"
#include "Define.h"

#include <algorithm>
#include <array>
#include <string_view>

namespace ManastormReleaseStage
{
    constexpr uint32 AllReleased = RaidRelease::AllReleased;

    struct CacheStage
    {
        uint32 CacheItemEntry;
        uint32 Stage;
    };

    constexpr std::array<CacheStage, 32> RaidCacheStages = {{
        { 1278052, RaidRelease::StageZulGurub }, { 1278053, RaidRelease::StageZulGurub },
        { 1278055, RaidRelease::StageZulGurub }, { 1278057, RaidRelease::StageZulGurub },
        { 1278056, RaidRelease::StageMoltenCore }, { 1278058, RaidRelease::StageMoltenCore },
        { 1278059, RaidRelease::StageMoltenCore }, { 1278060, RaidRelease::StageMoltenCore },
        { 1278062, RaidRelease::StageMoltenCore },
        { 1278061, RaidRelease::StageOnyxiasLair }, { 1278063, RaidRelease::StageOnyxiasLair },
        { 1278064, RaidRelease::StageOnyxiasLair }, { 1278065, RaidRelease::StageOnyxiasLair },
        { 1278067, RaidRelease::StageOnyxiasLair },
        { 1278066, RaidRelease::StageBlackwingLair }, { 1278068, RaidRelease::StageBlackwingLair },
        { 1278069, RaidRelease::StageBlackwingLair }, { 1278071, RaidRelease::StageBlackwingLair },
        { 1278070, RaidRelease::StageAhnQiraj }, { 1278072, RaidRelease::StageAhnQiraj },
        { 1278073, RaidRelease::StageAhnQiraj }, { 1278074, RaidRelease::StageAhnQiraj },
        { 1278075, RaidRelease::StageAhnQiraj }, { 1278076, RaidRelease::StageAhnQiraj },
        { 1278077, RaidRelease::StageAhnQiraj }, { 1278078, RaidRelease::StageAhnQiraj },
        { 1278080, RaidRelease::StageAhnQiraj },
        { 1278079, RaidRelease::StageNaxxramas }, { 1278081, RaidRelease::StageNaxxramas },
        { 1278082, RaidRelease::StageNaxxramas }, { 1278083, RaidRelease::StageNaxxramas },
        { 1278084, RaidRelease::StageNaxxramas }
    }};

    constexpr uint32 RequiredStage(uint32 cacheItemEntry)
    {
        if (cacheItemEntry == 1278051)
            return RaidRelease::StageHeroicDungeons;
        if (cacheItemEntry == 1278054)
            return RaidRelease::StageMythicDungeons;
        for (CacheStage const& cache : RaidCacheStages)
            if (cache.CacheItemEntry == cacheItemEntry)
                return cache.Stage;
        return 0;
    }

    inline uint32 ClassicItemRequiredStage(uint32 itemEntry, std::string_view description)
    {
        uint32 raidGearStage = 0;
        auto const it = std::lower_bound(RaidRelease::RaidGearItems.begin(), RaidRelease::RaidGearItems.end(),
            itemEntry, [](RaidRelease::RaidGear const& entry, uint32 target) { return entry.item < target; });
        if (it != RaidRelease::RaidGearItems.end() && it->item == itemEntry)
            raidGearStage = RaidRelease::RaidLootStage(it->mapId);

        return std::max({
            raidGearStage,
            RaidRelease::SpecialRaidItemStage(itemEntry),
            RaidRelease::ItemRequiredStageFromDescription(description)
        });
    }

    inline bool IsClassicItemAllowedForStage(uint32 itemEntry, std::string_view description,
        uint32 itemClass, uint32 inventoryType, uint32 quality, uint32 requiredLevel,
        uint32 itemLevel, uint32 effectiveStage)
    {
        if (effectiveStage >= RaidRelease::AllReleased)
            return true;
        if (requiredLevel > 60)
            return false;

        uint32 const requiredStage = ClassicItemRequiredStage(itemEntry, description);
        bool const combatGear = RaidRelease::IsClassicCombatGear(itemClass, inventoryType, quality, requiredLevel);
        return RaidRelease::IsItemAllowedForReleaseStage(requiredStage, itemLevel, combatGear, effectiveStage);
    }
}

#endif
