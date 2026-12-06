#include "Battleground.h"
#include "BattlegroundAkhenCityRuins.h"
#include "BattlegroundMgr.h"
#include "GameObject.h"
#include "ScriptMgr.h"
#include "ScriptDefines/AllBattlegroundScript.h"
#include "WorldMock.h"
#include "gtest/gtest.h"

namespace
{
    class FlagClickRecorder : public Battleground
    {
    public:
        void EventPlayerClickedOnFlag(Player* /*player*/, GameObject* /*gameObject*/) override { ++Clicks; }

        uint32 Clicks = 0;
    };

    class BattlegroundAkhenCityRuinsTest : public ::testing::Test
    {
    protected:
        void SetUp() override
        {
            ScriptRegistry<BGScript>::InitEnabledHooksIfNeeded(ALLBATTLEGROUNDHOOK_END);
            previousWorld_ = std::move(sWorld);
            sWorld.reset(new ::testing::NiceMock<WorldMock>());
            AddSC_BattlegroundAkhenCityRuins();
        }

        void TearDown() override
        {
            sWorld = std::move(previousWorld_);
        }

        static uint32 ClicksFor(uint32 droppedFlagEntry, BattlegroundTypeId typeId)
        {
            FlagClickRecorder battleground;
            battleground.SetRandomTypeID(typeId);
            GameObject::gameObjectToEventFlag.at(droppedFlagEntry)(nullptr, nullptr, &battleground);
            return battleground.Clicks;
        }

        std::unique_ptr<IWorld> previousWorld_;
    };
}

TEST_F(BattlegroundAkhenCityRuinsTest, RegistersQueueAndType)
{
    EXPECT_EQ(BATTLEGROUND_QUEUE_ACR, BattlegroundMgr::BGQueueTypeId(BATTLEGROUND_ACR, 0));
    EXPECT_EQ(BATTLEGROUND_ACR, BattlegroundMgr::BGTemplateId(BATTLEGROUND_QUEUE_ACR));
    EXPECT_EQ(1u, BattlegroundMgr::bgtypeToBattleground.count(BATTLEGROUND_ACR));
    EXPECT_EQ(1u, BattlegroundMgr::bgTypeToTemplate.count(BATTLEGROUND_ACR));
}

TEST_F(BattlegroundAkhenCityRuinsTest, WarsongDroppedFlagStillDispatches)
{
    EXPECT_EQ(1u, ClicksFor(179785, BATTLEGROUND_WS));
    EXPECT_EQ(1u, ClicksFor(179786, BATTLEGROUND_WS));
    EXPECT_EQ(1u, ClicksFor(179785, BATTLEGROUND_ACR));
    EXPECT_EQ(1u, ClicksFor(179786, BATTLEGROUND_ACR));
    EXPECT_EQ(0u, ClicksFor(179785, BATTLEGROUND_AB));
}

TEST(BattlegroundAkhenCityRuinsRules, OnlyWarsongAndAkhenAreCaptureTheFlag)
{
    EXPECT_TRUE(IsCaptureTheFlagType(BATTLEGROUND_WS));
    EXPECT_TRUE(IsCaptureTheFlagType(BATTLEGROUND_ACR));
    EXPECT_FALSE(IsCaptureTheFlagType(BATTLEGROUND_AB));
    EXPECT_FALSE(IsCaptureTheFlagType(BATTLEGROUND_EY));
}

TEST(BattlegroundAkhenCityRuinsRules, CaptureNeedsOwnFlagHome)
{
    EXPECT_TRUE(CanCaptureFlag(0.0f, true));
    EXPECT_TRUE(CanCaptureFlag(5.0f, true));
    EXPECT_FALSE(CanCaptureFlag(5.01f, true));
    EXPECT_FALSE(CanCaptureFlag(0.0f, false));
}

TEST(BattlegroundAkhenCityRuinsRules, TimeoutWinner)
{
    EXPECT_EQ(TEAM_HORDE, TimeoutWinner(1, 1, TEAM_HORDE));
    EXPECT_EQ(TEAM_ALLIANCE, TimeoutWinner(1, 1, TEAM_ALLIANCE));
    EXPECT_EQ(TEAM_NEUTRAL, TimeoutWinner(0, 0, TEAM_NEUTRAL));
    EXPECT_EQ(TEAM_ALLIANCE, TimeoutWinner(1, 0, TEAM_NEUTRAL));
    EXPECT_EQ(TEAM_HORDE, TimeoutWinner(0, 1, TEAM_ALLIANCE));
}
