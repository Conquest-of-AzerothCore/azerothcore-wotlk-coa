#ifndef COA_ASCENSION_HIGH_RISK_MATERIALS_POLICY_H
#define COA_ASCENSION_HIGH_RISK_MATERIALS_POLICY_H

#include "AscensionBloodforgedPolicy.h"
#include <cstdint>
#include <string_view>

namespace HighRiskMaterials
{
constexpr std::uint32_t HighRiskAura = 1004019;
constexpr std::uint32_t WarModeAura = 1004119;
constexpr std::uint32_t PveAura = 9931032;
constexpr std::uint32_t BloodforgedEntryOffset = 6000000;

constexpr std::uint32_t ItemEchoesOfBlood = 1303734;
constexpr std::uint32_t ItemBlightroot = 1303738;
constexpr std::uint32_t ItemFeralhide = 1303743;
constexpr std::uint32_t ItemHomiciteOre = 1303752;

constexpr float DefaultMiningChance = 70.0f;
constexpr float DefaultHerbalismChance = 70.0f;
constexpr float DefaultSkinningChance = 30.0f;
constexpr float DefaultDisenchantRareChance = 30.0f;
constexpr float DefaultDisenchantEpicChance = 40.0f;

enum class NodeKind : std::uint8_t
{
    None,
    Mining,
    Herbalism
};

struct Rates
{
    float miningChance = DefaultMiningChance;
    float herbalismChance = DefaultHerbalismChance;
    float skinningChance = DefaultSkinningChance;
    float disenchantRareChance = DefaultDisenchantRareChance;
    float disenchantEpicChance = DefaultDisenchantEpicChance;
};

constexpr float ClampChance(float chance)
{
    return !(chance >= 0.0f) ? 0.0f : chance > 100.0f ? 100.0f : chance;
}

constexpr bool EligibleRuleset(bool hasHighRisk, bool hasWarMode, bool hasPve)
{
    return hasHighRisk || (hasWarMode && !hasPve);
}

constexpr bool EligibleGatheringZone(std::uint32_t zoneId, bool instanceable)
{
    return !instanceable && Bloodforged::IsEndgameZone(zoneId);
}

constexpr std::uint32_t NodeMaterial(NodeKind kind)
{
    switch (kind)
    {
        case NodeKind::Mining:
            return ItemHomiciteOre;
        case NodeKind::Herbalism:
            return ItemBlightroot;
        default:
            return 0;
    }
}

constexpr float NodeChance(NodeKind kind, Rates const& rates)
{
    switch (kind)
    {
        case NodeKind::Mining:
            return rates.miningChance;
        case NodeKind::Herbalism:
            return rates.herbalismChance;
        default:
            return 0.0f;
    }
}

constexpr bool IsBloodforgedEquipment(std::uint32_t entry, bool isWeaponOrArmor, std::string_view name,
    std::string_view description)
{
    if (!isWeaponOrArmor)
        return false;
    if (description.find("Bloodforged") != std::string_view::npos)
        return true;
    return entry >= BloodforgedEntryOffset && name.starts_with("Bloodforged ");
}

constexpr float DisenchantChance(std::uint32_t quality, Rates const& rates)
{
    return quality == 3 ? rates.disenchantRareChance : quality == 4 ? rates.disenchantEpicChance : 0.0f;
}
}

#endif
