#include "AzzarFaireDuckHuntRules.h"
#include <gtest/gtest.h>

using namespace AzzarFaire::DuckHunt;

TEST(AzzarFaireDuckHunt, RoundTargetMatchesTheLuaTable)
{
    EXPECT_EQ(RoundTarget(1, 5), 1250u);
    EXPECT_EQ(RoundTarget(2, 5), 1625u);
    EXPECT_EQ(RoundTarget(3, 5), 2000u);
    EXPECT_EQ(RoundTarget(11, 5), 5000u);
    EXPECT_EQ(RoundTarget(1, 1), 250u);
}

TEST(AzzarFaireDuckHunt, PerRoundTablesRepeatTheirLastEntry)
{
    EXPECT_EQ(SwarmCap(1), 110u);
    EXPECT_EQ(SwarmCap(2), 130u);
    EXPECT_EQ(SwarmCap(3), 150u);
    EXPECT_EQ(SwarmCap(9), 150u);
    EXPECT_EQ(SwarmSpawn(1), 6u);
    EXPECT_EQ(SwarmSpawn(5), 10u);
    EXPECT_EQ(SwarmSpawn(9), 10u);
    EXPECT_EQ(FrogFirstSeconds(1), 10u);
    EXPECT_EQ(FrogFirstSeconds(3), 8u);
    EXPECT_EQ(FrogFirstSeconds(7), 8u);
    EXPECT_EQ(FrogGroup(1), 5u);
    EXPECT_EQ(FrogGroup(4), 8u);
    EXPECT_EQ(FrogGroup(6), 8u);
}

TEST(AzzarFaireDuckHunt, DucksToSpawnFillsUpToTheCap)
{
    EXPECT_EQ(DucksToSpawn(0, 1), 6u);
    EXPECT_EQ(DucksToSpawn(107, 1), 3u);
    EXPECT_EQ(DucksToSpawn(110, 1), 0u);
    EXPECT_EQ(DucksToSpawn(149, 3), 1u);
}

TEST(AzzarFaireDuckHunt, EveryThirtiethSpawnIsABomb)
{
    EXPECT_TRUE(IsBombSpawn(30));
    EXPECT_TRUE(IsBombSpawn(60));
    EXPECT_FALSE(IsBombSpawn(29));
    EXPECT_FALSE(IsBombSpawn(31));
}

TEST(AzzarFaireDuckHunt, PointsPerTarget)
{
    EXPECT_EQ(Points(TargetKind::Duck, false), 1);
    EXPECT_EQ(Points(TargetKind::Duck, true), 50);
    EXPECT_EQ(Points(TargetKind::Bomb, false), -20);
    EXPECT_EQ(Points(TargetKind::Frog, false), 0);
    EXPECT_EQ(Points(TargetKind::Bear, false), 0);
}

TEST(AzzarFaireDuckHunt, VictoryNeedsACannonAndTheTarget)
{
    EXPECT_TRUE(IsVictory(1, 1250, 1250));
    EXPECT_FALSE(IsVictory(0, 5000, 1250));
    EXPECT_FALSE(IsVictory(5, 1249, 1250));
}

TEST(AzzarFaireDuckHunt, TeamScoreCountsOnlyThePlayersStillInTheArena)
{
    std::vector<Score> const stayed = { { "a", 300, 20 }, { "b", 100, 0 } };
    EXPECT_EQ(TeamScore(stayed), 380);
    EXPECT_EQ(TeamScore(std::vector<Score>{}), 0);
    EXPECT_FALSE(IsVictory(2, TeamScore(stayed), RoundTarget(1, 2)));
    EXPECT_TRUE(IsVictory(2, TeamScore({ { "a", 300, 20 }, { "b", 220, 0 } }), RoundTarget(1, 2)));
}

TEST(AzzarFaireDuckHunt, BearsComeFromRoundTwoAndScaleWithPlayers)
{
    EXPECT_FALSE(BearsInRound(1));
    EXPECT_TRUE(BearsInRound(2));
    EXPECT_EQ(BearCount(1), 1u);
    EXPECT_EQ(BearCount(2), 1u);
    EXPECT_EQ(BearCount(5), 2u);
}

TEST(AzzarFaireDuckHunt, HeatDrainsOverheatsAndCools)
{
    EXPECT_EQ(HeatAfterTick(10), 7u);
    EXPECT_EQ(HeatAfterTick(2), 0u);
    EXPECT_TRUE(Overheated(100));
    EXPECT_FALSE(Overheated(99));
    EXPECT_EQ(HeatAfterStun(130), 60u);
    EXPECT_EQ(HeatAfterStun(40), 40u);
}

TEST(AzzarFaireDuckHunt, PercentDamageNeverZero)
{
    EXPECT_EQ(PercentDamage(10, 2), 1u);
    EXPECT_EQ(PercentDamage(1000, 2), 20u);
    EXPECT_EQ(PercentDamage(1000, 10), 100u);
}

TEST(AzzarFaireDuckHunt, CannonsSitEvenlyOnTheRim)
{
    EXPECT_FLOAT_EQ(CannonAngle(1), 0.0f);
    EXPECT_NEAR(CannonAngle(2), 1.2566f, 0.0001f);
    Point const rim = Polar(7.9f, 0.0f, 12.48f);
    EXPECT_NEAR(rim.x, 5968.09f, 0.01f);
    EXPECT_NEAR(rim.y, -4898.84f, 0.01f);
    EXPECT_NEAR(rim.z, 12.48f, 0.01f);
}

TEST(AzzarFaireDuckHunt, ShotLineHitsTargetsNearTheLine)
{
    Point const muzzle = { 0.0f, 0.0f, 2.0f };
    Point const dest = { 100.0f, 0.0f, 2.0f };
    std::optional<float> const hit = ShotLineHit(muzzle, dest, { 50.0f, 3.0f, 1.5f });
    ASSERT_TRUE(hit.has_value());
    EXPECT_NEAR(*hit, 0.5f, 0.01f);
    EXPECT_FALSE(ShotLineHit(muzzle, dest, { 50.0f, 4.0f, 1.5f }).has_value());
    EXPECT_FALSE(ShotLineHit(muzzle, dest, { -5.0f, 0.0f, 1.5f }).has_value());
    EXPECT_TRUE(ShotLineHit(muzzle, dest, { 108.0f, 0.0f, 1.5f }).has_value());
    EXPECT_FALSE(ShotLineHit(muzzle, dest, { 112.0f, 0.0f, 1.5f }).has_value());
}

TEST(AzzarFaireDuckHunt, BlastRadiusIsEightYards)
{
    EXPECT_TRUE(InBlast({ 0.0f, 0.0f, 0.0f }, { 8.0f, 0.0f, 0.0f }));
    EXPECT_FALSE(InBlast({ 0.0f, 0.0f, 0.0f }, { 8.01f, 0.0f, 0.0f }));
}

TEST(AzzarFaireDuckHunt, ClockFormat)
{
    EXPECT_EQ(FormatClock(300), "5:00");
    EXPECT_EQ(FormatClock(59), "0:59");
    EXPECT_EQ(FormatClock(-4), "0:00");
}

TEST(AzzarFaireDuckHunt, CountdownRoundsUp)
{
    EXPECT_EQ(CountdownLeft(9001), 10u);
    EXPECT_EQ(CountdownLeft(1000), 1u);
    EXPECT_EQ(CountdownLeft(1), 1u);
}

TEST(AzzarFaireDuckHunt, GroundTargetsAreShieldedUntilTheyLand)
{
    EXPECT_FALSE(GroundTargetShootable(false, 19999));
    EXPECT_TRUE(GroundTargetShootable(false, 20000));
    EXPECT_TRUE(GroundTargetShootable(true, 0));
}

TEST(AzzarFaireDuckHunt, GameOverRanksByFinalScore)
{
    std::vector<Score> const ranked = RankForGameOver({ { "a", 5, 0 }, { "b", 10, 20 }, { "c", 30, 0 } });
    ASSERT_EQ(ranked.size(), 3u);
    EXPECT_EQ(ranked[0].name, "c");
    EXPECT_EQ(ranked[1].name, "a");
    EXPECT_EQ(ranked[2].name, "b");
}

TEST(AzzarFaireDuckHunt, PhaseTransitions)
{
    EXPECT_EQ(Next(Phase::Lobby, Event::AllReady), Phase::Countdown);
    EXPECT_EQ(Next(Phase::Countdown, Event::CountdownExpired), Phase::Play);
    EXPECT_EQ(Next(Phase::Play, Event::TimeUp), Phase::Lobby);
    EXPECT_EQ(Next(Phase::Play, Event::NoCannons), Phase::Lobby);
    EXPECT_EQ(Next(Phase::Play, Event::ForcedEnd), Phase::Lobby);
    EXPECT_EQ(Next(Phase::Lobby, Event::LobbyTimeout), Phase::Leaving);
    EXPECT_EQ(Next(Phase::Play, Event::Empty), Phase::Leaving);
    EXPECT_EQ(Next(Phase::Countdown, Event::Stop), Phase::Leaving);
    EXPECT_EQ(Next(Phase::Play, Event::AllReady), Phase::Play);
}

TEST(AzzarFaireDuckHunt, OrbitPathStaysInItsLane)
{
    std::vector<Point> const path = BuildOrbitPath(0.0f, 1, 50.0f, 40.0f, {});
    ASSERT_EQ(path.size(), 5u);
    for (std::size_t leg = 0; leg < path.size(); ++leg)
    {
        float const angle = std::atan2(path[leg].y - Centre.y, path[leg].x - Centre.x);
        EXPECT_NEAR(angle, OrbitStep * float(leg + 1), 0.001f);
        EXPECT_NEAR(std::hypot(path[leg].x - Centre.x, path[leg].y - Centre.y), 50.0f, 0.01f);
        EXPECT_NEAR(path[leg].z, Centre.z + OrbitZMax, 0.01f);
    }
}

TEST(AzzarFaireDuckHunt, FrogAndBearHopsStopAtTheirSpot)
{
    HopResult const far = HopStep({ 0.0f, 0.0f, 0.0f }, { 20.0f, 0.0f, 0.0f }, 8.0f);
    EXPECT_NEAR(far.at.x, 8.0f, 0.001f);
    EXPECT_FALSE(far.last);
    HopResult const near = HopStep({ 0.0f, 0.0f, 0.0f }, { 6.0f, 0.0f, 0.0f }, 8.0f);
    EXPECT_NEAR(near.at.x, 6.0f, 0.001f);
    EXPECT_TRUE(near.last);
}
