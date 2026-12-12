#include "AzzarFaireBulletRomperRules.h"
#include <gtest/gtest.h>

using namespace AzzarFaire::BulletRomper;

TEST(AzzarFaireBulletRomper, BossHealthIsPerPlayer)
{
    EXPECT_EQ(BossMaxHealth(0), 110000u);
    EXPECT_EQ(BossMaxHealth(1), 110000u);
    EXPECT_EQ(BossMaxHealth(3), 330000u);
    EXPECT_EQ(BossMaxHealth(5), 550000u);
}

TEST(AzzarFaireBulletRomper, LeaverRescalesTheBossToTheRemainingPlayersAndTheirDamage)
{
    BossHealth const solo = RescaledBoss(1, 55000);
    EXPECT_EQ(solo.max, 110000u);
    EXPECT_EQ(solo.current, 55000u);

    BossHealth const untouched = RescaledBoss(2, 0);
    EXPECT_EQ(untouched.max, 220000u);
    EXPECT_EQ(untouched.current, 220000u);

    EXPECT_EQ(RescaledBoss(1, 110000).current, 1u);
    EXPECT_EQ(RescaledBoss(1, 400000).current, 1u);
    EXPECT_EQ(RescaledBoss(0, 0).max, 110000u);
}

TEST(AzzarFaireBulletRomper, BossPercentAndTheEdgePhase)
{
    EXPECT_EQ(BossPercent(55000, 110000), 50u);
    EXPECT_EQ(BossPercent(21999, 110000), 19u);
    EXPECT_EQ(BossPercent(5, 0), 500u);
    EXPECT_TRUE(StartsEdgePhase(20));
    EXPECT_FALSE(StartsEdgePhase(21));
}

TEST(AzzarFaireBulletRomper, AimedAttacksScaleToALiveTeamOfFive)
{
    EXPECT_EQ(Aimed(FanEveryMs, 1), 25000u);
    EXPECT_EQ(Aimed(ZoneEveryMs, 1), 40000u);
    EXPECT_EQ(Aimed(RainEveryMs, 1), 6000u);
    EXPECT_EQ(Aimed(ShockEveryMs, 1), 12500u);
    EXPECT_EQ(Aimed(FanEveryMs, 0), 25000u);
    EXPECT_EQ(Aimed(FanEveryMs, 5), 5000u);
    EXPECT_EQ(Aimed(FanEveryMs, 7), 5000u);
}

TEST(AzzarFaireBulletRomper, VortexWavesMatchTheLuaLoadPerPilot)
{
    EXPECT_EQ(VortexCount(1), 1u);
    EXPECT_EQ(VortexCount(2), 1u);
    EXPECT_EQ(VortexCount(3), 2u);
    EXPECT_EQ(VortexCount(5), 3u);
    EXPECT_EQ(VortexIntervalMs(1), 41666u);
    EXPECT_EQ(VortexIntervalMs(2), 20833u);
    EXPECT_EQ(VortexIntervalMs(3), 27777u);
    EXPECT_EQ(VortexIntervalMs(5), 25000u);
}

TEST(AzzarFaireBulletRomper, PillarsAndFloorDamage)
{
    EXPECT_EQ(PillarCount(0), 2u);
    EXPECT_EQ(PillarCount(1), 2u);
    EXPECT_EQ(PillarCount(2), 3u);
    EXPECT_EQ(PillarCount(3), 4u);
    EXPECT_EQ(PillarCount(5), 4u);
    EXPECT_EQ(FloorTimeoutDamage(0), 20u);
    EXPECT_EQ(FloorTimeoutDamage(1), 40u);
    EXPECT_EQ(FloorTimeoutDamage(2), 60u);
    EXPECT_EQ(FloorTimeoutDamage(4), 60u);
    EXPECT_EQ(FloorHit(true, FloorDamage), 100u);
    EXPECT_EQ(FloorHit(false, 60), 60u);
}

TEST(AzzarFaireBulletRomper, FloorZonesFollowTheLuaRings)
{
    EXPECT_FLOAT_EQ(FloorZoneTurn(0, 1), 1.0f / 8.0f);
    EXPECT_FLOAT_EQ(FloorZoneTurn(1, 0), 8.0f / 12.0f);
    EXPECT_FLOAT_EQ(FloorZoneTurn(1, 11), 19.0f / 12.0f);
    EXPECT_FLOAT_EQ(FloorZoneTurn(2, 0), 0.5f / 30.0f);
    EXPECT_FLOAT_EQ(FloorZoneTurn(3, 37), 37.5f / 38.0f);
}

TEST(AzzarFaireBulletRomper, MechaDamageAndShielding)
{
    EXPECT_EQ(MechaAfterHit(100, OrbDamage), 90);
    EXPECT_EQ(MechaAfterHit(20, VortexDamage), -5);
    EXPECT_EQ(MechaHealth(1000, 90), 900u);
    EXPECT_EQ(MechaHealth(1000, 0), 1u);
    EXPECT_TRUE(Shielded(true, 0.0f));
    EXPECT_FALSE(Shielded(false, 3.0f));
    EXPECT_TRUE(Shielded(false, 3.1f));
}

TEST(AzzarFaireBulletRomper, LightOrbsHealHurtPilots)
{
    EXPECT_TRUE(WantsLightOrb(84, 2));
    EXPECT_FALSE(WantsLightOrb(85, 0));
    EXPECT_FALSE(WantsLightOrb(40, 3));
    EXPECT_EQ(LightOrbDelayMs(49, 123), 7000u);
    EXPECT_EQ(LightOrbDelayMs(50, 4000), 14000u);
    EXPECT_TRUE(PicksLightOrb(99, 3.5f));
    EXPECT_FALSE(PicksLightOrb(100, 0.0f));
    EXPECT_FALSE(PicksLightOrb(50, 3.6f));
    EXPECT_EQ(LightOrbHeal(50), 63);
    EXPECT_EQ(LightOrbHeal(90), 100);
}

TEST(AzzarFaireBulletRomper, EnergyAndBoost)
{
    EXPECT_EQ(EnergyStep(100), 3u);
    EXPECT_EQ(EnergyStep(20), 1u);
    EXPECT_EQ(EnergyAfterStep(50, 100), 53u);
    EXPECT_EQ(EnergyAfterStep(99, 100), 100u);
    EXPECT_EQ(BoostSecondsLeft(14001), 15u);
    EXPECT_EQ(BoostSecondsLeft(1000), 1u);
}

TEST(AzzarFaireBulletRomper, OrbsAndRings)
{
    EXPECT_EQ(OrbLifeMs(0.0f, RingSpeed), 8333u);
    EXPECT_EQ(OrbLifeMs(15.0f, SpiralSpeed), 5000u);
    EXPECT_EQ(SpiralArmsAt(1999), 1u);
    EXPECT_EQ(SpiralArmsAt(2000), 2u);
    EXPECT_FLOAT_EQ(FanAngle(0.0f, 0), -0.5f);
    EXPECT_FLOAT_EQ(FanAngle(0.0f, 3), 0.0f);
    EXPECT_FLOAT_EQ(FanAngle(0.0f, 6), 0.5f);

    Point const from = { -1.0f, 0.0f, 0.0f };
    Point const to = { 1.0f, 0.0f, 0.0f };
    EXPECT_FLOAT_EQ(SegmentDistance({ 0.0f, 1.0f, 0.0f }, from, to), 1.0f);
    EXPECT_FLOAT_EQ(SegmentDistance({ 3.0f, 0.0f, 0.0f }, from, to), 2.0f);
    EXPECT_TRUE(OrbHits({ 0.0f, 1.1f, 0.0f }, from, to));
    EXPECT_FALSE(OrbHits({ 0.0f, 1.3f, 0.0f }, from, to));
}

TEST(AzzarFaireBulletRomper, ShockRingsSpreadAtFourteenYardsASecond)
{
    EXPECT_FLOAT_EQ(ShockRingRadius(1000), 14.0f);
    EXPECT_FLOAT_EQ(ShockRingRadius(2500), 35.0f);
    EXPECT_TRUE(ShockRingHits(16.0f, 14.0f));
    EXPECT_FALSE(ShockRingHits(17.0f, 14.0f));
}

TEST(AzzarFaireBulletRomper, LeavingTheTent)
{
    EXPECT_TRUE(OutOfTent(111.0f, Centre.z));
    EXPECT_FALSE(OutOfTent(110.0f, Centre.z));
    EXPECT_TRUE(OutOfTent(50.0f, -6.0f));
    EXPECT_FALSE(OutOfTent(50.0f, -4.0f));
}

TEST(AzzarFaireBulletRomper, RewardIsOncePerVisitAndOnlyOnAWin)
{
    EXPECT_TRUE(GetsReward(true, false));
    EXPECT_FALSE(GetsReward(true, true));
    EXPECT_FALSE(GetsReward(false, false));
    EXPECT_EQ(TicketsPerWin, 500u);
}

TEST(AzzarFaireBulletRomper, ArenaLayoutComesFromTheLuaConstants)
{
    Point const solo = ArriveSpot(1, 0.0f, 1);
    EXPECT_NEAR(solo.x, 5659.0f, 0.01f);
    EXPECT_NEAR(solo.y, -5066.5f, 0.01f);
    EXPECT_NEAR(solo.z, 10.5f, 0.01f);
    EXPECT_NEAR(ArriveSpot(1, 0.0f, 2).y, -5069.0f, 0.01f);
    EXPECT_NEAR(ArriveSpot(2, 0.0f, 2).y, -5064.0f, 0.01f);
    EXPECT_NEAR(ExitSpot.x, 5662.0f, 0.01f);
    EXPECT_NEAR(RikkyRideEnd.x, 5637.3f, 0.01f);
    EXPECT_NEAR(StandSpot.x, 5594.0f, 0.01f);
    EXPECT_NEAR(WaitSpot.x, 5549.9f, 0.01f);
    EXPECT_NEAR(PortalSpot.x, 5517.0f, 0.01f);
    EXPECT_NEAR(PortalSpot.z, 26.0f, 0.01f);
    EXPECT_NEAR(BeamOrigin.x, 5533.0f, 0.01f);
    EXPECT_NEAR(LandStart.x, 5505.0f, 0.01f);
    EXPECT_NEAR(LandStart.z, 54.0f, 0.01f);
    EXPECT_NEAR(ReturnSpot.x, 5625.0f, 0.01f);

    Point const beam = BeamPoint(1);
    EXPECT_NEAR(beam.y, -5030.5f, 0.01f);
    EXPECT_NEAR(beam.z, 54.0f, 0.01f);
    Point const strike = StrikePoint(0, 1);
    EXPECT_NEAR(strike.x, 5534.0f, 0.01f);
    EXPECT_NEAR(strike.y, -5107.5f, 0.01f);
    EXPECT_FLOAT_EQ(StrikeScale(1), BoltScale * BoltTwinScale);
    EXPECT_EQ(OppositeStrikeSpot(0), 2u);
    EXPECT_EQ(OppositeStrikeSpot(3), 1u);
}

TEST(AzzarFaireBulletRomper, BossEntranceAndSlide)
{
    EXPECT_NEAR(LandRate(), 4.08f, 0.01f);
    EXPECT_FLOAT_EQ(MoveRate(3.0f, 2000), 1.0f);
    EXPECT_TRUE(Landed(0.4f, 0.5f, 1500));
    EXPECT_FALSE(Landed(1.0f, 0.0f, 2999));
    EXPECT_TRUE(Landed(5.0f, 5.0f, 3000));
    EXPECT_EQ(SlideMoveMs(BossRushMs), 1950u);
    EXPECT_EQ(SlideMoveMs(EdgeSlideMs), 1550u);
    EXPECT_EQ(SlideMoveMs(400), 300u);
    EXPECT_TRUE(SlideOver(1.5f, 0, BossRushMs));
    EXPECT_FALSE(SlideOver(5.0f, 4149, BossRushMs));
    EXPECT_TRUE(SlideOver(5.0f, 4150, BossRushMs));
}

TEST(AzzarFaireBulletRomper, MechasDropInFrontOfThePilots)
{
    Point const first = MechLanding(1, 1);
    EXPECT_NEAR(first.x, 5641.0f, 0.01f);
    EXPECT_NEAR(first.y, -5066.5f, 0.01f);
    Point const second = MechLanding(2, 2);
    EXPECT_NEAR(second.x, 5635.0f, 0.01f);
    EXPECT_NEAR(second.y, -5062.5f, 0.01f);
    EXPECT_NEAR(MechLanding(1, 2).y, -5070.5f, 0.01f);
    Point const start = MechDropStart(1, 1);
    EXPECT_NEAR(start.x, 5673.0f, 0.01f);
    EXPECT_NEAR(start.z, 20.0f, 0.01f);
    EXPECT_EQ(MechDropDueMs(0), 1200u);
    EXPECT_EQ(MechDropDueMs(1), 3000u);
    EXPECT_EQ(MechDropDueMs(3), 3500u);
}

TEST(AzzarFaireBulletRomper, CountdownAndClock)
{
    EXPECT_EQ(CountdownNumber(0), 8);
    EXPECT_EQ(CountdownNumber(7999), 1);
    EXPECT_EQ(CountdownNumber(8000), 0);
    EXPECT_EQ(FormatClock(GameSeconds), "6:00");
    EXPECT_EQ(FormatClock(65), "1:05");
    EXPECT_EQ(FormatClock(-3), "0:00");
}
