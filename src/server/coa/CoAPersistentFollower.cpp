/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SmartAI.h"

namespace
{
enum PersistentFollowerData : uint32
{
    DATA_FOLLOW_QUEST = 9001,
    DATA_FOLLOW_AREA = 9002
};

constexpr float FollowerRestartDistance = 10.0f;
constexpr uint32 FollowerChecksOutsideArea = 10;

struct npc_coa_persistent_follower : public SmartAI
{
    explicit npc_coa_persistent_follower(Creature* creature) : SmartAI(creature) { }

    void UpdateAI(uint32 diff) override
    {
        me->setActive(IsFollowingPlayer());
        SmartAI::UpdateAI(diff);
    }

    bool CanTeleportToFollowedPlayer() const override { return false; }

protected:
    bool CanKeepFollowing(Player* player) override
    {
        if (!me->IsInMap(player))
            return false;

        uint32 const quest = GetData(DATA_FOLLOW_QUEST);
        if (quest && player->GetQuestStatus(quest) != QUEST_STATUS_INCOMPLETE)
            return false;

        uint32 const area = GetData(DATA_FOLLOW_AREA);
        _checksOutsideArea = area && player->GetAreaId() != area ? _checksOutsideArea + 1 : 0;
        if (_checksOutsideArea > FollowerChecksOutsideArea)
            return false;

        if (!me->IsInCombat() && me->IsStopped() && !me->IsWithinDistInMap(player, FollowerRestartDistance))
            me->GetMotionMaster()->ReinitializeMovement();

        return true;
    }

private:
    uint32 _checksOutsideArea = 0;
};
}

void AddSC_CoAPersistentFollower()
{
    RegisterCreatureAI(npc_coa_persistent_follower);
}
