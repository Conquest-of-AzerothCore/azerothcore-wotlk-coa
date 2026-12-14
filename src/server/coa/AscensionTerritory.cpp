/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionTerritory.h"
#include "DBCStores.h"
#include "DatabaseEnv.h"
#include "Errors.h"
#include "Log.h"
#include "Player.h"
#include "ScriptMgr.h"
#include <unordered_map>

namespace
{
enum TownAccess : uint8
{
    TOWN_ACCESS_ALLIANCE = 0x1,
    TOWN_ACCESS_HORDE = 0x2,
    TOWN_ACCESS_BOTH = TOWN_ACCESS_ALLIANCE | TOWN_ACCESS_HORDE
};

std::unordered_map<uint32, uint8> SafeTowns;

uint8 AccessOf(TeamId team)
{
    return team == TEAM_ALLIANCE ? TOWN_ACCESS_ALLIANCE : TOWN_ACCESS_HORDE;
}

uint32 OwnAreaTeam(Player const* player)
{
    return player->GetTeamId(true) == TEAM_ALLIANCE ? AREATEAM_ALLY : AREATEAM_HORDE;
}

bool InCapitalOf(Player const* player, uint32 areaTeam)
{
    AreaTableEntry const* zone = sAreaTableStore.LookupEntry(player->GetZoneId());
    return zone && zone->team == areaTeam && (zone->flags & AREA_FLAG_CAPITAL);
}

uint8 TownAccessAt(Player const* player)
{
    auto const town = SafeTowns.find(player->GetAreaId());
    return town == SafeTowns.end() ? 0 : town->second;
}

void LoadSafeTowns()
{
    SafeTowns.clear();
    QueryResult result = WorldDatabase.Query("SELECT `area`, `team_mask` FROM `coa_entering_town`");
    if (!result)
        ABORT("Entering Town: coa_entering_town is empty");

    do
    {
        Field* fields = result->Fetch();
        uint32 const areaId = fields[0].Get<uint32>();
        uint8 const access = fields[1].Get<uint8>();
        AreaTableEntry const* area = sAreaTableStore.LookupEntry(areaId);
        if (!area || !area->zone || !access || (access & ~TOWN_ACCESS_BOTH))
        {
            LOG_ERROR("coa", "Entering Town: coa_entering_town area {} with team_mask {} is not a valid town", areaId,
                access);
            continue;
        }
        SafeTowns[areaId] = access;
    } while (result->NextRow());

    if (SafeTowns.empty())
        ABORT("Entering Town: coa_entering_town has no valid towns");
    LOG_INFO("server.loading", ">> Loaded {} towns for Entering Town", SafeTowns.size());
}

class AscensionTerritoryWorld final : public WorldScript
{
public:
    AscensionTerritoryWorld() : WorldScript("AscensionTerritoryWorld", {WORLDHOOK_ON_STARTUP}) { }

    void OnStartup() override
    {
        LoadSafeTowns();
    }
};
}

bool AscensionTerritory::InEnemyTerritory(Player const* player)
{
    uint8 const own = AccessOf(player->GetTeamId(true));
    uint8 const enemy = own == TOWN_ACCESS_ALLIANCE ? TOWN_ACCESS_HORDE : TOWN_ACCESS_ALLIANCE;
    uint8 const access = TownAccessAt(player);
    return InCapitalOf(player, OwnAreaTeam(player) == AREATEAM_ALLY ? AREATEAM_HORDE : AREATEAM_ALLY)
        || ((access & enemy) && !(access & own));
}

bool AscensionTerritory::InSafeTown(Player const* player)
{
    return InCapitalOf(player, OwnAreaTeam(player)) || (TownAccessAt(player) & AccessOf(player->GetTeamId(true)));
}

void AddSC_AscensionTerritory()
{
    new AscensionTerritoryWorld();
}
