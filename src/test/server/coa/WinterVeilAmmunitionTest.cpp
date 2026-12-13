#include "AscensionAmmunitionData.h"
#include <gtest/gtest.h>

using namespace AscensionAmmunition;

TEST(WinterVeilAmmunition, FrostbloomFollowsTheShownWand)
{
    EXPECT_TRUE(ShowFrostbloom(9580125, 9580125, true, true));
    EXPECT_TRUE(ShowFrostbloom(11287, 9580125, true, true));
    EXPECT_FALSE(ShowFrostbloom(9580125, 11287, true, true));
    EXPECT_FALSE(ShowFrostbloom(11287, 11287, true, true));
}

TEST(WinterVeilAmmunition, FrostbloomUsesTheEquippedWandWithoutAppearances)
{
    EXPECT_FALSE(ShowFrostbloom(11287, 9580125, false, true));
    EXPECT_TRUE(ShowFrostbloom(9580125, 11287, false, true));
}

TEST(WinterVeilAmmunition, FrostbloomNeedsSpellVisuals)
{
    EXPECT_FALSE(ShowFrostbloom(9580125, 9580125, true, false));
}

TEST(WinterVeilAmmunition, FrostbloomVisualIsASmallIceLance)
{
    constexpr auto visual = FrostbloomVisual();
    EXPECT_EQ(visual[0], FrostbloomRelease);
    EXPECT_EQ(visual[1], 372u);
    EXPECT_EQ(visual[2], 2971u);
    EXPECT_EQ(visual[3], 4991u);
    EXPECT_EQ(visual[7], 1u);
    EXPECT_EQ(visual[8], 4202u);
    EXPECT_EQ(visual[10], 1u);
    EXPECT_EQ(visual[16], 0xFFFFFFFFu);
}

TEST(WinterVeilAmmunition, OnlyShootAndAutoShotUseSeasonalAmmunition)
{
    EXPECT_TRUE(IsWinterVeilShot(3018));
    EXPECT_TRUE(IsWinterVeilShot(75));
    EXPECT_FALSE(IsWinterVeilShot(5019));
    EXPECT_FALSE(IsWinterVeilShot(2764));
    EXPECT_FALSE(IsWinterVeilShot(3044));
}

TEST(WinterVeilAmmunition, LongbowShootsSnowstarsAndArbalestFrostbells)
{
    EXPECT_EQ(WinterVeilDisplay(9580120, 9580120, true), 958046u);
    EXPECT_EQ(WinterVeilDisplay(1777159, 9580122, true), 958047u);
    EXPECT_EQ(WinterVeilDisplay(1777170, 9580120, true), 958046u);
    EXPECT_EQ(WinterVeilDisplay(9580123, 9580123, true), 0u);
}

TEST(WinterVeilAmmunition, SeasonalAmmunitionFollowsTheShownWeapon)
{
    EXPECT_EQ(WinterVeilDisplay(9580122, 1777170, true), 0u);
    EXPECT_EQ(WinterVeilDisplay(1777159, 9580120, false), 0u);
    EXPECT_EQ(WinterVeilDisplay(9580122, 1777170, false), 958047u);
    EXPECT_EQ(WinterVeilDisplay(1777170, 0, true), 0u);
}

TEST(WinterVeilAmmunition, ViewersWithoutTheStreamedRowSeeThePlainWandShot)
{
    EXPECT_EQ(WandSpellForViewer(FrostbloomRelease, true), FrostbloomRelease);
    EXPECT_EQ(WandSpellForViewer(FrostbloomRelease, false), PlainWandShot);
    EXPECT_EQ(WandSpellForViewer(PlainWandShot, true), PlainWandShot);
}
