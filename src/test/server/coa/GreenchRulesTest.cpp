/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "CoAGreenchRules.h"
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

TEST(GreenchRules, EligibleNeedsLevelSixtyAndAHit)
{
    EXPECT_TRUE(CoAGreench::IsEligible(60, true, 0, 0.0f));
    EXPECT_FALSE(CoAGreench::IsEligible(59, true, 0, 0.0f));
    EXPECT_FALSE(CoAGreench::IsEligible(60, false, 0, 0.0f));
}

TEST(GreenchRules, EligibleWhileTheLastHitIsAtMostThirtySecondsOld)
{
    EXPECT_TRUE(CoAGreench::IsEligible(60, true, 30000, 10.0f));
    EXPECT_FALSE(CoAGreench::IsEligible(60, true, 30001, 10.0f));
}

TEST(GreenchRules, EligibleWithinOneHundredYardsOfTheGreench)
{
    EXPECT_TRUE(CoAGreench::IsEligible(60, true, 1000, 100.0f));
    EXPECT_FALSE(CoAGreench::IsEligible(60, true, 1000, 100.5f));
}

TEST(GreenchRules, NextSlotIsTheNextFullHourDivisibleByTheInterval)
{
    EXPECT_EQ(CoAGreench::NextSlot(LocalTime(15, 2, 59, 59), 3), LocalTime(15, 3, 0, 0));
    EXPECT_EQ(CoAGreench::NextSlot(LocalTime(15, 3, 0, 0), 3), LocalTime(15, 6, 0, 0));
    EXPECT_EQ(CoAGreench::NextSlot(LocalTime(15, 23, 30, 0), 3), LocalTime(16, 0, 0, 0));
}

TEST(GreenchRules, CurrentSlotIsTheLastFullHourDivisibleByTheInterval)
{
    EXPECT_EQ(CoAGreench::CurrentSlot(LocalTime(15, 2, 59, 59), 3), LocalTime(15, 0, 0, 0));
    EXPECT_EQ(CoAGreench::CurrentSlot(LocalTime(15, 3, 0, 0), 3), LocalTime(15, 3, 0, 0));
    EXPECT_EQ(CoAGreench::CurrentSlot(LocalTime(15, 0, 30, 0), 3), LocalTime(15, 0, 0, 0));
    EXPECT_EQ(CoAGreench::CurrentSlot(LocalTime(15, 23, 30, 0), 3), LocalTime(15, 21, 0, 0));
}

TEST(GreenchRules, CurrentSlotNeverLiesInTheFuture)
{
    for (int hour = 0; hour < 24; ++hour)
        for (std::uint32_t interval : { 1u, 2u, 3u, 4u, 6u, 8u, 12u, 24u })
            EXPECT_LE(CoAGreench::CurrentSlot(LocalTime(15, hour, 30, 0), interval), LocalTime(15, hour, 30, 0));
}

TEST(GreenchRules, LandingWindowOnlyCoversTheFirstSecondsAfterASlot)
{
    time_t const slot = LocalTime(15, 3, 0, 0);
    EXPECT_TRUE(CoAGreench::InLandingWindow(slot, slot, 60));
    EXPECT_TRUE(CoAGreench::InLandingWindow(slot + 59, slot, 60));
    EXPECT_FALSE(CoAGreench::InLandingWindow(slot + 60, slot, 60));
    EXPECT_FALSE(CoAGreench::InLandingWindow(slot + 20 * 60, slot, 60));
    EXPECT_FALSE(CoAGreench::InLandingWindow(slot - 1, slot, 60));
}

TEST(GreenchRules, AnnouncementComesTwentyMinutesBeforeTheSlot)
{
    time_t const slot = LocalTime(15, 6, 0, 0);
    EXPECT_EQ(CoAGreench::AnnounceTime(slot, 20), LocalTime(15, 5, 40, 0));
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
    EXPECT_EQ(CoAGreench::GiftPeriod(0, 2), 0);
    EXPECT_EQ(CoAGreench::GiftPeriod(1, 2), 0);
    EXPECT_EQ(CoAGreench::GiftPeriod(2, 2), 1);
    EXPECT_EQ(CoAGreench::GiftPeriod(3, 2), 1);
    EXPECT_EQ(CoAGreench::GiftPeriod(4, 2), 2);
    EXPECT_EQ(CoAGreench::GiftPeriod(-1, 2), -1);
    EXPECT_EQ(CoAGreench::GiftPeriod(-2, 2), -1);
    EXPECT_EQ(CoAGreench::GiftPeriod(-3, 2), -2);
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

TEST(GreenchRules, ScheduledLandingNeedsTheConfigAndWinterVeil)
{
    EXPECT_TRUE(CoAGreench::MayLandOnSchedule(true, true));
    EXPECT_FALSE(CoAGreench::MayLandOnSchedule(true, false));
    EXPECT_FALSE(CoAGreench::MayLandOnSchedule(false, true));
    EXPECT_FALSE(CoAGreench::MayLandOnSchedule(false, false));
}

TEST(GreenchRules, IntervalMustDivideTheDay)
{
    EXPECT_EQ(CoAGreench::ValidIntervalHours(3), 3u);
    EXPECT_EQ(CoAGreench::ValidIntervalHours(8), 8u);
    EXPECT_EQ(CoAGreench::ValidIntervalHours(24), 24u);
    EXPECT_EQ(CoAGreench::ValidIntervalHours(5), 3u);
    EXPECT_EQ(CoAGreench::ValidIntervalHours(0), 3u);
    EXPECT_EQ(CoAGreench::ValidIntervalHours(48), 3u);
}

TEST(GreenchRules, TunePercentIsCapped)
{
    EXPECT_EQ(CoAGreench::ClampTunePct(0), 0u);
    EXPECT_EQ(CoAGreench::ClampTunePct(250), 250u);
    EXPECT_EQ(CoAGreench::ClampTunePct(1000), 1000u);
    EXPECT_EQ(CoAGreench::ClampTunePct(4000000000u), 1000u);
}
