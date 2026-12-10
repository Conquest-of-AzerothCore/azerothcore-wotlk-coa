#include "BattlegroundSeasonData.h"
#include "gtest/gtest.h"
#include <set>

namespace
{
    constexpr BattlegroundTypeId WarsongWinter = BattlegroundTypeId(35);
    constexpr BattlegroundTypeId ArathiWinter = BattlegroundTypeId(34);
    constexpr BattlegroundTypeId AkhenCityRuins = BattlegroundTypeId(836);
    constexpr uint16 WinterVeil = 2;

    void RegisterWinterSeasons()
    {
        BattlegroundSeason::ResetForTest();
        BattlegroundSeason::RegisterForTest({WarsongWinter, BATTLEGROUND_WS, WinterVeil});
        BattlegroundSeason::RegisterForTest({ArathiWinter, BATTLEGROUND_AB, WinterVeil});
    }

    BattlegroundSeason::EventActive ActiveEvents(std::set<uint16> events)
    {
        return [events](uint16 eventId) { return events.contains(eventId); };
    }

    bool AnyTypeCanHost(BattlegroundTypeId)
    {
        return true;
    }

    BattlegroundTypeId WinterReplacement(BattlegroundTypeId typeId)
    {
        return BattlegroundSeason::ReplacementFor(typeId, ActiveEvents({WinterVeil}), &AnyTypeCanHost);
    }

    BattlegroundTypeId NoReplacement(BattlegroundTypeId)
    {
        return BATTLEGROUND_TYPE_NONE;
    }

    void ExpectPool(std::vector<Ctf::RandomCandidate> const& pool,
        std::vector<std::pair<BattlegroundTypeId, uint32>> const& expected)
    {
        ASSERT_EQ(pool.size(), expected.size());
        for (std::size_t i = 0; i < pool.size(); ++i)
        {
            EXPECT_EQ(pool[i].TypeId, expected[i].first);
            EXPECT_EQ(pool[i].Weight, expected[i].second);
        }
    }
}

TEST(BattlegroundSeasonData, CreditTypeMapsSeasonalTypesToTheTypeTheyReplace)
{
    RegisterWinterSeasons();
    EXPECT_EQ(BattlegroundSeason::CreditType(WarsongWinter), BATTLEGROUND_WS);
    EXPECT_EQ(BattlegroundSeason::CreditType(ArathiWinter), BATTLEGROUND_AB);
    EXPECT_EQ(BattlegroundSeason::CreditType(BATTLEGROUND_WS), BATTLEGROUND_WS);
    EXPECT_EQ(BattlegroundSeason::CreditType(AkhenCityRuins), AkhenCityRuins);
}

TEST(BattlegroundSeasonData, IsSeasonalOnlyForSeasonRows)
{
    RegisterWinterSeasons();
    EXPECT_TRUE(BattlegroundSeason::IsSeasonal(WarsongWinter));
    EXPECT_TRUE(BattlegroundSeason::IsSeasonal(ArathiWinter));
    EXPECT_FALSE(BattlegroundSeason::IsSeasonal(BATTLEGROUND_WS));
    EXPECT_FALSE(BattlegroundSeason::IsSeasonal(BATTLEGROUND_AB));
    EXPECT_FALSE(BattlegroundSeason::IsSeasonal(BATTLEGROUND_RB));
    EXPECT_FALSE(BattlegroundSeason::IsSeasonal(AkhenCityRuins));
}

TEST(BattlegroundSeasonData, ReplacementIsTheSeasonalTypeWhileItsEventRuns)
{
    RegisterWinterSeasons();
    EXPECT_EQ(WinterReplacement(BATTLEGROUND_WS), WarsongWinter);
    EXPECT_EQ(WinterReplacement(BATTLEGROUND_AB), ArathiWinter);
}

TEST(BattlegroundSeasonData, NoReplacementOutsideTheEvent)
{
    RegisterWinterSeasons();
    EXPECT_EQ(BattlegroundSeason::ReplacementFor(BATTLEGROUND_WS, ActiveEvents({}), &AnyTypeCanHost),
        BATTLEGROUND_TYPE_NONE);
    EXPECT_EQ(BattlegroundSeason::ReplacementFor(BATTLEGROUND_AB, ActiveEvents({19, 20}), &AnyTypeCanHost),
        BATTLEGROUND_TYPE_NONE);
}

TEST(BattlegroundSeasonData, SwitchedOffSeasonLeavesTheNormalTypeWhileItsEventRuns)
{
    RegisterWinterSeasons();
    EXPECT_TRUE(BattlegroundSeason::SetEnabled(ArathiWinter, false));
    EXPECT_EQ(WinterReplacement(BATTLEGROUND_AB), BATTLEGROUND_TYPE_NONE);
    EXPECT_EQ(WinterReplacement(BATTLEGROUND_WS), WarsongWinter);
    EXPECT_TRUE(BattlegroundSeason::IsSeasonal(ArathiWinter));
    EXPECT_EQ(BattlegroundSeason::CreditType(ArathiWinter), BATTLEGROUND_AB);
}

TEST(BattlegroundSeasonData, SwitchedBackOnSeasonIsPickedAgain)
{
    RegisterWinterSeasons();
    BattlegroundSeason::SetEnabled(ArathiWinter, false);
    EXPECT_TRUE(BattlegroundSeason::SetEnabled(ArathiWinter, true));
    EXPECT_EQ(WinterReplacement(BATTLEGROUND_AB), ArathiWinter);
}

TEST(BattlegroundSeasonData, SetEnabledRefusesTypesWithoutASeason)
{
    RegisterWinterSeasons();
    EXPECT_FALSE(BattlegroundSeason::SetEnabled(BATTLEGROUND_AB, false));
    EXPECT_FALSE(BattlegroundSeason::SetEnabled(AkhenCityRuins, false));
    EXPECT_EQ(WinterReplacement(BATTLEGROUND_AB), ArathiWinter);
}

TEST(BattlegroundSeasonData, NoReplacementWhenTheSeasonalTypeCannotHost)
{
    RegisterWinterSeasons();
    auto const allButWarsongWinter = [](BattlegroundTypeId typeId) { return typeId != WarsongWinter; };
    EXPECT_EQ(BattlegroundSeason::ReplacementFor(BATTLEGROUND_WS, ActiveEvents({WinterVeil}), allButWarsongWinter),
        BATTLEGROUND_TYPE_NONE);
    EXPECT_EQ(BattlegroundSeason::ReplacementFor(BATTLEGROUND_AB, ActiveEvents({WinterVeil}), allButWarsongWinter),
        ArathiWinter);
}

TEST(BattlegroundSeasonData, NoReplacementForTypesWithoutASeason)
{
    RegisterWinterSeasons();
    EXPECT_EQ(WinterReplacement(BATTLEGROUND_AV), BATTLEGROUND_TYPE_NONE);
    EXPECT_EQ(WinterReplacement(WarsongWinter), BATTLEGROUND_TYPE_NONE);
}

TEST(BattlegroundSeasonData, SeasonalPoolSwapsTypeAndKeepsWeight)
{
    RegisterWinterSeasons();
    std::vector<Ctf::RandomCandidate> pool = {{BATTLEGROUND_WS, 13}, {BATTLEGROUND_AB, 8}, {BATTLEGROUND_EY, 1}};
    ExpectPool(BattlegroundSeason::SeasonalPool(pool, &WinterReplacement),
        {{WarsongWinter, 13}, {ArathiWinter, 8}, {BATTLEGROUND_EY, 1}});
}

TEST(BattlegroundSeasonData, SeasonalPoolKeepsTypeWithoutReplacement)
{
    RegisterWinterSeasons();
    std::vector<Ctf::RandomCandidate> pool = {{BATTLEGROUND_WS, 13}, {BATTLEGROUND_AB, 8}};
    ExpectPool(BattlegroundSeason::SeasonalPool(pool, &NoReplacement), {{BATTLEGROUND_WS, 13}, {BATTLEGROUND_AB, 8}});
}

TEST(BattlegroundSeasonData, CheckSeasonRejectsAClassThatDoesNotPlayTheReplacedType)
{
    BattlegroundSeason::ResetForTest();
    auto const yes = [](auto const&) { return true; };
    auto const no = [](auto const&) { return false; };
    BattlegroundSeason::Season const row{WarsongWinter, BATTLEGROUND_WS, WinterVeil};
    EXPECT_EQ(BattlegroundSeason::CheckSeason(row, yes, yes, yes), "");
    EXPECT_NE(BattlegroundSeason::CheckSeason(row, yes, yes, no), "");
    EXPECT_NE(BattlegroundSeason::CheckSeason(row, no, yes, yes), "");
    EXPECT_NE(BattlegroundSeason::CheckSeason(row, yes, no, yes), "");
}

TEST(BattlegroundSeasonData, ValidateSeasonRejectsBadRows)
{
    RegisterWinterSeasons();
    EXPECT_EQ(BattlegroundSeason::ValidateSeason({WarsongWinter, BATTLEGROUND_WS, WinterVeil}), "");
    EXPECT_NE(BattlegroundSeason::ValidateSeason({BATTLEGROUND_WS, BATTLEGROUND_WS, WinterVeil}), "");
    EXPECT_NE(BattlegroundSeason::ValidateSeason({WarsongWinter, BATTLEGROUND_TYPE_NONE, WinterVeil}), "");
    EXPECT_NE(BattlegroundSeason::ValidateSeason({WarsongWinter, BATTLEGROUND_WS, 0}), "");
    EXPECT_NE(BattlegroundSeason::ValidateSeason({BattlegroundTypeId(36), WarsongWinter, WinterVeil}), "");
}

TEST(BattlegroundSeasonData, PublishRejectsASeasonReplacingASeasonalTypeInEitherRowOrder)
{
    auto const yes = [](auto const&) { return true; };
    BattlegroundSeason::Season const chain{ArathiWinter, WarsongWinter, WinterVeil};
    BattlegroundSeason::Season const warsong{WarsongWinter, BATTLEGROUND_WS, WinterVeil};
    for (bool chainFirst : {true, false})
    {
        std::vector<BattlegroundSeason::Season> const rows = chainFirst
            ? std::vector<BattlegroundSeason::Season>{chain, warsong}
            : std::vector<BattlegroundSeason::Season>{warsong, chain};
        auto const rejected = BattlegroundSeason::Publish(rows, yes, yes, yes);
        ASSERT_EQ(rejected.size(), 1u);
        EXPECT_EQ(rejected[0].first.TypeId, ArathiWinter);
        EXPECT_FALSE(BattlegroundSeason::IsSeasonal(ArathiWinter));
        EXPECT_TRUE(BattlegroundSeason::IsSeasonal(WarsongWinter));
    }
}

TEST(BattlegroundSeasonData, ASkippedSeasonRowStillMarksItsTypeAsSeasonal)
{
    auto const yes = [](auto const&) { return true; };
    auto const noWarsongTemplate = [](BattlegroundTypeId typeId) { return typeId != BATTLEGROUND_WS; };
    auto const rejected =
        BattlegroundSeason::Publish({{WarsongWinter, BATTLEGROUND_WS, WinterVeil}}, noWarsongTemplate, yes, yes);
    ASSERT_EQ(rejected.size(), 1u);
    EXPECT_FALSE(BattlegroundSeason::IsSeasonal(WarsongWinter));
    EXPECT_TRUE(BattlegroundSeason::IsSeasonalRow(WarsongWinter));
    EXPECT_FALSE(BattlegroundSeason::IsSeasonalRow(BATTLEGROUND_WS));
}
