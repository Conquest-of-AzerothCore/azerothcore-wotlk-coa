/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionTerritory.h"
#include "DBCStores.h"
#include "Player.h"

namespace
{
bool InTerritoryOf(Player const* player, uint32 areaTeam)
{
    AreaTableEntry const* zone = sAreaTableStore.LookupEntry(player->GetZoneId());
    if (!zone || zone->team != areaTeam)
        return false;

    if (zone->flags & AREA_FLAG_CAPITAL)
        return true;

    AreaTableEntry const* area = sAreaTableStore.LookupEntry(player->GetAreaId());
    return area && area->zone && (area->flags & AREA_FLAG_TOWN);
}

uint32 OwnAreaTeam(Player const* player)
{
    return player->GetTeamId(true) == TEAM_ALLIANCE ? AREATEAM_ALLY : AREATEAM_HORDE;
}
}

bool AscensionTerritory::InEnemyTerritory(Player const* player)
{
    return InTerritoryOf(player, OwnAreaTeam(player) == AREATEAM_ALLY ? AREATEAM_HORDE : AREATEAM_ALLY);
}

bool AscensionTerritory::InOwnTerritory(Player const* player)
{
    return InTerritoryOf(player, OwnAreaTeam(player));
}
