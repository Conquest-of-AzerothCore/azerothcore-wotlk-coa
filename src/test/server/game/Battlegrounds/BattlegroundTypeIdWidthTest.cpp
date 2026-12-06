#include "BattlegroundMgr.h"
#include "gtest/gtest.h"

TEST(BattlegroundTypeIdWidth, HoldsBattlemasterListIdsAbove255)
{
    EXPECT_EQ(uint32(BattlegroundTypeId(836)), 836u);
}

TEST(BattlegroundTypeIdWidth, QueueUpdateRequestsKeepTheFullType)
{
    BattlegroundQueueUpdateRequest const akhen{0, 0, BattlegroundQueueTypeId(20), BattlegroundTypeId(836),
        BG_BRACKET_ID_FIRST};
    BattlegroundQueueUpdateRequest const truncated{0, 0, BattlegroundQueueTypeId(20), BattlegroundTypeId(68),
        BG_BRACKET_ID_FIRST};
    EXPECT_FALSE(akhen == truncated);
    EXPECT_TRUE(akhen == akhen);
}

TEST(BattlegroundTypeIdWidth, OnlyArenaQueuesAreArenaQueues)
{
    EXPECT_TRUE(BattlegroundMgr::IsArenaQueue(BATTLEGROUND_QUEUE_2v2));
    EXPECT_TRUE(BattlegroundMgr::IsArenaQueue(BATTLEGROUND_QUEUE_1v1));
    EXPECT_FALSE(BattlegroundMgr::IsArenaQueue(BATTLEGROUND_QUEUE_WS));
    EXPECT_FALSE(BattlegroundMgr::IsArenaQueue(BATTLEGROUND_QUEUE_RB));
    EXPECT_FALSE(BattlegroundMgr::IsArenaQueue(BATTLEGROUND_QUEUE_CUSTOM_FIRST));
}
