#include "AzzarFaireWonkaWonkaRules.h"
#include <gtest/gtest.h>

using namespace AzzarFaire::WonkaWonka;

TEST(AzzarFaireWonkaWonka, PodiumSizeMatchesTheLua)
{
    EXPECT_EQ(PodiumSize(0), 0u);
    EXPECT_EQ(PodiumSize(1), 0u);
    EXPECT_EQ(PodiumSize(2), 1u);
    EXPECT_EQ(PodiumSize(3), 1u);
    EXPECT_EQ(PodiumSize(4), 2u);
    EXPECT_EQ(PodiumSize(5), 3u);
}

TEST(AzzarFaireWonkaWonka, RankingSortsByScoreThenSlot)
{
    std::vector<Standing> const order =
        RankForRoundEnd({ { 1, 4, true }, { 2, 9, true }, { 3, 4, true }, { 4, 0, true } });
    ASSERT_EQ(order.size(), 4u);
    EXPECT_EQ(order[0].slot, 2);
    EXPECT_EQ(order[1].slot, 1);
    EXPECT_EQ(order[2].slot, 3);
    EXPECT_EQ(order[3].slot, 4);
}

TEST(AzzarFaireWonkaWonka, LeaversDropOutOfTheRankingAndThePodium)
{
    std::vector<Standing> const order = RankForRoundEnd({ { 1, 30, false }, { 2, 5, true }, { 3, 2, true } });
    ASSERT_EQ(order.size(), 2u);
    EXPECT_EQ(order[0].slot, 2);
    EXPECT_EQ(PodiumSize(uint32_t(order.size())), 1u);
    EXPECT_TRUE(IsWinner(0, PodiumSize(uint32_t(order.size())), order[0].score));
    EXPECT_FALSE(IsWinner(1, PodiumSize(uint32_t(order.size())), order[1].score));
}

TEST(AzzarFaireWonkaWonka, WinnersNeedAPodiumPlaceAndAScore)
{
    EXPECT_TRUE(IsWinner(0, 1, 1));
    EXPECT_FALSE(IsWinner(0, 1, 0));
    EXPECT_FALSE(IsWinner(0, 0, 40));
    EXPECT_TRUE(IsWinner(2, 3, 7));
    EXPECT_FALSE(IsWinner(3, 3, 7));
    EXPECT_TRUE(IsDominator(0, 1, 50));
    EXPECT_FALSE(IsDominator(0, 1, 49));
    EXPECT_FALSE(IsDominator(1, 1, 80));
}

TEST(AzzarFaireWonkaWonka, ScoringAchievements)
{
    EXPECT_TRUE(EarnsSingle(1));
    EXPECT_FALSE(EarnsSingle(2));
    EXPECT_FALSE(EarnsMama(9));
    EXPECT_TRUE(EarnsMama(10));
}

TEST(AzzarFaireWonkaWonka, RoundRewardsAreTheLuaAmounts)
{
    EXPECT_EQ(Tickets, 300u);
    EXPECT_EQ(TicketItem, 558530u);
    EXPECT_EQ(CreditMatch, 379182u);
    EXPECT_EQ(CreditWin, 379183u);
    EXPECT_EQ(QuestBase, 1650232u);
    EXPECT_EQ(QuestDaily, 1650273u);
}

TEST(AzzarFaireWonkaWonka, OneWonkaInFourNeedsTwoBananas)
{
    EXPECT_EQ(WonkaNeed(1), 2u);
    EXPECT_EQ(WonkaNeed(2), 1u);
    EXPECT_EQ(WonkaNeed(4), 1u);
    EXPECT_FALSE(Follows(1, 2));
    EXPECT_TRUE(Follows(2, 2));
    EXPECT_TRUE(Follows(1, 1));
}

TEST(AzzarFaireWonkaWonka, GrenadeStealsHalfTheRolls)
{
    EXPECT_TRUE(GrenadeSteals(1));
    EXPECT_TRUE(GrenadeSteals(50));
    EXPECT_FALSE(GrenadeSteals(51));
    EXPECT_FALSE(GrenadeSteals(100));
}

TEST(AzzarFaireWonkaWonka, SpeedsStayAtTheLuaRates)
{
    EXPECT_FLOAT_EQ(MountRate(false), 2.5f);
    EXPECT_FLOAT_EQ(MountRate(true), 3.5f);
    EXPECT_FLOAT_EQ(FollowerRate(false), 2.875f);
    EXPECT_FALSE(NeedsSpeedFix(2.51f, 2.5f));
    EXPECT_TRUE(NeedsSpeedFix(1.6f, 2.5f));
    EXPECT_TRUE(NeedsSpeedFix(2.4f, 3.5f));
}

TEST(AzzarFaireWonkaWonka, FollowPlacesFanOut)
{
    EXPECT_FLOAT_EQ(FollowDistance(0), 2.0f);
    EXPECT_FLOAT_EQ(FollowDistance(5), 5.0f);
    EXPECT_FLOAT_EQ(FollowDistance(6), 2.0f);
    EXPECT_NEAR(FollowAngle(5), 6.5f - 6.28f, 1e-4f);
}

TEST(AzzarFaireWonkaWonka, JumpAndRoamingDistances)
{
    Jump const lift = JumpFor(LiftBack, LiftUp);
    EXPECT_NEAR(lift.speedXY, 6.0f / (25.0f / 19.29f), 1e-4f);
    EXPECT_FLOAT_EQ(lift.speedZ, 12.5f);
    EXPECT_NEAR(BombAhead(1.5f), 6.3f, 1e-4f);
    EXPECT_NEAR(BombLeg(1.5f), 13.86f, 1e-4f);
    EXPECT_FLOAT_EQ(BombAhead(0.5f), 3.5f);
    EXPECT_FLOAT_EQ(BombLeg(0.5f), 9.0f);
    EXPECT_NEAR(HydraThere(1.2f), 5.04f, 1e-4f);
    EXPECT_EQ(FireMs(), 4800u);
}

TEST(AzzarFaireWonkaWonka, ReadyCheckTimesOut)
{
    EXPECT_EQ(ReadyTimeoutMs(1), 300000u);
    EXPECT_EQ(ReadyTimeoutMs(2), 120000u);
}

TEST(AzzarFaireWonkaWonka, CountdownShowsTenAndFiveToOne)
{
    EXPECT_EQ(CountdownNumber(0), 10u);
    EXPECT_EQ(CountdownNumber(9999), 1u);
    EXPECT_EQ(CountdownNumber(10000), 0u);
    EXPECT_TRUE(ShowsCountdown(10));
    EXPECT_FALSE(ShowsCountdown(9));
    EXPECT_FALSE(ShowsCountdown(6));
    EXPECT_TRUE(ShowsCountdown(5));
    EXPECT_TRUE(ShowsCountdown(1));
    EXPECT_FALSE(ShowsCountdown(0));
}

TEST(AzzarFaireWonkaWonka, ClockAndTimerLines)
{
    EXPECT_EQ(SecondsLeft(480000), 480u);
    EXPECT_EQ(SecondsLeft(479001), 480u);
    EXPECT_EQ(SecondsLeft(-5), 0u);
    ClockDigits const digits = Digits(210);
    EXPECT_EQ(digits.minutes, 3u);
    EXPECT_EQ(digits.tens, 3u);
    EXPECT_EQ(digits.ones, 0u);
    EXPECT_EQ(FormatClock(65), "1:05");
    EXPECT_EQ(TimerLine(180).value_or(""), "3 minutes remaining!");
    EXPECT_EQ(TimerLine(120).value_or(""), "2 minutes remaining!");
    EXPECT_EQ(TimerLine(60).value_or(""), "1 minute remaining!");
    EXPECT_EQ(TimerLine(9).value_or(""), "9s remaining!");
    EXPECT_EQ(TimerLine(0).value_or(""), "0s remaining!");
    EXPECT_FALSE(TimerLine(10).has_value());
    EXPECT_FALSE(TimerLine(240).has_value());
}

TEST(AzzarFaireWonkaWonka, ArrivalStandsSideBySideOnTheRoad)
{
    Point const solo = ArrivalSpot(0, 1, RoadZ);
    EXPECT_FLOAT_EQ(solo.x, Centre.x + 52.0f);
    EXPECT_FLOAT_EQ(solo.y, Centre.y);
    EXPECT_FLOAT_EQ(solo.z, 14.1f);
    EXPECT_FLOAT_EQ(ArrivalSpot(0, 3, RoadZ).y, Centre.y - 2.5f);
    EXPECT_FLOAT_EQ(ArrivalSpot(2, 3, RoadZ).y, Centre.y + 2.5f);
}

TEST(AzzarFaireWonkaWonka, ColoursFollowTheSlotOrder)
{
    EXPECT_STREQ(ColourOf(1).name, "Yellow");
    EXPECT_EQ(ColourOf(2).mount, 99745u);
    EXPECT_EQ(ColourOf(5).achievement, 90237u);
    EXPECT_STREQ(PlaceName(0), "First");
    EXPECT_STREQ(PlaceName(2), "Third");
    EXPECT_EQ(PlaceName(3), nullptr);
}

TEST(AzzarFaireWonkaWonka, RoutesRunOutRoundAndBack)
{
    std::vector<std::vector<Point>> const routes = BuildRoutes();
    ASSERT_EQ(routes.size(), 5u);
    EXPECT_EQ(routes[0].size(), 15u + 22u + 15u);
    EXPECT_EQ(routes[4].size(), 15u + 23u + 15u);
    EXPECT_FLOAT_EQ(routes[0].front().x, Centre.x + 36.0f);
    EXPECT_FLOAT_EQ(routes[0].back().x, Centre.x + 11.1f);
    EXPECT_FLOAT_EQ(routes[4].back().x, Centre.x + 36.0f);
    EXPECT_NEAR(routes[0][15].x, Centre.x + 148.0f * std::cos(3.0f * Pi / 180.0f), 1e-3f);
    EXPECT_NEAR(routes[0][15].y, Centre.y - 148.0f * std::sin(3.0f * Pi / 180.0f), 1e-3f);
    EXPECT_EQ(HydraStartMin(routes[0].size()), 17u);
    EXPECT_EQ(HydraStartMax(routes[0].size()), 49u);
    EXPECT_EQ(HydraDirection(1), -1);
    EXPECT_EQ(HydraDirection(2), 1);
}
