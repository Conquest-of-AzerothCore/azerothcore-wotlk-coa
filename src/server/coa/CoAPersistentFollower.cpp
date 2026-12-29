/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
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

constexpr float FollowerCatchUpDistance = 40.0f;
constexpr uint32 FollowerOutsideAreaGraceMs = 10000;

struct npc_coa_persistent_follower : public SmartAI
{
    explicit npc_coa_persistent_follower(Creature* creature) : SmartAI(creature) { }

    void UpdateAI(uint32 diff) override
    {
        bool const following = IsFollowingPlayer();
        me->setActive(following);
        _outsideAreaMs = following && IsOutsideFollowArea() ? _outsideAreaMs + diff : 0;
        SmartAI::UpdateAI(diff);
    }

protected:
    bool CanKeepFollowing(Player* player) override
    {
        if (!me->IsInMap(player) || _outsideAreaMs >= FollowerOutsideAreaGraceMs)
            return false;

        uint32 const quest = GetData(DATA_FOLLOW_QUEST);
        if (quest && player->GetQuestStatus(quest) != QUEST_STATUS_INCOMPLETE)
            return false;

        if (!me->IsInCombat() && !player->IsInFlight() && !me->IsWithinDistInMap(player, FollowerCatchUpDistance))
            CatchUpWith(player);

        return true;
    }

private:
    bool IsOutsideFollowArea() const
    {
        uint32 const area = GetData(DATA_FOLLOW_AREA);
        return area && me->GetAreaId() != area;
    }

    void CatchUpWith(Player* player)
    {
        float x, y, z;
        player->GetClosePoint(x, y, z, me->GetCombatReach());
        me->UpdateAllowedPositionZ(x, y, z);
        me->NearTeleportTo(x, y, z, player->GetOrientation());
    }

    uint32 _outsideAreaMs = 0;
};
}

void AddSC_CoAPersistentFollower()
{
    RegisterCreatureAI(npc_coa_persistent_follower);
}
