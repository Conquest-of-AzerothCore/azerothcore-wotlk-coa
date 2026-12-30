#include "AzzarFaireAbyssRules.h"
#include <gtest/gtest.h>

using namespace AzzarFaire::Abyss;

TEST(AzzarFaireAbyss, TilesSitOnTheTempleGrid)
{
    Point const corner = TilePosition(1, 1);
    EXPECT_FLOAT_EQ(corner.x, 780.6f - 3.5f * 14.2f);
    EXPECT_FLOAT_EQ(corner.y, 800.0f - 5.0f * 14.2f);
    EXPECT_FLOAT_EQ(corner.z, 101.0f);
    Point const middle = TilePosition(4, 6);
    EXPECT_FLOAT_EQ(middle.x, 780.6f - 0.5f * 14.2f);
    EXPECT_FLOAT_EQ(middle.y, 800.0f);
    Point const start = PathStart();
    EXPECT_FLOAT_EQ(start.x, 780.6f + 3.5f * 14.2f);
    EXPECT_FLOAT_EQ(start.y, 800.0f);
}

TEST(AzzarFaireAbyss, FirstRowLeavesRoomToFallBeforeTheInvisibleWall)
{
    float const invisibleWallX = 719.7f;
    float const vortexWidth = 2.031f;
    for (int32_t column = 1; column <= Columns; ++column)
        EXPECT_GT(TilePosition(1, column).x - TileHalf, invisibleWallX + vortexWidth);
    EXPECT_LT(Lobby.x, invisibleWallX);
}

TEST(AzzarFaireAbyss, PatternsLeaveTheLuaHoles)
{
    EXPECT_TRUE(PatternHasTile(1, 3, 4));
    EXPECT_FALSE(PatternHasTile(2, 3, 4));
    EXPECT_FALSE(PatternHasTile(2, 6, 9));
    EXPECT_TRUE(PatternHasTile(2, 3, 6));
    EXPECT_TRUE(PatternHasTile(2, 3, 2));
    EXPECT_TRUE(PatternHasTile(2, 4, 4));
    EXPECT_FALSE(PatternHasTile(3, 2, 4));
    EXPECT_TRUE(PatternHasTile(3, 1, 4));
    EXPECT_TRUE(PatternHasTile(3, 8, 8));
    EXPECT_FALSE(PatternHasTile(4, 1, 2));
    EXPECT_TRUE(PatternHasTile(4, 8, 1));
    EXPECT_TRUE(PatternHasTile(4, 1, 1));
}

TEST(AzzarFaireAbyss, LobbySpotsSpreadByTheSlot)
{
    Spot const first = LobbySpot(1);
    EXPECT_FLOAT_EQ(first.x, 681.4f);
    EXPECT_FLOAT_EQ(first.y, 800.0f - 3.0f * 3.5f);
    EXPECT_FLOAT_EQ(first.z, 111.6f);
    Spot const fifth = LobbySpot(5);
    EXPECT_FLOAT_EQ(fifth.x, 681.4f - 3.0f);
    EXPECT_FLOAT_EQ(fifth.y, 800.0f + 1.0f * 3.5f);
}

TEST(AzzarFaireAbyss, StandingOnATileNeedsTheHalfWidthAndHeight)
{
    Point const tile = TilePosition(4, 6);
    EXPECT_TRUE(OnTile(tile, tile.x + 7.2f, tile.y - 7.2f, tile.z + 1.2f));
    EXPECT_FALSE(OnTile(tile, tile.x + 7.4f, tile.y, tile.z));
    EXPECT_FALSE(OnTile(tile, tile.x, tile.y, tile.z - 3.0f));
    EXPECT_FALSE(OnTile(tile, tile.x, tile.y, tile.z + 10.0f));
}

TEST(AzzarFaireAbyss, FallingBelowTheTilesCountsAsAFall)
{
    EXPECT_TRUE(BelowAbyss(78.9f));
    EXPECT_FALSE(BelowAbyss(79.0f));
}

TEST(AzzarFaireAbyss, HitsCrackThenDropTiles)
{
    EXPECT_EQ(Hit(TileState::Down, true), HitResult::Ignored);
    EXPECT_EQ(Hit(TileState::Up, false), HitResult::Cracks);
    EXPECT_EQ(Hit(TileState::Up, true), HitResult::Drops);
    EXPECT_EQ(Hit(TileState::Cracked, false), HitResult::Drops);
}

TEST(AzzarFaireAbyss, SerpentCycleTiming)
{
    EXPECT_EQ(PhaseOffsetSeconds(PhaseKind::Meteor), 10u);
    EXPECT_EQ(PhaseOffsetSeconds(PhaseKind::Starfall), 16u);
    EXPECT_EQ(PhaseOffsetSeconds(PhaseKind::Orbs), 22u);
    EXPECT_EQ(PhaseOffsetSeconds(PhaseKind::Pursuit), 58u);
    EXPECT_EQ(PhaseOffsetSeconds(PhaseKind::Portals), 130u);
    EXPECT_EQ(PhaseOffsetSeconds(PhaseKind::Next), 150u);
    EXPECT_EQ(PortalMarkLifeMs(), 23000u);
}

TEST(AzzarFaireAbyss, StarfallGrowsEachCycle)
{
    EXPECT_EQ(StarCount(1), 8u);
    EXPECT_EQ(StarCount(2), 11u);
    EXPECT_EQ(StarCount(3), 14u);
    EXPECT_EQ(StarDelayMs(1), 3350u);
    EXPECT_EQ(StarDelayMs(8), 5800u);
}

TEST(AzzarFaireAbyss, OrbsComeFasterAsTheMatchRunsOut)
{
    EXPECT_EQ(NextOrbDelayMs(360000), 3000u);
    EXPECT_EQ(NextOrbDelayMs(180000), 2300u);
    EXPECT_EQ(NextOrbDelayMs(0), 1600u);
}

TEST(AzzarFaireAbyss, ChaseSpeedsUpToItsMinimum)
{
    EXPECT_EQ(NextChaseStepMs(2200), 2175u);
    EXPECT_EQ(NextChaseStepMs(1510), 1500u);
    EXPECT_EQ(NextChaseStepMs(1500), 1500u);
}

TEST(AzzarFaireAbyss, PathGrowsAheadOfTheLeaderUpToItsMaximum)
{
    EXPECT_EQ(PathLength(6, 0, 0), 6u);
    EXPECT_EQ(PathLength(6, 3, 1), 9u);
    EXPECT_EQ(PathLength(9, 1, 5), 11u);
    EXPECT_EQ(PathLength(58, 57, 10), 60u);
    EXPECT_EQ(PathLength(12, 2, 2), 12u);
    EXPECT_EQ(PathTilesKept(false), 0u);
    EXPECT_EQ(PathTilesKept(true), 2u);
    EXPECT_EQ(SafePathStart(6, 0), 4u);
    EXPECT_EQ(SafePathStart(6, 5), 6u);
}

TEST(AzzarFaireAbyss, PathStepsAndRises)
{
    Point const start = PathStart();
    Point const first = NextPathPoint(start, 1);
    float const turn = 0.6f * std::sin(0.3f);
    EXPECT_FLOAT_EQ(first.x, start.x + 14.2f * std::cos(turn));
    EXPECT_FLOAT_EQ(first.y, start.y + 14.2f * std::sin(turn));
    EXPECT_FLOAT_EQ(first.z, 101.25f);
    EXPECT_FLOAT_EQ(NextPathPoint({ 0.0f, 0.0f, 108.9f }, 5).z, 109.0f);
}

TEST(AzzarFaireAbyss, PortalsCatchRunnersNearby)
{
    Point const portal = { 10.0f, 10.0f, 105.0f };
    EXPECT_TRUE(InPortal(portal, 13.0f, 14.0f, 112.9f));
    EXPECT_FALSE(InPortal(portal, 13.0f, 14.1f, 105.0f));
    EXPECT_FALSE(InPortal(portal, 10.0f, 10.0f, 113.0f));
}

TEST(AzzarFaireAbyss, CountdownAndHudClock)
{
    EXPECT_EQ(CountdownNumber(0), 10);
    EXPECT_EQ(CountdownNumber(2999), 8);
    EXPECT_EQ(CountdownNumber(3000), 7);
    EXPECT_EQ(CountdownNumber(10000), 0);
    EXPECT_EQ(SecondsLeft(358001), 359u);
    Clock const clock = HudClock(358);
    EXPECT_EQ(clock.minutes, 5u);
    EXPECT_EQ(clock.tens, 5u);
    EXPECT_EQ(clock.ones, 8u);
    EXPECT_FLOAT_EQ(SerpentOrbitStep(), 18.0f / 55.0f);
}

TEST(AzzarFaireAbyss, SurvivorsWinTicketsAndAchievements)
{
    Reward const clean = RewardAtFinish({ true, false, 0 });
    EXPECT_EQ(clean.tickets, 500u);
    EXPECT_TRUE(clean.win);
    EXPECT_TRUE(clean.untouched);
    EXPECT_TRUE(clean.completed);
    Reward const fallen = RewardAtFinish({ true, false, 2 });
    EXPECT_EQ(fallen.tickets, 500u);
    EXPECT_TRUE(fallen.win);
    EXPECT_FALSE(fallen.untouched);
}

TEST(AzzarFaireAbyss, OutOfLivesAfterAFullCyclePaysFiftyAtTheEnd)
{
    Reward const out = RewardAtFinish({ true, true, 3, 150000 });
    EXPECT_EQ(out.tickets, 50u);
    EXPECT_FALSE(out.win);
    EXPECT_FALSE(out.untouched);
    EXPECT_TRUE(out.completed);
}

TEST(AzzarFaireAbyss, OutOfLivesWithinTheFirstCyclePaysNothing)
{
    Reward const early = RewardAtFinish({ true, true, 3, 149999 });
    EXPECT_EQ(early.tickets, 0u);
    EXPECT_FALSE(early.win);
    EXPECT_FALSE(early.completed);
}

TEST(AzzarFaireAbyss, LeaversGetNothingAndDoNotCount)
{
    Reward const gone = RewardAtFinish({ false, false, 0 });
    EXPECT_EQ(gone.tickets, 0u);
    EXPECT_FALSE(gone.win);
    EXPECT_FALSE(gone.completed);
    EXPECT_FALSE(StillPlaying({ false, false, 0 }));
    EXPECT_FALSE(StillPlaying({ true, true, 3 }));
    EXPECT_TRUE(StillPlaying({ true, false, 1 }));
}

TEST(AzzarFaireAbyss, MatchEndsOnTimeOrWhenNobodyIsLeft)
{
    EXPECT_FALSE(MatchOver(1000, 361000, 2));
    EXPECT_TRUE(MatchOver(361000, 361000, 2));
    EXPECT_TRUE(MatchOver(1000, 361000, 0));
}
