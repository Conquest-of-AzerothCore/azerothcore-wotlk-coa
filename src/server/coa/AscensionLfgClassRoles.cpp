/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionCoATalentData.h"
#include "AscensionLfgClassRolesPolicy.h"
#include "AscensionSpecialization.h"
#include "LFGMgr.h"
#include "Player.h"
#include "WorldScript.h"

#include <vector>

namespace
{
uint8 AllowedRoles(Player const* player, uint8 roles)
{
    uint8 const classId = player->getClass();
    if (!IsAscensionCustomClassId(classId))
        return roles;

    std::vector<uint16> specializations;
    for (auto const& specialization : AscensionCompatData::CoASpecializations)
        if (specialization.ClassId == classId)
            specializations.push_back(specialization.SpecId);

    if (specializations.empty())
        return roles;

    return LfgClassRoles::RolesOf(specializations);
}

class AscensionLfgClassRoles : public WorldScript
{
public:
    AscensionLfgClassRoles() : WorldScript("AscensionLfgClassRoles", { WORLDHOOK_ON_STARTUP }) { }

    void OnStartup() override
    {
        sLFGMgr->SetRoleFilter(AllowedRoles);
    }
};
}

void AddSC_AscensionLfgClassRoles()
{
    new AscensionLfgClassRoles();
}
