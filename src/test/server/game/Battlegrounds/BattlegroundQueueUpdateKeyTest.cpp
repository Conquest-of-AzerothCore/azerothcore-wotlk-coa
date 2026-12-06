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

#include "Battleground.h"
#include "BattlegroundMgr.h"
#include "gtest/gtest.h"

static_assert(sizeof(BattlegroundTypeId) == 4);
static_assert(BG_BRACKET_ID_LAST < 16);

namespace
{
    void ExpectSameKey(BattlegroundMgr::QueueUpdateKey const& expected, BattlegroundMgr::QueueUpdateKey const& actual)
    {
        EXPECT_EQ(expected.ArenaMatchmakerRating, actual.ArenaMatchmakerRating);
        EXPECT_EQ(expected.ArenaType, actual.ArenaType);
        EXPECT_EQ(expected.QueueTypeId, actual.QueueTypeId);
        EXPECT_EQ(expected.TypeId, actual.TypeId);
        EXPECT_EQ(expected.BracketId, actual.BracketId);
    }
}

TEST(BattlegroundQueueUpdateKeyTest, RoundTripsAkhenCityRuins)
{
    BattlegroundMgr::QueueUpdateKey const key{0, 0, BATTLEGROUND_QUEUE_ACR, BATTLEGROUND_ACR, BG_BRACKET_ID_LAST};

    BattlegroundMgr::QueueUpdateKey const decoded =
        BattlegroundMgr::DecodeQueueUpdateKey(BattlegroundMgr::EncodeQueueUpdateKey(key));

    ExpectSameKey(key, decoded);
    EXPECT_EQ(836u, uint32(decoded.TypeId));
}

TEST(BattlegroundQueueUpdateKeyTest, RoundTripsRatedArena)
{
    BattlegroundMgr::QueueUpdateKey const key{0xFFFFFFFF, ARENA_TYPE_5v5, BATTLEGROUND_QUEUE_5v5, BATTLEGROUND_AA,
        BattlegroundBracketId(3)};

    ExpectSameKey(key, BattlegroundMgr::DecodeQueueUpdateKey(BattlegroundMgr::EncodeQueueUpdateKey(key)));
}

TEST(BattlegroundQueueUpdateKeyTest, DistinctKeysPerType)
{
    BattlegroundMgr::QueueUpdateKey const warsong{0, 0, BATTLEGROUND_QUEUE_WS, BATTLEGROUND_WS, BattlegroundBracketId(3)};
    BattlegroundMgr::QueueUpdateKey const akhen{0, 0, BATTLEGROUND_QUEUE_ACR, BATTLEGROUND_ACR,
        BattlegroundBracketId(3)};

    EXPECT_NE(BattlegroundMgr::EncodeQueueUpdateKey(warsong), BattlegroundMgr::EncodeQueueUpdateKey(akhen));
}
