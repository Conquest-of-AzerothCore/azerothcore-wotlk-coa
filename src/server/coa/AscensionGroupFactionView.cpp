/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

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

void ResendMemberReactionFields(Player* player)
{
    if (!player || !player->IsInWorld())
        return;

    ResendReactionFields(player);
    for (Unit* controlled : player->m_Controlled)
        if (controlled->GetCharmerOrOwnerPlayerOrPlayerItself() == player)
            ResendReactionFields(controlled);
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
}

void AddSC_AscensionGroupFactionView()
{
    new ascension_group_faction_view();
}
