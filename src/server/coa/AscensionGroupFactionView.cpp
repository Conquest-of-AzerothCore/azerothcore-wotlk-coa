/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "Creature.h"
#include "Group.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"

namespace
{
void ResendReactionFields(Unit* unit)
{
    unit->ForceValuesUpdateAtIndex(UNIT_FIELD_FACTIONTEMPLATE);
    unit->ForceValuesUpdateAtIndex(UNIT_FIELD_BYTES_2);
}

void ResendOppositeFactionSummonsInView(Player* viewer)
{
    ObjectGuid const guid = viewer->GetGUID();
    viewer->m_Events.AddEventAtOffset([guid]()
    {
        Player* viewer = ObjectAccessor::FindPlayer(guid);
        if (!viewer || !viewer->IsInWorld())
            return;

        viewer->DoForAllVisibleWorldObjects([viewer](WorldObject* object)
        {
            Creature* summon = object->ToCreature();
            Player const* owner = summon ? summon->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
            if (owner && owner->GetTeamId(true) != viewer->GetTeamId(true))
                ResendReactionFields(summon);
        });
    }, 0ms);
}

void ResendMemberReactionFields(Player* player)
{
    if (!player || !player->IsInWorld())
        return;

    ResendReactionFields(player);
    for (Unit* controlled : player->m_Controlled)
        if (controlled->GetCharmerOrOwnerPlayerOrPlayerItself() == player)
            ResendReactionFields(controlled);
    ResendOppositeFactionSummonsInView(player);
}

void ResendGroupReactionFields(Group* group)
{
    for (GroupReference* itr = group->GetFirstMember(); itr != nullptr; itr = itr->next())
        ResendMemberReactionFields(itr->GetSource());
}

class ascension_group_faction_view : public GroupScript
{
public:
    ascension_group_faction_view()
        : GroupScript("ascension_group_faction_view",
                      {GROUPHOOK_ON_ADD_MEMBER, GROUPHOOK_ON_REMOVE_MEMBER, GROUPHOOK_ON_DISBAND}) { }

    void OnAddMember(Group* group, ObjectGuid) override { ResendGroupReactionFields(group); }

    void OnRemoveMember(Group* group, ObjectGuid guid, RemoveMethod, ObjectGuid, char const*) override
    {
        ResendGroupReactionFields(group);
        ResendMemberReactionFields(ObjectAccessor::FindConnectedPlayer(guid));
    }

    void OnDisband(Group* group) override { ResendGroupReactionFields(group); }
};

class ascension_duel_faction_view : public PlayerScript
{
public:
    ascension_duel_faction_view()
        : PlayerScript("ascension_duel_faction_view", {PLAYERHOOK_ON_DUEL_START, PLAYERHOOK_ON_DUEL_END}) { }

    void OnPlayerDuelStart(Player* first, Player* second) override { ResendSummons(first, second); }

    void OnPlayerDuelEnd(Player* winner, Player* loser, DuelCompleteType) override { ResendSummons(winner, loser); }

private:
    static void ResendSummons(Player* first, Player* second)
    {
        if (first->GetTeamId(true) == second->GetTeamId(true) || !first->IsInSameRaidWith(second))
            return;
        ResendOppositeFactionSummonsInView(first);
        ResendOppositeFactionSummonsInView(second);
    }
};
}

void AddSC_AscensionGroupFactionView()
{
    new ascension_group_faction_view();
    new ascension_duel_faction_view();
}
