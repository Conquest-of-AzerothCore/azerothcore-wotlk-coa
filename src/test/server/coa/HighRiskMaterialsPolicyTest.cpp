#include "AscensionHighRiskMaterialsPolicy.h"
#include <gtest/gtest.h>
#include <limits>

TEST(HighRiskMaterialsPolicy, EligibleRulesetRequiresHighRiskOrWarModeWithoutPve)
{
    EXPECT_TRUE(HighRiskMaterials::EligibleRuleset(true, false, false));
    EXPECT_TRUE(HighRiskMaterials::EligibleRuleset(true, false, true));
    EXPECT_TRUE(HighRiskMaterials::EligibleRuleset(false, true, false));
    EXPECT_FALSE(HighRiskMaterials::EligibleRuleset(false, true, true));
    EXPECT_FALSE(HighRiskMaterials::EligibleRuleset(false, false, true));
    EXPECT_FALSE(HighRiskMaterials::EligibleRuleset(false, false, false));
}

TEST(HighRiskMaterialsPolicy, EligibleGatheringZoneMatchesOpenWorldEndgameZonesOnly)
{
    for (std::uint32_t zone : { 28u, 139u, 46u, 4u, 16u, 618u, 490u, 1377u })
    {
        EXPECT_TRUE(HighRiskMaterials::EligibleGatheringZone(zone, false));
        EXPECT_FALSE(HighRiskMaterials::EligibleGatheringZone(zone, true));
    }
    EXPECT_FALSE(HighRiskMaterials::EligibleGatheringZone(12u, false));
    EXPECT_FALSE(HighRiskMaterials::EligibleGatheringZone(440u, false));
}

TEST(HighRiskMaterialsPolicy, NodeMaterialAndChanceFollowNodeKind)
{
    HighRiskMaterials::Rates const rates;
    EXPECT_EQ(HighRiskMaterials::NodeMaterial(HighRiskMaterials::NodeKind::Mining),
        HighRiskMaterials::ItemHomiciteOre);
    EXPECT_EQ(HighRiskMaterials::NodeMaterial(HighRiskMaterials::NodeKind::Herbalism),
        HighRiskMaterials::ItemBlightroot);
    EXPECT_EQ(HighRiskMaterials::NodeMaterial(HighRiskMaterials::NodeKind::None), 0u);
    EXPECT_FLOAT_EQ(HighRiskMaterials::NodeChance(HighRiskMaterials::NodeKind::Mining, rates), 70.0f);
    EXPECT_FLOAT_EQ(HighRiskMaterials::NodeChance(HighRiskMaterials::NodeKind::Herbalism, rates), 70.0f);
    EXPECT_FLOAT_EQ(HighRiskMaterials::NodeChance(HighRiskMaterials::NodeKind::None, rates), 0.0f);
}

TEST(HighRiskMaterialsPolicy, IsBloodforgedEquipmentRecognizesAllBloodforgedVariants)
{
    EXPECT_TRUE(HighRiskMaterials::IsBloodforgedEquipment(
        6013096, true, "Bloodforged Band of the Hierophant", "@|cFFCC0000Bloodforged|r@"));
    EXPECT_TRUE(HighRiskMaterials::IsBloodforgedEquipment(
        6018464, true, "Gordok Nose Ring", "@|cFFCC0000Bloodforged|r@"));
    EXPECT_TRUE(HighRiskMaterials::IsBloodforgedEquipment(
        6017070, true, "Bloodforged Fang of the Mystics", ""));
    EXPECT_FALSE(HighRiskMaterials::IsBloodforgedEquipment(
        14948, true, "Bloodforged Chestpiece", ""));
    EXPECT_FALSE(HighRiskMaterials::IsBloodforgedEquipment(
        6013096, false, "Bloodforged Band of the Hierophant", "@|cFFCC0000Bloodforged|r@"));
}

TEST(HighRiskMaterialsPolicy, DisenchantChanceCoversRareAndEpicOnly)
{
    HighRiskMaterials::Rates const rates;
    EXPECT_FLOAT_EQ(HighRiskMaterials::DisenchantChance(3, rates), 30.0f);
    EXPECT_FLOAT_EQ(HighRiskMaterials::DisenchantChance(4, rates), 40.0f);
    EXPECT_FLOAT_EQ(HighRiskMaterials::DisenchantChance(2, rates), 0.0f);
    EXPECT_FLOAT_EQ(HighRiskMaterials::DisenchantChance(1, rates), 0.0f);
    EXPECT_FLOAT_EQ(HighRiskMaterials::DisenchantChance(5, rates), 0.0f);
}

TEST(HighRiskMaterialsPolicy, ClampChanceBoundsOutOfRangeAndNanValues)
{
    EXPECT_FLOAT_EQ(HighRiskMaterials::ClampChance(-5.0f), 0.0f);
    EXPECT_FLOAT_EQ(HighRiskMaterials::ClampChance(0.0f), 0.0f);
    EXPECT_FLOAT_EQ(HighRiskMaterials::ClampChance(70.0f), 70.0f);
    EXPECT_FLOAT_EQ(HighRiskMaterials::ClampChance(150.0f), 100.0f);
    EXPECT_FLOAT_EQ(HighRiskMaterials::ClampChance(std::numeric_limits<float>::quiet_NaN()), 0.0f);
}
