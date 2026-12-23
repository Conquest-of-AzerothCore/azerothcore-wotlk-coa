#ifndef COA_ASCENSION_RAID_RELEASE_POLICY_H
#define COA_ASCENSION_RAID_RELEASE_POLICY_H

#include <array>
#include <cstdint>
#include <string_view>

namespace RaidRelease
{
constexpr std::uint32_t MapZulGurub = 309;
constexpr std::uint32_t MapMoltenCore = 409;
constexpr std::uint32_t MapOnyxiasLair = 249;
constexpr std::uint32_t MapBlackwingLair = 469;
constexpr std::uint32_t MapRuinsOfAhnQiraj = 509;
constexpr std::uint32_t MapTempleOfAhnQiraj = 531;
constexpr std::uint32_t MapNaxxramas = 533;
constexpr std::uint32_t MapSetis = 880;
constexpr std::uint32_t MapAzuregos = 881;
constexpr std::uint32_t MapLordKazzak = 882;
constexpr std::uint32_t MapWillOfSoggoth = 883;
constexpr std::uint32_t MapKaldros = 884;
constexpr std::uint32_t MapEmeriss = 885;
constexpr std::uint32_t MapTaerar = 886;
constexpr std::uint32_t MapYsondre = 887;
constexpr std::uint32_t MapLethon = 888;
constexpr std::uint32_t MapKorrimSnowgrave = 889;
constexpr std::uint32_t MapAtalzul = 890;

constexpr std::uint32_t StageHeroicDungeons = 1;
constexpr std::uint32_t StageMythicDungeons = 2;
constexpr std::uint32_t StageZulGurub = 3;
constexpr std::uint32_t StageMoltenCore = 4;
constexpr std::uint32_t StageOnyxiasLair = 5;
constexpr std::uint32_t StageBlackwingLair = 6;
constexpr std::uint32_t StageAhnQiraj = 7;
constexpr std::uint32_t StageNaxxramas = 8;
constexpr std::uint32_t AllReleased = StageNaxxramas;

constexpr std::int32_t MythicStageWorldBossLoot = 978060;
constexpr std::int32_t MoltenCoreStageWorldBossLoot = 978064;

constexpr std::uint32_t DungeonDifficultyHeroic = 1;
constexpr std::uint32_t DungeonDifficultyMythic = 2;

struct RaidStage
{
    std::uint32_t mapId;
    std::uint32_t stage;
};

constexpr std::array<RaidStage, 17> RaidStages = {{
    { MapSetis, StageMythicDungeons },
    { MapAzuregos, StageMythicDungeons },
    { MapZulGurub, StageZulGurub },
    { MapMoltenCore, StageMoltenCore },
    { MapLordKazzak, StageMoltenCore },
    { MapWillOfSoggoth, StageMoltenCore },
    { MapKorrimSnowgrave, StageMoltenCore },
    { MapAtalzul, StageMoltenCore },
    { MapKaldros, StageMoltenCore },
    { MapOnyxiasLair, StageOnyxiasLair },
    { MapBlackwingLair, StageBlackwingLair },
    { MapEmeriss, StageBlackwingLair },
    { MapTaerar, StageBlackwingLair },
    { MapYsondre, StageBlackwingLair },
    { MapLethon, StageBlackwingLair },
    { MapRuinsOfAhnQiraj, StageAhnQiraj },
    { MapTempleOfAhnQiraj, StageAhnQiraj }
}};

constexpr bool IsRaidReleased(std::uint32_t mapId, std::uint32_t releasedStage)
{
    for (RaidStage const& raid : RaidStages)
        if (raid.mapId == mapId)
            return raid.stage <= releasedStage;
    return true;
}

constexpr bool IsDungeonDifficultyReleased(std::uint32_t difficulty, std::uint32_t releasedStage)
{
    if (difficulty == DungeonDifficultyHeroic)
        return StageHeroicDungeons <= releasedStage;
    if (difficulty >= DungeonDifficultyMythic)
        return StageMythicDungeons <= releasedStage;
    return true;
}

constexpr bool IsLootReferenceReleased(std::int32_t reference, std::uint32_t releasedStage)
{
    if (reference == MythicStageWorldBossLoot)
        return releasedStage >= StageMythicDungeons && releasedStage < StageMoltenCore;
    if (reference == MoltenCoreStageWorldBossLoot)
        return releasedStage >= StageMoltenCore;
    return true;
}

constexpr std::array<RaidStage, 7> RaidLootStages = {{
    { MapZulGurub, StageZulGurub },
    { MapMoltenCore, StageMoltenCore },
    { MapOnyxiasLair, StageOnyxiasLair },
    { MapBlackwingLair, StageBlackwingLair },
    { MapRuinsOfAhnQiraj, StageAhnQiraj },
    { MapTempleOfAhnQiraj, StageAhnQiraj },
    { MapNaxxramas, StageNaxxramas }
}};

constexpr std::uint32_t RaidLootStage(std::uint32_t mapId)
{
    for (RaidStage const& raid : RaidLootStages)
        if (raid.mapId == mapId)
            return raid.stage;
    return 0;
}

constexpr std::uint32_t MaxStage(std::uint32_t left, std::uint32_t right)
{
    return left > right ? left : right;
}

constexpr bool StartsWith(std::string_view text, std::string_view prefix)
{
    return text.size() >= prefix.size() && text.substr(0, prefix.size()) == prefix;
}

constexpr bool EndsWith(std::string_view text, std::string_view suffix)
{
    return text.size() >= suffix.size() && text.substr(text.size() - suffix.size()) == suffix;
}

constexpr std::uint32_t MaxClassicLootItemLevel(std::uint32_t releasedStage)
{
    switch (releasedStage)
    {
        case 0:
        case StageHeroicDungeons:
            return 65;
        case StageMythicDungeons:
            return 70;
        case StageZulGurub:
            return 78;
        case StageMoltenCore:
        case StageOnyxiasLair:
            return 83;
        case StageBlackwingLair:
            return 91;
        case StageAhnQiraj:
            return 98;
        default:
            return 0xFFFFFFFFu;
    }
}

constexpr std::string_view LeadingTag(std::string_view description)
{
    if (description.size() < 3 || description.front() != '@')
        return {};
    std::size_t const end = description.find('@', 1);
    if (end == std::string_view::npos)
        return {};
    return description.substr(1, end - 1);
}

constexpr bool IsNumericMythicTag(std::string_view tag)
{
    constexpr std::string_view prefix = "Mythic ";
    if (!StartsWith(tag, prefix) || tag.size() == prefix.size())
        return false;
    bool nonZero = false;
    for (std::size_t i = prefix.size(); i < tag.size(); ++i)
    {
        char const ch = tag[i];
        if (ch < '0' || ch > '9')
            return false;
        if (ch != '0')
            nonZero = true;
    }
    return nonZero;
}

constexpr std::uint32_t ItemRequiredStageFromDescription(std::string_view description)
{
    std::uint32_t stage = 0;
    std::string_view const tag = LeadingTag(description);
    if (!tag.empty())
    {
        if (tag == "Heroic Dungeon" || tag == "Heroic")
            stage = MaxStage(stage, StageHeroicDungeons);
        else if (tag == "Mythic Dungeon" || tag == "Mythic" || IsNumericMythicTag(tag))
            stage = MaxStage(stage, StageMythicDungeons);
        else if (EndsWith(tag, " Zul'Gurub"))
            stage = MaxStage(stage, StageZulGurub);
        else if (EndsWith(tag, " Molten Core"))
            stage = MaxStage(stage, StageMoltenCore);
        else if (EndsWith(tag, " Onyxia") || EndsWith(tag, " Onyxia's Lair"))
            stage = MaxStage(stage, StageOnyxiasLair);
        else if (EndsWith(tag, " Blackwing Lair"))
            stage = MaxStage(stage, StageBlackwingLair);
        else if (EndsWith(tag, " Ruins of Ahn'Qiraj") || EndsWith(tag, " Temple of Ahn'Qiraj"))
            stage = MaxStage(stage, StageAhnQiraj);
        else if (EndsWith(tag, " Naxxramas"))
            stage = MaxStage(stage, StageNaxxramas);
        else if (tag == "Heroic Raid" || tag == "Mythic Raid" || tag == "Ascended Raid")
            stage = MaxStage(stage, StageZulGurub);
    }

    if (description.find("Global Token for Tier 1 ") != std::string_view::npos)
        stage = MaxStage(stage, StageMoltenCore);
    if (description.find("Global Token for Tier 2.5 ") != std::string_view::npos)
        stage = MaxStage(stage, StageAhnQiraj);
    if (description.find("Global Token for Tier 2 Leg") != std::string_view::npos)
        stage = MaxStage(stage, StageMoltenCore);
    if (description.find("Global Token for Tier 2 Head") != std::string_view::npos)
        stage = MaxStage(stage, StageOnyxiasLair);
    if (description.find("Global Token for Tier 2 ") != std::string_view::npos &&
        description.find("Global Token for Tier 2 Leg") == std::string_view::npos &&
        description.find("Global Token for Tier 2 Head") == std::string_view::npos)
        stage = MaxStage(stage, StageBlackwingLair);
    if (description.find("Global Token for Tier 3 ") != std::string_view::npos)
        stage = MaxStage(stage, StageNaxxramas);

    return stage;
}

constexpr std::uint32_t SpecialRaidItemStage(std::uint32_t itemId)
{
    switch (itemId)
    {
        case 2400040:
        case 17204:
        case 18563:
        case 18564:
        case 217204:
        case 318564:
        case 1317204:
            return StageMoltenCore;
        case 21232:
        case 21237:
            return StageAhnQiraj;
        default:
            return 0;
    }
}

constexpr bool IsClassicCombatGear(std::uint32_t itemClass, std::uint32_t inventoryType,
    std::uint32_t quality, std::uint32_t requiredLevel)
{
    return requiredLevel <= 60 && (itemClass == 2 || itemClass == 4) &&
        inventoryType != 0 && inventoryType != 4 && inventoryType != 19 &&
        quality >= 2 && quality <= 5;
}

constexpr bool IsItemAllowedForReleaseStage(std::uint32_t requiredStage, std::uint32_t itemLevel,
    bool classicCombatGear, std::uint32_t effectiveStage)
{
    if (effectiveStage >= AllReleased)
        return true;
    if (requiredStage > effectiveStage)
        return false;
    if (classicCombatGear && itemLevel > MaxClassicLootItemLevel(effectiveStage))
        return false;
    return true;
}

[[nodiscard]] std::uint32_t ReleasedStage();
}

#endif
