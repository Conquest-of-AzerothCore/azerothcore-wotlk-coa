/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef COA_ASCENSION_PVE_INSTANCE_H
#define COA_ASCENSION_PVE_INSTANCE_H

#include "AscensionRaidEncounter.h"
#include "AscensionRaidReleasePolicy.h"
#include "Map.h"
#include "Player.h"
#include "Unit.h"

namespace AscensionPvE
{
inline bool IsPvEInstance(Map const* map)
{
    if (!map)
        return false;
    if (map->IsScriptedPrivateInstance())
        return true;
    if (map->IsBattlegroundOrArena())
        return false;
    if (map->IsNonRaidDungeon())
        return true;
    if (CoAIsRaidRulesMap(map))
        return true;
    return map->GetId() == RaidRelease::MapKaldros;
}

inline bool IsPvEInstanceNpcTarget(Unit const* caster, Unit const* target)
{
    if (!caster || !target || !IsPvEInstance(caster->FindMap()))
        return false;
    return !target->IsPlayer() && !target->IsControlledByPlayer() && !target->GetOwnerGUID().IsPlayer();
}

inline void CapSpellCooldown(Player* player, uint32 spellId, uint32 capMs)
{
    if (!player || !spellId)
        return;
    uint32 const remaining = player->GetSpellCooldownDelay(spellId);
    if (remaining > capMs)
        player->ModifySpellCooldown(spellId, -int32(remaining - capMs));
}
}

#endif
