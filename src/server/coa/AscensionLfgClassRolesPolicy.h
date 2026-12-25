/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef COA_ASCENSION_LFG_CLASS_ROLES_POLICY_H
#define COA_ASCENSION_LFG_CLASS_ROLES_POLICY_H

#include "AscensionBossControlRolesPolicy.h"
#include "LFG.h"

#include <algorithm>
#include <cstdint>

namespace LfgClassRoles
{
template <typename SpecializationRange>
std::uint8_t RolesOf(SpecializationRange const& specializations)
{
    auto const any = [&specializations](auto const& listed)
    {
        return std::any_of(std::begin(specializations), std::end(specializations), [&listed](auto spec)
        {
            return std::find(listed.begin(), listed.end(), std::uint32_t(spec)) != listed.end();
        });
    };

    std::uint8_t roles = lfg::PLAYER_ROLE_DAMAGE;
    if (any(BossControlRoles::TankSpecializations))
        roles |= lfg::PLAYER_ROLE_TANK;
    if (any(BossControlRoles::HealerSpecializations))
        roles |= lfg::PLAYER_ROLE_HEALER;
    return roles;
}
}

#endif
