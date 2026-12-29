/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionDungeonRelease.h"
#include "AscensionWorldBossMap.h"
#include "AscensionRaidEncounter.h"
#include "Chat.h"
#include "DataMap.h"
#include "DBCStores.h"
#include "GameGraveyard.h"
#include "Group.h"
#include "InstanceScript.h"
#include "LFGMgr.h"
#include "Map.h"
#include "MapMgr.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "WorldPacket.h"
#include "WorldSession.h"

#include <atomic>
#include <mutex>
#include <optional>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace
{
constexpr char const* PENDING_DUNGEON_RELEASE = "ascension_dungeon_release";
constexpr float RELEASE_RESTORE_PERCENT = 0.5f;
constexpr uint32 SPELL_CORPSE_RUNNER = 84015;
constexpr char const* RAID_RELEASE_REFUSED = "You cannot release your spirit during a boss fight.";
constexpr char const* ACTIVE_CHECKPOINT = "ascension_raid_active_checkpoint";
constexpr uint32 GAME_MODE_IRONMAN = 0x0002;
constexpr uint32 GAME_MODE_SURVIVALIST = 0x0004;
constexpr uint32 GAME_MODE_FELFORGED = 0x0080;
constexpr uint32 GAME_MODES_WITHOUT_CHECKPOINT = GAME_MODE_IRONMAN | GAME_MODE_SURVIVALIST | GAME_MODE_FELFORGED;

struct PendingDungeonRelease : DataMap::Base { };

bool InRaidFight(Map* map)
{
    return CoARaidEncounterInProgress(map);
}

bool ReleasesToGraveyard(Player* player)
{
    return CoAIsRaidRulesMap(player->GetMap()) && sGraveyard->GetClosestGraveyard(player, player->GetTeamId());
}

std::mutex g_runStartsLock;
std::unordered_map<uint32, std::pair<uint32, Position>> g_runStarts;

struct ReleaseCheckpoint
{
    uint32 bossId;
    Position position;
};

std::mutex g_checkpointsLock;
std::unordered_map<uint32, std::vector<ReleaseCheckpoint>> g_checkpoints;

std::mutex g_worldBossCheckpointsLock;
std::unordered_map<uint32, Position> g_worldBossCheckpoints;

struct WorldBossShrine
{
    WorldLocation location;
    uint32 zoneId = 0;
    uint32 areaId = 0;
};

std::mutex g_worldBossShrinesLock;
std::unordered_map<uint32, WorldBossShrine> g_worldBossShrines;

std::mutex g_checkpointRequestsLock;
std::unordered_set<uint32> g_checkpointRequests;
std::atomic<uint32> g_checkpointRequestCount{0};

struct ActiveCheckpoint : DataMap::Base
{
    std::optional<Position> position;
    std::unordered_set<uint32> pulled;
};

struct LastCheckpoint
{
    Position position;
    bool revives;
};

std::optional<Position> RegisteredCheckpoint(uint32 mapId, uint32 bossId)
{
    std::lock_guard<std::mutex> guard(g_checkpointsLock);
    auto itr = g_checkpoints.find(mapId);
    if (itr == g_checkpoints.end())
        return std::nullopt;

    for (ReleaseCheckpoint const& checkpoint : itr->second)
        if (checkpoint.bossId == bossId)
            return checkpoint.position;
    return std::nullopt;
}

std::optional<LastCheckpoint> LastCheckpointOf(Map* map)
{
    {
        std::lock_guard<std::mutex> guard(g_worldBossCheckpointsLock);
        auto itr = g_worldBossCheckpoints.find(map->GetId());
        if (itr != g_worldBossCheckpoints.end())
            return LastCheckpoint{ itr->second, false };
    }

    if (!CoAIsRaidRulesMap(map))
        return std::nullopt;

    ActiveCheckpoint const* active = map->CustomData.Get<ActiveCheckpoint>(ACTIVE_CHECKPOINT);
    if (active && active->position)
        return LastCheckpoint{ *active->position, true };
    return std::nullopt;
}

GraveyardStruct const* GraveyardNearShrine(Player const* player, TeamId teamId)
{
    std::lock_guard<std::mutex> guard(g_worldBossShrinesLock);
    auto itr = g_worldBossShrines.find(player->GetMapId());
    if (itr == g_worldBossShrines.end())
        return nullptr;

    WorldBossShrine const& shrine = itr->second;
    WorldLocation const& at = shrine.location;
    return sGraveyard->GetClosestGraveyard(at.GetMapId(), at.GetPositionX(), at.GetPositionY(), at.GetPositionZ(),
        teamId, shrine.areaId, shrine.zoneId, player->getClass() == CLASS_DEATH_KNIGHT);
}

void SendCheckpointsEnabled(Player* player, bool enabled)
{
    WorldPacket packet(SMSG_COA_CHECKPOINTS_ENABLED, 1);
    packet << uint8(enabled ? 1 : 0);
    player->SendDirectMessage(&packet);
}

bool PlaysWithoutCheckpoints(Player const* player)
{
    std::optional<uint32> const mask = sScriptMgr->OnPlayerGetGameModeMask(player);
    return mask && (*mask & GAME_MODES_WITHOUT_CHECKPOINT);
}

bool TakeCheckpointRequest(Player const* player)
{
    if (!g_checkpointRequestCount.load(std::memory_order_relaxed))
        return false;

    std::lock_guard<std::mutex> guard(g_checkpointRequestsLock);
    if (!g_checkpointRequests.erase(player->GetSession()->GetAccountId()))
        return false;
    --g_checkpointRequestCount;
    return true;
}

void RespawnAtCheckpoint(Player* player)
{
    Map* map = player->FindMap();
    if (!map || player->IsAlive() || InRaidFight(map))
        return;

    std::optional<LastCheckpoint> const checkpoint = LastCheckpointOf(map);
    if (!checkpoint)
        return;

    Position const& at = checkpoint->position;
    if (!checkpoint->revives)
    {
        if (!player->HasPlayerFlag(PLAYER_FLAGS_GHOST))
            player->NearTeleportTo(at.GetPositionX(), at.GetPositionY(), at.GetPositionZ(), at.GetOrientation());
        return;
    }

    if (PlaysWithoutCheckpoints(player))
        return;

    player->ResurrectPlayer(RELEASE_RESTORE_PERCENT);
    if (!player->IsAlive())
        return;

    player->SpawnCorpseBones();
    player->NearTeleportTo(at.GetPositionX(), at.GetPositionY(), at.GetPositionZ(), at.GetOrientation());
}

bool HasStart(lfg::LFGDungeonData const* dungeon, uint32 mapId)
{
    return dungeon && dungeon->map == mapId && (dungeon->x || dungeon->y || dungeon->z);
}

void Nearest(Player* player, float x, float y, float z, float o, float& nearestDistance, Position& start)
{
    float const distance = player->GetExactDistSq(x, y, z);
    if (nearestDistance < 0.0f || distance < nearestDistance)
    {
        nearestDistance = distance;
        start.Relocate(x, y, z, o);
    }
}

bool CheckpointStart(Player* player, Position& start)
{
    InstanceScript* instance = player->GetInstanceScript();
    if (!instance)
        return false;

    std::lock_guard<std::mutex> guard(g_checkpointsLock);
    auto itr = g_checkpoints.find(player->GetMapId());
    if (itr == g_checkpoints.end())
        return false;

    float nearestDistance = -1.0f;
    for (ReleaseCheckpoint const& checkpoint : itr->second)
        if (instance->GetBossState(checkpoint.bossId) == DONE)
            Nearest(player, checkpoint.position.GetPositionX(), checkpoint.position.GetPositionY(),
                checkpoint.position.GetPositionZ(), checkpoint.position.GetOrientation(), nearestDistance, start);
    return nearestDistance >= 0.0f;
}

bool InstanceStart(Player* player, Position& start)
{
    Map* map = player->GetMap();
    uint32 const mapId = map->GetId();
    {
        std::lock_guard<std::mutex> guard(g_runStartsLock);
        auto itr = g_runStarts.find(map->GetInstanceId());
        if (itr != g_runStarts.end() && itr->second.first == mapId)
        {
            start = itr->second.second;
            return true;
        }
    }

    if (CheckpointStart(player, start))
        return true;

    if (Group* group = player->GetGroup(); group && group->isLFGGroup())
    {
        lfg::LFGDungeonData const* dungeon = sLFGMgr->GetLFGDungeon(sLFGMgr->GetDungeon(group->GetGUID()));
        if (HasStart(dungeon, mapId))
        {
            start.Relocate(dungeon->x, dungeon->y, dungeon->z, dungeon->o);
            return true;
        }
    }

    float nearestDistance = -1.0f;
    bool withoutStart = false;
    for (LFGDungeonEntry const* entry : sLFGDungeonStore)
    {
        if (!entry || entry->MapID != mapId || Difficulty(entry->Difficulty) != map->GetDifficulty()
            || (entry->Flags & lfg::LFG_FLAG_SEASONAL) || entry->TypeID == lfg::LFG_TYPE_RANDOM)
            continue;
        lfg::LFGDungeonData const* dungeon = sLFGMgr->GetLFGDungeon(entry->ID);
        if (HasStart(dungeon, mapId))
            Nearest(player, dungeon->x, dungeon->y, dungeon->z, dungeon->o, nearestDistance, start);
        else
            withoutStart = true;
    }

    if (nearestDistance < 0.0f || withoutStart)
        for (auto const& [triggerId, teleport] : sObjectMgr->GetAllAreaTriggerTeleports())
            if (teleport.target_mapId == mapId)
                Nearest(player, teleport.target_X, teleport.target_Y, teleport.target_Z, teleport.target_Orientation,
                    nearestDistance, start);
    return nearestDistance >= 0.0f;
}

class ascension_dungeon_release_player : public PlayerScript
{
public:
    ascension_dungeon_release_player()
        : PlayerScript("ascension_dungeon_release_player",
            {PLAYERHOOK_ON_PLAYER_RELEASED_GHOST, PLAYERHOOK_CAN_REPOP_AT_GRAVEYARD, PLAYERHOOK_ON_PLAYER_ENTER_COMBAT,
                PLAYERHOOK_CAN_RELEASE_SPIRIT}) { }

    bool OnPlayerCanReleaseSpirit(Player* player) override
    {
        if (!InRaidFight(player->GetMap()))
            return true;

        ChatHandler(player->GetSession()).SendNotification(RAID_RELEASE_REFUSED);
        return false;
    }

    void OnPlayerReleasedGhost(Player* player) override
    {
        Map* map = player->GetMap();
        if (map->IsDungeon() && !map->IsScriptedPrivateInstance())
            player->CustomData.GetDefault<PendingDungeonRelease>(PENDING_DUNGEON_RELEASE);
    }

    bool OnPlayerCanRepopAtGraveyard(Player* player) override
    {
        if (!player->CustomData.Erase(PENDING_DUNGEON_RELEASE))
            return true;

        Map* map = player->GetMap();
        if (player->IsAlive() || !map->IsDungeon() || map->IsScriptedPrivateInstance() || !player->m_InstanceValid
            || InRaidFight(map) || ReleasesToGraveyard(player))
            return true;

        Position start;
        if (!InstanceStart(player, start))
            return true;

        player->ResurrectPlayer(RELEASE_RESTORE_PERCENT);
        if (!player->IsAlive())
            return true;

        player->SpawnCorpseBones();
        player->NearTeleportTo(start.GetPositionX(), start.GetPositionY(), start.GetPositionZ(), start.GetOrientation());
        if (player->GetMap()->IsNonRaidDungeon() && player->GetMap()->GetDifficulty() < DUNGEON_DIFFICULTY_EPIC)
            player->CastSpell(player, SPELL_CORPSE_RUNNER, true);
        return false;
    }

    void OnPlayerEnterCombat(Player* player, Unit*) override
    {
        player->RemoveAurasDueToSpell(SPELL_CORPSE_RUNNER);
    }
};

class ascension_last_checkpoint_packets : public ServerScript
{
public:
    ascension_last_checkpoint_packets()
        : ServerScript("ascension_last_checkpoint_packets", {SERVERHOOK_CAN_PACKET_RECEIVE_EARLY}) { }

    [[nodiscard]] bool CanPacketReceiveEarly(WorldSession* session, WorldPacket const& packet) override
    {
        if (packet.GetOpcode() != CMSG_COA_RESPAWN_AT_CHECKPOINT)
            return true;

        if (session)
        {
            std::lock_guard<std::mutex> guard(g_checkpointRequestsLock);
            if (g_checkpointRequests.insert(session->GetAccountId()).second)
                ++g_checkpointRequestCount;
        }
        return false;
    }
};

class ascension_last_checkpoint_player : public PlayerScript
{
public:
    ascension_last_checkpoint_player()
        : PlayerScript("ascension_last_checkpoint_player", {PLAYERHOOK_ON_UPDATE, PLAYERHOOK_ON_UPDATE_ZONE}) { }

    void OnPlayerUpdateZone(Player* player, uint32, uint32) override
    {
        Map* map = player->FindMap();
        SendCheckpointsEnabled(player, map && LastCheckpointOf(map));
    }

    void OnPlayerUpdate(Player* player, uint32) override
    {
        if (TakeCheckpointRequest(player))
            RespawnAtCheckpoint(player);
    }
};

class ascension_last_checkpoint_encounters : public GlobalScript
{
public:
    ascension_last_checkpoint_encounters()
        : GlobalScript("ascension_last_checkpoint_encounters", {GLOBALHOOK_ON_BEFORE_SET_BOSS_STATE}) { }

    void OnBeforeSetBossState(uint32 bossId, EncounterState newState, EncounterState, Map* instance) override
    {
        if (newState != IN_PROGRESS || !CoAIsRaidRulesMap(instance))
            return;

        std::optional<Position> const position = RegisteredCheckpoint(instance->GetId(), bossId);
        if (!position)
            return;

        ActiveCheckpoint* active = instance->CustomData.GetDefault<ActiveCheckpoint>(ACTIVE_CHECKPOINT);
        if (!active->pulled.insert(bossId).second)
            return;

        active->position = *position;
        instance->DoForAllPlayers([](Player* player) { SendCheckpointsEnabled(player, true); });
    }
};

class ascension_dungeon_release_map : public AllMapScript
{
public:
    ascension_dungeon_release_map()
        : AllMapScript("ascension_dungeon_release_map", {ALLMAPHOOK_ON_CREATE_MAP}) { }

    void OnCreateMap(Map* map) override
    {
        if (!map->Instanceable())
            return;
        std::lock_guard<std::mutex> guard(g_runStartsLock);
        g_runStarts.erase(map->GetInstanceId());
    }
};

class ascension_world_boss_shrine_zones : public WorldScript
{
public:
    ascension_world_boss_shrine_zones() : WorldScript("ascension_world_boss_shrine_zones", { WORLDHOOK_ON_STARTUP }) { }

    void OnStartup() override
    {
        std::lock_guard<std::mutex> guard(g_worldBossShrinesLock);
        for (auto& [mapId, shrine] : g_worldBossShrines)
        {
            WorldLocation const& at = shrine.location;
            sMapMgr->GetZoneAndAreaId(PHASEMASK_NORMAL, shrine.zoneId, shrine.areaId, at.GetMapId(), at.GetPositionX(),
                at.GetPositionY(), at.GetPositionZ());
        }
    }
};

class ascension_world_boss_without_group : public PlayerScript
{
public:
    ascension_world_boss_without_group()
        : PlayerScript("ascension_world_boss_without_group", { PLAYERHOOK_ON_BEFORE_CHOOSE_GRAVEYARD }) { }

    void OnPlayerBeforeChooseGraveyard(Player* player, TeamId teamId, bool, uint32& graveyardOverride) override
    {
        if (player->m_InstanceValid)
            return;

        if (GraveyardStruct const* graveyard = GraveyardNearShrine(player, teamId))
            graveyardOverride = graveyard->ID;
    }
};
}

void CoASetDungeonReleaseStart(Map* map, Position const& start)
{
    std::lock_guard<std::mutex> guard(g_runStartsLock);
    g_runStarts[map->GetInstanceId()] = { map->GetId(), start };
}

void CoAAddDungeonReleaseCheckpoint(uint32 mapId, uint32 bossId, Position const& position)
{
    std::lock_guard<std::mutex> guard(g_checkpointsLock);
    g_checkpoints[mapId].push_back({ bossId, position });
}

void CoAAddWorldBossCheckpoint(uint32 mapId, Position const& position)
{
    std::lock_guard<std::mutex> guard(g_worldBossCheckpointsLock);
    g_worldBossCheckpoints[mapId] = position;
}

void CoAAddWorldBossShrine(uint32 mapId, uint32 worldMapId, Position const& shrine)
{
    std::lock_guard<std::mutex> guard(g_worldBossShrinesLock);
    g_worldBossShrines[mapId].location = WorldLocation(worldMapId, shrine);
}

bool CoAIsWorldBossMap(uint32 mapId)
{
    std::lock_guard<std::mutex> guard(g_worldBossCheckpointsLock);
    return g_worldBossCheckpoints.contains(mapId);
}

class ascension_dungeon_last_player : public PlayerScript
{
public:
    ascension_dungeon_last_player() : PlayerScript("ascension_dungeon_last_player", { PLAYERHOOK_ON_UPDATE }) { }

    void OnPlayerUpdate(Player* player, uint32) override
    {
        if (player->m_InstanceValid || player->GetGroup())
            return;

        Map* map = player->FindMap();
        if (map && map->IsDungeon() && !map->IsRaid() && map->GetPlayersCountExceptGMs() == 1)
            player->m_InstanceValid = true;
    }
};

void AddSC_AscensionDungeonRelease()
{
    new ascension_dungeon_release_player();
    new ascension_dungeon_release_map();
    new ascension_world_boss_shrine_zones();
    new ascension_world_boss_without_group();
    new ascension_dungeon_last_player();
    new ascension_last_checkpoint_packets();
    new ascension_last_checkpoint_player();
    new ascension_last_checkpoint_encounters();
}
