#include "CtfBattlegroundData.h"
#include "DBCStores.h"
#include "DatabaseEnv.h"
#include "GameGraveyard.h"
#include "Log.h"
#include "ObjectMgr.h"
#include "StringFormat.h"
#include "Timer.h"
#include <algorithm>
#include <map>
#include <memory>
#include <unordered_set>

namespace
{
    constexpr std::array<uint32, 3> StockBuffEntries = {179871, 179904, 179905};

    std::map<BattlegroundTypeId, std::unique_ptr<Ctf::MapData>> Maps;
    bool Loaded = false;

    Ctf::MapData* FindMutable(BattlegroundTypeId typeId)
    {
        auto itr = Maps.find(typeId);
        return itr != Maps.end() ? itr->second.get() : nullptr;
    }

    TeamId TeamFromColumn(uint8 team)
    {
        switch (team)
        {
            case 0:
                return TEAM_ALLIANCE;
            case 1:
                return TEAM_HORDE;
            default:
                return TEAM_NEUTRAL;
        }
    }

    std::string CheckWorldData(Ctf::MapData& data, std::unordered_set<uint32> const& templates)
    {
        BattlemasterListEntry const* battlemaster = sBattlemasterListStore.LookupEntry(data.TypeId);
        if (!battlemaster)
            return "no BattlemasterList.dbc entry";

        if (battlemaster->mapid[0] < 0 || battlemaster->mapid[1] != -1)
            return "the BattlemasterList.dbc entry must name exactly one map";

        MapEntry const* map = sMapStore.LookupEntry(uint32(battlemaster->mapid[0]));
        if (!map || !map->IsBattleground())
            return "its map is not a battleground map";

        data.MapId = map->MapID;
        data.ZoneId = map->linked_zone;

        if (!templates.contains(data.TypeId))
            return "no `battleground_template` row";

        for (uint32 graveyard : data.RezGraveyards)
            if (!sGraveyard->GetGraveyard(graveyard))
                return Acore::StringFormat("rez location {} is not in `game_graveyard`", graveyard);

        for (uint32 text : {data.StartTextOneMinute, data.StartTextHalfMinute})
            if (!sObjectMgr->GetBroadcastText(text))
                return Acore::StringFormat("start text {} is not in `broadcast_text`", text);

        for (Ctf::ObjectSpawn const& spawn : data.Objects)
            if (!sObjectMgr->GetGameObjectTemplate(spawn.Entry))
                return Acore::StringFormat("gameobject {} has no template", spawn.Entry);

        return "";
    }
}

std::string Ctf::ValidateMapData(MapData const& data)
{
    if (data.CaptureRadius <= 0.0f)
        return "CaptureRadius must be above 0";

    if (!data.CapturesToWin)
        return "CapturesToWin must be at least 1";

    if (!data.FlagReturnAfterCaptureSeconds)
        return "FlagReturnAfterCaptureSeconds must be at least 1";

    if (!data.RezGraveyards[TEAM_ALLIANCE] || !data.RezGraveyards[TEAM_HORDE])
        return "both rez locations are required";

    if (!data.StartTextOneMinute || !data.StartTextHalfMinute)
        return "both start texts are required";

    std::array<uint32, PVP_TEAMS_COUNT> gates{};
    bool hasBuff = false;
    for (ObjectSpawn const& spawn : data.Objects)
    {
        if (spawn.Kind == ObjectKind::Gate)
        {
            if (spawn.Team != TEAM_ALLIANCE && spawn.Team != TEAM_HORDE)
                return "a gate needs a team";

            if (!spawn.Entry)
                return "a gate needs a gameobject entry";

            ++gates[spawn.Team];
            continue;
        }

        if (std::find(StockBuffEntries.begin(), StockBuffEntries.end(), spawn.Entry) == StockBuffEntries.end())
            return Acore::StringFormat("buff entry {} is not 179871, 179904 or 179905", spawn.Entry);

        hasBuff = true;
    }

    if (!gates[TEAM_ALLIANCE] || !gates[TEAM_HORDE])
        return "at least one gate per team is required";

    if (!hasBuff)
        return "at least one buff is required";

    return "";
}

void Ctf::Load()
{
    if (Loaded)
        return;

    Loaded = true;
    uint32 oldMSTime = getMSTime();

    std::unordered_set<uint32> templates;
    if (QueryResult result = WorldDatabase.Query("SELECT ID FROM battleground_template"))
    {
        do
        {
            templates.insert(result->Fetch()[0].Get<uint32>());
        } while (result->NextRow());
    }

    std::map<uint32, std::vector<ObjectSpawn>> objects;
    if (QueryResult result = WorldDatabase.Query("SELECT BattlemasterListId, Slot, Kind, Entry, Team, X, Y, Z, O, "
        "Rotation0, Rotation1, Rotation2, Rotation3, DespawnAfterSeconds FROM coa_ctf_battleground_object "
        "ORDER BY BattlemasterListId, Slot"))
    {
        do
        {
            Field* fields = result->Fetch();
            uint32 const id = fields[0].Get<uint32>();
            uint8 const kind = fields[2].Get<uint8>();
            if (kind > uint8(ObjectKind::Buff))
            {
                LOG_ERROR("sql.sql", "Table `coa_ctf_battleground_object` row {} slot {} has unknown Kind {}, skipped.",
                    id, fields[1].Get<uint8>(), kind);
                continue;
            }

            objects[id].push_back({ObjectKind(kind), fields[3].Get<uint32>(), TeamFromColumn(fields[4].Get<uint8>()),
                Position(fields[5].Get<float>(), fields[6].Get<float>(), fields[7].Get<float>(),
                    fields[8].Get<float>()),
                {fields[9].Get<float>(), fields[10].Get<float>(), fields[11].Get<float>(), fields[12].Get<float>()},
                fields[13].Get<uint16>()});
        } while (result->NextRow());
    }

    QueryResult result = WorldDatabase.Query("SELECT BattlemasterListId, Enabled, InRandom, RandomWeight, "
        "AllianceFlagX, AllianceFlagY, AllianceFlagZ, AllianceFlagO, HordeFlagX, HordeFlagY, HordeFlagZ, HordeFlagO, "
        "CaptureRadius, AllianceRezLoc, HordeRezLoc, StartTextOneMinute, StartTextHalfMinute, CapturesToWin, "
        "FlagReturnAfterCaptureSeconds FROM coa_ctf_battleground");
    if (!result)
    {
        LOG_INFO("server.loading", ">> Loaded 0 CTF battlegrounds. DB table `coa_ctf_battleground` is empty.");
        return;
    }

    do
    {
        Field* fields = result->Fetch();
        auto data = std::make_unique<MapData>();
        data->TypeId = BattlegroundTypeId(fields[0].Get<uint32>());
        data->Enabled = fields[1].Get<uint8>() != 0;
        data->InRandom = fields[2].Get<uint8>() != 0;
        data->RandomWeight = fields[3].Get<uint8>();
        data->FlagStands[TEAM_ALLIANCE] = Position(fields[4].Get<float>(), fields[5].Get<float>(),
            fields[6].Get<float>(), fields[7].Get<float>());
        data->FlagStands[TEAM_HORDE] = Position(fields[8].Get<float>(), fields[9].Get<float>(),
            fields[10].Get<float>(), fields[11].Get<float>());
        data->CaptureRadius = fields[12].Get<float>();
        data->RezGraveyards = {fields[13].Get<uint32>(), fields[14].Get<uint32>()};
        data->StartTextOneMinute = fields[15].Get<uint32>();
        data->StartTextHalfMinute = fields[16].Get<uint32>();
        data->CapturesToWin = fields[17].Get<uint8>();
        data->FlagReturnAfterCaptureSeconds = fields[18].Get<uint16>();
        data->Objects = std::move(objects[data->TypeId]);

        std::string error = ValidateMapData(*data);
        if (error.empty())
            error = CheckWorldData(*data, templates);

        if (!error.empty())
        {
            LOG_ERROR("sql.sql", "Table `coa_ctf_battleground` row {} skipped: {}.", uint32(data->TypeId), error);
            continue;
        }

        BattlegroundTypeId const typeId = data->TypeId;
        Maps[typeId] = std::move(data);
    } while (result->NextRow());

    LOG_INFO("server.loading", ">> Loaded {} CTF battlegrounds in {} ms", Maps.size(), GetMSTimeDiffToNow(oldMSTime));
}

Ctf::MapData const* Ctf::Find(BattlegroundTypeId typeId)
{
    return FindMutable(typeId);
}

std::vector<Ctf::MapData const*> Ctf::All()
{
    std::vector<MapData const*> all;
    all.reserve(Maps.size());
    for (auto const& [typeId, data] : Maps)
        all.push_back(data.get());
    return all;
}

bool Ctf::IsCaptureTheFlagType(BattlegroundTypeId typeId)
{
    return typeId == BATTLEGROUND_WS || Find(typeId);
}

bool Ctf::IsCaptureTheFlagMap(uint32 mapId)
{
    return std::any_of(Maps.begin(), Maps.end(), [mapId](auto const& entry) { return entry.second->MapId == mapId; });
}

bool Ctf::IsEnabled(BattlegroundTypeId typeId)
{
    MapData const* data = Find(typeId);
    return data && data->Enabled;
}

void Ctf::SetEnabled(BattlegroundTypeId typeId, bool enabled)
{
    if (MapData* data = FindMutable(typeId))
        data->Enabled = enabled;
}

bool Ctf::InCaptureRange(Position const& carrier, Position const& stand, float radius)
{
    return carrier.GetExactDist(&stand) <= radius;
}

std::vector<Ctf::RandomCandidate> Ctf::RandomCandidates()
{
    std::vector<RandomCandidate> candidates;
    for (auto const& [typeId, data] : Maps)
        if (data->Enabled && data->InRandom && data->RandomWeight)
            candidates.push_back({typeId, data->RandomWeight});
    return candidates;
}

BattlegroundTypeId Ctf::PickWeighted(std::vector<RandomCandidate> const& candidates, uint32 roll)
{
    for (RandomCandidate const& candidate : candidates)
    {
        if (roll < candidate.Weight)
            return candidate.TypeId;

        roll -= candidate.Weight;
    }

    return BATTLEGROUND_TYPE_NONE;
}

std::vector<BattlegroundTypeId> Ctf::OrderWeighted(std::vector<RandomCandidate> pool,
    std::function<uint32(uint32 total)> const& roll)
{
    std::vector<BattlegroundTypeId> order;
    order.reserve(pool.size());
    while (!pool.empty())
    {
        uint32 total = 0;
        for (RandomCandidate const& candidate : pool)
            total += candidate.Weight;

        if (!total)
            break;

        BattlegroundTypeId const picked = PickWeighted(pool, roll(total));
        if (picked == BATTLEGROUND_TYPE_NONE)
            break;

        order.push_back(picked);
        std::erase_if(pool, [picked](RandomCandidate const& candidate) { return candidate.TypeId == picked; });
    }

    return order;
}

void Ctf::RegisterForTest(MapData data)
{
    BattlegroundTypeId const typeId = data.TypeId;
    Maps[typeId] = std::make_unique<MapData>(std::move(data));
}

void Ctf::ResetForTest()
{
    Maps.clear();
    Loaded = false;
}
