#include "ZulGurubFlexLoot.h"

#include "gtest/gtest.h"

#include <algorithm>
#include <cstdint>
#include <map>
#include <unordered_set>
#include <vector>

namespace
{
    std::map<std::uint32_t, std::uint32_t> const LiveBands = { { 15, 1 }, { 20, 2 } };

    std::uint32_t FirstIndex(std::uint32_t /*size*/)
    {
        return 0;
    }

    std::uint32_t LastIndex(std::uint32_t size)
    {
        return size - 1;
    }
}

TEST(ZulGurubFlexLoot, NoExtraPiecesBelowFifteenPlayers)
{
    EXPECT_EQ(coa_zg_flex::ExtraDraws(LiveBands, 10), 0u);
    EXPECT_EQ(coa_zg_flex::ExtraDraws(LiveBands, 14), 0u);
}

TEST(ZulGurubFlexLoot, OneExtraPieceFromFifteenToNineteenPlayers)
{
    EXPECT_EQ(coa_zg_flex::ExtraDraws(LiveBands, 15), 1u);
    EXPECT_EQ(coa_zg_flex::ExtraDraws(LiveBands, 19), 1u);
}

TEST(ZulGurubFlexLoot, TwoExtraPiecesFromTwentyPlayers)
{
    EXPECT_EQ(coa_zg_flex::ExtraDraws(LiveBands, 20), 2u);
    EXPECT_EQ(coa_zg_flex::ExtraDraws(LiveBands, 25), 2u);
}

TEST(ZulGurubFlexLoot, NoBandsMeansNoExtraPieces)
{
    EXPECT_EQ(coa_zg_flex::ExtraDraws({}, 25), 0u);
}

TEST(ZulGurubFlexLoot, DrawsSkipPiecesAlreadyInTheLoot)
{
    std::vector<std::uint32_t> const drawn =
        coa_zg_flex::DrawPieces({ 19822, 19823, 19824 }, { 19822 }, 2, 16, FirstIndex);
    EXPECT_EQ(drawn.size(), 2u);
    EXPECT_EQ(std::count(drawn.begin(), drawn.end(), 19822u), 0);
}

TEST(ZulGurubFlexLoot, DrawsNeverRepeatAPiece)
{
    for (auto pick : { FirstIndex, LastIndex })
    {
        std::vector<std::uint32_t> const drawn =
            coa_zg_flex::DrawPieces({ 19822, 19823, 19824 }, {}, 3, 16, pick);
        EXPECT_EQ(std::unordered_set<std::uint32_t>(drawn.begin(), drawn.end()).size(), 3u);
    }
}

TEST(ZulGurubFlexLoot, DrawsStopWhenThePoolRunsOut)
{
    EXPECT_EQ(coa_zg_flex::DrawPieces({ 19822, 19823 }, { 19823 }, 2, 16, FirstIndex),
        std::vector<std::uint32_t>({ 19822 }));
}

TEST(ZulGurubFlexLoot, DrawsStopWhenTheLootIsFull)
{
    EXPECT_EQ(coa_zg_flex::DrawPieces({ 19822, 19823, 19824 }, {}, 2, 1, FirstIndex).size(), 1u);
    EXPECT_TRUE(coa_zg_flex::DrawPieces({ 19822, 19823, 19824 }, {}, 2, 0, FirstIndex).empty());
}
