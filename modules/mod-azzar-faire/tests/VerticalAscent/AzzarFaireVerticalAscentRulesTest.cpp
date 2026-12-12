#include "AzzarFaireVerticalAscentRules.h"
#include <gtest/gtest.h>

using namespace AzzarFaire::VerticalAscent;

TEST(AzzarFaireVerticalAscent, CoursesFollowThePortalOrderOfTheLua)
{
    ASSERT_EQ(Courses.size(), 9u);
    EXPECT_EQ(Courses[0].key, "kultiran");
    EXPECT_EQ(Courses[4].key, "emerald");
    EXPECT_EQ(Courses[8].key, "legion");
    for (std::size_t index = 0; index < Courses.size(); ++index)
    {
        EXPECT_EQ(Courses[index].portalEntry, 99641u + index);
        EXPECT_EQ(Courses[index].litDisplay, 137894u + index);
        EXPECT_EQ(IdlePortalDisplay(index), 137903u + index);
        EXPECT_GE(Courses[index].checkpointCount, 3u);
        EXPECT_GE(Courses[index].themeCount, 1u);
    }
    EXPECT_EQ(CourseIndex("naga"), 5u);
    EXPECT_FALSE(CourseIndex("atlantis"));
}

TEST(AzzarFaireVerticalAscent, SpringNameFallsBackToSpring)
{
    EXPECT_EQ(SpringName(Courses[0]), "bed");
    EXPECT_EQ(SpringName(Courses[4]), "spring");
    EXPECT_EQ(SpringName(Courses[5]), "fountain");
}

TEST(AzzarFaireVerticalAscent, CheckpointTouchUsesRadiusAndAltHeights)
{
    Target const& titanFirst = Courses[2].checkpoints[0];
    EXPECT_EQ(TouchedHeight(titanFirst, { 4915.11f, -4645.08f, 38.09f }), 38.09f);
    EXPECT_EQ(TouchedHeight(titanFirst, { 4917.0f, -4645.08f, 33.0f }), 32.78f);
    EXPECT_EQ(TouchedHeight(titanFirst, { 4915.11f, -4645.08f, 16.0f }), 16.73f);
    EXPECT_FALSE(TouchedHeight(titanFirst, { 4915.11f, -4645.08f, 25.0f }));
    EXPECT_FALSE(TouchedHeight(titanFirst, { 4920.0f, -4645.08f, 38.09f }));
}

TEST(AzzarFaireVerticalAscent, RespawnPointPrefersTheAltHeightThenTheStatueSpot)
{
    Target const& titanFirst = Courses[2].checkpoints[0];
    Point const alt = RespawnPoint(titanFirst, 32.78f);
    EXPECT_FLOAT_EQ(alt.z, 32.78f);
    EXPECT_FLOAT_EQ(alt.x, 4915.11f);

    Target const& nagaThird = Courses[5].checkpoints[2];
    Point const beside = RespawnPoint(nagaThird, nagaThird.pos.z);
    EXPECT_FLOAT_EQ(beside.x, 5169.104f);
    EXPECT_FLOAT_EQ(beside.z, 43.099f);

    Target const& plain = Courses[1].checkpoints[0];
    EXPECT_FLOAT_EQ(RespawnPoint(plain, plain.pos.z).x, plain.pos.x);
}

TEST(AzzarFaireVerticalAscent, SpringAndSafeGround)
{
    Course const& naga = Courses[5];
    EXPECT_TRUE(InSpring(naga, { 5268.99f + 4.9f, -4148.88f, 10.88f + 2.9f }));
    EXPECT_FALSE(InSpring(naga, { 5268.99f + 5.1f, -4148.88f, 10.88f }));
    EXPECT_FALSE(InSpring(naga, { 5268.99f, -4148.88f, 10.88f + 3.1f }));
    EXPECT_TRUE(OnSafeGround(naga, { 5294.001f - 29.0f, -4151.0747f, 9.95f }));
    EXPECT_TRUE(OnSafeGround(naga, { 5268.99f - 7.4f, -4148.88f, 9.95f }));
    EXPECT_FALSE(OnSafeGround(naga, { 5220.2f, -4148.0f, 9.95f }));
}

TEST(AzzarFaireVerticalAscent, FallNeedsProgressUnlessTheFloorIsLava)
{
    Course const& mechagnome = Courses[1];
    EXPECT_FALSE(IsFall(mechagnome, 10.0f, false, true, 0, false));
    EXPECT_TRUE(IsFall(mechagnome, 10.0f, false, true, 1, false));
    EXPECT_TRUE(IsFall(mechagnome, 10.0f, false, true, 0, true));
    EXPECT_FALSE(IsFall(mechagnome, 13.0f, false, true, 1, true));
    EXPECT_FALSE(IsFall(mechagnome, 10.0f, true, true, 1, true));
    EXPECT_FALSE(IsFall(mechagnome, 10.0f, false, false, 1, true));

    Course const& volcanic = Courses[3];
    EXPECT_TRUE(IsFall(volcanic, 10.5f, false, true, 0, false));
    EXPECT_FALSE(IsFall(volcanic, 10.7f, false, true, 0, false));
    EXPECT_TRUE(HasClimbed(mechagnome, 16.0f));
    EXPECT_FALSE(HasClimbed(mechagnome, 15.9f));
}

TEST(AzzarFaireVerticalAscent, RouletteRunsTwoLapsAndSlowsDown)
{
    EXPECT_EQ(RouletteSteps(0, 0), 18u);
    EXPECT_EQ(RouletteSteps(2, 7), 23u);
    EXPECT_EQ(RouletteSteps(7, 2), 22u);
    EXPECT_EQ(RouletteIndex(7, 23), 3u);
    EXPECT_EQ(RouletteIndex(2, RouletteSteps(2, 7)), 7u);
    EXPECT_EQ(RouletteDelayMs(10), 180u);
    EXPECT_EQ(RouletteDelayMs(6), 180u);
    EXPECT_EQ(RouletteDelayMs(5), 300u);
    EXPECT_EQ(RouletteDelayMs(0), 900u);
}

TEST(AzzarFaireVerticalAscent, PlacesAndClock)
{
    EXPECT_EQ(PlaceText(1), "First");
    EXPECT_EQ(PlaceText(5), "Fifth");
    EXPECT_EQ(PlaceText(6), "#6");
    EXPECT_EQ(FormatClock(900), "15:00");
    EXPECT_EQ(FormatClock(65), "1:05");
    EXPECT_EQ(FormatClock(-3), "0:00");
}

TEST(AzzarFaireVerticalAscent, WinnerNeedsAnotherRacerStillPresent)
{
    EXPECT_TRUE(EarnsWinner(1, 2));
    EXPECT_TRUE(EarnsWinner(1, 5));
    EXPECT_FALSE(EarnsWinner(1, 1));
    EXPECT_FALSE(EarnsWinner(2, 3));
}

TEST(AzzarFaireVerticalAscent, RunEndsWhenEveryRemainingRacerFinished)
{
    EXPECT_TRUE(RunComplete(1, 1));
    EXPECT_TRUE(RunComplete(3, 3));
    EXPECT_FALSE(RunComplete(3, 2));
    EXPECT_FALSE(RunComplete(0, 0));
}

TEST(AzzarFaireVerticalAscent, ReadyCheckCountsOnlyPresentPlayers)
{
    EXPECT_TRUE(AllPresentReady(2, 2));
    EXPECT_FALSE(AllPresentReady(2, 1));
    EXPECT_FALSE(AllPresentReady(0, 0));
}

TEST(AzzarFaireVerticalAscent, TierAchievementsFollowTheCourseCount)
{
    EXPECT_TRUE(TierAchievements(2).empty());
    EXPECT_EQ(TierAchievements(3), (std::vector<uint32_t>{ AchievementAdept }));
    EXPECT_EQ(TierAchievements(6), (std::vector<uint32_t>{ AchievementAdept, AchievementVeteran }));
    EXPECT_EQ(TierAchievements(9), (std::vector<uint32_t>{ AchievementAdept, AchievementVeteran, AchievementExpert,
        AchievementMaster }));
    EXPECT_EQ(Tickets, 300u);
}

TEST(AzzarFaireVerticalAscent, LobbyAndCourseArrivalSpots)
{
    Spot const first = LobbySlot(1);
    EXPECT_FLOAT_EQ(first.x, 5750.0f);
    EXPECT_FLOAT_EQ(first.y, -4697.8f);
    EXPECT_FLOAT_EQ(first.z, 10.25f);
    Spot const arrival = CourseArrival(Courses[1], 1);
    EXPECT_FLOAT_EQ(arrival.x, 5279.765f + 1.5f);
    EXPECT_FLOAT_EQ(arrival.z, 9.99f);
}

TEST(AzzarFaireVerticalAscent, PortalsAreReachedWithinTheirRadius)
{
    EXPECT_TRUE(AtPortal(ExitPortal, { 5743.1494f + 2.4f, -4693.0547f, 11.0f }));
    EXPECT_FALSE(AtPortal(ExitPortal, { 5743.1494f + 2.6f, -4693.0547f, 9.947f }));
    EXPECT_FALSE(AtPortal(ExitPortal, { 5743.1494f, -4693.0547f, 13.0f }));
    EXPECT_TRUE(AtCoursePortal(Courses[1], { 5707.2f + 2.9f, -4677.3f, 30.0f }));
    EXPECT_FALSE(AtCoursePortal(Courses[1], { 5707.2f + 3.1f, -4677.3f, 9.95f }));
}

TEST(AzzarFaireVerticalAscent, CannonFlightMatchesTheLua)
{
    EXPECT_EQ(CannonFlightMs(15.0f), 800u);
    EXPECT_EQ(CannonFlightMs(45.0f), 1800u);
}
