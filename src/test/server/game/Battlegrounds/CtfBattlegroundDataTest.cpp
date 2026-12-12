#include "CtfBattlegroundData.h"
#include "gtest/gtest.h"

namespace
{
    constexpr uint32 SpeedBuff = 179871;
    constexpr uint32 RestorationBuff = 179904;
    constexpr uint32 BerserkBuff = 179905;
    constexpr uint32 AkhenGate = 9991911;

    Ctf::ObjectSpawn Spawn(Ctf::ObjectKind kind, uint32 entry, TeamId team, float x, float y, float z, float o)
    {
        return {kind, entry, team, Position(x, y, z, o), {0.0f, 0.0f, 0.0f, 1.0f}};
    }

    Ctf::MapData AkhenData()
    {
        Ctf::MapData data;
        data.TypeId = BattlegroundTypeId(836);
        data.MapId = 1911;
        data.ZoneId = 15015;
        data.Enabled = false;
        data.InRandom = true;
        data.RandomWeight = 1;
        data.FlagStands[TEAM_ALLIANCE] = Position(4048.165f, 1783.2023f, 6.113423f, 3.178061f);
        data.FlagStands[TEAM_HORDE] = Position(4352.7866f, 1783.2495f, 6.44887f, 3.1191788f);
        data.CaptureRadius = 5.0f;
        data.RezGraveyards = {7102, 7103};
        data.StartTextOneMinute = 9991911;
        data.StartTextHalfMinute = 9991912;
        data.Objects = {
            Spawn(Ctf::ObjectKind::Gate, AkhenGate, TEAM_ALLIANCE, 4023.04f, 1784.28f, 5.82956f, 3.12309f),
            Spawn(Ctf::ObjectKind::Gate, AkhenGate, TEAM_HORDE, 4377.65f, 1783.74f, 6.52125f, 6.26858f),
            Spawn(Ctf::ObjectKind::Buff, SpeedBuff, TEAM_NEUTRAL, 4105.94f, 1781.15f, -1.41765f, 6.28036f),
            Spawn(Ctf::ObjectKind::Buff, RestorationBuff, TEAM_NEUTRAL, 4283.4f, 1608.66f, 4.95498f, 1.57582f),
            Spawn(Ctf::ObjectKind::Buff, BerserkBuff, TEAM_NEUTRAL, 4062.33f, 1613.41f, 7.38946f, 1.8782f),
        };
        return data;
    }

    Ctf::MapData WithoutHordeGate()
    {
        Ctf::MapData data = AkhenData();
        std::erase_if(data.Objects, [](Ctf::ObjectSpawn const& spawn)
        {
            return spawn.Kind == Ctf::ObjectKind::Gate && spawn.Team == TEAM_HORDE;
        });
        return data;
    }

    Ctf::MapData WithCaptureRadius(float radius)
    {
        Ctf::MapData data = AkhenData();
        data.CaptureRadius = radius;
        return data;
    }

    Ctf::MapData WithBuffEntry(uint32 entry)
    {
        Ctf::MapData data = AkhenData();
        data.Objects.push_back(Spawn(Ctf::ObjectKind::Buff, entry, TEAM_NEUTRAL, 4200.0f, 1783.0f, 0.0f, 0.0f));
        return data;
    }
}

TEST(CtfBattlegroundData, AkhenRowIsValid)
{
    EXPECT_EQ(Ctf::ValidateMapData(AkhenData()), "");
}

TEST(CtfBattlegroundData, ATeamWithoutGateIsStillRejected)
{
    EXPECT_EQ(Ctf::ValidateMapData(WithoutHordeGate()), "at least one gate per team is required");
}

TEST(CtfBattlegroundData, SeveralGatesPerTeamAreValid)
{
    Ctf::MapData data = AkhenData();
    for (int i = 0; i < 5; ++i)
        data.Objects.push_back(Spawn(Ctf::ObjectKind::Gate, AkhenGate, TEAM_ALLIANCE, 4000.0f + i, 1783.0f, 6.0f, 0.0f));
    for (int i = 0; i < 3; ++i)
        data.Objects.push_back(Spawn(Ctf::ObjectKind::Gate, AkhenGate, TEAM_HORDE, 4400.0f + i, 1783.0f, 6.0f, 0.0f));
    EXPECT_EQ(Ctf::ValidateMapData(data), "");
}

TEST(CtfBattlegroundData, GateDespawnDefaultsToFifteenSeconds)
{
    Ctf::ObjectSpawn const gate = Spawn(Ctf::ObjectKind::Gate, AkhenGate, TEAM_ALLIANCE, 4023.04f, 1784.28f, 5.82956f,
        3.12309f);
    EXPECT_EQ(gate.DespawnAfterSeconds, 15);
}

TEST(CtfBattlegroundData, ZeroCaptureRadiusIsRejected)
{
    EXPECT_NE(Ctf::ValidateMapData(WithCaptureRadius(0.0f)), "");
}

TEST(CtfBattlegroundData, ZeroCapturesToWinIsRejected)
{
    Ctf::MapData data = AkhenData();
    data.CapturesToWin = 0;
    EXPECT_NE(Ctf::ValidateMapData(data), "");
}

TEST(CtfBattlegroundData, ZeroFlagReturnTimeIsRejected)
{
    Ctf::MapData data = AkhenData();
    data.FlagReturnAfterCaptureSeconds = 0;
    EXPECT_NE(Ctf::ValidateMapData(data), "");
}

TEST(CtfBattlegroundData, BuffEntryMustBeAStockBuff)
{
    EXPECT_NE(Ctf::ValidateMapData(WithBuffEntry(12345)), "");
}

TEST(CtfBattlegroundData, MapWithoutBuffsIsRejected)
{
    Ctf::MapData data = AkhenData();
    std::erase_if(data.Objects, [](Ctf::ObjectSpawn const& spawn) { return spawn.Kind == Ctf::ObjectKind::Buff; });
    EXPECT_NE(Ctf::ValidateMapData(data), "");
}

TEST(CtfBattlegroundData, MissingRezGraveyardOrStartTextIsRejected)
{
    Ctf::MapData noGraveyard = AkhenData();
    noGraveyard.RezGraveyards[TEAM_HORDE] = 0;
    EXPECT_NE(Ctf::ValidateMapData(noGraveyard), "");

    Ctf::MapData noText = AkhenData();
    noText.StartTextHalfMinute = 0;
    EXPECT_NE(Ctf::ValidateMapData(noText), "");
}

TEST(CtfBattlegroundData, WarsongAndRegisteredMapsAreCaptureTheFlag)
{
    Ctf::ResetForTest();
    Ctf::RegisterForTest(AkhenData());
    EXPECT_TRUE(Ctf::IsCaptureTheFlagType(BATTLEGROUND_WS));
    EXPECT_TRUE(Ctf::IsCaptureTheFlagType(BattlegroundTypeId(836)));
    EXPECT_FALSE(Ctf::IsCaptureTheFlagType(BATTLEGROUND_AB));
    Ctf::ResetForTest();
}

TEST(CtfBattlegroundData, EnabledFollowsTheSwitch)
{
    Ctf::ResetForTest();
    Ctf::RegisterForTest(AkhenData());
    EXPECT_FALSE(Ctf::IsEnabled(BattlegroundTypeId(836)));
    Ctf::SetEnabled(BattlegroundTypeId(836), true);
    EXPECT_TRUE(Ctf::IsEnabled(BattlegroundTypeId(836)));
    EXPECT_FALSE(Ctf::IsEnabled(BATTLEGROUND_WS));
    Ctf::ResetForTest();
}

TEST(CtfCapture, InsideRadiusCaptures)
{
    EXPECT_TRUE(Ctf::InCaptureRange(Position(4050.0f, 1783.2f, 6.1f), Position(4048.165f, 1783.2023f, 6.113423f),
        5.0f));
}

TEST(CtfCapture, OutsideRadiusDoesNot)
{
    EXPECT_FALSE(Ctf::InCaptureRange(Position(4060.0f, 1783.2f, 6.1f), Position(4048.165f, 1783.2023f, 6.113423f),
        5.0f));
}

TEST(CtfCapture, HeightCounts)
{
    EXPECT_FALSE(Ctf::InCaptureRange(Position(4048.165f, 1783.2023f, 16.0f), Position(4048.165f, 1783.2023f, 6.113423f),
        5.0f));
}

TEST(CtfRandom, WeightedPickFollowsTheRoll)
{
    std::vector<Ctf::RandomCandidate> const pool{{BATTLEGROUND_WS, 1}, {BattlegroundTypeId(836), 1}};
    EXPECT_EQ(Ctf::PickWeighted(pool, 0), BATTLEGROUND_WS);
    EXPECT_EQ(Ctf::PickWeighted(pool, 1), BattlegroundTypeId(836));
}

TEST(CtfRandom, HeavierWeightCoversMoreRolls)
{
    std::vector<Ctf::RandomCandidate> const pool{{BATTLEGROUND_WS, 1}, {BATTLEGROUND_AB, 3}};
    EXPECT_EQ(Ctf::PickWeighted(pool, 0), BATTLEGROUND_WS);
    EXPECT_EQ(Ctf::PickWeighted(pool, 1), BATTLEGROUND_AB);
    EXPECT_EQ(Ctf::PickWeighted(pool, 3), BATTLEGROUND_AB);
}

TEST(CtfRandom, EmptyPoolPicksNothing)
{
    EXPECT_EQ(Ctf::PickWeighted({}, 0), BATTLEGROUND_TYPE_NONE);
}

TEST(CtfRandom, OnlyEnabledRandomMapsAreCandidates)
{
    Ctf::ResetForTest();
    Ctf::RegisterForTest(AkhenData());
    EXPECT_TRUE(Ctf::RandomCandidates().empty());

    Ctf::SetEnabled(BattlegroundTypeId(836), true);
    std::vector<Ctf::RandomCandidate> const candidates = Ctf::RandomCandidates();
    ASSERT_EQ(candidates.size(), 1u);
    EXPECT_EQ(candidates[0].TypeId, BattlegroundTypeId(836));
    EXPECT_EQ(candidates[0].Weight, 1u);
    Ctf::ResetForTest();
}

TEST(CtfBattlegroundData, LoadedMapsAreCaptureTheFlagMaps)
{
    Ctf::ResetForTest();
    Ctf::RegisterForTest(AkhenData());
    EXPECT_TRUE(Ctf::IsCaptureTheFlagMap(1911));
    EXPECT_FALSE(Ctf::IsCaptureTheFlagMap(489));
    EXPECT_FALSE(Ctf::IsCaptureTheFlagMap(529));
    Ctf::ResetForTest();
}

TEST(CtfRandom, OrderWeightedListsEveryCandidateOnceInRollOrder)
{
    std::vector<Ctf::RandomCandidate> const pool = {{BATTLEGROUND_WS, 1}, {BattlegroundTypeId(836), 1},
        {BATTLEGROUND_AB, 2}};
    std::vector<uint32> rolls = {1, 0, 0};
    std::vector<uint32> totals;
    auto roll = [&rolls, &totals](uint32 total)
    {
        totals.push_back(total);
        uint32 const value = rolls.front();
        rolls.erase(rolls.begin());
        return value;
    };

    std::vector<BattlegroundTypeId> const expected = {BattlegroundTypeId(836), BATTLEGROUND_WS, BATTLEGROUND_AB};
    EXPECT_EQ(Ctf::OrderWeighted(pool, roll), expected);
    EXPECT_EQ(totals, (std::vector<uint32>{4, 3, 2}));
}

TEST(CtfRandom, OrderWeightedOfAnEmptyPoolIsEmpty)
{
    EXPECT_TRUE(Ctf::OrderWeighted({}, [](uint32) { return 0u; }).empty());
}

TEST(CtfRandom, OrderWeightedStopsOnARollPastTheTotal)
{
    std::vector<Ctf::RandomCandidate> const pool = {{BATTLEGROUND_WS, 1}};
    EXPECT_TRUE(Ctf::OrderWeighted(pool, [](uint32 total) { return total; }).empty());
}
