/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionTerritory.h"
#include "AreaDefines.h"
#include "DBCStores.h"
#include "Log.h"
#include "MapMgr.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include <unordered_map>

namespace
{
enum TownAccess : uint8
{
    TOWN_ACCESS_ALLIANCE = 0x1,
    TOWN_ACCESS_HORDE = 0x2
};

enum TownAreas : uint32
{
    AREA_DOLANAAR = 186,
    AREA_BLOODHOOF_VILLAGE = 222,
    AREA_NIGHTHAVEN = 2361
};

struct StarterTown
{
    uint32 AreaId;
    uint8 Access;
};

constexpr StarterTown StarterTowns[] = {
    {AREA_GOLDSHIRE, TOWN_ACCESS_ALLIANCE},
    {AREA_KHARANOS, TOWN_ACCESS_ALLIANCE},
    {AREA_DOLANAAR, TOWN_ACCESS_ALLIANCE},
    {AREA_BRILL, TOWN_ACCESS_HORDE},
    {AREA_BLOODHOOF_VILLAGE, TOWN_ACCESS_HORDE},
    {AREA_RAZOR_HILL, TOWN_ACCESS_HORDE}
};

std::unordered_map<uint32, uint8> FlightMasterTowns;

uint8 AccessOf(TeamId team)
{
    return team == TEAM_ALLIANCE ? TOWN_ACCESS_ALLIANCE : TOWN_ACCESS_HORDE;
}

FactionTemplateEntry const* PlayerFactionOf(Races race)
{
    ChrRacesEntry const* raceEntry = sChrRacesStore.LookupEntry(race);
    return raceEntry ? sFactionTemplateStore.LookupEntry(raceEntry->FactionID) : nullptr;
}

bool Serves(FactionTemplateEntry const* master, FactionTemplateEntry const* player)
{
    return player && !master->IsHostileTo(*player) && !player->IsHostileTo(*master);
}

uint8 AccessFor(FactionTemplateEntry const* faction)
{
    uint8 access = 0;
    if (Serves(faction, PlayerFactionOf(RACE_HUMAN)))
        access |= TOWN_ACCESS_ALLIANCE;
    if (Serves(faction, PlayerFactionOf(RACE_ORC)))
        access |= TOWN_ACCESS_HORDE;
    return access;
}

uint32 EffectiveNpcFlags(CreatureTemplate const* creature, CreatureData const& data)
{
    return data.npcflag ? data.npcflag : creature->npcflag;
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
    auto const town = FlightMasterTowns.find(player->GetAreaId());
    return town == FlightMasterTowns.end() ? 0 : town->second;
}

void IndexFlightMasterTowns()
{
    FlightMasterTowns.clear();
    for (auto const& [spawnId, data] : sObjectMgr->GetAllCreatureData())
    {
        CreatureTemplate const* creature = sObjectMgr->GetCreatureTemplate(data.id);
        MapEntry const* map = sMapStore.LookupEntry(data.mapid);
        if (!creature || !(EffectiveNpcFlags(creature, data) & UNIT_NPC_FLAG_FLIGHTMASTER) || !map
            || map->Instanceable())
            continue;

        FactionTemplateEntry const* faction = sFactionTemplateStore.LookupEntry(creature->faction);
        AreaTableEntry const* area = sAreaTableStore.LookupEntry(
            sMapMgr->GetAreaId(PHASEMASK_NORMAL, data.mapid, data.posX, data.posY, data.posZ));
        if (!faction || !area || !area->zone)
            continue;

        FlightMasterTowns[area->ID] |= AccessFor(faction);
    }

    FlightMasterTowns[AREA_NIGHTHAVEN] |= TOWN_ACCESS_ALLIANCE | TOWN_ACCESS_HORDE;
    for (StarterTown const& town : StarterTowns)
        FlightMasterTowns[town.AreaId] |= town.Access;
    LOG_INFO("server.loading", ">> Indexed {} towns for Entering Town", FlightMasterTowns.size());
}

class AscensionTerritoryWorld final : public WorldScript
{
public:
    AscensionTerritoryWorld() : WorldScript("AscensionTerritoryWorld", {WORLDHOOK_ON_STARTUP}) { }

    void OnStartup() override
    {
        IndexFlightMasterTowns();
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
