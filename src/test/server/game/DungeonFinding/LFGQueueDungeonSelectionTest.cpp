/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "LFGQueue.h"
#include "Random.h"
#include "gtest/gtest.h"
#include <map>
#include <unordered_map>
#include <vector>

using lfg::LFGQueue;
using lfg::LfgDungeonSet;

TEST(LFGQueueDungeonSelectionTest, EmptySetReturnsZero)
{
    uint32 groupCalls = 0;
    uint32 randomCalls = 0;

    uint32 const selected = LFGQueue::SelectProposalDungeon(
        LfgDungeonSet{},
        [&](uint32)
        {
            ++groupCalls;
            return uint64(0);
        },
        [&](uint32)
        {
            ++randomCalls;
            return uint32(0);
        });

    EXPECT_EQ(selected, 0u);
    EXPECT_EQ(groupCalls, 0u);
    EXPECT_EQ(randomCalls, 0u);
}

TEST(LFGQueueDungeonSelectionTest, SingleEntrySkipsGroupingAndRandom)
{
    uint32 groupCalls = 0;
    uint32 randomCalls = 0;

    uint32 const selected = LFGQueue::SelectProposalDungeon(
        LfgDungeonSet{ 6 },
        [&](uint32)
        {
            ++groupCalls;
            return uint64(0);
        },
        [&](uint32)
        {
            ++randomCalls;
            return uint32(0);
        });

    EXPECT_EQ(selected, 6u);
    EXPECT_EQ(groupCalls, 0u);
    EXPECT_EQ(randomCalls, 0u);
}

TEST(LFGQueueDungeonSelectionTest, MultiWingAndSingleWingMapsHaveEqualStageOneBuckets)
{
    std::unordered_map<uint32, uint64> const keys =
    {
        { 1003, LFGQueue::DungeonGroupKey(43, 0) },
        { 1031, LFGQueue::DungeonGroupKey(43, 0) },
        { 1035, LFGQueue::DungeonGroupKey(43, 0) },
        { 1039, LFGQueue::DungeonGroupKey(43, 0) },
        { 1004, LFGQueue::DungeonGroupKey(90, 0) },
        { 1033, LFGQueue::DungeonGroupKey(90, 0) },
        { 1037, LFGQueue::DungeonGroupKey(90, 0) },
        { 6, LFGQueue::DungeonGroupKey(36, 0) },
        { 401, LFGQueue::DungeonGroupKey(936, 0) },
    };
    LfgDungeonSet const pool{ 6, 401, 1003, 1004, 1031, 1033, 1035, 1037, 1039 };
    auto const groupKey = [&](uint32 dungeonId) { return keys.at(dungeonId); };

    auto runCase = [&](std::vector<uint32> const& choices, std::vector<uint32> const& expectedCounts)
    {
        std::vector<uint32> seenCounts;
        uint32 const selected = LFGQueue::SelectProposalDungeon(
            pool,
            groupKey,
            [&](uint32 count)
            {
                seenCounts.push_back(count);
                return choices.at(seenCounts.size() - 1);
            });
        EXPECT_EQ(seenCounts, expectedCounts);
        return selected;
    };

    EXPECT_EQ(runCase({ 0 }, { 4u }), 6u);

    std::vector<uint32> const expectedWc{ 1003u, 1031u, 1035u, 1039u };
    for (uint32 wing = 0; wing < expectedWc.size(); ++wing)
        EXPECT_EQ(runCase({ 1u, wing }, { 4u, 4u }), expectedWc[wing]);

    std::vector<uint32> const expectedGnomer{ 1004u, 1033u, 1037u };
    for (uint32 wing = 0; wing < expectedGnomer.size(); ++wing)
        EXPECT_EQ(runCase({ 2u, wing }, { 4u, 3u }), expectedGnomer[wing]);

    EXPECT_EQ(runCase({ 3u }, { 4u }), 401u);
}

TEST(LFGQueueDungeonSelectionTest, SingleMapMultipleWingsOnlyRollsStageTwo)
{
    LfgDungeonSet const pool{ 18, 163, 164, 165 };
    std::vector<uint32> const expectedWings{ 18u, 163u, 164u, 165u };

    for (uint32 wing = 0; wing < expectedWings.size(); ++wing)
    {
        std::vector<uint32> seenCounts;
        uint32 const selected = LFGQueue::SelectProposalDungeon(
            pool,
            [](uint32) { return LFGQueue::DungeonGroupKey(189, 0); },
            [&](uint32 count)
            {
                seenCounts.push_back(count);
                return wing;
            });

        EXPECT_EQ(seenCounts, (std::vector<uint32>{ 4u }));
        EXPECT_EQ(selected, expectedWings[wing]);
    }
}

TEST(LFGQueueDungeonSelectionTest, SameMapDifferentDifficultiesStayDistinct)
{
    std::unordered_map<uint32, uint64> const keys =
    {
        { 6, LFGQueue::DungeonGroupKey(36, 0) },
        { 1696, LFGQueue::DungeonGroupKey(36, 1) },
        { 4, LFGQueue::DungeonGroupKey(389, 0) },
    };
    LfgDungeonSet const pool{ 4, 6, 1696 };
    std::vector<uint32> const expectedByBucket{ 6u, 1696u, 4u };

    for (uint32 bucket = 0; bucket < expectedByBucket.size(); ++bucket)
    {
        std::vector<uint32> seenCounts;
        uint32 const selected = LFGQueue::SelectProposalDungeon(
            pool,
            [&](uint32 dungeonId) { return keys.at(dungeonId); },
            [&](uint32 count)
            {
                seenCounts.push_back(count);
                return bucket;
            });

        EXPECT_EQ(seenCounts, (std::vector<uint32>{ 3u }));
        EXPECT_EQ(selected, expectedByBucket[bucket]);
    }
}

TEST(LFGQueueDungeonSelectionTest, UnknownDungeonKeysAreUniqueAndDisjointFromKnown)
{
    EXPECT_NE(LFGQueue::UnknownDungeonGroupKey(0), LFGQueue::DungeonGroupKey(0, 0));
    EXPECT_NE(LFGQueue::UnknownDungeonGroupKey(1003), LFGQueue::UnknownDungeonGroupKey(1004));

    LfgDungeonSet const pool{ 6, 9001, 9002 };
    auto const groupKey = [](uint32 dungeonId)
    {
        if (dungeonId == 6)
            return LFGQueue::DungeonGroupKey(36, 0);

        return LFGQueue::UnknownDungeonGroupKey(dungeonId);
    };

    std::vector<uint32> const expectedByBucket{ 6u, 9001u, 9002u };
    for (uint32 bucket = 0; bucket < expectedByBucket.size(); ++bucket)
    {
        std::vector<uint32> seenCounts;
        uint32 const selected = LFGQueue::SelectProposalDungeon(
            pool,
            groupKey,
            [&](uint32 count)
            {
                seenCounts.push_back(count);
                return bucket;
            });

        EXPECT_EQ(seenCounts, (std::vector<uint32>{ 3u }));
        EXPECT_EQ(selected, expectedByBucket[bucket]);
    }
}

TEST(LFGQueueDungeonSelectionTest, RealUrandGivesEqualMapShareDespiteWingMultiplicity)
{
    std::unordered_map<uint32, uint64> const keys =
    {
        { 6, LFGQueue::DungeonGroupKey(36, 0) },
        { 1003, LFGQueue::DungeonGroupKey(43, 0) },
        { 1031, LFGQueue::DungeonGroupKey(43, 0) },
        { 1035, LFGQueue::DungeonGroupKey(43, 0) },
        { 1039, LFGQueue::DungeonGroupKey(43, 0) },
    };
    LfgDungeonSet const pool{ 6, 1003, 1031, 1035, 1039 };
    std::map<uint32, uint32> counts;
    constexpr uint32 Trials = 100000;

    for (uint32 i = 0; i < Trials; ++i)
    {
        uint32 const selected = LFGQueue::SelectProposalDungeon(
            pool,
            [&](uint32 dungeonId) { return keys.at(dungeonId); },
            [](uint32 count) { return urand(0, count - 1); });
        ++counts[selected];
    }

    EXPECT_GE(counts[6], 48000u);
    EXPECT_LE(counts[6], 52000u);
    for (uint32 wcWing : { 1003u, 1031u, 1035u, 1039u })
    {
        EXPECT_GE(counts[wcWing], 11000u);
        EXPECT_LE(counts[wcWing], 14000u);
    }
}
