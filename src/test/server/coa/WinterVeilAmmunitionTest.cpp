#include "AscensionAmmunitionData.h"
#include <algorithm>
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

TEST(AmmunitionAppearance, EntriesAreSortedByAppearance)
{
    EXPECT_TRUE(std::is_sorted(Entries.begin(), Entries.end(),
        [](Entry const& left, Entry const& right) { return left.AppearanceId < right.AppearanceId; }));
}

TEST(AmmunitionAppearance, MoonPriestArrowHasItsOwnDisplay)
{
    auto const entry = std::find_if(Entries.begin(), Entries.end(),
        [](Entry const& row) { return row.AppearanceId == 9580127; });
    ASSERT_NE(entry, Entries.end());
    EXPECT_EQ(entry->ItemDisplayId, 958051u);
}
