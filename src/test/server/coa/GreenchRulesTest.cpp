/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "CoAGreenchRules.h"
#include <algorithm>
#include <gtest/gtest.h>
#include <set>

namespace
{
time_t LocalTime(int day, int hour, int minute, int second)
{
    std::tm tm{};
    tm.tm_year = 2026 - 1900;
    tm.tm_mon = 11;
    tm.tm_mday = day;
    tm.tm_hour = hour;
    tm.tm_min = minute;
    tm.tm_sec = second;
    tm.tm_isdst = -1;
    return std::mktime(&tm);
}
}

TEST(GreenchRules, HealthStaysAtBaseUpToTenPlayers)
{
    EXPECT_EQ(CoAGreench::ScaledHealth(33220000, 10, 1100000), 33220000u);
    EXPECT_EQ(CoAGreench::ScaledHealth(33220000, 8, 1100000), 33220000u);
    EXPECT_EQ(CoAGreench::ScaledHealth(33220000, 0, 1100000), 33220000u);
}

TEST(GreenchRules, HealthGrowsByAFixedAmountPerPlayerAboveTen)
{
    EXPECT_EQ(CoAGreench::ScaledHealth(33220000, 11, 1100000), 34320000u);
    EXPECT_EQ(CoAGreench::ScaledHealth(33220000, 20, 1100000), 44220000u);
    EXPECT_EQ(CoAGreench::ScaledHealth(33220000, 60, 1100000), 88220000u);
}

TEST(GreenchRules, ScaledHealthStopsAtTheLargestHealth)
{
    EXPECT_EQ(CoAGreench::ScaledHealth(33220000, 5000, 1100000), 4294967295u);
}

TEST(GreenchRules, TheMinimumCanBeLoweredForTests)
{
    EXPECT_EQ(CoAGreench::ScaledHealth(33220000, 6, 1100000, 4), 35420000u);
    EXPECT_EQ(CoAGreench::ScaledHealth(33220000, 3, 1100000, 4), 33220000u);
    EXPECT_EQ(CoAGreench::MechanicCount(1, 9, 5, 4), 2u);
}

TEST(GreenchRules, AThresholdIsReachedAtTheSameHealthTheDamageFloorHolds)
{
    std::uint32_t const maxHealth = 68599304;
    std::uint32_t const floor = CoAGreench::PctOfMaxHealth(maxHealth, 35.0f);
    EXPECT_TRUE(CoAGreench::ReachedPct(floor, maxHealth, 35.0f));
    EXPECT_FALSE(CoAGreench::ReachedPct(floor + 1, maxHealth, 35.0f));
    EXPECT_TRUE(CoAGreench::ReachedPct(1, 34320000, 35.0f));
}

TEST(GreenchRules, MechanicCountGrowsWithPlayers)
{
    EXPECT_EQ(CoAGreench::MechanicCount(3, 25, 5), 6u);
    EXPECT_EQ(CoAGreench::MechanicCount(3, 10, 5), 3u);
    EXPECT_EQ(CoAGreench::MechanicCount(3, 4, 5), 3u);
}

TEST(GreenchRules, BlizzardZonesStopAtFour)
{
    EXPECT_EQ(CoAGreench::BlizzardZones(10), 3u);
    EXPECT_EQ(CoAGreench::BlizzardZones(15), 4u);
    EXPECT_EQ(CoAGreench::BlizzardZones(20), 4u);
    EXPECT_EQ(CoAGreench::BlizzardZones(40), 4u);
}

TEST(GreenchRules, EligibleNeedsLevelSixtyAndAHit)
{
    EXPECT_TRUE(CoAGreench::IsEligible(60, true, CoAGreench::WinterspringZone));
    EXPECT_FALSE(CoAGreench::IsEligible(59, true, CoAGreench::WinterspringZone));
    EXPECT_FALSE(CoAGreench::IsEligible(60, false, CoAGreench::WinterspringZone));
}

TEST(GreenchRules, EligibleAnywhereInWinterspring)
{
    EXPECT_TRUE(CoAGreench::IsEligible(60, true, 618));
    EXPECT_FALSE(CoAGreench::IsEligible(60, true, 493));
    EXPECT_FALSE(CoAGreench::IsEligible(60, true, 361));
}

TEST(GreenchRules, ArenaRadiiFollowTheTreesAndTheArena)
{
    CoAGreench::ArenaRadii const radii = CoAGreench::ArenaRadiiFor(50.0f, 85.0f, 100.0f);
    EXPECT_FLOAT_EQ(radii.trees, 50.0f);
    EXPECT_FLOAT_EQ(radii.sleighCircle, 58.0f);
    EXPECT_FLOAT_EQ(radii.patrol, 75.0f);
    EXPECT_FLOAT_EQ(radii.arena, 85.0f);
    EXPECT_FLOAT_EQ(radii.leash, 80.0f);
    EXPECT_FLOAT_EQ(radii.encounter, 130.0f);
    EXPECT_FLOAT_EQ(radii.clear, 100.0f);
}

TEST(GreenchRules, ClearRadiusIsNeverSmallerThanTheArena)
{
    EXPECT_FLOAT_EQ(CoAGreench::ArenaRadiiFor(50.0f, 85.0f, 50.0f).clear, 85.0f);
    EXPECT_FLOAT_EQ(CoAGreench::ArenaRadiiFor(50.0f, 85.0f, 0.0f).clear, 0.0f);
}

TEST(GreenchRules, ArenaStaysOutsideTheTrees)
{
    EXPECT_FLOAT_EQ(CoAGreench::ArenaRadiiFor(50.0f, 40.0f, 0.0f).arena, 60.0f);
    EXPECT_FLOAT_EQ(CoAGreench::ArenaRadiiFor(2.0f, 85.0f, 0.0f).trees, 10.0f);
}

TEST(GreenchRules, GiftLockoutEndsWhenTheNextGiftPeriodStarts)
{
    std::int64_t const twoDays = CoAGreench::GiftPeriodSeconds(2, 0);
    EXPECT_EQ(CoAGreench::GiftSecondsLeft(0, twoDays), 2 * 86400);
    EXPECT_EQ(CoAGreench::GiftSecondsLeft(86400 + 3600, twoDays), 86400 - 3600);
    EXPECT_EQ(CoAGreench::GiftSecondsLeft(2 * 86400, twoDays), 2 * 86400);
    EXPECT_EQ(CoAGreench::GiftSecondsLeft(-86400, twoDays), 86400);
    EXPECT_EQ(CoAGreench::GiftSecondsLeft(7 * 3600, CoAGreench::GiftPeriodSeconds(0, 6)), 5 * 3600);
}

TEST(GreenchRules, RaidLockIsAppendedToTheRaidInfoList)
{
    std::vector<std::uint8_t> packet = {0, 0, 0, 0};
    ASSERT_TRUE(CoAGreench::AppendRaidLock(packet, 892, 0x1F40000000000001ull, 3600));
    ASSERT_EQ(packet.size(), 4u + 22u);
    EXPECT_EQ(packet[0], 1);
    EXPECT_EQ(packet[4] | packet[5] << 8, 892);
    EXPECT_EQ(packet[20], 1);
    EXPECT_EQ(packet[21], 0);
    EXPECT_EQ(packet[22] | packet[23] << 8, 3600);
}

TEST(GreenchRules, RaidLockIsAddedOnlyOnce)
{
    std::vector<std::uint8_t> packet = {0, 0, 0, 0};
    ASSERT_TRUE(CoAGreench::AppendRaidLock(packet, 892, 1, 60));
    EXPECT_FALSE(CoAGreench::AppendRaidLock(packet, 892, 1, 60));
    EXPECT_EQ(packet.size(), 4u + 22u);
}

TEST(GreenchRules, RaidLockKeepsTheInstancesAlreadyListed)
{
    std::vector<std::uint8_t> packet = {1, 0, 0, 0};
    std::vector<std::uint8_t> const raid = {0x7B, 0x02, 0, 0, 1, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0x10, 0x0E, 0, 0};
    packet.insert(packet.end(), raid.begin(), raid.end());
    ASSERT_TRUE(CoAGreench::AppendRaidLock(packet, 892, 2, 60));
    EXPECT_EQ(packet[0], 2);
    EXPECT_TRUE(std::equal(raid.begin(), raid.end(), packet.begin() + 4));
}

TEST(GreenchRules, RaidLockLeavesAMalformedListAlone)
{
    std::vector<std::uint8_t> packet = {1, 0, 0, 0};
    EXPECT_FALSE(CoAGreench::AppendRaidLock(packet, 892, 2, 60));
    EXPECT_EQ(packet.size(), 4u);
}

TEST(GreenchRules, AGreenchNeverDefeatedLandsAtOnce)
{
    time_t const now = LocalTime(15, 3, 0, 0);
    EXPECT_EQ(CoAGreench::NextLanding(now, 0, 3600), now);
}

TEST(GreenchRules, TheNextGreenchLandsTheRespawnTimeAfterTheDefeat)
{
    time_t const now = LocalTime(15, 3, 10, 0);
    EXPECT_EQ(CoAGreench::NextLanding(now, LocalTime(15, 3, 0, 0), 3600), LocalTime(15, 4, 0, 0));
    EXPECT_EQ(CoAGreench::NextLanding(now, LocalTime(15, 1, 0, 0), 3600), LocalTime(15, 2, 0, 0));
}

TEST(GreenchRules, ADefeatTimeInTheFutureWaitsNoLongerThanTheRespawnTime)
{
    time_t const now = LocalTime(15, 3, 0, 0);
    EXPECT_EQ(CoAGreench::NextLanding(now, LocalTime(16, 3, 0, 0), 3600), LocalTime(15, 4, 0, 0));
}

TEST(GreenchRules, AnnouncementComesTwentyMinutesBeforeTheLanding)
{
    time_t const landing = LocalTime(15, 6, 0, 0);
    EXPECT_EQ(CoAGreench::AnnounceTime(landing, 20), LocalTime(15, 5, 40, 0));
}

TEST(GreenchRules, ScalingNeverGoesDown)
{
    EXPECT_EQ(CoAGreench::ScaledUp(15, 12), 15u);
    EXPECT_EQ(CoAGreench::ScaledUp(15, 18), 18u);
}

TEST(GreenchRules, AreaDamageIsAShareOfMaxHealth)
{
    EXPECT_EQ(CoAGreench::PctOfMaxHealth(20000, 15.0f), 3000u);
    EXPECT_EQ(CoAGreench::PctOfMaxHealth(100000, 0.5f), 500u);
    EXPECT_EQ(CoAGreench::PctOfMaxHealth(10, 3.0f), 1u);
}

TEST(GreenchRules, GiftPeriodsAreTwoDayBlocksFromTheStart)
{
    std::int64_t const day = 86400;
    std::int64_t const twoDays = CoAGreench::GiftPeriodSeconds(2, 0);
    EXPECT_EQ(CoAGreench::GiftPeriod(0, twoDays), 0);
    EXPECT_EQ(CoAGreench::GiftPeriod(2 * day - 1, twoDays), 0);
    EXPECT_EQ(CoAGreench::GiftPeriod(2 * day, twoDays), 1);
    EXPECT_EQ(CoAGreench::GiftPeriod(3 * day, twoDays), 1);
    EXPECT_EQ(CoAGreench::GiftPeriod(4 * day, twoDays), 2);
    EXPECT_EQ(CoAGreench::GiftPeriod(-1, twoDays), -1);
    EXPECT_EQ(CoAGreench::GiftPeriod(-2 * day, twoDays), -1);
    EXPECT_EQ(CoAGreench::GiftPeriod(-3 * day, twoDays), -2);
}

TEST(GreenchRules, GiftPeriodsCanBeSetInHours)
{
    EXPECT_EQ(CoAGreench::GiftPeriodSeconds(1, 12), 36 * 3600);
    std::int64_t const sixHours = CoAGreench::GiftPeriodSeconds(0, 6);
    EXPECT_EQ(CoAGreench::GiftPeriod(6 * 3600 - 1, sixHours), 0);
    EXPECT_EQ(CoAGreench::GiftPeriod(6 * 3600, sixHours), 1);
    EXPECT_EQ(CoAGreench::GiftPeriod(86400, sixHours), 4);
}

TEST(GreenchRules, GiftItemsAreReadAsItemAndCount)
{
    auto const items = CoAGreench::ParseGiftItems("9426001:1  975001:500");
    ASSERT_TRUE(items.has_value());
    ASSERT_EQ(items->size(), 2u);
    EXPECT_EQ((*items)[0].item, 9426001u);
    EXPECT_EQ((*items)[0].count, 1u);
    EXPECT_EQ((*items)[1].item, 975001u);
    EXPECT_EQ((*items)[1].count, 500u);

    auto const none = CoAGreench::ParseGiftItems("");
    ASSERT_TRUE(none.has_value());
    EXPECT_TRUE(none->empty());
}

TEST(GreenchRules, MalformedGiftItemsAreRefused)
{
    for (char const* text : { "975001", "975001:", ":500", "975001:0", "0:5", "975001:-5", "975001:5x", "975001:5:5",
             "975001:5,1414502:5", "99999999999:1" })
        EXPECT_FALSE(CoAGreench::ParseGiftItems(text).has_value()) << text;
}

TEST(GreenchRules, ZeroDaysAndHoursTurnTheGiftLockoutOff)
{
    EXPECT_FALSE(CoAGreench::GiftPeriod(0, CoAGreench::GiftPeriodSeconds(0, 0)).has_value());
    EXPECT_FALSE(CoAGreench::GiftPeriod(5 * 86400, CoAGreench::GiftPeriodSeconds(0, 0)).has_value());
    EXPECT_EQ(CoAGreench::GiftSecondsLeft(5 * 86400, CoAGreench::GiftPeriodSeconds(0, 0)), 0);
}

TEST(GreenchRules, OneWavePerSwoopForTheFirstThreeReindeerTwoForTheLast)
{
    EXPECT_EQ(CoAGreench::WavesBeforeSwoop(0), 1u);
    EXPECT_EQ(CoAGreench::WavesBeforeSwoop(1), 1u);
    EXPECT_EQ(CoAGreench::WavesBeforeSwoop(2), 1u);
    EXPECT_EQ(CoAGreench::WavesBeforeSwoop(3), 2u);
}

TEST(GreenchRules, BellyFlopFallsOffWithDistance)
{
    EXPECT_FLOAT_EQ(CoAGreench::FalloffPct(5.0f, 12.0f, 6.0f, 10.0f, 40.0f), 12.0f);
    EXPECT_FLOAT_EQ(CoAGreench::FalloffPct(25.0f, 12.0f, 6.0f, 10.0f, 40.0f), 9.0f);
    EXPECT_FLOAT_EQ(CoAGreench::FalloffPct(40.0f, 12.0f, 6.0f, 10.0f, 40.0f), 6.0f);
    EXPECT_FLOAT_EQ(CoAGreench::FalloffPct(55.0f, 12.0f, 6.0f, 10.0f, 40.0f), 6.0f);
}

TEST(GreenchRules, TankSpecListsStamina)
{
    EXPECT_TRUE(CoAGreench::IsTankSpec({ 3, 7, 0 }));
    EXPECT_FALSE(CoAGreench::IsTankSpec({ 5, 0, 0 }));
    EXPECT_FALSE(CoAGreench::IsTankSpec({ 0, 0, 0 }));
}

TEST(GreenchRules, TankStatsAreDefenseDodgeParryBlock)
{
    EXPECT_TRUE(CoAGreench::HasTankStats({ { 13, 10 } }));
    EXPECT_TRUE(CoAGreench::HasTankStats({ { 3, 20 }, { 48, 5 } }));
    EXPECT_FALSE(CoAGreench::HasTankStats({ { 7, 20 }, { 3, 10 } }));
    EXPECT_FALSE(CoAGreench::HasTankStats({ { 14, 0 } }));
}

namespace
{
std::set<int> const TankItems = { 2, 4 };
bool IsTankItem(int item) { return TankItems.count(item) > 0; }
}

TEST(GreenchRules, NonTankNeverGetsTankItems)
{
    EXPECT_EQ(CoAGreench::FilterForRole(false, std::vector<int>{ 1, 2, 3, 4 }, IsTankItem), (std::vector<int>{ 1, 3 }));
    EXPECT_TRUE(CoAGreench::FilterForRole(false, std::vector<int>{ 2, 4 }, IsTankItem).empty());
}

TEST(GreenchRules, TankPrefersTankItems)
{
    EXPECT_EQ(CoAGreench::FilterForRole(true, std::vector<int>{ 1, 2, 3, 4 }, IsTankItem), (std::vector<int>{ 2, 4 }));
}

TEST(GreenchRules, TankWithoutTankItemsGetsAll)
{
    EXPECT_EQ(CoAGreench::FilterForRole(true, std::vector<int>{ 1, 3 }, IsTankItem), (std::vector<int>{ 1, 3 }));
}

TEST(GreenchRules, EmptyPoolGivesNothing)
{
    EXPECT_TRUE(CoAGreench::FilterForRole(true, std::vector<int>{}, IsTankItem).empty());
    EXPECT_TRUE(CoAGreench::FilterForRole(false, std::vector<int>{}, IsTankItem).empty());
    EXPECT_TRUE(CoAGreench::WithoutTaken(std::vector<int>{}, [](int) { return false; }).empty());
}

TEST(GreenchRules, TakenItemsAreSkipped)
{
    EXPECT_EQ(CoAGreench::WithoutTaken(std::vector<int>{ 1, 2, 3 }, [](int item) { return item == 2; }),
        (std::vector<int>{ 1, 3 }));
    EXPECT_TRUE(CoAGreench::WithoutTaken(std::vector<int>{ 5 }, [](int item) { return item == 5; }).empty());
}

TEST(GreenchRules, LandingNeedsTheConfigAndWinterVeil)
{
    EXPECT_TRUE(CoAGreench::MayLand(true, true));
    EXPECT_FALSE(CoAGreench::MayLand(true, false));
    EXPECT_FALSE(CoAGreench::MayLand(false, true));
    EXPECT_FALSE(CoAGreench::MayLand(false, false));
}

TEST(GreenchRules, TunePercentIsCapped)
{
    EXPECT_EQ(CoAGreench::ClampTunePct(0), 0u);
    EXPECT_EQ(CoAGreench::ClampTunePct(250), 250u);
    EXPECT_EQ(CoAGreench::ClampTunePct(1000), 1000u);
    EXPECT_EQ(CoAGreench::ClampTunePct(4000000000u), 1000u);
}
