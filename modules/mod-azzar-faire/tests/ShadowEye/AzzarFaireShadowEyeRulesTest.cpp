#include "AzzarFaireShadowEyeRules.h"
#include <gtest/gtest.h>

using namespace AzzarFaire::ShadowEye;

namespace
{
    bool Has(std::vector<uint32_t> const& list, uint32_t value)
    {
        return std::ranges::find(list, value) != list.end();
    }

    constexpr int Open = -1;
    constexpr int Lost = 0;
    constexpr int Survived = 1;

    int Outcome(std::optional<bool> outcome)
    {
        return outcome ? int(*outcome) : Open;
    }
}

TEST(AzzarFaireShadowEye, ArrivalSlotsMatchTheLuaRing)
{
    Spot const first = ArrivalSpot(1);
    EXPECT_NEAR(first.x, 5955.05f, 0.01f);
    EXPECT_NEAR(first.y, -5270.31f, 0.01f);
    EXPECT_NEAR(first.z, 10.5f, 0.001f);
    EXPECT_NEAR(first.o, 1.4108f, 0.0001f);
    Spot const middle = ArrivalSpot(3);
    EXPECT_NEAR(middle.x, 5961.10f, 0.01f);
    EXPECT_NEAR(middle.y, -5270.80f, 0.01f);
    EXPECT_NEAR(middle.o, 1.5708f, 0.0001f);
    Spot const last = ArrivalSpot(5);
    EXPECT_NEAR(last.x, 5967.15f, 0.01f);
    EXPECT_NEAR(last.o, 1.7308f, 0.0001f);
}

TEST(AzzarFaireShadowEye, SnaggAndPortalStandWhereTheLuaPutsThem)
{
    Spot const snagg = SnaggSpot();
    EXPECT_NEAR(snagg.x, 5961.1f, 0.01f);
    EXPECT_NEAR(snagg.y, -5263.8f, 0.01f);
    EXPECT_NEAR(snagg.z, 10.3f, 0.001f);
    EXPECT_NEAR(snagg.o, 4.7124f, 0.0001f);
    Spot const portal = PortalSpot();
    EXPECT_NEAR(portal.x, 5937.61f, 0.01f);
    EXPECT_NEAR(portal.y, -5275.80f, 0.01f);
    EXPECT_NEAR(portal.o, 1.0708f, 0.0001f);
}

TEST(AzzarFaireShadowEye, StartSlotsSpreadEvenlyOnTheStartRing)
{
    Spot const alone = StartSpot(0, 1);
    EXPECT_NEAR(RadiusOf({ alone.x, alone.y, alone.z }), StartRadius, 0.01f);
    EXPECT_NEAR(alone.x, 5961.1f, 0.01f);
    EXPECT_NEAR(alone.y, -5276.8f, 0.01f);
    Spot const opposite = StartSpot(1, 2);
    EXPECT_NEAR(opposite.y, -5188.8f, 0.01f);
    EXPECT_NEAR(opposite.o, NormalizeAngle(Pi / 2.0f + Pi), 0.0001f);
}

TEST(AzzarFaireShadowEye, CrystalsTakeTheLuaFallTimeAndWorth)
{
    EXPECT_EQ(CrystalReadyMs(), 1871u);
    EXPECT_EQ(CrystalWorth(false), 1u);
    EXPECT_EQ(CrystalWorth(true), 5u);
    EXPECT_EQ(CrystalLifeMs, 420000u);
    EXPECT_FLOAT_EQ(CrystalRadiusMin, 26.0f);
    EXPECT_FLOAT_EQ(CrystalRadiusMax, 52.0f);
}

TEST(AzzarFaireShadowEye, ADwarfFitsBetweenTwoCrystals)
{
    EXPECT_LT(2.0f * CrystalReach, CrystalGap);
}

TEST(AzzarFaireShadowEye, ADwarfTakesEveryCrystalAlongItsPath)
{
    Point const from = { 10.0f, 20.0f, 10.5f };
    Point const to = { 14.5f, 20.0f, 10.5f };
    Point const between = { 12.25f, 20.8f, 11.2f };
    EXPECT_GT(Planar(from, between), CrystalReach);
    EXPECT_GT(Planar(to, between), CrystalReach);
    EXPECT_NEAR(DistanceToPath(between, from, to), 0.8f, 0.001f);
    EXPECT_LE(DistanceToPath(between, from, to), CrystalReach);
    EXPECT_GT(DistanceToPath({ 12.25f, 21.6f, 11.2f }, from, to), CrystalReach);
    EXPECT_NEAR(DistanceToPath({ 8.0f, 20.0f, 11.2f }, from, to), 2.0f, 0.001f);
    EXPECT_NEAR(DistanceToPath({ 16.5f, 20.0f, 11.2f }, from, to), 2.0f, 0.001f);
    EXPECT_NEAR(DistanceToPath({ 10.0f, 21.0f, 11.2f }, from, from), 1.0f, 0.001f);
}

TEST(AzzarFaireShadowEye, CountdownCrystalsKeepClearOfAStartSpot)
{
    Spot const start = StartSpot(1, 3);
    EXPECT_FALSE(ClearOfStart({ start.x, start.y, Centre.z }, start));
    EXPECT_FALSE(ClearOfStart({ start.x + 4.9f, start.y, Centre.z }, start));
    EXPECT_FALSE(ClearOfStart({ start.x, start.y - 4.9f, Centre.z }, start));
    EXPECT_TRUE(ClearOfStart({ start.x + 5.1f, start.y, Centre.z }, start));
    EXPECT_GT(StartClearance, CrystalReach);
}

TEST(AzzarFaireShadowEye, HazardsSpeedUpPerRoundDownToTheirFloor)
{
    EXPECT_EQ(TentacleIntervalMs(1), 7000u);
    EXPECT_EQ(TentacleIntervalMs(2), 6400u);
    EXPECT_EQ(TentacleIntervalMs(7), 3500u);
    EXPECT_EQ(VoidWaveIntervalMs(1), 2600u);
    EXPECT_EQ(VoidWaveIntervalMs(7), 1700u);
    EXPECT_EQ(VoidWaveIntervalMs(9), 1500u);
    EXPECT_EQ(OrbsPerSpoke(1), 4u);
    EXPECT_EQ(OrbsPerSpoke(2), 5u);
    EXPECT_EQ(OrbsPerSpoke(3), 6u);
    EXPECT_EQ(OrbsPerSpoke(7), 6u);
}

TEST(AzzarFaireShadowEye, VoidWavesTravelFromThePitToTheWall)
{
    EXPECT_EQ(VoidWaveLifeMs(), 20733u);
    EXPECT_FLOAT_EQ(VoidWaveRadius(0), 4.0f);
    EXPECT_FLOAT_EQ(VoidWaveRadius(1000), 7.0f);
    EXPECT_FLOAT_EQ(VoidWaveRadius(10000), 34.0f);
}

TEST(AzzarFaireShadowEye, TheDarkRimClosesHoldsOpensAndRests)
{
    EXPECT_FLOAT_EQ(RimScale(0), 0.9f);
    EXPECT_NEAR(RimScale(22500), 0.775f, 0.0001f);
    EXPECT_FLOAT_EQ(RimScale(45000), 0.65f);
    EXPECT_FLOAT_EQ(RimScale(49999), 0.65f);
    EXPECT_NEAR(RimScale(55000), 0.775f, 0.0001f);
    EXPECT_FLOAT_EQ(RimScale(60000), 0.9f);
    EXPECT_FLOAT_EQ(RimScale(69999), 0.9f);
    EXPECT_FLOAT_EQ(RimScale(70000), 0.9f);
    EXPECT_NEAR(RimScale(70000 + 22500), 0.775f, 0.0001f);
}

TEST(AzzarFaireShadowEye, ConesCatchOnlyAlongTheirBearing)
{
    float const east = 0.0f;
    EXPECT_TRUE(InCone(Polar(30.0f, 0.1f, Centre.z), east));
    EXPECT_FALSE(InCone(Polar(30.0f, 0.2f, Centre.z), east));
    EXPECT_FALSE(InCone(Polar(10.0f, 0.0f, Centre.z), east));
    EXPECT_FALSE(InCone(Polar(63.0f, 0.0f, Centre.z), east));
    EXPECT_TRUE(InCone(Polar(40.0f, TwoPi - 0.1f, Centre.z), east));
}

TEST(AzzarFaireShadowEye, AnglesWrapLikeTheLuaModulo)
{
    EXPECT_NEAR(NormalizeAngle(-Pi / 2.0f), 4.7124f, 0.0001f);
    EXPECT_NEAR(AngleGap(0.1f, TwoPi - 0.1f), 0.2f, 0.0001f);
    std::vector<float> const used = { 0.0f, 2.0f };
    EXPECT_TRUE(FarFromAll(1.0f, used, 0.9f));
    EXPECT_FALSE(FarFromAll(0.5f, used, 0.9f));
}

TEST(AzzarFaireShadowEye, ChasersStayOnTheTrack)
{
    Point const inside = ClampToRing(Polar(10.0f, 1.0f, Centre.z), ChaserRadiusMin, ChaserRadiusMax);
    EXPECT_NEAR(RadiusOf(inside), 26.0f, 0.01f);
    Point const outside = ClampToRing(Polar(70.0f, 1.0f, Centre.z), ChaserRadiusMin, ChaserRadiusMax);
    EXPECT_NEAR(RadiusOf(outside), 54.0f, 0.01f);
    EXPECT_EQ(ChaserLifeMs, 7700u);
}

TEST(AzzarFaireShadowEye, OutOfTheTentMeansTooFarOrTooLow)
{
    EXPECT_FALSE(OutOfTent(Polar(100.0f, 0.0f, Centre.z)));
    EXPECT_TRUE(OutOfTent(Polar(111.0f, 0.0f, Centre.z)));
    EXPECT_TRUE(OutOfTent(Polar(20.0f, 0.0f, Centre.z - 16.0f)));
}

TEST(AzzarFaireShadowEye, CountdownAndTimerLines)
{
    EXPECT_EQ(CountdownNumber(0), 5);
    EXPECT_EQ(CountdownNumber(999), 5);
    EXPECT_EQ(CountdownNumber(3000), 2);
    EXPECT_EQ(CountdownNumber(5000), 0);
    EXPECT_EQ(TimerLine(180), "|cffffa040[TIMER]|r 3 minutes remaining!");
    EXPECT_EQ(TimerLine(60), "|cffffa040[TIMER]|r 1 minute remaining!");
    EXPECT_EQ(TimerLine(30), "|cffffa040[TIMER]|r 30s remaining!");
    EXPECT_EQ(TimerLine(0), "|cffffa040[TIMER]|r 0s remaining!");
    EXPECT_TRUE(TimerDue(180000, 180));
    EXPECT_TRUE(TimerDue(178701, 180));
    EXPECT_FALSE(TimerDue(178700, 180));
    EXPECT_FALSE(TimerDue(180001, 180));
    EXPECT_EQ(FormatClock(300), "5:00");
    EXPECT_EQ(HudSecondsLeft(299001), 300u);
    EXPECT_EQ(HudSecondsLeft(-5), 0u);
}

TEST(AzzarFaireShadowEye, LobbyAndArrivalGates)
{
    EXPECT_FALSE(ArrivalDone(true, 2999));
    EXPECT_TRUE(ArrivalDone(true, 3000));
    EXPECT_FALSE(ArrivalDone(false, 29999));
    EXPECT_TRUE(ArrivalDone(false, 30000));
    EXPECT_FALSE(LobbyCanStart(2, false, 1, 600000));
    EXPECT_TRUE(LobbyCanStart(2, true, 1, 0));
    EXPECT_TRUE(LobbyCanStart(2, false, 2, 20000));
    EXPECT_FALSE(LobbyCanStart(2, false, 2, 19999));
    EXPECT_FALSE(LobbyCanStart(0, true, 2, 20000));
    EXPECT_TRUE(ShowCharges(2, 3));
    EXPECT_TRUE(ShowCharges(1, 1));
    EXPECT_FALSE(ShowCharges(1, 2));
}

TEST(AzzarFaireShadowEye, RoundEndsAtTimeOrWhenNobodyCanBeSaved)
{
    std::vector<Fate> const running = { { false, false }, { true, false } };
    EXPECT_EQ(Outcome(RoundOutcome(false, TallyOf(running), 1)), Open);
    EXPECT_EQ(Outcome(RoundOutcome(true, TallyOf(running), 1)), Survived);

    std::vector<Fate> const allCaught = { { true, false }, { false, true } };
    EXPECT_EQ(Outcome(RoundOutcome(false, TallyOf(allCaught), 1)), Lost);
    EXPECT_EQ(Outcome(RoundOutcome(true, TallyOf(allCaught), 1)), Lost);

    std::vector<Fate> const soloDown = { { true, false } };
    EXPECT_EQ(Outcome(RoundOutcome(false, TallyOf(soloDown), 1)), Open);
    EXPECT_EQ(Outcome(RoundOutcome(false, TallyOf(soloDown), 0)), Lost);
}

TEST(AzzarFaireShadowEye, RevivesFollowTheLuaTimers)
{
    EXPECT_TRUE(IsSolo(1));
    EXPECT_FALSE(IsSolo(2));
    EXPECT_FALSE(SoloReviveDue(4000, 1000, 1));
    EXPECT_TRUE(SoloReviveDue(4001, 1000, 1));
    EXPECT_FALSE(SoloReviveDue(9000, 1000, 0));
    EXPECT_FALSE(LateLineDue(11000, 1000));
    EXPECT_TRUE(LateLineDue(11001, 1000));
    EXPECT_FALSE(ReviveWindowOver(31000, 1000));
    EXPECT_TRUE(ReviveWindowOver(31001, 1000));
    EXPECT_EQ(AegisMs, 5000u);
}

TEST(AzzarFaireShadowEye, ALeaverTakesTheirCrystalsAndTheirFateWithThem)
{
    std::vector<uint32_t> const before = { 30, 12, 5 };
    EXPECT_EQ(TeamTotal(before), 47u);
    std::vector<uint32_t> const after = { 30, 5 };
    EXPECT_EQ(TeamTotal(after), 35u);

    std::vector<Fate> const withLeaver = { { true, false }, { false, false } };
    Tally const leaverStanding = TallyOf(withLeaver);
    EXPECT_FALSE(IsSolo(leaverStanding.count));
    std::vector<Fate> const leaverGone = { { true, false } };
    Tally const remaining = TallyOf(leaverGone);
    EXPECT_EQ(remaining.count, 1u);
    EXPECT_EQ(remaining.standing, 0u);
    EXPECT_TRUE(IsSolo(remaining.count));
    EXPECT_EQ(Outcome(RoundOutcome(false, remaining, 1)), Open);

    std::vector<Fate> const downLeaver = { { false, true }, { true, false } };
    EXPECT_EQ(Outcome(RoundOutcome(false, TallyOf(downLeaver), 1)), Lost);
    std::vector<Fate> const downLeaverGone = { { false, true } };
    EXPECT_EQ(TallyOf(downLeaverGone).down, 0u);
    EXPECT_EQ(Outcome(RoundOutcome(false, TallyOf(downLeaverGone), 1)), Lost);
}

TEST(AzzarFaireShadowEye, PickupAchievementsUseVisitAndThirtySecondWindows)
{
    EXPECT_FALSE(EarnsSparks(49));
    EXPECT_TRUE(EarnsSparks(50));

    std::vector<Pickup> pickups;
    for (uint32_t index = 0; index < 15; ++index)
        pickups.push_back({ index * 1000, 5 });
    EXPECT_EQ(RecentWorth(pickups, 14000), 75u);
    EXPECT_TRUE(EarnsAddict(RecentWorth(pickups, 14000)));
    EXPECT_EQ(RecentWorth(pickups, 30001), 70u);
    EXPECT_EQ(pickups.size(), 14u);
    EXPECT_FALSE(EarnsAddict(RecentWorth(pickups, 30001)));
}

TEST(AzzarFaireShadowEye, ReviveAndEliminationAchievements)
{
    EXPECT_TRUE(EarnsPurpose(10000));
    EXPECT_FALSE(EarnsPurpose(10001));
    EXPECT_FALSE(EarnsCrew(7));
    EXPECT_TRUE(EarnsCrew(8));
    std::vector<uint32_t> const quick = { 1000, 5000, 11000 };
    EXPECT_TRUE(EarnsPassing(quick));
    std::vector<uint32_t> const slow = { 1000, 5000, 11001 };
    EXPECT_FALSE(EarnsPassing(slow));
    std::vector<uint32_t> const twice = { 1000, 2000 };
    EXPECT_FALSE(EarnsPassing(twice));
}

TEST(AzzarFaireShadowEye, WinAchievementsFollowTheLuaConditions)
{
    std::vector<uint32_t> const caught = WinAchievements({ 1, 10, true, false }, 2, false, 1);
    EXPECT_TRUE(caught.empty());

    std::vector<uint32_t> const dodger = WinAchievements({ 0, 0, false, false }, 1, true, 1);
    EXPECT_TRUE(Has(dodger, Achievement::Stand));
    EXPECT_TRUE(Has(dodger, Achievement::NoTouch));
    EXPECT_TRUE(Has(dodger, Achievement::Dodge));
    EXPECT_FALSE(Has(dodger, Achievement::AllAlive));
    EXPECT_FALSE(Has(dodger, Achievement::Only));

    std::vector<uint32_t> const hitButStanding = WinAchievements({ 2, 40, false, false }, 3, true, 3);
    EXPECT_TRUE(Has(hitButStanding, Achievement::NoTouch));
    EXPECT_FALSE(Has(hitButStanding, Achievement::Dodge));
    EXPECT_TRUE(Has(hitButStanding, Achievement::AllAlive));
    EXPECT_TRUE(Has(hitButStanding, Achievement::Nobody));

    std::vector<uint32_t> const survivor = WinAchievements({ 0, 888, false, false }, 2, false, 1);
    EXPECT_TRUE(Has(survivor, Achievement::Only));
    EXPECT_FALSE(Has(survivor, Achievement::AllAlive));
    std::vector<uint32_t> const shortOfOnly = WinAchievements({ 0, 887, false, false }, 2, false, 1);
    EXPECT_FALSE(Has(shortOfOnly, Achievement::Only));
}

TEST(AzzarFaireShadowEye, ScoresRankHighestFirstAndKeepTies)
{
    std::vector<Score> const ranked = RankScores({ { "Ann", 3 }, { "Bob", 9 }, { "Cid", 3 } });
    EXPECT_EQ(ranked[0].name, "Bob");
    EXPECT_EQ(ranked[1].name, "Ann");
    EXPECT_EQ(ranked[2].name, "Cid");
    EXPECT_EQ(ScoreLine(1, ranked[0]), "#1 Bob - 9 pts");
}
