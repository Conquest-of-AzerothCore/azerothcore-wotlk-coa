#include "AzzarFaireRainbowRaceRules.h"
#include <gtest/gtest.h>

using namespace AzzarFaire::RainbowRace;

TEST(AzzarFaireRainbowRace, TablesKeepTheLuaSizesAndEnds)
{
    EXPECT_EQ(Track.size(), 253u);
    EXPECT_EQ(Pads.size(), 150u);
    EXPECT_EQ(Boxes.size(), 35u);
    EXPECT_EQ(Coins.size(), 69u);
    EXPECT_FLOAT_EQ(Track.front().x, -1531.62f);
    EXPECT_FLOAT_EQ(Track.front().y, -4788.48f);
    EXPECT_FLOAT_EQ(Track.back().x, -1519.64f);
    EXPECT_FLOAT_EQ(Track.back().z, -1.93f);
    EXPECT_FLOAT_EQ(Coins.back().x, -1619.0f);
    EXPECT_EQ(Coins.back().group, 17u);
    EXPECT_EQ(std::ranges::count(Boxes, FallingRow, &Box::row), 5);
    EXPECT_EQ(Boxes.back().row, 7u);
}

TEST(AzzarFaireRainbowRace, TrackPointsWrapAroundTheLap)
{
    EXPECT_EQ(Wrap(0), 253);
    EXPECT_EQ(Wrap(254), 1);
    EXPECT_EQ(Wrap(-1), 252);
    EXPECT_EQ(CircularDelta(1, 2), -1);
    EXPECT_EQ(CircularDelta(253, 1), -1);
    EXPECT_EQ(CircularDelta(1, 253), 1);
    EXPECT_TRUE(Near(1, 253, 2));
    EXPECT_TRUE(Near(252, 1, 2));
    EXPECT_FALSE(Near(1, 5, 2));
}

TEST(AzzarFaireRainbowRace, GridSitsOnePointBehindTheStartLine)
{
    EXPECT_EQ(GridPoint(), 2);
    EXPECT_NEAR(Heading(2), 6.2757f, 0.001f);
    Spot const first = GridSpot(1);
    EXPECT_NEAR(first.x, -1543.61f, 0.01f);
    EXPECT_NEAR(first.y, -4788.39f, 0.01f);
    Spot const second = GridSpot(2);
    EXPECT_NEAR(second.x, -1543.6475f, 0.01f);
    EXPECT_NEAR(second.y, -4793.3899f, 0.01f);
    Spot const fifth = GridSpot(5);
    EXPECT_NEAR(fifth.y, -4778.3903f, 0.01f);
}

TEST(AzzarFaireRainbowRace, PadsAreReindexedAgainstTheTrack)
{
    EXPECT_EQ(Pads[0].point, 1);
    EXPECT_EQ(NearestTrackPoint(Pads[0].x, Pads[0].y, Pads[0].z), 240);
    EXPECT_EQ(NearestTrackPoint(Pads[2].x, Pads[2].y, Pads[2].z), 7);
    EXPECT_EQ(NearestTrackPoint(Track[99].x, Track[99].y, Track[99].z), 100);
}

TEST(AzzarFaireRainbowRace, TrackerFindsThePointInItsWindow)
{
    Point const at = TrackPoint(50);
    Nearest const nearest = NearestInWindow(45, at.x, at.y, at.z);
    EXPECT_EQ(nearest.point, 50);
    EXPECT_NEAR(nearest.planar, 0.0f, 0.001f);
    EXPECT_NEAR(SegmentFraction(50, at.x, at.y), 0.0f, 0.001f);
    EXPECT_FLOAT_EQ(SegmentDistanceSquared(0.0f, 3.0f, -5.0f, 0.0f, 5.0f, 0.0f), 9.0f);
    EXPECT_FLOAT_EQ(SegmentDistanceSquared(8.0f, 0.0f, -5.0f, 0.0f, 5.0f, 0.0f), 9.0f);
}

TEST(AzzarFaireRainbowRace, OffTrackByDistanceOrFall)
{
    EXPECT_TRUE(IsOffTrack(41.0f, 0.0f, 0.0f));
    EXPECT_TRUE(IsOffTrack(10.0f, -13.0f, 0.0f));
    EXPECT_FALSE(IsOffTrack(10.0f, -11.0f, 0.0f));
}

TEST(AzzarFaireRainbowRace, ThreeLapsFromTheGrid)
{
    int32_t const start = -GridBack;
    EXPECT_EQ(LapsDone(start), -1);
    EXPECT_EQ(start + CircularDelta(1, GridPoint()) * Direction, 0);
    EXPECT_EQ(LapsDone(252), 0);
    EXPECT_EQ(LapsDone(253), 1);
    EXPECT_EQ(LapsDone(759), int32_t(Laps));
}

TEST(AzzarFaireRainbowRace, KartSpeedFormula)
{
    EXPECT_FLOAT_EQ(KartRate({}), 4.1f);
    SpeedState boosted;
    boosted.pad = true;
    boosted.nitro = NitroBonus[2];
    EXPECT_FLOAT_EQ(KartRate(boosted), 8.2f);
    SpeedState slowed;
    slowed.sticky = true;
    slowed.shrunk = true;
    EXPECT_NEAR(KartRate(slowed), 1.23f, 0.0001f);
    SpeedState fury = slowed;
    fury.fury = true;
    EXPECT_NEAR(KartRate(fury), 9.02f, 0.0001f);
    SpeedState draft;
    draft.coinSpeed = true;
    draft.slip = true;
    EXPECT_NEAR(KartRate(draft), 4.1f * 1.32f, 0.0001f);
    EXPECT_TRUE(SpeedNeedsResend(std::nullopt, 4.1f, 0));
    EXPECT_FALSE(SpeedNeedsResend(4.1f, 4.105f, 100));
    EXPECT_TRUE(SpeedNeedsResend(4.1f, 4.2f, 100));
    EXPECT_TRUE(SpeedNeedsResend(4.1f, 4.1f, 2000));
}

TEST(AzzarFaireRainbowRace, OddsTableFollowsTheRollersPlace)
{
    EXPECT_EQ(OddsFor(1, 1), OddsTable::Solo);
    EXPECT_EQ(OddsFor(3, 1), OddsTable::First);
    EXPECT_EQ(OddsFor(3, 2), OddsTable::Middle);
    EXPECT_EQ(OddsFor(3, 3), OddsTable::Last);
    EXPECT_EQ(OddsFor(2, 2), OddsTable::Last);

    std::array<Standing, 3> const standings = { {
        { false, 0, 10.0f, 1 }, { true, 1, 300.0f, 2 }, { false, 0, 5.0f, 3 } } };
    EXPECT_EQ(RollRank(0, standings), 2u);
    EXPECT_EQ(RollRank(2, standings), 3u);
}

TEST(AzzarFaireRainbowRace, WeightedPickWalksTheTable)
{
    EXPECT_EQ(PickItem(OddsTable::Solo, 0.0f), ItemKind::Nitro3);
    EXPECT_EQ(PickItem(OddsTable::Solo, 0.29f), ItemKind::Nitro3);
    EXPECT_EQ(PickItem(OddsTable::Solo, 0.301f), ItemKind::Nitro2);
    EXPECT_EQ(PickItem(OddsTable::Solo, 0.999f), ItemKind::ObsidianFury);
    EXPECT_EQ(PickItem(OddsTable::First, 0.0f), ItemKind::Oil);
    EXPECT_EQ(PickItem(OddsTable::Last, 0.0f), ItemKind::ObsidianFury);
    EXPECT_EQ(PickItem(OddsTable::Middle, 0.999f), ItemKind::SapphireRocket);
}

TEST(AzzarFaireRainbowRace, RankingPutsFinishersFirstThenProgress)
{
    std::array<Standing, 4> const standings = { {
        { false, 0, 20.0f, 1 }, { true, 2, 500.0f, 2 }, { false, 0, 20.0f, 3 }, { true, 1, 400.0f, 4 } } };
    std::vector<std::size_t> const order = RankOrder(standings);
    ASSERT_EQ(order.size(), 4u);
    EXPECT_EQ(order[0], 3u);
    EXPECT_EQ(order[1], 1u);
    EXPECT_EQ(order[2], 0u);
    EXPECT_EQ(order[3], 2u);
}

TEST(AzzarFaireRainbowRace, FinishRewardsMatchTheLua)
{
    FinishReward const winner = FinishRewards(1, 0, 2);
    EXPECT_EQ(winner.tickets, 500u);
    EXPECT_EQ(winner.runes, 4000u);
    EXPECT_TRUE(winner.firstMatch);
    EXPECT_TRUE(winner.safeRoad);
    EXPECT_TRUE(winner.winner);

    FinishReward const second = FinishRewards(2, 3, 3);
    EXPECT_EQ(second.tickets, 300u);
    EXPECT_EQ(second.runes, 0u);
    EXPECT_TRUE(second.firstMatch);
    EXPECT_FALSE(second.safeRoad);
    EXPECT_FALSE(second.winner);
}

TEST(AzzarFaireRainbowRace, ASoloRaceHasNoWin)
{
    FinishReward const solo = FinishRewards(1, 0, 1);
    EXPECT_EQ(solo.tickets, 300u);
    EXPECT_EQ(solo.runes, 0u);
    EXPECT_FALSE(solo.winner);
    EXPECT_TRUE(solo.firstMatch);
    EXPECT_TRUE(solo.safeRoad);
}

TEST(AzzarFaireRainbowRace, ARaceLeftWithOneRacerHasNoWin)
{
    EXPECT_TRUE(FinishRewards(1, 0, 2).winner);
    EXPECT_EQ(FinishRewards(1, 0, 2).runes, 4000u);
    EXPECT_FALSE(FinishRewards(1, 0, 1).winner);
    EXPECT_EQ(FinishRewards(1, 0, 1).runes, 0u);
}

TEST(AzzarFaireRainbowRace, NitroStagesStepDown)
{
    std::optional<NitroUse> const three = NitroFor(ItemKind::Nitro3);
    ASSERT_TRUE(three);
    EXPECT_EQ(three->aura, SpellNitro3);
    EXPECT_FLOAT_EQ(three->bonus, 0.60f);
    EXPECT_EQ(three->next.value(), ItemKind::Nitro2);
    EXPECT_EQ(NitroFor(ItemKind::Nitro2)->next.value(), ItemKind::Nitro1);
    EXPECT_FALSE(NitroFor(ItemKind::Nitro1)->next.has_value());
    EXPECT_FLOAT_EQ(NitroFor(ItemKind::Nitro1)->bonus, 0.25f);
    EXPECT_FALSE(NitroFor(ItemKind::Oil).has_value());
}

TEST(AzzarFaireRainbowRace, CoinsCapAtTenAndHitsCostThree)
{
    EXPECT_EQ(AddCoin(9).coins, 10u);
    EXPECT_FALSE(AddCoin(9).speed);
    EXPECT_EQ(AddCoin(10).coins, 10u);
    EXPECT_TRUE(AddCoin(10).speed);
    EXPECT_EQ(CoinsLost(2), 2u);
    EXPECT_EQ(CoinsLost(5), 3u);
    EXPECT_EQ(CoinIcon(0, false), 255739u);
    EXPECT_EQ(CoinIcon(10, false), 255749u);
    EXPECT_EQ(CoinIcon(3, true), 255750u);
}

TEST(AzzarFaireRainbowRace, RocketFlightIsClamped)
{
    EXPECT_EQ(FlightMs(45.0f, RocketSpeed), 500u);
    EXPECT_EQ(FlightMs(10.0f, RocketSpeed), 400u);
    EXPECT_EQ(FlightMs(900.0f, RocketSpeed), 5000u);
    EXPECT_EQ(FlightMs(100.0f, GreenRocketSpeed), 1000u);
}

TEST(AzzarFaireRainbowRace, StandingsGapAndPasses)
{
    EXPECT_EQ(GapMetres(10.5f, 10.0f), 5);
    EXPECT_TRUE(ShowsGap(5, false));
    EXPECT_FALSE(ShowsGap(5, true));
    EXPECT_FALSE(ShowsGap(0, false));
    EXPECT_FALSE(ShowsGap(10, false));
    EXPECT_TRUE(Passes(10.5f, 10.0f));
    EXPECT_FALSE(Passes(10.3f, 10.0f));
    EXPECT_EQ(PlaceName(1), "1st");
    EXPECT_EQ(PlaceName(5), "5th");
    EXPECT_EQ(PlaceName(6), "#6");
    EXPECT_EQ(FormatClock(94123), "01:34.123");
}

TEST(AzzarFaireRainbowRace, CountdownAndFallingBoxes)
{
    EXPECT_EQ(CountdownLeft(0), 10);
    EXPECT_EQ(CountdownLeft(9999), 1);
    EXPECT_EQ(CountdownLeft(10000), 0);
    EXPECT_EQ(FallDurationMs(0.0f), 2000u);
    EXPECT_EQ(FallDurationMs(1.0f), 3500u);
    EXPECT_EQ(LandAfterMs(0.0f), 9700u);
    EXPECT_EQ(LandAfterMs(1.0f), 8500u);
    EXPECT_NEAR(FallerRate(3000), 12.0f / 3.0f / 7.0f, 0.0001f);
    EXPECT_NEAR(FallerRate(0), 12.0f / 0.5f / 7.0f, 0.0001f);
}

TEST(AzzarFaireRainbowRace, PodiumSpotsByPlace)
{
    EXPECT_FLOAT_EQ(PodiumSpot(1, true).z, 2.49f);
    EXPECT_FLOAT_EQ(PodiumSpot(6, true).y, -4793.6f);
    EXPECT_FLOAT_EQ(PodiumSpot(2, false).y, -4793.6f);
}

TEST(AzzarFaireRainbowRace, ItemsMapKeysAndBarSpells)
{
    EXPECT_EQ(ItemFromKey("mortar").value(), ItemKind::GreenRocket);
    EXPECT_EQ(ItemFromKey("acc3").value(), ItemKind::Nitro3);
    EXPECT_FALSE(ItemFromKey("nope").has_value());
    EXPECT_EQ(ItemFromBar(SpellCrimsonRocket).value(), ItemKind::CrimsonRocket);
    EXPECT_EQ(Info(ItemKind::Oil).icon, 255726u);
    EXPECT_EQ(Info(ItemKind::GreenRocket).bar, 255702u);
    EXPECT_TRUE(IsBarSpell(SpellKlaxon));
    EXPECT_FALSE(IsBarSpell(SpellReturn));
    for (ItemInfo const& info : Items)
        EXPECT_EQ(Info(info.kind).kind, info.kind);
}
