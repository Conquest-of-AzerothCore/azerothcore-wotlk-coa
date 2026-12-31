/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license:
 * https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#include "AscensionReaperTalents.h"
#include "AccountMgr.h"
#include "ArenaSeasonMgr.h"
#include "ArenaTeam.h"
#include "ArenaTeamMgr.h"
#include "AscensionBattlegroundCatchUp.h"
#include "AscensionWorldBossLoot.h"
#include "AscensionBattlegroundCombat.h"
#include "AscensionCacheRewards.h"
#include "AscensionClassTuningConfig.h"
#include "AscensionCoATalentState.h"
#include "AscensionEquippedGearLoot.h"
#include "AscensionHighRiskMaterials.h"
#include "AscensionItemLadder.h"
#include "AscensionItemScaling.h"
#include "AscensionNativeItemScaling.h"
#include "AscensionPersonalBank.h"
#include "AscensionPingConfig.h"
#include "AscensionQuestLog.h"
#include "AscensionRunemasterBrand.h"
#include "AscensionSpecialization.h"
#include "AscensionVanityOwnership.h"
#include "AscensionVoidPortal.h"
#include "AscensionWisdomball.h"
#include "AscensionWildcard.h"
#include "AscensionWildcardStarterData.h"
#include "AsyncCallbackProcessor.h"
#include "AuctionHouseMgr.h"
#include "Bag.h"
#include "BattlegroundMgr.h"
#include "BattlegroundQueue.h"
#include "CharacterCache.h"
#include "CharmInfo.h"
#include "Chat.h"
#include "ClientDBC.h"
#include "CoAChatLog.h"
#include "CoACreatureScaling.h"
#include "CoADungeonSpellDamage.h"
#include "CoADungeonTuning.h"
#include "CoAEconomyLog.h"
#include "CoAFishingEvents.h"
#include "CoAPtrCharacterCopy.h"
#include "Config.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "AscensionCreaturePreset.h"
#include "DBCStores.h"
#include "DatabaseEnv.h"
#include "CellImpl.h"
#include "DynamicObject.h"
#include "GridNotifiersImpl.h"
#include "GameEventMgr.h"
#include "GameObject.h"
#include "GameTime.h"
#include "GitRevision.h"
#include "GossipDef.h"
#include "GridDefines.h"
#include "GridTerrainLoader.h"
#include "Group.h"
#include "GroupMgr.h"
#include "Guild.h"
#include "GuildMgr.h"
#include "InstanceScript.h"
#include "InstanceSaveMgr.h"
#include "Item.h"
#include "LFGMgr.h"
#include "LFGPackets.h"
#include "ItemPackets.h"
#include "InstancePackets.h"
#include "NPCPackets.h"
#include "Log.h"
#include "LocalLevelScaling.h"
#include "LootMgr.h"
#include "Mail.h"
#include "Map.h"
#include "MapMgr.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Opcodes.h"
#include "Pet.h"
#include "PetPackets.h"
#include "QuestPackets.h"
#include "Player.h"
#include "ReputationMgr.h"
#include "QuestDef.h"
#include "QuestLogExtended.h"
#include "QueryCallback.h"
#include "ScriptMgr.h"
#include "SocialMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "StringFormat.h"
#include "TemporarySummon.h"
#include "Timer.h"
#include "TypeContainerVisitor.h"
#include "UpdateData.h"
#include "UpdateFields.h"
#include "VMapFactory.h"
#include "VMapMgr2.h"
#include "Vehicle.h"
#include "World.h"
#include "WorldPacket.h"
#include "WorldSession.h"
#include "WhoListCacheMgr.h"

#include "CoAGameplayClock.h"
#include "CoAGameplayIsolation.h"
#include "CoAGameplayPlacement.h"
#include "CoAGameplayRaidBots.h"
#include "CoAGameplayTimeline.h"
#include "CoARotationData.h"
#include "CoASpellbook.h"
#include <boost/bind/placeholders.hpp>
#include <boost/property_tree/json_parser.hpp>
#include <algorithm>
#include <array>
#include <bit>
#include <chrono>
#include <cmath>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <functional>
#include <future>
#include <list>
#include <limits>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <set>
#include <unordered_map>
#include <unordered_set>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace
{
using Tree = boost::property_tree::ptree;
using Clock = std::chrono::steady_clock;
using CoAGameplay::LaneActivity;
using CoAGameplay::StepRequest;

std::set<ObjectGuid> NoRegenerationActors;

using FishingPoolSpawn = std::tuple<uint32, uint32, ObjectGuid>;
thread_local std::vector<FishingPoolSpawn>* CapturedFishingPools = nullptr;

class ScopedFishingPoolCapture
{
public:
    explicit ScopedFishingPoolCapture(std::vector<FishingPoolSpawn>& pools)
        : _previous(std::exchange(CapturedFishingPools, &pools)) { }

    ~ScopedFishingPoolCapture() { CapturedFishingPools = _previous; }

private:
    std::vector<FishingPoolSpawn>* _previous;
};

class CoAGameplayTestRegeneration final : public PlayerScript
{
public:
    CoAGameplayTestRegeneration() : PlayerScript("CoAGameplayTestRegeneration",
        {PLAYERHOOK_ON_CAN_REGENERATE}) { }

    bool OnPlayerCanRegenerate(Player* player, int32) override
    {
        return !NoRegenerationActors.contains(player->GetGUID());
    }
};
constexpr uint32 MaximumCreatures = 16;
constexpr uint32 MeleeHitSamples = 2000;

uint32 MaximumPlayers(uint32 schema)
{
    return schema == 2 ? 25 : 8;
}

uint32 MaximumTimeoutMs(uint32 schema, bool accelerated)
{
    if (accelerated)
        return 7200000;
    return schema == 2 ? 1200000 : 600000;
}

constexpr uint16 LevelScalingOpcode = 0x0667;
constexpr uint16 ApplyAppearancesOpcode = 0x0697;
constexpr uint16 KnownEntriesUploadOpcode = 0x0727;
constexpr uint16 KnownEntriesOpcode = 0x0726;
constexpr uint16 UpdateEntriesResultOpcode = 0x072C;
constexpr uint32 TalentRequestWindowMs = 2000;
constexpr std::size_t QuestQuerySortOffset = 16;
constexpr std::size_t QuestQueryTypeOffset = 20;
constexpr std::size_t QuestQueryFlagsOffset = 80;
constexpr std::size_t QuestQueryFirstChoiceItemOffset = 136;
constexpr uint32 AverageItemLevelAddonField = 5;

void Require(bool condition, std::string const& message)
{
    if (!condition)
        throw std::runtime_error(message);
}

std::pair<uint8, uint64> BankMoneyOwner(Player* player, Tree const& step)
{
    std::string const kind = step.get<std::string>("bank_kind");
    Require(kind == "personal" || kind == "realm", "bank_kind must be personal or realm");
    uint8 const ownerKind =
        kind == "realm" ? uint8(AscensionPersonalBank::REALM) : uint8(AscensionPersonalBank::PERSONAL);
    uint64 const owner = ownerKind == AscensionPersonalBank::REALM ? uint64(player->GetSession()->GetAccountId())
                                                                  : uint64(player->GetGUID().GetCounter());
    return {ownerKind, step.get<uint64>("owner_id", owner)};
}

std::list<GameObject*> OwnedGameObjects(Player* player, uint32 entry)
{
    Require(sObjectMgr->GetGameObjectTemplate(entry) != nullptr, "Unknown gameobject entry");
    std::list<GameObject*> objects;
    player->GetGameObjectListWithEntryInGrid(objects, entry, 100.0f);
    objects.remove_if([player](GameObject* object)
    {
        return !object->IsInWorld() || object->GetOwnerGUID() != player->GetGUID() || !player->InSamePhase(object);
    });
    return objects;
}

GameObject* ChosenGameObject(Player* player, std::list<GameObject*> const& objects, bool nearest,
    std::string const& refusal)
{
    if (!nearest)
    {
        Require(objects.size() == 1, refusal);
        return objects.front();
    }
    Require(!objects.empty(), "Nearest gameobject use needs at least one object");
    return *std::min_element(objects.begin(), objects.end(), [player](GameObject* left, GameObject* right)
    {
        return player->GetExactDistSq(left) < player->GetExactDistSq(right);
    });
}

uint8 OpenLootSlotForItem(Player* player, uint32 entry)
{
    Loot* source = nullptr;
    if (Creature* creature = player->GetMap()->GetCreature(player->GetLootGUID()))
        source = &creature->loot;
    else if (GameObject* chest = player->GetMap()->GetGameObject(player->GetLootGUID()))
        source = &chest->loot;
    Require(source != nullptr, "Item-selected loot needs an open creature corpse or chest");
    Loot& loot = *source;
    for (uint32 candidate = 0; candidate < loot.GetMaxSlotInLootFor(player); ++candidate)
        if (LootItem* item = loot.LootItemInSlot(candidate, player))
            if (item->itemid == entry || ItemScaling::BaseEntry(item->itemid) == entry)
                return uint8(candidate);
    throw std::runtime_error("Requested item is not in this player's loot");
}

void WriteResult(std::string const& path, Tree const& result)
{
    Require(!path.empty() && !std::filesystem::exists(path), "Output path must be new");
    std::string temporary = path + ".tmp";
    boost::property_tree::write_json(temporary, result);
    std::filesystem::rename(temporary, path);
}

bool WriteCaseResult(std::string const& path, Tree const& result)
{
    try
    {
        WriteResult(path, result);
        return true;
    }
    catch (std::exception const& error)
    {
        LOG_ERROR("coa.gameplay_test", "Could not write gameplay result: {}", error.what());
        return false;
    }
}

bool TerrainTileExists(uint32 mapId, float x, float y)
{
    static std::map<std::tuple<uint32, uint32, uint32>, bool> known;
    GridCoord const grid = Acore::ComputeGridCoord(x, y);
    auto const key = std::make_tuple(mapId, grid.x_coord, grid.y_coord);
    if (auto const itr = known.find(key); itr != known.end())
        return itr->second;
    bool const exists = GridTerrainLoader::ExistMap(mapId, int(grid.x_coord), int(grid.y_coord))
        || GridTerrainLoader::ExistVMap(mapId, int(grid.x_coord), int(grid.y_coord));
    known.emplace(key, exists);
    return exists;
}

CoAGameplay::PlacementSample ProbeTerrain(uint32 mapId, uint32 phaseMask, float x, float y, float z)
{
    Require(sMapStore.LookupEntry(mapId) != nullptr, "Unknown map: " + std::to_string(mapId));
    Require(VMAP::VMapFactory::createOrGetVMapMgr()->isHeightCalcEnabled(), "VMap height calculation is disabled");
    Map* map = sMapMgr->CreateBaseMap(mapId);
    map->GetGridTerrainData(x, y);

    CoAGameplay::PlacementSample sample;
    sample.z = z;
    if (float const floor = map->GetHeight(x, y, z + Z_OFFSET_FIND_HEIGHT, true, DEFAULT_HEIGHT_SEARCH);
        floor > INVALID_HEIGHT)
        sample.floorZ = floor;
    if (float const terrain = map->GetGridHeight(x, y); terrain > INVALID_HEIGHT)
        sample.terrainZ = terrain;
    LiquidData const liquid = map->GetLiquidData(phaseMask, x, y, z, DEFAULT_COLLISION_HEIGHT, MAP_ALL_LIQUIDS);
    if (liquid.Status != LIQUID_MAP_NO_WATER)
        sample.liquidLevel = liquid.Level;
    sample.terrainAvailable = TerrainTileExists(mapId, x, y);
    return sample;
}

float ProbeClearance(std::vector<CoAGameplay::ClearanceRay> const& rays, uint32 mapId, float x, float y, float z)
{
    Require(sMapStore.LookupEntry(mapId) != nullptr, "Unknown map: " + std::to_string(mapId));
    Require(sWorld->getBoolConfig(CONFIG_VMAP_ENABLE_LOS)
        && VMAP::VMapFactory::createOrGetVMapMgr()->isLineOfSightCalcEnabled(), "VMap line of sight is disabled");
    Map* map = sMapMgr->CreateBaseMap(mapId);
    map->GetGridTerrainData(x, y);
    return CoAGameplay::NearestHit(rays, [map, x, y, z](CoAGameplay::ClearanceRay const& ray) -> std::optional<float>
    {
        float const startZ = z + ray.originHeight;
        float const endX = x + ray.dx * CoAGameplay::ClearanceReach;
        float const endY = y + ray.dy * CoAGameplay::ClearanceReach;
        float const endZ = startZ + ray.dz * CoAGameplay::ClearanceReach;
        map->GetGridTerrainData(endX, endY);
        float hitX = endX;
        float hitY = endY;
        float hitZ = endZ;
        if (!map->GetMapCollisionData().GetStaticTree().GetObjectHitPos(x, y, startZ, endX, endY, endZ,
            hitX, hitY, hitZ, 0.0f))
            return std::nullopt;
        return std::hypot(hitX - x, hitY - y, hitZ - startZ);
    });
}

SpawnData const& FindSpawn(Tree const& step)
{
    uint32 const guid = step.get<uint32>("guid");
    if (step.get<std::string>("spawn_type") == "creature")
    {
        CreatureData const* spawn = sObjectMgr->GetCreatureData(guid);
        Require(spawn != nullptr, "Unknown creature spawn: " + std::to_string(guid));
        return *spawn;
    }
    GameObjectData const* spawn = sObjectMgr->GetGameObjectData(guid);
    Require(spawn != nullptr, "Unknown gameobject spawn: " + std::to_string(guid));
    return *spawn;
}

struct ClientDisplayIds
{
    std::unordered_set<uint32> creatures;
    std::unordered_set<uint32> gameObjects;
};

ClientDisplayIds const& LoadedClientDisplayIds()
{
    static std::optional<ClientDisplayIds> loaded;
    if (!loaded)
    {
        std::optional<std::unordered_set<uint32>> creatures =
            CoAGameplay::ReadClientDbcIds(GetClientDBCPath("CreatureDisplayInfo.dbc"));
        std::optional<std::unordered_set<uint32>> gameObjects =
            CoAGameplay::ReadClientDbcIds(GetClientDBCPath("GameObjectDisplayInfo.dbc"));
        Require(creatures && gameObjects, "Client display DBC files are unreadable");
        loaded = ClientDisplayIds{std::move(*creatures), std::move(*gameObjects)};
    }
    return *loaded;
}

struct SpawnInspection
{
    uint32 entry{0};
    CoAGameplay::PlacementSample sample;
    CoAGameplay::PlacementVerdict verdict{CoAGameplay::PlacementVerdict::Unchecked};
    std::vector<std::pair<uint32, CoAGameplay::DisplayState>> displays;
    uint8 standState{0};
};

SpawnInspection InspectCreatureSpawn(CreatureData const& spawn, float tolerance)
{
    CreatureTemplate const* creatureTemplate = sObjectMgr->GetCreatureTemplate(spawn.id);
    Require(creatureTemplate != nullptr, "Creature spawn " + std::to_string(spawn.spawnId) + " has no template");
    CreatureAddon const* addon = sObjectMgr->GetCreatureAddon(spawn.spawnId);
    if (!addon)
        addon = sObjectMgr->GetCreatureTemplateAddon(spawn.id);
    CreatureMovementData const* movementOverride = sObjectMgr->GetCreatureMovementOverride(spawn.spawnId);
    CreatureMovementData const& movement = movementOverride ? *movementOverride : creatureTemplate->Movement;
    uint8 const animTier = addon ? uint8((addon->bytes1 >> 24) & 0xFF) : 0;

    SpawnInspection inspection;
    inspection.entry = spawn.id;
    inspection.sample = ProbeTerrain(spawn.mapid, spawn.phaseMask, spawn.posX, spawn.posY, spawn.posZ);
    inspection.sample.mayFloat = CoAGameplay::CreatureMayFloat(movement, creatureTemplate->flags_extra, animTier);
    inspection.sample.maySwim = movement.IsSwimAllowed();
    inspection.verdict = CoAGameplay::ClassifyPlacement(inspection.sample, tolerance);
    inspection.standState = addon ? uint8(addon->bytes1 & 0xFF) : 0;

    std::unordered_set<uint32> const& client = LoadedClientDisplayIds().creatures;
    std::vector<uint32> displayIds;
    if (spawn.displayid)
        displayIds.push_back(spawn.displayid);
    for (CreatureModel const& model : creatureTemplate->Models)
        if (std::find(displayIds.begin(), displayIds.end(), model.CreatureDisplayID) == displayIds.end())
            displayIds.push_back(model.CreatureDisplayID);
    for (uint32 displayId : displayIds)
        inspection.displays.emplace_back(displayId, CoAGameplay::ClassifyDisplay(
            sCreatureDisplayInfoStore.LookupEntry(displayId) != nullptr, client.contains(displayId)));
    return inspection;
}

SpawnInspection InspectGameObjectSpawn(GameObjectData const& spawn, float tolerance)
{
    GameObjectTemplate const* objectTemplate = sObjectMgr->GetGameObjectTemplate(spawn.id);
    Require(objectTemplate != nullptr, "Gameobject spawn " + std::to_string(spawn.spawnId) + " has no template");

    SpawnInspection inspection;
    inspection.entry = spawn.id;
    inspection.sample = ProbeTerrain(spawn.mapid, spawn.phaseMask, spawn.posX, spawn.posY, spawn.posZ);
    inspection.sample.mayFloat = CoAGameplay::GameObjectMayFloat(objectTemplate->type, objectTemplate->displayId);
    inspection.verdict = CoAGameplay::ClassifyPlacement(inspection.sample, tolerance);
    if (uint32 const displayId = objectTemplate->displayId)
        inspection.displays.emplace_back(displayId, CoAGameplay::ClassifyDisplay(
            sGameObjectDisplayInfoStore.LookupEntry(displayId) != nullptr,
            LoadedClientDisplayIds().gameObjects.contains(displayId)));
    return inspection;
}

SpawnInspection InspectSpawn(Tree const& step, float tolerance)
{
    uint32 const guid = step.get<uint32>("guid");
    if (step.get<std::string>("spawn_type") == "creature")
    {
        CreatureData const* spawn = sObjectMgr->GetCreatureData(guid);
        Require(spawn != nullptr, "Unknown creature spawn: " + std::to_string(guid));
        return InspectCreatureSpawn(*spawn, tolerance);
    }
    GameObjectData const* spawn = sObjectMgr->GetGameObjectData(guid);
    Require(spawn != nullptr, "Unknown gameobject spawn: " + std::to_string(guid));
    return InspectGameObjectSpawn(*spawn, tolerance);
}

std::unordered_map<ObjectGuid::LowType, uint32> PositiveEventSpawns(
    std::vector<std::list<ObjectGuid::LowType>> const& spawnLists)
{
    std::size_t const eventCount = sGameEventMgr->GetEventMap().size();
    std::unordered_map<ObjectGuid::LowType, uint32> linked;
    for (std::size_t index = 0; index < spawnLists.size(); ++index)
        if (std::optional<uint32> const eventId = CoAGameplay::PositiveGameEventId(eventCount, index))
            for (ObjectGuid::LowType spawnId : spawnLists[index])
                linked.try_emplace(spawnId, *eventId);
    return linked;
}

bool IsPlacementMetric(std::string const& metric)
{
    return metric == "spawn_placement" || metric == "spawn_ground_gap" || metric == "spawn_submerged"
        || metric == "spawn_display_state" || metric == "spawn_stand_state" || metric == "spawn_clearance"
        || metric == "spawn_headroom" || metric == "spawn_distance" || metric == "point_placement"
        || metric == "point_ground_gap";
}

double MeasurePlacement(std::string const& metric, Tree const& step)
{
    if (metric == "point_placement" || metric == "point_ground_gap")
    {
        CoAGameplay::PlacementSample const sample = ProbeTerrain(step.get<uint32>("map"), PHASEMASK_NORMAL,
            step.get<float>("x"), step.get<float>("y"), step.get<float>("z"));
        if (metric == "point_placement")
            return double(CoAGameplay::ClassifyPlacement(sample, step.get<float>("tolerance")));
        std::optional<float> const gap = CoAGameplay::GroundGap(sample);
        Require(gap.has_value(), "No ground found for the point");
        return *gap;
    }

    if (metric == "spawn_distance")
    {
        SpawnData const& spawn = FindSpawn(step);
        return std::hypot(spawn.posX - step.get<float>("x"), spawn.posY - step.get<float>("y"),
            spawn.posZ - step.get<float>("z"));
    }

    if (metric == "spawn_clearance" || metric == "spawn_headroom")
    {
        SpawnData const& spawn = FindSpawn(step);
        return ProbeClearance(metric == "spawn_clearance" ? CoAGameplay::LevelRays() : CoAGameplay::HeadroomRays(),
            spawn.mapid, spawn.posX, spawn.posY, spawn.posZ);
    }

    SpawnInspection const inspection = InspectSpawn(step,
        metric == "spawn_placement" ? step.get<float>("tolerance") : CoAGameplay::DefaultPlacementTolerance);
    if (metric == "spawn_placement")
        return double(inspection.verdict);
    if (metric == "spawn_ground_gap")
    {
        std::optional<float> const gap = CoAGameplay::GroundGap(inspection.sample);
        Require(gap.has_value(), "No ground found for the spawn");
        return *gap;
    }
    if (metric == "spawn_submerged")
        return CoAGameplay::IsSubmerged(inspection.sample) ? 1.0 : 0.0;
    if (metric == "spawn_stand_state")
    {
        Require(step.get<std::string>("spawn_type") == "creature", "Stand state metric needs a creature spawn");
        return inspection.standState;
    }
    Require(!inspection.displays.empty(), "Spawn has no display to check");
    CoAGameplay::DisplayState worst = CoAGameplay::DisplayState::Client;
    for (auto const& [displayId, state] : inspection.displays)
        worst = std::min(worst, state);
    return double(worst);
}

uint64 Elapsed(Clock::time_point start)
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - start).count();
}

uint64 GameElapsed(TimePoint start)
{
    return uint64(std::max<Milliseconds::rep>(0,
        std::chrono::duration_cast<Milliseconds>(GameTime::Now() - start).count()));
}

bool IsRunId(std::string const& id)
{
    return id.size() == 12 && id.find_first_not_of("0123456789abcdef") == std::string::npos;
}

constexpr uint64 RunnerPatienceMs = 600000;
constexpr uint64 TeardownRecheckMs = 50;
constexpr uint64 RealBackstopFactor = 3;
constexpr uint32 DefaultStartHour = 10;
constexpr uint32 HoursPerDay = 24;
constexpr int32 DaysToFindAnHour = 3;
constexpr char const* RealClock = "real";
constexpr char const* SimulatedClock = "simulated";

std::tm RealmLocalTime(Seconds time)
{
    return Acore::Time::TimeBreakdown(time_t(time.count()));
}

std::string RealmLocalText(Seconds time)
{
    std::tm const local = RealmLocalTime(time);
    return Acore::StringFormat("{:04}-{:02}-{:02} {:02}:{:02}:{:02}", local.tm_year + 1900, local.tm_mon + 1,
        local.tm_mday, local.tm_hour, local.tm_min, local.tm_sec);
}

SystemTimePoint NextRealmLocalHour(SystemTimePoint from, uint32 hour)
{
    std::tm const today = RealmLocalTime(std::chrono::floor<Seconds>(from.time_since_epoch()));
    for (int32 day = 0; day < DaysToFindAnHour; ++day)
    {
        std::tm start = today;
        start.tm_mday += day;
        start.tm_hour = int32(hour);
        start.tm_min = 0;
        start.tm_sec = 0;
        start.tm_isdst = -1;
        time_t const startTime = std::mktime(&start);
        Require(startTime != time_t(-1), "Could not convert a realm-local hour to a timestamp");
        SystemTimePoint const point = std::chrono::system_clock::from_time_t(startTime);
        if (point >= from)
            return point;
    }
    throw std::runtime_error("Could not find the next realm-local hour");
}

bool InFirstMinuteOfHour(Seconds time, uint32 hour)
{
    std::tm const local = RealmLocalTime(time);
    return uint32(local.tm_hour) == hour && local.tm_min == 0;
}

void RequireRealmLocalHour(uint32 hour)
{
    std::tm const local = RealmLocalTime(GameTime::GetGameTime());
    Require(uint32(local.tm_hour) == hour, Acore::StringFormat("Case needs realm-local hour {:02}:00-{:02}:59, but "
        "realm-local time is {:02}:{:02}; run it on a worldserver whose TZ puts local time in that hour", hour, hour,
        local.tm_hour, local.tm_min));
}

class GameEventStates
{
public:
    GameEventStates() = default;
    GameEventStates(GameEventStates const&) = delete;
    GameEventStates& operator=(GameEventStates const&) = delete;

    ~GameEventStates()
    {
        for (auto const& [eventId, active] : _original)
            Apply(eventId, active);
    }

    void Set(uint16 eventId, bool active)
    {
        GameEventMgr::GameEventDataMap const& events = sGameEventMgr->GetEventMap();
        Require(eventId < events.size() && events[eventId].isValid(), "Unknown game event");
        _original.try_emplace(eventId, sGameEventMgr->IsActiveEvent(eventId));
        Apply(eventId, active);
        Require(sGameEventMgr->IsActiveEvent(eventId) == active, "The game event did not change state");
    }

private:
    static void Apply(uint16 eventId, bool active)
    {
        if (sGameEventMgr->IsActiveEvent(eventId) == active)
            return;
        if (active)
            sGameEventMgr->StartEvent(eventId, true);
        else
            sGameEventMgr->StopEvent(eventId, true);
    }

    std::map<uint16, bool> _original;
};

bool RunConsoleCommand(std::string const& command, std::string& output)
{
    CliHandler handler(&output, [](void* context, std::string_view text)
    {
        static_cast<std::string*>(context)->append(text);
    });
    return handler.ParseCommands(command) && !handler.HasSentErrorMessage();
}

class ArenaSeasonOverride
{
public:
    ArenaSeasonOverride() : _original(sArenaSeasonMgr->GetSeasonState()) { }
    ArenaSeasonOverride(ArenaSeasonOverride const&) = delete;
    ArenaSeasonOverride& operator=(ArenaSeasonOverride const&) = delete;

    ~ArenaSeasonOverride()
    {
        sArenaSeasonMgr->SetSeasonState(_original, false);
    }

    void Set(bool active)
    {
        sArenaSeasonMgr->SetSeasonState(active ? ARENA_SEASON_STATE_IN_PROGRESS : ARENA_SEASON_STATE_DISABLED, false);
    }

private:
    ArenaSeasonState const _original;
};

class ConsoleRestores
{
public:
    ConsoleRestores() = default;
    ConsoleRestores(ConsoleRestores const&) = delete;
    ConsoleRestores& operator=(ConsoleRestores const&) = delete;

    ~ConsoleRestores()
    {
        for (auto command = _commands.rbegin(); command != _commands.rend(); ++command)
        {
            std::string output;
            try
            {
                if (!RunConsoleCommand(*command, output))
                    LOG_ERROR("coa.gameplay_test", "Restore command '{}' failed: {}", *command, output);
            }
            catch (std::exception const& error)
            {
                LOG_ERROR("coa.gameplay_test", "Restore command '{}' failed: {}", *command, error.what());
            }
        }
    }

    void Add(std::string command)
    {
        _commands.push_back(std::move(command));
    }

private:
    std::vector<std::string> _commands;
};

class TwoSideConfig
{
public:
    explicit TwoSideConfig(boost::property_tree::ptree const& settings)
    {
        Set(CONFIG_ALLOW_TWO_SIDE_TRADE, settings.get<bool>("trade", false));
        Set(CONFIG_ALLOW_TWO_SIDE_INTERACTION_MAIL, settings.get<bool>("mail", false));
        if (auto group = settings.get_optional<bool>("group"))
            Set(CONFIG_ALLOW_TWO_SIDE_INTERACTION_GROUP, *group);
        if (auto auction = settings.get_optional<bool>("auction"))
            Set(CONFIG_ALLOW_TWO_SIDE_INTERACTION_AUCTION, *auction);
    }

    TwoSideConfig(TwoSideConfig const&) = delete;
    TwoSideConfig& operator=(TwoSideConfig const&) = delete;

    ~TwoSideConfig()
    {
        for (auto const& [config, value] : _original)
            sWorld->setBoolConfig(config, value);
    }

private:
    void Set(ServerConfigs config, bool value)
    {
        _original.try_emplace(config, sWorld->getBoolConfig(config));
        sWorld->setBoolConfig(config, value);
    }

    std::map<ServerConfigs, bool> _original;
};

class CreatureLootRows
{
public:
    explicit CreatureLootRows(boost::property_tree::ptree const& rows)
    {
        for (auto const& [key, row] : rows)
        {
            uint32 const entry = row.get<uint32>("entry");
            uint32 const item = row.get<uint32>("item");
            Require(sObjectMgr->GetItemTemplate(item), "Unknown loot row item");
            Require(!WorldDatabase.Query("SELECT 1 FROM `creature_loot_template` WHERE `Entry` = {} AND `Item` = {}",
                entry, item), "The loot row already exists");
            _rows.emplace_back(entry, item);
        }
        try
        {
            WorldDatabaseTransaction trans = WorldDatabase.BeginTransaction();
            for (auto const& [entry, item] : _rows)
                trans->Append("INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, "
                    "`QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`) "
                    "VALUES ({}, {}, 0, 100, 0, 1, 0, 1, 1)", entry, item);
            WorldDatabase.DirectCommitTransaction(trans);
            for (auto const& [entry, item] : _rows)
                Require(bool(WorldDatabase.Query("SELECT 1 FROM `creature_loot_template` "
                    "WHERE `Entry` = {} AND `Item` = {}", entry, item)), "The loot row was not written");
            Reload();
        }
        catch (...)
        {
            Remove();
            throw;
        }
    }

    CreatureLootRows(CreatureLootRows const&) = delete;
    CreatureLootRows& operator=(CreatureLootRows const&) = delete;

    ~CreatureLootRows()
    {
        Remove();
        try
        {
            Reload();
        }
        catch (std::exception const& error)
        {
            LOG_ERROR("coa.gameplay_test", "Could not restore creature loot: {}", error.what());
        }
    }

private:
    void Remove()
    {
        for (auto const& [entry, item] : _rows)
            WorldDatabase.DirectExecute("DELETE FROM `creature_loot_template` WHERE `Entry` = {} AND `Item` = {}",
                entry, item);
    }

    static void Reload()
    {
        std::string output;
        Require(RunConsoleCommand("reload creature_loot_template", output),
            "Could not reload creature loot");
    }

    std::vector<std::pair<uint32, uint32>> _rows;
};

class ClassModelConfig
{
public:
    explicit ClassModelConfig(std::string model)
        : _original(AscensionWorldBossLoot::SetClassModelOverride(std::move(model)))
    {
    }

    ClassModelConfig(ClassModelConfig const&) = delete;
    ClassModelConfig& operator=(ClassModelConfig const&) = delete;

    ~ClassModelConfig()
    {
        AscensionWorldBossLoot::SetClassModelOverride(_original);
    }

private:
    std::string _original;
};

class ChatLogConfig
{
public:
    explicit ChatLogConfig(std::optional<uint32> maxPending) : _original(CoAChatLog::SetEnabled(true)),
        _droppedAtStart(CoAChatLog::Dropped())
    {
        if (maxPending)
            _originalMaxPending = CoAChatLog::SetMaxPending(*maxPending);
    }

    ChatLogConfig(ChatLogConfig const&) = delete;
    ChatLogConfig& operator=(ChatLogConfig const&) = delete;

    ~ChatLogConfig()
    {
        CoAChatLog::Flush(true);
        CoAChatLog::SetEnabled(_original);
        if (_originalMaxPending)
            CoAChatLog::SetMaxPending(*_originalMaxPending);
    }

    uint64 Dropped() const { return CoAChatLog::Dropped() - _droppedAtStart; }

private:
    bool _original;
    uint64 _droppedAtStart;
    std::optional<std::size_t> _originalMaxPending;
};

class BattlegroundKillXpConfig
{
public:
    BattlegroundKillXpConfig() : _original(sWorld->getBoolConfig(CONFIG_BG_XP_FOR_KILL))
    {
        sWorld->setBoolConfig(CONFIG_BG_XP_FOR_KILL, true);
    }

    BattlegroundKillXpConfig(BattlegroundKillXpConfig const&) = delete;
    BattlegroundKillXpConfig& operator=(BattlegroundKillXpConfig const&) = delete;

    ~BattlegroundKillXpConfig()
    {
        sWorld->setBoolConfig(CONFIG_BG_XP_FOR_KILL, _original);
    }

private:
    bool _original;
};

class HighRiskMaterialsGuaranteedConfig
{
public:
    HighRiskMaterialsGuaranteedConfig() : _original(HighRiskMaterials::ForceGuaranteedForTests())
    {
        HighRiskMaterials::SetForceGuaranteedForTests(true);
    }

    HighRiskMaterialsGuaranteedConfig(HighRiskMaterialsGuaranteedConfig const&) = delete;
    HighRiskMaterialsGuaranteedConfig& operator=(HighRiskMaterialsGuaranteedConfig const&) = delete;

    ~HighRiskMaterialsGuaranteedConfig()
    {
        HighRiskMaterials::SetForceGuaranteedForTests(_original);
    }

private:
    bool _original;
};

class FishingEventsConfig
{
public:
    explicit FishingEventsConfig(boost::property_tree::ptree const& config)
        : _original(CoAFishingEvents::SetSettingsOverride(CoAFishingEvents::Settings{
            config.get<bool>("enable", false), config.get<float>("chance", 0.0f),
            config.get<float>("contest_chance", 0.0f), config.get<uint32>("cooldown_seconds", 0),
            config.get<uint32>("pity_catches", 0) }))
    {
    }

    FishingEventsConfig(FishingEventsConfig const&) = delete;
    FishingEventsConfig& operator=(FishingEventsConfig const&) = delete;

    ~FishingEventsConfig()
    {
        CoAFishingEvents::SetSettingsOverride(_original);
    }

private:
    std::optional<CoAFishingEvents::Settings> _original;
};

class ToggleXpDisabledConfig
{
public:
    ToggleXpDisabledConfig() : _original(sWorld->getBoolConfig(CONFIG_TOGGLE_XP_ENABLED))
    {
        sWorld->setBoolConfig(CONFIG_TOGGLE_XP_ENABLED, false);
    }

    ToggleXpDisabledConfig(ToggleXpDisabledConfig const&) = delete;
    ToggleXpDisabledConfig& operator=(ToggleXpDisabledConfig const&) = delete;

    ~ToggleXpDisabledConfig()
    {
        sWorld->setBoolConfig(CONFIG_TOGGLE_XP_ENABLED, _original);
    }

private:
    bool _original;
};

class BattlegroundRankCatchUpConfig
{
public:
    explicit BattlegroundRankCatchUpConfig(boost::property_tree::ptree const& settings)
        : _original(AscensionBattlegroundCombat::SetRankCatchUpDirections(
              AscensionBattlegroundBracketsPolicy::RankCatchUpDirections{ settings.get<bool>("raise_below_top", false),
                  settings.get<bool>("lower_above_top", false) }))
    {
    }

    BattlegroundRankCatchUpConfig(BattlegroundRankCatchUpConfig const&) = delete;
    BattlegroundRankCatchUpConfig& operator=(BattlegroundRankCatchUpConfig const&) = delete;

    ~BattlegroundRankCatchUpConfig()
    {
        AscensionBattlegroundCombat::SetRankCatchUpDirections(_original);
    }

private:
    AscensionBattlegroundBracketsPolicy::RankCatchUpDirections _original;
};

class BattlegroundClassTuningLiftConfig
{
public:
    explicit BattlegroundClassTuningLiftConfig(bool enabled)
        : _original(AscensionBattlegroundCatchUp::SetClassTuningFollowsLiftLevel(enabled))
    {
    }

    BattlegroundClassTuningLiftConfig(BattlegroundClassTuningLiftConfig const&) = delete;
    BattlegroundClassTuningLiftConfig& operator=(BattlegroundClassTuningLiftConfig const&) = delete;

    ~BattlegroundClassTuningLiftConfig()
    {
        AscensionBattlegroundCatchUp::SetClassTuningFollowsLiftLevel(_original);
    }

private:
    bool _original;
};

class ClassTuningOverridesConfig
{
public:
    explicit ClassTuningOverridesConfig(boost::property_tree::ptree const& settings)
    {
        Require(!settings.empty() && settings.data().empty(), "class_tuning_overrides must be a non-empty object");
        std::vector<std::pair<std::string, std::string>> entries;
        for (auto const& [key, node] : settings)
        {
            Require(node.empty(), "class_tuning_overrides values must be strings");
            entries.emplace_back(key, node.get_value<std::string>());
        }

        std::string error;
        _original = AscensionClassTuningConfig::ApplyOverridesForTest(entries, error);
        Require(error.empty(), error);
        _active = true;
    }

    ClassTuningOverridesConfig(ClassTuningOverridesConfig const&) = delete;
    ClassTuningOverridesConfig& operator=(ClassTuningOverridesConfig const&) = delete;

    ~ClassTuningOverridesConfig()
    {
        if (_active)
            AscensionClassTuningConfig::RestoreOverridesForTest(std::move(_original));
    }

private:
    AscensionClassTuningConfig::TestSnapshot _original;
    bool _active = false;
};

class BattlegroundStatTermParityConfig
{
public:
    explicit BattlegroundStatTermParityConfig(bool enabled)
        : _original(AscensionBattlegroundCombat::SetStatTermParity(enabled))
    {
    }

    BattlegroundStatTermParityConfig(BattlegroundStatTermParityConfig const&) = delete;
    BattlegroundStatTermParityConfig& operator=(BattlegroundStatTermParityConfig const&) = delete;

    ~BattlegroundStatTermParityConfig()
    {
        AscensionBattlegroundCombat::SetStatTermParity(_original);
    }

private:
    bool _original;
};

class EconomyLogConfig
{
public:
    EconomyLogConfig() : _original(CoAEconomyLog::SetEnabled(true)) { }

    EconomyLogConfig(EconomyLogConfig const&) = delete;
    EconomyLogConfig& operator=(EconomyLogConfig const&) = delete;

    ~EconomyLogConfig()
    {
        CoAEconomyLog::SetEnabled(_original);
    }

private:
    bool _original;
};

class EconomyLogKeepDays
{
public:
    explicit EconomyLogKeepDays(uint32 original) : _original(original) { }

    EconomyLogKeepDays(EconomyLogKeepDays const&) = delete;
    EconomyLogKeepDays& operator=(EconomyLogKeepDays const&) = delete;

    ~EconomyLogKeepDays()
    {
        CoAEconomyLog::SetKeepDays(_original, uint32(GameTime::GetGameTime().count()));
    }

private:
    uint32 _original;
};

class QuestLogSizeConfig
{
public:
    explicit QuestLogSizeConfig(uint32 size) : _original(sWorld->getIntConfig(CONFIG_QUEST_LOG_SIZE))
    {
        sWorld->setIntConfig(CONFIG_QUEST_LOG_SIZE, size);
    }

    QuestLogSizeConfig(QuestLogSizeConfig const&) = delete;
    QuestLogSizeConfig& operator=(QuestLogSizeConfig const&) = delete;

    ~QuestLogSizeConfig()
    {
        sWorld->setIntConfig(CONFIG_QUEST_LOG_SIZE, _original);
    }

private:
    uint32 _original;
};

class LfgMailItemOnFullInventoryConfig
{
public:
    explicit LfgMailItemOnFullInventoryConfig(uint32 mode)
        : _original(sWorld->getIntConfig(CONFIG_LFG_MAIL_ITEM_ON_FULL_INVENTORY))
    {
        sWorld->setIntConfig(CONFIG_LFG_MAIL_ITEM_ON_FULL_INVENTORY, mode);
    }

    LfgMailItemOnFullInventoryConfig(LfgMailItemOnFullInventoryConfig const&) = delete;
    LfgMailItemOnFullInventoryConfig& operator=(LfgMailItemOnFullInventoryConfig const&) = delete;

    ~LfgMailItemOnFullInventoryConfig()
    {
        sWorld->setIntConfig(CONFIG_LFG_MAIL_ITEM_ON_FULL_INVENTORY, _original);
    }

private:
    uint32 _original;
};

uint32 StartupMaxPlayerLevel()
{
    static uint32 const level = sWorld->getIntConfig(CONFIG_MAX_PLAYER_LEVEL);
    return level;
}

class MaxPlayerLevelConfig
{
public:
    explicit MaxPlayerLevelConfig(uint32 level) : _original(sWorld->getIntConfig(CONFIG_MAX_PLAYER_LEVEL))
    {
        sWorld->setIntConfig(CONFIG_MAX_PLAYER_LEVEL, level);
    }

    MaxPlayerLevelConfig(MaxPlayerLevelConfig const&) = delete;
    MaxPlayerLevelConfig& operator=(MaxPlayerLevelConfig const&) = delete;

    ~MaxPlayerLevelConfig()
    {
        sWorld->setIntConfig(CONFIG_MAX_PLAYER_LEVEL, _original);
    }

private:
    uint32 _original;
};

struct CaseAccounts
{
    std::vector<std::string> accounts;
    std::vector<std::string> characters;
    bool namesReusable = false;
};

struct CaseOutcome
{
    std::string resultPath;
    Tree report;
    CaseAccounts accounts;
};

class ProcCounter
{
public:
    using Owner = std::tuple<uint32, uint32, ObjectGuid>;

    static Owner OwnerOf(ObjectGuid unit, uint32 map, uint32 instance)
    {
        return unit.IsPlayer() ? Owner{ 0, 0, unit } : Owner{ map, instance, unit };
    }

    static Owner OwnerOf(Unit const* unit)
    {
        return OwnerOf(unit->GetGUID(), unit->GetMapId(), unit->GetInstanceId());
    }

    static void Begin()
    {
        _counts.clear();
        _casts.clear();
        _directCasts.clear();
        _ownedEntryCasts.clear();
        _ownedEntryDirectCasts.clear();
        _enabled = true;
    }

    static void Record(Unit const* unit, uint32 spell)
    {
        if (_enabled)
            ++_counts[{ OwnerOf(unit), spell }];
    }

    static uint32 Count(Unit const* unit, uint32 spell)
    {
        auto itr = _counts.find({ OwnerOf(unit), spell });
        return itr == _counts.end() ? 0 : itr->second;
    }

    static void RecordCast(Unit const* unit, uint32 spell, bool triggered = false)
    {
        if (_enabled)
        {
            Owner const owner = OwnerOf(unit);
            ++_casts[{ owner, spell }];
            if (!triggered)
                ++_directCasts[{ owner, spell }];
            if (Creature const* creature = unit->ToCreature())
            {
                ObjectGuid creatureOwner = creature->GetOwnerGUID();
                if (creatureOwner.IsEmpty() && creature->IsSummon())
                    creatureOwner = creature->ToTempSummon()->GetSummonerGUID();
                if (creatureOwner.IsEmpty())
                    creatureOwner = creature->GetCreatorGUID();
                if (!creatureOwner.IsEmpty())
                {
                    ++_ownedEntryCasts[{ creatureOwner, creature->GetEntry(), spell }];
                    if (!triggered)
                        ++_ownedEntryDirectCasts[{ creatureOwner, creature->GetEntry(), spell }];
                }
            }
        }
    }

    static uint32 CastCount(Unit const* unit, uint32 spell)
    {
        auto itr = _casts.find({ OwnerOf(unit), spell });
        return itr == _casts.end() ? 0 : itr->second;
    }

    static uint32 TotalCastCount(Unit const* unit, uint32 spell, bool includeTriggered)
    {
        auto const& map = includeTriggered ? _casts : _directCasts;
        Owner const owner = OwnerOf(unit);
        if (spell)
        {
            auto itr = map.find({ owner, spell });
            return itr == map.end() ? 0 : itr->second;
        }
        uint32 total = 0;
        for (auto const& [key, count] : map)
            if (key.first == owner)
                total += count;
        return total;
    }

    static uint32 OwnedEntryCastCount(ObjectGuid owner, uint32 entry, uint32 spell, bool includeTriggered)
    {
        auto const& map = includeTriggered ? _ownedEntryCasts : _ownedEntryDirectCasts;
        if (spell)
        {
            auto itr = map.find({ owner, entry, spell });
            return itr == map.end() ? 0 : itr->second;
        }
        uint32 total = 0;
        for (auto const& [key, count] : map)
            if (std::get<0>(key) == owner && std::get<1>(key) == entry)
                total += count;
        return total;
    }

    static void Forget(std::set<Owner> const& owners)
    {
        auto const owned = [&owners](auto const& entry) { return owners.contains(entry.first.first); };
        std::erase_if(_counts, owned);
        std::erase_if(_casts, owned);
        std::erase_if(_directCasts, owned);
        std::set<ObjectGuid> ownerGuids;
        for (Owner const& owner : owners)
            ownerGuids.insert(std::get<ObjectGuid>(owner));
        auto const ownedEntry = [&ownerGuids](auto const& entry)
        {
            return ownerGuids.contains(std::get<0>(entry.first));
        };
        std::erase_if(_ownedEntryCasts, ownedEntry);
        std::erase_if(_ownedEntryDirectCasts, ownedEntry);
    }

private:
    static bool _enabled;
    static std::map<std::pair<Owner, uint32>, uint32> _counts;
    static std::map<std::pair<Owner, uint32>, uint32> _casts;
    static std::map<std::pair<Owner, uint32>, uint32> _directCasts;
    static std::map<std::tuple<ObjectGuid, uint32, uint32>, uint32> _ownedEntryCasts;
    static std::map<std::tuple<ObjectGuid, uint32, uint32>, uint32> _ownedEntryDirectCasts;
};

bool ProcCounter::_enabled = false;
std::map<std::pair<ProcCounter::Owner, uint32>, uint32> ProcCounter::_counts;
std::map<std::pair<ProcCounter::Owner, uint32>, uint32> ProcCounter::_casts;
std::map<std::pair<ProcCounter::Owner, uint32>, uint32> ProcCounter::_directCasts;
std::map<std::tuple<ObjectGuid, uint32, uint32>, uint32> ProcCounter::_ownedEntryCasts;
std::map<std::tuple<ObjectGuid, uint32, uint32>, uint32> ProcCounter::_ownedEntryDirectCasts;

class AuraApplyCounter
{
public:
    static void Begin()
    {
        _counts.clear();
        _enabled = true;
    }

    static void Record(ObjectGuid unit, uint32 spell)
    {
        if (_enabled)
            ++_counts[{ unit, spell }];
    }

    static uint32 Count(ObjectGuid unit, uint32 spell)
    {
        auto itr = _counts.find({ unit, spell });
        return itr == _counts.end() ? 0 : itr->second;
    }

    static void Forget(std::set<ObjectGuid> const& units)
    {
        std::erase_if(_counts, [&units](auto const& entry) { return units.contains(entry.first.first); });
    }

private:
    static bool _enabled;
    static std::map<std::pair<ObjectGuid, uint32>, uint32> _counts;
};

bool AuraApplyCounter::_enabled = false;
std::map<std::pair<ObjectGuid, uint32>, uint32> AuraApplyCounter::_counts;

class UnownedFixtureSummons
{
public:
    static void Begin(uint32 phase)
    {
        std::lock_guard lock(_mutex);
        _byPhase.try_emplace(phase);
    }

    static void TrackPhase(uint32 phase, uint32 newPhase)
    {
        if (newPhase <= PHASEMASK_NORMAL || newPhase == phase)
            return;
        std::lock_guard lock(_mutex);
        if (auto itr = _byPhase.find(phase); itr != _byPhase.end())
            itr->second.additionalPhases.insert(newPhase);
    }

    static void Record(Creature const* creature)
    {
        if (!creature || !creature->IsSummon() || !creature->GetSummonerGUID().IsEmpty())
            return;
        std::lock_guard lock(_mutex);
        uint32 const phase = creature->GetPhaseMask();
        if (auto itr = _byPhase.find(phase); itr != _byPhase.end())
        {
            itr->second.summons.insert(ProcCounter::OwnerOf(creature));
            return;
        }
        TrackedCase* owner = nullptr;
        for (auto& [casePhase, tracked] : _byPhase)
            if (tracked.additionalPhases.contains(phase))
            {
                if (owner)
                    return;
                owner = &tracked;
            }
        if (owner)
            owner->summons.insert(ProcCounter::OwnerOf(creature));
    }

    static std::set<ProcCounter::Owner> Take(uint32 phase)
    {
        std::lock_guard lock(_mutex);
        auto entry = _byPhase.extract(phase);
        return entry.empty() ? std::set<ProcCounter::Owner>{} : std::move(entry.mapped().summons);
    }

private:
    struct TrackedCase
    {
        std::set<uint32> additionalPhases;
        std::set<ProcCounter::Owner> summons;
    };

    static inline std::mutex _mutex;
    static inline std::map<uint32, TrackedCase> _byPhase;
};

class SummonCounter
{
public:
    static void Begin()
    {
        _counts.clear();
        _enabled = true;
    }

    static void Record(Creature const* creature)
    {
        if (!_enabled || !creature)
            return;
        ObjectGuid owner = creature->GetOwnerGUID();
        if (owner.IsEmpty() && creature->IsSummon())
            owner = creature->ToTempSummon()->GetSummonerGUID();
        if (owner.IsEmpty())
            owner = creature->GetCreatorGUID();
        if (!owner.IsEmpty())
            ++_counts[{ owner, creature->GetEntry() }];
    }

    static uint32 Count(ObjectGuid owner, uint32 entry)
    {
        auto itr = _counts.find({ owner, entry });
        return itr == _counts.end() ? 0 : itr->second;
    }

    static void Forget(std::set<ObjectGuid> const& units)
    {
        std::erase_if(_counts, [&units](auto const& entry) { return units.contains(entry.first.first); });
    }

private:
    static bool _enabled;
    static std::map<std::pair<ObjectGuid, uint32>, uint32> _counts;
};

bool SummonCounter::_enabled = false;
std::map<std::pair<ObjectGuid, uint32>, uint32> SummonCounter::_counts;

constexpr uint32 SpellModMutantOwnerAura = 100523;

class SpellModMutants
{
public:
    static void Own(Aura const* owner, std::unique_ptr<SpellModifier> modifier)
    {
        _owned[owner].push_back(std::move(modifier));
    }

    static void Release(Unit* unit, Aura const* owner)
    {
        auto const found = _owned.find(owner);
        Player* player = unit ? unit->ToPlayer() : nullptr;
        if (found == _owned.end() || !player)
            return;
        for (auto const& modifier : found->second)
            player->AddSpellMod(modifier.get(), false);
        _owned.erase(found);
    }

    static uint32 Count(Unit const* unit)
    {
        Aura const* owner = unit ? unit->GetAura(SpellModMutantOwnerAura) : nullptr;
        auto const found = owner ? _owned.find(owner) : _owned.end();
        return found == _owned.end() ? 0 : uint32(found->second.size());
    }

private:
    static std::map<Aura const*, std::vector<std::unique_ptr<SpellModifier>>> _owned;
};

std::map<Aura const*, std::vector<std::unique_ptr<SpellModifier>>> SpellModMutants::_owned;

constexpr float DefaultEncounterRadius = 100.0f;
constexpr float MaximumEncounterRadius = 200.0f;

uint64 GameNowMs()
{
    return uint64(std::chrono::duration_cast<Milliseconds>(GameTime::Now().time_since_epoch()).count());
}

class TimelineRecorder
{
public:
    static void Begin(Creature const* boss, uint64 nowMs)
    {
        _mapId = boss->GetMapId();
        _instanceId = boss->GetInstanceId();
        _phaseMask = boss->GetPhaseMask();
        _boss = boss->GetGUID();
        _timeline.Start(nowMs);
        _active = true;
    }

    static void End()
    {
        _active = false;
        _boss.Clear();
    }

    static bool Active()
    {
        return _active;
    }

    static ObjectGuid Boss()
    {
        return _boss;
    }

    static void Record(WorldObject const* subject, CoAGameplay::TimelineEvent event)
    {
        if (!_active || !subject || !subject->InSamePhase(_phaseMask)
            || !CoAGameplay::RecordsUnit(_mapId, _instanceId, subject->GetMapId(), subject->GetInstanceId()))
            return;
        event.atMs = GameNowMs();
        _timeline.Record(event);
    }

    static void Record(Map const* map, CoAGameplay::TimelineEvent event)
    {
        if (!_active || !map || !CoAGameplay::RecordsUnit(_mapId, _instanceId, map->GetId(), map->GetInstanceId()))
            return;
        event.atMs = GameNowMs();
        _timeline.Record(event);
    }

    static void Engage(Unit const* unit)
    {
        if (_active && unit->GetGUID() == _boss)
            _timeline.MarkEngaged(GameNowMs());
    }

    static CoAGameplay::Timeline const& Get()
    {
        return _timeline;
    }

private:
    static bool _active;
    static uint32 _mapId;
    static uint32 _instanceId;
    static uint32 _phaseMask;
    static ObjectGuid _boss;
    static CoAGameplay::Timeline _timeline;
};

bool TimelineRecorder::_active = false;
uint32 TimelineRecorder::_mapId = 0;
uint32 TimelineRecorder::_instanceId = 0;
uint32 TimelineRecorder::_phaseMask = 0;
ObjectGuid TimelineRecorder::_boss;
CoAGameplay::Timeline TimelineRecorder::_timeline;

using TimelineEventNames = std::array<std::pair<char const*, CoAGameplay::TimelineEventKind>, 9>;

TimelineEventNames const& TimelineEvents()
{
    using Kind = CoAGameplay::TimelineEventKind;
    static TimelineEventNames const names{{
        { "cast", Kind::Cast }, { "aura_applied", Kind::AuraApplied }, { "aura_removed", Kind::AuraRemoved },
        { "death", Kind::Death }, { "enter_combat", Kind::EnterCombat }, { "evade", Kind::Evade },
        { "spawn", Kind::Spawn }, { "boss_state", Kind::BossState }, { "aura_stack", Kind::AuraStack } }};
    return names;
}

CoAGameplay::TimelineEventKind TimelineEventKindNamed(std::string const& name)
{
    for (auto const& [candidate, kind] : TimelineEvents())
        if (name == candidate)
            return kind;
    throw std::runtime_error("Unknown timeline event: " + name);
}

char const* TimelineEventName(CoAGameplay::TimelineEventKind kind)
{
    for (auto const& [name, candidate] : TimelineEvents())
        if (kind == candidate)
            return name;
    return "unknown";
}

EncounterState EncounterStateNamed(std::string const& name)
{
    static std::array<std::pair<char const*, EncounterState>, 5> const states{{
        { "NOT_STARTED", NOT_STARTED }, { "IN_PROGRESS", IN_PROGRESS }, { "FAIL", FAIL }, { "DONE", DONE },
        { "SPECIAL", SPECIAL } }};
    for (auto const& [candidate, state] : states)
        if (name == candidate)
            return state;
    throw std::runtime_error("Unknown encounter state: " + name);
}

uint32 CreatureEntry(Unit const* unit)
{
    return unit && unit->IsCreature() ? unit->GetEntry() : 0;
}

double Median(std::vector<uint64> values)
{
    std::sort(values.begin(), values.end());
    std::size_t const middle = values.size() / 2;
    return values.size() % 2 ? double(values[middle]) : (double(values[middle - 1]) + double(values[middle])) / 2.0;
}

enum class ActorStage
{
    Account,
    Creating,
    Enumerating,
    Enumerated,
    LoggingIn,
    InWorld,
    Transfer,
    Ready
};

struct ClientCooldown
{
    uint64 endMs = 0;
    uint32 category = 0;
};

struct SpellCastEvent
{
    ObjectGuid caster;
    uint32 spell = 0;
    uint64 atMs = 0;
};

struct SpellDamageEvent
{
    ObjectGuid caster;
    ObjectGuid target;
    uint32 spell = 0;
    uint32 damage = 0;
    bool critical = false;
    bool blocked = false;
    bool resisted = false;
    bool periodic = false;
    int32 schoolMask = -1;
    uint32 casterEntry = 0;
    uint64 atMs = 0;
};

struct SpellLogEvent
{
    ObjectGuid caster;
    ObjectGuid target;
    uint32 spell = 0;
    uint32 damage = 0;
    uint32 absorb = 0;
    uint32 resist = 0;
    bool critical = false;
    bool periodic = false;
};

struct SpellHealEvent
{
    ObjectGuid caster;
    ObjectGuid target;
    uint32 spell = 0;
    uint32 heal = 0;
    uint32 overheal = 0;
    uint32 absorb = 0;
    bool critical = false;
    uint32 casterEntry = 0;
    uint64 atMs = 0;
};

struct SpellEnergizeEvent
{
    ObjectGuid caster;
    ObjectGuid target;
    uint32 spell = 0;
    uint32 power = 0;
    uint32 amount = 0;
    uint64 atMs = 0;
};

struct MeleeHitEvent
{
    uint8 hand = BASE_ATTACK;
    uint32 hitInfo = 0;
    uint32 damage = 0;
    uint64 atMs = 0;
};

struct IncomingBlockEvent
{
    uint32 blockedAmount = 0;
    uint32 damage = 0;
    uint8 victimState = 0;
};

struct MeleeOutcomes
{
    uint32 swings = 0;
    uint32 crits = 0;
    uint32 glancing = 0;
    uint32 plain = 0;
    uint32 blocked = 0;
    uint64 plainDamage = 0;
    uint64 critDamage = 0;
    uint64 damage = 0;
    uint32 attackerEntry = 0;
    uint32 avoided = 0;
};

struct Actor
{
    Tree definition;
    std::string account;
    uint32 accountFlags = 0;
    std::string name;
    std::map<std::string, uint32> whoClasses;
    std::map<uint32, uint32> learnedAlerts;
    std::map<uint32, uint32> buySucceeded;
    std::map<uint32, uint32> buyFailed;
    std::set<uint32> announced;
    std::map<uint32, uint32> notifyRows;
    std::map<uint32, uint32> notifiedAt;
    std::map<uint32, uint32> notifyIdMismatches;
    uint32 notifyRowTotal = 0;
    uint32 buysNotNotified = 0;
    uint32 packetOrdinal = 0;
    uint32 buysGranted = 0;
    uint32 buysUnannounced = 0;
    uint32 buysMisannounced = 0;
    uint32 supersededPackets = 0;
    std::map<uint32, uint32> supersededFor;
    std::set<uint32> clientSpells;
    std::map<uint32, uint32> clientSpellbookCopies;
    std::map<uint32, uint32> skillLineAbilityRows;
    std::map<uint32, uint32> skillLineAbilityRaceMasks;
    std::map<uint32, uint32> skillLineAbilityAt;
    std::map<uint32, uint32> learnedSpellAt;
    uint32 initialSpellsAt = 0;
    std::map<uint32, bool> clientNotable;
    std::map<uint32, uint32> loudSupersedes;
    std::map<uint32, bool> clientSpellHidden;
    std::map<uint32, std::array<std::string, 2>> clientSpellRows;
    std::map<uint32, uint32> chatLines;
    std::map<uint32, bool> clientQuiet;
    std::map<uint32, bool> clientNoPlace;
    std::map<uint32, std::vector<uint32>> entryRows;
    std::set<uint32> indexedEntries;
    uint32 clientEntryMaximum = 0;
    std::map<uint32, uint32> placingLearns;
    std::map<uint32, uint32> clientSpellRank;
    std::map<uint32, uint32> placingSupersedes;
    std::map<uint32, uint32> buttonKeepingRemovals;
    std::vector<std::pair<uint32, uint32>> announcements;
    uint32 lastBuyOrdinal = 0;
    uint32 lastBuyCues = 0;
    std::vector<uint32> lastBuyCueIds;
    uint32 buysSilent = 0;
    uint32 buysMulti = 0;
    uint32 trainerWindows = 0;
    uint32 trainerWindowRows = 0;
    std::map<uint32, uint8> trainerWindowState;
    std::map<uint32, uint32> trainerWindowAbility;
    uint32 vendorWindows = 0;
    uint32 vendorItems = 0;
    std::map<uint32, uint32> vendorPrice;
    std::map<uint32, uint32> vendorSlot;
    std::map<uint32, uint32> vendorExtendedCost;
    std::map<uint32, int32> vendorStock;
    uint32 vendorPriceSum = 0;
    uint32 whoResponses = 0;
    std::map<std::pair<uint64, uint8>, uint32> friendNotices;
    uint32 lootReceived = 0;
    std::array<uint32, 2> meleeAttacksByHand{};
    std::map<ObjectGuid, uint32> meleeAttacksTakenFrom;
    std::map<std::pair<ObjectGuid, uint8>, uint32> meleeVictimStatesTakenFrom;
    std::map<ObjectGuid, uint32> meleeMissesTakenFrom;
    std::vector<IncomingBlockEvent> meleeBlocksTaken;
    std::map<uint8, uint64> meleeLastTakenMsByVictimState;
    std::optional<uint64> meleeLastTakenMs;
    std::map<ObjectGuid, MeleeOutcomes> meleeOutcomesByAttacker;
    std::array<uint32, 2> meleeDamageByHand{};
    std::array<uint64, 2> meleeDamageTotalByHand{};
    std::array<uint32, 2> meleeMissesDealtByHand{};
    std::array<uint32, 2> meleeDodgesDealtByHand{};
    std::array<uint32, 2> meleeParriesDealtByHand{};
    std::vector<MeleeHitEvent> meleeHits;
    uint64 castPushbackMs = 0;
    std::vector<SpellCastEvent> spellCasts;
    std::map<uint32, ClientCooldown> clientCooldowns;
    std::map<uint32, uint32> clientCooldownClears;
    std::map<uint32, uint32> clientCooldownBlockedCasts;
    std::map<uint32, bool> clientReadyAtAttempt;
    std::vector<SpellDamageEvent> spellDamage;
    std::vector<SpellLogEvent> spellLogs;
    std::vector<SpellHealEvent> spellHeals;
    std::vector<SpellHealEvent> spellHealLogs;
    std::vector<SpellEnergizeEvent> spellEnergizes;
    Tree castFailures;
    std::map<uint32, uint8> castFailureReason;
    std::map<uint32, uint32> spellCooldownPacketMs;
    std::map<uint32, uint32> spellCooldownModifyPackets;
    uint32 itemLootReleases = 0;
    std::map<uint32, std::array<int32, MAX_SPELL_EFFECTS>> sentAuraAmounts;
    std::map<uint64, std::map<uint8, std::pair<uint32, uint8>>> seenAuras;
    std::map<uint64, std::map<uint8, uint32>> seenGroupAuras;
    uint32 bankShows = 0;
    uint32 systemMessages = 0;
    uint32 monsterChats = 0;
    std::vector<std::string> systemMessageTexts;
    std::vector<std::pair<ObjectGuid, std::string>> whispers;
    uint32 notifications = 0;
    std::vector<std::string> notificationTexts;
    std::vector<std::string> areaMessageTexts;
    uint32 challengeStartResponses = 0;
    uint32 challengeStartLastCode = 0;
    std::map<uint64, std::map<uint16, uint32>> unitValues;
    std::map<uint16, uint32> questLogSentAtExtendedState;
    std::map<uint32, uint32> creatureQueryRank;
    std::map<uint32, std::vector<uint32>> creatureQueryQuestItems;
    std::map<uint32, uint32> clientCastTimeMs;
    std::map<uint32, uint32> clientAttributes;
    std::map<uint32, uint32> clientSpellTargets;
    std::map<uint32, int32> spellStartUnitTarget;
    std::map<uint32, int64> spellStartMechanicImmunity;
    std::map<uint32, uint32> questQueryFlags;
    std::map<uint32, uint32> questQueryFirstChoiceItem;
    std::map<uint32, std::string> questQueryResponse;
    std::map<uint32, uint32> questOfferXP;
    uint32 lastQuestWindow = 0;
    uint32 lastStableResult = 0;
    uint32 lfgProposalId = 0;
    std::map<uint16, uint32> extensionPackets;
    std::unordered_map<uint32, uint32> worldStates;
    std::map<uint32, uint32> addonFieldUpdates;
    std::map<std::pair<uint64, uint32>, uint32> latestAddonFields;
    std::map<uint16, std::vector<std::string>> extensionPayloads;
    std::map<std::pair<uint16, uint32>, std::string> selectedPacketRows;
    std::map<std::pair<uint16, uint32>, uint32> selectedPacketRowCounts;
    std::string observerError;
    std::unique_ptr<WorldSession> session;
    uint32 accountId = 0;
    ObjectGuid guid;
    ActorStage stage = ActorStage::Account;
    std::vector<std::pair<ActorStage, Clock::time_point>> reached;
    bool generatedName = false;
    char legacyName = 0;
    std::optional<uint8> charCreateResult;
    uint32 nameRetries = 0;
    CoAGameplay::RaidRole raidRole = CoAGameplay::RaidRole::None;
    std::vector<uint32> rotation;
    uint32 healSpell = 0;
    uint32 tauntSpell = 0;
    bool rotationAssist = false;
};

char const* StageName(ActorStage stage)
{
    switch (stage)
    {
        case ActorStage::Account: return "account";
        case ActorStage::Creating: return "creating";
        case ActorStage::Enumerating: return "enumerating";
        case ActorStage::Enumerated: return "enumerated";
        case ActorStage::LoggingIn: return "logging_in";
        case ActorStage::InWorld: return "in_world";
        case ActorStage::Transfer: return "transfer";
        case ActorStage::Ready: return "ready";
    }
    return "unknown";
}

void Reach(Actor& actor, ActorStage stage)
{
    actor.stage = stage;
    actor.reached.emplace_back(stage, Clock::now());
}

struct Target
{
    uint32 map;
    uint32 instance;
    ObjectGuid guid;
    bool bound = false;
};

uint32 ResolveLiveEntry(Player* player, ObjectGuid const& guid)
{
    if (!guid)
        return 0;
    if (player)
        if (Unit* unit = ObjectAccessor::GetUnit(*player, guid))
            return unit->GetEntry();
    return guid.GetEntry();
}

bool ClientCooldownReady(Actor const& actor, uint32 spell, uint64 now)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spell);
    uint32 const category = info ? info->GetCategory() : 0;
    for (auto const& [id, cooldown] : actor.clientCooldowns)
        if (cooldown.endMs > now && (id == spell || (category && cooldown.category == category)))
            return false;
    return true;
}

void ObserveSpellStartTarget(Actor& actor, WorldPacket const& packet)
{
    WorldPacket start(packet);
    ObjectGuid itemOrCaster;
    ObjectGuid caster;
    uint32 spell;
    uint32 targetMask;
    start >> itemOrCaster.ReadAsPacked() >> caster.ReadAsPacked();
    start.read_skip<uint8>();
    start >> spell;
    uint32 castFlags;
    start >> castFlags;
    actor.spellStartMechanicImmunity[spell] = -1;
    if ((castFlags & CAST_FLAG_IMMUNITY) && !(castFlags & CAST_FLAG_UNKNOWN_23) && packet.size() >= 8)
        actor.spellStartMechanicImmunity[spell] = packet.read<uint32>(packet.size() - 4);
    start.read_skip<int32>();
    start >> targetMask;
    ObjectGuid target;
    if (targetMask & TARGET_FLAG_UNIT)
        start >> target.ReadAsPacked();
    actor.spellStartUnitTarget[spell] = target ? 1 : 0;
}

void ObserveSpellCasts(Actor& actor, WorldPacket const& packet)
{
    if (packet.GetOpcode() == SMSG_SPELL_START)
    {
        ObserveSpellStartTarget(actor, packet);
        return;
    }
    if (packet.GetOpcode() != SMSG_SPELL_GO)
        return;
    WorldPacket response(packet);
    ObjectGuid itemOrCaster;
    SpellCastEvent event;
    response >> itemOrCaster.ReadAsPacked() >> event.caster.ReadAsPacked();
    response.read_skip<uint8>();
    response >> event.spell;
    event.atMs = GameNowMs();
    actor.spellCasts.push_back(event);
    if (event.caster != actor.guid)
        return;
    SpellInfo const* info = sSpellMgr->GetSpellInfo(event.spell);
    if (!info)
        return;
    auto const attempt = actor.clientReadyAtAttempt.find(event.spell);
    bool const ready = attempt != actor.clientReadyAtAttempt.end() ? attempt->second :
        ClientCooldownReady(actor, event.spell, event.atMs);
    if (attempt != actor.clientReadyAtAttempt.end())
        actor.clientReadyAtAttempt.erase(attempt);
    if (!ready)
        ++actor.clientCooldownBlockedCasts[event.spell];
    if (uint32 duration = std::max(info->RecoveryTime, info->CategoryRecoveryTime))
        actor.clientCooldowns[event.spell] = { event.atMs + duration, info->GetCategory() };
}

void ObserveSpellDamage(Actor& actor, WorldPacket const& packet, Player* player)
{
    if (packet.GetOpcode() != SMSG_SPELLNONMELEEDAMAGELOG && packet.GetOpcode() != SMSG_PERIODICAURALOG)
        return;

    WorldPacket response(packet);
    SpellDamageEvent event;
    response >> event.target.ReadAsPacked() >> event.caster.ReadAsPacked() >> event.spell;
    if (packet.GetOpcode() == SMSG_SPELLNONMELEEDAMAGELOG)
    {
        response >> event.damage;
        response.read_skip<uint32>();
        uint8 schoolMask;
        response >> schoolMask;
        event.schoolMask = schoolMask;
        uint32 absorb;
        uint32 resist;
        response >> absorb >> resist;
        response.read_skip<uint8>();
        response.read_skip<uint8>();
        uint32 blocked;
        uint32 hitInfo;
        response >> blocked >> hitInfo;
        event.critical = (hitInfo & SPELL_HIT_TYPE_CRIT) != 0;
        event.blocked = blocked != 0;
        event.resisted = resist != 0;
        actor.spellLogs.push_back(
            {event.caster, event.target, event.spell, event.damage, absorb, resist, event.critical, false});
    }
    else
    {
        uint32 count, aura;
        response >> count >> aura;
        Require(count == 1, "Expected one native periodic aura event");
        if (aura != SPELL_AURA_PERIODIC_DAMAGE && aura != SPELL_AURA_PERIODIC_DAMAGE_PERCENT)
            return;
        response >> event.damage;
        response.read_skip<uint32>();
        response.read_skip<uint32>();
        uint32 absorb;
        uint32 resist;
        response >> absorb >> resist;
        uint8 critical;
        response >> critical;
        event.critical = critical != 0;
        event.periodic = true;
        actor.spellLogs.push_back(
            {event.caster, event.target, event.spell, event.damage, absorb, resist, event.critical, true});
    }
    if (event.damage)
    {
        event.casterEntry = ResolveLiveEntry(player, event.caster);
        event.atMs = GameNowMs();
        actor.spellDamage.push_back(event);
    }
}

void ObserveSpellHealing(Actor& actor, WorldPacket const& packet, Player* player)
{
    if (packet.GetOpcode() != SMSG_SPELLHEALLOG && packet.GetOpcode() != SMSG_PERIODICAURALOG)
        return;

    WorldPacket response(packet);
    SpellHealEvent event;
    response >> event.target.ReadAsPacked() >> event.caster.ReadAsPacked() >> event.spell;
    if (packet.GetOpcode() == SMSG_PERIODICAURALOG)
    {
        uint32 count, aura;
        response >> count >> aura;
        Require(count == 1, "Expected one native periodic aura event");
        if (aura != SPELL_AURA_PERIODIC_HEAL && aura != SPELL_AURA_OBS_MOD_HEALTH)
            return;
    }
    response >> event.heal >> event.overheal >> event.absorb;
    uint8 critical;
    response >> critical;
    event.critical = critical != 0;
    Require(event.overheal <= event.heal, "Native overhealing exceeds healing");
    if (event.heal || event.absorb)
    {
        event.casterEntry = ResolveLiveEntry(player, event.caster);
        event.atMs = GameNowMs();
        actor.spellHealLogs.push_back(event);
    }
    if (event.heal)
        actor.spellHeals.push_back(event);
}

void ObserveSpellEnergize(Actor& actor, WorldPacket const& packet)
{
    if (packet.GetOpcode() != SMSG_SPELLENERGIZELOG && packet.GetOpcode() != SMSG_PERIODICAURALOG)
        return;
    WorldPacket response(packet);
    SpellEnergizeEvent event;
    response >> event.target.ReadAsPacked() >> event.caster.ReadAsPacked() >> event.spell;
    if (packet.GetOpcode() == SMSG_PERIODICAURALOG)
    {
        uint32 count, aura;
        response >> count >> aura;
        Require(count == 1, "Expected one native periodic aura event");
        if (aura != SPELL_AURA_OBS_MOD_POWER && aura != SPELL_AURA_PERIODIC_ENERGIZE)
            return;
    }
    response >> event.power >> event.amount;
    Require(event.power < MAX_POWERS, "Invalid native energize power");
    event.atMs = GameNowMs();
    actor.spellEnergizes.push_back(event);
}

void ObserveUnitValues(Actor& actor, WorldPacket const& packet)
{
    if (packet.GetOpcode() != SMSG_UPDATE_OBJECT)
        return;
    WorldPacket response(packet);
    uint32 count;
    response >> count;
    for (uint32 block = 0; block < count; ++block)
    {
        uint8 type;
        response >> type;
        if (type == UPDATETYPE_OUT_OF_RANGE_OBJECTS)
        {
            uint32 removed;
            response >> removed;
            for (uint32 index = 0; index < removed; ++index)
            {
                ObjectGuid guid;
                response >> guid.ReadAsPacked();
                actor.unitValues.erase(guid.GetRawValue());
            }
            continue;
        }
        if (type != UPDATETYPE_VALUES)
            return;
        ObjectGuid guid;
        uint8 blocks;
        response >> guid.ReadAsPacked() >> blocks;
        std::vector<uint32> masks(blocks);
        for (uint32& mask : masks)
            response >> mask;
        for (uint16 index = 0; index < uint16(blocks) * 32; ++index)
            if (masks[index / 32] & (1u << (index % 32)))
            {
                uint32 value;
                response >> value;
                actor.unitValues[guid.GetRawValue()][index] = value;
            }
    }
}

double QuestPoiCount(Actor const& actor, uint32 questId)
{
    auto const found = actor.extensionPayloads.find(SMSG_QUEST_POI_QUERY_RESPONSE);
    if (found == actor.extensionPayloads.end() || found->second.empty())
        return -1.0;

    std::string const& payload = found->second.back();
    std::size_t offset = 0;
    auto const read = [&payload, &offset](uint32& value)
    {
        if (payload.size() - offset < sizeof(uint32))
            return false;
        value = 0;
        for (std::size_t byte = 0; byte < sizeof(uint32); ++byte)
            value |= uint32(uint8(payload[offset + byte])) << (byte * 8);
        offset += sizeof(uint32);
        return true;
    };

    constexpr uint32 PoiHeaderFields = 7;
    uint32 quests = 0;
    if (!read(quests))
        return -1.0;
    for (uint32 quest = 0; quest < quests; ++quest)
    {
        uint32 id = 0, pois = 0;
        if (!read(id) || !read(pois))
            return -1.0;
        if (id == questId)
            return double(pois);
        for (uint32 poi = 0; poi < pois; ++poi)
        {
            uint32 field = 0, points = 0;
            for (uint32 header = 0; header < PoiHeaderFields; ++header)
                if (!read(field))
                    return -1.0;
            if (!read(points))
                return -1.0;
            for (uint32 coordinate = 0; coordinate < points * 2; ++coordinate)
                if (!read(field))
                    return -1.0;
        }
    }
    return -1.0;
}

void ObserveWorldStates(Actor& actor, WorldPacket const& packet)
{
    constexpr std::size_t StatePairSize = 2 * sizeof(uint32);
    if (packet.GetOpcode() == SMSG_UPDATE_WORLD_STATE && packet.size() >= StatePairSize)
    {
        actor.worldStates[packet.read<uint32>(0)] = packet.read<uint32>(sizeof(uint32));
        return;
    }

    constexpr std::size_t InitHeaderSize = 3 * sizeof(uint32) + sizeof(uint16);
    if (packet.GetOpcode() != SMSG_INIT_WORLD_STATES || packet.size() < InitHeaderSize)
        return;

    actor.worldStates.clear();
    std::size_t const count = packet.read<uint16>(3 * sizeof(uint32));
    for (std::size_t index = 0, offset = InitHeaderSize; index < count && offset + StatePairSize <= packet.size();
        ++index, offset += StatePairSize)
        actor.worldStates[packet.read<uint32>(offset)] = packet.read<uint32>(offset + sizeof(uint32));
}

void ObserveExtensionPacket(Actor& actor, WorldPacket const& packet)
{
    if (packet.size() >= sizeof(uint32))
    {
        auto selected = actor.selectedPacketRows.find({ packet.GetOpcode(), packet.read<uint32>(0) });
        if (selected != actor.selectedPacketRows.end())
        {
            selected->second.assign(reinterpret_cast<char const*>(packet.contents()), packet.size());
            ++actor.selectedPacketRowCounts[selected->first];
        }
    }
    constexpr uint16 FirstExtensionOpcode = 0x520;
    constexpr std::size_t MaxPayloadsPerOpcode = 256;
    if (packet.GetOpcode() < FirstExtensionOpcode && packet.GetOpcode() != SMSG_MOVE_SET_CAN_FLY &&
        packet.GetOpcode() != SMSG_MOVE_UNSET_CAN_FLY && packet.GetOpcode() != SMSG_CONVERT_RUNE &&
        packet.GetOpcode() != SMSG_ADD_RUNE_POWER && packet.GetOpcode() != SMSG_LEARNED_SPELL &&
        packet.GetOpcode() != SMSG_SUPERCEDED_SPELL && packet.GetOpcode() != SMSG_REMOVED_SPELL &&
        packet.GetOpcode() != SMSG_ITEM_QUERY_SINGLE_RESPONSE && packet.GetOpcode() != SMSG_MOVE_KNOCK_BACK &&
        packet.GetOpcode() != SMSG_DUEL_REQUESTED && packet.GetOpcode() != SMSG_DUEL_COUNTDOWN &&
        packet.GetOpcode() != SMSG_DUEL_COMPLETE && packet.GetOpcode() != SMSG_FRIEND_STATUS &&
        packet.GetOpcode() != SMSG_SEND_MAIL_RESULT && packet.GetOpcode() != SMSG_GOSSIP_MESSAGE &&
        packet.GetOpcode() != SMSG_BINDPOINTUPDATE &&         packet.GetOpcode() != SMSG_PET_SPELLS &&
        packet.GetOpcode() != SMSG_TALENTS_INFO &&
        packet.GetOpcode() != SMSG_RESURRECT_REQUEST &&
        packet.GetOpcode() != SMSG_CORPSE_RECLAIM_DELAY &&
        packet.GetOpcode() != SMSG_TRADE_STATUS &&
        packet.GetOpcode() != SMSG_TOTEM_CREATED &&
        packet.GetOpcode() != SMSG_MIRRORIMAGE_DATA && packet.GetOpcode() != SMSG_TRIGGER_MOVIE &&
        packet.GetOpcode() != SMSG_ATTACKSTOP && packet.GetOpcode() != SMSG_GOSSIP_COMPLETE &&
        packet.GetOpcode() != SMSG_SPELLDAMAGESHIELD && packet.GetOpcode() != SMSG_PLAY_SPELL_VISUAL &&
        packet.GetOpcode() != SMSG_MOVE_FEATHER_FALL && packet.GetOpcode() != SMSG_MOVE_NORMAL_FALL &&
        packet.GetOpcode() != SMSG_MOVE_SET_HOVER && packet.GetOpcode() != SMSG_MOVE_UNSET_HOVER &&
        packet.GetOpcode() != SMSG_START_MIRROR_TIMER && packet.GetOpcode() != SMSG_FORCE_MOVE_ROOT &&
        packet.GetOpcode() != SMSG_INVENTORY_CHANGE_FAILURE && packet.GetOpcode() != SMSG_QUEST_POI_QUERY_RESPONSE &&
        packet.GetOpcode() != SMSG_AUCTION_LIST_RESULT && packet.GetOpcode() != SMSG_SPELLLOGEXECUTE &&
        packet.GetOpcode() != SMSG_LOOT_START_ROLL && packet.GetOpcode() != SMSG_LOOT_ROLL &&
        packet.GetOpcode() != SMSG_GUILD_BANK_LIST && packet.GetOpcode() != SMSG_TAXINODE_STATUS &&
        packet.GetOpcode() != SMSG_LFG_PLAYER_REWARD && packet.GetOpcode() != SMSG_SEND_UNLEARN_SPELLS &&
        packet.GetOpcode() != SMSG_STANDSTATE_UPDATE && packet.GetOpcode() != SMSG_CROSSED_INEBRIATION_THRESHOLD)
        return;

    ++actor.extensionPackets[packet.GetOpcode()];
    if (packet.GetOpcode() == AscensionQuestLog::UpdateObjectAddonOpcode && packet.size() == 16)
    {
        uint64 const guid = packet.read<uint64>(0);
        uint32 const field = packet.read<uint32>(8);
        ++actor.addonFieldUpdates[field];
        actor.latestAddonFields[{ guid, field }] = packet.read<uint32>(12);
    }
    std::vector<std::string>& payloads = actor.extensionPayloads[packet.GetOpcode()];
    if (payloads.size() < MaxPayloadsPerOpcode)
        payloads.emplace_back(packet.empty() ? std::string()
            : std::string(reinterpret_cast<char const*>(packet.contents()), packet.size()));
}

uint32 NativeAdvancementMaximum()
{
    static uint32 const maximum = []
    {
        uint32 highest = 0;
        ClientDBC table;
        if (table.Load(sWorld->GetDataPath() + "dbc/CharacterAdvancement.dbc", 1))
            for (uint32 index = 0; index < table.GetRecordCount(); ++index)
                highest = std::max(highest, table.GetRecord(index).GetUInt32(0));
        return highest;
    }();
    return maximum;
}

std::unordered_map<uint32, uint32> const& NativeCustomAttributes()
{
    static std::unordered_map<uint32, uint32> const attributes = []
    {
        std::unordered_map<uint32, uint32> fourthDwords;
        ClientDBC table;
        if (table.Load(sWorld->GetDataPath() + "dbc/SpellCustomAttr.dbc", 11))
            for (uint32 index = 0; index < table.GetRecordCount(); ++index)
            {
                ClientDBC::Record const row = table.GetRecord(index);
                fourthDwords[row.GetUInt32(1)] = row.GetUInt32(5);
            }
        return fourthDwords;
    }();
    return attributes;
}

struct NativeNotableTable
{
    bool loaded = false;
    std::unordered_map<uint32, uint32> attributes;
};

NativeNotableTable const& NativeNotableAttributes()
{
    static NativeNotableTable const state = []
    {
        NativeNotableTable result;
        ClientDBC table;
        if (!table.Load(sWorld->GetDataPath() + "dbc/SpellCustomAttr.dbc", 11))
            return result;
        result.loaded = true;
        for (uint32 index = 0; index < table.GetRecordCount(); ++index)
        {
            ClientDBC::Record const row = table.GetRecord(index);
            result.attributes[row.GetUInt32(1)] = row.GetUInt32(4);
        }
        return result;
    }();
    return state;
}

bool IsClientNotable(Actor const& actor, uint32 spell)
{
    if (auto const found = actor.clientNotable.find(spell); found != actor.clientNotable.end())
        return found->second;
    NativeNotableTable const& table = NativeNotableAttributes();
    Require(table.loaded, "SpellCustomAttr.dbc could not be loaded for native notable check");
    auto const native = table.attributes.find(spell);
    return native != table.attributes.end() && (native->second & 0x400) != 0;
}

std::unordered_map<uint32, uint32> const& NativeCustomAttrRowIds()
{
    static std::unordered_map<uint32, uint32> const rowIds = []
    {
        std::unordered_map<uint32, uint32> ids;
        ClientDBC table;
        if (table.Load(sWorld->GetDataPath() + "dbc/SpellCustomAttr.dbc", 11))
            for (uint32 index = 0; index < table.GetRecordCount(); ++index)
            {
                ClientDBC::Record const row = table.GetRecord(index);
                ids[row.GetUInt32(1)] = row.GetUInt32(0);
            }
        return ids;
    }();
    return rowIds;
}

void ObservePacket(Actor& actor, WorldPacket const& packet)
{
    ObserveWorldStates(actor, packet);
    ObserveExtensionPacket(actor, packet);
    if (packet.GetOpcode() == QuestLogExtended::StateOpcode)
    {
        actor.questLogSentAtExtendedState.clear();
        auto const self = actor.unitValues.find(actor.guid.GetRawValue());
        if (self != actor.unitValues.end())
            for (uint16 slot = 0; slot < NATIVE_QUEST_LOG_SIZE; ++slot)
            {
                auto const value = self->second.find(PLAYER_QUEST_LOG_1_1 + slot * MAX_QUEST_OFFSET + QUEST_ID_OFFSET);
                if (value != self->second.end())
                    actor.questLogSentAtExtendedState[slot] = value->second;
            }
    }
    if (packet.GetOpcode() == SMSG_FRIEND_STATUS && packet.size() >= sizeof(uint8) + sizeof(uint64))
        ++actor.friendNotices[{ packet.read<uint64>(sizeof(uint8)), packet.read<uint8>(0) }];
    if (packet.GetOpcode() == SMSG_CHAR_CREATE && packet.size() == sizeof(uint8))
        actor.charCreateResult = packet.read<uint8>(0);
    if (packet.GetOpcode() == SMSG_STABLE_RESULT && packet.size() == sizeof(uint8))
        actor.lastStableResult = packet.read<uint8>(0);
    constexpr std::size_t LfgProposalIdOffset = sizeof(uint32) + sizeof(uint8);
    if (packet.GetOpcode() == SMSG_LFG_PROPOSAL_UPDATE && packet.size() >= LfgProposalIdOffset + sizeof(uint32))
        actor.lfgProposalId = packet.read<uint32>(LfgProposalIdOffset);
    Player* observer = actor.session ? actor.session->GetPlayer() : nullptr;
    ObserveSpellCasts(actor, packet);
    if (packet.GetOpcode() == SMSG_CLEAR_COOLDOWN && packet.size() >= sizeof(uint32))
    {
        uint32 const spell = packet.read<uint32>(0);
        auto const cooling = actor.clientCooldowns.find(spell);
        if (cooling != actor.clientCooldowns.end() && cooling->second.endMs > GameNowMs())
            ++actor.clientCooldownClears[spell];
        actor.clientCooldowns.erase(spell);
    }
    ObserveSpellDamage(actor, packet, observer);
    ObserveSpellHealing(actor, packet, observer);
    ObserveSpellEnergize(actor, packet);
    if (packet.GetOpcode() == SMSG_SPELL_DELAYED)
    {
        WorldPacket response(packet);
        ObjectGuid caster;
        uint32 delay;
        response >> caster.ReadAsPacked() >> delay;
        if (caster == actor.guid)
            actor.castPushbackMs += delay;
    }
    if (packet.GetOpcode() == SMSG_CAST_FAILED || packet.GetOpcode() == SMSG_PET_CAST_FAILED)
    {
        WorldPacket response(packet);
        uint8 count, reason;
        uint32 spell;
        response >> count >> spell >> reason;
        Tree failure;
        failure.put("cast_count", uint32(count));
        failure.put("spell", spell);
        failure.put("reason", uint32(reason));
        actor.castFailures.push_back({"", failure});
        actor.castFailureReason[spell] = reason;
    }
    if (packet.GetOpcode() == SMSG_SPELL_COOLDOWN && packet.size() >= 8 + 1 + 4 + 4)
    {
        WorldPacket response(packet);
        ObjectGuid unit;
        uint8 flags;
        response >> unit >> flags;
        while (response.rpos() < response.size())
        {
            uint32 spell, cooldown;
            response >> spell >> cooldown;
            if (unit == actor.guid)
                actor.spellCooldownPacketMs[spell] = cooldown;
        }
    }
    if (packet.GetOpcode() == SMSG_MODIFY_COOLDOWN && packet.size() >= 4 + 8 + 4)
    {
        WorldPacket response(packet);
        uint32 spell;
        ObjectGuid unit;
        response >> spell >> unit;
        if (unit == actor.guid)
            ++actor.spellCooldownModifyPackets[spell];
    }

    if (packet.GetOpcode() == SMSG_LOOT_RELEASE_RESPONSE && packet.size() >= sizeof(uint64))
    {
        ObjectGuid released;
        WorldPacket response(packet);
        response >> released;
        if (released.IsItem())
            ++actor.itemLootReleases;
    }

    if (packet.GetOpcode() == SMSG_AURA_UPDATE || packet.GetOpcode() == SMSG_AURA_UPDATE_ALL)
    {
        WorldPacket update(packet);
        uint64 unit = 0;
        update.readPackGUID(unit);
        auto& seen = actor.seenAuras[unit];
        if (packet.GetOpcode() == SMSG_AURA_UPDATE_ALL)
            seen.clear();
        while (update.rpos() < update.size())
        {
            uint8 const slot = update.read<uint8>();
            uint32 const spell = update.read<uint32>();
            if (!spell)
            {
                seen.erase(slot);
                continue;
            }
            uint8 const flags = update.read<uint8>();
            update.read_skip<uint8>();
            uint8 const count = update.read<uint8>();
            if (!(flags & AFLAG_CASTER))
            {
                uint64 caster = 0;
                update.readPackGUID(caster);
            }
            if (flags & AFLAG_DURATION)
                update.read_skip(2 * sizeof(uint32));
            seen[slot] = { spell, count };
        }
    }
    if (packet.GetOpcode() == SMSG_PARTY_MEMBER_STATS || packet.GetOpcode() == SMSG_PARTY_MEMBER_STATS_FULL)
    {
        WorldPacket stats(packet);
        bool const full = packet.GetOpcode() == SMSG_PARTY_MEMBER_STATS_FULL;
        if (full)
            stats.read_skip<uint8>();
        uint64 member = 0;
        stats.readPackGUID(member);
        uint32 const mask = stats.read<uint32>();
        static constexpr std::array<std::pair<uint32, uint8>, 9> LEADING_FIELDS = {{
            { GROUP_UPDATE_FLAG_STATUS, 2 }, { GROUP_UPDATE_FLAG_CUR_HP, 4 }, { GROUP_UPDATE_FLAG_MAX_HP, 4 },
            { GROUP_UPDATE_FLAG_POWER_TYPE, 1 }, { GROUP_UPDATE_FLAG_CUR_POWER, 2 },
            { GROUP_UPDATE_FLAG_MAX_POWER, 2 }, { GROUP_UPDATE_FLAG_LEVEL, 2 }, { GROUP_UPDATE_FLAG_ZONE, 2 },
            { GROUP_UPDATE_FLAG_POSITION, 4 } }};
        for (auto const& [flag, size] : LEADING_FIELDS)
            if (mask & flag)
                stats.read_skip(size);
        if (mask & GROUP_UPDATE_FLAG_AURAS)
        {
            auto& seen = actor.seenGroupAuras[member];
            if (full)
                seen.clear();
            uint64 const listed = stats.read<uint64>();
            for (uint8 slot = 0; slot < MAX_AURAS_GROUP_UPDATE; ++slot)
            {
                if (!(listed & (uint64(1) << slot)))
                    continue;
                uint32 const spell = stats.read<uint32>();
                stats.read_skip<uint8>();
                if (spell)
                    seen[slot] = spell;
                else
                    seen.erase(slot);
            }
        }
    }

    constexpr uint16 AscensionAuraAmountOpcode = 0x0673;
    if (packet.GetOpcode() == AscensionAuraAmountOpcode)
    {
        WorldPacket response(packet);
        ObjectGuid unit, caster;
        int32 slot;
        uint32 spell;
        response >> unit >> slot >> caster >> spell;
        if (unit == actor.guid && slot >= 0)
        {
            std::array<int32, MAX_SPELL_EFFECTS> amounts{};
            for (int32& amount : amounts)
                response >> amount;
            actor.sentAuraAmounts[spell] = amounts;
        }
    }

    if (packet.GetOpcode() == SMSG_MESSAGECHAT)
    {
        ++actor.systemMessages;
        WorldPacket chat(packet);
        uint8 chatType = 0;
        chat >> chatType;
        if (chatType == CHAT_MSG_MONSTER_SAY || chatType == CHAT_MSG_MONSTER_YELL || chatType == CHAT_MSG_MONSTER_EMOTE
            || chatType == CHAT_MSG_RAID_BOSS_EMOTE)
            ++actor.monsterChats;
        if (chatType == CHAT_MSG_SYSTEM || chatType == CHAT_MSG_WHISPER)
        {
            int32 language;
            uint32 flags;
            uint32 length;
            ObjectGuid sender, receiver;
            chat >> language >> sender >> flags >> receiver >> length;
            std::string text;
            if (length > 1)
            {
                text.resize(length - 1);
                chat.read(reinterpret_cast<uint8*>(text.data()), text.size());
            }
            if (chatType == CHAT_MSG_SYSTEM)
                actor.systemMessageTexts.push_back(text);
            else
                actor.whispers.emplace_back(sender, text);
        }
    }
    if (packet.GetOpcode() == SMSG_NOTIFICATION)
    {
        ++actor.notifications;
        WorldPacket notice(packet);
        std::string text;
        notice >> text;
        actor.notificationTexts.push_back(text);
    }
    if (packet.GetOpcode() == SMSG_AREA_TRIGGER_MESSAGE)
    {
        WorldPacket notice(packet);
        uint32 length = 0;
        notice >> length;
        std::string text;
        notice >> text;
        actor.areaMessageTexts.push_back(text);
    }
    if (packet.GetOpcode() == SMSG_COA_CHALLENGE_START_RESPONSE)
    {
        ++actor.challengeStartResponses;
        WorldPacket response(packet);
        uint32 challengeId = 0, level = 0, code = 0;
        response >> challengeId >> level >> code;
        actor.challengeStartLastCode = code;
    }
    if (packet.GetOpcode() == SMSG_SHOW_BANK)
        ++actor.bankShows;
    if (packet.GetOpcode() == SMSG_QUEST_QUERY_RESPONSE && packet.size() >= QuestQueryFlagsOffset + sizeof(uint32))
        actor.questQueryFlags[packet.read<uint32>(0)] = packet.read<uint32>(QuestQueryFlagsOffset);
    if (packet.GetOpcode() == SMSG_QUEST_QUERY_RESPONSE
        && packet.size() >= QuestQueryFirstChoiceItemOffset + sizeof(uint32))
        actor.questQueryFirstChoiceItem[packet.read<uint32>(0)] = packet.read<uint32>(QuestQueryFirstChoiceItemOffset);
    if (packet.GetOpcode() == SMSG_QUEST_QUERY_RESPONSE && packet.size() >= sizeof(uint32))
        actor.questQueryResponse[packet.read<uint32>(0)].assign(reinterpret_cast<char const*>(packet.contents()),
            packet.size());
    if (packet.GetOpcode() == SMSG_CREATURE_QUERY_RESPONSE)
    {
        WorldPacket response(packet);
        uint32 entry = 0;
        response >> entry;
        if (!(entry & 0x80000000))
        {
            std::string name, subName, iconName;
            uint8 unusedName = 0;
            uint32 typeFlags = 0, type = 0, family = 0, rank = 0;
            response >> name >> unusedName >> unusedName >> unusedName >> subName >> iconName;
            response >> typeFlags >> type >> family >> rank;
            actor.creatureQueryRank[entry] = rank;

            constexpr size_t QuestItemsOffsetFromRank = 2 * sizeof(uint32) + 4 * sizeof(uint32) + 2 * sizeof(float)
                + sizeof(uint8);
            if (response.size() - response.rpos() >= QuestItemsOffsetFromRank
                + MAX_CREATURE_QUEST_ITEMS * sizeof(uint32))
            {
                response.read_skip(QuestItemsOffsetFromRank);
                std::vector<uint32>& questItems = actor.creatureQueryQuestItems[entry];
                questItems.clear();
                for (size_t i = 0; i < MAX_CREATURE_QUEST_ITEMS; ++i)
                    questItems.push_back(response.read<uint32>());
            }
        }
    }
    ObserveUnitValues(actor, packet);
    if (packet.GetOpcode() == SMSG_ATTACKERSTATEUPDATE)
    {
        WorldPacket response(packet);
        uint32 hitInfo;
        uint32 damage;
        ObjectGuid attacker, victim;
        response >> hitInfo >> attacker.ReadAsPacked() >> victim.ReadAsPacked() >> damage;
        if (attacker == actor.guid)
        {
            uint8 hand = hitInfo & HITINFO_OFFHAND ? OFF_ATTACK : BASE_ATTACK;
            ++actor.meleeAttacksByHand[hand];
            if (damage)
            {
                ++actor.meleeDamageByHand[hand];
                actor.meleeDamageTotalByHand[hand] += damage;
                actor.meleeHits.push_back({ hand, hitInfo, damage, GameNowMs() });
            }
        }
        uint32 overkill = 0;
        uint8 subDamages = 0;
        response >> overkill >> subDamages;
        response.read_skip(size_t(subDamages) * (sizeof(uint32) + sizeof(float) + sizeof(uint32)));
        if (hitInfo & (HITINFO_FULL_ABSORB | HITINFO_PARTIAL_ABSORB))
            response.read_skip(size_t(subDamages) * sizeof(uint32));
        if (hitInfo & (HITINFO_FULL_RESIST | HITINFO_PARTIAL_RESIST))
            response.read_skip(size_t(subDamages) * sizeof(uint32));
        uint8 victimState = 0;
        response >> victimState;
        uint32 unknownAttackerState = 0;
        uint32 meleeSpellId = 0;
        response >> unknownAttackerState >> meleeSpellId;
        uint32 blockedAmount = 0;
        if (hitInfo & HITINFO_BLOCK)
            response >> blockedAmount;
        if (victim == actor.guid)
        {
            ++actor.meleeAttacksTakenFrom[attacker];
            ++actor.meleeVictimStatesTakenFrom[{ attacker, victimState }];
            actor.meleeLastTakenMsByVictimState[victimState] = GameNowMs();
            actor.meleeLastTakenMs = GameNowMs();
            if (hitInfo & HITINFO_MISS)
                ++actor.meleeMissesTakenFrom[attacker];
            if (hitInfo & HITINFO_BLOCK)
                actor.meleeBlocksTaken.push_back({ blockedAmount, damage, victimState });
        }
        MeleeOutcomes& outcome = actor.meleeOutcomesByAttacker[attacker];
        outcome.attackerEntry = ResolveLiveEntry(observer, attacker);
        ++outcome.swings;
        if (victimState == VICTIMSTATE_DODGE || victimState == VICTIMSTATE_PARRY)
            ++outcome.avoided;
        outcome.damage += damage;
        if (hitInfo & HITINFO_CRITICALHIT)
        {
            ++outcome.crits;
            outcome.critDamage += damage;
        }
        else if (hitInfo & HITINFO_GLANCING)
            ++outcome.glancing;
        else if (damage)
        {
            ++outcome.plain;
            outcome.plainDamage += damage;
        }
        if (damage && (hitInfo & HITINFO_BLOCK))
            ++outcome.blocked;
        if (attacker == actor.guid)
        {
            uint8 const hand = hitInfo & HITINFO_OFFHAND ? OFF_ATTACK : BASE_ATTACK;
            if ((hitInfo & HITINFO_MISS) && victimState != VICTIMSTATE_EVADES)
                ++actor.meleeMissesDealtByHand[hand];
            if (victimState == VICTIMSTATE_DODGE)
                ++actor.meleeDodgesDealtByHand[hand];
            if (victimState == VICTIMSTATE_PARRY)
                ++actor.meleeParriesDealtByHand[hand];
        }
    }

    ++actor.packetOrdinal;

    if (packet.GetOpcode() == CoASpellbook::SMSG_PATCH_SPELL &&
        packet.size() >= (CoASpellbook::SMSG_PATCH_SPELL_CAST_TIME_INDEX_DWORD + 1) * sizeof(uint32))
    {
        uint32 const streamedSpell = packet.read<uint32>(0);
        uint32 const castTimeIndex = packet.read<uint32>(
            CoASpellbook::SMSG_PATCH_SPELL_CAST_TIME_INDEX_DWORD * sizeof(uint32));
        if (SpellCastTimesEntry const* entry = sSpellCastTimesStore.LookupEntry(castTimeIndex))
            actor.clientCastTimeMs[streamedSpell] = entry->CastTime > 0 ? uint32(entry->CastTime) : 0;
        actor.clientAttributes[streamedSpell] = packet.read<uint32>(4 * sizeof(uint32));
        actor.clientSpellTargets[streamedSpell] = packet.read<uint32>(16 * sizeof(uint32));
    }

    if (packet.GetOpcode() == CoASpellbook::SMSG_PATCH_SPELL_CUSTOM_ATTR)
    {
        WorldPacket row(packet);
        uint32 rowId = 0;
        uint32 marked = 0;
        uint32 firstAttributes = 0;
        uint32 secondAttributes = 0;
        uint32 thirdAttributes = 0;
        uint32 fourthAttributes = 0;
        row >> rowId >> marked >> firstAttributes >> secondAttributes >> thirdAttributes >> fourthAttributes;
        actor.clientNotable[marked] = (thirdAttributes & 0x400) != 0;
        actor.clientQuiet[marked] = (fourthAttributes & 0x40000) != 0;
        actor.clientNoPlace[marked] = (fourthAttributes & 0x1000000) != 0;
        auto const clientRow = NativeCustomAttrRowIds().find(marked);
        if (clientRow != NativeCustomAttrRowIds().end() && clientRow->second != rowId)
            ++actor.notifyIdMismatches[marked];
        ++actor.notifyRows[marked];
        ++actor.notifyRowTotal;
        actor.notifiedAt.emplace(marked, actor.packetOrdinal);
    }

    constexpr uint16 SmsgPatchSpell = 0x092A;
    constexpr std::size_t SpellAttributesOffset = 4 * sizeof(uint32);
    if (packet.GetOpcode() == SmsgPatchSpell && packet.size() >= SpellAttributesOffset + sizeof(uint32))
    {
        uint32 const spell = packet.read<uint32>(0);
        actor.clientSpellHidden[spell] = (packet.read<uint32>(SpellAttributesOffset) &
            (SPELL_ATTR0_IS_TRADESKILL | SPELL_ATTR0_DO_NOT_DISPLAY)) != 0;
        auto& rows = actor.clientSpellRows[spell];
        rows[0] = std::move(rows[1]);
        rows[1].assign(reinterpret_cast<char const*>(packet.contents()), packet.size());
        constexpr std::size_t SpellRecordBytes = 170 * sizeof(uint32);
        constexpr uint32 RankString = 2;
        std::size_t offset = SpellRecordBytes;
        for (uint32 index = 0; index <= RankString && offset + sizeof(uint32) <= packet.size(); ++index)
        {
            uint32 const length = packet.read<uint32>(offset);
            offset += sizeof(uint32);
            if (index == RankString && offset + length <= packet.size())
            {
                uint32 rank = 0;
                for (std::size_t at = offset; at < offset + length; ++at)
                {
                    char const character = char(packet.contents()[at]);
                    if (character >= '0' && character <= '9')
                        rank = rank * 10 + uint32(character - '0');
                    else if (rank)
                        break;
                }
                actor.clientSpellRank[spell] = rank;
            }
            offset += length;
        }
    }
    constexpr uint16 SmsgPatchCharacterAdvancement = 0x064A;
    constexpr std::size_t AdvancementEntrySpells = 9;
    if (packet.GetOpcode() == SmsgPatchCharacterAdvancement && packet.size() >= sizeof(uint32))
    {
        WorldPacket row(packet);
        uint32 id = 0;
        std::string name;
        row >> id >> name;
        for (uint32 skipped = 0; skipped < 3; ++skipped)
            row.read_skip<uint32>();
        std::vector<uint32> spells(AdvancementEntrySpells);
        for (uint32& spell : spells)
            row >> spell;
        if (!actor.clientEntryMaximum)
            actor.clientEntryMaximum = NativeAdvancementMaximum();
        if (actor.entryRows.emplace(id, spells).second)
        {
            actor.indexedEntries.clear();
            if (id > actor.clientEntryMaximum)
            {
                actor.entryRows.erase(actor.clientEntryMaximum);
                actor.clientEntryMaximum = id;
            }
        }
        else
        {
            actor.entryRows[id] = spells;
            actor.indexedEntries.insert(id);
        }
    }
    auto const flagged = [](std::map<uint32, bool> const& flags, uint32 spell)
    {
        auto const found = flags.find(spell);
        return found != flags.end() && found->second;
    };
    auto const learnFlag = [](std::map<uint32, bool> const& pushed, uint32 spell, uint32 nativeBit)
    {
        if (auto const found = pushed.find(spell); found != pushed.end())
            return found->second;
        auto const native = NativeCustomAttributes().find(spell);
        return native != NativeCustomAttributes().end() && (native->second & nativeBit) != 0;
    };
    auto const isEntry = [&actor](uint32 spell)
    {
        uint32 const first = sSpellMgr->GetFirstSpellInChain(spell);
        for (uint32 id : actor.indexedEntries)
            for (uint32 listed : actor.entryRows.at(id))
                if (listed && (listed == spell || listed == first))
                    return true;
        return false;
    };

    if (packet.GetOpcode() == SMSG_QUESTGIVER_OFFER_REWARD ||
        packet.GetOpcode() == SMSG_QUESTGIVER_REQUEST_ITEMS ||
        packet.GetOpcode() == SMSG_QUESTGIVER_QUEST_DETAILS)
        actor.lastQuestWindow = packet.GetOpcode();

    if (packet.GetOpcode() == SMSG_QUESTGIVER_OFFER_REWARD)
    {
        WorldPacket offer(packet);
        ObjectGuid giver;
        uint32 quest;
        std::string title;
        std::string text;
        uint8 enableNext;
        uint32 flags;
        uint32 suggestedPlayers;
        uint32 emotes;
        offer >> giver >> quest >> title >> text >> enableNext >> flags >> suggestedPlayers >> emotes;
        offer.read_skip(std::size_t(emotes) * 2 * sizeof(uint32));
        uint32 choices;
        offer >> choices;
        offer.read_skip(std::size_t(choices) * 3 * sizeof(uint32));
        uint32 items;
        offer >> items;
        offer.read_skip(std::size_t(items) * 3 * sizeof(uint32));
        uint32 money;
        uint32 xp;
        offer >> money >> xp;
        actor.questOfferXP[quest] = xp;
    }

    if (packet.GetOpcode() == 0x0934 && packet.size() >= 14 * sizeof(uint32))
    {
        uint32 const skillLine = packet.read<uint32>(sizeof(uint32));
        uint32 const spell = packet.read<uint32>(2 * sizeof(uint32));
        actor.skillLineAbilityRows[spell] = skillLine;
        actor.skillLineAbilityRaceMasks[spell] = packet.read<uint32>(3 * sizeof(uint32));
        actor.skillLineAbilityAt[spell] = actor.packetOrdinal;
    }

    if (packet.GetOpcode() == SMSG_INITIAL_SPELLS)
    {
        actor.initialSpellsAt = actor.packetOrdinal;
        WorldPacket list(packet);
        uint8 talentSpec = 0;
        uint16 count = 0;
        list >> talentSpec >> count;
        actor.clientSpells.clear();
        actor.clientSpellbookCopies.clear();
        for (uint16 index = 0; index < count; ++index)
        {
            uint32 spell = 0;
            uint16 slot = 0;
            list >> spell >> slot;
            actor.clientSpells.insert(spell);
            ++actor.clientSpellbookCopies[spell];
        }
    }

    if (packet.GetOpcode() == SMSG_REMOVED_SPELL && packet.size() >= sizeof(uint32))
    {
        uint32 const removed = packet.read<uint32>(0);
        actor.clientSpells.erase(removed);
        actor.clientSpellbookCopies.erase(removed);
        if (!flagged(actor.clientSpellHidden, removed))
            ++actor.chatLines[removed];
        if (packet.size() > sizeof(uint32) && packet.read<uint8>(sizeof(uint32)) == 0)
            ++actor.buttonKeepingRemovals[removed];
    }

    if (packet.GetOpcode() == SMSG_SEND_UNLEARN_SPELLS)
    {
        WorldPacket list(packet);
        uint32 count = 0;
        list >> count;
        for (uint32 index = 0; index < count; ++index)
        {
            uint32 spell = 0;
            list >> spell;
            actor.clientSpells.erase(spell);
            actor.clientSpellbookCopies.erase(spell);
        }
    }

    if (packet.GetOpcode() == SMSG_SUPERCEDED_SPELL)
    {
        ++actor.supersededPackets;
        WorldPacket swap(packet);
        uint32 previous = 0;
        uint32 replacement = 0;
        swap >> previous >> replacement;
        ++actor.supersededFor[replacement];
        actor.clientSpells.erase(previous);
        actor.clientSpellbookCopies.erase(previous);
        actor.clientSpells.insert(replacement);
        ++actor.clientSpellbookCopies[replacement];
        if (IsClientNotable(actor, replacement))
            ++actor.loudSupersedes[replacement];
        if (!isEntry(previous) && !isEntry(replacement) && !flagged(actor.clientSpellHidden, replacement))
            ++actor.chatLines[replacement];
        if (auto const rank = actor.clientSpellRank.find(replacement);
            rank == actor.clientSpellRank.end() || rank->second <= 1)
            ++actor.placingSupersedes[replacement];
        actor.announcements.emplace_back(actor.packetOrdinal, replacement);
    }

    if (packet.GetOpcode() == SMSG_LEARNED_SPELL)
    {
        WorldPacket announcement(packet);
        uint32 announced = 0;
        announcement >> announced;
        actor.learnedSpellAt[announced] = actor.packetOrdinal;
        ++actor.learnedAlerts[announced];
        bool const hidden = flagged(actor.clientSpellHidden, announced);
        if (!learnFlag(actor.clientQuiet, announced, 0x40000) && !isEntry(announced) && !hidden)
            ++actor.chatLines[announced];
        if (!learnFlag(actor.clientNoPlace, announced, 0x1000000) && !hidden)
            ++actor.placingLearns[announced];
        actor.announced.insert(announced);
        actor.clientSpells.insert(announced);
        ++actor.clientSpellbookCopies[announced];
        actor.announcements.emplace_back(actor.packetOrdinal, announced);
    }

    if (packet.GetOpcode() == SMSG_TRAINER_BUY_SUCCEEDED ||
        packet.GetOpcode() == SMSG_TRAINER_BUY_FAILED)
    {
        WorldPacket answer(packet);
        ObjectGuid trainer;
        uint32 bought = 0;
        answer >> trainer >> bought;
        if (packet.GetOpcode() == SMSG_TRAINER_BUY_SUCCEEDED)
        {
            ++actor.buySucceeded[bought];
            ++actor.buysGranted;
            auto const notified = actor.notifiedAt.find(bought);
            if (notified == actor.notifiedAt.end() || notified->second > actor.packetOrdinal)
                ++actor.buysNotNotified;
            if (!actor.announced.count(bought))
                ++actor.buysUnannounced;
            if (actor.learnedAlerts[bought] > 1)
                ++actor.buysMisannounced;
            actor.lastBuyCueIds.clear();
            for (std::pair<uint32, uint32> const& entry : actor.announcements)
                if (entry.first > actor.lastBuyOrdinal)
                    actor.lastBuyCueIds.push_back(entry.second);

            uint32 const sinceBuy = uint32(actor.lastBuyCueIds.size());
            actor.lastBuyCues = sinceBuy;
            if (!sinceBuy)
                ++actor.buysSilent;
            else if (sinceBuy > 1)
                ++actor.buysMulti;
            actor.lastBuyOrdinal = actor.packetOrdinal;
        }
        else
            ++actor.buyFailed[bought];
    }

    if (packet.GetOpcode() == SMSG_TRAINER_LIST)
    {
        WorldPacket window(packet);
        ObjectGuid trainer;
        int32 type = 0;
        int32 rows = 0;
        window >> trainer >> type >> rows;
        ++actor.trainerWindows;
        actor.trainerWindowRows = rows > 0 ? uint32(rows) : 0;
        actor.trainerWindowState.clear();
        actor.trainerWindowAbility.clear();
        for (int32 i = 0; i < rows; ++i)
        {
            int32 rowSpell = 0;
            uint8 state = 0;
            int32 price = 0;
            uint32 pointCost0 = 0;
            uint32 pointCost1 = 0;
            uint8 requiredLevel = 0;
            uint32 skillLine = 0;
            uint32 skillRank = 0;
            uint32 ability1 = 0;
            uint32 ability2 = 0;
            uint32 ability3 = 0;
            window >> rowSpell >> state >> price >> pointCost0 >> pointCost1 >> requiredLevel
                   >> skillLine >> skillRank >> ability1 >> ability2 >> ability3;
            if (rowSpell > 0)
            {
                actor.trainerWindowState[uint32(rowSpell)] = state;
                actor.trainerWindowAbility[uint32(rowSpell)] = ability1;
            }
        }
    }

    if (packet.GetOpcode() == SMSG_LIST_INVENTORY)
    {
        WorldPacket shelves(packet);
        ObjectGuid vendor;
        uint8 rows = 0;
        shelves >> vendor >> rows;
        ++actor.vendorWindows;
        actor.vendorItems = rows;
        actor.vendorPrice.clear();
        actor.vendorSlot.clear();
        actor.vendorExtendedCost.clear();
        actor.vendorStock.clear();
        actor.vendorPriceSum = 0;
        for (uint8 i = 0; i < rows; ++i)
        {
            uint32 slot = 0;
            uint32 shelfItem = 0;
            uint32 displayId = 0;
            int32 leftInStock = 0;
            uint32 price = 0;
            uint32 durability = 0;
            uint32 buyCount = 0;
            uint32 extendedCost = 0;
            shelves >> slot >> shelfItem >> displayId >> leftInStock >> price
                    >> durability >> buyCount >> extendedCost;
            if (shelfItem != 0)
            {
                actor.vendorPrice[shelfItem] = price;
                actor.vendorSlot[shelfItem] = slot;
                actor.vendorExtendedCost[shelfItem] = extendedCost;
                actor.vendorStock[shelfItem] = leftInStock;
                actor.vendorPriceSum += price;
            }
        }
    }

    if (packet.GetOpcode() != SMSG_WHO)
        return;
    WorldPacket response(packet);
    uint32 displayed, matches;
    response >> displayed >> matches;
    Require(displayed <= matches, "Invalid Who response counts");
    actor.whoClasses.clear();
    for (uint32 index = 0; index < displayed; ++index)
    {
        std::string name, guild;
        uint32 level, playerClass, race, zone;
        uint8 gender;
        response >> name >> guild >> level >> playerClass >> race >> gender >> zone;
        actor.whoClasses.emplace(name, playerClass);
    }
    Require(response.rpos() == response.size(), "Unexpected Who response fields");
    ++actor.whoResponses;
}

struct PlacementAuditTotals
{
    uint32 spawns{0};
    uint32 anomalies{0};
    uint32 eventLinked{0};
};

class GameplayCase
{
public:
    GameplayCase(std::string runId, std::string resultPath, uint32 phase = CoAGameplay::LanePhase(0),
        CoAGameplay::NameAllocator* names = nullptr) : _phase(phase), _runId(std::move(runId)),
        _resultPath(std::move(resultPath)), _names(names), _admitted(Clock::now())
    {
        if (_phase > PHASEMASK_NORMAL)
            UnownedFixtureSummons::Begin(_phase);
    }

    void PlaceInBatch(std::string const& batchId, uint32 sequence, std::string const& clock, uint32 lane)
    {
        _report.put("schema", 1);
        _report.put("run_id", _runId);
        _report.put("batch_id", batchId);
        _report.put("sequence", sequence);
        _report.put("clock", clock);
        _report.put("lane", lane);
        _report.put("phase_mask", _phase);
        StartGameClock();
        _measured = true;
    }

    void Load(std::string const& scenarioFile, bool accelerated = false)
    {
        boost::property_tree::read_json(scenarioFile, _scenario);
        _schema = _scenario.get<uint32>("schema");
        Require(_schema == 1 || _schema == 2, "Unsupported scenario schema");
        _timeout = _scenario.get<uint32>("timeout_ms", 90000);
        Require(_timeout > 0 && _timeout <= MaximumTimeoutMs(_schema, accelerated), "Invalid scenario timeout");
        if (_scenario.get<bool>("creature_scaling", false))
            _creatureScaling.emplace();
        if (auto difficulty = _scenario.get_child_optional("dungeon_difficulty"))
        {
            auto parseTier = [](Tree const& root, char const* name,
                DungeonTuning::TierSettings& out, std::optional<int32>& trashCap)
            {
                auto child = root.get_child_optional(name);
                if (!child)
                    return;
                out.global.health = child->get<float>("health", out.global.health);
                out.global.physicalDamage = child->get<float>("physical_damage", out.global.physicalDamage);
                out.global.magicDamage = child->get<float>("magic_damage", out.global.magicDamage);
                out.boss.health = child->get<float>("boss_health", out.boss.health);
                out.boss.physicalDamage = child->get<float>("boss_physical_damage", out.boss.physicalDamage);
                out.boss.magicDamage = child->get<float>("boss_magic_damage", out.boss.magicDamage);
                if (auto cap = child->get_optional<int32>("trash_spell_cap"))
                    trashCap = *cap;
                if (auto maps = child->get_child_optional("maps"))
                    for (auto const& [mapKey, node] : *maps)
                    {
                        uint32 const mapId = uint32(std::stoul(mapKey));
                        auto parseScopeMap = [&node, mapId](char const* healthKey, char const* physKey,
                            char const* magicKey, std::map<uint32, DungeonTuning::TierMapPercentages>& target)
                        {
                            DungeonTuning::TierMapPercentages entry;
                            bool any = false;
                            if (auto value = node.get_optional<float>(healthKey))
                            {
                                entry.health = *value;
                                any = true;
                            }
                            if (auto value = node.get_optional<float>(physKey))
                            {
                                entry.physicalDamage = *value;
                                any = true;
                            }
                            if (auto value = node.get_optional<float>(magicKey))
                            {
                                entry.magicDamage = *value;
                                any = true;
                            }
                            if (any)
                                target[mapId] = entry;
                        };
                        parseScopeMap("health", "physical_damage", "magic_damage", out.maps);
                        parseScopeMap("boss_health", "boss_physical_damage", "boss_magic_damage", out.bossMaps);
                    }
            };
            DungeonTuning::DifficultyOverrides overrides;
            DungeonSpellDamage::SettingOverrides spellDamage;
            parseTier(*difficulty, "heroic", overrides.heroic, spellDamage.heroicTrashCap);
            parseTier(*difficulty, "mythic", overrides.mythic, spellDamage.mythicTrashCap);
            overrides.applyToMythicPlus = difficulty->get<bool>("mythic.apply_to_mythic_plus", true);
            _dungeonDifficulty.emplace(overrides);
            if (auto scaling = difficulty->get_optional<bool>("mythic.boss_spell_health_scaling"))
                spellDamage.bossSpellHealthScaling = *scaling;
            _dungeonSpellDamage.emplace(spellDamage);
        }
        if (_scenario.get<bool>("ptr_character_copy", false))
        {
            std::string const interruption = _scenario.get<std::string>("ptr_character_copy_interruption", "");
            Require(interruption.empty() || interruption == "before_load" || interruption == "after_load",
                "Invalid ptr_character_copy_interruption");
            _ptrCharacterCopy.emplace(interruption == "before_load" ? PtrCharacterCopy::Interruption::BeforeLoad
                : interruption == "after_load" ? PtrCharacterCopy::Interruption::AfterLoad
                : PtrCharacterCopy::Interruption::None);
        }
        if (auto ownership = _scenario.get_child_optional("vanity_ownership"))
        {
            std::string starterItems;
            if (auto items = ownership->get_child_optional("starter_items"))
                for (auto const& item : *items)
                    starterItems += (starterItems.empty() ? "" : " ") + item.second.get_value<std::string>();
            _vanityOwnership.emplace(ownership->get<bool>("unlock_all"), starterItems);
        }
        if (auto twoSide = _scenario.get_child_optional("two_side"))
            _twoSide.emplace(*twoSide);
        if (auto classModel = _scenario.get_optional<std::string>("class_model"))
            _classModel.emplace(*classModel);
        if (auto lootRows = _scenario.get_child_optional("creature_loot_rows"))
            _creatureLootRows.emplace(*lootRows);
        if (_scenario.get<bool>("chat_log", false))
        {
            auto const maxPending = _scenario.get_optional<uint32>("chat_log_max_pending");
            _chatLog.emplace(maxPending ? std::optional<uint32>(*maxPending) : std::nullopt);
        }
        if (_scenario.get<bool>("battleground_kill_xp", false))
            _battlegroundKillXp.emplace();
        if (_scenario.get<bool>("high_risk_materials_guaranteed", false))
            _highRiskMaterialsGuaranteed.emplace();
        if (_scenario.get<bool>("toggle_xp_disabled", false))
            _toggleXpDisabled.emplace();
        if (auto fishingEvents = _scenario.get_child_optional("fishing_events"))
            _fishingEvents.emplace(*fishingEvents);
        if (auto rankCatchUp = _scenario.get_child_optional("battleground_rank_catch_up"))
            _battlegroundRankCatchUp.emplace(*rankCatchUp);
        if (auto followLift = _scenario.get_optional<bool>("battleground_class_tuning_follow_lift"))
            _battlegroundClassTuningLift.emplace(*followLift);
        if (auto classTuningOverrides = _scenario.get_child_optional("class_tuning_overrides"))
            _classTuningOverrides.emplace(*classTuningOverrides);
        if (auto statTermParity = _scenario.get_optional<bool>("battleground_stat_term_parity"))
            _battlegroundStatTermParity.emplace(*statTermParity);
        if (_scenario.get<bool>("economy_log", false))
            _economyLog.emplace();
        if (auto questLogSize = _scenario.get_optional<uint32>("quest_log_size"))
        {
            Require(*questLogSize >= NATIVE_QUEST_LOG_SIZE && *questLogSize <= MAX_QUEST_LOG_SIZE,
                "Invalid quest log size");
            _questLogSize.emplace(*questLogSize);
        }
        if (auto maxPlayerLevel = _scenario.get_optional<uint32>("max_player_level"))
        {
            Require(*maxPlayerLevel >= 1 && *maxPlayerLevel <= StartupMaxPlayerLevel(),
                "Invalid max player level");
            _maxPlayerLevel.emplace(*maxPlayerLevel);
        }
        if (auto mailMode = _scenario.get_optional<uint32>("lfg_mail_item_on_full_inventory"))
        {
            Require(*mailMode <= MAIL_ITEM_ON_FULL_INVENTORY_EVERYWHERE,
                "Invalid LFG mail-on-full-inventory mode");
            _lfgMailItemOnFullInventory.emplace(*mailMode);
        }
        if (auto pingEnabled = _scenario.get_optional<bool>("ping_enabled"))
            _pingConfig.emplace(*pingEnabled);
        _report.put("schema", 1);
        _report.put("run_id", _runId);
        _report.put("scenario", _scenario.get<std::string>("name"));
        _report.put("server_version", GitRevision::GetFullVersion());
        _report.put("execution", "socketless-session-handlers");
        _report.put("data_dir", sWorld->GetDataPath());
        _steps = _scenario.get_child("steps");
        Require(!_steps.empty() && _steps.size() <= 10000, "Scenario needs 1..10000 steps");
        _nextStep = _steps.begin();

        auto const& players = _scenario.get_child("players");
        Require(!players.empty() && players.size() <= MaximumPlayers(_schema),
            "Scenario needs 1.." + std::to_string(MaximumPlayers(_schema)) + " players");
        uint32 index = 0;
        for (auto const& entry : players)
        {
            std::string id = entry.second.get<std::string>("id");
            Require(!id.empty() && !_actors.count(id), "Duplicate or empty player id");
            auto& actor = _actors[id];
            actor.definition = entry.second;
            ReadRaidRole(actor);
            for (auto const& step : _steps)
                if (step.second.get<std::string>("actor", "") == id)
                    if (auto row = step.second.get_optional<uint32>("row"))
                        actor.selectedPacketRows.try_emplace(
                            std::pair{ uint16(step.second.get<uint32>("opcode")), *row });
            auto const accountOf = entry.second.get_optional<std::string>("account_of");
            if (accountOf)
            {
                auto const owner = _actors.find(*accountOf);
                Require(owner != _actors.end() && owner->first != id && !owner->second.account.empty(),
                    "account_of must reference an earlier player");
                actor.account = owner->second.account;
                actor.accountFlags = owner->second.accountFlags;
            }
            else
            {
                actor.account = "CT" + _runId + std::to_string(index);
                actor.accountFlags = entry.second.get<bool>("trial_account", false) ? ACCOUNT_FLAG_TRIAL : 0;
            }
            actor.legacyName = char('a' + index);
            actor.name = FixtureName(entry.second, index++);
            actor.generatedName = _names && !entry.second.get_optional<std::string>("name");
            Require(normalizePlayerName(actor.name), "Invalid fixture character name");
            for (auto const& [otherId, other] : _actors)
                Require(otherId == id || other.name != actor.name, "Duplicate fixture character name");
            if (!accountOf)
            {
                Require(AccountMgr::GetId(actor.account) == 0, "Test account already exists");
                Require(sAccountMgr->CreateAccount(actor.account, _runId) == AOR_OK, "Account creation failed");
            }
            LookUpAccount(id);
        }
    }

    void RestartClock()
    {
        _admitted = Clock::now();
        _admittedGame.reset();
    }

    bool Tick(uint32 diff)
    {
        ++_ticks;
        if (AnyActorInWorld())
            _maxStepMs = std::max(_maxStepMs, diff);
        if (!_admittedGame)
            StartGameClock();
        RaiseObserverErrors();
        try
        {
            bool const completed = Progress();
            RaiseObserverErrors();
            return completed;
        }
        catch (std::exception const&)
        {
            RaiseObserverErrors();
            throw;
        }
    }

    uint32 VisiblePhases() const
    {
        uint32 phases = _phase;
        for (auto const& [id, actor] : _actors)
            if (Player const* player = actor.session ? actor.session->GetPlayer() : nullptr)
                phases |= player->GetPhaseMask();
        return phases;
    }

    StepRequest StepNeed() const
    {
        StepRequest request;
        request.databaseQuiet = DatabaseQuiet();
        if (!_readyAt)
        {
            if (AnyActorInWorld())
                request.activity = LaneActivity::Stepping;
            return request;
        }
        request.activity = LaneActivity::Stepping;
        if (!_stepStarted || _nextStep == _steps.end())
            return request;
        uint64 const elapsed = GameElapsed(_stepTime);
        request.activity = _stepWaiting ? LaneActivity::Waiting : LaneActivity::Polling;
        request.remaining = Milliseconds(Milliseconds::rep(_stepWindow > elapsed ? _stepWindow - elapsed : 0));
        return request;
    }

    void Conclude(bool passed, std::string const& message)
    {
        if (!passed)
        {
            LOG_ERROR("coa.gameplay_test", "Scenario failed at step {}: {}", _completed, message);
            Tree actors;
            for (auto const& [id, actor] : _actors)
                if (Player* player = actor.session ? actor.session->GetPlayer() : nullptr)
                {
                    Tree state = DescribeUnit(player);
                    Tree combat;
                    for (auto const& [guid, reference] : player->GetCombatManager().GetPvECombatRefs())
                        combat.push_back({ "", DescribeUnit(reference->GetOther(player)) });
                    for (auto const& [guid, reference] : player->GetCombatManager().GetPvPCombatRefs())
                        combat.push_back({ "", DescribeUnit(reference->GetOther(player)) });
                    state.put_child("combat_targets", combat);
                    Tree controlled;
                    for (Unit* unit : player->m_Controlled)
                        controlled.push_back({ "", DescribeUnit(unit) });
                    state.put_child("controlled_units", controlled);
                    actors.put_child(id, state);
                }
            _report.put_child("failure_actors", actors);
        }
        Tree failures;
        for (auto const& [id, actor] : _actors)
            for (auto const& entry : actor.castFailures)
            {
                Tree failure = entry.second;
                failure.put("actor", id);
                failures.push_back({"", failure});
            }
        if (!failures.empty())
            _report.put_child("cast_failures", failures);
        _report.put("status", passed ? "passed" : "failed");
        _report.put("message", message);
        _report.put("elapsed_ms", TimeoutElapsed());
        _report.put("assertions", _assertions);
        _report.put("completed_steps", _completed);
        _report.put_child("steps", _records);
        if (EncounterActive())
            _report.put_child("timeline", DescribeTimeline());
        if (_measured)
            RecordTiming();
    }

    bool EncounterActive() const
    {
        return _encounterBoss.has_value();
    }

    Creature* EncounterBoss() const
    {
        if (!_encounterBoss)
            return nullptr;
        Map* map = sMapMgr->FindMap(_encounterBoss->map, _encounterBoss->instance);
        return map ? map->GetCreature(_encounterBoss->guid) : nullptr;
    }

    static void SubmitAttackSwing(Player* player, Unit* target)
    {
        WorldPacket packet(CMSG_ATTACKSWING, 8);
        packet << target->GetGUID();
        player->GetSession()->HandleAttackSwingOpcode(packet);
    }

    static bool BotIdle(Player* player)
    {
        return !player->IsNonMeleeSpellCast(false) && player->SpellQueue.empty();
    }

    static bool CanBotCast(Player* player, uint32 spellId, Unit* target)
    {
        SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
        if (!info || !player->HasActiveSpell(spellId) || !BotIdle(player))
            return false;
        Spell probe(player, info, TRIGGERED_NONE);
        SpellCastTargets targets;
        targets.SetUnitTarget(target);
        probe.InitExplicitTargets(targets);
        probe.m_cast_count = 1;
        probe.LoadScripts();
        SpellCastResult const result = probe.CheckPetCast(target);
        player->RestoreSpellMods(&probe);
        return result == SPELL_CAST_OK;
    }

    void SubmitBotCast(Player* player, uint32 spellId, Unit* target)
    {
        SpellCastTargets targets;
        targets.SetUnitTarget(target);
        WorldPacket packet(CMSG_CAST_SPELL, 64);
        packet << uint8(++_castCount) << spellId << uint8(0);
        targets.Write(packet);
        player->GetSession()->HandleCastSpellOpcode(packet);
    }

    static std::optional<uint32> NextBotSpell(Actor const& actor, Player* player, Unit* target,
        std::vector<uint32> const& scenarioSpells, bool healing)
    {
        CoAGameplay::RaidSpellSource const source = CoAGameplay::SpellSourceFor(actor.rotationAssist,
            GetAscensionActiveSpecialization(player), CoARotationAssist::Rules);
        return CoAGameplay::NextRaidSpell(source,
            [player, target, healing]
            {
                return BotIdle(player) ? CoARotationAssist::ChooseSpell(player, target, healing) : 0u;
            },
            scenarioSpells, [player, target](uint32 candidate) { return CanBotCast(player, candidate, target); });
    }

    void CastRotation(Actor const& actor, Player* player, Unit* target)
    {
        std::optional<uint32> const spell = NextBotSpell(actor, player, target, actor.rotation, false);
        if (spell)
            SubmitBotCast(player, *spell, target);
    }

    static bool FaceBoss(Player* player, Creature* boss)
    {
        if (player->HasInArc(float(M_PI), boss))
            return false;
        player->NearTeleportTo(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
            player->GetAngle(boss));
        return true;
    }

    static bool KeepInMelee(Player* player, Creature* boss, bool inFront)
    {
        if (player->IsWithinMeleeRange(boss))
            return FaceBoss(player, boss);
        float const angle = boss->GetOrientation() + (inFront ? 0.0f : float(M_PI));
        float x, y, z;
        boss->GetNearPoint(player, x, y, z, player->GetCombatReach(), 0.0f, angle);
        Position stand(x, y, z);
        player->NearTeleportTo(x, y, z, stand.GetAngle(boss));
        return true;
    }

    void HealLowest(Actor const& healer, Player* player)
    {
        std::vector<CoAGameplay::HealCandidate> members;
        for (auto const& [id, actor] : _actors)
            if (Player* member = actor.session ? actor.session->GetPlayer() : nullptr)
                if (member->IsInWorld() && member->GetMap() == player->GetMap())
                    members.push_back({ member->GetGUID(), member->IsAlive(), member->GetHealthPct(),
                        player->GetDistance(member) });
        std::optional<ObjectGuid> const target = CoAGameplay::SelectHealTarget(members,
            CoAGameplay::RaidHealThresholdPct, CoAGameplay::RaidHealRange);
        if (!target)
            return;
        Player* patient = ObjectAccessor::GetPlayer(*player, *target);
        if (!patient)
            return;
        if (std::optional<uint32> const spell = NextBotSpell(healer, player, patient, { healer.healSpell }, true))
            SubmitBotCast(player, *spell, patient);
    }

    bool IsTankActor(ObjectGuid guid) const
    {
        for (auto const& [id, actor] : _actors)
            if (actor.raidRole == CoAGameplay::RaidRole::Tank && actor.guid == guid)
                return true;
        return false;
    }

    void HoldThreatFloor(Player* tank, Creature* boss) const
    {
        ThreatManager& threat = boss->GetThreatMgr();
        float highestOther = 0.0f;
        for (ThreatReference const* ref : threat.GetUnsortedThreatList())
            if (!IsTankActor(ref->GetVictim()->GetGUID()))
                highestOther = std::max(highestOther, ref->GetThreat());
        float const raise = CoAGameplay::TankThreatRaise(threat.GetThreat(tank), highestOther);
        if (raise > 0.0f)
            threat.AddThreat(tank, raise, nullptr, true, true);
    }

    bool BossTargetsTank(Creature* boss) const
    {
        Unit const* victim = boss->GetVictim();
        return victim && IsTankActor(victim->GetGUID());
    }

    void DriveRaidBot(Actor const& actor, Player* player, Creature* boss)
    {
        if (!CoAGameplay::RoleMayAct(actor.raidRole, BossTargetsTank(boss)))
            return;
        if (actor.raidRole == CoAGameplay::RaidRole::Healer)
        {
            HealLowest(actor, player);
            return;
        }
        if (!player->IsValidAttackTarget(boss))
            return;
        switch (actor.raidRole)
        {
            case CoAGameplay::RaidRole::Tank:
            case CoAGameplay::RaidRole::Melee:
                if (actor.raidRole == CoAGameplay::RaidRole::Tank)
                    HoldThreatFloor(player, boss);
                if (KeepInMelee(player, boss, actor.raidRole == CoAGameplay::RaidRole::Tank))
                    return;
                if (player->GetVictim() != boss)
                    SubmitAttackSwing(player, boss);
                if (actor.raidRole == CoAGameplay::RaidRole::Tank && CoAGameplay::ShouldTaunt(
                    boss->GetVictim() == player, actor.tauntSpell && CanBotCast(player, actor.tauntSpell, boss)))
                {
                    SubmitBotCast(player, actor.tauntSpell, boss);
                    return;
                }
                CastRotation(actor, player, boss);
                return;
            case CoAGameplay::RaidRole::Ranged:
                if (player->IsWithinDistInMap(boss, CoAGameplay::RaidRangedDistance) && !FaceBoss(player, boss))
                    CastRotation(actor, player, boss);
                return;
            default:
                return;
        }
    }

    void DriveRaidBots()
    {
        if (!EncounterActive())
            return;
        Creature* boss = EncounterBoss();
        if (!boss || !boss->IsAlive())
            return;
        for (bool const tankPass : { true, false })
            for (auto const& [id, actor] : _actors)
                if (actor.raidRole != CoAGameplay::RaidRole::None &&
                    CoAGameplay::ActsInTankPass(actor.raidRole) == tankPass)
                    if (Player* player = actor.session ? actor.session->GetPlayer() : nullptr)
                        if (player->IsInWorld() && player->IsAlive() && !player->IsBeingTeleported() &&
                            player->GetMap() == boss->GetMap())
                            DriveRaidBot(actor, player, boss);
    }

    bool Dismiss(bool leaveGroups)
    {
        _creatureLootRows.reset();
        if (EncounterActive())
        {
            TimelineRecorder::End();
            _encounterBoss.reset();
        }
        std::set<ProcCounter::Owner> units;
        RemoveFixtureDescendants(units);
        for (auto const& [mapId, instanceId, guid] : _fishingPools)
            if (Map* map = sMapMgr->FindMap(mapId, instanceId))
                if (GameObject* pool = map->GetGameObject(guid))
                    pool->Delete();
        _fishingPools.clear();
        for (auto const& [id, target] : _targets)
        {
            if (!target.bound)
                if (Map* map = sMapMgr->FindMap(target.map, target.instance))
                    if (Creature* creature = map->GetCreature(target.guid))
                        creature->DespawnOrUnsummon();
            units.insert(ProcCounter::OwnerOf(target.guid, target.map, target.instance));
        }
        bool ungrouped = true;
        for (auto& [id, actor] : _actors)
            if (Player* player = actor.session ? actor.session->GetPlayer() : nullptr)
            {
                player->RemoveAurasDueToSpell(SpellModMutantOwnerAura);
                if (auto const block = _blockRatingFixtures.find(player->GetGUID()); block != _blockRatingFixtures.end())
                {
                    if (block->second)
                        player->ApplyRatingMod(CR_BLOCK, block->second, false);
                    _blockRatingFixtures.erase(block);
                }
                if (leaveGroups)
                    ungrouped = LeaveGroups(player) && ungrouped;
                if (!player->IsAlive())
                {
                    player->ResurrectPlayer(1.0f);
                    player->SpawnCorpseBones();
                }
                actor.session->LogoutPlayer(false);
                actor.clientNotable.clear();
                actor.clientQuiet.clear();
                actor.clientNoPlace.clear();
            }
        for (auto& [id, actor] : _actors)
        {
            actor.session.reset();
            if (actor.guid.IsEmpty())
                continue;
            NoRegenerationActors.erase(actor.guid);
            units.insert(ProcCounter::OwnerOf(actor.guid, 0, 0));
        }
        ProcCounter::Forget(units);
        std::set<ObjectGuid> unitGuids;
        for (ProcCounter::Owner const& owner : units)
            unitGuids.insert(std::get<ObjectGuid>(owner));
        AuraApplyCounter::Forget(unitGuids);
        SummonCounter::Forget(unitGuids);
        return ungrouped;
    }

    bool Write()
    {
        return WriteCaseResult(_resultPath, _report);
    }

    CaseOutcome Outcome() const
    {
        CaseOutcome outcome{ _resultPath, _report, {} };
        for (auto const& [id, actor] : _actors)
        {
            if (!actor.account.empty())
                outcome.accounts.accounts.push_back(actor.account);
            if (!actor.name.empty())
                outcome.accounts.characters.push_back(actor.name);
            outcome.accounts.namesReusable = outcome.accounts.namesReusable || !actor.generatedName;
        }
        return outcome;
    }

private:
    struct FixtureSummonCollector
    {
        std::vector<Creature*> summons;

        void Visit(std::unordered_map<ObjectGuid, Creature*>& creatures)
        {
            for (auto const& [guid, creature] : creatures)
                if (creature->IsSummon())
                    summons.push_back(creature);
        }

        template<class T>
        void Visit(std::unordered_map<ObjectGuid, T*>&) { }
    };

    void RemoveFixtureDescendants(std::set<ProcCounter::Owner>& units)
    {
        std::map<Map*, std::set<ObjectGuid>> fixtureRoots;
        for (auto const& [id, target] : _targets)
            if (Map* map = sMapMgr->FindMap(target.map, target.instance))
                fixtureRoots[map].insert(target.guid);
        for (auto const& [id, actor] : _actors)
            if (Player* player = actor.session ? actor.session->GetPlayer() : nullptr)
                if (Map* map = player->FindMap())
                    fixtureRoots[map];
        std::map<Map*, std::vector<Creature*>> unowned;
        for (auto const& [mapId, instanceId, guid] : UnownedFixtureSummons::Take(_phase))
            if (Map* map = sMapMgr->FindMap(mapId, instanceId))
                if (Creature* creature = map->GetCreature(guid))
                    if (creature->IsSummon() && creature->GetSummonerGUID().IsEmpty()
                        && fixtureRoots[map].insert(guid).second)
                    {
                        unowned[map].push_back(creature);
                        units.insert(ProcCounter::OwnerOf(creature));
                    }
        for (auto& [map, parents] : fixtureRoots)
        {
            FixtureSummonCollector collector;
            TypeContainerVisitor<FixtureSummonCollector, MapStoredObjectTypesContainer> visitor(collector);
            visitor.Visit(map->GetObjectsStore());
            std::vector<Creature*> descendants = std::move(unowned[map]);
            if (_phase > PHASEMASK_NORMAL)
                for (Creature* creature : collector.summons)
                    if (creature->GetPhaseMask() == _phase && creature->GetSummonerGUID().IsEmpty()
                        && parents.insert(creature->GetGUID()).second)
                    {
                        descendants.push_back(creature);
                        units.insert(ProcCounter::OwnerOf(creature));
                    }
            bool added;
            do
            {
                added = false;
                for (Creature* creature : collector.summons)
                    if (parents.count(creature->GetSummonerGUID()) && parents.insert(creature->GetGUID()).second)
                    {
                        descendants.push_back(creature);
                        units.insert(ProcCounter::OwnerOf(creature));
                        added = true;
                    }
            } while (added);
            for (auto creature = descendants.rbegin(); creature != descendants.rend(); ++creature)
                (*creature)->DespawnOrUnsummon();
        }
    }

    static Tree DescribeUnit(Unit const* unit)
    {
        Tree state;
        state.put("guid", unit->GetGUID().ToString());
        state.put("entry", unit->GetEntry());
        state.put("phase_mask", unit->GetPhaseMask());
        state.put("map", unit->GetMapId());
        state.put("instance", unit->GetInstanceId());
        state.put("x", unit->GetPositionX());
        state.put("y", unit->GetPositionY());
        state.put("z", unit->GetPositionZ());
        state.put("health", unit->GetHealth());
        state.put("combat", unit->IsInCombat());
        state.put("casting", unit->IsNonMeleeSpellCast(false));
        state.put("casting_state", unit->HasUnitState(UNIT_STATE_CASTING));
        state.put("owner", unit->GetOwnerGUID().ToString());
        state.put("victim", unit->GetVictim() ? unit->GetVictim()->GetGUID().ToString() : "");
        state.put("moving", unit->isMoving());
        state.put("spline_remaining_ms", unit->movespline->Finalized() ? 0 :
            std::max(0, unit->movespline->timeElapsed()));
        if (Creature const* creature = unit->ToCreature())
            state.put("summoner", creature->GetSummonerGUID().ToString());
        return state;
    }

    static Tree DescribeAuras(Unit const* unit)
    {
        Tree auras;
        for (auto const& [spellId, application] : unit->GetAppliedAuras())
        {
            Aura const* aura = application->GetBase();
            Tree listed;
            listed.put("spell", spellId);
            listed.put("caster", aura->GetCasterGUID().ToString());
            listed.put("caster_entry", aura->GetCasterGUID().GetEntry());
            listed.put("stacks", uint32(aura->GetStackAmount()));
            listed.put("duration_ms", aura->GetDuration());
            auras.push_back({ "", listed });
        }
        return auras;
    }

    static bool LeaveGroups(Player* player)
    {
        for (uint8 nesting = 0; nesting < 2; ++nesting)
            if (Group* group = player->GetGroup())
                group->Disband();
        return !player->GetGroup() && !player->GetOriginalGroup();
    }

    std::string FixtureName(Tree const& definition, uint32 index)
    {
        char const legacy = char('a' + index);
        if (auto name = definition.get_optional<std::string>("name"))
            return *name;
        if (!_names)
            return "Harness" + std::string(1, legacy);
        return _legacyNames[legacy] = _names->Next();
    }

    std::string CommandText(Tree const& step, std::string const& field = "command") const
    {
        std::string const command = step.get<std::string>(field);
        return _legacyNames.empty() ? command : CoAGameplay::SubstituteLegacyNames(command, _legacyNames);
    }

    void LookUpAccount(std::string const& id)
    {
        std::string const query = Acore::StringFormat("SELECT id FROM account WHERE username = '{}'",
            _actors.at(id).account);
        _queries.AddCallback(LoginDatabase.AsyncQuery(query).WithCallback([this, id](QueryResult result)
        {
            if (result)
            {
                Actor& actor = _actors.at(id);
                actor.accountId = result->Fetch()[0].Get<uint32>();
                if (actor.accountFlags)
                    LoginDatabase.DirectExecute("UPDATE account SET Flags = Flags | {} WHERE id = {}",
                        actor.accountFlags, actor.accountId);
                actor.reached.emplace_back(ActorStage::Account, Clock::now());
            }
            else
                LookUpAccount(id);
        }));
    }

    void StartGameClock()
    {
        _admittedGame = GameTime::Now();
        _report.put("realm_local_start", RealmLocalText(GameTime::GetGameTime()));
    }

    void RaiseObserverErrors() const
    {
        for (auto const& [id, actor] : _actors)
            Require(actor.observerError.empty(), actor.observerError);
    }

    void CheckTimeout() const
    {
        Require(TimeoutElapsed() < _timeout, "Scenario timed out during setup or execution");
        Require(Elapsed(_admitted) < RealBackstopFactor * _timeout,
            "Scenario exceeded three times its timeout in real time");
    }

    uint64 TimeoutElapsed() const
    {
        return _readyAt ? _setupRealMs + GameElapsed(*_readyAt) : Elapsed(_admitted);
    }

    void RecordTiming()
    {
        uint64 const real = Elapsed(_admitted);
        _report.put("game_elapsed_ms", _admittedGame ? GameElapsed(*_admittedGame) : 0);
        _report.put("real_elapsed_ms", real);
        _report.put("setup_real_ms", _readyAt ? _setupRealMs : real);
        _report.put("ticks", _ticks);
        _report.put("max_step_ms", _maxStepMs);
        Tree stages;
        for (auto const& [id, actor] : _actors)
        {
            Tree reached;
            for (auto const& [stage, at] : actor.reached)
                reached.put(StageName(stage),
                    std::chrono::duration_cast<std::chrono::milliseconds>(at - _admitted).count());
            stages.put_child(id, reached);
        }
        _report.put_child("setup_stages", stages);
    }

    bool DatabaseQuiet() const
    {
        return _queries.Empty() && std::ranges::none_of(_actors, [](auto const& entry)
        {
            return entry.second.session && entry.second.session->HasPendingAsyncCallbacks();
        });
    }

    bool AnyActorInWorld() const
    {
        return std::ranges::any_of(_actors, [](auto const& entry)
        {
            return entry.second.stage >= ActorStage::InWorld;
        });
    }

    bool AllActorsAt(ActorStage stage) const
    {
        return std::ranges::all_of(_actors, [stage](auto const& entry) { return entry.second.stage == stage; });
    }

    bool Progress()
    {
        CheckTimeout();
        _queries.ProcessReadyCallbacks();
        if (!Prepared())
            return false;
        if (!_targetsCreated)
            CreateTargets();
        if (!TargetsSettled())
            return false;
        DriveRaidBots();
        if (_nextStep == _steps.end())
        {
            Require(_assertions > 0, "Scenario completed without assertions");
            return true;
        }
        RunStep(_nextStep->second);
        return false;
    }

    bool Prepared()
    {
        for (auto& [id, actor] : _actors)
            PumpActor(id, actor);
        if (_readyAt)
            return true;
        if (AllActorsAt(ActorStage::Enumerated))
            for (auto& [id, actor] : _actors)
                LogIn(actor);
        if (AllActorsAt(ActorStage::InWorld))
            for (auto& [id, actor] : _actors)
                Normalize(id, actor);
        if (!AllActorsAt(ActorStage::Ready))
            return false;
        _readyAt = GameTime::Now();
        _setupRealMs = Elapsed(_admitted);
        return true;
    }

    void PumpActor(std::string const& id, Actor& actor)
    {
        if (actor.stage == ActorStage::Account)
        {
            if (!actor.accountId)
                return;
            OpenSession(actor);
        }

        if (!actor.session->GetPlayer() || !actor.session->GetPlayer()->IsInWorld())
        {
            MapSessionFilter filter(actor.session.get());
            actor.session->Update(0, filter);
        }
        Require(!actor.session->IsKicked(), "Test session was kicked: " + id);
        if (actor.stage == ActorStage::Creating)
        {
            switch (CoAGameplay::CharacterCreateNext(actor.charCreateResult, actor.generatedName, actor.nameRetries))
            {
                case CoAGameplay::CharacterCreateOutcome::RetryWithNextName:
                    RenameGenerated(id, actor);
                    SendCharacterCreate(actor);
                    return;
                case CoAGameplay::CharacterCreateOutcome::Refused:
                    Require(false, "Character creation refused for " + actor.name + " with result " +
                        std::to_string(*actor.charCreateResult));
                    return;
                default:
                    break;
            }
            actor.guid = sCharacterCache->GetCharacterGuidByName(actor.name);
            if (!actor.guid)
                return;
            auto* statement = CharacterDatabase.GetPreparedStatement(CHAR_SEL_ENUM);
            statement->SetData(0, PET_SAVE_AS_CURRENT);
            statement->SetData(1, actor.session->GetAccountId());
            Reach(actor, ActorStage::Enumerating);
            _queries.AddCallback(CharacterDatabase.AsyncQuery(statement).WithPreparedCallback(
                [this, id](PreparedQueryResult result)
                {
                    Require(bool(result), "Created character missing from enumeration");
                    auto& current = _actors.at(id);
                    current.session->HandleCharEnum(result);
                    Reach(current, ActorStage::Enumerated);
                }));
        }

        Player* player = actor.session->GetPlayer();
        if (!player)
        {
            Require(actor.stage != ActorStage::Ready, "Test player logged out: " + id);
            return;
        }

        if (actor.stage == ActorStage::LoggingIn)
        {
            if (actor.session->PlayerLoading())
                return;
            if (!player->IsInWorld() && player->IsBeingTeleportedFar())
            {
                CompleteTransfer(actor);
                player = actor.session->GetPlayer();
            }
            if (!player || !player->IsInWorld())
                return;
            player->SetPhaseMask(_phase, true);
            Reach(actor, ActorStage::InWorld);
        }
        CompleteTransfer(actor);
    }

    void RenameGenerated(std::string const& id, Actor& actor)
    {
        ++actor.nameRetries;
        actor.charCreateResult.reset();
        actor.name = _legacyNames[actor.legacyName] = _names->Next();
        Require(normalizePlayerName(actor.name), "Invalid fixture character name");
        for (auto const& [otherId, other] : _actors)
            Require(otherId == id || other.name != actor.name, "Duplicate fixture character name");
    }

    static void OpenSession(Actor& actor)
    {
        CreateSession(actor);
        SendCharacterCreate(actor);
    }

    static void SendCharacterCreate(Actor& actor)
    {
        WorldPacket create(CMSG_CHAR_CREATE, 32);
        uint32 race = actor.definition.get<uint32>("race");
        uint32 playerClass = actor.definition.get<uint32>("class");
        uint32 gender = actor.definition.get<uint32>("gender", GENDER_MALE);
        Require(race > 0 && race <= 255 && playerClass > 0 && playerClass <= 255,
            "Race/class must fit the character creation packet");
        Require(gender == GENDER_MALE || gender == GENDER_FEMALE, "Gender must be 0 (male) or 1 (female)");
        create << actor.definition.get<std::string>("name", actor.name) << uint8(race) << uint8(playerClass)
               << uint8(gender);
        for (uint8 i = 0; i < 6; ++i)
            create << uint8(0);
        actor.session->HandleCharCreateOpcode(create);
        Reach(actor, ActorStage::Creating);
    }

    static void CreateSession(Actor& actor)
    {
        uint32 const expansion = actor.definition.get<uint32>("expansion", EXPANSION_WRATH_OF_THE_LICH_KING);
        Require(expansion <= EXPANSION_WRATH_OF_THE_LICH_KING, "Player expansion must be 0..2");
        uint32 const security = actor.definition.get<uint32>("security", uint32(SEC_PLAYER));
        Require(security <= uint32(SEC_ADMINISTRATOR),
            "Player security must be 0..3 (SEC_PLAYER..SEC_ADMINISTRATOR)");
        actor.session = std::make_unique<WorldSession>(actor.accountId, std::string(actor.account),
            actor.accountFlags, nullptr,
            AccountTypes(security), uint8(expansion), 0, LOCALE_enUS, 0, false, false, 0,
            actor.definition.get<bool>("bot", false));
        actor.session->SetAscensionCompatEnabled(actor.definition.get<bool>("ascension_client", false));
        if (auto const address = actor.definition.get_optional<std::string>("address"))
            actor.session->SetAddress(*address);
        actor.session->SetSocketlessPacketObserver([&actor](WorldPacket const& packet)
        {
            try
            {
                ObservePacket(actor, packet);
            }
            catch (std::exception const& error)
            {
                if (actor.observerError.empty())
                    actor.observerError = error.what();
            }
        });
        actor.session->InitializeSession();
    }

    static uint32 RaidSpell(Tree const& value)
    {
        uint32 const spell = value.get_value<uint32>();
        Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown raid bot spell " + std::to_string(spell));
        return spell;
    }

    static void ReadRaidRole(Actor& actor)
    {
        Tree const& definition = actor.definition;
        auto const role = definition.get_optional<std::string>("role");
        if (!role)
            return;
        actor.raidRole = CoAGameplay::RaidRoleFromName(*role);
        Require(actor.raidRole != CoAGameplay::RaidRole::None, "Unknown raid role: " + *role);
        if (auto rotation = definition.get_child_optional("rotation"))
            for (auto const& spell : *rotation)
                actor.rotation.push_back(RaidSpell(spell.second));
        if (auto heal = definition.get_child_optional("heal_spell"))
            actor.healSpell = RaidSpell(*heal);
        if (auto taunt = definition.get_child_optional("taunt_spell"))
            actor.tauntSpell = RaidSpell(*taunt);
        actor.rotationAssist = definition.get<bool>("rotation_assist", false);
        Require((actor.healSpell != 0) == (actor.raidRole == CoAGameplay::RaidRole::Healer),
            "heal_spell is required for a healer and only for one");
        Require(!actor.tauntSpell || actor.raidRole == CoAGameplay::RaidRole::Tank, "taunt_spell is only for a tank");
    }

    static void LogIn(Actor& actor)
    {
        WorldPacket login(CMSG_PLAYER_LOGIN, 8);
        login << actor.guid;
        actor.session->HandlePlayerLoginOpcode(login);
        Reach(actor, ActorStage::LoggingIn);
    }

    void Normalize(std::string const& id, Actor& actor)
    {
        Player* player = actor.session->GetPlayer();
        Require(player && player->IsInWorld(), "Test player left the world: " + id);
        uint32 level = actor.definition.get<uint32>("level", 80);
        Require(level > 0 && level <= uint32(sWorld->getIntConfig(CONFIG_MAX_PLAYER_LEVEL)),
            "Invalid player level");
        player->GiveLevel(uint8(level));
        Require(player->GetLevel() == level, "Fixture level change rejected");
        if (auto hitRating = actor.definition.get_optional<int32>("spell_hit_rating"))
            player->ApplyRatingMod(CR_HIT_SPELL, *hitRating, true);
        if (auto critRating = actor.definition.get_optional<int32>("spell_crit_rating"))
            player->ApplyRatingMod(CR_CRIT_SPELL, *critRating, true);
        if (auto critRating = actor.definition.get_optional<int32>("melee_crit_rating"))
            player->ApplyRatingMod(CR_CRIT_MELEE, *critRating, true);
        if (auto critRating = actor.definition.get_optional<int32>("ranged_crit_rating"))
            player->ApplyRatingMod(CR_CRIT_RANGED, *critRating, true);
        if (auto hitRating = actor.definition.get_optional<int32>("ranged_hit_rating"))
            player->ApplyRatingMod(CR_HIT_RANGED, *hitRating, true);
        if (auto hitRating = actor.definition.get_optional<int32>("melee_hit_rating"))
            player->ApplyRatingMod(CR_HIT_MELEE, *hitRating, true);
        if (auto expertise = actor.definition.get_optional<int32>("expertise_rating"))
            player->ApplyRatingMod(CR_EXPERTISE, *expertise, true);
        if (auto power = actor.definition.get_optional<int32>("attack_power"))
            player->HandleStatFlatModifier(UNIT_MOD_ATTACK_POWER, TOTAL_VALUE, float(*power), true);
        if (auto power = actor.definition.get_optional<int32>("ranged_attack_power"))
            player->HandleStatFlatModifier(UNIT_MOD_ATTACK_POWER_RANGED, TOTAL_VALUE, float(*power), true);
        if (auto power = actor.definition.get_optional<int32>("spell_power"))
            player->ApplySpellPowerBonus(*power, true);
        if (!actor.definition.get<bool>("allow_regeneration", true))
            NoRegenerationActors.insert(player->GetGUID());
        player->SetHealth(player->GetMaxHealth());
        for (uint8 power = 0; power < MAX_POWERS; ++power)
            player->SetPower(Powers(power), player->GetMaxPower(Powers(power)));
        Reach(actor, ActorStage::Transfer);
        if (auto location = _scenario.get_child_optional("location"))
            Require(player->TeleportTo(location->get<uint32>("map"), location->get<float>("x"),
                location->get<float>("y"), location->get<float>("z"), location->get<float>("o", 0),
                location->get<bool>("ignore_access", false) ? TELE_TO_GM_MODE : 0),
                "Fixture teleport failed");
        CompleteTransfer(actor);
    }

    static void CompleteTransfer(Actor& actor)
    {
        Player* player = actor.session->GetPlayer();
        if (player && player->IsBeingTeleportedFar())
            actor.session->HandleMoveWorldportAck();
        player = actor.session->GetPlayer();
        if (player && player->IsInWorld() && player->IsBeingTeleportedNear())
        {
            WorldPacket ack(MSG_MOVE_TELEPORT_ACK, 20);
            ack << player->GetPackGUID() << uint32(0) << uint32(0);
            actor.session->HandleMoveTeleportAck(ack);
        }
        if (actor.stage == ActorStage::Transfer && player && player->IsInWorld()
            && !player->IsBeingTeleported())
            Reach(actor, ActorStage::Ready);
    }

    Player* GetPlayer(std::string const& id)
    {
        auto itr = _actors.find(id);
        Require(itr != _actors.end(), "Unknown player: " + id);
        if (itr->second.session && itr->second.stage == ActorStage::Ready)
            CompleteTransfer(itr->second);
        Player* player = ObjectAccessor::FindPlayer(itr->second.guid);
        Require(player && player->FindMap() && !player->IsBeingTeleported(), "Player unavailable: " + id);
        return player;
    }

    Unit* GetUnit(std::string const& id)
    {
        if (_actors.count(id))
            return GetPlayer(id);
        auto itr = _targets.find(id);
        Require(itr != _targets.end(), "Unknown actor: " + id);
        Map* map = sMapMgr->FindMap(itr->second.map, itr->second.instance);
        Creature* creature = map ? map->GetCreature(itr->second.guid) : nullptr;
        Require(creature != nullptr, "Creature disappeared: " + id);
        return creature;
    }

    static bool IsLivingSummonOf(Player* player, Creature* creature)
    {
        ObjectGuid const owner = player->GetGUID();
        return creature->IsAlive() && (creature->GetOwnerGUID() == owner || creature->GetCreatorGUID() == owner ||
                (creature->ToTempSummon() && creature->ToTempSummon()->GetSummonerGUID() == owner))
            && player->InSamePhase(creature);
    }

    Creature* GetOwnedCreature(Player* player, uint32 entry)
    {
        std::list<Creature*> creatures;
        player->GetCreatureListWithEntryInGrid(creatures, entry, 100.0f);
        for (Creature* creature : creatures)
            if (creature->IsAlive() && creature->GetOwnerGUID() == player->GetGUID()
                && player->InSamePhase(creature))
                return creature;

        return nullptr;
    }

    std::vector<Creature*> GetOwnedCreaturesSorted(Player* player, uint32 entry)
    {
        std::list<Creature*> listed;
        player->GetCreatureListWithEntryInGrid(listed, entry, 100.0f);
        std::vector<Creature*> creatures;
        for (Creature* creature : listed)
            if (IsLivingSummonOf(player, creature))
                creatures.push_back(creature);
        std::sort(creatures.begin(), creatures.end(), [](Creature const* left, Creature const* right)
        {
            return left->GetGUID().GetRawValue() < right->GetGUID().GetRawValue();
        });
        return creatures;
    }

    static AscensionWildcard::Slot WildcardSlot(Player const* player, uint32 slot)
    {
        std::vector<AscensionWildcard::Slot> const slots = AscensionWildcard::Slots(player);
        Require(slot < slots.size() && slots[slot].EntryId, "The actor has no Wildcard entry in that slot");
        return slots[slot];
    }

    static uint32 WildcardSpell(AscensionWildcard::Slot const& slot)
    {
        auto const& entries = AscensionWildcard::LoadedTables().Entries;
        auto const entry = std::find_if(entries.begin(), entries.end(),
            [&slot](AscensionWildcard::Entry const& candidate) { return candidate.EntryId == slot.EntryId; });
        return entry != entries.end() && slot.Rank <= entry->RankSpells.size() ? entry->RankSpells[slot.Rank - 1] : 0;
    }

    static uint32 LowestCollectedCard(Player const* player, uint32 type)
    {
        auto const& tables = AscensionWildcard::LoadedTables();
        std::vector<AscensionWildcard::Slot> const slots = AscensionWildcard::Slots(player);
        AscensionWildcard::CardCollection const collection = AscensionWildcard::Collection(player);
        uint32 lowest = 0;
        uint32 lowestLevel = std::numeric_limits<uint32>::max();
        for (uint32 card : collection.Collected)
        {
            auto const info = tables.Cards.find(card);
            if (info == tables.Cards.end() || info->second.Type != type)
                continue;
            uint32 const entryId = info->second.EntryId;
            auto const entry = std::find_if(tables.Entries.begin(), tables.Entries.end(),
                [entryId](AscensionWildcard::Entry const& candidate) { return candidate.EntryId == entryId; });
            bool const known = std::any_of(slots.begin(), slots.end(),
                [entryId](AscensionWildcard::Slot const& slot) { return slot.EntryId == entryId; });
            if (entry == tables.Entries.end() || known || entry->MinLevel > lowestLevel ||
                (entry->MinLevel == lowestLevel && card > lowest))
                continue;
            lowest = card;
            lowestLevel = entry->MinLevel;
        }
        Require(lowest != 0, "The actor has collected no usable skill card of that type");
        return lowest;
    }

    static std::string BuybackGuid(Player* player, uint32 entry)
    {
        for (uint32 slot = BUYBACK_SLOT_START; slot < BUYBACK_SLOT_END; ++slot)
            if (Item* item = player->GetItemFromBuyBackSlot(slot); item && item->GetEntry() == entry)
                return item->GetGUID().ToString();

        throw std::runtime_error("No bought-back item of entry " + std::to_string(entry));
    }

    std::vector<ByteBuffer> SentAddonFieldUpdates(Player const* player, Tree const& step, uint32 field) const
    {
        std::vector<ByteBuffer> matching;
        auto const& payloads = _actors.at(step.get<std::string>("actor")).extensionPayloads;
        auto const updates = payloads.find(AscensionQuestLog::UpdateObjectAddonOpcode);
        if (updates == payloads.end())
            return matching;

        for (auto const& update : updates->second)
        {
            if (update.size() != 16)
                continue;

            ByteBuffer fields;
            fields.append(reinterpret_cast<uint8 const*>(update.data()), update.size());
            if (fields.read<uint64>() == player->GetGUID().GetRawValue() && fields.read<uint32>() == field)
                matching.push_back(std::move(fields));
        }
        return matching;
    }

    template <typename Value>
    double SentAddonField(Player const* player, Tree const& step, uint32 field) const
    {
        auto const& latest = _actors.at(step.get<std::string>("actor")).latestAddonFields;
        auto const found = latest.find({ player->GetGUID().GetRawValue(), field });
        if (found == latest.end())
            return -1.0;
        return double(std::bit_cast<Value>(found->second));
    }

    double SentQuestLogField(Player const* player, Tree const& step, uint32 firstField) const
    {
        uint16 const slot = player->FindQuestSlot(step.get<uint32>("quest"));
        Require(slot < NATIVE_QUEST_LOG_SIZE, "The quest is not in the quest log");
        return SentAddonField<uint32>(player, step, firstField + slot);
    }

    ObjectGuid ActorGuid(std::string const& id) const
    {
        if (auto actor = _actors.find(id); actor != _actors.end())
            return actor->second.guid;
        auto target = _targets.find(id);
        Require(target != _targets.end(), "Unknown actor: " + id);
        return target->second.guid;
    }

    std::vector<ObjectGuid> ActorGuids(Tree const& step, std::string const& field) const
    {
        std::vector<ObjectGuid> guids;
        if (auto actors = step.get_child_optional(field))
            for (auto const& [key, id] : *actors)
                guids.push_back(ActorGuid(id.get_value<std::string>()));
        return guids;
    }

    CoAGameplay::TimelineFilter TimelineFilterFor(Tree const& step) const
    {
        CoAGameplay::TimelineFilter filter;
        filter.kind = TimelineEventKindNamed(step.get<std::string>("event"));
        if (auto spell = step.get_optional<uint32>("spell"))
            filter.spell = *spell;
        if (auto entry = step.get_optional<uint32>("source_entry"))
            filter.sourceEntry = *entry;
        if (auto state = step.get_optional<std::string>("state"))
        {
            Require(filter.kind == CoAGameplay::TimelineEventKind::BossState, "Timeline state needs boss_state");
            filter.value = uint32(EncounterStateNamed(*state));
        }
        filter.targets = ActorGuids(step, "target_actors");
        filter.excludedTargets = ActorGuids(step, "exclude_target_actors");
        return filter;
    }

    double MeasureTimeline(std::string const& metric, Tree const& step) const
    {
        Require(EncounterActive(), "Timeline metrics need encounter_start");
        CoAGameplay::TimelineFilter const filter = TimelineFilterFor(step);
        CoAGameplay::Timeline const& timeline = TimelineRecorder::Get();
        double const missing = std::numeric_limits<double>::quiet_NaN();
        if (metric == "timeline_count")
            return timeline.Count(filter);
        if (metric == "timeline_first_ms")
        {
            std::optional<int64> const first = timeline.FirstMs(filter);
            return first ? double(*first) : missing;
        }
        std::vector<uint64> const intervals = timeline.Intervals(filter);
        if (intervals.empty())
            return missing;
        if (metric == "timeline_interval_min_ms")
            return double(*std::min_element(intervals.begin(), intervals.end()));
        if (metric == "timeline_interval_max_ms")
            return double(*std::max_element(intervals.begin(), intervals.end()));
        Require(metric == "timeline_interval_median_ms", "Unknown metric: " + metric);
        return Median(intervals);
    }

    double MeasureEventTimes(std::string const& metric, Tree const& step)
    {
        Actor const& actor = _actors.at(step.get<std::string>("actor"));
        Require(!actor.guid.IsEmpty(), "Event time metrics need a player actor");
        std::string const stream = step.get<std::string>("stream");
        bool const melee = stream == "melee_hit";
        Require(melee || stream == "spell_damage" || stream == "spell_heal" || stream == "spell_energize",
            "Unknown event stream: " + stream);
        uint32 const spell = step.get<uint32>("spell", 0);
        Require(melee == !spell, "Spell event streams need a spell and melee_hit takes none");
        ObjectGuid caster = actor.guid;
        if (auto id = step.get_optional<std::string>("caster"))
        {
            Require(!melee, "melee_hit records the actor's own swings");
            caster = GetUnit(*id)->GetGUID();
        }
        ObjectGuid target;
        if (auto id = step.get_optional<std::string>("target"))
        {
            Require(!melee, "melee_hit events carry no target");
            target = GetUnit(*id)->GetGUID();
        }
        auto const critical = step.get_optional<bool>("critical");
        Require(!critical || stream != "spell_energize", "Energize events carry no critical flag");
        auto const hand = step.get_optional<uint32>("hand");
        Require(!hand || (melee && *hand < 2), "hand selects main hand or off hand melee hits");

        std::optional<uint64> since;
        if (auto sinceSpell = step.get_optional<uint32>("since_spell"))
        {
            for (SpellCastEvent const& cast : actor.spellCasts)
                if (cast.spell == *sinceSpell && cast.caster == caster)
                    since = cast.atMs;
            if (!since)
                return std::numeric_limits<double>::quiet_NaN();
        }
        Require(since || metric != "event_first_ms", "event_first_ms needs since_spell");

        auto const matches = [&](ObjectGuid eventCaster, ObjectGuid eventTarget, uint32 eventSpell)
        {
            return eventCaster == caster && eventSpell == spell && (!target || eventTarget == target);
        };
        std::vector<uint64> stamps;
        if (stream == "spell_damage")
        {
            for (SpellDamageEvent const& event : actor.spellDamage)
                if (matches(event.caster, event.target, event.spell) && (!critical || event.critical == *critical))
                    stamps.push_back(event.atMs);
        }
        else if (stream == "spell_heal")
        {
            for (SpellHealEvent const& event : actor.spellHeals)
                if (matches(event.caster, event.target, event.spell) && (!critical || event.critical == *critical))
                    stamps.push_back(event.atMs);
        }
        else if (stream == "spell_energize")
        {
            for (SpellEnergizeEvent const& event : actor.spellEnergizes)
                if (matches(event.caster, event.target, event.spell))
                    stamps.push_back(event.atMs);
        }
        else
        {
            for (MeleeHitEvent const& hit : actor.meleeHits)
                if ((!hand || hit.hand == *hand)
                    && (!critical || ((hit.hitInfo & HITINFO_CRITICALHIT) != 0) == *critical))
                    stamps.push_back(hit.atMs);
        }

        CoAGameplay::EventTimes const times = CoAGameplay::TimesFrom(stamps, since);
        double const missing = std::numeric_limits<double>::quiet_NaN();
        if (metric == "event_first_ms")
            return times.firstMs ? double(*times.firstMs) : missing;
        if (times.intervals.empty())
            return missing;
        if (metric == "event_interval_min_ms")
            return double(*std::min_element(times.intervals.begin(), times.intervals.end()));
        if (metric == "event_interval_max_ms")
            return double(*std::max_element(times.intervals.begin(), times.intervals.end()));
        Require(metric == "event_interval_median_ms", "Unknown metric: " + metric);
        return Median(times.intervals);
    }

    std::string TimelineTargetName(ObjectGuid guid) const
    {
        if (guid.IsEmpty())
            return "";
        for (auto const& [id, actor] : _actors)
            if (actor.guid == guid)
                return id;
        for (auto const& [id, target] : _targets)
            if (target.guid == guid)
                return id;
        return guid.ToString();
    }

    Tree DescribeTimeline() const
    {
        Tree events;
        for (CoAGameplay::TimelineEvent const& event : TimelineRecorder::Get().Events())
        {
            Tree entry;
            entry.put("at_ms", event.atMs);
            entry.put("event", TimelineEventName(event.kind));
            entry.put("source_entry", event.sourceEntry);
            entry.put("spell", event.spell);
            entry.put("target", TimelineTargetName(event.target));
            entry.put("value", event.value);
            if (event.kind == CoAGameplay::TimelineEventKind::AuraStack)
                entry.put("previous", event.previous);
            events.push_back({ "", entry });
        }
        return events;
    }

    double ListedInstanceBinds(Tree const& step) const
    {
        auto const& payloads = _actors.at(step.get<std::string>("actor")).extensionPayloads;
        auto const answers = payloads.find(uint16(SMSG_QUERY_INSTANCE_BINDS_RESULT));
        Require(answers != payloads.end() && !answers->second.empty(), "No instance bind answer was received");
        std::string const& answer = answers->second.back();
        std::size_t const end = answer.find('\0');
        Require(end != std::string::npos, "The instance bind answer has no result string");
        if (answer.compare(0, end, "QUERY_INSTANCE_BINDS_OK"))
            return -1;

        ByteBuffer binds;
        binds.append(reinterpret_cast<uint8 const*>(answer.data()) + end + 1, answer.size() - end - 1);
        uint32 const count = binds.read<uint32>();
        Require(binds.size() == sizeof(uint32) + std::size_t(count) * 3 * sizeof(uint32),
            "The instance bind answer does not hold its count of binds");
        auto const map = step.get_optional<uint32>("id");
        uint32 listed = 0;
        for (uint32 index = 0; index < count; ++index)
        {
            binds.read_skip<uint32>();
            uint32 const bindMap = binds.read<uint32>();
            binds.read_skip<uint32>();
            listed += !map || bindMap == *map;
        }
        return listed;
    }

    static uint32 StabledPetNumber(Player* player, uint32 slot)
    {
        PetStable const* stable = player->GetPetStable();
        Require(stable && slot < stable->StabledPets.size() && stable->StabledPets[slot],
            "No stabled pet in stable slot " + std::to_string(slot));
        return stable->StabledPets[slot]->PetNumber;
    }

    static Battleground* InvitedBattleground(Player* player)
    {
        if (Battleground* battleground = FindInvitedBattleground(player))
            return battleground;

        throw std::runtime_error("Packet invited battleground type requires a battleground invitation");
    }

    static Battleground* FindInvitedBattleground(Player* player)
    {
        for (uint32 slot = 0; slot < PLAYER_MAX_BATTLEGROUND_QUEUES; ++slot)
        {
            BattlegroundQueueTypeId const queueType = player->GetBattlegroundQueueTypeId(slot);
            if (queueType == BATTLEGROUND_QUEUE_NONE)
                continue;

            GroupQueueInfo info;
            if (sBattlegroundMgr->GetBattlegroundQueue(queueType).GetPlayerGroupInfoData(player->GetGUID(), &info)
                && info.IsInvitedToBGInstanceGUID)
                if (Battleground* battleground =
                    sBattlegroundMgr->GetBattleground(info.IsInvitedToBGInstanceGUID, BATTLEGROUND_TYPE_NONE))
                    return battleground;
        }

        return nullptr;
    }

    Object* GetQuestGiver(Player* player, Tree const& step)
    {
        if (auto const item = step.get_optional<uint32>("item"))
            return player->GetItemByEntry(*item);

        if (auto const entry = step.get_optional<uint32>("gameobject"))
        {
            std::list<GameObject*> objects;
            player->GetGameObjectListWithEntryInGrid(objects, *entry, 20.0f);
            for (GameObject* object : objects)
                if (object->IsInWorld() && player->InSamePhase(object))
                    return object;

            return nullptr;
        }

        return GetGiver(player, step.get<uint32>("entry"));
    }

    Creature* GetGiver(Player* player, uint32 entry)
    {
        if (Creature* owned = GetOwnedCreature(player, entry))
            return owned;

        std::list<Creature*> creatures;
        player->GetCreatureListWithEntryInGrid(creatures, entry, 30.0f);
        for (Creature* creature : creatures)
            if (creature->IsAlive() && player->InSamePhase(creature))
                return creature;

        return nullptr;
    }

    bool TargetsSettled() const
    {
        return std::ranges::none_of(_targets, [](auto const& entry)
        {
            Target const& target = entry.second;
            Map* map = sMapMgr->FindMap(target.map, target.instance);
            Creature* creature = map ? map->GetCreature(target.guid) : nullptr;
            return creature && creature->IsInEvadeMode();
        });
    }

    void CreateTargets()
    {
        if (auto creatures = _scenario.get_child_optional("creatures"))
        {
            Require(creatures->size() <= MaximumCreatures, "Too many creatures");
            for (auto const& entry : *creatures)
            {
                Tree const& definition = entry.second;
                std::string id = definition.get<std::string>("id");
                std::string owner = definition.get<std::string>("owner");
                Require(!_actors.count(id) && !_targets.count(id), "Duplicate actor id");
                Player* player = GetPlayer(owner);
                Position position = player->GetPosition();
                if (definition.get_optional<float>("dx") || definition.get_optional<float>("dy"))
                {
                    position.m_positionX += definition.get<float>("dx", 0.0f);
                    position.m_positionY += definition.get<float>("dy", 0.0f);
                }
                else
                    position.m_positionX += definition.get<float>("distance", 3);
                TempSummon* creature = player->SummonCreature(definition.get<uint32>("entry"), position);
                Require(creature != nullptr, "Could not summon fixture creature: " + id);
                _targets.emplace(id, Target{ creature->GetMapId(), creature->GetInstanceId(), creature->GetGUID() });
                creature->SetPhaseMask(_phase, true);
                creature->SetReactState(REACT_PASSIVE);
                creature->SetRegeneratingHealth(false);
                creature->SetFaction(definition.get<uint32>("faction", 14));
                creature->SetLevel(uint8(definition.get<uint32>("level", 80)));
                if (definition.get<bool>("min_level_armor", false))
                {
                    CreatureTemplate const* info = creature->GetCreatureTemplate();
                    uint8 const lowest = std::min(info->minlevel, info->maxlevel);
                    CreatureBaseStats const* stats = sObjectMgr->GetCreatureBaseStats(lowest, info->unit_class);
                    creature->SetStatFlatModifier(UNIT_MOD_ARMOR, BASE_VALUE, stats->GenerateArmor(info));
                }
                uint32 const health = definition.get<uint32>("health", 100000);
                creature->SetStatFlatModifier(UNIT_MOD_HEALTH, BASE_VALUE, float(health));
                creature->SetMaxHealth(health);
                creature->SetHealth(creature->GetMaxHealth());
                creature->ResetPlayerDamageReq();
                creature->CombatStop(true, true);
                if (CreatureAI* ai = creature->AI(); ai && ai->IsEngaged())
                    ai->EnterEvadeMode();
                uint32 const reaction = definition.get<uint32>("reaction", REACT_PASSIVE);
                Require(reaction <= REACT_AGGRESSIVE, "Fixture reaction outside valid range");
                creature->SetReactState(ReactStates(reaction));
                if (definition.get<bool>("stationary", false))
                {
                    creature->SetUnitFlag(UNIT_FLAG_DISABLE_MOVE);
                    creature->StopMoving();
                    creature->GetMotionMaster()->MoveIdle();
                }
                if (auto bonus = definition.get_optional<float>("spell_hit_bonus"))
                    creature->m_modSpellHitChance = *bonus;
                if (auto bonus = definition.get_optional<float>("melee_hit_bonus"))
                    creature->m_modMeleeHitChance = *bonus;
                if (definition.get<bool>("face_caster", false))
                {
                    float const angle = creature->GetAngle(player);
                    creature->SetOrientation(angle);
                    creature->SetFacingToObject(player);
                    creature->SetHomePosition(creature->GetPositionX(), creature->GetPositionY(),
                        creature->GetPositionZ(), angle);
                }
            }
        }
        _targetsCreated = true;
    }

    double Measure(Tree const& step)
    {
        if (std::string const requested = step.get<std::string>("metric"); requested.starts_with("timeline_"))
            return MeasureTimeline(requested, step);
        else if (requested.starts_with("event_"))
            return MeasureEventTimes(requested, step);
        else if (requested == "placement_audit_spawns" || requested == "placement_audit_anomalies"
            || requested == "placement_audit_event_spawns")
        {
            Require(_placementAudit.has_value(), "Placement audit metric needs an earlier placement_audit");
            if (requested == "placement_audit_spawns")
                return _placementAudit->spawns;
            return requested == "placement_audit_anomalies" ? _placementAudit->anomalies : _placementAudit->eventLinked;
        }
        Unit* unit = GetUnit(step.get<std::string>("actor"));
        std::string metric = step.get<std::string>("metric");
        if (metric == "spell_hit_chance")
            return unit->m_modSpellHitChance;
        uint32 spell = step.get<uint32>("spell", 0);
        if (metric == "creature_cast_result")
        {
            auto const found = _creatureCastResults.find({ step.get<std::string>("actor"), spell });
            return found == _creatureCastResults.end() ? -1.0 : double(found->second);
        }
        if (metric == "victim")
            return unit->GetVictim() == GetUnit(step.get<std::string>("target")) ? 1.0 : 0.0;
        if (metric == "unit_target")
            return unit->GetTarget() == GetUnit(step.get<std::string>("target"))->GetGUID() ? 1.0 : 0.0;
        if (metric == "has_redirects")
            return unit->GetThreatMgr().HasRedirects() ? 1.0 : 0.0;
        if (metric == "player_name")
            return unit->GetName() == step.get<std::string>("name") ? 1.0 : 0.0;
        if (metric == "race")
            return unit->getRace();
        if (metric == "faction")
            return unit->GetFaction();
        if (metric == "name_lookup")
        {
            std::string name = step.get<std::string>("name");
            return normalizePlayerName(name) && ObjectAccessor::FindPlayerByName(name) == unit &&
                sCharacterCache->GetCharacterGuidByName(name) == unit->GetGUID() ? 1.0 : 0.0;
        }
        if (metric == "health")
            return unit->GetHealth();
        if (metric == "health_pct")
            return unit->GetHealthPct();
        if (metric == "max_health")
            return unit->GetMaxHealth();
        if (metric == "mana_regen" || metric == "mana_regen_interrupted")
        {
            Require(unit->IsPlayer(), "Mana regeneration rate needs a player");
            uint16 field = metric == "mana_regen" ? UNIT_FIELD_POWER_REGEN_FLAT_MODIFIER :
                UNIT_FIELD_POWER_REGEN_INTERRUPTED_FLAT_MODIFIER;
            return unit->GetFloatValue(field + AsUnderlyingType(POWER_MANA));
        }
        if (metric == "sent_mana_regen" || metric == "sent_mana_regen_interrupted")
        {
            Require(unit->IsPlayer(), "Sent mana regeneration rate needs a player");
            Actor& actor = _actors.at(step.get<std::string>("actor"));
            uint16 field = metric == "sent_mana_regen" ? UNIT_FIELD_POWER_REGEN_FLAT_MODIFIER :
                UNIT_FIELD_POWER_REGEN_INTERRUPTED_FLAT_MODIFIER;
            auto itr = actor.unitValues.find(unit->GetGUID().GetRawValue());
            if (itr == actor.unitValues.end() || !itr->second.count(field))
                return -1;
            return std::bit_cast<float>(itr->second.at(field));
        }
        if (metric == "resting")
        {
            Require(unit->IsPlayer(), "Resting state needs a player");
            return unit->ToPlayer()->HasPlayerFlag(PLAYER_FLAGS_RESTING);
        }
        if (metric == "track_creature_type")
        {
            Require(unit->IsPlayer(), "Creature tracking needs a player");
            uint32 type = step.get<uint32>("id");
            Require(type >= 1 && type <= 32, "Invalid creature type");
            return unit->HasFlag(PLAYER_TRACK_CREATURES, uint32(1) << (type - 1));
        }
        if (metric == "free_for_all_pvp")
        {
            Require(unit->IsPlayer(), "Free-for-all PvP state needs a player");
            return unit->IsFFAPvP();
        }
        if (metric == "pvp_flagged")
            return unit->IsPvP();
        if (metric == "reaction_to")
            return double(unit->GetReactionTo(GetUnit(step.get<std::string>("target"))));
        if (metric == "creature_type")
            return unit->GetCreatureType();
        if (metric == "display_id")
            return unit->GetDisplayId();
        if (metric == "display_of_creature")
        {
            CreatureTemplate const* info = sObjectMgr->GetCreatureTemplate(step.get<uint32>("entry"));
            Require(info != nullptr, "Unknown creature entry in metric");
            return info->GetModelWithDisplayId(unit->GetDisplayId()) != nullptr;
        }
        if (metric == "target_entry")
        {
            Unit* target = ObjectAccessor::GetUnit(*unit, unit->GetTarget());
            return target ? target->GetEntry() : 0;
        }
        if (metric == "mount_display_id")
            return unit->GetMountID();
        if (metric == "vehicle_base_entry")
        {
            Unit const* base = unit->GetVehicleBase();
            return base ? base->GetEntry() : 0;
        }
        if (metric == "vehicle_passengers")
        {
            Vehicle const* vehicle = unit->GetVehicleKit();
            if (!vehicle)
                return 0;
            auto const target = step.get_optional<std::string>("target");
            ObjectGuid const wanted = target ? GetUnit(*target)->GetGUID() : ObjectGuid::Empty;
            return double(std::ranges::count_if(vehicle->Seats, [&](auto const& seat)
            {
                return !seat.second.IsEmpty() && (!target || seat.second.Passenger.Guid == wanted);
            }));
        }
        if (metric == "can_fly")
            return unit->CanFly();
        if (metric == "unit_scale")
            return double(unit->GetObjectScale());
        if (metric == "combat_reach")
            return double(unit->GetCombatReach());
        if (metric == "power" || metric == "max_power" || metric == "pet_power" || metric == "pet_max_power")
        {
            if (metric == "pet_power" || metric == "pet_max_power")
            {
                Require(unit->IsPlayer(), "Pet power query needs a player");
                unit = unit->ToPlayer()->GetPet();
                Require(unit != nullptr, "Pet power query needs a current pet");
            }
            uint32 power = step.get<uint32>("power", POWER_MANA);
            Require(power < MAX_POWERS, "Invalid power index");
            return metric == "power" || metric == "pet_power" ?
                unit->GetPower(Powers(power)) : unit->GetMaxPower(Powers(power));
        }
        if (metric == "respawn_remaining")
        {
            Creature* creature = unit->ToCreature();
            Require(creature != nullptr, "Respawn metric needs a creature");
            return std::max<time_t>(0, creature->GetRespawnTime() - GameTime::GetGameTime().count());
        }
        if (metric == "alive")
            return unit->IsAlive();
        if (metric == "lootable")
            return unit->HasDynamicFlag(UNIT_DYNFLAG_LOOTABLE);
        if (metric == "map_id")
            return unit->GetMapId();
        if (metric == "spell_power_cost")
        {
            SpellInfo const* info = sSpellMgr->GetSpellInfo(spell);
            Require(info != nullptr, "Power cost observation needs a valid spell");
            return info->CalcPowerCost(unit, info->GetSchoolMask());
        }
        if (metric == "spell_effect_kind" || metric == "spell_effect_misc")
        {
            SpellInfo const* info = sSpellMgr->GetSpellInfo(spell);
            uint32 const effect = step.get<uint32>("effect", 0);
            Require(info && effect < MAX_SPELL_EFFECTS, "Spell effect observation needs a valid spell and slot");
            return metric == "spell_effect_kind" ? double(info->Effects[effect].Effect)
                : double(info->Effects[effect].MiscValue);
        }
        if (metric == "movie_exists")
            return sMovieStore.LookupEntry(step.get<uint32>("id")) != nullptr;
        if (metric == "position_o")
            return unit->GetOrientation();
        if (metric == "avoidance_samples")
        {
            Unit* target = GetUnit(step.get<std::string>("target"));
            uint32 const probe = step.get<uint32>("id") - 1;
            Require(probe <= 6, "Unknown native avoidance probe");
            SpellInfo const* info = sSpellMgr->GetSpellInfo(step.get<uint32>("spell", 78));
            Require(info != nullptr, "Avoidance probe spell missing");
            uint32 count = 0;
            for (uint32 sample = 0; sample < 512; ++sample)
            {
                if (probe <= 3)
                {
                    MeleeHitOutcome const outcome = unit->RollMeleeOutcomeAgainst(target, BASE_ATTACK, 0,
                        probe == 3 ? 20000 : 0, probe == 0 ? 20000 : 0,
                        probe == 1 ? 20000 : 0, probe == 2 ? 20000 : 0);
                    MeleeHitOutcome const expected = probe == 0 ? MELEE_HIT_DODGE
                        : probe == 1 ? MELEE_HIT_PARRY : probe == 2 ? MELEE_HIT_BLOCK : MELEE_HIT_MISS;
                    count += outcome == expected;
                }
                else if (probe == 4)
                {
                    SpellMissInfo const outcome = unit->MeleeSpellHitResult(target, info);
                    count += outcome == SPELL_MISS_DODGE || outcome == SPELL_MISS_PARRY || outcome == SPELL_MISS_BLOCK;
                }
                else if (probe == 6)
                    count += unit->MagicSpellHitResult(target, info) == SPELL_MISS_DEFLECT;
                else
                    count += unit->isSpellBlocked(target, info);
            }
            return count;
        }
        if (metric == "position_x")
            return unit->GetPositionX();
        if (metric == "position_y")
            return unit->GetPositionY();
        if (metric == "position_z")
            return unit->GetPositionZ();
        if (metric == "object_scale")
            return unit->GetObjectScale();
        if (metric == "combat")
            return unit->IsInCombat();
        if (metric == "can_attack")
        {
            Player* owner = unit->ToPlayer();
            Unit* attacker = unit;
            if (step.get<bool>("pet", false))
                attacker = owner ? owner->GetGuardianPet() : nullptr;
            if (auto entry = step.get_optional<uint32>("owned_entry"))
                attacker = owner ? GetOwnedCreature(owner, *entry) : nullptr;
            Require(attacker != nullptr, "Attack check needs a present attacker");
            auto spell = step.get_optional<uint32>("spell");
            return attacker->IsValidAttackTarget(GetUnit(step.get<std::string>("target")),
                spell ? sSpellMgr->GetSpellInfo(*spell) : nullptr);
        }
        if (metric == "channel_object_entry")
        {
            ObjectGuid const channelObject = unit->GetGuidValue(UNIT_FIELD_CHANNEL_OBJECT);
            return channelObject.IsEmpty() || channelObject == unit->GetGUID() ? 0.0 : double(channelObject.GetEntry());
        }
        if (metric == "casting")
            return unit->IsNonMeleeSpellCast(false);
        if (metric == "moving")
            return unit->isMoving();
        if (metric == "spline_remaining_ms")
            return unit->movespline->Finalized() ? 0 : std::max(0, unit->movespline->timeElapsed());
        if (metric == "spline_speed")
            return unit->movespline->Finalized() ? 0.0 : unit->movespline->Velocity();
        if (metric == "water_walk")
            return unit->HasWaterWalkAura();
        if (metric == "in_water")
            return unit->IsInWater();
        if (metric == "terrain_in_water")
            return unit->GetMap()->IsInWater(unit->GetPhaseMask(), unit->GetPositionX(), unit->GetPositionY(),
                unit->GetPositionZ(), unit->GetCollisionHeight());
        if (metric == "ground_height")
            return unit->GetMap()->GetHeight(unit->GetPhaseMask(), unit->GetPositionX(), unit->GetPositionY(),
                MAX_HEIGHT);
        if (metric == "forced_forward")
            return unit->HasUnitFlag2(UNIT_FLAG2_FORCE_MOVEMENT);
        if (metric == "cast_pushback_ms")
        {
            Require(unit->IsPlayer(), "Cast pushback observation needs a player");
            return double(_actors.at(step.get<std::string>("actor")).castPushbackMs);
        }
        if (metric == "distance_2d")
            return unit->GetExactDist2d(GetUnit(step.get<std::string>("target")));
        if (metric == "point_distance_2d")
            return unit->GetExactDist2d(step.get<float>("x"), step.get<float>("y"));
        if (metric == "point_line_of_sight")
        {
            Require(sWorld->getBoolConfig(CONFIG_VMAP_ENABLE_LOS)
                && VMAP::VMapFactory::createOrGetVMapMgr()->isLineOfSightCalcEnabled(), "VMap line of sight is disabled");
            return unit->IsWithinLOS(step.get<float>("x"), step.get<float>("y"), step.get<float>("z")) ? 1.0 : 0.0;
        }
        if (metric == "cast_remaining_ms")
        {
            for (CurrentSpellTypes type : {CURRENT_GENERIC_SPELL, CURRENT_CHANNELED_SPELL})
                if (Spell* current = unit->GetCurrentSpell(type))
                    if (current->GetSpellInfo()->Id == spell && current->getState() != SPELL_STATE_FINISHED)
                        return std::max(0, current->GetCastTimeRemaining());
            return 0;
        }
        if (metric == "xp" || metric == "next_level_xp" || metric == "skill_value" || metric == "skill_maximum" ||
            metric == "skill_bonus")
        {
            Player* player = unit->ToPlayer();
            Require(player != nullptr, "XP/skill metric needs a player");
            if (metric == "skill_value")
                return player->GetPureSkillValue(step.get<uint32>("skill"));
            if (metric == "skill_maximum")
                return player->GetPureMaxSkillValue(step.get<uint32>("skill"));
            if (metric == "skill_bonus")
            {
                uint32 const skill = step.get<uint32>("skill");
                Require(player->HasSkill(skill), "Skill bonus needs a known skill line");
                return player->GetSkillPermBonusValue(skill) + player->GetSkillTempBonusValue(skill);
            }
            return player->GetUInt32Value(metric == "xp" ? PLAYER_XP : PLAYER_NEXT_LEVEL_XP);
        }
        if (metric == "level")
            return unit->GetLevel();
        if (metric == "lfg_dungeon_disabled")
        {
            lfg::LFGDungeonData const* dungeon = sLFGMgr->GetLFGDungeon(step.get<uint32>("dungeon"));
            Require(dungeon != nullptr, "LFG disable metric needs a known dungeon");
            return sLFGMgr->IsDungeonDisabled(dungeon->map, Difficulty(dungeon->difficulty)) ? 1 : 0;
        }
        if (metric == "lfg_lock_status")
        {
            Require(unit->IsPlayer(), "LFG lock metric needs a player");
            lfg::LFGDungeonData const* dungeon = sLFGMgr->GetLFGDungeon(step.get<uint32>("dungeon"));
            Require(dungeon != nullptr, "LFG lock metric needs a known dungeon");
            lfg::LfgLockMap const& locks = sLFGMgr->GetLockedDungeons(unit->GetGUID());
            auto const found = locks.find(dungeon->Entry());
            return found != locks.end() ? double(found->second) : 0;
        }
        if (metric == "lfg_state")
        {
            Require(unit->IsPlayer(), "LFG state needs a player");
            return double(sLFGMgr->GetState(unit->GetGUID()));
        }
        if (metric == "lfg_selected_dungeon_count")
        {
            Require(unit->IsPlayer(), "LFG selected dungeons need a player");
            return double(sLFGMgr->GetSelectedDungeons(unit->GetGUID()).size());
        }
        if (metric == "lfg_selected_dungeon")
        {
            Require(unit->IsPlayer(), "LFG selected dungeons need a player");
            return sLFGMgr->GetSelectedDungeons(unit->GetGUID()).contains(step.get<uint32>("dungeon")) ? 1 : 0;
        }
        if (metric == "lfg_need_allowed")
        {
            Player* player = unit->ToPlayer();
            Require(player != nullptr, "LFG Need metric needs a player");
            ItemTemplate const* item = sObjectMgr->GetItemTemplate(step.get<uint32>("item"));
            Require(item != nullptr, "LFG Need metric needs a known item");
            return player->CanRollForItemInLFG(item, player) == EQUIP_ERR_OK ? 1 : 0;
        }
        if (metric == "item_usable")
        {
            Player* player = unit->ToPlayer();
            Require(player != nullptr, "Item usability metric needs a player");
            ItemTemplate const* item = sObjectMgr->GetItemTemplate(step.get<uint32>("item"));
            Require(item != nullptr, "Item usability metric needs a known item");
            return player->CanUseItem(item) == EQUIP_ERR_OK ? 1 : 0;
        }
        if (metric == "battleground_status")
        {
            Player* player = unit->ToPlayer();
            Require(player != nullptr, "Battleground status metric needs a player");
            Battleground const* battleground = player->GetBattleground();
            return battleground ? double(battleground->GetStatus()) : -1;
        }
        if (metric == "arena_points")
        {
            Player* player = unit->ToPlayer();
            Require(player != nullptr, "Arena points metric needs a player");
            return player->GetArenaPoints();
        }
        if (metric == "in_arena")
        {
            Player* player = unit->ToPlayer();
            Require(player != nullptr, "Arena metric needs a player");
            return player->InArena() ? 1 : 0;
        }
        if (metric == "battleground_team" || metric == "team")
        {
            Player* player = unit->ToPlayer();
            Require(player != nullptr, "Team metric needs a player");
            if (metric == "team")
                return double(player->GetTeamId());
            return player->InBattleground() ? double(player->GetBgTeamId()) : -1;
        }
        if (metric == "arena_team_members" || metric == "arena_team_season_games" || metric == "arena_team_season_wins")
        {
            Player* player = unit->ToPlayer();
            Require(player != nullptr, "Arena team metric needs a player");
            uint32 slot = step.get<uint32>("slot");
            Require(slot < MAX_ARENA_SLOT, "Arena team metric needs an arena slot");
            ArenaTeam* team = sArenaTeamMgr->GetArenaTeamById(player->GetArenaTeamId(uint8(slot)));
            if (!team)
                return metric == "arena_team_members" ? 0 : -1;
            if (metric == "arena_team_members")
                return double(team->GetMembersSize());
            ArenaTeamStats const& stats = team->GetStats();
            return metric == "arena_team_season_games" ? stats.SeasonGames : stats.SeasonWins;
        }
        if (metric == "battleground_output_ratio")
        {
            Unit* subject = unit;
            if (auto entry = step.get_optional<uint32>("entry"))
            {
                Player* owner = unit->ToPlayer();
                Require(owner != nullptr, "Output ratio of an owned creature needs a player");
                subject = GetOwnedCreature(owner, *entry);
                Require(subject != nullptr, "Output ratio needs a present owned creature");
            }
            else if (step.get<bool>("pet", false))
            {
                Player* owner = unit->ToPlayer();
                Require(owner != nullptr, "Output ratio of a pet needs a player");
                subject = owner->GetPet();
                Require(subject != nullptr, "Output ratio needs a present pet");
            }
            return AscensionBattlegroundCatchUp::OutputRatio(subject);
        }
        if (metric == "scaled_output")
        {
            SpellInfo const* info = nullptr;
            if (spell)
            {
                info = sSpellMgr->GetSpellInfo(spell);
                Require(info != nullptr, "Scaled output needs a known spell");
            }
            return AscensionBattlegroundCatchUp::ScaledOutput(unit, GetUnit(step.get<std::string>("target")),
                step.get<uint32>("amount"), info, step.get<bool>("healing", false), step.get<bool>("absorb", false));
        }
        if (metric == "view_level")
            return GetUnit(step.get<std::string>("target"))->getLevelForTarget(unit);
        if (metric == "level_for_target" || metric == "reward_level_for_target" ||
            metric == "weapon_skill_for_target" || metric == "defense_skill_for_target")
        {
            Unit* other = GetUnit(step.get<std::string>("target"));
            if (metric == "level_for_target")
                return unit->getLevelForTarget(other);
            if (metric == "reward_level_for_target")
                return unit->getRewardLevelForTarget(other);
            if (metric == "defense_skill_for_target")
                return unit->GetDefenseSkillValue(other);
            uint32 const hand = step.get<uint32>("hand", 0);
            Require(hand <= RANGED_ATTACK, "Weapon skill metric needs hand 0, 1 or 2");
            return unit->GetWeaponSkillValue(WeaponAttackType(hand), other);
        }
        if (metric == "honor_points")
        {
            Player* player = unit->ToPlayer();
            Require(player != nullptr, "Honor metric needs a player");
            return player->GetHonorPoints();
        }
        if (metric == "sent_level" || metric == "sent_max_health" || metric == "sent_faction")
        {
            Actor& actor = _actors.at(step.get<std::string>("actor"));
            uint64 guid = GetUnit(step.get<std::string>("target"))->GetGUID().GetRawValue();
            uint16 field = metric == "sent_level" ? UNIT_FIELD_LEVEL :
                metric == "sent_faction" ? UNIT_FIELD_FACTIONTEMPLATE : UNIT_FIELD_MAXHEALTH;
            auto itr = actor.unitValues.find(guid);
            if (itr == actor.unitValues.end() || !itr->second.count(field))
                return 0;
            return itr->second.at(field);
        }
        if (metric == "sent_free_for_all_pvp")
        {
            Actor& actor = _actors.at(step.get<std::string>("actor"));
            auto itr = actor.unitValues.find(GetUnit(step.get<std::string>("target"))->GetGUID().GetRawValue());
            if (itr == actor.unitValues.end() || !itr->second.count(UNIT_FIELD_BYTES_2))
                return -1;
            return (itr->second.at(UNIT_FIELD_BYTES_2) >> 8) & UNIT_BYTE2_FLAG_FFA_PVP ? 1 : 0;
        }
        if (metric == "sent_visible_item")
        {
            uint32 slot = step.get<uint32>("slot");
            Require(slot < EQUIPMENT_SLOT_END, "Equipment observation needs a slot from 0 through 18");
            Actor& actor = _actors.at(step.get<std::string>("actor"));
            auto itr = actor.unitValues.find(GetUnit(step.get<std::string>("target"))->GetGUID().GetRawValue());
            uint16 const field = PLAYER_VISIBLE_ITEM_1_ENTRYID + slot * 2;
            if (itr == actor.unitValues.end() || !itr->second.count(field))
                return -1;
            return itr->second.at(field);
        }
        if (metric == "quest_query_scaled")
        {
            Actor& actor = _actors.at(step.get<std::string>("actor"));
            auto itr = actor.questQueryFlags.find(step.get<uint32>("quest"));
            if (itr == actor.questQueryFlags.end())
                return -1;
            return (itr->second & AscensionQuestLog::ScaledQuestFlag) ? 1 : 0;
        }
        if (metric == "quest_query_reward_choice")
        {
            Actor& actor = _actors.at(step.get<std::string>("actor"));
            auto itr = actor.questQueryFirstChoiceItem.find(step.get<uint32>("quest"));
            return itr == actor.questQueryFirstChoiceItem.end() ? -1 : int64(itr->second);
        }
        if (metric == "quest_query_text_contains")
        {
            Actor& actor = _actors.at(step.get<std::string>("actor"));
            auto itr = actor.questQueryResponse.find(step.get<uint32>("quest"));
            if (itr == actor.questQueryResponse.end())
                return -1;
            return itr->second.find(step.get<std::string>("text")) != std::string::npos ? 1 : 0;
        }
        if (metric == "quest_query_type")
        {
            Actor& actor = _actors.at(step.get<std::string>("actor"));
            auto itr = actor.questQueryResponse.find(step.get<uint32>("quest"));
            if (itr == actor.questQueryResponse.end() || itr->second.size() < QuestQueryTypeOffset + sizeof(uint32))
                return -1;
            uint32 type = 0;
            std::memcpy(&type, itr->second.data() + QuestQueryTypeOffset, sizeof(type));
            return int64(type);
        }
        if (metric == "quest_query_sort")
        {
            Actor& actor = _actors.at(step.get<std::string>("actor"));
            auto itr = actor.questQueryResponse.find(step.get<uint32>("quest"));
            if (itr == actor.questQueryResponse.end() || itr->second.size() < QuestQuerySortOffset + sizeof(int32))
                return -1;
            int32 sort = 0;
            std::memcpy(&sort, itr->second.data() + QuestQuerySortOffset, sizeof(sort));
            return int64(sort);
        }
        if (metric == "creature_query_rank")
        {
            Actor& actor = _actors.at(step.get<std::string>("actor"));
            auto itr = actor.creatureQueryRank.find(step.get<uint32>("entry"));
            return itr == actor.creatureQueryRank.end() ? -1 : int64(itr->second);
        }
        if (metric == "creature_query_quest_item")
        {
            Actor& actor = _actors.at(step.get<std::string>("actor"));
            auto itr = actor.creatureQueryQuestItems.find(step.get<uint32>("entry"));
            if (itr == actor.creatureQueryQuestItems.end())
                return -1;
            uint32 const item = step.get<uint32>("item");
            return std::find(itr->second.begin(), itr->second.end(), item) != itr->second.end() ? 1 : 0;
        }
        if (metric == "client_cast_time_ms")
        {
            Actor& actor = _actors.at(step.get<std::string>("actor"));
            auto itr = actor.clientCastTimeMs.find(step.get<uint32>("spell"));
            return itr == actor.clientCastTimeMs.end() ? -1 : int64(itr->second);
        }
        if (metric == "spell_start_unit_target")
        {
            Actor& actor = _actors.at(step.get<std::string>("actor"));
            auto itr = actor.spellStartUnitTarget.find(step.get<uint32>("spell"));
            return itr == actor.spellStartUnitTarget.end() ? -1 : itr->second;
        }
        if (metric == "spell_start_mechanic_immune")
        {
            Actor& actor = _actors.at(step.get<std::string>("actor"));
            auto itr = actor.spellStartMechanicImmunity.find(step.get<uint32>("spell"));
            if (itr == actor.spellStartMechanicImmunity.end())
                return -1;
            if (itr->second < 0)
                return 0;
            return (itr->second & step.get<uint32>("mask")) != 0;
        }
        if (metric == "client_spell_targets")
        {
            Actor& actor = _actors.at(step.get<std::string>("actor"));
            auto itr = actor.clientSpellTargets.find(step.get<uint32>("spell"));
            return itr == actor.clientSpellTargets.end() ? -1 : int64(itr->second);
        }
        if (metric == "client_attributes")
        {
            Actor& actor = _actors.at(step.get<std::string>("actor"));
            auto itr = actor.clientAttributes.find(step.get<uint32>("spell"));
            return itr == actor.clientAttributes.end() ? -1 : int64(itr->second);
        }
        if (metric == "quest_offer_sent_xp")
        {
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            auto const found = actor.questOfferXP.find(step.get<uint32>("quest"));
            return found == actor.questOfferXP.end() ? -1 : int64(found->second);
        }
        if (metric == "quest_level" || metric == "quest_xp")
        {
            Player* player = unit->ToPlayer();
            Quest const* quest = sObjectMgr->GetQuestTemplate(step.get<uint32>("quest"));
            Require(player && quest, "Quest metric needs a player and an existing quest");
            return metric == "quest_level" ? player->GetQuestLevel(quest) : player->CalculateQuestRewardXP(quest);
        }
        if (metric == "stat")
        {
            uint32 stat = step.get<uint32>("stat");
            Require(stat < MAX_STATS, "Invalid stat index");
            return unit->GetStat(Stats(stat));
        }
        if (metric == "stat_exact")
        {
            uint32 stat = step.get<uint32>("stat");
            Require(stat < MAX_STATS, "Invalid stat index");
            Player* player = unit->ToPlayer();
            Require(player != nullptr, "stat_exact metric needs a player");
            return player->GetExactStatValue(Stats(stat));
        }
        if (metric == "attack_power" || metric == "ranged_attack_power")
            return unit->GetTotalAttackPowerValue(metric == "attack_power" ? BASE_ATTACK : RANGED_ATTACK);
        if (metric == "armor")
            return unit->GetArmor();
        if (metric == "item_armor_by_subclass")
        {
            uint32 subclass = step.get<uint32>("subclass");
            Player* player = unit->ToPlayer();
            Require(player != nullptr, "item_armor_by_subclass metric needs a player");
            return player->GetItemArmorBySubclass(subclass);
        }
        if (metric == "has_aura_state")
        {
            uint32 state = step.get<uint32>("aura_state");
            Unit* target = GetUnit(step.get<std::string>("target"));
            Require(target != nullptr, "aura_state metric needs a target");
            return target->HasAuraState(AuraStateType(state)) ? 1.0 : 0.0;
        }
        if (metric == "weapon_damage_min" || metric == "weapon_damage_max")
        {
            uint32 hand = step.get<uint32>("hand", BASE_ATTACK);
            Require(hand < MAX_ATTACK, "Invalid weapon damage hand");
            bool const minimum = metric == "weapon_damage_min";
            uint16 field = hand == BASE_ATTACK ? (minimum ? UNIT_FIELD_MINDAMAGE : UNIT_FIELD_MAXDAMAGE) :
                hand == OFF_ATTACK ? (minimum ? UNIT_FIELD_MINOFFHANDDAMAGE : UNIT_FIELD_MAXOFFHANDDAMAGE) :
                (minimum ? UNIT_FIELD_MINRANGEDDAMAGE : UNIT_FIELD_MAXRANGEDDAMAGE);
            return unit->GetFloatValue(field);
        }
        if (metric == "resistance")
        {
            uint32 school = step.get<uint32>("school");
            Require(school > SPELL_SCHOOL_NORMAL && school < MAX_SPELL_SCHOOL, "Invalid resistance school");
            return unit->GetResistance(SpellSchools(school));
        }
        if (metric == "attack_timer_ms")
        {
            uint32 hand = step.get<uint32>("hand", BASE_ATTACK);
            Require(hand < MAX_ATTACK, "Invalid attack hand");
            return std::max<int32>(0, int32(unit->getAttackTimer(WeaponAttackType(hand))));
        }
        if (metric == "attack_time_ms" || metric == "pet_attack_time_ms")
        {
            if (metric == "pet_attack_time_ms")
            {
                Require(unit->IsPlayer(), "Pet attack time needs a player");
                unit = unit->ToPlayer()->GetPet();
                Require(unit != nullptr, "Pet attack time needs a current pet");
            }
            uint32 hand = step.get<uint32>("hand", BASE_ATTACK);
            Require(hand < MAX_ATTACK, "Invalid attack hand");
            return unit->GetFloatValue(static_cast<uint16>(UNIT_FIELD_BASEATTACKTIME) + hand);
        }
        if (metric == "run_speed_rate")
            return unit->GetSpeedRate(MOVE_RUN);
        if (metric == "flight_speed_rate")
            return unit->GetSpeedRate(MOVE_FLIGHT);
        if (metric == "swim_speed_rate")
            return unit->GetSpeedRate(MOVE_SWIM);
        if (metric == "spell_hit_bonus_taken")
        {
            SpellInfo const* info = sSpellMgr->GetSpellInfo(spell);
            Require(info != nullptr, "Incoming hit modifier needs a known spell");
            return unit->GetTotalAuraModifierByMiscMask(SPELL_AURA_MOD_ATTACKER_SPELL_HIT_CHANCE,
                info->GetSchoolMask());
        }
        if (metric == "rooted")
            return unit->HasUnitState(UNIT_STATE_ROOT);
        if (metric == "stunned")
            return unit->HasUnitState(UNIT_STATE_STUNNED);
        if (metric == "distracted")
            return unit->HasUnitState(UNIT_STATE_DISTRACTED);
        if (metric == "school_prohibited")
        {
            Creature const* creature = unit->ToCreature();
            Require(creature != nullptr, "School lockout observation needs a creature");
            return creature->IsSpellProhibited(SpellSchoolMask(step.get<uint32>("school_mask")));
        }
        if (metric == "stealth_detection")
            return unit->m_stealthDetect.GetValue(STEALTH_GENERAL);
        if (metric == "can_detect")
        {
            Player* owner = unit->ToPlayer();
            Unit* observer = unit;
            if (step.get<bool>("pet", false))
                observer = owner ? owner->GetGuardianPet() : nullptr;
            if (auto entry = step.get_optional<uint32>("owned_entry"))
                observer = owner ? GetOwnedCreature(owner, *entry) : nullptr;
            Require(observer != nullptr, "Detection needs a present observer");
            return observer->CanSeeOrDetect(GetUnit(step.get<std::string>("target")));
        }
        if (metric == "spell_healing_taken")
        {
            SpellInfo const* info = sSpellMgr->GetSpellInfo(spell);
            Require(info != nullptr, "Incoming healing needs a known spell");
            return unit->SpellHealingBonusTaken(GetUnit(step.get<std::string>("target")), info, 1000,
                step.get<bool>("periodic", false) ? DOT : HEAL);
        }
        if (metric == "spell_go_count")
        {
            Require(unit->IsPlayer(), "Cast packets need a player observer");
            auto const entry = step.get_optional<uint32>("entry");
            auto const namedCaster = step.get_optional<std::string>("caster");
            Require(!entry || !step.get<bool>("pet", false), "Cast query selects either a pet or a creature entry");
            Require(!namedCaster || (!entry && !step.get_optional<bool>("pet")),
                "Cast query selects one caster source");
            ObjectGuid caster;
            if (namedCaster)
                caster = GetUnit(*namedCaster)->GetGUID();
            else if (!entry)
            {
                Unit* source = step.get<bool>("pet", false) ? static_cast<Unit*>(unit->ToPlayer()->GetPet()) : unit;
                Require(source != nullptr, "Cast query needs a present pet");
                caster = source->GetGUID();
            }
            uint32 count = 0;
            for (SpellCastEvent const& event : _actors.at(step.get<std::string>("actor")).spellCasts)
                if (event.spell == spell
                    && (entry ? event.caster.IsCreatureOrVehicle() && event.caster.GetEntry() == *entry
                              : event.caster == caster))
                    ++count;
            return count;
        }
        if (metric == "distance")
            return unit->GetExactDist2d(GetUnit(step.get<std::string>("target")));
        if (metric == "target_facing_offset")
            return std::fabs(Position::NormalizeOrientation(
                unit->GetRelativeAngle(GetUnit(step.get<std::string>("target"))) + float(M_PI)) - float(M_PI))
                * 180.0 / M_PI;
        if (metric == "threat_per_damage")
        {
            Creature* creature = unit->ToCreature();
            Require(creature != nullptr, "Threat metric needs a creature actor");
            uint32 const taken = creature->GetMaxHealth() - creature->GetHealth();
            if (!taken)
                return 0.0f;
            return creature->GetThreatMgr().GetThreat(GetUnit(step.get<std::string>("target"))) / float(taken);
        }
        if (metric == "threat")
        {
            Creature* creature = unit->ToCreature();
            Require(creature != nullptr, "Threat metric needs a creature actor");
            return creature->GetThreatMgr().GetThreat(GetUnit(step.get<std::string>("target")));
        }
        if (metric == "controlled_aura_min_damage" || metric == "controlled_aura_max_damage")
        {
            Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown controlled unit aura spell");
            auto const itr = std::find_if(unit->m_Controlled.begin(), unit->m_Controlled.end(),
                [spell](Unit const* controlled) { return controlled->IsAlive() && controlled->HasAura(spell); });
            if (itr == unit->m_Controlled.end())
                return std::numeric_limits<double>::quiet_NaN();
            return (*itr)->GetFloatValue(metric == "controlled_aura_min_damage" ? UNIT_FIELD_MINDAMAGE :
                UNIT_FIELD_MAXDAMAGE);
        }
        if (metric == "controlled_aura_count")
        {
            Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown controlled unit aura spell");
            return std::count_if(unit->m_Controlled.begin(), unit->m_Controlled.end(),
                [spell](Unit const* controlled) { return controlled->IsAlive() && controlled->HasAura(spell); });
        }
        if (metric == "game_time_ms")
            return double(GameNowMs());
        if (metric == "guid_counter")
            return unit->GetGUID().GetCounter();
        if (metric == "spell_cast_count")
        {
            Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown spell in metric");
            return ProcCounter::CastCount(unit, spell);
        }
        if (metric == "spell_proc_count")
        {
            Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown spell in metric");
            return ProcCounter::Count(unit, spell);
        }
        if (metric == "aura_apply_count")
        {
            Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown spell in metric");
            return AuraApplyCounter::Count(unit->GetGUID(), spell);
        }
        if (metric == "owned_creature_spell_proc_count")
        {
            Creature* creature = GetOwnedCreature(unit->ToPlayer(), step.get<uint32>("entry"));
            Require(creature != nullptr, "Proc observation needs a present owned creature");
            Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown owned creature proc spell");
            return ProcCounter::Count(creature, spell);
        }
        if (metric == "combo_points")
            return unit->ToPlayer()->GetComboPoints();
        if (metric == "game_mode_mask")
            return sScriptMgr->OnPlayerGetGameModeMask(unit->ToPlayer()).value_or(0);
        if (metric == "spell_proc_chance")
        {
            SpellProcEntry const* entry = sSpellMgr->GetSpellProcEntry(spell);
            Require(entry != nullptr, "Spell has no proc entry");
            return entry->Chance;
        }
        if (metric == "spell_proc_cooldown_ms")
        {
            SpellProcEntry const* entry = sSpellMgr->GetSpellProcEntry(spell);
            Require(entry != nullptr, "Spell has no proc entry");
            return double(entry->Cooldown.count());
        }
        if (metric == "aura_proc_rate" || metric == "aura_proc_pair_rate")
        {
            auto const procAura = [&](uint32 auraSpell, char const* itemField) -> Aura*
            {
                ObjectGuid castItem;
                if (auto const weapon = step.get_optional<uint32>(itemField))
                {
                    Player* holder = unit->ToPlayer();
                    Item* item = holder ? holder->GetItemByEntry(*weapon) : nullptr;
                    Require(item != nullptr, metric + " " + itemField + " is missing");
                    castItem = item->GetGUID();
                }
                Aura* found = unit->GetAura(auraSpell, ObjectGuid::Empty, castItem);
                Require(found != nullptr, metric + " needs the aura on the actor");
                return found;
            };
            Aura* aura = procAura(spell, "item");
            AuraApplication* application = aura->GetApplicationOfTarget(unit->GetGUID());
            bool const pairMetric = metric == "aura_proc_pair_rate";
            Aura* otherAura = pairMetric ? procAura(step.get<uint32>("other_spell"), "other_item") : nullptr;
            Require(otherAura != aura, "aura_proc_pair_rate needs two different auras");
            AuraApplication* otherApplication =
                otherAura ? otherAura->GetApplicationOfTarget(unit->GetGUID()) : nullptr;
            std::string const outcome = pairMetric ? step.get<std::string>("outcome") : "";
            Require(!pairMetric || outcome == "first" || outcome == "second" || outcome == "both" || outcome == "none",
                "aura_proc_pair_rate outcome must be first, second, both or none");
            Unit* other = GetUnit(step.get<std::string>("target"));
            bool const incoming = step.get<bool>("incoming", false);
            Unit* actor = incoming ? other : unit;
            Unit* victim = incoming ? unit : other;
            uint32 const triggerSpell = step.get<uint32>("trigger_spell", 0);
            SpellInfo const* trigger = triggerSpell ? sSpellMgr->GetSpellInfo(triggerSpell) : nullptr;
            Require(!triggerSpell || trigger != nullptr, "Unknown trigger_spell");
            uint32 const typeMask = step.get<uint32>("type_mask");
            uint32 const trials = step.get<uint32>("trials", 40000);
            Require(trials != 0, "aura_proc_rate needs trials");
            bool const heal = step.get<bool>("heal", false);
            SpellSchoolMask const school = trigger ? trigger->GetSchoolMask() : SPELL_SCHOOL_MASK_NORMAL;
            DamageEffectType const damageType = (typeMask & PERIODIC_PROC_FLAG_MASK) ? DOT
                : trigger ? SPELL_DIRECT_DAMAGE : DIRECT_DAMAGE;
            uint32 const attackType = step.get<uint32>("attack_type", BASE_ATTACK);
            Require(attackType < MAX_ATTACK, "aura_proc_rate attack_type must be 0, 1 or 2");
            SpellNonMeleeDamage dealt(actor, victim, trigger, school);
            dealt.damage = 1000;
            DamageInfo damage(dealt, damageType, WeaponAttackType(attackType), uint32(PROC_HIT_NONE));
            HealInfo healing(actor, victim, 1000, trigger, school);
            healing.SetEffectiveHeal(1000);
            ProcEventInfo event(actor, victim, victim, typeMask,
                step.get<uint32>("spell_type_mask", heal ? PROC_SPELL_TYPE_HEAL : PROC_SPELL_TYPE_DAMAGE),
                step.get<uint32>("phase_mask", PROC_SPELL_PHASE_HIT), step.get<uint32>("hit_mask", PROC_HIT_NORMAL),
                nullptr, heal ? nullptr : &damage, heal ? &healing : nullptr);
            TimePoint const now = GameTime::SteadyNow();
            uint32 procs = 0;
            for (uint32 trial = 0; trial < trials; ++trial)
            {
                ForgetRunemasterEngravingDraws();
                bool const first = aura->GetProcEffectMask(application, event, now) != 0;
                if (!pairMetric)
                {
                    procs += first;
                    continue;
                }
                bool const second = otherAura->GetProcEffectMask(otherApplication, event, now) != 0;
                procs += outcome == "first" ? first && !second : outcome == "second" ? second && !first
                    : outcome == "both" ? first && second : !first && !second;
            }
            ForgetRunemasterEngravingDraws();
            return 100.0 * procs / trials;
        }
        if (metric == "spell_damage_taken" || metric == "melee_damage_taken")
        {
            Unit* attacker = GetUnit(step.get<std::string>("target"));
            SpellInfo const* info = spell ? sSpellMgr->GetSpellInfo(spell) : nullptr;
            Require(!spell || info != nullptr, "Unknown spell for incoming damage calculation");
            if (metric == "melee_damage_taken")
                return unit->MeleeDamageBonusTaken(attacker, 1000, BASE_ATTACK, info,
                    info ? info->GetSchoolMask() : SPELL_SCHOOL_MASK_NORMAL);
            Require(info != nullptr, "Incoming spell damage needs a spell");
            uint32 const stacks = step.get<uint32>("stacks", 1);
            uint64 const total = uint64(step.get<uint32>("base", 1000)) * stacks;
            Require(total <= std::numeric_limits<uint32>::max(),
                "spell_damage_taken base times stacks exceeds 32 bits");
            return unit->SpellDamageBonusTaken(attacker, info, uint32(total),
                step.get<bool>("periodic", false) ? DOT : SPELL_DIRECT_DAMAGE, stacks);
        }
        if (metric == "applied_aura_count")
            return static_cast<double>(unit->GetAppliedAuras().size());
        if (metric == "carried_aura_count")
        {
            ObjectGuid caster;
            if (auto id = step.get_optional<std::string>("caster"))
                caster = GetUnit(*id)->GetGUID();
            uint32 count = 0;
            for (auto const& [unused, listed] : step.get_child("spells"))
                if (unit->HasAura(listed.get_value<uint32>(), caster))
                    ++count;
            return count;
        }
        if (metric == "aura_seen_icons" || metric == "aura_seen_count" || metric == "aura_seen_group_icons")
        {
            Actor const& viewer = _actors.at(step.get<std::string>("target"));
            if (step.get<bool>("pet", false))
            {
                unit = unit->IsPlayer() ? unit->ToPlayer()->GetPet() : nullptr;
                Require(unit != nullptr, "Seen icons of a pet need a player with a current pet");
            }
            uint64 const carrier = unit->GetGUID().GetRawValue();
            uint32 icons = 0;
            uint32 count = 0;
            if (metric == "aura_seen_group_icons")
            {
                if (auto const seen = viewer.seenGroupAuras.find(carrier); seen != viewer.seenGroupAuras.end())
                    for (auto const& [slot, listed] : seen->second)
                    {
                        (void)slot;
                        if (listed == spell)
                            ++icons;
                    }
                return icons;
            }
            if (auto const seen = viewer.seenAuras.find(carrier); seen != viewer.seenAuras.end())
                for (auto const& [slot, icon] : seen->second)
                {
                    (void)slot;
                    if (icon.first != spell)
                        continue;
                    ++icons;
                    count = icon.second;
                }
            return metric == "aura_seen_icons" ? icons : count;
        }
        if (metric.rfind("aura", 0) == 0)
        {
            Require(metric == "aura" || metric == "aura_stacks" || metric == "aura_charges"
                || metric == "aura_duration_ms" || metric == "aura_amount" || metric == "aura_positive"
                || metric == "aura_visible"
                || metric == "aura_amplitude_ms" || metric == "aura_crit_chance" || metric == "aura_script_value",
                "Unknown aura metric");
            Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown aura spell");
            ObjectGuid caster;
            if (auto id = step.get_optional<std::string>("caster"))
                caster = GetUnit(*id)->GetGUID();
            Aura* aura = unit->GetAura(spell, caster);
            if (metric == "aura")
                return aura != nullptr;
            if (!aura)
                return 0;
            if (metric == "aura_positive" || metric == "aura_visible")
            {
                AuraApplication const* application = aura->GetApplicationOfTarget(unit->GetGUID());
                return application && (metric == "aura_visible" ? application->GetSlot() < MAX_AURAS
                    : application->IsPositive());
            }
            if (metric == "aura_stacks")
                return aura->GetStackAmount();
            if (metric == "aura_charges")
                return aura->GetCharges();
            if (metric == "aura_duration_ms")
                return aura->GetDuration();
            if (metric == "aura_script_value")
                return double(aura->GetScriptValue(step.get<uint32>("key")));
            uint32 effect = step.get<uint32>("effect", 0);
            Require(effect < MAX_SPELL_EFFECTS && aura->GetEffect(effect), "Aura effect does not exist");
            if (metric == "aura_amplitude_ms")
                return aura->GetEffect(effect)->GetAmplitude();
            if (metric == "aura_crit_chance")
                return aura->GetEffect(effect)->GetCritChance();
            return aura->GetEffect(effect)->GetAmount();
        }
        if (metric == "spell_immune" || metric == "spell_effect_immune")
        {
            SpellInfo const* info = sSpellMgr->GetSpellInfo(spell);
            Require(info != nullptr, "Unknown immunity probe spell");
            Unit* caster = GetUnit(step.get<std::string>("target"));
            if (metric == "spell_immune")
                return unit->IsImmunedToSpell(info, caster);
            uint32 effect = step.get<uint32>("effect", EFFECT_0);
            Require(effect < MAX_SPELL_EFFECTS && info->Effects[effect].IsEffect(), "Invalid immunity probe effect");
            return unit->IsImmunedToSpellEffect(info, effect, caster);
        }
        Player* player = unit->ToPlayer();
        Require(player != nullptr, "Metric requires a player: " + metric);
        if (metric == "spell_mod_mutants")
            return SpellModMutants::Count(player);
        if (metric == "knows_spell" || metric == "spell_rank" || metric == "first_rank_spell" || metric == "cooldown_ms" || metric == "spell_charges" ||
            metric == "vehicle_spell_cooldown_ms" ||
            metric == "spell_active" || metric == "global_cooldown_ms" || metric == "has_talent" ||
            metric == "spellbook_offers_spell" || metric == "spellbook_covers_spell" ||
            metric == "trainer_window_state" || metric == "trainer_window_ability" ||
            metric == "temporary_spell_replacement" || metric == "client_knows_spell" ||
            metric == "client_spellbook_copies" || metric == "client_cooldown_ready" ||
            metric == "client_cooldown_clears" || metric == "client_cooldown_blocked_casts")
            Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown spell in metric");
        if (metric == "knows_spell")
            return player->HasSpell(spell);
        if (metric == "spell_rank")
            return sSpellMgr->AssertSpellInfo(spell)->GetRank();
        if (metric == "first_rank_spell")
            return sSpellMgr->GetFirstSpellInChain(spell);
        if (metric == "level_scaling_choice")
            return LocalLevelScaling::ScalingChoiceEnabled(player) ? 1.0 : 0.0;
        if (metric == "skill_line_after_initial" || metric == "skill_line_after_learned")
        {
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            auto const patch = actor.skillLineAbilityAt.find(spell);
            if (patch == actor.skillLineAbilityAt.end())
                return 0.0;
            if (metric == "skill_line_after_initial")
                return actor.initialSpellsAt && patch->second > actor.initialSpellsAt;
            auto const learned = actor.learnedSpellAt.find(spell);
            return learned != actor.learnedSpellAt.end() && patch->second > learned->second;
        }
        if (metric == "initial_spells_at")
            return _actors.at(step.get<std::string>("actor")).initialSpellsAt;
        if (metric == "learned_spell_at" || metric == "skill_line_ability_at" || metric == "skill_line_ability" ||
            metric == "skill_line_ability_race_mask")
        {
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            if (metric == "skill_line_ability_race_mask")
            {
                auto const found = actor.skillLineAbilityRaceMasks.find(spell);
                return found == actor.skillLineAbilityRaceMasks.end() ? -1.0 : double(found->second);
            }
            if (metric == "learned_spell_at")
            {
                auto const found = actor.learnedSpellAt.find(spell);
                return found == actor.learnedSpellAt.end() ? 0.0 : double(found->second);
            }
            if (metric == "skill_line_ability_at")
            {
                auto const found = actor.skillLineAbilityAt.find(spell);
                return found == actor.skillLineAbilityAt.end() ? 0.0 : double(found->second);
            }
            auto const found = actor.skillLineAbilityRows.find(spell);
            return found == actor.skillLineAbilityRows.end() ? 0.0 : double(found->second);
        }
        if (metric == "client_knows_spell")
            return _actors.at(step.get<std::string>("actor")).clientSpells.count(spell) ? 1.0 : 0.0;
        if (metric == "client_cooldown_ready")
            return ClientCooldownReady(_actors.at(step.get<std::string>("actor")), spell, GameNowMs()) ? 1.0 : 0.0;
        if (metric == "client_cooldown_clears" || metric == "client_cooldown_blocked_casts")
        {
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            auto const& counts = metric == "client_cooldown_clears" ? actor.clientCooldownClears :
                actor.clientCooldownBlockedCasts;
            auto const found = counts.find(spell);
            return found == counts.end() ? 0.0 : double(found->second);
        }
        if (metric == "client_spellbook_copies")
        {
            auto const& copies = _actors.at(step.get<std::string>("actor")).clientSpellbookCopies;
            auto const found = copies.find(spell);
            return found == copies.end() ? 0.0 : double(found->second);
        }
        if (metric == "spell_active")
        {
            auto known = player->GetSpellMap().find(spell);
            return known != player->GetSpellMap().end() && known->second->State != PLAYERSPELL_REMOVED
                && known->second->Active;
        }
        if (metric == "action_button" || metric == "action_button_packed")
        {
            uint8 button = uint8(step.get<uint32>("button"));
            ActionButton const* action = player->GetActionButton(button);
            if (metric == "action_button_packed")
                return action ? action->packedData : 0;
            return action && action->GetType() == ACTION_BUTTON_SPELL ? action->GetAction() : 0;
        }
        if (metric == "persisted_action_button")
        {
            ActionButton const* action = player->GetActionButton(uint8(step.get<uint32>("button")));
            return action && action->GetType() == ACTION_BUTTON_SPELL ?
                player->GetSavedActionButtonSpell(action->GetAction()) : 0;
        }
        if (metric == "action_bar_unknown_spells")
        {
            uint32 unknown = 0;
            for (uint8 button = 0; button < MAX_ACTION_BUTTONS; ++button)
                if (ActionButton const* action = player->GetActionButton(button);
                    action && action->GetType() == ACTION_BUTTON_SPELL && !player->HasSpell(action->GetAction()))
                    ++unknown;
            return unknown;
        }
        if (metric == "temporary_spell_replacement")
            return player->GetTemporarySpellReplacement(spell);
        if (metric == "spellbook_rows" || metric == "spellbook_offers_spell" || metric == "spellbook_covers_spell")
            Require(CoASpellbook::Available(), "Spellbook metrics require mod-spellbook");
        if (metric == "spellbook_notify_id_mismatches")
        {
            auto const& mismatches = _actors.at(step.get<std::string>("actor")).notifyIdMismatches;
            auto const found = mismatches.find(spell);
            return found == mismatches.end() ? 0.0 : double(found->second);
        }
        if (metric == "spellbook_rows")
            return CoASpellbook::RowCount(player);
        if (metric == "spellbook_offers_spell")
            return CoASpellbook::OffersSpell(player, spell);
        if (metric == "spellbook_covers_spell")
            return CoASpellbook::CoversSpell(player, spell);
        if (metric == "spellbook_buys_granted" || metric == "spellbook_unannounced_buys" ||
            metric == "spellbook_misannounced_buys" || metric == "spellbook_notify_rows" ||
            metric == "spellbook_unnotified_buys" || metric == "spellbook_notified_spells")
        {
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            if (metric == "spellbook_buys_granted")
                return double(actor.buysGranted);
            if (metric == "spellbook_notify_rows")
                return double(actor.notifyRowTotal);
            if (metric == "spellbook_notified_spells")
                return double(actor.notifyRows.size());
            if (metric == "spellbook_unnotified_buys")
                return double(actor.buysNotNotified);
            return double(metric == "spellbook_unannounced_buys" ? actor.buysUnannounced
                                                                : actor.buysMisannounced);
        }
        if (metric == "spellbook_buy_succeeded" || metric == "spellbook_buy_failed")
        {
            auto const& counts = metric == "spellbook_buy_succeeded"
                ? _actors.at(step.get<std::string>("actor")).buySucceeded
                : _actors.at(step.get<std::string>("actor")).buyFailed;
            auto const found = counts.find(spell);
            return found == counts.end() ? 0.0 : double(found->second);
        }
        if (metric == "spellbook_learned_alerts")
        {
            auto const& alerts = _actors.at(step.get<std::string>("actor")).learnedAlerts;
            auto const found = alerts.find(spell);
            return found == alerts.end() ? 0.0 : double(found->second);
        }
        if (metric == "spellbook_superseded_packets")
            return double(_actors.at(step.get<std::string>("actor")).supersededPackets);
        if (metric == "spellbook_silent_buys" || metric == "spellbook_multi_announced_buys")
        {
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            return double(metric == "spellbook_silent_buys" ? actor.buysSilent : actor.buysMulti);
        }
        if (metric == "spellbook_superseded_for")
        {
            auto const& swaps = _actors.at(step.get<std::string>("actor")).supersededFor;
            auto const found = swaps.find(spell);
            return found == swaps.end() ? 0.0 : double(found->second);
        }
        if (metric == "spellbook_loud_supersedes_for")
        {
            auto const& loud = _actors.at(step.get<std::string>("actor")).loudSupersedes;
            auto const found = loud.find(spell);
            return found == loud.end() ? 0.0 : double(found->second);
        }
        if (metric == "client_chat_lines_for")
        {
            auto const& lines = _actors.at(step.get<std::string>("actor")).chatLines;
            auto const found = lines.find(spell);
            return found == lines.end() ? 0.0 : double(found->second);
        }
        if (metric == "client_placing_supersedes_for")
        {
            auto const& placing = _actors.at(step.get<std::string>("actor")).placingSupersedes;
            auto const found = placing.find(spell);
            return found == placing.end() ? 0.0 : double(found->second);
        }
        if (metric == "client_spell_caster_aura_for")
        {
            constexpr std::size_t CasterAuraSpellOffset = 24 * sizeof(uint32);
            auto const& rows = _actors.at(step.get<std::string>("actor")).clientSpellRows;
            auto const found = rows.find(spell);
            if (found == rows.end() || found->second[1].size() < CasterAuraSpellOffset + sizeof(uint32))
                return -1.0;
            uint32 aura = 0;
            std::memcpy(&aura, found->second[1].data() + CasterAuraSpellOffset, sizeof(aura));
            return double(aura);
        }
        if (metric == "client_spell_field")
        {
            constexpr uint32 NumericFieldsBeforeName = 136;
            uint32 const field = step.get<uint32>("field");
            Require(field < NumericFieldsBeforeName, "client_spell_field reads fields 0..135");
            std::size_t const offset = field * sizeof(uint32);
            auto const& rows = _actors.at(step.get<std::string>("actor")).clientSpellRows;
            auto const found = rows.find(spell);
            if (found == rows.end() || found->second[1].size() < offset + sizeof(uint32))
                return -1.0;
            uint32 value = 0;
            std::memcpy(&value, found->second[1].data() + offset, sizeof(value));
            return double(value);
        }
        if (metric == "client_spell_rank_for")
        {
            auto const& ranks = _actors.at(step.get<std::string>("actor")).clientSpellRank;
            auto const found = ranks.find(spell);
            return found == ranks.end() ? -1.0 : double(found->second);
        }
        if (metric == "client_placing_learns_for")
        {
            auto const& placing = _actors.at(step.get<std::string>("actor")).placingLearns;
            auto const found = placing.find(spell);
            return found == placing.end() ? 0.0 : double(found->second);
        }
        if (metric == "client_removals_keeping_buttons_for")
        {
            auto const& kept = _actors.at(step.get<std::string>("actor")).buttonKeepingRemovals;
            auto const found = kept.find(spell);
            return found == kept.end() ? 0.0 : double(found->second);
        }
        if (metric == "client_spell_row_restored")
        {
            auto const& rows = _actors.at(step.get<std::string>("actor")).clientSpellRows;
            auto const found = rows.find(spell);
            if (found == rows.end() || found->second[0].size() != found->second[1].size() ||
                found->second[0].size() < 5 * sizeof(uint32))
                return 0.0;
            std::string hidden = found->second[0];
            std::string const& restored = found->second[1];
            constexpr std::size_t AttributesOffset = 4 * sizeof(uint32);
            uint32 attributes = 0;
            std::memcpy(&attributes, hidden.data() + AttributesOffset, sizeof(attributes));
            if (!(attributes & SPELL_ATTR0_DO_NOT_DISPLAY))
                return 0.0;
            attributes &= ~uint32(SPELL_ATTR0_DO_NOT_DISPLAY);
            std::memcpy(hidden.data() + AttributesOffset, &attributes, sizeof(attributes));
            return hidden == restored ? 1.0 : 0.0;
        }
        if (metric == "spellbook_client_notable")
            return IsClientNotable(_actors.at(step.get<std::string>("actor")), spell) ? 1.0 : 0.0;
        if (metric == "spellbook_cues_in_last_buy")
            return double(_actors.at(step.get<std::string>("actor")).lastBuyCues);
        if (metric == "spellbook_last_buy_cued")
        {
            auto const& cued = _actors.at(step.get<std::string>("actor")).lastBuyCueIds;
            return std::find(cued.begin(), cued.end(), spell) == cued.end() ? 0.0 : 1.0;
        }
        if (metric == "trainer_list_packets")
            return double(_actors.at(step.get<std::string>("actor")).trainerWindows);
        if (metric == "trainer_window_rows")
            return double(_actors.at(step.get<std::string>("actor")).trainerWindowRows);
        if (metric == "trainer_window_state")
        {
            auto const& window = _actors.at(step.get<std::string>("actor")).trainerWindowState;
            auto const found = window.find(spell);
            return found == window.end() ? -1.0 : double(found->second);
        }
        if (metric == "trainer_window_ability")
        {
            auto const& window = _actors.at(step.get<std::string>("actor")).trainerWindowAbility;
            auto const found = window.find(spell);
            return found == window.end() ? -1.0 : double(found->second);
        }
        if (metric == "vendor_list_packets")
            return double(_actors.at(step.get<std::string>("actor")).vendorWindows);
        if (metric == "vendor_items")
            return double(_actors.at(step.get<std::string>("actor")).vendorItems);
        if (metric == "vendor_price_sum")
            return double(_actors.at(step.get<std::string>("actor")).vendorPriceSum);
        if (metric == "vendor_price")
        {
            auto const& prices = _actors.at(step.get<std::string>("actor")).vendorPrice;
            auto const found = prices.find(step.get<uint32>("item", 0));
            return found == prices.end() ? -1.0 : double(found->second);
        }
        if (metric == "vendor_stock")
        {
            auto const& stock = _actors.at(step.get<std::string>("actor")).vendorStock;
            auto const found = stock.find(step.get<uint32>("item", 0));
            return found == stock.end() ? -2.0 : double(found->second);
        }
        if (metric == "vendor_extended_cost")
        {
            auto const& costs = _actors.at(step.get<std::string>("actor")).vendorExtendedCost;
            auto const found = costs.find(step.get<uint32>("item", 0));
            return found == costs.end() ? -1.0 : double(found->second);
        }
        if (metric == "quest_rewarded")
        {
            uint32 quest = step.get<uint32>("quest");
            Require(sObjectMgr->GetQuestTemplate(quest) != nullptr, "Unknown quest template");
            return player->IsQuestRewarded(quest);
        }
        if (metric == "gossip_options")
            return player->PlayerTalkClass->GetGossipMenu().GetMenuItemCount();
        if (metric == "gossip_option_text")
        {
            GossipMenuItemContainer const& options = player->PlayerTalkClass->GetGossipMenu().GetMenuItems();
            uint32 const index = step.get<uint32>("index");
            if (index >= options.size())
                return 0;
            return std::next(options.begin(), index)->second.Message == step.get<std::string>("text");
        }
        if (metric == "skinning_loot_chance")
        {
            LootTemplate const* skinning = LootTemplates_Skinning.GetLootFor(step.get<uint32>("entry"));
            if (!skinning)
                return -1;
            std::vector<LootStoreItem const*> rows;
            skinning->CollectItems(rows, 0, LOOT_MODE_DEFAULT);
            uint32 const item = step.get<uint32>("item");
            double chance = -1;
            for (LootStoreItem const* row : rows)
                if (row->itemid == item)
                {
                    if (chance >= 0)
                        return -1;
                    chance = row->chance;
                }
            return chance;
        }
        if (metric == "loot_received")
            return _actors.at(step.get<std::string>("actor")).lootReceived;
        if (metric == "loot_source_entry")
            return player->GetLootGUID().GetEntry();
        if (metric == "corpse_loot_template" || metric == "corpse_loot_min_gold" || metric == "corpse_loot_max_gold")
        {
            ObjectGuid const guid = player->GetLootGUID();
            Creature const* corpse = guid.IsCreature() ? player->GetMap()->GetCreature(guid) : nullptr;
            if (!corpse || corpse->IsAlive())
                return -1;
            CreatureTemplate const* data = corpse->GetCreatureTemplate();
            if (metric == "corpse_loot_template")
                return data->lootid;
            return metric == "corpse_loot_min_gold" ? data->mingold : data->maxgold;
        }
        if (metric == "fishing_event_armed")
            return CoAFishingEvents::IsArmed(player->GetGUID());
        if (metric == "fishing_event_misses")
            return CoAFishingEvents::CatchesWithoutEvent(player->GetGUID());
        if (metric == "voidportal_group")
            return double(Ascension::VoidPortal::ActiveGroupForTest());
        if (metric == "spawn_display")
        {
            auto range = player->GetMap()->GetGameObjectBySpawnIdStore().equal_range(step.get<uint32>("spawn"));
            for (auto itr = range.first; itr != range.second; ++itr)
                if (itr->second->IsInWorld())
                    return itr->second->GetDisplayId();
            return -1.0;
        }
        if (metric == "spawn_active")
        {
            auto range = player->GetMap()->GetGameObjectBySpawnIdStore().equal_range(step.get<uint32>("spawn"));
            for (auto itr = range.first; itr != range.second; ++itr)
                if (itr->second->IsInWorld() && itr->second->isSpawned())
                    return 1.0;
            return 0.0;
        }
        if (metric == "nearby_gameobject_count" || metric == "nearby_gameobject_quest_active")
        {
            bool const questActiveOnly = metric == "nearby_gameobject_quest_active";
            std::list<GameObject*> objects;
            if (auto listed = step.get_child_optional("entries"))
                for (auto const& [key, entry] : *listed)
                    player->GetGameObjectListWithEntryInGrid(objects, entry.get_value<uint32>(), 20.0f);
            else
                player->GetGameObjectListWithEntryInGrid(objects, step.get<uint32>("entry"), 20.0f);
            objects.remove_if([player, questActiveOnly](GameObject* object)
            {
                return !object->IsInWorld() || !player->InSamePhase(object) ||
                    (questActiveOnly && !object->ActivateToQuest(player));
            });
            return objects.size();
        }
        if (metric == "nearby_gameobject_state")
        {
            GameObject* object = player->FindNearestGameObject(step.get<uint32>("entry"), 20.0f);
            return object ? uint32(object->GetGoState()) : 99;
        }
        if (metric == "nearby_gameobject_flags")
        {
            GameObject* object = player->FindNearestGameObject(step.get<uint32>("entry"), 20.0f);
            return object ? double(object->GetUInt32Value(GAMEOBJECT_FLAGS)) : -1.0;
        }
        if (metric == "nearby_gameobject_quest")
        {
            GameObject* object = player->FindNearestGameObject(step.get<uint32>("entry"), 20.0f);
            if (!object)
                return -1.0;
            GameObjectTemplate const* info = object->GetGOInfo();
            return info->type == GAMEOBJECT_TYPE_GOOBER ? double(info->goober.questId) : 0.0;
        }
        if (metric == "nearby_gameobject_scale")
        {
            GameObject* object = player->FindNearestGameObject(step.get<uint32>("entry"), 20.0f);
            return object ? object->GetObjectScale() : 0.0f;
        }
        if (metric == "nearby_gameobject_orientation")
        {
            GameObject* object = player->FindNearestGameObject(step.get<uint32>("entry"), 20.0f);
            Require(object != nullptr, "Orientation needs an existing nearby gameobject");
            return object->GetOrientation();
        }
        if (metric == "nearby_gameobject_display")
        {
            GameObject* object = player->FindNearestGameObject(step.get<uint32>("entry"), 20.0f);
            return object ? object->GetDisplayId() : 0;
        }
        if (metric == "nearby_gameobject_ground_offset")
        {
            GameObject* object = player->FindNearestGameObject(step.get<uint32>("entry"), 20.0f);
            Require(object != nullptr, "Ground offset needs an existing nearby gameobject");
            return object->GetPositionZ() - object->GetMap()->GetHeight(object->GetPhaseMask(),
                object->GetPositionX(), object->GetPositionY(), MAX_HEIGHT);
        }
        if (metric == "nearby_gameobject_at_client")
        {
            GameObject* object = player->FindNearestGameObject(step.get<uint32>("entry"), 20.0f);
            return object && player->HaveAtClient(object) ? 1.0 : 0.0;
        }
        if (metric == "nearby_gameobject_client_activate")
        {
            GameObject* object = player->FindNearestGameObject(step.get<uint32>("entry"), 20.0f);
            Require(object != nullptr, "Client activate metric needs a nearby gameobject");
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            auto itr = actor.unitValues.find(object->GetGUID().GetRawValue());
            if (itr == actor.unitValues.end() || !itr->second.count(GAMEOBJECT_DYNAMIC))
                return -1;
            return (itr->second.at(GAMEOBJECT_DYNAMIC) & GO_DYNFLAG_LO_ACTIVATE) ? 1 : 0;
        }
        if (metric == "loot_bloodforged")
        {
            Loot* window = nullptr;
            ObjectGuid const lootGuid = player->GetLootGUID();
            if (lootGuid.IsCreature())
                if (Creature* creature = player->GetMap()->GetCreature(lootGuid))
                    window = &creature->loot;
            if (!window)
                return 0;
            auto const heroic = step.get_optional<bool>("heroic");
            auto const quality = step.get_optional<uint32>("quality");
            uint32 const maxRequiredLevel = step.get<uint32>("max_required_level", STRONG_MAX_LEVEL);
            uint32 count = 0;
            for (LootItem const& item : window->items)
                if (ItemTemplate const* itemTemplate = sObjectMgr->GetItemTemplate(item.itemid))
                    if (!item.is_looted && itemTemplate->Name1.rfind("Bloodforged", 0) == 0
                        && (!heroic || *heroic == (itemTemplate->Description.find("Heroic Bloodforged") != std::string::npos))
                        && (!quality || itemTemplate->Quality == *quality)
                        && itemTemplate->RequiredLevel <= maxRequiredLevel)
                        ++count;
            return count;
        }
        if (metric == "equipped_gear_loot_rate")
        {
            uint32 const entry = step.get<uint32>("entry");
            uint32 const wanted = step.get<uint32>("item", 0);
            Creature creature;
            Require(creature.Create(player->GetMap()->GenerateLowGuid<HighGuid::Unit>(), player->GetMap(),
                player->GetPhaseMask(), entry, 0, player->GetPositionX(), player->GetPositionY(),
                player->GetPositionZ(), player->GetOrientation()), "Cannot create equipped gear loot fixture");
            Require(!creature.IsSummon(), "Equipped gear loot fixture must be an ordinary creature");
            std::set<uint32> displays;
            for (uint32 slot = 0; slot < MAX_EQUIPMENT_ITEMS; ++slot)
                if (ItemTemplate const* weapon = sObjectMgr->GetItemTemplate(creature.GetVirtualItemId(slot)))
                    displays.insert(weapon->DisplayInfoID);
            if (CreatureDisplayPreset const* preset = sAscensionPresets->GetPreset(entry, creature.GetDisplayId()))
                displays.insert(preset->items.begin(), preset->items.end());
            else if (CreatureDisplayInfoEntry const* model = sCreatureDisplayInfoStore.LookupEntry(
                creature.GetDisplayId()))
                if (CreatureDisplayInfoExtraEntry const* extra = sCreatureDisplayInfoExtraStore.LookupEntry(
                    model->ExtendedDisplayInfoID))
                    displays.insert(std::begin(extra->NPCItemDisplay), std::end(extra->NPCItemDisplay));

            uint32 hits = 0;
            constexpr uint32 rolls = 5000;
            for (uint32 roll = 0; roll < rolls; ++roll)
            {
                Loot loot;
                loot.FillLoot(0, LootTemplates_Creature, player, false, true, LOOT_MODE_DEFAULT, &creature);
                Require(loot.items.size() <= 1, "Equipped gear loot exceeded its per-kill budget");
                for (LootItem const& item : loot.items)
                {
                    ItemTemplate const* gear = sObjectMgr->GetItemTemplate(item.itemid);
                    Require(gear && gear->DisplayInfoID && std::any_of(displays.begin(), displays.end(),
                        [gear](uint32 display)
                        {
                            return AscensionEquippedGearLoot::SameAppearance(display, gear->DisplayInfoID);
                        }), "Equipped gear loot does not match a visible item");
                    Require(gear->RequiredLevel <= creature.GetLevel() && gear->Quality <= ITEM_QUALITY_UNCOMMON,
                        "Equipped gear loot exceeded its level or quality limit");
                    Require(gear->Bonding == NO_BIND || gear->Bonding == BIND_WHEN_EQUIPPED,
                        "Equipped gear loot used a restricted reward");
                    Require(loot.unlootedCount == 1, "Equipped gear loot did not grant native loot ownership");
                    hits += !wanted || item.itemid == wanted;
                }
            }
            return 100.0 * hits / rolls;
        }
        if (metric == "creature_loot_quality_rate")
        {
            uint32 const lootId = step.get<uint32>("entry");
            uint32 const quality = step.get<uint32>("quality", ITEM_QUALITY_RARE);
            uint32 const rolls = step.get<uint32>("rolls", 10000);
            Require(LootTemplates_Creature.HaveLootFor(lootId), "Unknown creature loot template");
            Require(rolls != 0, "creature_loot_quality_rate needs rolls");
            uint32 hits = 0;
            for (uint32 roll = 0; roll < rolls; ++roll)
            {
                Loot loot;
                loot.FillLoot(lootId, LootTemplates_Creature, player, true, true);
                hits += std::any_of(loot.items.begin(), loot.items.end(), [quality](LootItem const& item)
                {
                    ItemTemplate const* itemTemplate = sObjectMgr->GetItemTemplate(item.itemid);
                    return itemTemplate && itemTemplate->Quality >= quality;
                });
            }
            return 100.0 * hits / rolls;
        }
        if (metric == "creature_loot_item_rate")
        {
            uint32 const lootId = step.get<uint32>("entry");
            uint32 const wanted = step.get<uint32>("item");
            uint32 const rolls = step.get<uint32>("rolls", 10000);
            Require(LootTemplates_Creature.HaveLootFor(lootId), "Unknown creature loot template");
            bool const questLoot = step.get<bool>("quest_loot", false);
            Require(rolls != 0, "creature_loot_item_rate needs rolls");
            uint32 hits = 0;
            for (uint32 roll = 0; roll < rolls; ++roll)
            {
                Loot loot;
                loot.FillLoot(lootId, LootTemplates_Creature, player, true, true);
                std::vector<LootItem> const& dropped = questLoot ? loot.quest_items : loot.items;
                hits += std::any_of(dropped.begin(), dropped.end(), [wanted, questLoot, player](LootItem const& item)
                {
                    return item.itemid == wanted && (!questLoot || item.AllowedForPlayer(player, ObjectGuid::Empty));
                });
            }
            return 100.0 * hits / rolls;
        }
        if (metric == "fishing_loot_item_rate")
        {
            uint32 const lootId = step.get<uint32>("entry");
            uint32 const wanted = step.get<uint32>("item");
            uint32 const rolls = step.get<uint32>("rolls", 10000);
            Require(LootTemplates_Fishing.HaveLootFor(lootId), "Unknown fishing loot template");
            Require(rolls != 0, "fishing_loot_item_rate needs rolls");
            uint32 hits = 0;
            for (uint32 roll = 0; roll < rolls; ++roll)
            {
                Loot loot;
                loot.FillLoot(lootId, LootTemplates_Fishing, player, true, true);
                hits += std::any_of(loot.items.begin(), loot.items.end(), [wanted](LootItem const& item)
                {
                    return item.itemid == wanted;
                });
            }
            return 100.0 * hits / rolls;
        }
        if (metric == "item_loot_item_rate")
        {
            uint32 const lootId = step.get<uint32>("entry");
            std::unordered_set<uint32> wanted;
            if (auto items = step.get_child_optional("items"))
                for (auto const& [key, entry] : *items)
                    wanted.insert(entry.get_value<uint32>());
            else
                wanted.insert(step.get<uint32>("item"));
            Require(LootTemplates_Item.HaveLootFor(lootId), "Unknown item loot template");
            uint32 constexpr rolls = 10000;
            uint32 hits = 0;
            ObjectGuid container;
            if (step.get<bool>("in_container", false))
            {
                Item* item = player->GetItemByEntry(lootId);
                Require(item != nullptr, "in_container needs the container item in the player's bags");
                container = item->GetGUID();
            }
            for (uint32 roll = 0; roll < rolls; ++roll)
            {
                Loot loot;
                loot.containerGUID = container;
                loot.FillLoot(lootId, LootTemplates_Item, player, true, true);
                hits += std::any_of(loot.items.begin(), loot.items.end(), [&wanted](LootItem const& item)
                {
                    return wanted.count(item.itemid) > 0;
                });
            }
            return 100.0 * hits / rolls;
        }
        if (metric == "gameobject_loot_item_rate" || metric == "gameobject_loot_visible_item_rate")
        {
            uint32 const lootId = step.get<uint32>("entry");
            uint32 const wanted = step.get<uint32>("item");
            bool const visibleOnly = metric == "gameobject_loot_visible_item_rate";
            Require(LootTemplates_Gameobject.HaveLootFor(lootId), "Unknown gameobject loot template");
            uint32 constexpr rolls = 10000;
            uint32 hits = 0;
            for (uint32 roll = 0; roll < rolls; ++roll)
            {
                Loot loot;
                loot.FillLoot(lootId, LootTemplates_Gameobject, player, true, true);
                hits += std::any_of(loot.items.begin(), loot.items.end(),
                    [wanted, visibleOnly, player](LootItem const& item)
                {
                    return item.itemid == wanted &&
                        (!visibleOnly || item.AllowedForPlayer(player, ObjectGuid::Empty));
                });
            }
            return 100.0 * hits / rolls;
        }
        if (metric == "forced_loot_count")
        {
            uint32 const wanted = step.get<uint32>("item");
            Loot loot;
            loot.lootOwnerGUID = player->GetGUID();
            loot.AddItem(LootStoreItem(wanted, 0, 100.0f, false, LOOT_MODE_DEFAULT, 0, 1, 1));
            return std::count_if(loot.items.begin(), loot.items.end(), [wanted](LootItem const& item)
            {
                return item.itemid == wanted && !item.is_looted;
            });
        }
        if (metric == "map_id")
            return player->GetMapId();
        if (metric == "area_id")
            return player->GetAreaId();
        if (metric == "instance_id")
            return player->GetInstanceId();
        if (metric == "battleground_queued")
            return player->InBattlegroundQueue() ? 1 : 0;
        if (metric == "battleground_invited_max_level")
        {
            Battleground const* battleground = FindInvitedBattleground(player);
            return battleground ? battleground->GetMaxLevel() : 0;
        }
        if (metric == "map_difficulty")
            return player->GetMap()->GetSpawnMode();
        if (metric == "nearby_creature_max_health")
        {
            Creature* creature = player->FindNearestCreature(step.get<uint32>("entry"), 60.0f, true);
            Require(creature != nullptr, "Creature health metric needs a living nearby creature");
            return creature->GetMaxHealth();
        }
        if (metric == "nearby_creature_health_pct")
        {
            Creature* creature = player->FindNearestCreature(step.get<uint32>("entry"), 60.0f, true);
            Require(creature != nullptr, "Creature health metric needs a living nearby creature");
            return 100.0 * creature->GetHealth() / creature->GetMaxHealth();
        }
        if (metric == "nearby_creature_can_attack")
        {
            Creature* creature = player->FindNearestCreature(step.get<uint32>("entry"), 60.0f, true);
            Require(creature != nullptr, "Creature attack metric needs a living nearby creature");
            return player->IsValidAttackTarget(creature) ? 1 : 0;
        }
        if (metric == "nearby_creature_selectable")
        {
            Creature* creature = player->FindNearestCreature(step.get<uint32>("entry"), 60.0f, true);
            if (!creature)
                return std::numeric_limits<double>::quiet_NaN();
            return creature->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) ? 0 : 1;
        }
        if (metric == "nearby_creature_at_client")
        {
            Creature* creature = player->FindNearestCreature(step.get<uint32>("entry"), 60.0f, true);
            Require(creature != nullptr, "Creature client visibility metric needs a living nearby creature");
            return player->HaveAtClient(creature) ? 1 : 0;
        }
        if (metric == "nearby_creature_mount_display")
        {
            Creature* creature = player->FindNearestCreature(step.get<uint32>("entry"), 60.0f, true);
            Require(creature != nullptr, "Creature mount metric needs a living nearby creature");
            return creature->GetMountID();
        }
        if (metric == "nearby_creature_display")
        {
            Creature* creature = player->FindNearestCreature(step.get<uint32>("entry"), 60.0f, true);
            Require(creature != nullptr, "Creature display metric needs a living nearby creature");
            return creature->GetDisplayId();
        }
        if (metric == "nearby_creature_scale")
        {
            Creature* creature = player->FindNearestCreature(step.get<uint32>("entry"), 60.0f, true);
            Require(creature != nullptr, "Creature scale metric needs a living nearby creature");
            return creature->GetObjectScale();
        }
        if (metric == "nearby_creature_aura_count")
        {
            std::list<Creature*> creatures;
            player->GetCreatureListWithEntryInGrid(creatures, step.get<uint32>("entry"), 60.0f);
            uint32 const spell = step.get<uint32>("spell");
            return std::count_if(creatures.begin(), creatures.end(), [spell](Creature const* creature)
            {
                return creature->IsAlive() && creature->HasAura(spell);
            });
        }
        if (metric == "nearby_creature_sent_spellclick")
        {
            Creature* creature = player->FindNearestCreature(step.get<uint32>("entry"), 60.0f, true);
            Require(creature != nullptr, "Sent spell click metric needs a living nearby creature");
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            auto itr = actor.unitValues.find(creature->GetGUID().GetRawValue());
            if (itr == actor.unitValues.end() || !itr->second.count(UNIT_NPC_FLAGS))
                return -1;
            return (itr->second.at(UNIT_NPC_FLAGS) & UNIT_NPC_FLAG_SPELLCLICK) ? 1 : 0;
        }
        if (metric == "nearby_creature_sent_gossip")
        {
            Creature* creature = player->FindNearestCreature(step.get<uint32>("entry"), 60.0f, true);
            Require(creature != nullptr, "Sent gossip metric needs a living nearby creature");
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            auto itr = actor.unitValues.find(creature->GetGUID().GetRawValue());
            if (itr == actor.unitValues.end() || !itr->second.count(UNIT_NPC_FLAGS))
                return -1;
            return (itr->second.at(UNIT_NPC_FLAGS) & UNIT_NPC_FLAG_GOSSIP) ? 1 : 0;
        }
        if (metric == "nearby_creature_template")
        {
            std::list<Creature*> creatures;
            player->GetCreatureListWithEntryInGrid(creatures, step.get<uint32>("entry"), 60.0f);
            Require(creatures.size() == 1, "Creature template metric needs exactly one nearby creature");
            return creatures.front()->GetCreatureTemplate()->Entry;
        }
        if (metric == "spawn_respawn_remaining")
        {
            SpawnObjectType const type = step.get<std::string>("spawn_type", "creature") == "gameobject"
                ? SPAWN_TYPE_GAMEOBJECT : SPAWN_TYPE_CREATURE;
            time_t const respawn = player->GetMap()->GetRespawnTime(type, step.get<uint32>("spawn"));
            return std::max<time_t>(0, respawn - GameTime::GetGameTime().count());
        }
        if (metric == "nearest_creature_distance")
        {
            std::list<Creature*> creatures;
            player->GetCreatureListWithEntryInGrid(creatures, step.get<uint32>("entry"),
                step.get<float>("radius", 60.0f));
            float nearest = -1.0f;
            for (Creature* creature : creatures)
                if (creature->IsInWorld() && creature->IsAlive() && player->InSamePhase(creature))
                {
                    float const distance = player->GetExactDist2d(creature);
                    if (nearest < 0.0f || distance < nearest)
                        nearest = distance;
                }
            return nearest;
        }
        if (metric == "nearby_creature_facing_offset")
        {
            Creature* creature = player->FindNearestCreature(step.get<uint32>("entry"), 60.0f);
            Creature* other = player->FindNearestCreature(step.get<uint32>("target_entry"), 60.0f);
            Require(creature != nullptr && other != nullptr, "Facing offset needs both creatures nearby");
            return std::fabs(Position::NormalizeOrientation(creature->GetAngle(other) - creature->GetOrientation() + float(M_PI))
                - float(M_PI));
        }
        if (metric == "nearby_creature_orientation")
        {
            Creature* creature = player->FindNearestCreature(step.get<uint32>("entry"), 60.0f);
            Require(creature != nullptr, "Orientation needs an existing nearby creature");
            return creature->GetOrientation();
        }
        if (metric == "nearby_creature_height")
        {
            Creature* creature = player->FindNearestCreature(step.get<uint32>("entry"), 60.0f);
            Require(creature != nullptr, "Height needs an existing nearby creature");
            return creature->GetPositionZ() - GetUnit(step.get<std::string>("target"))->GetPositionZ();
        }
        if (metric == "nearby_creature_count")
        {
            std::list<Creature*> creatures;
            player->GetCreatureListWithEntryInGrid(creatures, step.get<uint32>("entry"), 60.0f);
            uint32 const minLevel = step.get<uint32>("min_level", 1);
            uint32 const maxLevel = step.get<uint32>("max_level", 255);
            float const minHomeDistance = step.get<float>("min_home_distance", 0.0f);
            uint32 const auraSpell = step.get<uint32>("spell", 0);
            bool const dead = step.get<bool>("dead", false);
            return std::count_if(creatures.begin(), creatures.end(),
                [player, minLevel, maxLevel, minHomeDistance, auraSpell, dead](Creature* creature)
                {
                    return creature->IsInWorld() && creature->IsAlive() != dead
                        && (!dead || player->InSamePhase(creature))
                        && creature->GetLevel() >= minLevel && creature->GetLevel() <= maxLevel
                        && (minHomeDistance == 0.0f
                            || creature->GetExactDist2d(creature->GetHomePosition()) >= minHomeDistance)
                        && (!auraSpell || creature->HasAura(auraSpell));
                });
        }
        if (metric == "map_creature_count")
        {
            std::set<uint32> entries;
            if (uint32 const entry = step.get<uint32>("entry", 0))
                entries.insert(entry);
            if (auto listed = step.get_child_optional("entries"))
                for (auto const& [key, entry] : *listed)
                    entries.insert(entry.get_value<uint32>());
            auto const& spawns = player->GetMap()->GetCreatureBySpawnIdStore();
            return std::count_if(spawns.begin(), spawns.end(), [&entries](auto const& spawn)
            {
                return (entries.empty() || entries.count(spawn.second->GetEntry())) && spawn.second->IsInWorld()
                    && spawn.second->IsAlive();
            });
        }
        if (metric == "map_creatures_below_floor")
        {
            float constexpr tolerance = 3.0f;
            Map* map = player->GetMap();
            auto const& spawns = map->GetCreatureBySpawnIdStore();
            return std::count_if(spawns.begin(), spawns.end(), [map, tolerance](auto const& spawn)
            {
                Creature const* creature = spawn.second;
                if (!creature->IsInWorld() || !creature->IsAlive())
                    return false;
                CreatureData const* data = creature->GetCreatureData();
                float const spawnZ = data ? data->posZ : creature->GetHomePosition().GetPositionZ();
                float const floor = map->GetHeight(creature->GetPhaseMask(), creature->GetPositionX(),
                    creature->GetPositionY(), std::max(creature->GetPositionZ(), spawnZ) + Z_OFFSET_FIND_HEIGHT,
                    true, MAX_FALL_DISTANCE);
                bool const below = floor <= INVALID_HEIGHT || creature->GetPositionZ() < floor - tolerance;
                if (below)
                    LOG_WARN("coa.gameplay_test", "Creature {} (entry {}) at {:.2f} {:.2f} {:.2f} is below floor {:.2f} "
                        "(spawn z {:.2f})", creature->GetSpawnId(), creature->GetEntry(), creature->GetPositionX(),
                        creature->GetPositionY(), creature->GetPositionZ(), floor, spawnZ);
                return below;
            });
        }
        if (IsPlacementMetric(metric))
            return MeasurePlacement(metric, step);
        if (metric == "equipped_durability")
        {
            uint32 const entry = step.get<uint32>("item", 0);
            uint32 durability = 0;
            for (uint8 slot = EQUIPMENT_SLOT_START; slot < EQUIPMENT_SLOT_END; ++slot)
                if (Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot))
                    if (!entry || item->GetEntry() == entry)
                        durability += item->GetUInt32Value(ITEM_FIELD_DURABILITY);
            return durability;
        }
        if (metric == "carried_money")
            return player->GetMoney();
        if (metric == "loot_offered_item_count")
        {
            Creature* corpse = player->GetMap()->GetCreature(player->GetLootGUID());
            Require(corpse != nullptr, "The player has no creature loot window open");
            uint32 const wanted = step.get<uint32>("item");
            uint32 offered = 0;
            for (uint32 slot = 0; slot < corpse->loot.GetMaxSlotInLootFor(player); ++slot)
            {
                QuestItem* questItem = nullptr;
                LootItem* item = corpse->loot.LootItemInSlot(slot, player, &questItem);
                if (item && item->itemid == wanted && !(questItem ? questItem->is_looted : item->is_looted))
                    ++offered;
            }
            return offered;
        }
        if (metric == "loot_count" || metric == "loot_entry" || metric == "loot_gold" || metric == "loot_unlooted_count" ||
            metric == "loot_required_level" || metric == "loot_item_level" || metric == "loot_base_entry" ||
            metric == "loot_item_armor" || metric == "loot_gear_item_level")
        {
            Loot* window = nullptr;
            ObjectGuid const lootGuid = player->GetLootGUID();
            if (lootGuid.IsItem())
            {
                if (Item* container = player->GetItemByGuid(lootGuid))
                    window = &container->loot;
            }
            else if (lootGuid.IsGameObject())
            {
                if (GameObject* object = player->GetMap()->GetGameObject(lootGuid))
                    window = &object->loot;
            }
            else if (lootGuid.IsCreature())
            {
                if (Creature* creature = player->GetMap()->GetCreature(lootGuid))
                    window = &creature->loot;
            }
            if (!window)
                return 0;
            if (metric == "loot_gold")
                return window->gold;
            if (metric == "loot_unlooted_count")
                return window->unlootedCount;
            uint32 count = 0;
            auto const wanted = step.get_optional<uint32>("item");
            auto const belowArmorClass = step.get_optional<uint32>("below_armor_class");
            std::unordered_set<uint32> referencePool;
            auto const reference = step.get_optional<uint32>("reference");
            if (reference)
            {
                LootTemplate const* pool = LootTemplates_Reference.GetLootFor(*reference);
                Require(pool != nullptr, "No reference loot template has that entry");
                std::vector<LootStoreItem const*> poolItems;
                pool->CollectItems(poolItems);
                for (LootStoreItem const* poolItem : poolItems)
                    referencePool.insert(poolItem->itemid);
            }
            for (LootItem const& item : window->items)
                if (!item.is_looted
                    && (!wanted || item.itemid == *wanted || ItemScaling::BaseEntry(item.itemid) == *wanted))
                {
                    if (reference && !referencePool.contains(item.itemid) &&
                        !referencePool.contains(ItemScaling::BaseEntry(item.itemid)))
                        continue;
                    ItemTemplate const* proto = sObjectMgr->GetItemTemplate(item.itemid);
                    if (!proto || (step.get_optional<uint32>("quality") &&
                        proto->Quality != step.get<uint32>("quality")))
                        continue;
                    if (belowArmorClass && (proto->Class != ITEM_CLASS_ARMOR || proto->InventoryType == INVTYPE_CLOAK ||
                        proto->SubClass < ITEM_SUBCLASS_ARMOR_CLOTH || proto->SubClass >= *belowArmorClass))
                        continue;
                    if (metric == "loot_gear_item_level")
                    {
                        if (proto->Class == ITEM_CLASS_WEAPON || proto->Class == ITEM_CLASS_ARMOR)
                            return proto->ItemLevel;
                        continue;
                    }
                    if (metric == "loot_entry")
                        return item.itemid;
                    if (metric == "loot_base_entry")
                        return ItemScaling::BaseEntry(item.itemid);
                    if (metric == "loot_required_level")
                        return proto->RequiredLevel;
                    if (metric == "loot_item_level")
                        return proto->ItemLevel;
                    if (metric == "loot_item_armor")
                        return proto->Armor;
                    ++count;
                }
            return count;
        }
        if (metric == "who_count" || metric == "who_class")
        {
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            Require(actor.whoResponses != 0, "No native Who response received");
            if (metric == "who_count")
                return actor.whoClasses.size();
            auto found = actor.whoClasses.find(_actors.at(step.get<std::string>("target")).name);
            return found == actor.whoClasses.end() ? 0 : found->second;
        }
        if (metric == "friend_notices")
        {
            std::string const notice = step.get<std::string>("notice");
            Require(notice == "online" || notice == "offline", "Friend notice must be online or offline");
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            uint64 const target = GetPlayer(step.get<std::string>("target"))->GetGUID().GetRawValue();
            uint8 const result = notice == "online" ? FRIEND_ONLINE : FRIEND_OFFLINE;
            auto const found = actor.friendNotices.find({ target, result });
            return found == actor.friendNotices.end() ? 0 : found->second;
        }
        if (metric == "friend_status" || metric == "friend_area")
        {
            FriendInfo info;
            SocialMgr::GetFriendInfo(player, GetPlayer(step.get<std::string>("target"))->GetGUID(), info);
            return metric == "friend_status" ? uint32(info.Status) : info.Area;
        }
        if (metric == "cast_speed_multiplier")
            return player->GetFloatValue(UNIT_MOD_CAST_SPEED);
        if (metric == "spell_crit_chance")
        {
            uint32 school = step.get<uint32>("school", SPELL_SCHOOL_SHADOW);
            Require(school < MAX_SPELL_SCHOOL, "Invalid spell school");
            return player->GetFloatValue(PLAYER_SPELL_CRIT_PERCENTAGE1 + school);
        }
        if (metric == "spell_resist_chance")
        {
            uint32 school = step.get<uint32>("school");
            Require(school > SPELL_SCHOOL_NORMAL && school < MAX_SPELL_SCHOOL, "Invalid resistance school");
            return 100.0 * Unit::GetEffectiveResistChance(player, SpellSchoolMask(1 << school),
                GetUnit(step.get<std::string>("target")));
        }
        if (metric == "melee_crit_chance")
            return player->GetFloatValue(PLAYER_CRIT_PERCENTAGE);
        if (metric == "melee_crit_chance_against")
            return player->GetUnitCriticalChance(BASE_ATTACK, GetUnit(step.get<std::string>("target")));
        if (metric == "threat_multiplier")
            return unit->GetTotalAuraMultiplierByMiscMask(SPELL_AURA_MOD_THREAT,
                step.get<uint32>("school_mask", SPELL_SCHOOL_MASK_NORMAL));
        if (metric == "melee_crit_chance_refreshed")
        {
            player->UpdateCritPercentage(BASE_ATTACK);
            return player->GetFloatValue(PLAYER_CRIT_PERCENTAGE);
        }
        if (metric == "ranged_taken_crit_chance")
            return player->GetUnitCriticalChance(RANGED_ATTACK, GetUnit(step.get<std::string>("target")));
        if (metric == "melee_crit_taken_chance")
            return GetUnit(step.get<std::string>("target"))->GetUnitCriticalChance(BASE_ATTACK, player);
        if (metric == "daze_taken_chance")
            return GetUnit(step.get<std::string>("target"))->GetMeleeDazeChance(player);
        if (metric == "dodge_chance")
            return player->GetFloatValue(PLAYER_DODGE_PERCENTAGE);
        if (metric == "parry_chance")
            return player->GetFloatValue(PLAYER_PARRY_PERCENTAGE);
        if (metric == "block_chance")
            return player->GetFloatValue(PLAYER_BLOCK_PERCENTAGE);
        if (metric == "block_value")
            return player->GetShieldBlockValue();
        if (metric == "critical_block_chance")
            return player->GetTotalAuraModifier(SPELL_AURA_MOD_BLOCK_CRIT_CHANCE);
        if (metric == "melee_missed_taken")
        {
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            if (auto attacker = step.get_optional<std::string>("target"))
            {
                auto const found = actor.meleeMissesTakenFrom.find(GetUnit(*attacker)->GetGUID());
                return found == actor.meleeMissesTakenFrom.end() ? 0 : found->second;
            }
            uint32 total = 0;
            for (auto const& [attacker, count] : actor.meleeMissesTakenFrom)
                total += count;
            return total;
        }
        if (metric == "melee_attack_taken_last_ms")
        {
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            double const missing = std::numeric_limits<double>::quiet_NaN();
            if (auto state = step.get_optional<uint32>("victim_state"))
            {
                Require(*state <= VICTIMSTATE_DEFLECTS, "Unknown melee victim state");
                auto const found = actor.meleeLastTakenMsByVictimState.find(uint8(*state));
                return found == actor.meleeLastTakenMsByVictimState.end() ? missing : double(found->second);
            }
            return actor.meleeLastTakenMs ? double(*actor.meleeLastTakenMs) : missing;
        }
        if (metric == "melee_attacks_taken")
        {
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            if (auto state = step.get_optional<uint32>("victim_state"))
            {
                Require(*state <= VICTIMSTATE_DEFLECTS, "Unknown melee victim state");
                std::optional<ObjectGuid> only;
                if (auto attacker = step.get_optional<std::string>("target"))
                    only = GetUnit(*attacker)->GetGUID();
                uint32 total = 0;
                for (auto const& [key, count] : actor.meleeVictimStatesTakenFrom)
                    if (key.second == *state && (!only || key.first == *only))
                        total += count;
                return total;
            }
            if (auto attacker = step.get_optional<std::string>("target"))
            {
                auto const found = actor.meleeAttacksTakenFrom.find(GetUnit(*attacker)->GetGUID());
                return found == actor.meleeAttacksTakenFrom.end() ? 0 : found->second;
            }
            uint32 total = 0;
            for (auto const& [attacker, count] : actor.meleeAttacksTakenFrom)
                total += count;
            return total;
        }
        if (metric == "melee_blocks_taken_count" || metric == "melee_blocks_taken_total")
        {
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            std::string const kind = step.get<std::string>("block_kind", "all");
            Require(kind == "all" || kind == "normal" || kind == "critical" || kind == "other" || kind == "full",
                "Unknown block_kind in melee_blocks_taken metric");
            Require(metric == "melee_blocks_taken_count" || kind != "full",
                "block_kind full applies only to melee_blocks_taken_count");
            uint32 const baseBlock = player->GetShieldBlockValue();
            uint64 total = 0;
            for (IncomingBlockEvent const& event : actor.meleeBlocksTaken)
            {
                bool match = false;
                if (kind == "all")
                    match = true;
                else if (kind == "full")
                    match = event.victimState == VICTIMSTATE_BLOCKS;
                else if (kind == "normal")
                    match = event.victimState != VICTIMSTATE_BLOCKS && baseBlock > 0 &&
                        event.blockedAmount == baseBlock;
                else if (kind == "critical")
                    match = event.victimState != VICTIMSTATE_BLOCKS && baseBlock > 0 &&
                        event.blockedAmount == baseBlock * 2;
                else
                    match = event.victimState != VICTIMSTATE_BLOCKS &&
                        (!baseBlock || (event.blockedAmount != baseBlock && event.blockedAmount != baseBlock * 2));
                if (match)
                    total += metric == "melee_blocks_taken_count" ? 1 : event.blockedAmount;
            }
            return double(total);
        }
        if (metric == "pet_melee_swings" || metric == "pet_melee_crits" || metric == "pet_melee_glancing" ||
            metric == "pet_melee_plain_count" || metric == "pet_melee_plain_damage" || metric == "pet_melee_damage" ||
            metric == "pet_melee_hits" || metric == "pet_melee_blocked" || metric == "pet_melee_crit_damage")
        {
            Require(unit->IsPlayer(), "Pet melee query needs a player");
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            auto entry = step.get_optional<uint32>("entry");
            ObjectGuid pet = unit->ToPlayer()->GetPetGUID();
            Require(entry || !pet.IsEmpty(), "Pet melee query needs a current pet or a creature entry");
            MeleeOutcomes sum;
            for (auto const& [attacker, outcome] : actor.meleeOutcomesByAttacker)
                if (entry ? attacker.GetEntry() == *entry && !attacker.IsPlayer() : attacker == pet)
                {
                    sum.swings += outcome.swings;
                    sum.crits += outcome.crits;
                    sum.glancing += outcome.glancing;
                    sum.plain += outcome.plain;
                    sum.blocked += outcome.blocked;
                    sum.plainDamage += outcome.plainDamage;
                    sum.critDamage += outcome.critDamage;
                    sum.damage += outcome.damage;
                }
            if (metric == "pet_melee_swings")
                return sum.swings;
            if (metric == "pet_melee_crits")
                return sum.crits;
            if (metric == "pet_melee_glancing")
                return sum.glancing;
            if (metric == "pet_melee_plain_count")
                return sum.plain;
            if (metric == "pet_melee_damage")
                return double(sum.damage);
            if (metric == "pet_melee_hits")
                return sum.crits + sum.glancing + sum.plain;
            if (metric == "pet_melee_blocked")
                return sum.blocked;
            if (metric == "pet_melee_crit_damage")
                return double(sum.critDamage);
            return double(sum.plainDamage);
        }
        if (metric == "melee_attack_count" || metric == "melee_damage_count" ||
            metric == "melee_damage_total")
        {
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            auto const critical = step.get_optional<bool>("critical");
            auto const glancing = step.get_optional<bool>("glancing");
            auto const blocked = step.get_optional<bool>("blocked");
            if (critical || glancing || blocked)
            {
                Require(metric != "melee_attack_count", "Melee outcome filters select damaging hits only");
                auto const hand = step.get_optional<uint32>("hand");
                Require(!hand || *hand < 2, "Melee hand must be main hand or off hand");
                auto const matches = [](boost::optional<bool> const& wanted, uint32 hitInfo, uint32 flag)
                {
                    return !wanted || ((hitInfo & flag) != 0) == *wanted;
                };
                uint64 value = 0;
                for (MeleeHitEvent const& hit : actor.meleeHits)
                    if ((!hand || hit.hand == *hand) && matches(critical, hit.hitInfo, HITINFO_CRITICALHIT) &&
                        matches(glancing, hit.hitInfo, HITINFO_GLANCING) &&
                        matches(blocked, hit.hitInfo, HITINFO_BLOCK))
                        value += metric == "melee_damage_count" ? 1 : hit.damage;
                return double(value);
            }
            if (metric == "melee_damage_total")
            {
                if (auto hand = step.get_optional<uint32>("hand"))
                {
                    Require(*hand < 2, "Melee hand must be main hand or off hand");
                    return double(actor.meleeDamageTotalByHand[*hand]);
                }
                return double(actor.meleeDamageTotalByHand[BASE_ATTACK] + actor.meleeDamageTotalByHand[OFF_ATTACK]);
            }
            auto const& counts = metric == "melee_attack_count" ? actor.meleeAttacksByHand : actor.meleeDamageByHand;
            if (auto hand = step.get_optional<uint32>("hand"))
            {
                Require(*hand < 2, "Melee hand must be main hand or off hand");
                return counts[*hand];
            }
            return counts[BASE_ATTACK] + counts[OFF_ATTACK];
        }
        if (metric == "melee_misses_dealt" || metric == "melee_dodges_dealt" || metric == "melee_parries_dealt")
        {
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            auto const& counts = metric == "melee_misses_dealt" ? actor.meleeMissesDealtByHand
                : metric == "melee_dodges_dealt" ? actor.meleeDodgesDealtByHand : actor.meleeParriesDealtByHand;
            if (auto hand = step.get_optional<uint32>("hand"))
            {
                Require(*hand < 2, "Melee hand must be main hand or off hand");
                return counts[*hand];
            }
            return counts[BASE_ATTACK] + counts[OFF_ATTACK];
        }
        if (metric == "spell_damage_count" || metric == "spell_damage_total" ||
            metric == "spell_damage_min" || metric == "spell_damage_max")
        {
            ObjectGuid caster = step.get<bool>("pet", false) ? player->GetPetGUID() : player->GetGUID();
            if (auto entry = step.get_optional<uint32>("entry"))
            {
                Require(!step.get<bool>("pet", false), "Spell damage query selects a pet or a creature entry");
                Creature* creature = GetOwnedCreature(player, *entry);
                Require(creature != nullptr, "Spell damage observation needs a present owned creature");
                caster = creature->GetGUID();
            }
            if (auto id = step.get_optional<std::string>("caster"))
            {
                Require(!step.get_optional<bool>("pet") && !step.get_optional<uint32>("entry"),
                    "Spell damage query selects one of pet, entry or caster");
                caster = GetUnit(*id)->GetGUID();
            }
            auto const casterEntry = step.get_optional<uint32>("caster_entry");
            Require(!casterEntry || (!step.get_optional<bool>("pet") && !step.get_optional<uint32>("entry") &&
                !step.get_optional<std::string>("caster")), "Spell damage query selects one caster source");
            ObjectGuid target;
            if (auto id = step.get_optional<std::string>("target"))
                target = ActorGuid(*id);
            auto const targetEntry = step.get_optional<uint32>("target_entry");
            Require(!targetEntry || !target, "Spell damage query selects a target or a target entry");
            auto critical = step.get_optional<bool>("critical");
            auto blocked = step.get_optional<bool>("blocked");
            auto resisted = step.get_optional<bool>("resisted");
            auto periodic = step.get_optional<bool>("periodic");
            auto schoolMask = step.get_optional<int32>("school_mask");
            bool const minimum = metric == "spell_damage_min";
            bool const maximum = metric == "spell_damage_max";
            uint64 const noMinimum = std::numeric_limits<uint64>::max();
            uint64 value = minimum ? noMinimum : 0;
            for (SpellDamageEvent const& event : _actors.at(step.get<std::string>("actor")).spellDamage)
                if ((casterEntry ? event.casterEntry == *casterEntry : caster && event.caster == caster) &&
                    event.spell == spell && (!target || event.target == target) &&
                    (!targetEntry || (event.target.IsCreature() && event.target.GetEntry() == *targetEntry)) &&
                    (!critical || event.critical == *critical) &&
                    (!blocked || event.blocked == *blocked) && (!resisted || event.resisted == *resisted) &&
                    (!periodic || event.periodic == *periodic) && (!schoolMask || event.schoolMask == *schoolMask))
                {
                    if (minimum)
                        value = std::min<uint64>(value, event.damage);
                    else if (maximum)
                        value = std::max<uint64>(value, event.damage);
                    else
                        value += metric == "spell_damage_count" ? 1 : event.damage;
                }
            return minimum && value == noMinimum ? 0.0 : double(value);
        }
        if (metric == "spell_log_count" || metric == "spell_absorb_total" || metric == "spell_resist_total" ||
            metric == "spell_damage_with_resist_total")
        {
            Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown spell in metric");
            ObjectGuid caster = player->GetGUID();
            if (auto id = step.get_optional<std::string>("caster"))
                caster = GetUnit(*id)->GetGUID();
            ObjectGuid target;
            if (auto id = step.get_optional<std::string>("target"))
                target = GetUnit(*id)->GetGUID();
            auto critical = step.get_optional<bool>("critical");
            bool const periodic = step.get<bool>("periodic", false);
            uint64 value = 0;
            for (SpellLogEvent const& event : _actors.at(step.get<std::string>("actor")).spellLogs)
                if (event.caster == caster && event.spell == spell && (!target || event.target == target) &&
                    (!critical || event.critical == *critical) && event.periodic == periodic)
                {
                    if (metric == "spell_log_count")
                        value += 1;
                    else if (metric == "spell_absorb_total")
                        value += event.absorb;
                    else if (metric == "spell_resist_total")
                        value += event.resist;
                    else
                        value += uint64(event.damage) + event.resist;
                }
            return double(value);
        }
        if (metric == "spell_heal_absorb_total")
        {
            Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown spell in metric");
            ObjectGuid caster = player->GetGUID();
            if (auto id = step.get_optional<std::string>("caster"))
                caster = GetUnit(*id)->GetGUID();
            ObjectGuid target;
            if (auto id = step.get_optional<std::string>("target"))
                target = GetUnit(*id)->GetGUID();
            auto critical = step.get_optional<bool>("critical");
            uint64 value = 0;
            for (SpellHealEvent const& event : _actors.at(step.get<std::string>("actor")).spellHealLogs)
                if (event.caster == caster && event.spell == spell && (!target || event.target == target) &&
                    (!critical || event.critical == *critical))
                    value += event.absorb;
            return double(value);
        }
        if (metric == "owned_creature_avoided_count")
        {
            uint32 const entry = step.get<uint32>("entry");
            uint32 avoided = 0;
            for (auto const& [attacker, outcome] : _actors.at(step.get<std::string>("actor")).meleeOutcomesByAttacker)
                if (outcome.attackerEntry == entry)
                    avoided += outcome.avoided;
            return avoided;
        }
        if (metric == "owned_creature_damage_total" || metric == "owned_creature_damage_count" ||
            metric == "owned_creature_attack_count")
        {
            uint32 const entry = step.get<uint32>("entry");
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            uint64 meleeDamage = 0;
            uint32 meleeHits = 0;
            uint32 meleeSwings = 0;
            for (auto const& [attacker, outcome] : actor.meleeOutcomesByAttacker)
                if (outcome.attackerEntry == entry)
                {
                    meleeDamage += outcome.damage;
                    meleeHits += outcome.crits + outcome.glancing + outcome.plain;
                    meleeSwings += outcome.swings;
                }
            uint64 spellDamageSum = 0;
            uint32 spellHits = 0;
            for (SpellDamageEvent const& event : actor.spellDamage)
                if (event.casterEntry == entry)
                {
                    spellDamageSum += event.damage;
                    ++spellHits;
                }
            if (metric == "owned_creature_damage_total")
                return double(meleeDamage + spellDamageSum);
            if (metric == "owned_creature_damage_count")
                return meleeHits + spellHits;
            return meleeSwings + spellHits;
        }
        if (metric == "owned_creature_heal_count" || metric == "owned_creature_heal_total" ||
            metric == "owned_creature_effective_heal_total")
        {
            uint32 const entry = step.get<uint32>("entry");
            uint64 value = 0;
            for (SpellHealEvent const& event : _actors.at(step.get<std::string>("actor")).spellHeals)
                if (event.casterEntry == entry)
                    value += metric == "owned_creature_heal_count" ? 1 :
                        event.heal - (metric == "owned_creature_effective_heal_total" ? event.overheal : 0);
            return double(value);
        }
        if (metric == "spell_heal_count" || metric == "spell_heal_total" ||
            metric == "spell_heal_min" || metric == "spell_heal_max" || metric == "spell_effective_heal_total")
        {
            ObjectGuid caster = step.get<bool>("pet", false) ? player->GetPetGUID() : player->GetGUID();
            ObjectGuid target;
            if (auto id = step.get_optional<std::string>("target"))
            {
                Unit* victim = GetUnit(*id);
                if (step.get<bool>("target_pet", false))
                {
                    Player* owner = victim->ToPlayer();
                    Require(owner && owner->GetPet(), "Healing target needs a current pet");
                    victim = owner->GetPet();
                }
                target = victim->GetGUID();
            }
            auto critical = step.get_optional<bool>("critical");
            auto casterEntry = step.get_optional<uint32>("caster_entry");
            bool const minimum = metric == "spell_heal_min";
            bool const maximum = metric == "spell_heal_max";
            uint64 const noMinimum = std::numeric_limits<uint64>::max();
            uint64 value = minimum ? noMinimum : 0;
            for (SpellHealEvent const& event : _actors.at(step.get<std::string>("actor")).spellHeals)
                if ((casterEntry ? event.casterEntry == *casterEntry : caster && event.caster == caster) &&
                    event.spell == spell &&
                    (!target || event.target == target) && (!critical || event.critical == *critical))
                {
                    if (minimum)
                        value = std::min<uint64>(value, event.heal);
                    else if (maximum)
                        value = std::max<uint64>(value, event.heal);
                    else
                        value += metric == "spell_heal_count" ? 1 :
                            event.heal - (metric == "spell_effective_heal_total" ? event.overheal : 0);
                }
            return minimum && value == noMinimum ? 0.0 : double(value);
        }
        if (metric == "spell_energize_count" || metric == "spell_energize_total")
        {
            ObjectGuid caster = step.get<bool>("pet", false) ? player->GetPetGUID() : player->GetGUID();
            ObjectGuid target;
            if (auto id = step.get_optional<std::string>("target"))
            {
                Unit* victim = GetUnit(*id);
                if (step.get<bool>("target_pet", false))
                {
                    Player* owner = victim->ToPlayer();
                    Require(owner && owner->GetPet(), "Energize target needs a current pet");
                    victim = owner->GetPet();
                }
                target = victim->GetGUID();
            }
            auto power = step.get_optional<uint32>("power");
            auto const casterEntry = step.get_optional<uint32>("caster_entry");
            Require(!casterEntry || !step.get_optional<bool>("pet"), "Energize query selects a pet or a caster entry");
            uint64 value = 0;
            for (SpellEnergizeEvent const& event : _actors.at(step.get<std::string>("actor")).spellEnergizes)
                if ((casterEntry ? event.caster.IsCreatureOrVehicle() && event.caster.GetEntry() == *casterEntry
                                 : caster && event.caster == caster) && event.spell == spell &&
                    (!target || event.target == target) && (!power || event.power == *power))
                    value += metric == "spell_energize_count" ? 1 : event.amount;
            return double(value);
        }
        if (metric == "aoe_damage_taken")
        {
            uint32 school = step.get<uint32>("school");
            Require(school < MAX_SPELL_SCHOOL, "Invalid area damage school");
            return player->CalculateAOEDamageReduction(1000, 1u << school, false);
        }
        if (metric == "reputation")
        {
            FactionEntry const* faction = sFactionStore.LookupEntry(step.get<uint32>("id"));
            Require(faction != nullptr && faction->CanHaveReputation(), "Unknown reputation faction");
            return player->GetReputationMgr().GetReputation(faction);
        }
        if (metric == "reputation_gain")
        {
            uint32 faction = step.get<uint32>("id");
            Require(sFactionStore.LookupEntry(faction) != nullptr, "Unknown reputation faction");
            return player->CalculateReputationGain(REPUTATION_SOURCE_SPELL, player->GetLevel(), 1000, int32(faction));
        }
        if (metric == "power_type")
            return player->getPowerType();
        if (metric == "active_power")
        {
            uint32 const power = step.get<uint32>("power");
            Require(power < MAX_POWERS, "Invalid power type");
            return player->HasActivePowerType(Powers(power));
        }
        if (metric == "unit_flag_set")
        {
            uint32 const field = step.get<uint32>("field");
            Require(field == 1 || field == 2, "Unit flag field must be 1 (flags) or 2 (flags 2)");
            uint32 const mask = step.get<uint32>("mask");
            Require(mask != 0, "Unit flag mask must not be empty");
            Unit* unit = GetUnit(step.get<std::string>("target"));
            uint32 const flags = unit->GetUInt32Value(field == 1 ? UNIT_FIELD_FLAGS : UNIT_FIELD_FLAGS_2);
            return (flags & mask) == mask ? 1.0 : 0.0;
        }
        if (metric == "expertise")
            return player->GetUInt32Value(PLAYER_EXPERTISE);
        if (metric == "spell_uses_armor")
        {
            SpellInfo const* info = sSpellMgr->GetSpellInfo(spell);
            Require(info != nullptr, "Unknown spell in armor eligibility probe");
            uint32 effect = step.get<uint32>("effect", EFFECT_0);
            Require(effect < MAX_SPELL_EFFECTS && info->Effects[effect].IsEffect(), "Invalid armor probe effect");
            return Unit::IsDamageReducedByArmor(info->GetSchoolMask(), info, uint8(effect));
        }
        if (metric == "melee_hit_chance")
            return player->m_modMeleeHitChance;

        if (metric == "spell_power")
        {
            uint32 school = step.get<uint32>("school");
            Require(school > SPELL_SCHOOL_NORMAL && school < MAX_SPELL_SCHOOL, "Invalid spell power school");
            return player->SpellBaseDamageBonusDone(SpellSchoolMask(1 << school));
        }
        if (metric == "healing_power")
        {
            uint32 school = step.get<uint32>("school");
            Require(school > SPELL_SCHOOL_NORMAL && school < MAX_SPELL_SCHOOL, "Invalid healing power school");
            return player->SpellBaseHealingBonusDone(SpellSchoolMask(1 << school));
        }
        if (metric == "combat_rating")
        {
            uint32 rating = step.get<uint32>("rating");
            Require(rating < MAX_COMBAT_RATING, "Invalid combat rating");
            return player->GetUInt32Value(static_cast<uint16>(PLAYER_FIELD_COMBAT_RATING_1) + rating);
        }
        if (metric == "combat_rating_bonus")
        {
            uint32 rating = step.get<uint32>("rating");
            Require(rating < MAX_COMBAT_RATING, "Invalid combat rating");
            return player->GetRatingBonusValue(CombatRating(rating));
        }
        if (metric == "spell_id_for_difficulty")
            return sSpellMgr->GetSpellIdForDifficulty(spell, GetUnit(step.get<std::string>("target")));
        if (metric.rfind("script_", 0) == 0)
        {
            Unit* attacker = GetUnit(step.get<std::string>("target"));
            SpellInfo const* info = sSpellMgr->GetSpellInfo(spell);
            Unit* victim = player;
            if (auto entry = step.get_optional<uint32>("entry"))
            {
                victim = GetOwnedCreature(player, *entry);
                Require(victim != nullptr, "Scripted damage observation needs a present owned creature");
            }
            if (metric == "script_melee_damage_dealt")
            {
                Unit* dealer = step.get<bool>("pet", false) ? static_cast<Unit*>(player->GetPet())
                    : static_cast<Unit*>(player);
                Require(dealer != nullptr, "Scripted melee damage dealt needs a present pet");
                uint32 damage = 1000;
                sScriptMgr->ModifyMeleeDamage(attacker, dealer, damage);
                return damage;
            }
            if (metric == "script_damage_dealt")
                return sScriptMgr->DealDamage(player, attacker, 1000,
                    step.get<bool>("periodic", false) ? DOT : DIRECT_DAMAGE, nullptr);
            if (metric == "script_melee_damage_taken")
            {
                uint32 damage = 1000;
                sScriptMgr->ModifyMeleeDamage(victim, attacker, damage);
                float minDamage = float(damage);
                float maxDamage = float(damage);
                sScriptMgr->ModifyMeleeDamageRange(victim, attacker, minDamage, maxDamage);
                return (minDamage + maxDamage) / 2.0f;
            }
            if (metric == "script_melee_hit_taken")
            {
                double total = 0.0;
                for (uint32 sample = 0; sample < MeleeHitSamples; ++sample)
                {
                    uint32 damage = attacker->CalculateDamage(BASE_ATTACK, false, true, 0, player);
                    damage = attacker->MeleeDamageBonusDone(player, damage, BASE_ATTACK, nullptr,
                        SPELL_SCHOOL_MASK_NORMAL);
                    damage = player->MeleeDamageBonusTaken(attacker, damage, BASE_ATTACK, nullptr,
                        SPELL_SCHOOL_MASK_NORMAL);
                    sScriptMgr->ModifyMeleeDamage(player, attacker, damage);
                    total += damage;
                }
                return total / MeleeHitSamples;
            }
            Require(info != nullptr, "Unknown spell for scripted damage taken");
            if (metric == "script_spell_damage_dealt" || metric == "script_periodic_damage_dealt")
            {
                Unit* dealer = step.get<bool>("pet", false) ? static_cast<Unit*>(player->GetPet())
                    : static_cast<Unit*>(player);
                Require(dealer != nullptr, "Scripted spell damage dealt needs a present pet");
                if (metric == "script_periodic_damage_dealt")
                {
                    uint32 damage = 1000;
                    sScriptMgr->ModifyPeriodicDamageAurasTick(attacker, dealer, damage, info);
                    return damage;
                }
                int32 damage = 1000;
                sScriptMgr->ModifySpellDamageTaken(attacker, dealer, damage, info);
                return damage;
            }
            if (metric == "script_spell_damage_taken")
            {
                int32 damage = 1000;
                sScriptMgr->ModifySpellDamageTaken(victim, attacker, damage, info);
                return damage;
            }
            if (metric == "script_heal_received")
            {
                uint32 heal = 1000;
                sScriptMgr->ModifyHealReceived(player, attacker, heal, info);
                return heal;
            }
            Require(metric == "script_periodic_damage_taken", "Unknown scripted damage metric");
            uint32 damage = 1000;
            sScriptMgr->ModifyPeriodicDamageAurasTick(victim, attacker, damage, info);
            return damage;
        }
        if (metric == "spell_done_crit_chance" || metric == "spell_taken_crit_chance" ||
            metric == "spell_done_crit_chance_scripted" ||
            metric == "melee_spell_damage_done" || metric == "melee_spell_damage_done_scripted" ||
            metric == "spell_critical_damage" || metric == "armor_reduced_damage")
        {
            Unit* target = GetUnit(step.get<std::string>("target"));
            SpellInfo const* info = sSpellMgr->GetSpellInfo(spell);
            Require(info != nullptr, "Unknown spell in metric");
            if (metric == "spell_done_crit_chance")
                return player->SpellDoneCritChance(target, info, info->GetSchoolMask(), BASE_ATTACK, false);
            if (metric == "spell_taken_crit_chance")
            {
                float chance = player->SpellDoneCritChance(target, info, info->GetSchoolMask(), BASE_ATTACK, false);
                return target->SpellTakenCritChance(player, info, info->GetSchoolMask(), chance, BASE_ATTACK, false);
            }
            if (metric == "spell_done_crit_chance_scripted")
            {
                float chance = player->SpellDoneCritChance(target, info, info->GetSchoolMask(), BASE_ATTACK, false);
                Spell* probe = new Spell(player, info, TRIGGERED_NONE);
                sScriptMgr->OnSpellCritChance(probe, target, chance);
                delete probe;
                return chance;
            }
            if (metric == "melee_spell_damage_done_scripted")
            {
                int32 damage = int32(player->MeleeDamageBonusDone(target, 1000, BASE_ATTACK, info, info->GetSchoolMask()));
                sScriptMgr->ModifySpellDamageTaken(target, player, damage, info);
                return damage;
            }
            if (metric == "spell_critical_damage")
                return Unit::SpellCriticalDamageBonus(player, info, 1000, target);
            if (metric == "armor_reduced_damage")
            {
                Unit* attacker = step.get<bool>("pet", false) ? static_cast<Unit*>(player->GetPet()) : player;
                if (auto const from = step.get_optional<std::string>("from"))
                    attacker = GetUnit(*from);
                Require(attacker != nullptr, "Armor probe needs a current pet");
                return Unit::CalcArmorReducedDamage(attacker, target, 1000, info);
            }
            return player->MeleeDamageBonusDone(target, 1000, BASE_ATTACK, info, info->GetSchoolMask());
        }
        if (metric == "spell_modifier" || metric == "spell_cast_time_ms" || metric == "spell_max_range"
            || metric == "spell_ignores_los" || metric == "spell_max_stacks" || metric == "spell_duration_ms" || metric == "spell_healing_done"
            || metric == "spell_effect_value" || metric == "spell_effect_radius"
            || metric == "spell_family_flags" || metric == "spell_calc_amount_hooks")
        {
            SpellInfo const* info = sSpellMgr->GetSpellInfo(spell);
            Require(info != nullptr, "Unknown spell in metric");
            if (metric == "spell_calc_amount_hooks")
            {
                uint32 effect = step.get<uint32>("effect", EFFECT_0);
                Require(effect < MAX_SPELL_EFFECTS && info->Effects[effect].IsEffect(), "Spell effect does not exist");
                std::list<AuraScript*> scripts;
                sScriptMgr->CreateAuraScripts(spell, scripts);
                uint32 hooks = 0;
                for (AuraScript* script : scripts)
                {
                    script->_Register();
                    for (auto& hook : script->DoEffectCalcAmount)
                        if (hook.IsEffectAffected(info, uint8(effect)))
                            ++hooks;
                    delete script;
                }
                return hooks;
            }
            if (metric == "spell_family_flags")
            {
                uint32 const index = step.get<uint32>("index", 0);
                Require(index < 3, "Invalid spell family flag word");
                return info->SpellFamilyFlags[index];
            }
            if (metric == "spell_modifier")
            {
                uint32 op = step.get<uint32>("op");
                Require(op < MAX_SPELLMOD, "Invalid spell modifier operation");
                float value = step.get<float>("base");
                player->ApplySpellMod(spell, SpellModOp(op), value);
                return value;
            }
            if (metric == "spell_effect_value")
            {
                uint32 effect = step.get<uint32>("effect", EFFECT_0);
                Require(effect < MAX_SPELL_EFFECTS && info->Effects[effect].IsEffect(), "Spell effect does not exist");
                Unit* caster = step.get<bool>("pet", false) ? static_cast<Unit*>(player->GetPet()) : player;
                Require(caster != nullptr, "Spell effect query needs a present pet");
                auto const removeModifier = [player](SpellModifier* modifier)
                {
                    player->AddSpellMod(modifier, false);
                };
                std::unique_ptr<SpellModifier, decltype(removeModifier)> modifier(nullptr, removeModifier);
                if (auto flat = step.get_optional<int32>("flat_coefficient_modifier"))
                {
                    Require(caster == player, "Coefficient modifier fixture requires the player caster");
                    Require(info->SpellFamilyFlags != flag96(), "Coefficient modifier fixture needs a spell mask");
                    modifier.reset(new SpellModifier());
                    modifier->op = SPELLMOD_BONUS_MULTIPLIER;
                    modifier->type = SPELLMOD_FLAT;
                    modifier->value = *flat;
                    modifier->mask = info->SpellFamilyFlags;
                    modifier->spellId = spell;
                    modifier->targetSpellId = spell;
                    player->AddSpellMod(modifier.get(), true);
                }
                return info->Effects[effect].CalcValue(caster);
            }
            if (metric == "spell_effect_radius")
            {
                uint32 effect = step.get<uint32>("effect", EFFECT_0);
                Require(effect < MAX_SPELL_EFFECTS && info->Effects[effect].IsEffect(), "Spell effect does not exist");
                return info->Effects[effect].CalcRadius(player);
            }
            if (metric == "spell_cast_time_ms")
                return info->CalcCastTime(player);
            if (metric == "spell_max_range")
                return info->GetMaxRange(info->IsPositive(), player);
            if (metric == "spell_ignores_los")
                return info->HasAttribute(SPELL_ATTR2_IGNORE_LINE_OF_SIGHT) ? 1 : 0;
            if (metric == "spell_max_stacks")
                return info->CalcMaxAuraStacks(player);
            if (metric == "spell_duration_ms")
            {
                int32 duration = player->CalcSpellDuration(info);
                if (duration != -1)
                    player->ApplySpellMod(spell, SPELLMOD_DURATION, duration);
                return duration;
            }
            if (metric == "spell_healing_done")
                return player->SpellHealingBonusDone(GetUnit(step.get<std::string>("target")), info, 1000,
                    step.get<bool>("periodic", false) ? DOT : HEAL,
                    uint8(step.get<uint32>("effect", EFFECT_0)));
        }
        if (metric == "spell_damage_done" || metric == "melee_damage_done")
        {
            Unit* target = GetUnit(step.get<std::string>("target"));
            if (metric == "melee_damage_done")
                return player->MeleeDamageBonusDone(target, 1000, BASE_ATTACK, nullptr);

            SpellInfo const* info = sSpellMgr->GetSpellInfo(spell);
            Require(info != nullptr, "Unknown spell for damage calculation");
            Unit* caster = step.get<bool>("pet", false) ? static_cast<Unit*>(player->GetPet()) : player;
            Require(caster != nullptr, "Spell damage query needs a present pet");
            return caster->SpellDamageBonusDone(target, info, step.get<uint32>("base", 1000),
                step.get<bool>("periodic", false) ? DOT : SPELL_DIRECT_DAMAGE,
                uint8(step.get<uint32>("effect", EFFECT_0)));
        }
        if (metric == "spell_power_cost")
        {
            SpellInfo const* info = sSpellMgr->GetSpellInfo(spell);
            Require(info != nullptr, "Unknown spell for power cost");
            return info->CalcPowerCost(player, info->GetSchoolMask());
        }
        if (metric == "skill_line_for_spell")
        {
            auto const bounds = sSpellMgr->GetSkillLineAbilityMapBounds(spell);
            for (auto itr = bounds.first; itr != bounds.second; ++itr)
                if (itr->second->SkillLine)
                    return itr->second->SkillLine;
            return -1;
        }
        if (metric == "has_talent")
        {
            Require(GetTalentSpellPos(spell) != nullptr, "Metric needs a talent rank's spell ID");
            return player->HasTalent(spell, player->GetActiveSpec());
        }
        if (metric == "talent_points")
            return player->GetFreeTalentPoints();
        if (metric == "active_talent_spec")
            return player->GetActiveSpec();
        if (metric == "bank_bag_slots")
            return player->GetBankBagSlotCount();
        if (metric == "guild_bank_tabs")
            return player->GetGuild() ? player->GetGuild()->GetBankTabCount() : -1;
        if (metric == "taxi_node")
            return player->m_taxi.IsTaximaskNodeKnown(step.get<uint32>("entry"));
        if (metric == "in_flight")
            return player->IsInFlight();
        if (metric == "stabled_pet_count")
        {
            PetStable const* stable = player->GetPetStable();
            return stable ? std::count_if(stable->StabledPets.begin(), stable->StabledPets.end(),
                [](Optional<PetStable::PetInfo> const& pet) { return pet.has_value(); }) : 0;
        }
        if (metric == "permanent_instance_bind")
        {
            InstancePlayerBind const* bind = sInstanceSaveMgr->PlayerGetBoundInstance(player->GetGUID(),
                step.get<uint32>("id"), Difficulty(step.get<uint32>("difficulty", RAID_DIFFICULTY_10MAN_NORMAL)));
            return bind && bind->perm;
        }
        if (metric == "instance_binds_listed")
            return ListedInstanceBinds(step);
        if (metric == "stable_result")
            return _actors.at(step.get<std::string>("actor")).lastStableResult;
        if (metric == "pet_rows")
        {
            auto const slot = step.get_optional<uint32>("slot");
            QueryResult const result = slot
                ? CharacterDatabase.Query("SELECT COUNT(*) FROM character_pet WHERE owner = {} AND slot = {}",
                    player->GetGUID().GetCounter(), *slot)
                : CharacterDatabase.Query("SELECT COUNT(*) FROM character_pet WHERE owner = {}",
                    player->GetGUID().GetCounter());
            return result ? result->Fetch()[0].Get<uint64>() : 0;
        }
        if (metric == "taxi_destination")
            return player->m_taxi.empty() ? 0 : player->m_taxi.GetPath().back();
        if (metric == "private_instance")
            return player->GetMap()->IsScriptedPrivateInstance();
        if (metric == "controls_self")
            return player->m_mover == player;
        if (metric == "charmed")
            return player->IsCharmed() ? 1.0 : 0.0;
        if (metric == "viewpoint_entry" || metric == "seer_entry")
        {
            WorldObject* object = metric == "viewpoint_entry" ? player->GetViewpoint() : player->GetSeer();
            return object ? object->GetEntry() : 0;
        }
        if (metric == "summon_pending")
            return player->GetSummonExpireTimer() > GameTime::GetGameTime().count();
        if (metric == "at_homebind")
            return player->GetMapId() == player->m_homebindMapId &&
                player->GetExactDist(player->m_homebindX, player->m_homebindY, player->m_homebindZ) <= 5.0f;
        if (metric == "owned_gameobject_count" || metric == "gameobject_remaining_ms" ||
            metric == "gameobject_display" || metric == "gameobject_scale")
        {
            std::list<GameObject*> objects = OwnedGameObjects(player, step.get<uint32>("entry"));
            if (metric == "owned_gameobject_count")
                return objects.size();
            if (objects.empty())
                return 0;
            if (metric == "gameobject_display")
            {
                uint32 const display = objects.front()->GetDisplayId();
                Require(std::all_of(objects.begin(), objects.end(),
                    [display](GameObject* object) { return object->GetDisplayId() == display; }),
                    "Owned gameobjects of this entry have different displays");
                return display;
            }
            Require(objects.size() == 1, "Gameobject metric needs exactly one owned object");
            if (metric == "gameobject_scale")
                return objects.front()->GetObjectScale();
            time_t expiry = objects.front()->GetRespawnTime();
            return expiry ? std::max<time_t>(0, expiry - GameTime::GetGameTime().count()) * IN_MILLISECONDS : -1;
        }
        if (metric == "dynamic_object_count")
        {
            Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown ground-effect spell");
            Unit const* owner = player;
            if (auto caster = step.get_optional<std::string>("caster"))
                owner = GetUnit(*caster);
            ObjectGuid const ownerGuid = owner->GetGUID();
            std::list<WorldObject*> objects;
            auto check = [ownerGuid, spell](WorldObject* object)
            {
                DynamicObject const* ground = object->ToDynObject();
                return ground && ground->IsInWorld() && ground->GetSpellId() == spell &&
                    ground->GetCasterGUID() == ownerGuid;
            };
            Acore::WorldObjectListSearcher<decltype(check)> search(player, objects, check,
                GRID_MAP_TYPE_MASK_DYNAMICOBJECT);
            Cell::VisitObjects(player, search, SIZE_OF_GRIDS);
            return double(objects.size());
        }
        if (metric == "dynamic_object" || metric == "dynamic_object_duration_ms" ||
            metric == "dynamic_object_height" || metric == "dynamic_object_radius" ||
            metric == "dynamic_object_size")
        {
            Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown ground-effect spell");
            DynamicObject* object = player->GetDynObject(spell);
            if (metric == "dynamic_object")
                return object && object->IsInWorld();
            if (metric == "dynamic_object_radius" || metric == "dynamic_object_size")
            {
                if (!object)
                    return 0.0;
                return metric == "dynamic_object_radius" ? object->GetRadius() : object->GetObjectSize();
            }
            if (metric == "dynamic_object_height")
            {
                Require(object != nullptr, "Ground-effect height needs an existing ground effect");
                return object->GetPositionZ() - object->GetMap()->GetHeight(object->GetPhaseMask(),
                    object->GetPositionX(), object->GetPositionY(), MAX_HEIGHT);
            }
            return object ? object->GetDuration() : 0;
        }
        if (metric == "charm_distance")
        {
            Unit* charm = player->GetCharm();
            return charm ? player->GetExactDist2d(charm) : -1.0f;
        }
        if (metric == "charm_entry" || metric == "charm_aura_stacks")
        {
            Unit* charm = player->GetCharm();
            if (metric == "charm_entry")
                return charm ? charm->GetEntry() : 0;
            Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown charm aura spell");
            ObjectGuid caster;
            if (auto id = step.get_optional<std::string>("caster"))
                caster = GetUnit(*id)->GetGUID();
            Aura* aura = charm ? charm->GetAura(spell, caster) : nullptr;
            return aura ? aura->GetStackAmount() : 0;
        }
        if (metric == "owned_creature_summon_count")
            return SummonCounter::Count(player->GetGUID(), step.get<uint32>("entry"));
        if (metric == "owned_creature_count")
        {
            uint32 entry = step.get<uint32>("entry");
            Require(!spell || sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown owned creature aura spell");
            ObjectGuid caster;
            if (auto id = step.get_optional<std::string>("caster"))
                caster = GetUnit(*id)->GetGUID();
            std::list<Creature*> creatures;
            player->GetCreatureListWithEntryInGrid(creatures, entry, 100.0f);
            float const minDistance = step.get<float>("min_distance", 0.0f);
            bool const ownerDisplay = step.get<bool>("owner_display", false);
            bool const creatorOnly = step.get<bool>("creator_only", false);
            auto const rangedWeaponSubclass = step.get_optional<uint32>("ranged_weapon_subclass");
            Require(!rangedWeaponSubclass || *rangedWeaponSubclass < MAX_ITEM_SUBCLASS_WEAPON,
                "Invalid ranged weapon subclass");
            auto const sheathState = step.get_optional<uint32>("sheath_state");
            Require(!sheathState || *sheathState < MAX_SHEATH_STATE, "Invalid sheath state");
            auto const victimId = step.get_optional<std::string>("target");
            Unit* const victim = victimId ? GetUnit(*victimId) : nullptr;
            return std::count_if(creatures.begin(), creatures.end(),
                [player, spell, caster, minDistance, ownerDisplay, creatorOnly,
                 rangedWeaponSubclass, sheathState, victim](Creature* creature)
            {
                if (victim && creature->GetVictim() != victim)
                    return false;
                if (sheathState && creature->GetSheath() != SheathState(*sheathState))
                    return false;
                if (rangedWeaponSubclass)
                {
                    ItemTemplate const* weapon = sObjectMgr->GetItemTemplate(
                        creature->GetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 2));
                    if (!weapon || weapon->Class != ITEM_CLASS_WEAPON || weapon->SubClass != *rangedWeaponSubclass)
                        return false;
                }
                return IsLivingSummonOf(player, creature) && (!spell || creature->GetAura(spell, caster))
                    && (!creatorOnly || creature->GetCreatorGUID() == player->GetGUID())
                    && player->GetExactDist2d(creature) >= minDistance
                    && (!ownerDisplay || creature->GetDisplayId() == player->GetDisplayId());
            });
        }
        if (metric == "owned_creature_remaining_ms")
        {
            uint32 entry = step.get<uint32>("entry");
            Require(sObjectMgr->GetCreatureTemplate(entry) != nullptr, "Unknown creature entry in metric");
            std::list<Creature*> creatures;
            player->GetCreatureListWithEntryInGrid(creatures, entry, 100.0f);
            creatures.remove_if([player](Creature* creature) { return !IsLivingSummonOf(player, creature); });
            Require(creatures.size() <= 1, "Remaining summon lifetime needs at most one owned creature");
            if (creatures.empty())
                return -1.0;
            TempSummon* summon = creatures.front()->ToTempSummon();
            Require(summon != nullptr && summon->GetSummonType() == TEMPSUMMON_TIMED_DESPAWN,
                "Remaining summon lifetime needs a timed-despawn summon");
            return summon->GetTimer();
        }
        if (metric == "owned_creature_spacing")
        {
            uint32 entry = step.get<uint32>("entry");
            Require(sObjectMgr->GetCreatureTemplate(entry) != nullptr, "Unknown creature entry in metric");
            std::list<Creature*> creatures;
            player->GetCreatureListWithEntryInGrid(creatures, entry, 100.0f);
            creatures.remove_if([player](Creature* creature) { return !IsLivingSummonOf(player, creature); });
            if (creatures.size() < 2)
                return 0.0;
            float spacing = std::numeric_limits<float>::max();
            for (auto first = creatures.begin(); first != creatures.end(); ++first)
                for (auto second = std::next(first); second != creatures.end(); ++second)
                    spacing = std::min(spacing, (*first)->GetExactDist2d(*second));
            return spacing;
        }
        if (metric == "owned_creature_scale" || metric == "owned_creature_visible" ||
            metric == "owned_creature_display")
        {
            uint32 entry = step.get<uint32>("entry");
            Require(sObjectMgr->GetCreatureTemplate(entry) != nullptr, "Unknown creature entry in metric");
            if (Creature* creature = GetOwnedCreature(player, entry))
            {
                if (metric == "owned_creature_display")
                    return creature->GetDisplayId();
                return metric == "owned_creature_visible" ? double(creature->IsVisible()) :
                    double(creature->GetObjectScale());
            }
            return 0.0;
        }
        if (metric == "owned_aura")
        {
            Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown owned aura spell");
            return unit->GetOwnedAura(spell) != nullptr;
        }
        if (metric == "owned_creature_attack_time_ms" || metric == "owned_creature_crit_chance")
        {
            Creature* creature = GetOwnedCreature(player, step.get<uint32>("entry"));
            Require(creature != nullptr, "Owned creature stat observation needs a present owned creature");
            if (metric == "owned_creature_attack_time_ms")
                return creature->GetFloatValue(UNIT_FIELD_BASEATTACKTIME + BASE_ATTACK);
            Unit* victim = GetUnit(step.get<std::string>("target"));
            return creature->GetUnitCriticalChance(BASE_ATTACK, victim);
        }
        if (metric == "owned_creature_run_speed_rate" || metric == "owned_creature_attack_power" ||
            metric == "owned_creature_spell_power" || metric == "owned_creature_resistance" ||
            metric == "owned_creature_melee_hit_chance" || metric == "owned_creature_cast_speed" ||
            metric == "owned_creature_threat" || metric == "owned_creature_power" ||
            metric == "owned_creature_threat_multiplier" || metric == "owned_creature_spell_crit_chance" ||
            metric == "owned_creature_react_state")
        {
            Creature* creature = GetOwnedCreature(player, step.get<uint32>("entry"));
            Require(creature != nullptr, "Owned creature stat observation needs a present owned creature");
            if (metric == "owned_creature_run_speed_rate")
                return creature->GetSpeedRate(MOVE_RUN);
            if (metric == "owned_creature_attack_power")
                return creature->GetTotalAttackPowerValue(BASE_ATTACK);
            if (metric == "owned_creature_spell_power")
            {
                uint32 const schoolMask = step.get<uint32>("school_mask", SPELL_SCHOOL_MASK_SHADOW);
                Require(schoolMask && schoolMask <= SPELL_SCHOOL_MASK_ALL, "Invalid school mask");
                return creature->SpellBaseDamageBonusDone(SpellSchoolMask(schoolMask));
            }
            if (metric == "owned_creature_resistance")
            {
                uint32 const school = step.get<uint32>("school");
                Require(school < MAX_SPELL_SCHOOL, "Invalid resistance school");
                return creature->GetResistance(SpellSchools(school));
            }
            if (metric == "owned_creature_melee_hit_chance")
                return creature->m_modMeleeHitChance;
            if (metric == "owned_creature_cast_speed")
                return creature->GetFloatValue(UNIT_MOD_CAST_SPEED);
            if (metric == "owned_creature_react_state")
                return creature->GetReactState();
            if (metric == "owned_creature_spell_crit_chance")
                return creature->m_baseSpellCritChance;
            if (metric == "owned_creature_threat_multiplier")
                return creature->GetTotalAuraMultiplierByMiscMask(SPELL_AURA_MOD_THREAT,
                    step.get<uint32>("school_mask", SPELL_SCHOOL_MASK_NORMAL));
            if (metric == "owned_creature_power")
            {
                uint32 const power = step.get<uint32>("power", POWER_MANA);
                Require(power < MAX_POWERS, "Invalid power type");
                return creature->GetPower(Powers(power));
            }
            Creature* enemy = GetUnit(step.get<std::string>("target"))->ToCreature();
            Require(enemy != nullptr, "Owned creature threat needs a creature target");
            return enemy->GetThreatMgr().GetThreat(creature);
        }
        if (metric == "owned_creature_school_spell_crit_chance")
        {
            SpellInfo const* info = sSpellMgr->GetSpellInfo(spell);
            Require(info != nullptr && info->DmgClass == SPELL_DAMAGE_CLASS_MAGIC,
                "School spell crit observation needs a magic probe spell");
            uint32 const schoolMask = step.get<uint32>("school_mask", SPELL_SCHOOL_MASK_FROST);
            Require(schoolMask && schoolMask <= SPELL_SCHOOL_MASK_ALL, "Invalid school mask");
            Creature* creature = GetOwnedCreature(player, step.get<uint32>("entry"));
            Require(creature != nullptr, "School spell crit observation needs a present owned creature");
            return creature->SpellDoneCritChance(nullptr, info, SpellSchoolMask(schoolMask), BASE_ATTACK, true);
        }
        if (metric == "owned_creature_spell_cast_count")
        {
            Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown owned creature cast spell");
            Creature* creature = GetOwnedCreature(player, step.get<uint32>("entry"));
            Require(creature != nullptr, "Cast observation needs a present owned creature");
            return ProcCounter::CastCount(creature, spell);
        }
        if (metric == "owned_creature_total_cast_count")
        {
            Require(!spell || sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown owned creature cast spell");
            uint32 const entry = step.get<uint32>("entry");
            bool const includeTriggered = step.get<bool>("triggered", true);
            if (step.get<bool>("cumulative", false))
                return ProcCounter::OwnedEntryCastCount(player->GetGUID(), entry, spell, includeTriggered);
            Creature* creature = GetOwnedCreature(player, entry);
            if (!creature)
                return -1.0;
            return ProcCounter::TotalCastCount(creature, spell, includeTriggered);
        }
        if (metric == "owned_creature_aura_max_duration_ms")
        {
            Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown owned creature aura spell");
            Creature* creature = GetOwnedCreature(player, step.get<uint32>("entry"));
            Require(creature != nullptr, "Aura duration observation needs a present owned creature");
            Aura const* aura = creature->GetAura(spell);
            return aura ? aura->GetMaxDuration() : 0;
        }
        if (metric == "owned_creature_aura_type_count")
        {
            uint32 const auraType = step.get<uint32>("aura_type");
            Require(auraType > SPELL_AURA_NONE && auraType < TOTAL_AURAS, "Invalid owned creature aura type");
            Creature* creature = GetOwnedCreature(player, step.get<uint32>("entry"));
            Require(creature != nullptr, "Aura type observation needs a present owned creature");
            return static_cast<double>(creature->GetAuraEffectsByType(AuraType(auraType)).size());
        }
        if (metric == "owned_creature_applied_aura_count")
        {
            Creature* creature = GetOwnedCreature(player, step.get<uint32>("entry"));
            Require(creature != nullptr, "Aura listing needs a present owned creature");
            return static_cast<double>(creature->GetAppliedAuras().size());
        }
        if (metric == "owned_creature_stat")
        {
            uint32 stat = step.get<uint32>("stat");
            Require(stat < MAX_STATS, "Invalid stat index");
            Creature* creature = GetOwnedCreature(player, step.get<uint32>("entry"));
            Require(creature != nullptr, "Stat observation needs a present owned creature");
            return creature->GetStat(Stats(stat));
        }
        if (metric == "owned_creature_armor")
        {
            Creature* creature = GetOwnedCreature(player, step.get<uint32>("entry"));
            Require(creature != nullptr, "Armor observation needs a present owned creature");
            return creature->GetArmor();
        }
        if (metric == "owned_creature_health_modifier")
        {
            Creature* creature = GetOwnedCreature(player, step.get<uint32>("entry"));
            Require(creature != nullptr, "Health modifier observation needs a present owned creature");
            switch (step.get<uint32>("part"))
            {
                case 0: return creature->GetFlatModifierValue(UNIT_MOD_HEALTH, BASE_VALUE);
                case 1: return creature->GetPctModifierValue(UNIT_MOD_HEALTH, BASE_PCT);
                case 2: return creature->GetFlatModifierValue(UNIT_MOD_HEALTH, TOTAL_VALUE);
                case 3: return creature->GetPctModifierValue(UNIT_MOD_HEALTH, TOTAL_PCT);
                default:
                    Require(false, "Health modifier part must be 0..3 (base value, base pct, total value, total pct)");
                    return 0.0;
            }
        }
        if (metric == "owned_creature_max_health" || metric == "owned_creature_health")
        {
            Creature* creature = GetOwnedCreature(player, step.get<uint32>("entry"));
            Require(creature != nullptr, "Health observation needs a present owned creature");
            return metric == "owned_creature_health" ? creature->GetHealth() : creature->GetMaxHealth();
        }
        if (metric == "owned_creature_virtual_item")
        {
            Creature* creature = GetOwnedCreature(player, step.get<uint32>("entry"));
            Require(creature != nullptr, "Virtual item observation needs a present owned creature");
            uint32 const slot = step.get<uint32>("slot", 0);
            Require(slot < MAX_EQUIPMENT_ITEMS, "Virtual item slot out of range");
            return creature->GetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + slot);
        }
        if (metric == "owned_creature_spell_hit_chance")
        {
            Creature* creature = GetOwnedCreature(player, step.get<uint32>("entry"));
            Require(creature != nullptr, "Spell hit observation needs a present owned creature");
            return creature->m_modSpellHitChance;
        }
        if (metric == "owned_creature_attackable")
        {
            Creature* creature = GetOwnedCreature(player, step.get<uint32>("entry"));
            Require(creature != nullptr, "Attack observation needs a present owned creature");
            return GetUnit(step.get<std::string>("target"))->IsValidAttackTarget(creature);
        }
        if (metric == "owned_creature_sent_faction")
        {
            Creature* creature = GetOwnedCreature(player, step.get<uint32>("entry"));
            Require(creature != nullptr, "Sent faction observation needs a present owned creature");
            Actor& viewer = _actors.at(step.get<std::string>("target"));
            auto itr = viewer.unitValues.find(creature->GetGUID().GetRawValue());
            if (itr == viewer.unitValues.end() || !itr->second.count(UNIT_FIELD_FACTIONTEMPLATE))
                return 0;
            return itr->second.at(UNIT_FIELD_FACTIONTEMPLATE);
        }
        if (metric == "owned_creature_victim")
        {
            Creature* creature = GetOwnedCreature(player, step.get<uint32>("entry"));
            Require(creature != nullptr, "Victim observation needs a present owned creature");
            return creature->GetVictim() == GetUnit(step.get<std::string>("target"));
        }
        if (metric == "owned_creature_distance_2d")
        {
            Creature* creature = GetOwnedCreature(player, step.get<uint32>("entry"));
            Require(creature != nullptr, "Distance observation needs a present owned creature");
            return creature->GetExactDist2d(GetUnit(step.get<std::string>("target")));
        }
        if (metric == "owned_creature_combat_reach" || metric == "owned_creature_position_x" ||
            metric == "owned_creature_position_y" || metric == "owned_creature_position_z")
        {
            Creature* creature = GetOwnedCreature(player, step.get<uint32>("entry"));
            Require(creature != nullptr, "Geometry observation needs a present owned creature");
            if (metric == "owned_creature_combat_reach")
                return double(creature->GetCombatReach());
            return double(metric == "owned_creature_position_x" ? creature->GetPositionX() :
                metric == "owned_creature_position_y" ? creature->GetPositionY() : creature->GetPositionZ());
        }
        if (metric == "owned_creature_copy_x" || metric == "owned_creature_copy_y")
        {
            uint32 const entry = step.get<uint32>("entry");
            uint32 const index = step.get<uint32>("index");
            Require(sObjectMgr->GetCreatureTemplate(entry) != nullptr, "Unknown creature entry in metric");
            std::vector<Creature*> const creatures = GetOwnedCreaturesSorted(player, entry);
            if (index >= creatures.size())
                return std::numeric_limits<double>::quiet_NaN();
            return double(metric == "owned_creature_copy_x"
                ? creatures[index]->GetPositionX() : creatures[index]->GetPositionY());
        }
        if (metric == "owned_creature_weapon_damage_min")
        {
            uint32 entry = step.get<uint32>("entry");
            Require(sObjectMgr->GetCreatureTemplate(entry) != nullptr, "Unknown creature entry in metric");
            std::list<Creature*> creatures;
            player->GetCreatureListWithEntryInGrid(creatures, entry, 100.0f);
            double lowest = 0.0;
            bool found = false;
            for (Creature* creature : creatures)
            {
                if (!creature->IsAlive() || creature->GetOwnerGUID() != player->GetGUID() ||
                    !player->InSamePhase(creature))
                    continue;
                double const damage = double(creature->GetFloatValue(UNIT_FIELD_MINDAMAGE));
                lowest = found ? std::min(lowest, damage) : damage;
                found = true;
            }
            return lowest;
        }
        if (metric == "bank_shows")
            return double(_actors.at(step.get<std::string>("actor")).bankShows);
        if (metric == "system_messages")
            return double(_actors.at(step.get<std::string>("actor")).systemMessages);
        if (metric == "challenge_start_responses")
            return double(_actors.at(step.get<std::string>("actor")).challengeStartResponses);
        if (metric == "challenge_start_code")
            return double(_actors.at(step.get<std::string>("actor")).challengeStartLastCode);
        if (metric == "pet_name_is")
        {
            Pet const* pet = player->GetPet();
            return pet && pet->GetName() == step.get<std::string>("text") ? 1.0 : 0.0;
        }
        if (metric == "system_message_contains")
        {
            std::string const needle = step.get<std::string>("text");
            auto const& lines = _actors.at(step.get<std::string>("actor")).systemMessageTexts;
            return std::any_of(lines.begin(), lines.end(), [&needle](std::string const& line)
                { return line.find(needle) != std::string::npos; }) ? 1.0 : 0.0;
        }
        if (metric == "chat_log_dropped")
        {
            Require(_chatLog.has_value(), "chat_log_dropped needs \"chat_log\": true");
            return double(_chatLog->Dropped());
        }
        if (metric == "chat_log_rows")
        {
            std::optional<uint8> const type = CoAChatLog::TypeByName(step.get<std::string>("chat_type"));
            Require(type.has_value(), "Unknown chat_log_rows type");
            Require(CoAChatLog::Flush(true), "chat_log_rows could not write the pending rows");
            Player* const sender = GetPlayer(step.get<std::string>("actor"));
            auto const text = step.get_optional<std::string>("chat_text");
            auto const channel = step.get_optional<std::string>("chat_channel");
            auto const subject = step.get_optional<std::string>("chat_subject");
            auto const emote = step.get_optional<uint32>("chat_emote");
            auto const name = step.get_optional<std::string>("chat_name");
            auto const targetName = step.get_optional<std::string>("chat_target_name");
            std::optional<uint32> target;
            if (auto const id = step.get_optional<std::string>("chat_target"))
                target = GetPlayer(*id)->GetGUID().GetCounter();
            auto const flag = [&step](char const* field) { return step.get_optional<bool>(field); };
            auto const hasPosition = flag("chat_has_position");
            auto const hasGroup = flag("chat_has_group");
            auto const hasGuild = flag("chat_has_guild");
            auto const hasMailId = flag("chat_has_mail_id");
            QueryResult result = CharacterDatabase.Query("SELECT message, subject, channel, target_guid, x, y, z, group_id, "
                "guild_id, mail_id, emote, name, target_name FROM coa_chat_log WHERE guid = {} AND type = {}", sender->GetGUID().GetCounter(), *type);
            uint32 count = 0;
            if (result)
            {
                do
                {
                    Field const* row = result->Fetch();
                    bool const positioned = row[4].Get<float>() != 0.0f || row[5].Get<float>() != 0.0f || row[6].Get<float>() != 0.0f;
                    if ((text && row[0].Get<std::string>() != *text) || (subject && row[1].Get<std::string>() != *subject)
                        || (channel && row[2].Get<std::string>() != *channel) || (target && row[3].Get<uint32>() != *target)
                        || (hasPosition && positioned != *hasPosition) || (hasGroup && (row[7].Get<uint32>() != 0) != *hasGroup)
                        || (hasGuild && (row[8].Get<uint32>() != 0) != *hasGuild)
                        || (hasMailId && (row[9].Get<uint32>() != 0) != *hasMailId) || (emote && row[10].Get<uint16>() != *emote)
                        || (name && row[11].Get<std::string>() != *name)
                        || (targetName && row[12].Get<std::string>() != *targetName))
                        continue;
                    ++count;
                } while (result->NextRow());
            }
            return double(count);
        }
        if (metric == "whispers_received")
        {
            ObjectGuid const from = GetPlayer(step.get<std::string>("from"))->GetGUID();
            std::string const text = step.get<std::string>("text");
            auto const& whispers = _actors.at(step.get<std::string>("actor")).whispers;
            return double(std::count_if(whispers.begin(), whispers.end(), [&](auto const& whisper)
                { return whisper.first == from && whisper.second == text; }));
        }
        if (metric == "whisper_contains")
        {
            std::string const needle = step.get<std::string>("text");
            auto const& whispers = _actors.at(step.get<std::string>("actor")).whispers;
            return std::any_of(whispers.begin(), whispers.end(), [&needle](auto const& whisper)
                { return whisper.second.find(needle) != std::string::npos; }) ? 1.0 : 0.0;
        }
        if (metric == "notifications")
            return double(_actors.at(step.get<std::string>("actor")).notifications);
        if (metric == "area_message_contains")
        {
            std::string const needle = step.get<std::string>("text");
            auto const& lines = _actors.at(step.get<std::string>("actor")).areaMessageTexts;
            return std::any_of(lines.begin(), lines.end(), [&needle](std::string const& line)
                { return line.find(needle) != std::string::npos; }) ? 1.0 : 0.0;
        }
        if (metric == "notification_contains")
        {
            std::string const needle = step.get<std::string>("text");
            auto const& lines = _actors.at(step.get<std::string>("actor")).notificationTexts;
            return std::any_of(lines.begin(), lines.end(), [&needle](std::string const& line)
                { return line.find(needle) != std::string::npos; }) ? 1.0 : 0.0;
        }
        if (metric == "mail_pool_item_count")
        {
            uint32 cache = step.get<uint32>("cache");
            std::string table = step.get<std::string>("table", "prestigious");
            Require(table == "callboard" || table == "prestigious", "Unknown cache reward table");
            static std::unordered_map<std::string, std::unordered_set<uint32>> pools;
            std::string const key = table + ":" + std::to_string(cache);
            auto found = pools.find(key);
            if (found == pools.end())
            {
                std::unordered_set<uint32> ids;
                std::string query = "SELECT `RewardItemId` FROM `ascension_" + table +
                    "_cache_reward` WHERE `CacheItemId` = " + std::to_string(cache);
                if (QueryResult result = WorldDatabase.Query(query.c_str()))
                    do
                    {
                        ids.insert(result->Fetch()[0].Get<uint32>());
                    } while (result->NextRow());
                Require(!ids.empty(), "The cache has no reward pool to check against");
                found = pools.emplace(key, std::move(ids)).first;
            }

            uint32 count = 0;
            for (Mail* mail : player->GetMails())
                for (MailItemInfo const& entry : mail->items)
                    if (found->second.count(entry.item_template))
                        ++count;
            return double(count);
        }
        if (metric == "cast_failure")
        {
            auto const& reasons = _actors.at(step.get<std::string>("actor")).castFailureReason;
            auto const found = reasons.find(spell);
            return found == reasons.end() ? 0.0 : double(found->second);
        }
        if (metric == "spell_cooldown_packet_ms")
        {
            auto const& packets = _actors.at(step.get<std::string>("actor")).spellCooldownPacketMs;
            auto const found = packets.find(spell);
            return found == packets.end() ? -1.0 : double(found->second);
        }
        if (metric == "spell_cooldown_modify_count")
        {
            auto const& packets = _actors.at(step.get<std::string>("actor")).spellCooldownModifyPackets;
            auto const found = packets.find(spell);
            return found == packets.end() ? 0.0 : double(found->second);
        }
        if (metric == "item_loot_releases")
            return _actors.at(step.get<std::string>("actor")).itemLootReleases;
        if (metric == "sent_aura_amount")
        {
            auto const& sent = _actors.at(step.get<std::string>("actor")).sentAuraAmounts;
            auto const found = sent.find(spell);
            Require(found != sent.end(), "No native aura amount packet was observed for the spell");
            uint32 effect = step.get<uint32>("effect", EFFECT_0);
            Require(effect < MAX_SPELL_EFFECTS, "Invalid aura effect index");
            return found->second[effect];
        }
        if (metric == "pet_autocast_enabled")
        {
            Pet* pet = player->GetPet();
            Require(pet != nullptr, "Pet autocast observation needs a current pet");
            for (uint8 index = 0; index < pet->GetPetAutoSpellSize(); ++index)
                if (pet->GetPetAutoSpellOnPos(index) == spell)
                    return 1;
            return 0;
        }
        if (metric == "pet_react_state")
        {
            Pet* pet = player->GetPet();
            Require(pet != nullptr, "Pet react state observation needs a current pet");
            return pet->GetReactState();
        }
        if (metric == "pet_free_talent_points")
        {
            Pet* pet = player->GetPet();
            Require(pet != nullptr, "Pet talent point observation needs a current pet");
            return pet->GetFreeTalentPoints();
        }
        if (metric == "pet_player_react_state")
        {
            Pet* pet = player->GetPet();
            Require(pet != nullptr, "Pet player react state observation needs a current pet");
            CharmInfo* charmInfo = pet->GetCharmInfo();
            return charmInfo ? charmInfo->GetPlayerReactState() : -1;
        }
        if (metric == "pet_loading")
        {
            Pet const* pet = player->GetPet();
            Require(pet != nullptr, "Pet loading observation needs a present pet");
            return pet->isBeingLoaded();
        }
        if (metric == "pet_casting")
        {
            Pet* pet = player->GetPet();
            Require(pet != nullptr, "Pet cast observation needs a present pet");
            return pet->HasUnitState(UNIT_STATE_CASTING) || pet->IsNonMeleeSpellCast(false);
        }
        if (metric == "pet_entry" || metric == "pet_aura_stacks" || metric == "pet_aura_amount" ||
            metric == "pet_aura_amplitude_ms" || metric == "pet_aura_duration_ms" || metric == "pet_max_health" ||
            metric == "pet_health" || metric == "pet_stat" ||
            metric == "pet_attack_power" || metric == "pet_run_speed_rate" || metric == "pet_is_banker" ||
            metric == "pet_display" || metric == "pet_native_display" || metric == "pet_scale" ||
            metric == "pet_flags" || metric == "pet_mirror_image" ||
            metric == "pet_knows_spell" ||
            metric == "pet_distance" || metric == "pet_bearing" || metric == "pet_spell_bar_count")
        {
            Creature* pet = player->GetGuardianPet();
            if (!pet)
                pet = player->GetCompanionPet();
            if (!pet && player->GetCritterGUID())
                pet = ObjectAccessor::GetCreatureOrPetOrVehicle(*player, player->GetCritterGUID());
            if (metric == "pet_entry")
                return pet ? pet->GetEntry() : 0;
            if (metric == "pet_is_banker")
                return pet && pet->HasNpcFlag(UNIT_NPC_FLAG_BANKER);
            if (metric == "pet_display")
                return pet ? pet->GetDisplayId() : 0;
            if (metric == "pet_flags")
                return pet ? pet->GetByteValue(UNIT_FIELD_BYTES_2, 2) : 0;
            if (metric == "pet_mirror_image")
                return pet && pet->HasUnitFlag2(UNIT_FLAG2_MIRROR_IMAGE) ? 1 : 0;
            if (metric == "pet_native_display")
                return pet ? pet->GetNativeDisplayId() : 0;
            if (metric == "pet_scale")
                return pet ? double(pet->GetObjectScale()) : 0.0;
            if (metric == "pet_bearing")
            {
                Require(pet, "Metric needs a pet");
                return double(player->GetRelativeAngle(pet)) * 180.0 / M_PI;
            }
            if (metric == "pet_spell_bar_count")
            {
                Require(pet && pet->GetCharmInfo(), "Metric needs a controllable pet");
                uint32 count = 0;
                for (uint8 index = 0; index < MAX_UNIT_ACTION_BAR_INDEX; ++index)
                {
                    UnitActionBarEntry const* entry = pet->GetCharmInfo()->GetActionBarEntry(index);
                    if (entry->IsActionBarForSpell() && entry->GetAction())
                        ++count;
                }
                return count;
            }
            if (metric == "pet_knows_spell")
                return pet && pet->IsPet() && pet->ToPet()->HasSpell(spell);
            if (!pet && (metric == "pet_aura_stacks" || metric == "pet_aura_amount" ||
                metric == "pet_aura_amplitude_ms" || metric == "pet_aura_duration_ms"))
                return 0;
            Require(pet != nullptr, "Metric needs a current pet");
            if (metric == "pet_distance")
                return player->GetExactDist2d(pet);
            if (metric == "pet_max_health")
                return pet->GetMaxHealth();
            if (metric == "pet_stat")
            {
                uint32 stat = step.get<uint32>("stat");
                Require(stat < MAX_STATS, "Invalid stat index");
                return pet->GetStat(Stats(stat));
            }
            if (metric == "pet_health")
                return pet->GetHealth();
            if (metric == "pet_attack_power")
                return pet->GetTotalAttackPowerValue(BASE_ATTACK);
            if (metric == "pet_run_speed_rate")
                return pet->GetSpeedRate(MOVE_RUN);
            Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown pet aura spell");
            ObjectGuid caster;
            if (auto id = step.get_optional<std::string>("caster"))
                caster = GetUnit(*id)->GetGUID();
            Aura* aura = pet ? pet->GetAura(spell, caster) : nullptr;
            if ((metric == "pet_aura_amount" || metric == "pet_aura_amplitude_ms") && aura)
            {
                uint32 effect = step.get<uint32>("effect", 0);
                Require(effect < MAX_SPELL_EFFECTS && aura->GetEffect(effect), "Pet aura effect does not exist");
                return metric == "pet_aura_amount" ? aura->GetEffect(effect)->GetAmount() :
                    aura->GetEffect(effect)->GetAmplitude();
            }
            if (metric == "pet_aura_duration_ms")
                return aura ? aura->GetDuration() : 0;
            return aura ? aura->GetStackAmount() : 0;
        }
        if (metric == "cooldown_ms")
            return player->GetSpellCooldownDelay(spell);
        if (metric == "vehicle_spell_cooldown_ms")
        {
            Creature const* base = player->GetVehicleCreatureBase();
            return base ? base->GetSpellCooldown(spell) : 0;
        }
        if (metric == "spell_charges")
            return player->GetSpellCharges(sSpellMgr->GetSpellInfo(spell)).Available;
        if (metric == "global_cooldown_ms")
            return player->GetGlobalCooldownMgr().GetGlobalCooldown(sSpellMgr->GetSpellInfo(spell));
        if (metric == "equipped_item")
        {
            uint32 slot = step.get<uint32>("slot");
            Require(slot < EQUIPMENT_SLOT_END, "Equipment observation needs a slot from 0 through 18");
            Item const* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, uint8(slot));
            return item ? item->GetEntry() : 0;
        }
        if (metric == "equip_result")
        {
            uint32 slot = step.get<uint32>("slot");
            Require(slot < EQUIPMENT_SLOT_END, "Equipment observation needs a slot from 0 through 18");
            Item* item = player->GetItemByEntry(step.get<uint32>("item"));
            Require(item != nullptr, "Equip result observation requires a carried item");
            uint16 destination = 0;
            return double(player->CanEquipItem(uint8(slot), destination, item, true));
        }
        if (metric == "vanity_owned")
            return AscensionVanityOwnership::OwnsItem(player, step.get<uint32>("item")) ? 1.0 : 0.0;
        if (metric == "visible_item")
        {
            uint32 slot = step.get<uint32>("slot");
            Require(slot < EQUIPMENT_SLOT_END, "Equipment observation needs a slot from 0 through 18");
            return player->GetUInt32Value(PLAYER_VISIBLE_ITEM_1_ENTRYID + slot * 2);
        }
        if (metric == "item_random_property" || metric == "item_suffix_factor" || metric == "item_enchantment" ||
            metric == "item_enchantment_duration" || metric == "item_guid" || metric == "item_soulbound" ||
            metric == "item_duration")
        {
            Item* item = player->GetItemByEntry(step.get<uint32>("item"));
            Require(item != nullptr, "Item observation requires a carried item");
            if (metric == "item_guid")
                return double(item->GetGUID().GetCounter());
            if (metric == "item_duration")
                return item->GetUInt32Value(ITEM_FIELD_DURATION);
            if (metric == "item_soulbound")
                return item->IsSoulBound();
            if (metric == "item_random_property")
                return item->GetItemRandomPropertyId();
            if (metric == "item_suffix_factor")
                return item->GetItemSuffixFactor();
            uint32 slot = step.get<uint32>("slot");
            Require(slot < MAX_ENCHANTMENT_SLOT, "Invalid enchantment observation slot");
            if (metric == "item_enchantment_duration")
            {
                player->UpdateEnchantmentDurations();
                return item->GetEnchantmentDuration(EnchantmentSlot(slot));
            }
            return item->GetEnchantmentId(EnchantmentSlot(slot));
        }
        if (metric == "item_count")
        {
            if (auto items = step.get_child_optional("items"))
            {
                uint32 total = 0;
                for (auto const& [key, entry] : *items)
                {
                    uint32 const item = entry.get_value<uint32>();
                    Require(sObjectMgr->GetItemTemplate(item) != nullptr, "Unknown item in metric");
                    total += player->GetItemCount(item);
                }
                return total;
            }
            uint32 item = step.get<uint32>("item");
            Require(sObjectMgr->GetItemTemplate(item) != nullptr, "Unknown item in metric");
            return player->GetItemCount(item);
        }
        if (metric == "bank_item_count")
        {
            uint32 item = step.get<uint32>("item");
            Require(sObjectMgr->GetItemTemplate(item) != nullptr, "Unknown item in metric");
            return player->GetItemCount(item, true) - player->GetItemCount(item, false);
        }
        if (metric == "token_count")
        {
            uint32 item = step.get<uint32>("item");
            Require(sObjectMgr->GetItemTemplate(item) != nullptr, "Unknown item in metric");
            uint32 count = 0;
            for (uint8 slot = CURRENCYTOKEN_SLOT_START; slot < CURRENCYTOKEN_SLOT_END; ++slot)
                if (Item* token = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot))
                    if (token->GetEntry() == item)
                        count += token->GetCount();
            return count;
        }
        if (metric == "monster_chat_count")
            return double(_actors.at(step.get<std::string>("actor")).monsterChats);
        if (metric == "item_spell_ppm")
        {
            uint32 item = step.get<uint32>("item");
            uint32 slot = step.get<uint32>("slot");
            ItemTemplate const* proto = sObjectMgr->GetItemTemplate(item);
            Require(proto != nullptr, "Unknown item in metric");
            Require(slot < MAX_ITEM_PROTO_SPELLS, "Item spell slot out of range");
            return proto->Spells[slot].SpellPPMRate;
        }
        if (metric == "item_sell_price" || metric == "item_quality")
        {
            uint32 item = step.get<uint32>("item");
            ItemTemplate const* proto = sObjectMgr->GetItemTemplate(item);
            Require(proto != nullptr, "Unknown item in metric");
            return metric == "item_quality" ? proto->Quality : proto->SellPrice;
        }
        if (metric == "creature_model_scale" || metric == "creature_model_display")
        {
            uint32 entry = step.get<uint32>("entry");
            CreatureTemplate const* proto = sObjectMgr->GetCreatureTemplate(entry);
            Require(proto != nullptr, "Unknown creature template in metric");
            auto const index = step.get_optional<uint32>("index");
            Require(!index || *index < proto->Models.size(), "Creature template has no model at that index");
            CreatureModel const* model = index ? &proto->Models[*index] : ObjectMgr::ChooseDisplayId(proto);
            Require(model != nullptr, "Creature template has no model");
            return metric == "creature_model_scale" ? double(model->DisplayScale)
                                                     : double(model->CreatureDisplayID);
        }
        if (metric == "pool_variant_count" || metric == "carried_variant_item_count")
        {
            auto isVariant = [](ItemTemplate const* proto)
            {
                std::string const& text = proto->Description;
                std::string tag;
                if (text.size() > 2 && text[0] == '@')
                {
                    size_t end = text.find('@', 1);
                    if (end != std::string::npos)
                        tag = text.substr(1, end - 1);
                }
                if (tag == "Heroic Dungeon" || tag == "Mythic Dungeon")
                    return false;
                if (proto->HasFlag(ITEM_FLAG_HEROIC_TOOLTIP))
                    return true;
                return tag.rfind("Heroic", 0) == 0 || tag.rfind("Mythic", 0) == 0 ||
                    tag.rfind("Ascended", 0) == 0;
            };
            if (metric == "carried_variant_item_count")
            {
                uint32 count = 0;
                for (uint8 slot = EQUIPMENT_SLOT_START; slot < INVENTORY_SLOT_ITEM_END; ++slot)
                    if (Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot))
                        if (ItemTemplate const* proto = item->GetTemplate())
                            if (isVariant(proto))
                                count += item->GetCount();
                for (uint8 bag = INVENTORY_SLOT_BAG_START; bag < INVENTORY_SLOT_BAG_END; ++bag)
                    if (Bag* container = player->GetBagByPos(bag))
                        for (uint32 slot = 0; slot < container->GetBagSize(); ++slot)
                            if (Item* item = container->GetItemByPos(uint8(slot)))
                                if (ItemTemplate const* proto = item->GetTemplate())
                                    if (isVariant(proto))
                                        count += item->GetCount();
                return double(count);
            }

            uint32 cache = step.get<uint32>("cache");
            std::string table = step.get<std::string>("table", "prestigious");
            Require(table == "callboard" || table == "prestigious", "Unknown cache reward table");
            uint32 variants = 0;
            std::string query = "SELECT i.Flags, i.description FROM ascension_" + table +
                "_cache_reward p JOIN item_template i ON i.entry = p.RewardItemId"
                " WHERE p.CacheItemId = " + std::to_string(cache);
            if (QueryResult result = WorldDatabase.Query(query.c_str()))
                do
                {
                    Field* fields = result->Fetch();
                    uint32 flags = fields[0].Get<uint32>();
                    std::string text = fields[1].Get<std::string>();
                    std::string tag;
                    if (text.size() > 2 && text[0] == '@')
                    {
                        size_t end = text.find('@', 1);
                        if (end != std::string::npos)
                            tag = text.substr(1, end - 1);
                    }
                    if (tag == "Heroic Dungeon" || tag == "Mythic Dungeon")
                        continue;
                    if ((flags & ITEM_FLAG_HEROIC_TOOLTIP) != 0 || tag.rfind("Heroic", 0) == 0 ||
                        tag.rfind("Mythic", 0) == 0 || tag.rfind("Ascended", 0) == 0)
                        ++variants;
                } while (result->NextRow());
            else
                Require(false, "The cache has no reward pool to check against");
            return double(variants);
        }
        if (metric == "pool_retired_item_count")
        {
            uint32 cache = step.get<uint32>("cache");
            std::string table = step.get<std::string>("table", "prestigious");
            Require(table == "callboard" || table == "prestigious", "Unknown cache reward table");
            uint32 retired = 0;
            std::string query = "SELECT i.description FROM ascension_" + table +
                "_cache_reward p JOIN item_template i ON i.entry = p.RewardItemId"
                " WHERE p.CacheItemId = " + std::to_string(cache);
            if (QueryResult result = WorldDatabase.Query(query.c_str()))
                do
                {
                    if (result->Fetch()[0].Get<std::string>().find("deprecated") != std::string::npos)
                        ++retired;
                } while (result->NextRow());
            else
                Require(false, "The cache has no reward pool to check against");
            return double(retired);
        }
        if (metric == "pool_row_count" || metric == "pool_item_present" || metric == "pool_wieldable_item_count")
        {
            uint32 cache = step.get<uint32>("cache");
            std::string table = step.get<std::string>("table", "prestigious");
            Require(table == "callboard" || table == "prestigious" || table == "fire_lord",
                "Unknown cache reward table");
            Require(table != "fire_lord" || cache == 2400040, "The fire_lord table holds Cache of the Fire Lord only");
            uint32 wanted = step.get<uint32>("item", 0);
            std::string query = table == "fire_lord" ?
                std::string("SELECT `ItemEntry` FROM `coa_mc_fire_lord_cache_pool`") :
                "SELECT `RewardItemId` FROM `ascension_" + table + "_cache_reward` WHERE `CacheItemId` = " +
                    std::to_string(cache);
            auto inventoryType = step.get_optional<uint32>("inventory_type");
            uint32 rows = 0;
            uint32 wieldable = 0;
            bool present = false;
            if (QueryResult result = WorldDatabase.Query(query.c_str()))
                do
                {
                    ++rows;
                    uint32 const itemId = result->Fetch()[0].Get<uint32>();
                    if (wanted && itemId == wanted)
                        present = true;
                    ItemTemplate const* proto = sObjectMgr->GetItemTemplate(itemId);
                    if (proto && (!inventoryType || proto->InventoryType == *inventoryType) &&
                        AscensionCacheRewards::CanWield(player, proto))
                        ++wieldable;
                } while (result->NextRow());
            else
                Require(false, "The cache has no reward pool to check against");
            Require(rows > 0, "The cache has an empty reward pool");
            if (metric == "pool_row_count")
                return double(rows);
            if (metric == "pool_wieldable_item_count")
                return double(wieldable);
            Require(wanted != 0, "pool_item_present needs an item to look for");
            return present ? 1.0 : 0.0;
        }
        if (metric == "free_inventory_slots")
            return double(player->GetFreeInventorySpace());
        if (metric == "has_achievement")
            return player->HasAchieved(step.get<uint32>("achievement")) ? 1.0 : 0.0;
        if (metric == "achievement_criteria_progress")
        {
            AchievementCriteriaEntry const* criteria = sAchievementCriteriaStore.LookupEntry(step.get<uint32>("criteria"));
            Require(criteria != nullptr, "achievement_criteria_progress needs a criteria from Achievement_Criteria.dbc");
            CriteriaProgress const* progress = player->GetAchievementMgr()->GetCriteriaProgress(criteria);
            return progress ? double(progress->counter) : 0.0;
        }
        if (metric == "has_title")
        {
            CharTitlesEntry const* title = sCharTitlesStore.LookupEntry(step.get<uint32>("title"));
            Require(title != nullptr, "has_title needs a title from CharTitles.dbc");
            return player->HasTitle(title) ? 1.0 : 0.0;
        }
        if (metric == "account_character_count")
        {
            QueryResult result = CharacterDatabase.Query("SELECT COUNT(*) FROM characters WHERE account = {}",
                player->GetSession()->GetAccountId());
            return result ? double(result->Fetch()[0].Get<uint64>()) : 0.0;
        }
        if (metric == "account_other_item_count")
        {
            QueryResult result = CharacterDatabase.Query(
                "SELECT CAST(COALESCE(SUM(i.count), 0) AS UNSIGNED) FROM item_instance i "
                "JOIN characters c ON c.guid = i.owner_guid "
                "WHERE c.account = {} AND c.guid <> {} AND i.itemEntry = {}",
                player->GetSession()->GetAccountId(), player->GetGUID().GetCounter(), step.get<uint32>("item"));
            return result ? double(result->Fetch()[0].Get<uint64>()) : 0.0;
        }
        if (metric == "personal_bank_tab_rows")
        {
            auto const [ownerKind, owner] = BankMoneyOwner(player, step);
            QueryResult result = CharacterDatabase.Query(
                "SELECT COUNT(*) FROM mod_ascension_bank_tab WHERE owner_kind = {} AND owner_id = {}", ownerKind, owner);
            return result ? double(result->Fetch()[0].Get<uint64>()) : 0.0;
        }
        if (metric == "personal_bank_money" || metric == "personal_bank_money_row")
        {
            auto const [ownerKind, owner] = BankMoneyOwner(player, step);
            QueryResult result = CharacterDatabase.Query(
                "SELECT money FROM mod_ascension_bank_money WHERE owner_kind = {} AND owner_id = {}", ownerKind, owner);
            if (metric == "personal_bank_money_row")
                return result ? 1.0 : 0.0;
            return result ? double(result->Fetch()[0].Get<uint64>()) : 0.0;
        }
        if (metric == "account_other_bank_item_count")
        {
            QueryResult result = CharacterDatabase.Query(
                "SELECT CAST(COALESCE(SUM(i.count), 0) AS UNSIGNED) FROM mod_ascension_bank_item b "
                "JOIN item_instance i ON i.guid = b.item_guid "
                "JOIN characters c ON c.guid = b.owner_id AND b.owner_kind = 0 "
                "WHERE c.account = {} AND c.guid <> {} AND i.itemEntry = {}",
                player->GetSession()->GetAccountId(), player->GetGUID().GetCounter(), step.get<uint32>("item"));
            return result ? double(result->Fetch()[0].Get<uint64>()) : 0.0;
        }
        if (metric == "account_other_at_login_flag")
        {
            uint32 const flag = step.get<uint32>("id");
            QueryResult result = CharacterDatabase.Query(
                "SELECT COUNT(*) FROM characters WHERE account = {} AND guid <> {} AND at_login & {} = {}",
                player->GetSession()->GetAccountId(), player->GetGUID().GetCounter(), flag, flag);
            return result ? double(result->Fetch()[0].Get<uint64>()) : 0.0;
        }
        if (metric == "account_other_mail_count" || metric == "account_other_foreign_mail_count")
        {
            std::string const foreignOnly = metric == "account_other_foreign_mail_count"
                ? Acore::StringFormat(" AND m.messageType = {} AND m.sender <> m.receiver", uint32(MAIL_NORMAL))
                : std::string();
            QueryResult result = CharacterDatabase.Query(
                "SELECT COUNT(*) FROM mail m JOIN characters c ON c.guid = m.receiver "
                "WHERE c.account = {} AND c.guid <> {}{}",
                player->GetSession()->GetAccountId(), player->GetGUID().GetCounter(), foreignOnly);
            return result ? double(result->Fetch()[0].Get<uint64>()) : 0.0;
        }
        if (metric == "economy_log_queued")
            return double(CoAEconomyLog::QueuedRows(player));
        if (metric == "economy_log_rows")
        {
            std::optional<CoAEconomyEvent> const event = CoAEconomyLog::EventByName(step.get<std::string>("economy_event"));
            Require(event.has_value(), "Unknown economy_log_rows event");
            if (step.get<bool>("economy_save", true))
            {
                CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
                player->SaveToDB(trans, false, false);
                TransactionCallback saved = CharacterDatabase.AsyncCommitTransaction(trans);
                Require(saved.m_future.get(), "economy_log_rows save transaction failed");
            }
            std::string filter;
            if (uint32 const item = step.get<uint32>("item", 0))
                filter += Acore::StringFormat(" AND item_entry = {}", item);
            for (auto const& [field, column] : {std::pair{"economy_count", "item_count"}, std::pair{"economy_gold", "gold"},
                     std::pair{"economy_tokens", "tokens"}, std::pair{"economy_cost_item", "cost_item"},
                     std::pair{"economy_cost_count", "cost_count"}, std::pair{"economy_source", "source"}})
                if (auto const value = step.get_optional<int64>(field))
                    filter += Acore::StringFormat(" AND {} = {}", column, *value);
            if (auto const tokens = step.get_optional<int64>("economy_min_tokens"))
                filter += Acore::StringFormat(" AND tokens >= {}", *tokens);
            if (auto const other = step.get_optional<std::string>("economy_other"))
            {
                Player* const party = GetPlayer(*other);
                Require(party != nullptr, "economy_other needs a player actor");
                filter += Acore::StringFormat(" AND other_guid = {}", party->GetGUID().GetCounter());
            }
            if (auto const other = step.get_optional<std::string>("economy_other_account"))
            {
                Player* const party = GetPlayer(*other);
                Require(party != nullptr, "economy_other_account needs a player actor");
                filter += Acore::StringFormat(" AND other_account = {}", party->GetSession()->GetAccountId());
            }
            if (auto const entry = step.get_optional<uint32>("economy_item_of"))
            {
                Item* const held = player->GetItemByEntry(*entry);
                Require(held != nullptr, "economy_item_of needs a carried item");
                filter += Acore::StringFormat(" AND item_guid = {}", held->GetGUID().GetCounter());
            }
            QueryResult result = CharacterDatabase.Query("SELECT COUNT(*) FROM coa_economy_log WHERE guid = {} AND event = {}{}",
                player->GetGUID().GetCounter(), uint32(*event), filter);
            Require(result != nullptr, "economy_log_rows could not read coa_economy_log");
            return double(result->Fetch()[0].Get<uint64>());
        }
        if (metric == "mail_count" || metric == "mail_item_count" || metric == "mail_has_item")
        {
            uint32 mails = 0, items = 0;
            uint32 wanted = step.get<uint32>("item", 0);
            bool found = false;
            for (Mail* mail : player->GetMails())
            {
                ++mails;
                for (MailItemInfo const& entry : mail->items)
                {
                    ++items;
                    if (wanted && entry.item_template == wanted)
                        found = true;
                }
            }
            if (metric == "mail_count")
                return double(mails);
            if (metric == "mail_item_count")
                return double(items);
            Require(wanted != 0, "mail_has_item needs the item to look for");
            return found ? 1.0 : 0.0;
        }
        if (metric == "mail_money" || metric == "mail_min_expire_days")
        {
            uint64 money = 0;
            std::optional<int64> minExpireDays;
            int64 const now = int64(GameTime::GetGameTime().count());
            for (Mail* mail : player->GetMails())
            {
                if (!mail->money)
                    continue;
                money += mail->money;
                int64 const days = (int64(mail->expire_time) - now + DAY - 1) / DAY;
                minExpireDays = minExpireDays ? std::min(*minExpireDays, days) : days;
            }
            if (metric == "mail_money")
                return double(money);
            return double(minExpireDays.value_or(0));
        }
        if (metric == "cache_token_count" || metric == "cache_token_stage" ||
            metric == "cache_token_present")
        {
            uint32 cache = step.get<uint32>("cache");
            uint32 wanted = step.get<uint32>("item", 0);
            std::string query = "SELECT `RewardItemId`, `TokenStage` FROM "
                "`ascension_cache_content_token` WHERE `CacheItemId` = " + std::to_string(cache);
            uint32 rows = 0;
            uint32 highest = 0;
            bool present = false;
            if (QueryResult result = WorldDatabase.Query(query.c_str()))
                do
                {
                    Field* fields = result->Fetch();
                    ++rows;
                    uint32 stage = uint32(fields[1].Get<uint8>());
                    if (stage > highest)
                        highest = stage;
                    if (wanted && fields[0].Get<uint32>() == wanted)
                        present = true;
                } while (result->NextRow());
            if (metric == "cache_token_count")
                return double(rows);
            if (metric == "cache_token_stage")
                return double(highest);
            Require(wanted != 0, "cache_token_present needs a token to look for");
            return present ? 1.0 : 0.0;
        }
        if (metric == "carried_item_count" || metric == "carried_pool_item_count")
        {
            static std::unordered_map<std::string, std::unordered_set<uint32>> pools;
            std::unordered_set<uint32> const* pool = nullptr;
            if (metric == "carried_pool_item_count")
            {
                uint32 cache = step.get<uint32>("cache");
                std::string table = step.get<std::string>("table", "prestigious");
                Require(table == "callboard" || table == "prestigious" || table == "loot" || table == "fire_lord",
                    "Unknown cache reward table");
                Require(table != "fire_lord" || cache == 2400040,
                    "The fire_lord table holds Cache of the Fire Lord only");
                uint32 const reference = step.get<uint32>("reference", 0);
                std::string key = table + ":" + std::to_string(cache) + ":" + std::to_string(reference);
                auto found = pools.find(key);
                if (found == pools.end())
                {
                    std::unordered_set<uint32> ids;
                    std::string const entry = std::to_string(cache);
                    std::string query = reference
                        ? "SELECT `Item` FROM `reference_loot_template` WHERE `Reference` = 0 AND `Entry` = " +
                            std::to_string(reference)
                        : table == "fire_lord"
                        ? std::string("SELECT `ItemEntry` FROM `coa_mc_fire_lord_cache_pool`")
                        : table == "loot"
                        ? "SELECT `Item` FROM `item_loot_template` WHERE `Reference` = 0 AND `Entry` = " + entry +
                            " UNION SELECT `r`.`Item` FROM `reference_loot_template` `r` JOIN `item_loot_template` `i`"
                            " ON `r`.`Entry` = `i`.`Reference` WHERE `r`.`Reference` = 0 AND `i`.`Entry` = " + entry
                        : "SELECT `RewardItemId` FROM `ascension_" + table + "_cache_reward` WHERE `CacheItemId` = " +
                            entry;
                    if (QueryResult result = WorldDatabase.Query(query.c_str()))
                        do
                        {
                            ids.insert(result->Fetch()[0].Get<uint32>());
                        } while (result->NextRow());
                    Require(!ids.empty(), "The cache has no reward pool to check against");
                    found = pools.emplace(key, std::move(ids)).first;
                }
                pool = &found->second;
            }
            auto excluded = step.get_optional<uint32>("exclude");
            uint32 const minRequiredLevel = step.get<uint32>("min_required_level", 0);
            uint32 const maxRequiredLevel = step.get<uint32>("max_required_level", STRONG_MAX_LEVEL);
            auto dominantStat = step.get_optional<uint32>("dominant_stat");
            auto offStat = step.get_optional<uint32>("off_stat");
            auto quality = step.get_optional<uint32>("quality");
            auto belowArmorClass = step.get_optional<uint32>("below_armor_class");
            bool const unwearable = step.get<bool>("unwearable", false);
            bool const tankStats = step.get<bool>("tank_stats", false);
            auto strongestAttributes = [](ItemTemplate const* proto)
            {
                std::array<int32, ITEM_MOD_SPIRIT + 1> attributes{};
                for (uint32 index = 0; index < proto->StatsCount && index < MAX_ITEM_PROTO_STATS; ++index)
                {
                    uint32 const type = proto->ItemStat[index].ItemStatType;
                    if (type >= ITEM_MOD_AGILITY && type <= ITEM_MOD_SPIRIT && proto->ItemStat[index].ItemStatValue > 0)
                        attributes[type] += proto->ItemStat[index].ItemStatValue;
                }
                int32 const strongest = *std::max_element(attributes.begin(), attributes.end());
                std::unordered_set<uint32> stats;
                for (uint32 type = ITEM_MOD_AGILITY; strongest > 0 && type <= ITEM_MOD_SPIRIT; ++type)
                    if (attributes[type] == strongest)
                        stats.insert(type);
                return stats;
            };
            uint32 count = 0;
            auto countItem = [player, pool, &count, &excluded, minRequiredLevel, maxRequiredLevel, &dominantStat,
                &offStat, &quality, &belowArmorClass, unwearable, tankStats, &strongestAttributes](Item* item)
            {
                if (excluded && item->GetEntry() == *excluded)
                    return;
                if (tankStats)
                {
                    ItemTemplate const* proto = item->GetTemplate();
                    bool tank = false;
                    for (uint32 index = 0; index < proto->StatsCount && index < MAX_ITEM_PROTO_STATS; ++index)
                    {
                        switch (proto->ItemStat[index].ItemStatType)
                        {
                            case ITEM_MOD_DEFENSE_SKILL_RATING:
                            case ITEM_MOD_DODGE_RATING:
                            case ITEM_MOD_PARRY_RATING:
                            case ITEM_MOD_BLOCK_RATING:
                            case ITEM_MOD_BLOCK_VALUE:
                                tank = tank || proto->ItemStat[index].ItemStatValue > 0;
                                break;
                            default:
                                break;
                        }
                    }
                    if (!tank)
                        return;
                }
                if (unwearable && (!item->GetSkill() || player->GetSkillValue(item->GetSkill())))
                    return;
                uint32 const requiredLevel = item->GetTemplate()->RequiredLevel;
                if (requiredLevel < minRequiredLevel || requiredLevel > maxRequiredLevel)
                    return;
                ItemTemplate const* base = sObjectMgr->GetItemTemplate(ItemScaling::BaseEntry(item->GetEntry()));
                if (quality && (base ? base : item->GetTemplate())->Quality != *quality)
                    return;
                ItemTemplate const* proto = base ? base : item->GetTemplate();
                if (belowArmorClass && (proto->Class != ITEM_CLASS_ARMOR || proto->InventoryType == INVTYPE_CLOAK ||
                    proto->SubClass < ITEM_SUBCLASS_ARMOR_CLOTH || proto->SubClass >= *belowArmorClass))
                    return;
                std::unordered_set<uint32> const strongest = strongestAttributes(base ? base : item->GetTemplate());
                if (dominantStat && !strongest.count(*dominantStat))
                    return;
                if (offStat && (strongest.empty() || strongest.count(*offStat)))
                    return;
                if (!pool || pool->count(ItemScaling::BaseEntry(item->GetEntry())))
                    count += item->GetCount();
            };
            for (uint8 slot = EQUIPMENT_SLOT_START; slot < INVENTORY_SLOT_ITEM_END; ++slot)
                if (Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot))
                    countItem(item);
            for (uint8 bag = INVENTORY_SLOT_BAG_START; bag < INVENTORY_SLOT_BAG_END; ++bag)
                if (Bag* container = player->GetBagByPos(bag))
                    for (uint32 slot = 0; slot < container->GetBagSize(); ++slot)
                        if (Item* item = container->GetItemByPos(uint8(slot)))
                            countItem(item);
            return count;
        }
        if (metric == "carried_statless_armor_count")
        {
            uint32 count = 0;
            auto countItem = [&count](Item* item)
            {
                ItemTemplate const* proto = item->GetTemplate();
                if (proto->Class == ITEM_CLASS_ARMOR && proto->StatsCount == 0 &&
                    proto->ScalingStatDistribution == 0 && proto->RandomProperty == 0 && proto->RandomSuffix == 0)
                    ++count;
            };
            for (uint8 slot = EQUIPMENT_SLOT_START; slot < INVENTORY_SLOT_ITEM_END; ++slot)
                if (Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot))
                    countItem(item);
            for (uint8 bag = INVENTORY_SLOT_BAG_START; bag < INVENTORY_SLOT_BAG_END; ++bag)
                if (Bag* container = player->GetBagByPos(bag))
                    for (uint32 slot = 0; slot < container->GetBagSize(); ++slot)
                        if (Item* item = container->GetItemByPos(uint8(slot)))
                            countItem(item);
            return count;
        }
        if (metric == "carried_item_level" || metric == "carried_item_required_level" ||
            metric == "carried_item_armor" || metric == "carried_item_scaling_level" ||
            metric == "carried_item_stat")
        {
            uint32 const baseEntry = step.get<uint32>("item");
            uint32 const statType = metric == "carried_item_stat" ? step.get<uint32>("stat") : 0;
            Require(sObjectMgr->GetItemTemplate(baseEntry) != nullptr, "Unknown item in metric");
            uint32 highest = 0;
            auto inspect = [&](Item* item)
            {
                if (ItemScaling::BaseEntry(item->GetEntry()) != baseEntry)
                    return;
                ItemTemplate const* proto = LocalLevelScaling::InstanceTemplateFor(item, item->GetTemplate());
                uint32 value = proto->ItemLevel;
                if (metric == "carried_item_required_level")
                    value = proto->RequiredLevel;
                else if (metric == "carried_item_armor")
                    value = proto->Armor;
                else if (metric == "carried_item_scaling_level")
                    value = NativeItemScaling::InstanceLevel(item);
                else if (metric == "carried_item_stat")
                {
                    value = 0;
                    for (uint32 i = 0; i < proto->StatsCount && i < MAX_ITEM_PROTO_STATS; ++i)
                        if (proto->ItemStat[i].ItemStatType == statType && proto->ItemStat[i].ItemStatValue > 0)
                            value += uint32(proto->ItemStat[i].ItemStatValue);
                }
                highest = std::max(highest, value);
            };
            for (uint8 slot = EQUIPMENT_SLOT_START; slot < INVENTORY_SLOT_ITEM_END; ++slot)
                if (Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot))
                    inspect(item);
            for (uint8 bag = INVENTORY_SLOT_BAG_START; bag < INVENTORY_SLOT_BAG_END; ++bag)
                if (Bag* container = player->GetBagByPos(bag))
                    for (uint32 slot = 0; slot < container->GetBagSize(); ++slot)
                        if (Item* item = container->GetItemByPos(uint8(slot)))
                            inspect(item);
            return highest;
        }
        if (metric == "quest_status" || metric == "quest_takeable")
        {
            uint32 quest = step.get<uint32>("quest");
            Quest const* questTemplate = sObjectMgr->GetQuestTemplate(quest);
            Require(questTemplate != nullptr, "Unknown quest in metric");
            return metric == "quest_status" ? double(player->GetQuestStatus(quest))
                : double(player->CanTakeQuest(questTemplate, false));
        }
        if (metric == "quest_log_slot")
        {
            uint16 const slot = player->FindQuestSlot(step.get<uint32>("quest"));
            return slot < MAX_QUEST_LOG_SIZE ? double(slot) : -1.0;
        }
        if (metric == "quest_log_client_slot" || metric == "quest_log_client_count")
        {
            uint32 const quest = step.get<uint32>("quest");
            for (uint16 slot = 0; slot < NATIVE_QUEST_LOG_SIZE; ++slot)
            {
                uint16 const field = PLAYER_QUEST_LOG_1_1 + slot * MAX_QUEST_OFFSET;
                if (player->GetUInt32Value(field + QUEST_ID_OFFSET) != quest)
                    continue;

                if (metric == "quest_log_client_slot")
                    return double(slot);

                uint32 const index = step.get<uint32>("index", 0);
                Require(index < QUEST_OBJECTIVES_COUNT, "Invalid quest objective index");
                return double(uint16(player->GetUInt64Value(field + QUEST_COUNTS_OFFSET) >> (index * 16)));
            }
            return -1.0;
        }
        if (metric == "quest_log_sent_slot_at_extended_state")
        {
            auto const& sent = _actors.at(step.get<std::string>("actor")).questLogSentAtExtendedState;
            auto const found = sent.find(uint16(step.get<uint32>("slot")));
            return found == sent.end() ? -1.0 : double(found->second);
        }
        if (metric == "quest_poi_count")
            return QuestPoiCount(_actors.at(step.get<std::string>("actor")), step.get<uint32>("quest"));
        if (metric == "quest_log_has_room")
            return double(player->SatisfyQuestLog(false));
        if (metric == "quest_objective_count")
        {
            uint16 slot = player->FindQuestSlot(step.get<uint32>("quest"));
            Require(slot < MAX_QUEST_LOG_SIZE, "Quest is not in the quest log");
            uint32 index = step.get<uint32>("index", 0);
            Require(index < QUEST_OBJECTIVES_COUNT, "Invalid quest objective index");
            return double(player->GetQuestSlotCounter(slot, index));
        }
        if (metric == "dialog_status")
        {
            uint32 entry = step.get<uint32>("entry");
            Require(sObjectMgr->GetCreatureTemplate(entry) != nullptr, "Unknown creature entry in metric");
            Creature* giver = GetGiver(player, entry);
            return giver ? double(player->GetQuestDialogStatus(giver)) : 0.0;
        }
        if (metric == "ball_offer_count" || metric == "ball_offers_quest")
        {
            Require(AscensionWisdomball::UsableBall(player) != nullptr, "No wisdomball is within reach of the player");
            std::vector<uint32> const offered = AscensionWisdomball::OfferedQuests(player);
            if (metric == "ball_offer_count")
                return double(offered.size());
            uint32 quest = step.get<uint32>("quest");
            Require(sObjectMgr->GetQuestTemplate(quest) != nullptr, "Unknown quest in metric");
            return std::count(offered.begin(), offered.end(), quest) ? 1.0 : 0.0;
        }
        if (metric == "ball_carried_count" || metric == "ball_carried_quest"
            || metric == "ball_turn_in_count" || metric == "ball_turn_in_quest")
        {
            Require(AscensionWisdomball::UsableBall(player) != nullptr, "No wisdomball is within reach of the player");
            bool const handIn = metric.rfind("ball_turn_in", 0) == 0;
            std::vector<uint32> const listed = handIn ? AscensionWisdomball::TurnInQuests(player)
                : AscensionWisdomball::CarriedQuests(player);
            if (metric == "ball_carried_count" || metric == "ball_turn_in_count")
                return double(listed.size());
            uint32 quest = step.get<uint32>("quest");
            Require(sObjectMgr->GetQuestTemplate(quest) != nullptr, "Unknown quest in metric");
            return std::count(listed.begin(), listed.end(), quest) ? 1.0 : 0.0;
        }
        if (metric == "gossip_text")
        {
            uint32 id = step.get<uint32>("id");
            return sObjectMgr->GetGossipText(id) != nullptr ? 1.0 : 0.0;
        }
        if (metric == "quest_menu_items")
            return player->PlayerTalkClass->GetQuestMenu().GetMenuItemCount();
        if (metric == "quest_menu_has")
            return player->PlayerTalkClass->GetQuestMenu().HasItem(step.get<uint32>("quest")) ? 1.0 : 0.0;
        if (metric == "player_setting")
        {
            PlayerSettingVector const* values = player->FindPlayerSettings(step.get<std::string>("source"));
            uint32 const index = step.get<uint32>("index");
            return values && index < values->size() ? double((*values)[index].value) : 0.0;
        }
        if (metric == "wildcard_starter_spells_known")
        {
            auto const& starters = AscensionWildcardStarterData::OtherAbilities;
            return double(std::count_if(starters.begin(), starters.end(),
                [player](auto const& starter) { return player->HasSpell(starter.SpellId); }));
        }
        if (metric == "wildcard_spells_known")
        {
            std::vector<AscensionWildcard::Slot> const slots = AscensionWildcard::Slots(player);
            return double(std::count_if(slots.begin(), slots.end(), [player](AscensionWildcard::Slot const& slot)
            {
                uint32 const spellId = slot.EntryId ? WildcardSpell(slot) : 0;
                return spellId && player->HasSpell(spellId);
            }));
        }
        if (metric == "wildcard_cards_pending")
            return double(AscensionWildcard::Collection(player).Pending.size());
        if (metric == "wildcard_cards_collected")
            return double(AscensionWildcard::Collection(player).Collected.size());
        if (metric == "wildcard_bonus_pack_progress")
            return double(AscensionWildcard::Collection(player).BonusProgress);
        if (metric == "wildcard_roll_cards_set" || metric == "wildcard_roll_cards_used")
        {
            AscensionWildcard::RollCardSlots const cards = AscensionWildcard::RollCards(player);
            bool const used = metric == "wildcard_roll_cards_used";
            return double(std::count_if(cards.begin(), cards.end(), [used](AscensionWildcard::CardSlot const& slot)
                { return slot.Card && (!used || slot.Used); }));
        }
        if (metric == "player_class")
            return player->getClass();
        if (metric == "name_query_race")
        {
            uint8 race = player->getRace();
            sScriptMgr->OnPlayerGetNameQueryRace(player, race);
            return race;
        }
        if (metric == "cached_class")
        {
            CharacterCacheEntry const* cached = sCharacterCache->GetCharacterCacheByGuid(player->GetGUID());
            return cached ? cached->Class : 0;
        }
        if (metric == "at_login_flag")
            return player->HasAtLoginFlag(AtLoginFlags(step.get<uint32>("id"))) ? 1.0 : 0.0;
        if (metric == "server_packets")
        {
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            if (auto row = step.get_optional<uint32>("row"))
            {
                auto const found = actor.selectedPacketRowCounts.find({ uint16(step.get<uint32>("opcode")), *row });
                return found == actor.selectedPacketRowCounts.end() ? 0.0 : double(found->second);
            }
            auto const& packets = actor.extensionPackets;
            auto const found = packets.find(uint16(step.get<uint32>("opcode")));
            return found == packets.end() ? 0.0 : double(found->second);
        }
        if (metric == "known_entry_rank")
        {
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            auto const found = actor.extensionPayloads.find(KnownEntriesOpcode);
            if (found == actor.extensionPayloads.end() || found->second.empty())
                return -1;
            std::string const& payload = found->second.back();
            std::vector<AscensionCoATalentState::KnownEntry> known;
            if (!AscensionCoATalentState::ParseKnownEntriesUpload(
                reinterpret_cast<uint8 const*>(payload.data()), payload.size(), known))
                return -1;
            uint32 const entryId = step.get<uint32>("entry");
            auto const selected = std::find_if(known.begin(), known.end(), [entryId](auto const& entry)
            {
                return entry.EntryId == entryId;
            });
            return selected == known.end() ? 0 : selected->Rank;
        }
        if (metric == "world_state")
        {
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            auto const found = actor.worldStates.find(step.get<uint32>("variable"));
            return found == actor.worldStates.end() ? -1 : int64(found->second);
        }
        if (metric == "server_packet_guid_of" || metric == "server_packet_position_of")
        {
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            auto const found = actor.extensionPayloads.find(uint16(step.get<uint32>("opcode")));
            if (found == actor.extensionPayloads.end() || found->second.empty())
                return -1;
            std::string const& last = found->second.back();
            ByteBuffer payload;
            payload.append(reinterpret_cast<uint8 const*>(last.data()), last.size());
            std::size_t const offset = step.get<uint32>("offset", 0);
            Unit* target = GetUnit(step.get<std::string>("target"));
            if (metric == "server_packet_guid_of")
            {
                if (payload.size() < offset + sizeof(uint64))
                    return -1;
                return payload.read<uint64>(offset) == target->GetGUID().GetRawValue() ? 1.0 : 0.0;
            }
            if (payload.size() < offset + sizeof(uint32) + 3 * sizeof(float))
                return -1;
            float const x = payload.read<float>(offset + 4);
            float const y = payload.read<float>(offset + 8);
            float const z = payload.read<float>(offset + 12);
            return payload.read<uint32>(offset) == target->GetMapId()
                && std::fabs(x - target->GetPositionX()) < 0.05f && std::fabs(y - target->GetPositionY()) < 0.05f
                && std::fabs(z - target->GetPositionZ()) < 0.05f ? 1.0 : 0.0;
        }
        if (metric == "server_packet_u8" || metric == "server_packet_u16" || metric == "server_packet_u32"
            || metric == "server_packet_float")
        {
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            uint16 const opcode = uint16(step.get<uint32>("opcode"));
            std::string const* payload = nullptr;
            if (auto row = step.get_optional<uint32>("row"))
            {
                auto const found = actor.selectedPacketRows.find({ opcode, *row });
                if (found != actor.selectedPacketRows.end())
                    payload = &found->second;
            }
            else
            {
                auto const found = actor.extensionPayloads.find(opcode);
                if (found != actor.extensionPayloads.end() && !found->second.empty())
                    payload = &found->second.back();
            }
            uint32 const index = step.get<uint32>("index", 0);
            if (!payload || payload->empty())
                return -1;
            std::size_t offset = step.get<uint32>("offset", 0);
            for (uint32 strings = step.get<uint32>("skip_strings", 0); strings; --strings)
            {
                offset = payload->find('\0', offset);
                if (offset == std::string::npos)
                    return -1;
                ++offset;
            }
            std::size_t const fieldSize = metric == "server_packet_u8" ? sizeof(uint8)
                : metric == "server_packet_u16" ? sizeof(uint16) : sizeof(uint32);
            offset += std::size_t(index) * fieldSize;
            if (metric == "server_packet_float" && step.get<bool>("from_end", false))
            {
                std::size_t const tail = (std::size_t(index) + 1) * sizeof(uint32);
                if (tail > payload->size())
                    return -1;
                offset = payload->size() - tail;
            }
            if (offset > payload->size() || payload->size() - offset < fieldSize)
                return -1;
            uint32 value = 0;
            for (std::size_t byte = 0; byte < fieldSize; ++byte)
                value |= uint32(uint8((*payload)[offset + byte])) << (byte * 8);
            if (metric == "server_packet_float")
            {
                float const number = std::bit_cast<float>(value);
                return std::isfinite(number) ? double(number) : -1;
            }
            return value;
        }
        if (metric == "quest_log_sent_level" || metric == "quest_log_sent_xp")
            return SentQuestLogField(player, step, metric == "quest_log_sent_level"
                ? AscensionQuestLog::LevelField : AscensionQuestLog::RewardXPField);
        if (metric == "quest_log_sent_level_count")
        {
            uint16 const slot = player->FindQuestSlot(step.get<uint32>("quest"));
            Require(slot < NATIVE_QUEST_LOG_SIZE, "The quest is not in the quest log");
            auto const& updates = _actors.at(step.get<std::string>("actor")).addonFieldUpdates;
            auto const found = updates.find(AscensionQuestLog::LevelField + slot);
            return found == updates.end() ? 0 : found->second;
        }
        if (metric == "sent_average_item_level")
            return SentAddonField<float>(player, step, AverageItemLevelAddonField);
        if (metric == "sent_average_item_level_count")
            return double(SentAddonFieldUpdates(player, step, AverageItemLevelAddonField).size());
        if (metric == "sent_loot_preview_flag")
            return SentAddonField<uint32>(player, step, ItemLadder::PreviewAddonField);
        if (metric == "sent_loot_preview_flag_count")
            return double(SentAddonFieldUpdates(player, step, ItemLadder::PreviewAddonField).size());
        if (metric == "server_packet_contains")
        {
            Actor const& actor = _actors.at(step.get<std::string>("actor"));
            uint16 const opcode = uint16(step.get<uint32>("opcode"));
            std::string const needle = step.get<std::string>("text");
            if (auto row = step.get_optional<uint32>("row"))
            {
                auto const found = actor.selectedPacketRows.find({ opcode, *row });
                return found != actor.selectedPacketRows.end() && found->second.find(needle) != std::string::npos;
            }
            auto const found = actor.extensionPayloads.find(opcode);
            bool const contains = found != actor.extensionPayloads.end() && std::any_of(found->second.begin(),
                found->second.end(), [&needle](std::string const& payload)
                { return payload.find(needle) != std::string::npos; });
            return contains ? 1.0 : 0.0;
        }
        throw std::runtime_error("Unknown metric: " + metric);
    }

    void RunStep(Tree const& step)
    {
        if (!_stepStarted)
        {
            _stepStarted = true;
            _stepTime = GameTime::Now();
            std::string const stepAction = step.get<std::string>("action", "");
            _stepWaiting = stepAction == "wait";
            _stepWindow = _stepWaiting ? step.get<uint32>("ms", 0) : stepAction == "cast_until_aura"
                ? uint64(step.get<uint32>("every_ms", 0)) * step.get<uint32>("max_casts", 0)
                : step.get<uint32>("within_ms", 0);
        }
        if (_stepWaiting && GameElapsed(_stepTime) < _stepWindow)
            return;
        std::string action = step.get<std::string>("action");
        Tree record;
        record.put("index", _completed);
        record.put("action", action);
        record.put("label", step.get<std::string>("label", action));
        if (action == "wait")
        {
            if (GameElapsed(_stepTime) < step.get<uint32>("ms"))
                return;
        }
        else if (action == "client_packet")
        {
            Player* player = GetPlayer(step.get<std::string>("actor"));
            if (auto spell = step.get_optional<uint32>("cast_before"))
            {
                Require(player->HasActiveSpell(*spell), "Packet prerequisite spell is not active");
                SpellCastTargets targets;
                targets.SetUnitTarget(player);
                WorldPacket cast(CMSG_CAST_SPELL, 64);
                cast << uint8(++_castCount) << *spell << uint8(0);
                targets.Write(cast);
                player->GetSession()->HandleCastSpellOpcode(cast);
            }
            if (auto loading = step.get_optional<bool>("pet_loading_before"))
            {
                Pet* pet = player->GetPet();
                Require(pet != nullptr, "Packet loading observation needs a present pet");
                record.put("pet_loading_before", pet->isBeingLoaded());
                Require(pet->isBeingLoaded() == *loading, "Unexpected pet loading state before packet");
            }
            WorldPacket request(uint16(step.get<uint32>("opcode")), 64);
            if (auto const fields = step.get_child_optional("fields"))
                for (auto const& [position, field] : *fields)
                    for (auto const& [kind, value] : field)
                    {
                        if (kind == "u8")
                            request << uint8(value.get_value<uint32>());
                        else if (kind == "u32")
                            request << value.get_value<uint32>();
                        else if (kind == "u64")
                            request << value.get_value<uint64>();
                        else if (kind == "f32")
                            request << value.get_value<float>();
                        else if (kind == "actor_point")
                        {
                            Unit* unit = GetUnit(value.get<std::string>("actor"));
                            request << unit->GetMapId() << unit->GetPositionX() + value.get<float>("dx", 0.0f)
                                << unit->GetPositionY() << unit->GetPositionZ();
                        }
                        else if (kind == "string")
                            request << value.get_value<std::string>();
                        else if (kind == "buyback_guid")
                            request << BuybackGuid(player, value.get_value<uint32>());
                        else if (kind == "equipment_set_guid" || kind == "packed_equipment_set_guid")
                        {
                            auto const set = player->GetEquipmentSets().find(value.get_value<uint32>());
                            Require(set != player->GetEquipmentSets().end(),
                                "Packet equipment set GUID requires a saved equipment set at that index");
                            if (kind == "equipment_set_guid")
                                request << set->second.Guid;
                            else
                                request.appendPackGUID(set->second.Guid);
                        }
                        else if (kind == "item_guid")
                        {
                            Item* item = player->GetItemByEntry(value.get_value<uint32>());
                            Require(item != nullptr, "Packet item GUID requires a carried item");
                            request << item->GetGUID().GetRawValue();
                        }
                        else if (kind == "item_bag" || kind == "item_slot")
                        {
                            Item* item = player->GetItemByEntry(value.get_value<uint32>());
                            Require(item != nullptr, "Packet item position requires a carried item");
                            request << uint8(kind == "item_bag" ? item->GetBagSlot() : item->GetSlot());
                        }
                        else if (kind == "vendor_slot")
                        {
                            auto const& slots = _actors.at(step.get<std::string>("actor")).vendorSlot;
                            auto const found = slots.find(value.get_value<uint32>());
                            Require(found != slots.end(), "Packet vendor slot requires the item in the last vendor list");
                            request << found->second;
                        }
                        else if (kind == "mail_id" || kind == "mail_item_guid")
                        {
                            uint32 const wanted = value.get_value<uint32>();
                            Mail const* found = nullptr;
                            MailItemInfo const* foundItem = nullptr;
                            for (Mail const* mail : player->GetMails())
                                for (MailItemInfo const& item : mail->items)
                                    if (!found && item.item_template == wanted)
                                    {
                                        found = mail;
                                        foundItem = &item;
                                    }
                            Require(found != nullptr, "Packet mail field requires a mail carrying the item");
                            request << (kind == "mail_id" ? found->messageID : uint32(foundItem->item_guid));
                        }
                        else if (kind == "money_mail_id")
                        {
                            uint32 const wanted = value.get_value<uint32>();
                            Mail const* found = nullptr;
                            for (Mail const* mail : player->GetMails())
                                if (!found && mail->items.empty() && mail->money == wanted)
                                    found = mail;
                            Require(found != nullptr, "Packet money mail id requires a mail with that money and no items");
                            request << found->messageID;
                        }
                        else if (kind == "auction_id")
                        {
                            uint32 const wanted = value.get_value<uint32>();
                            uint32 newest = 0;
                            for (AuctionHouseId const house : {AuctionHouseId::Alliance, AuctionHouseId::Horde, AuctionHouseId::Neutral})
                                for (auto const& [id, auction] : sAuctionMgr->GetAuctionsMapByHouseId(house)->GetAuctions())
                                    if (auction->item_template == wanted)
                                        newest = std::max(newest, id);
                            Require(newest != 0, "Packet auction id requires an auction carrying the item");
                            request << newest;
                        }
                        else if (kind == "gameobject_guid")
                        {
                            std::list<GameObject*> objects = OwnedGameObjects(player, value.get_value<uint32>());
                            Require(objects.size() == 1, "Packet gameobject GUID requires exactly one owned object");
                            request << objects.front()->GetGUID().GetRawValue();
                        }
                        else if (kind == "stabled_pet")
                            request << StabledPetNumber(player, value.get_value<uint32>());
                        else if (kind == "actor_guid")
                            request << GetUnit(value.get_value<std::string>())->GetGUID().GetRawValue();
                        else if (kind == "nearest_creature_guid")
                        {
                            std::list<Creature*> creatures;
                            player->GetCreatureListWithEntryInGrid(creatures, value.get_value<uint32>(), 100.0f);
                            Require(!creatures.empty(), "Packet creature GUID requires that entry within 100 yards");
                            Creature* nearest = *std::min_element(creatures.begin(), creatures.end(),
                                [player](Creature* a, Creature* b)
                                { return player->GetExactDistSq(a) < player->GetExactDistSq(b); });
                            request << nearest->GetGUID().GetRawValue();
                        }
                        else if (kind == "duel_arbiter")
                        {
                            ObjectGuid const arbiter = GetPlayer(value.get_value<std::string>())
                                ->GetGuidValue(PLAYER_DUEL_ARBITER);
                            Require(!arbiter.IsEmpty(), "Packet duel arbiter requires a pending duel");
                            request << arbiter.GetRawValue();
                        }
                        else if (kind == "invited_battleground_type")
                            request << uint32(InvitedBattleground(GetPlayer(value.get_value<std::string>()))
                                ->GetBgTypeID());
                        else if (kind == "pet_guid")
                        {
                            Pet* pet = GetPlayer(value.get_value<std::string>())->GetPet();
                            Require(pet != nullptr, "Packet pet GUID requires a summoned pet");
                            request << pet->GetGUID().GetRawValue();
                        }
                        else if (kind == "packed_actor_guid")
                            request << GetUnit(value.get_value<std::string>())->GetGUID().WriteAsPacked();
                        else if (kind == "wildcard_entry")
                            request << WildcardSlot(player, value.get_value<uint32>()).EntryId;
                        else if (kind == "wildcard_lowest_card")
                            request << LowestCollectedCard(player, value.get_value<uint32>());
                        else if (kind == "wildcard_pending_cards")
                        {
                            std::vector<AscensionWildcard::PendingCard> cards =
                                AscensionWildcard::Collection(player).Pending;
                            cards.resize(std::min<std::size_t>(cards.size(), value.get_value<uint32>()));
                            request << uint32(cards.size());
                            for (AscensionWildcard::PendingCard const& pending : cards)
                                request << AscensionWildcard::PendingCardName(pending.Id) << pending.Card << uint32(1);
                        }
                        else
                            throw std::runtime_error("Unknown packet field type: " + kind);
                    }

            bool const early = step.get<bool>("early", true);
            bool const consumed = early ? ReceiveEarly(player, request)
                : !sScriptMgr->CanPacketReceive(player->GetSession(), request);
            record.put(early ? "consumed_early" : "consumed", consumed);
            char const* const hook = early ? "early packet hook" : "packet hook";
            Require(consumed == step.get<bool>("consumed", true), consumed
                ? Acore::StringFormat("The packet was consumed by the {}", hook)
                : Acore::StringFormat("No {} consumed the packet", hook));
            if (early && !consumed)
                if (char const* handler = DeliverToSession(player, request))
                    record.put("core_handler", handler);
            if (step.get<bool>("process_queued", false))
            {
                WorldSessionFilter filter(player->GetSession());
                player->GetSession()->Update(0, filter);
            }
        }
        else if (action == "specialization" || action == "advancement_rank")
        {
            Player* player = GetPlayer(step.get<std::string>("actor"));
            bool const specialization = action == "specialization";
            uint32& results = _actors.at(step.get<std::string>("actor")).extensionPackets[UpdateEntriesResultOpcode];
            if (!_talentRequestSent)
            {
                _talentRequestSent = true;
                _talentResultsBefore = results;
                auto const current = GetAscensionKnownTalentEntries(player);
                std::vector<AscensionCoATalentState::KnownEntry> known = specialization
                    ? AscensionCoATalentState::SpecializationSwitch(player->getClass(), SpellbookOf(player),
                        step.get<uint32>("id"), &current)
                    : KnownEntriesWithRank(player, step.get<uint32>("entry"), step.get<uint32>("rank"));
                if (auto const entries = step.get_child_optional("entries"))
                    for (auto const& [unused, listed] : *entries)
                        known.push_back({ listed.get_value<uint32>(), 1 });
                WorldPacket upload = KnownEntriesUpload(known);
                Require(ReceiveEarly(player, upload), "No early packet hook consumed the known-entries upload");
                return;
            }
            bool const applied = specialization
                ? GetAscensionActiveSpecialization(player) == step.get<uint32>("id")
                : GetAscensionTalentRank(player, step.get<uint32>("entry")) == step.get<uint32>("rank");
            if (step.get<bool>("refused", false))
            {
                bool const answered = results > _talentResultsBefore;
                if (!answered && GameElapsed(_stepTime) < TalentRequestWindowMs)
                    return;
                Require(answered && !applied, "The server did not refuse the upload");
            }
            else
            {
                if (!applied && GameElapsed(_stepTime) < TalentRequestWindowMs)
                    return;
                Require(applied, specialization ? "The server did not activate the uploaded specialization"
                    : "The server did not apply the uploaded talent rank");
            }
        }
        else if (action == "apply_appearances")
        {
            Player* player = GetPlayer(step.get<std::string>("actor"));
            std::map<uint32, uint32> selection;
            for (auto const& [category, appearance] : step.get_child("selection"))
                selection[uint32(std::stoul(category))] = appearance.get_value<uint32>();
            uint32 const count = selection.empty() ? 1 : selection.rbegin()->first + 1;
            WorldPacket request(ApplyAppearancesOpcode, sizeof(uint32) * (count + 1));
            request << count;
            for (uint32 category = 0; category < count; ++category)
                request << (selection.contains(category) ? selection[category] : 0u);
            Require(ReceiveEarly(player, request), "No early packet hook consumed the appearance request");
        }
        else if (action == "level_scaling_packet")
        {
            Player* player = GetPlayer(step.get<std::string>("actor"));
            bool const before = LocalLevelScaling::ScalingChoiceEnabled(player);
            WorldSession* session = player->GetSession();
            uint32 value = step.get<uint32>("value");
            bool const consumed = std::async(std::launch::async, [session, value]
            {
                WorldPacket request(LevelScalingOpcode, sizeof(uint32));
                request << value;
                return !sScriptMgr->CanPacketReceiveEarly(session, request);
            }).get();
            Require(consumed, "Scaling packet was not consumed");
            Require(LocalLevelScaling::ScalingChoiceEnabled(player) == before,
                "Early packet hook changed player state before the player update");
        }
        else if (action == "snapshot" || action == "assert")
        {
            double actual = Measure(step);
            if (auto relative = step.get_optional<std::string>("relative_to"))
            {
                Require(_snapshots.count(*relative) != 0, "Unknown snapshot: " + *relative);
                actual -= _snapshots.at(*relative);
            }
            if (auto ratio = step.get_optional<std::string>("ratio_to"))
            {
                Require(_snapshots.count(*ratio) && _snapshots.at(*ratio) != 0, "Missing or zero ratio snapshot");
                actual /= _snapshots.at(*ratio);
            }
            record.put("actual", actual);
            record.put("actor", step.get<std::string>("actor"));
            record.put("metric", step.get<std::string>("metric"));
            if (step.get<std::string>("metric") == "owned_creature_applied_aura_count")
                record.add_child("auras", DescribeAuras(GetOwnedCreature(GetPlayer(step.get<std::string>("actor")),
                    step.get<uint32>("entry"))));
            if (action == "snapshot")
                _snapshots[step.get<std::string>("save_as")] = actual;
            else
            {
                auto equals = step.get_optional<double>("equals");
                auto minimum = step.get_optional<double>("min");
                auto maximum = step.get_optional<double>("max");
                Require(bool(equals) || bool(minimum) || bool(maximum), "Assertion needs an expected value");
                bool passed = std::isfinite(actual) && (!equals || actual == *equals)
                    && (!minimum || actual >= *minimum) && (!maximum || actual <= *maximum);
                if (equals)
                    record.put("expected_equals", *equals);
                if (minimum)
                    record.put("expected_min", *minimum);
                if (maximum)
                    record.put("expected_max", *maximum);
                if (!passed && GameElapsed(_stepTime) < step.get<uint32>("within_ms", 0))
                    return;
                record.put("status", passed ? "passed" : "failed");
                record.put("elapsed_ms", GameElapsed(_stepTime));
                _records.push_back({ "", record });
                ++_assertions;
                Require(passed, "Assertion failed: " + record.get<std::string>("label"));
                Advance();
                return;
            }
        }
        else if (action == "relog")
        {
            Actor& actor = _actors.at(step.get<std::string>("actor"));
            if (!_relogging)
            {
                Player* player = GetPlayer(step.get<std::string>("actor"));
                auto const race = step.get_optional<uint32>("race");
                if (race)
                    Require(*race > 0 && *race <= 255 && sObjectMgr->GetPlayerInfo(uint8(*race), player->getClass()),
                        "Relog race needs an available race/class combination");
                if (step.get<bool>("logout_repop", false) && player->GetDeathTimer())
                {
                    player->GetThreatMgr().RemoveMeFromThreatLists();
                    player->BuildPlayerRepop();
                    player->RepopAtGraveyard();
                    while (player->IsBeingTeleportedFar())
                        actor.session->HandleMoveWorldportAck();
                }
                CharacterDatabaseTransaction transaction = CharacterDatabase.BeginTransaction();
                player->SaveToDB(transaction, false, true);
                if (race)
                {
                    CharacterDatabasePreparedStatement* change =
                        CharacterDatabase.GetPreparedStatement(CHAR_UPD_CHAR_RACE);
                    change->SetData(0, uint8(*race));
                    change->SetData(1, player->GetGUID().GetCounter());
                    transaction->Append(change);
                }
                if (auto offline = step.get_optional<uint32>("offline_seconds"))
                    transaction->Append("UPDATE characters SET logout_time = logout_time - {} WHERE guid = {}",
                        *offline, player->GetGUID().GetCounter());
                _relogSave.emplace(CharacterDatabase.AsyncCommitTransaction(transaction));
                actor.worldStates.clear();
                _relogging = true;
                return;
            }
            if (_relogSave)
            {
                if (_relogSave->m_future.wait_for(std::chrono::seconds(0)) != std::future_status::ready)
                    return;
                Require(_relogSave->m_future.get(), "Relog save transaction failed");
                _relogSave.reset();
                actor.session->LogoutPlayer(false);
                actor.clientNotable.clear();
                actor.clientQuiet.clear();
                actor.clientNoPlace.clear();
                if (auto race = step.get_optional<uint32>("race"))
                {
                    CharacterCacheEntry const* cached = sCharacterCache->GetCharacterCacheByGuid(actor.guid);
                    Require(cached != nullptr, "Relog race needs a cached character");
                    sCharacterCache->UpdateCharacterData(actor.guid, cached->Name, cached->Sex, uint8(*race));
                }
                LogIn(actor);
                return;
            }
            if (actor.stage != ActorStage::InWorld && actor.stage != ActorStage::Ready)
                return;
            Require(actor.session->GetPlayer() && actor.session->GetPlayer()->IsInWorld(),
                "Relogged character did not enter the world");
            Reach(actor, ActorStage::Ready);
        }
        else if (action == "login_hooks" && !QueuedCharacterWorkDone())
            return;
        else if (action == "cast_until_aura")
        {
            if (!CastUntilAura(step, record))
                return;
        }
        else if (action == "cast_until_owned_creature")
        {
            if (!CastUntilOwnedCreature(step, record))
                return;
        }
        else if (action == "attack_until_swings")
        {
            if (!AttackUntilSwings(step, record))
                return;
        }
        else if (action == "forget_vanity" && !VanityRowStored(step))
            return;
        else
            Act(step, record);
        record.put("status", "completed");
        record.put("elapsed_ms", GameElapsed(_stepTime));
        _records.push_back({ "", record });
        Advance();
    }

    bool CastUntilAura(Tree const& step, Tree& record)
    {
        std::string const actor = step.get<std::string>("actor");
        Player* player = GetPlayer(actor);
        uint32 const aura = step.get<uint32>("aura");
        Require(sSpellMgr->GetSpellInfo(aura) != nullptr, "Unknown cast_until_aura aura: " + std::to_string(aura));
        uint32 const maxCasts = step.get<uint32>("max_casts");
        uint64 const everyMs = step.get<uint32>("every_ms");
        uint64 const elapsed = GameElapsed(_stepTime);
        Unit* stopUnit = step.get_optional<std::string>("stop_target")
            ? GetUnit(step.get<std::string>("stop_target")) : player;
        bool const present = stopUnit->HasAura(aura);
        if (!present && (_untilAuraAttempts < maxCasts || elapsed < _untilAuraAttempts * everyMs))
        {
            if (_untilAuraAttempts < maxCasts && elapsed >= _untilAuraAttempts * everyMs)
            {
                Tree ignored;
                if (auto power = step.get_optional<uint32>("cast_power"))
                {
                    Tree fixture;
                    fixture.put("action", "set_power");
                    fixture.put("actor", actor);
                    fixture.put("power", step.get<uint32>("power", POWER_MANA));
                    fixture.put("value", *power);
                    Act(fixture, ignored);
                }
                if (step.get<bool>("reset_cooldown", false))
                {
                    Tree fixture;
                    fixture.put("action", "reset_cooldown");
                    fixture.put("actor", actor);
                    fixture.put("spell", step.get<uint32>("spell"));
                    Act(fixture, ignored);
                }
                Tree cast;
                cast.put("action", "cast");
                cast.put("actor", actor);
                cast.put("spell", step.get<uint32>("spell"));
                if (auto target = step.get_optional<std::string>("target"))
                    cast.put("target", *target);
                Act(cast, ignored);
                ++_untilAuraAttempts;
            }
            return false;
        }
        record.put("attempts", _untilAuraAttempts);
        record.put("stopped", present ? "aura" : "cap");
        return true;
    }

    bool CastUntilOwnedCreature(Tree const& step, Tree& record)
    {
        std::string const actor = step.get<std::string>("actor");
        Player* player = GetPlayer(actor);
        uint32 const entry = step.get<uint32>("entry");
        Require(sObjectMgr->GetCreatureTemplate(entry) != nullptr,
            "Unknown cast_until_owned_creature entry: " + std::to_string(entry));
        uint32 const maxCasts = step.get<uint32>("max_casts");
        uint64 const everyMs = step.get<uint32>("every_ms");
        uint64 const elapsed = GameElapsed(_stepTime);
        bool const present = GetOwnedCreature(player, entry) != nullptr;
        if (!present && (_untilAuraAttempts < maxCasts || elapsed < _untilAuraAttempts * everyMs))
        {
            if (_untilAuraAttempts < maxCasts && elapsed >= _untilAuraAttempts * everyMs)
            {
                Tree ignored;
                if (auto power = step.get_optional<uint32>("cast_power"))
                {
                    Tree fixture;
                    fixture.put("action", "set_power");
                    fixture.put("actor", actor);
                    fixture.put("power", step.get<uint32>("power", POWER_MANA));
                    fixture.put("value", *power);
                    Act(fixture, ignored);
                }
                if (step.get<bool>("reset_cooldown", false))
                {
                    Tree fixture;
                    fixture.put("action", "reset_cooldown");
                    fixture.put("actor", actor);
                    fixture.put("spell", step.get<uint32>("spell"));
                    Act(fixture, ignored);
                }
                Tree cast;
                cast.put("action", "cast");
                cast.put("actor", actor);
                cast.put("spell", step.get<uint32>("spell"));
                if (auto target = step.get_optional<std::string>("target"))
                    cast.put("target", *target);
                Act(cast, ignored);
                ++_untilAuraAttempts;
            }
            return false;
        }
        record.put("attempts", _untilAuraAttempts);
        record.put("stopped", present ? "creature" : "cap");
        return true;
    }

    bool AttackUntilSwings(Tree const& step, Tree& record)
    {
        std::string const actorId = step.get<std::string>("actor");
        Actor const& actor = _actors.at(actorId);
        Player* player = GetPlayer(actorId);
        Unit* target = GetUnit(step.get<std::string>("target"));
        uint32 const wanted = step.get<uint32>("swings");
        uint64 const timeoutMs = step.get<uint32>("timeout_ms");
        uint32 const hand = step.get<uint32>("hand", 0);
        Require(wanted > 0 && hand < 2, "Invalid attack_until_swings parameters");
        if (!_swingWaitStarted)
        {
            Require(player->IsValidAttackTarget(target), "Invalid melee attack target");
            _swingWaitStarted = true;
            _swingStartCount = actor.meleeAttacksByHand[hand];
            SubmitAttackSwing(player, target);
        }
        uint32 const done = actor.meleeAttacksByHand[hand] - _swingStartCount;
        if (done < wanted && GameElapsed(_stepTime) < timeoutMs)
            return false;
        WorldPacket packet(CMSG_ATTACKSTOP, 0);
        player->GetSession()->HandleAttackStopOpcode(packet);
        record.put("swings", done);
        record.put("stopped", done >= wanted ? "swings" : "timeout");
        return true;
    }

    bool VanityRowStored(Tree const& step)
    {
        Player* player = _actors.at(step.get<std::string>("actor")).session->GetPlayer();
        uint32 const item = step.get<uint32>("item");
        if (!player || !AscensionVanityOwnership::OwnsItem(player, item))
            return true;
        return bool(CharacterDatabase.Query(
            "SELECT 1 FROM `account_vanity_collection` WHERE `account_id` = {} AND `item_id` = {}",
            player->GetSession()->GetAccountId(), item));
    }

    bool QueuedCharacterWorkDone()
    {
        if (_characterQueueReached)
            return true;
        if (!_characterQueueMarked)
        {
            _characterQueueMarked = true;
            _queries.AddCallback(CharacterDatabase.AsyncQuery("SELECT 1").WithCallback(
                [this](QueryResult) { _characterQueueReached = true; }));
        }
        return false;
    }

    static void AddFixtureItem(std::string const& action, Player* player, Tree const& step)
    {
        uint32 const entry = step.get<uint32>("item");
        uint32 const count = step.get<uint32>("count", 1);
        if (action == "add_item")
        {
            Require(player->AddItem(entry, count), "Item grant failed");
            return;
        }
        ItemTemplate const* itemTemplate = sObjectMgr->GetItemTemplate(entry);
        Require(itemTemplate != nullptr, Acore::StringFormat("Unknown bank item {}", entry));
        Require(count > 0 && count <= itemTemplate->GetMaxStackSize(), "Bank item count must fit in one stack");
        Item* item = Item::CreateItem(entry, count, player);
        Require(item != nullptr, "Bank item creation failed");
        ItemPosCountVec dest;
        if (player->CanBankItem(NULL_BAG, NULL_SLOT, dest, item, false) != EQUIP_ERR_OK)
        {
            delete item;
            Require(false, "The bank has no room for the item");
        }
        player->BankItem(dest, item, true);
    }

    void RunPersonalBankStep(std::string const& action, Player* player, Tree const& step, Tree& record)
    {
        if (action == "personal_bank_store_money")
        {
            auto const [ownerKind, owner] = BankMoneyOwner(player, step);
            uint64 const copper = step.get<uint64>("copper");
            if (copper)
                CharacterDatabase.DirectExecute(
                    "REPLACE INTO mod_ascension_bank_money (owner_kind, owner_id, money) VALUES ({}, {}, {})",
                    ownerKind, owner, copper);
            else
                CharacterDatabase.DirectExecute(
                    "DELETE FROM mod_ascension_bank_money WHERE owner_kind = {} AND owner_id = {}", ownerKind, owner);
            record.put("result", Acore::StringFormat("owner kind {} id {} holds {} copper", ownerKind, owner, copper));
            return;
        }
        if (action == "personal_bank_refund")
        {
            for (auto const& fixtureActor : _actors)
                if (Player* fixture = fixtureActor.second.session ? fixtureActor.second.session->GetPlayer() : nullptr)
                    CharacterDatabase.DirectExecute("UPDATE characters SET level = {} WHERE guid = {}",
                        fixture->GetLevel(), fixture->GetGUID().GetCounter());
            uint32 const refunded = AscensionPersonalBank::RefundStoredMoney();
            record.put("result", Acore::StringFormat("{} bank rows refunded", refunded));
            return;
        }
        GameObject* vault = player->FindNearestGameObject(step.get<uint32>("entry"), 20.0f);
        Require(vault != nullptr, "No bank object of that entry within 20 yards");
        if (action == "personal_bank_open")
        {
            WorldPacket packet(CMSG_GUILD_BANKER_ACTIVATE, 9);
            packet << vault->GetGUID() << uint8(1);
            sScriptMgr->CanPacketReceive(player->GetSession(), packet);
        }
        else if (action == "personal_bank_deposit_money")
        {
            WorldPacket packet(CMSG_GUILD_BANK_DEPOSIT_MONEY, 12);
            packet << vault->GetGUID() << step.get<uint32>("copper");
            sScriptMgr->CanPacketReceive(player->GetSession(), packet);
        }
        else if (action == "personal_bank_buy_tab")
        {
            WorldPacket packet(CMSG_GUILD_BANK_BUY_TAB, 9);
            packet << vault->GetGUID() << uint8(step.get<uint32>("tab"));
            sScriptMgr->CanPacketReceive(player->GetSession(), packet);
        }
        else
        {
            uint8 const bankSlot = uint8(step.get<uint32>("slot", 0));
            int32 const count = step.get<int32>("count", 0);
            std::string const direction = step.get<std::string>("direction");
            Require(direction == "deposit" || direction == "withdraw",
                    "Personal bank swap direction must be deposit or withdraw");
            WorldPacket packet(CMSG_GUILD_BANK_SWAP_ITEMS, 32);
            packet << vault->GetGUID() << uint8(0) << uint8(0) << bankSlot;
            if (direction == "deposit")
            {
                Item* item = player->GetItemByEntry(step.get<uint32>("item"));
                Require(item != nullptr, "The player carries no item of that entry");
                packet << uint32(item->GetEntry()) << uint8(0) << uint8(item->GetBagSlot())
                       << uint8(item->GetSlot()) << uint8(0) << count;
            }
            else if (auto inventorySlot = step.get_optional<uint8>("inventory_slot"))
                packet << uint32(0) << uint8(0) << uint8(INVENTORY_SLOT_BAG_0)
                       << *inventorySlot << uint8(1) << count;
            else
                packet << uint32(0) << uint8(1) << int32(0) << uint8(0) << count;
            sScriptMgr->CanPacketReceive(player->GetSession(), packet);
        }
        record.put("result", "submitted; verify the answer with assertions");
    }

    void RunSummonGameObjectStep(std::string const& action, Player* player, Tree const& step, Tree& record)
    {
        if (action == "summon_gameobject")
        {
            uint32 const entry = step.get<uint32>("entry");
            Require(OwnedGameObjects(player, entry).empty(), "The player already owns this gameobject");
            float const distance = step.get<float>("distance", 2.0f);
            float const angle = player->GetOrientation();
            GameObject* object = player->SummonGameObject(entry, player->GetPositionX() + distance * std::cos(angle),
                player->GetPositionY() + distance * std::sin(angle), player->GetPositionZ(), angle, 0.0f, 0.0f, 0.0f,
                0.0f, step.get<uint32>("duration_s", 300));
            Require(object != nullptr, "Gameobject summon failed");
            return;
        }
        uint32 constexpr FishingBobber = 35591;
        Require(OwnedGameObjects(player, FishingBobber).empty(), "The player already owns a fishing bobber");
        float const distance = step.get<float>("distance", 3.0f);
        float const angle = player->GetOrientation();
        GameObject* bobber = player->SummonGameObject(FishingBobber,
            player->GetPositionX() + distance * std::cos(angle), player->GetPositionY() + distance * std::sin(angle),
            player->GetPositionZ(), angle, 0.0f, 0.0f, 0.0f, 0.0f, 30);
        Require(bobber != nullptr && bobber->GetGoType() == GAMEOBJECT_TYPE_FISHINGNODE,
            "Fishing bobber summon failed");
        bobber->SetLootState(GO_READY);
        record.put("result", "bobber ready; use_gameobject 35591 runs the catch");
    }

    void RunPlacementAudit(Tree const& step, Tree& record)
    {
        Clock::time_point const started = Clock::now();
        uint32 const mapId = step.get<uint32>("map");
        Require(sMapStore.LookupEntry(mapId) != nullptr, "Unknown map: " + std::to_string(mapId));
        float const tolerance = step.get<float>("tolerance", CoAGameplay::DefaultPlacementTolerance);
        std::optional<std::set<uint32>> gameObjectTypes;
        if (auto const types = step.get_child_optional("gameobject_types"))
        {
            gameObjectTypes.emplace();
            for (auto const& type : *types)
                gameObjectTypes->insert(type.second.get_value<uint32>());
        }

        Map* map = sMapMgr->CreateBaseMap(mapId);
        std::function<bool(SpawnData const&)> selected = [mapId](SpawnData const& spawn)
        {
            return spawn.mapid == mapId;
        };
        if (auto const zone = step.get_optional<uint32>("zone"))
        {
            float firstX = 0.0f;
            float firstY = 0.0f;
            float secondX = 100.0f;
            float secondY = 100.0f;
            Zone2MapCoordinates(firstX, firstY, *zone);
            Zone2MapCoordinates(secondX, secondY, *zone);
            Require(firstX != 0.0f || firstY != 0.0f || secondX != 100.0f || secondY != 100.0f,
                "Zone has no world map bounds: " + std::to_string(*zone));
            float const minX = std::min(firstX, secondX);
            float const maxX = std::max(firstX, secondX);
            float const minY = std::min(firstY, secondY);
            float const maxY = std::max(firstY, secondY);
            selected = [mapId, zoneId = *zone, map, minX, maxX, minY, maxY](SpawnData const& spawn)
            {
                if (spawn.mapid != mapId || spawn.posX < minX || spawn.posX > maxX || spawn.posY < minY
                    || spawn.posY > maxY)
                    return false;
                map->GetGridTerrainData(spawn.posX, spawn.posY);
                return map->GetZoneId(spawn.phaseMask, spawn.posX, spawn.posY, spawn.posZ) == zoneId;
            };
        }

        std::vector<CreatureData const*> creatures;
        for (auto const& [spawnId, spawn] : sObjectMgr->GetAllCreatureData())
            if (selected(spawn))
                creatures.push_back(&spawn);
        std::vector<GameObjectData const*> gameObjects;
        for (auto const& [spawnId, spawn] : sObjectMgr->GetAllGOData())
        {
            if (!selected(spawn))
                continue;
            GameObjectTemplate const* objectTemplate = sObjectMgr->GetGameObjectTemplate(spawn.id);
            if (!gameObjectTypes || (objectTemplate && gameObjectTypes->contains(objectTemplate->type)))
                gameObjects.push_back(&spawn);
        }
        Require(!creatures.empty() || !gameObjects.empty(), "Placement audit selected no spawns");
        auto const bySpawnId = [](SpawnData const* first, SpawnData const* second)
        {
            return first->spawnId < second->spawnId;
        };
        std::sort(creatures.begin(), creatures.end(), bySpawnId);
        std::sort(gameObjects.begin(), gameObjects.end(), bySpawnId);

        std::map<std::string, uint32> anomalyCounts{{"floating", 0}, {"under_ground", 0}, {"invalid_display", 0}};
        uint32 unchecked = 0;
        uint32 exempt = 0;
        Tree anomalies;
        Tree serverOnlyDisplays;
        Tree eventSpawnAnomalies;
        uint32 eventLinked = 0;
        std::unordered_map<ObjectGuid::LowType, uint32> const creatureEvents =
            PositiveEventSpawns(sGameEventMgr->GameEventCreatureGuids);
        std::unordered_map<ObjectGuid::LowType, uint32> const gameObjectEvents =
            PositiveEventSpawns(sGameEventMgr->GameEventGameobjectGuids);
        auto const optionalValue = [](Tree& row, std::string const& key, std::optional<float> value)
        {
            if (value)
                row.put(key, *value);
            else
                row.put(key, "");
        };
        auto const report = [&](std::string const& spawnType, SpawnData const& spawn,
            SpawnInspection const& inspection, std::optional<uint32> goType,
            std::unordered_map<ObjectGuid::LowType, uint32> const& events)
        {
            auto const event = events.find(spawn.spawnId);
            eventLinked += event != events.end();
            unchecked += inspection.verdict == CoAGameplay::PlacementVerdict::Unchecked;
            exempt += inspection.verdict == CoAGameplay::PlacementVerdict::Exempt;
            Tree displays;
            std::vector<std::string> kinds;
            bool serverOnly = false;
            for (auto const& [displayId, state] : inspection.displays)
            {
                Tree display;
                display.put("id", displayId);
                display.put("state", std::string(CoAGameplay::DisplayStateName(state)));
                displays.push_back({ "", display });
                serverOnly |= state == CoAGameplay::DisplayState::ServerOnly;
                if (state == CoAGameplay::DisplayState::Missing
                    && std::find(kinds.begin(), kinds.end(), "invalid_display") == kinds.end())
                    kinds.push_back("invalid_display");
            }
            if (inspection.verdict == CoAGameplay::PlacementVerdict::Floating)
                kinds.insert(kinds.begin(), "floating");
            else if (inspection.verdict == CoAGameplay::PlacementVerdict::UnderGround)
                kinds.insert(kinds.begin(), "under_ground");

            Tree row;
            row.put("spawn_type", spawnType);
            row.put("guid", spawn.spawnId);
            row.put("entry", inspection.entry);
            if (goType)
                row.put("go_type", *goType);
            row.put("x", spawn.posX);
            row.put("y", spawn.posY);
            row.put("z", spawn.posZ);
            if (event != events.end())
                row.put("game_event", event->second);
            if (serverOnly)
            {
                Tree note = row;
                note.add_child("displays", displays);
                serverOnlyDisplays.push_back({ "", note });
            }
            if (kinds.empty())
                return;
            optionalValue(row, "floor_z", inspection.sample.floorZ);
            optionalValue(row, "gap", CoAGameplay::GroundGap(inspection.sample));
            optionalValue(row, "liquid_level", inspection.sample.liquidLevel);
            row.put("submerged", CoAGameplay::IsSubmerged(inspection.sample));
            row.put("verdict", std::string(CoAGameplay::PlacementVerdictName(inspection.verdict)));
            row.add_child("displays", displays);
            Tree kindList;
            for (std::string const& kind : kinds)
            {
                if (event == events.end())
                    ++anomalyCounts[kind];
                Tree item;
                item.put_value(kind);
                kindList.push_back({ "", item });
            }
            row.add_child("kinds", kindList);
            (event == events.end() ? anomalies : eventSpawnAnomalies).push_back({ "", row });
        };
        for (CreatureData const* spawn : creatures)
            report("creature", *spawn, InspectCreatureSpawn(*spawn, tolerance), std::nullopt, creatureEvents);
        for (GameObjectData const* spawn : gameObjects)
        {
            GameObjectTemplate const* objectTemplate = sObjectMgr->GetGameObjectTemplate(spawn->id);
            report("gameobject", *spawn, InspectGameObjectSpawn(*spawn, tolerance),
                objectTemplate ? std::optional<uint32>(objectTemplate->type) : std::nullopt, gameObjectEvents);
        }

        record.put("tolerance", tolerance);
        record.put("audited.creatures", uint32(creatures.size()));
        record.put("audited.gameobjects", uint32(gameObjects.size()));
        record.put("audited.unchecked", unchecked);
        record.put("audited.exempt", exempt);
        record.put("audited.event_linked", eventLinked);
        for (auto const& [kind, count] : anomalyCounts)
            record.put("anomaly_counts." + kind, count);
        record.put("server_only_display_count", uint32(serverOnlyDisplays.size()));
        record.put("event_spawn_anomaly_count", uint32(eventSpawnAnomalies.size()));
        record.put("real_ms", Elapsed(started));
        record.add_child("anomalies", anomalies);
        record.add_child("server_only_displays", serverOnlyDisplays);
        record.add_child("event_spawn_anomalies", eventSpawnAnomalies);
        _placementAudit = PlacementAuditTotals{uint32(creatures.size() + gameObjects.size()),
            uint32(anomalies.size()), eventLinked};
    }

    static bool SetsAuraAmount(uint32 op)
    {
        return op == SPELLMOD_EFFECT1 || op == SPELLMOD_EFFECT2 || op == SPELLMOD_EFFECT3 || op == SPELLMOD_ALL_EFFECTS;
    }

    void AddSpellModMutant(Player* player, Tree const& step, Tree& record)
    {
        uint32 const spell = step.get<uint32>("spell");
        SpellInfo const* info = sSpellMgr->GetSpellInfo(spell);
        Require(info != nullptr, "Unknown spell for the spell modifier mutant: " + std::to_string(spell));
        uint32 const op = step.get<uint32>("op");
        Require(op < MAX_SPELLMOD, "Invalid spell modifier operation for the mutant");
        int32 const percent = step.get<int32>("percent");
        Require(percent != 0 && percent >= -100, "The mutant percent must be non-zero and at least -100");
        Require(!SetsAuraAmount(op) || !player->HasAura(spell),
            "The mutant must be set before the aura of spell " + std::to_string(spell) + " is applied");
        Aura* owner = player->GetAura(SpellModMutantOwnerAura);
        if (!owner)
            owner = player->AddAura(SpellModMutantOwnerAura, player);
        Require(owner != nullptr && !owner->IsUsingCharges(), "Could not apply the spell modifier mutant's owner aura");
        auto modifier = std::make_unique<SpellModifier>(owner);
        modifier->op = SpellModOp(op);
        modifier->type = SPELLMOD_PCT;
        modifier->value = percent;
        modifier->spellId = spell;
        modifier->targetSpellId = spell;
        Require(player->IsAffectedBySpellmod(info, modifier.get()),
            "The spell modifier mutant does not reach spell " + std::to_string(spell));
        player->AddSpellMod(modifier.get(), true);
        SpellModMutants::Own(owner, std::move(modifier));
        record.put("mutant_spell", spell);
        record.put("mutant_op", op);
        record.put("mutant_percent", percent);
        record.put("mutant_owner_aura", SpellModMutantOwnerAura);
        record.put("mutants_active", SpellModMutants::Count(player));
    }

    void CompleteAchievement(Player* player, Tree const& step)
    {
        AchievementEntry const* achievement = sAchievementStore.LookupEntry(step.get<uint32>("achievement"));
        Require(achievement != nullptr, "complete_achievement needs an achievement from Achievement.dbc");
        if (!step.get<bool>("stored", false))
        {
            player->CompletedAchievement(achievement);
            Require(player->HasAchieved(achievement->ID), "The achievement was not completed");
            return;
        }
        Require(!player->HasAchieved(achievement->ID), "Stored fixture achievement is already completed");
        CharacterDatabase.DirectExecute(
            "INSERT INTO character_achievement (guid, achievement, date) VALUES ({}, {}, {})",
            player->GetGUID().GetCounter(), achievement->ID, GameTime::GetGameTime().count());
        Require(CharacterDatabase.Query("SELECT 1 FROM character_achievement WHERE guid = {} AND achievement = {}",
            player->GetGUID().GetCounter(), achievement->ID) != nullptr, "The stored achievement was not written");
    }

    void StoreCriteriaProgress(Player* player, Tree const& step)
    {
        AchievementCriteriaEntry const* criteria = sAchievementCriteriaStore.LookupEntry(step.get<uint32>("criteria"));
        Require(criteria != nullptr, "store_criteria_progress needs a criteria from Achievement_Criteria.dbc");
        Require(!player->GetAchievementMgr()->GetCriteriaProgress(criteria),
            "Stored fixture criteria already has progress");
        uint32 const count = step.get<uint32>("count");
        CharacterDatabase.DirectExecute(
            "INSERT INTO character_achievement_progress (guid, criteria, counter, date) VALUES ({}, {}, {}, {})",
            player->GetGUID().GetCounter(), criteria->ID, count, GameTime::GetGameTime().count());
        Require(CharacterDatabase.Query(
            "SELECT 1 FROM character_achievement_progress WHERE guid = {} AND criteria = {} AND counter = {}",
            player->GetGUID().GetCounter(), criteria->ID, count) != nullptr,
            "The stored criteria progress was not written");
    }

    void Act(Tree const& step, Tree& record)
    {
        std::string action = step.get<std::string>("action");
        if (action == "console")
        {
            if (step.count("restore"))
                _consoleRestores.Add(CommandText(step, "restore"));
            std::string output;
            bool const handled = RunConsoleCommand(CommandText(step), output);
            record.put("output", output);
            Require(handled, "Console command failed: " + output);
            return;
        }
        if (action == "arena_season")
        {
            if (!_arenaSeason)
                _arenaSeason.emplace();

            _arenaSeason->Set(step.get<bool>("active"));
            return;
        }
        if (action == "game_event")
        {
            _gameEvents.Set(step.get<uint16>("event"), step.get<bool>("active"));
            return;
        }
        if (action == "ping_enabled")
        {
            Require(_pingConfig.has_value(), "ping_enabled needs a scenario-level ping_enabled");
            _pingConfig->SetEnabled(step.get<bool>("enabled"));
            return;
        }
        if (action == "boss_spell_health_scaling")
        {
            Require(_dungeonSpellDamage.has_value(),
                "boss_spell_health_scaling needs a scenario-level dungeon_difficulty");
            _dungeonSpellDamage->SetBossSpellHealthScaling(step.get<bool>("enabled"));
            return;
        }
        if (action == "placement_audit")
        {
            RunPlacementAudit(step, record);
            return;
        }
        std::string id = step.get<std::string>("actor");
        if (action == "attack_owned_creature")
        {
            Creature* attacker = GetUnit(id)->ToCreature();
            Player* owner = GetPlayer(step.get<std::string>("target"));
            Require(attacker && attacker->AI(), "Owned-creature attack needs a creature AI");
            std::list<Creature*> creatures;
            owner->GetCreatureListWithEntryInGrid(creatures, step.get<uint32>("entry"), 100.0f);
            creatures.remove_if([owner, attacker](Creature* creature)
            {
                return !creature->IsAlive() || creature->GetOwnerGUID() != owner->GetGUID() ||
                    !owner->InSamePhase(creature) || !attacker->IsValidAttackTarget(creature);
            });
            Require(!creatures.empty(), "No valid owned creature for the attacker");
            creatures.sort([attacker](Creature* first, Creature* second)
            {
                return attacker->GetExactDist2d(first) < attacker->GetExactDist2d(second);
            });
            attacker->AI()->AttackStart(creatures.front());
            record.put("target_entry", creatures.front()->GetEntry());
            return;
        }
        if (action == "set_health" && !_actors.count(id))
        {
            Unit* creature = GetUnit(id);
            uint32 health = step.get<uint32>("value");
            Require(health > 0 && health <= creature->GetMaxHealth(), "Health fixture outside valid range");
            creature->SetHealth(health);
            return;
        }
        if (action == "move_point" && !_actors.count(id))
        {
            Creature* creature = GetUnit(id)->ToCreature();
            Require(creature && creature->IsAlive() && !creature->HasUnitFlag(UNIT_FLAG_DISABLE_MOVE),
                "Point move needs a living movable fixture creature");
            float const x = creature->GetPositionX() + step.get<float>("dx");
            float const y = creature->GetPositionY() + step.get<float>("dy", 0.0f);
            float const z = creature->GetMapHeight(x, y, creature->GetPositionZ());
            Require(z > INVALID_HEIGHT, "Point move destination has no ground");
            creature->GetMotionMaster()->MovePoint(0, x, y, z, FORCED_MOVEMENT_RUN);
            record.put("destination_x", x);
            record.put("destination_y", y);
            return;
        }
        if (action == "cast" && !_actors.count(id))
        {
            Unit* creature = GetUnit(id);
            uint32 spell = step.get<uint32>("spell");
            Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown spell: " + std::to_string(spell));
            Unit* target = step.get_optional<std::string>("target")
                ? GetUnit(step.get<std::string>("target")) : creature;
            if (auto ownedEntry = step.get_optional<uint32>("target_owned_entry"))
            {
                target = GetOwnedCreature(GetPlayer(step.get<std::string>("target_owner")), *ownedEntry);
                Require(target != nullptr, "Creature cast at an owned creature needs a living creature of that entry");
            }
            SpellCastResult result = creature->CastSpell(target, spell,
                step.get<bool>("triggered", true) ? TRIGGERED_FULL_MASK : TRIGGERED_NONE);
            record.put("cast_result", uint32(result));
            _creatureCastResults[{ id, spell }] = uint32(result);
            auto const allowedRefusal = step.get_optional<uint32>("allowed_refusal");
            Require(result == SPELL_CAST_OK || (allowedRefusal && uint32(result) == *allowedRefusal),
                "Creature cast failed: " + std::to_string(result));
            return;
        }
        if (action == "creature_attack")
        {
            Creature* attacker = GetUnit(id)->ToCreature();
            Require(attacker && attacker->IsAlive() && attacker->AI(),
                "Creature attack needs a living fixture creature");
            if (step.get<bool>("stop", false))
            {
                attacker->AttackStop();
                attacker->SetReactState(REACT_PASSIVE);
                record.put("attacking", false);
                return;
            }
            Unit* victim = GetUnit(step.get<std::string>("target"));
            Require(attacker->IsValidAttackTarget(victim), "Creature attack needs a valid victim");
            attacker->SetReactState(REACT_AGGRESSIVE);
            attacker->AI()->AttackStart(victim);
            if (attacker->GetVictim() != victim)
                attacker->Attack(victim, true);
            Require(attacker->GetVictim() == victim, "Creature did not start attacking its victim");
            record.put("attacking", true);
            return;
        }
        Player* player = GetPlayer(id);
        if (action == "mapless_loot_hook")
        {
            std::string const storeName = step.get<std::string>("store");
            Require(storeName == "mail" || storeName == "gameobject", "Unsupported mapless loot store");
            LootStore const& store = storeName == "mail" ? LootTemplates_Mail : LootTemplates_Gameobject;
            class MaplessLootPlayer : public Player
            {
            public:
                explicit MaplessLootPlayer(WorldSession* session) : Player(session)
                {
                    Object::_Create(ObjectGuid::Empty);
                }
            };
            MaplessLootPlayer mapless(player->GetSession());
            Require(!mapless.FindMap(), "The mapless loot fixture already has a map");
            Loot loot;
            sScriptMgr->OnAfterLootTemplateProcess(&loot, nullptr, store, &mapless, true, true, LOOT_MODE_DEFAULT);
            Require(loot.items.empty(), "The mapless loot hook generated an item");
            record.put("loot_items", loot.items.size());
            return;
        }
        if (action == "complete_achievement")
        {
            CompleteAchievement(player, step);
            return;
        }
        if (action == "store_criteria_progress")
        {
            StoreCriteriaProgress(player, step);
            return;
        }
        if (auto const found = _actors.find(id); found != _actors.end())
            found->second.lastBuyOrdinal = found->second.packetOrdinal;
        uint32 spell = step.get<uint32>("spell", 0);
        if (action == "learn" || action == "unlearn" || action == "cast" || action == "cast_no_target" ||
            action == "cast_charm")
            Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown spell: " + std::to_string(spell));
        if (action == "auto_equip")
        {
            Item const* item = player->GetItemByEntry(step.get<uint32>("item"));
            Require(item != nullptr && !item->IsEquipped(), "Auto-equip needs an owned, unequipped item");
            WorldPacket packet(CMSG_AUTOEQUIP_ITEM, 2);
            packet << uint8(item->GetBagSlot()) << uint8(item->GetSlot());
            WorldPackets::Item::AutoEquipItem request(std::move(packet));
            request.Read();
            Require(request.SourceBag == item->GetBagSlot() && request.SourceSlot == item->GetSlot(),
                "Auto-equip packet did not round-trip");
            player->GetSession()->HandleAutoEquipItemOpcode(request);
            std::string result = "not equipped";
            for (uint8 slot = EQUIPMENT_SLOT_START; slot < EQUIPMENT_SLOT_END; ++slot)
                if (player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot) == item)
                    result = "equipped in slot " + std::to_string(slot);
            record.put("result", result);
            return;
        }
        if (action == "cast" && step.get<bool>("triggered", false))
        {
            Unit* target = step.get_optional<std::string>("target") ? GetUnit(step.get<std::string>("target")) : player;
            record.put("cast_result", uint32(player->CastSpell(target, spell, TRIGGERED_FULL_MASK)));
            return;
        }
        if (action == "instance_lock_response")
        {
            WorldPacket packet(CMSG_INSTANCE_LOCK_RESPONSE, 1);
            packet << uint8(step.get<bool>("accept") ? 1 : 0);
            WorldPackets::Instance::InstanceLockResponse request(std::move(packet));
            request.Read();
            player->GetSession()->HandleInstanceLockResponse(request);
            return;
        }
        if (action == "set_moving")
        {
            std::string const direction = step.get<std::string>("flag", "forward");
            uint32 movementFlag = MOVEMENTFLAG_FORWARD;
            if (direction == "backward")
                movementFlag = MOVEMENTFLAG_BACKWARD;
            else if (direction == "strafe_left")
                movementFlag = MOVEMENTFLAG_STRAFE_LEFT;
            else if (direction == "strafe_right")
                movementFlag = MOVEMENTFLAG_STRAFE_RIGHT;
            else if (direction == "falling")
                movementFlag = MOVEMENTFLAG_FALLING;
            else
                Require(direction == "forward", "Unknown movement flag: " + direction);
            if (step.get<bool>("enabled"))
                player->AddUnitMovementFlag(movementFlag);
            else
                player->RemoveUnitMovementFlag(movementFlag);
            if (step.get<bool>("unit_state", false))
            {
                if (step.get<bool>("enabled"))
                    player->AddUnitState(UNIT_STATE_MOVING);
                else
                    player->ClearUnitState(UNIT_STATE_MOVING);
            }
        }
        else if (action == "fall")
        {
            float const height = step.get<float>("height");
            Require(height > 0.0f, "Fall needs a positive height");
            Require(player->IsAlive() && !player->IsGameMaster() && !player->GetCommandStatus(CHEAT_GOD) &&
                !player->HasHoverAura() && !player->HasFlyAura() &&
                !player->IsInFlight() && !player->IsInWater() &&
                !player->IsImmunedToDamageOrSchool(SPELL_SCHOOL_MASK_NORMAL),
                "Fall needs a living player that a landing can hurt");
            MovementInfo start = player->m_movementInfo;
            start.pos.Relocate(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ() + height,
                player->GetOrientation());
            start.fallTime = 0;
            start.AddMovementFlag(MOVEMENTFLAG_FALLING);
            player->UpdateFallInformationIfNeed(start, MSG_MOVE_JUMP);
            MovementInfo landing = player->m_movementInfo;
            landing.pos.Relocate(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(),
                player->GetOrientation());
            landing.fallTime = uint32(std::sqrt(2.0f * height / 19.29f) * IN_MILLISECONDS);
            landing.RemoveMovementFlag(MOVEMENTFLAG_FALLING);
            uint32 const healthBefore = player->GetHealth();
            player->HandleFall(landing);
            player->UpdateFallInformationIfNeed(landing, MSG_MOVE_FALL_LAND);
            record.put("height", height);
            record.put("fall_time_ms", landing.fallTime);
            record.put("safe_fall", player->GetTotalAuraModifier(SPELL_AURA_SAFE_FALL));
            record.put("fall_damage_rate", sWorld->getRate(RATE_DAMAGE_FALL));
            record.put("health_lost", healthBefore - player->GetHealth());
        }
        else if (action == "relocate" && step.get_optional<std::string>("around_owner"))
        {
            Creature* centre = GetOwnedCreature(GetPlayer(step.get<std::string>("around_owner")),
                step.get<uint32>("around_entry"));
            Require(centre != nullptr, "Relocation around an owned creature needs a living creature of that entry");
            float const distance = step.get<float>("radius") + centre->GetCombatReach() + player->GetCombatReach() +
                step.get<float>("edge_offset", 0.0f);
            float const bearing = step.get<float>("bearing", 0.0f);
            player->UpdatePosition(centre->GetPositionX() + distance * std::cos(bearing),
                centre->GetPositionY() + distance * std::sin(bearing), centre->GetPositionZ(),
                player->GetOrientation());
            record.put("distance", distance);
        }
        else if (action == "relocate")
        {
            player->UpdatePosition(player->GetPositionX() + step.get<float>("dx", 0.0f),
                player->GetPositionY() + step.get<float>("dy", 0.0f),
                player->GetPositionZ() + step.get<float>("dz", 0.0f), player->GetOrientation());
        }
        else if (action == "relocate_to_creature")
        {
            Creature* creature = player->FindNearestCreature(step.get<uint32>("entry"), step.get<float>("radius", 20.0f));
            Require(creature != nullptr, "No living creature of that entry within the radius");
            player->UpdatePosition(creature->GetPositionX(), creature->GetPositionY(), player->GetPositionZ(),
                player->GetOrientation());
            record.put("destination_x", creature->GetPositionX());
            record.put("destination_y", creature->GetPositionY());
        }
        else if (action == "stop_attack")
        {
            WorldPacket packet(CMSG_ATTACKSTOP, 0);
            player->GetSession()->HandleAttackStopOpcode(packet);
        }
        else if (action == "pvp")
        {
            bool enabled = step.get<bool>("enabled");
            WorldPacket packet(CMSG_TOGGLE_PVP, 1);
            packet << enabled;
            player->GetSession()->HandleTogglePvP(packet);
            bool const expectFlag = step.get<bool>("expect_flag", enabled);
            Require(!enabled || player->IsPvP() == expectFlag,
                expectFlag ? "Native PvP enable request did not flag the player" :
                    "Native PvP enable request flagged the player");
            record.put("pvp_active", player->IsPvP());
        }
        else if (action == "group")
        {
            Player* member = GetPlayer(step.get<std::string>("target"));
            Require(member != player && !member->GetGroup(), "Group fixture requires an ungrouped other player");
            Group* group = player->GetGroup();
            if (!group)
            {
                group = new Group();
                if (!group->Create(player))
                {
                    delete group;
                    throw std::runtime_error("Could not create fixture group");
                }
                sGroupMgr->AddGroup(group);
            }
            if (group->IsFull() && !group->isRaidGroup())
                group->ConvertToRaid();
            Require(group->AddMember(member), "Could not join fixture group");
            if (step.get<bool>("raid", false) && !group->isRaidGroup())
                group->ConvertToRaid();
            if (auto method = step.get_optional<uint32>("loot_method"))
            {
                group->SetLootMethod(LootMethod(*method));
                if (auto looter = step.get_optional<std::string>("master_looter"))
                    group->SetMasterLooterGuid(GetPlayer(*looter)->GetGUID());
                group->SendUpdate();
            }
        }
        else if (action == "guild")
        {
            std::string const name = step.get<std::string>("name", "Chatlogguild");
            Require(!player->GetGuildId(), "Guild fixture needs a leader without a guild");
            Guild* guild = new Guild();
            if (!guild->Create(player, name))
            {
                delete guild;
                throw std::runtime_error("Could not create fixture guild");
            }
            sGuildMgr->AddGuild(guild);
            _consoleRestores.Add("guild delete \"" + name + "\"");
            for (auto const& member : step.get_child("members"))
                Require(guild->AddMember(GetPlayer(member.second.get_value<std::string>())->GetGUID()),
                    "Could not add a fixture guild member");
        }
        else if (action == "lfg_dungeon")
        {
            Group* group = player->GetGroup();
            Require(group != nullptr && !group->isLFGGroup(), "LFG dungeon fixture needs an ordinary group");
            lfg::LFGDungeonData const* dungeon = sLFGMgr->GetLFGDungeon(step.get<uint32>("dungeon"));
            Require(dungeon != nullptr, "Unknown LFG dungeon");
            group->ConvertToLFG();
            group->SetDungeonDifficulty(Difficulty(dungeon->difficulty));
            sLFGMgr->SetDungeon(group->GetGUID(), dungeon->Entry());
            if (auto method = step.get_optional<uint32>("loot_method"))
            {
                group->SetLootMethod(LootMethod(*method));
                group->SendUpdate();
            }
            for (GroupReference* member = group->GetFirstMember(); member; member = member->next())
                if (Player* memberPlayer = member->GetSource())
                    LocalLevelScaling::NotifyScalingChanged(memberPlayer);
        }
        else if (action == "lfg_teleport")
        {
            bool out = step.get<bool>("out", false);
            WorldPacket packet(CMSG_LFG_TELEPORT, 1);
            packet << out;
            player->GetSession()->HandleLfgTeleportOpcode(packet);
            record.put("result", "teleport requested");
        }
        else if (action == "lfg_join")
        {
            std::vector<uint32> slots;
            for (auto const& [unused, dungeon] : step.get_child("dungeons"))
                slots.push_back(dungeon.get_value<uint32>());
            WorldPacket packet(CMSG_LFG_JOIN);
            packet << uint32(step.get<uint32>("roles")) << uint8(0) << uint8(0) << uint8(slots.size());
            for (uint32 slot : slots)
                packet << slot;
            packet << uint8(3) << uint8(0) << uint8(0) << uint8(0) << std::string();
            WorldPackets::LFG::LFGJoin join(std::move(packet));
            join.Read();
            player->GetSession()->HandleLfgJoinOpcode(join);
            record.put("lfg_state", uint32(sLFGMgr->GetState(player->GetGUID())));
        }
        else if (action == "lfg_set_roles")
        {
            WorldPacket packet(CMSG_LFG_SET_ROLES, 1);
            packet << uint8(step.get<uint32>("roles"));
            player->GetSession()->HandleLfgSetRolesOpcode(packet);
        }
        else if (action == "lfg_accept")
        {
            uint32 const proposal = _actors.at(id).lfgProposalId;
            Require(proposal != 0, "No Dungeon Finder proposal was offered");
            WorldPacket packet(CMSG_LFG_PROPOSAL_RESULT, 5);
            packet << proposal << true;
            player->GetSession()->HandleLfgProposalResultOpcode(packet);
            record.put("proposal", proposal);
        }
        else if (action == "lfg_final_credit")
        {
            Map* map = player->GetMap();
            Group const* group = player->GetGroup();
            Require(map != nullptr && map->IsDungeon(), "Final encounter credit needs a dungeon map");
            Require(group != nullptr && group->isLFGGroup(), "Final encounter credit needs a Dungeon Finder group");
            uint32 const dungeon = sLFGMgr->GetDungeon(group->GetGUID());
            Difficulty const difficulty = IsSharedDifficultyMap(map->GetId())
                ? Difficulty(map->GetDifficulty() % 2) : map->GetDifficulty();
            DungeonEncounterList const* encounters = sObjectMgr->GetDungeonEncounterList(map->GetId(), difficulty);
            Require(encounters != nullptr, "The dungeon has no encounters");
            auto const finalEncounter = std::find_if(encounters->begin(), encounters->end(),
                [dungeon](DungeonEncounter const* encounter) { return encounter->lastEncounterDungeon == dungeon; });
            Require(finalEncounter != encounters->end(),
                "No final encounter for Dungeon Finder dungeon " + std::to_string(dungeon));
            map->UpdateEncounterState((*finalEncounter)->creditType, (*finalEncounter)->creditEntry, nullptr);
            record.put("dungeon", dungeon);
            record.put("entry", (*finalEncounter)->creditEntry);
        }
        else if (action == "end_battleground")
        {
            Battleground* battleground = player->GetBattleground();
            Require(battleground != nullptr && !battleground->isArena(), "end_battleground needs a battleground");
            Require(battleground->GetStatus() == STATUS_IN_PROGRESS, "The battleground is not in progress");
            std::string const winner = step.get<std::string>("winner");
            Require(winner == "alliance" || winner == "horde" || winner == "draw",
                "end_battleground winner must be alliance, horde or draw");
            battleground->EndBattleground(winner == "alliance" ? PVP_TEAM_ALLIANCE
                : winner == "horde" ? PVP_TEAM_HORDE : PVP_TEAM_NEUTRAL);
            record.put("winner", winner);
        }
        else if (action == "encounter_start")
        {
            uint32 const entry = step.get<uint32>("boss_entry");
            float const radius = step.get<float>("radius", DefaultEncounterRadius);
            Require(radius > 0.0f && radius <= MaximumEncounterRadius, "Encounter radius must be 0-200 yards");
            Require(!TimelineRecorder::Active(), "Another encounter timeline is already recording");
            Creature* boss = player->FindNearestCreature(entry, radius, true);
            Require(boss != nullptr,
                Acore::StringFormat("encounter_start found no creature {} within {} yards", entry, radius));
            _encounterBoss = Target{ boss->GetMapId(), boss->GetInstanceId(), boss->GetGUID() };
            TimelineRecorder::Begin(boss, GameNowMs());
            record.put("boss", boss->GetGUID().ToString());
        }
        else if (action == "encounter_credit")
        {
            Map* map = player->GetMap();
            Require(map != nullptr && map->IsDungeon(), "Encounter credit needs a dungeon map");
            map->UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, step.get<uint32>("entry"), nullptr);
            record.put("result", "encounter credited");
        }
        else if (action == "ignore")
        {
            Player* ignored = GetPlayer(step.get<std::string>("target"));
            Require(ignored != player && player->GetSocial(), "Ignore fixture needs another player");
            Require(player->GetSocial()->AddToSocialList(ignored->GetGUID(), SOCIAL_FLAG_IGNORED),
                "Could not add the player to the ignore list");
        }
        else if (action == "befriend")
        {
            Player* friendPlayer = GetPlayer(step.get<std::string>("target"));
            Require(friendPlayer != player && player->GetSocial(), "Befriend fixture needs another player");
            Require(player->GetSocial()->AddToSocialList(friendPlayer->GetGUID(), SOCIAL_FLAG_FRIEND),
                "Could not add the player to the friend list");
        }
        else if (action == "add_friend")
        {
            WorldPacket packet(CMSG_ADD_FRIEND, 32);
            packet << _actors.at(step.get<std::string>("target")).name << std::string();
            player->GetSession()->HandleAddFriendOpcode(packet);
            Require(player->GetSocial()->HasFriend(GetPlayer(step.get<std::string>("target"))->GetGUID()),
                "Add friend request did not add the player");
        }
        else if (action == "remove_friend")
        {
            WorldPacket packet(CMSG_DEL_FRIEND, 8);
            packet << GetPlayer(step.get<std::string>("target"))->GetGUID();
            player->GetSession()->HandleDelFriendOpcode(packet);
        }
        else if (action == "leave_group")
        {
            Require(player->GetGroup() != nullptr, "Leave request needs a group");
            WorldPacket packet(CMSG_GROUP_DISBAND, 0);
            player->GetSession()->HandleGroupDisbandOpcode(packet);
            Require(!player->GetGroup(), "Native leave request kept the player grouped");
        }
        else if (action == "die" && step.get<bool>("pet", false))
        {
            Pet* pet = player->GetPet();
            Require(pet && pet->IsAlive(), "Pet death fixture needs a living pet");
            Unit::DealDamage(pet, pet, pet->GetHealth(), nullptr, SELF_DAMAGE, SPELL_SCHOOL_MASK_NORMAL, nullptr,
                false);
            Require(!pet->IsAlive(), "Self damage did not kill the pet");
        }
        else if (action == "die")
        {
            Require(player->IsAlive(), "Death fixture needs a living player");
            Unit::DealDamage(player, player, player->GetHealth(), nullptr, SELF_DAMAGE, SPELL_SCHOOL_MASK_NORMAL,
                nullptr, false);
            bool const revived = step.get<bool>("revived", false);
            Require(player->IsAlive() == revived, revived ? "The death was not followed by a resurrection"
                : "Self damage did not kill the player");
        }
        else if (action == "whisper")
        {
            uint32 const repeat = step.get<uint32>("repeat", 1);
            Require(repeat >= 1 && repeat <= 100, "whisper repeat must be 1 to 100");
            for (uint32 i = 0; i < repeat; ++i)
            {
                WorldPacket packet(CMSG_MESSAGECHAT, 64);
                packet << uint32(CHAT_MSG_WHISPER) << step.get<uint32>("language", LANG_COMMON)
                    << step.get<std::string>("to") << step.get<std::string>("text");
                player->GetSession()->HandleMessagechatOpcode(packet);
            }
            record.put("result", "whisper sent; verify delivery with assertions");
        }
        else if (action == "chat_log_cleanup")
        {
            Require(CoAChatLog::Flush(true), "chat_log_cleanup could not write the pending rows");
            CoAChatLog::Cleanup(uint32(GameTime::GetGameTime().count()) + step.get<uint32>("days_ahead") * DAY,
                !step.get<bool>("background", false));
        }
        else if (action == "addon_message")
        {
            WorldPacket packet(CMSG_MESSAGECHAT, 64);
            packet << uint32(CHAT_MSG_WHISPER) << uint32(LANG_ADDON) << player->GetName()
                << step.get<std::string>("prefix") + "\t" + step.get<std::string>("text");
            player->GetSession()->HandleMessagechatOpcode(packet);
            record.put("result", "addon message sent to self");
        }
        else if (action == "release_spirit")
        {
            Require(!player->IsAlive() && !player->HasPlayerFlag(PLAYER_FLAGS_GHOST),
                "Release needs an unreleased body");
            WorldPacket packet(CMSG_REPOP_REQUEST, 1);
            packet << uint8(0);
            player->GetSession()->HandleRepopRequestOpcode(packet);
            if (step.get<bool>("refused", false))
                Require(!player->IsAlive() && !player->HasPlayerFlag(PLAYER_FLAGS_GHOST), "Release was not refused");
            else
                Require(player->IsAlive() || player->HasPlayerFlag(PLAYER_FLAGS_GHOST),
                    "Native release request left the body unreleased");
        }
        else if (action == "command")
        {
            ChatHandler handler(player->GetSession());
            bool accepted = handler.ParseCommands(CommandText(step)) && !handler.HasSentErrorMessage();
            if (step.get<bool>("rejected", false))
            {
                Require(!accepted, "Player command was accepted");
                record.put("result", "rejected");
            }
            else
            {
                Require(accepted, "Player command failed");
                record.put("result", "submitted; verify effects with assertions");
            }
        }
        else if (action == "prepare_quest" || action == "reward_quest")
        {
            Quest const* quest = sObjectMgr->GetQuestTemplate(step.get<uint32>("quest"));
            Require(quest != nullptr, "Unknown quest template");
            if (action == "prepare_quest")
            {
                Require(!player->IsActiveQuest(quest->GetQuestId()) && player->CanAddQuest(quest, false),
                    "Cannot prepare quest fixture");
                player->AddQuestAndCheckCompletion(quest, nullptr);
                for (uint8 index = 0; index < QUEST_ITEM_OBJECTIVES_COUNT; ++index)
                    if (quest->RequiredItemId[index] && quest->RequiredItemCount[index])
                    {
                        uint32 held = player->GetItemCount(quest->RequiredItemId[index]);
                        if (held < quest->RequiredItemCount[index])
                            Require(player->AddItem(quest->RequiredItemId[index], quest->RequiredItemCount[index] - held),
                                "Cannot grant quest objective item");
                    }
                if (step.get<bool>("complete", true))
                    player->CompleteQuest(quest->GetQuestId());
            }
            else
            {
                uint32 choice = step.get<uint32>("choice", 0);
                Require(choice < QUEST_REWARD_CHOICES_COUNT && player->CanRewardQuest(quest, choice, false),
                    "Quest reward eligibility rejected");
                player->RewardQuest(quest, choice, player);
            }
        }
        else if (action == "restore_quest_spells")
            player->learnQuestRewardedSpells();
        else if (action == "login_hooks")
            sScriptMgr->OnPlayerLogin(player);
        else if (action == "open_item")
        {
            Item* item = player->GetItemByEntry(step.get<uint32>("item"));
            Require(item != nullptr, "Item must be granted before opening");
            WorldPacket request(CMSG_OPEN_ITEM, 2);
            request << item->GetBagSlot() << item->GetSlot();
            if (sScriptMgr->CanPacketReceive(player->GetSession(), request))
                player->GetSession()->HandleOpenItemOpcode(request);
        }
        else if (action == "set_phase")
        {
            uint32 const newPhase = step.get<uint32>("value", _phase);
            UnownedFixtureSummons::TrackPhase(_phase, newPhase);
            player->SetPhaseMask(newPhase, true);
        }
        else if (action == "set_money")
            player->SetMoney(step.get<uint32>("value"));
        else if (action == "set_honor")
            player->SetHonorPoints(step.get<uint32>("value"));
        else if (action == "add_at_login_flag")
        {
            uint32 const flag = step.get<uint32>("id");
            player->SetAtLoginFlag(AtLoginFlags(flag));
            CharacterDatabase.DirectExecute("UPDATE characters SET at_login = at_login | {} WHERE guid = {}", flag,
                player->GetGUID().GetCounter());
        }
        else if (action == "set_player_setting")
            player->UpdatePlayerSetting(step.get<std::string>("source"), step.get<uint32>("index"),
                step.get<uint32>("value"));
        else if (action == "use_nearby_gameobject")
        {
            ObjectGuid owner;
            if (auto ownerId = step.get_optional<std::string>("owner"))
                owner = GetPlayer(*ownerId)->GetGUID();
            std::list<GameObject*> objects;
            if (auto listed = step.get_child_optional("entries"))
                for (auto const& [key, entry] : *listed)
                    player->GetGameObjectListWithEntryInGrid(objects, entry.get_value<uint32>(), 20.0f);
            else
                player->GetGameObjectListWithEntryInGrid(objects, step.get<uint32>("entry"), 20.0f);
            objects.remove_if([player, owner](GameObject* object)
            {
                return !object->IsInWorld() || !player->InSamePhase(object) ||
                    (!owner.IsEmpty() && object->GetOwnerGUID() != owner);
            });
            GameObject* chosen = ChosenGameObject(player, objects, step.get<bool>("nearest", false),
                "Nearby gameobject use needs exactly one object");
            WorldPacket packet(CMSG_GAMEOBJ_USE, 8);
            packet << chosen->GetGUID();
            if (sScriptMgr->CanPacketReceive(player->GetSession(), packet))
                player->GetSession()->HandleGameObjectUseOpcode(packet);
        }
        else if (action == "voidportal")
        {
            std::string op = step.get<std::string>("op");
            if (op == "force")
                Ascension::VoidPortal::ForceSpawnForTest(step.get<uint32>("group"), step.get<uint32>("spawn"));
            else if (op == "roll")
                Ascension::VoidPortal::ForceProximityRollForTest(step.get<bool>("success"));
            else
                Require(false, "Unknown voidportal op");
        }
        else if (action == "spell_click_nearby")
        {
            Creature* creature = player->FindNearestCreature(step.get<uint32>("entry"), 20.0f, true);
            Require(creature != nullptr, "Spell click needs a living creature of that entry within 20 yards");
            WorldPacket packet(CMSG_SPELLCLICK, 8);
            packet << creature->GetGUID();
            if (sScriptMgr->CanPacketReceive(player->GetSession(), packet))
                player->GetSession()->HandleSpellClick(packet);
        }
        else if (action == "attack_nearby" || action == "loot_nearby")
        {
            std::list<Creature*> creatures;
            player->GetCreatureListWithEntryInGrid(creatures, step.get<uint32>("entry"),
                step.get<float>("radius", 40.0f));
            size_t found = creatures.size();
            creatures.remove_if([player, &action](Creature* creature)
            {
                return !creature->IsInWorld() || (action == "attack_nearby") != creature->IsAlive();
            });
            Require(!creatures.empty(), "No matching nearby creature among " + std::to_string(found));
            if (action == "attack_nearby")
                creatures.sort([player](Creature* left, Creature* right)
                {
                    return player->GetDistance(left) < player->GetDistance(right);
                });
            if (action == "loot_nearby")
                creatures.sort([player](Creature* left, Creature* right)
                {
                    return player->isAllowedToLoot(left) && !player->isAllowedToLoot(right);
                });
            WorldPacket packet(action == "attack_nearby" ? CMSG_ATTACKSWING : CMSG_LOOT, 8);
            packet << creatures.front()->GetGUID();
            if (action == "attack_nearby")
            {
                Require(player->IsValidAttackTarget(creatures.front()), "Invalid melee attack target");
                if (step.get<bool>("kill", false))
                {
                    if (!step.get<bool>("all", false))
                        creatures.resize(1);
                    for (Creature* creature : creatures)
                    {
                        Require(player->IsValidAttackTarget(creature), "Invalid melee attack target");
                        Unit::DealDamage(player, creature, creature->GetMaxHealth() * 100u, nullptr, DIRECT_DAMAGE,
                            SPELL_SCHOOL_MASK_NORMAL);
                        Require(!creature->IsAlive(),
                            "Killing blow did not kill, health left " + std::to_string(creature->GetHealth()));
                    }
                }
                else if (auto damagePct = step.get_optional<int32>("damage_pct"))
                {
                    Require(*damagePct > 0 && *damagePct < 100, "Damage share outside (0, 100)");
                    Unit::DealDamage(player, creatures.front(), creatures.front()->CountPctFromMaxHealth(*damagePct),
                        nullptr, DIRECT_DAMAGE, SPELL_SCHOOL_MASK_NORMAL);
                }
                else
                    player->GetSession()->HandleAttackSwingOpcode(packet);
            }
            else
            {
                player->UpdatePosition(creatures.front()->GetPositionX(), creatures.front()->GetPositionY(),
                    creatures.front()->GetPositionZ(), player->GetOrientation(), true);
                if (sScriptMgr->CanPacketReceive(player->GetSession(), packet))
                    player->GetSession()->HandleLootOpcode(packet);
            }
        }
        else if (action == "select")
        {
            Unit* target = GetUnit(step.get<std::string>("target"));
            WorldPacket packet(CMSG_SET_SELECTION, 8);
            packet << target->GetGUID();
            player->GetSession()->HandleSetSelectionOpcode(packet);
            Require(player->GetTarget() == target->GetGUID(), "Selection did not take effect");
        }
        else if (action == "minion_kill")
        {
            Creature* minion = GetOwnedCreature(player, step.get<uint32>("minion"));
            Require(minion != nullptr, "Minion kill needs a living owned creature of that entry");
            Unit* victim = GetUnit(step.get<std::string>("target"));
            Require(victim->IsAlive(), "Minion kill target is already dead");
            uint32 const killingDamage = uint32(std::min<uint64>(uint64(victim->GetMaxHealth()) * 100u,
                std::numeric_limits<uint32>::max()));
            Unit::DealDamage(minion, victim, killingDamage, nullptr, DIRECT_DAMAGE, SPELL_SCHOOL_MASK_NORMAL);
            Require(!victim->IsAlive(), "Minion killing blow did not kill, health left " +
                std::to_string(victim->GetHealth()));
        }
        else if (action == "select_nearby")
        {
            float const radius = step.get<float>("radius", 40.0f);
            Creature* creature = player->FindNearestCreature(step.get<uint32>("entry"), radius, true);
            Require(creature != nullptr, "Select needs a living creature of that entry within " +
                std::to_string(radius) + " yards");
            WorldPacket packet(CMSG_SET_SELECTION, 8);
            packet << creature->GetGUID();
            player->GetSession()->HandleSetSelectionOpcode(packet);
            Require(player->GetTarget() == creature->GetGUID(), "Selection did not take effect");
        }
        else if (action == "loot_creature")
        {
            Unit* target = GetUnit(step.get<std::string>("target"));
            WorldPacket packet(CMSG_LOOT, 8);
            packet << target->GetGUID();
            if (sScriptMgr->CanPacketReceive(player->GetSession(), packet))
                player->GetSession()->HandleLootOpcode(packet);
        }
        else if (action == "loot_slot")
        {
            uint32 slot = step.get<uint32>("slot", 0);
            if (auto entry = step.get_optional<uint32>("item"))
                slot = OpenLootSlotForItem(player, *entry);
            WorldPacket packet(CMSG_AUTOSTORE_LOOT_ITEM, 1);
            packet << uint8(slot);
            if (sScriptMgr->CanPacketReceive(player->GetSession(), packet))
                player->GetSession()->HandleAutostoreLootItemOpcode(packet);
        }
        else if (action == "loot_roll")
        {
            Group* group = player->GetGroup();
            Require(group != nullptr, "A loot roll needs a group");
            uint32 const entry = step.get<uint32>("item");
            auto const rolls = group->GetRolls();
            auto const pending = std::find_if(rolls.begin(), rolls.end(), [player, entry](Roll const* roll)
            {
                return (roll->itemid == entry || ItemScaling::BaseEntry(roll->itemid) == entry) &&
                    roll->playerVote.contains(player->GetGUID());
            });
            Require(pending != rolls.end(), "No pending roll for this item includes the player");
            WorldPacket packet(CMSG_LOOT_ROLL, 8 + 4 + 1);
            packet << (*pending)->itemGUID << uint32((*pending)->itemSlot) << uint8(step.get<uint32>("vote"));
            if (sScriptMgr->CanPacketReceive(player->GetSession(), packet))
                player->GetSession()->HandleLootRoll(packet);
        }
        else if (action == "start_group_loot")
        {
            Group* group = player->GetGroup();
            Require(group != nullptr, "Group loot fixture requires a group");
            Unit* target = GetUnit(step.get<std::string>("target"));
            Creature* creature = target->ToCreature();
            Require(creature != nullptr && !creature->IsAlive(), "Group loot fixture requires a dead creature");
            uint32 const entry = step.get<uint32>("item");
            creature->loot.clear();
            creature->loot.lootOwnerGUID = player->GetGUID();
            creature->loot.AddItem(LootStoreItem(entry, 0, 100.0f, false, LOOT_MODE_DEFAULT, 0, 1, 1));
            creature->loot.gold = step.get<uint32>("money", 0);
            creature->SetDynamicFlag(UNIT_DYNFLAG_LOOTABLE);
            group->GroupLoot(&creature->loot, creature);
        }
        else if (action == "send_mail")
        {
            Player* recipient = GetPlayer(step.get<std::string>("target"));
            CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
            MailDraft("Harness mail", "Sent by the gameplay harness")
                .SendMailTo(trans, MailReceiver(recipient), MailSender(player));
            CharacterDatabase.DirectCommitTransaction(trans);
        }
        else if (action == "master_loot_give")
        {
            Player* recipient = GetPlayer(step.get<std::string>("target"));
            WorldPacket packet(CMSG_LOOT_MASTER_GIVE, 8 + 1 + 8);
            packet << player->GetLootGUID() << OpenLootSlotForItem(player, step.get<uint32>("item"))
                << recipient->GetGUID();
            if (sScriptMgr->CanPacketReceive(player->GetSession(), packet))
                player->GetSession()->HandleLootMasterGiveOpcode(packet);
        }
        else if (action == "loot_money")
        {
            WorldPacket packet(CMSG_LOOT_MONEY, 0);
            if (sScriptMgr->CanPacketReceive(player->GetSession(), packet))
                player->GetSession()->HandleLootMoneyOpcode(packet);
        }
        else if (action == "close_loot")
        {
            WorldPacket request(CMSG_LOOT_RELEASE, 8);
            request << player->GetLootGUID();
            player->GetSession()->HandleLootReleaseOpcode(request);
        }
        else if (action == "collect_loot")
        {
            ObjectGuid const guid = player->GetLootGUID();
            Item* container = player->GetItemByGuid(guid);
            if (step.get<bool>("all", false))
            {
                Loot* window = container ? &container->loot : nullptr;
                Creature* corpse = nullptr;
                if (auto target = step.get_optional<std::string>("target"))
                {
                    corpse = GetUnit(*target)->ToCreature();
                    Require(corpse && !corpse->IsAlive(), "Loot target must be a creature corpse");
                    Require(guid == corpse->GetGUID() || (!guid && corpse->loot.isLooted()),
                        "Corpse loot is not open");
                    window = &corpse->loot;
                }
                Require(window != nullptr, "No open loot");
                uint32 collected = 0;
                uint32 received = 0;
                for (uint32 slot = 0; slot < window->items.size(); ++slot)
                {
                    LootItem const* loot = window->LootItemInSlot(slot, player);
                    if (!loot || !loot->count || !loot->AllowedForPlayer(player, guid))
                        continue;
                    uint32 const entry = loot->itemid;
                    uint32 const expected = loot->count;
                    ItemPosCountVec dest;
                    if (player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, entry, expected) ==
                        EQUIP_ERR_CANT_CARRY_MORE_OF_THIS)
                        continue;
                    uint32 const before = player->GetItemCount(entry);
                    WorldPacket request(CMSG_AUTOSTORE_LOOT_ITEM, 1);
                    request << uint8(slot);
                    player->GetSession()->HandleAutostoreLootItemOpcode(request);
                    Require(player->GetItemCount(entry) == before + expected, "Loot did not reach the player's inventory");
                    received += expected;
                    ++collected;
                    if (player->GetLootGUID() != guid)
                        break;
                }
                Require(corpse || collected > 0, "No loot slot was available");
                _actors.at(id).lootReceived = received;
                record.put("collected", collected);
                record.put("received", received);
            }
            else
            {
                Require(container && !container->loot.items.empty(), "No open item loot");
                LootItem const& loot = container->loot.items.front();
                Require(!loot.is_looted && loot.count, "First loot slot is unavailable");
                uint32 entry = loot.itemid;
                uint32 expected = loot.count;
                uint32 before = player->GetItemCount(entry);
                WorldPacket request(CMSG_AUTOSTORE_LOOT_ITEM, 1);
                request << uint8(0);
                player->GetSession()->HandleAutostoreLootItemOpcode(request);
                uint32 after = player->GetItemCount(entry);
                Require(after == before + expected, "Loot did not reach the player's inventory");
                _actors.at(id).lootReceived = after - before;
                record.put("item", entry);
                record.put("received", after - before);
            }
        }
        else if (action == "area_trigger")
        {
            WorldPacket packet(CMSG_AREATRIGGER, 4);
            packet << step.get<uint32>("id");
            player->GetSession()->HandleAreaTriggerOpcode(packet);
        }
        else if (action == "banker_activate")
        {
            ObjectGuid guid;
            if (auto target = step.get_optional<std::string>("target"))
                guid = GetUnit(*target)->GetGUID();
            else if (auto owner = step.get_optional<std::string>("owner"))
            {
                Creature* owned = GetOwnedCreature(GetPlayer(*owner), step.get<uint32>("entry"));
                Require(owned != nullptr, "That actor has no creature of that entry out");
                guid = owned->GetGUID();
            }
            else
            {
                Creature* companion = player->GetGuardianPet();
                if (!companion)
                    companion = player->GetCompanionPet();
                if (!companion && player->GetCritterGUID())
                    companion = ObjectAccessor::GetCreatureOrPetOrVehicle(*player, player->GetCritterGUID());
                Require(companion != nullptr, "Banker activate needs a target or a summoned companion");
                guid = companion->GetGUID();
            }
            if (Creature* clicked = ObjectAccessor::GetCreatureOrPetOrVehicle(*player, guid))
                if (!clicked->IsWithinDistInMap(player, INTERACTION_DISTANCE))
                    player->UpdatePosition(clicked->GetPositionX(), clicked->GetPositionY(),
                                           clicked->GetPositionZ(), player->GetOrientation(), true);

            WorldPacket packet(CMSG_BANKER_ACTIVATE, 8);
            packet << guid;
            player->GetSession()->HandleBankerActivateOpcode(packet);
        }
        else if (action == "personal_bank_store_money" || action == "personal_bank_refund" ||
                 action == "personal_bank_open" || action == "personal_bank_swap" ||
                 action == "personal_bank_deposit_money" || action == "personal_bank_buy_tab")
            RunPersonalBankStep(action, player, step, record);
        else if (action == "binder_activate")
        {
            Unit* innkeeper = nullptr;
            if (auto target = step.get_optional<std::string>("target"))
                innkeeper = GetUnit(*target);
            else
                innkeeper = GetOwnedCreature(GetPlayer(step.get<std::string>("owner")), step.get<uint32>("entry"));
            Require(innkeeper != nullptr, "That actor has no creature of that entry out");
            if (!innkeeper->IsWithinDistInMap(player, INTERACTION_DISTANCE))
                player->UpdatePosition(innkeeper->GetPositionX(), innkeeper->GetPositionY(),
                                       innkeeper->GetPositionZ(), player->GetOrientation(), true);
            WorldPacket packet(CMSG_BINDER_ACTIVATE, 8);
            packet << innkeeper->GetGUID();
            player->GetSession()->HandleBinderActivateOpcode(packet);
        }
        else if (action == "system_mail")
        {
            std::string const kind = step.get<std::string>("kind");
            Require(kind == "postmaster" || kind == "reward" || kind == "recovery" || kind == "refund"
                        || kind == "server" || kind == "self",
                    "system_mail kind must be postmaster, reward, recovery, refund, server or self");
            Item* item = Item::CreateItem(step.get<uint32>("item"), 1, player);
            Require(item != nullptr, "system_mail could not create the item");
            CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
            item->SaveToDB(trans);
            MailSender const sender = kind == "postmaster" ? MailSender(MAIL_CREATURE, 34337)
                                    : kind == "self"       ? MailSender(player)
                                                           : MailSender(MAIL_NORMAL, 0, MAIL_STATIONERY_GM);
            std::string const subject = kind == "reward" ? RECRUIT_A_FRIEND_REWARD_MAIL_SUBJECT
                : kind == "recovery"                     ? ITEM_RECOVERY_MAIL_SUBJECT
                : kind == "refund"                       ? WORLDFORGED_REFUND_MAIL_SUBJECT
                                                         : "System mail";
            MailDraft(subject, "Sent by the gameplay test.").AddItem(item)
                .SendMailTo(trans, MailReceiver(player, player->GetGUID().GetCounter()), sender);
            CharacterDatabase.CommitTransaction(trans);
        }
        else if (action == "forget_vanity")
            AscensionVanityOwnership::ForgetItemForTest(player, step.get<uint32>("item"));
        else if (action == "destroy_item")
        {
            Item* item = player->GetItemByEntry(step.get<uint32>("item"));
            Require(item != nullptr, "The player carries no item of that entry");
            WorldPacket packet(CMSG_DESTROYITEM, 6);
            packet << uint8(item->GetBagSlot()) << uint8(item->GetSlot()) << uint8(0)
                   << uint8(0) << uint8(0) << uint8(0);
            WorldPackets::Item::DestroyItem request(std::move(packet));
            request.Read();
            player->GetSession()->HandleDestroyItemOpcode(request);
        }
        else if (action == "economy_log_cleanup")
            CoAEconomyLog::Cleanup(uint32(GameTime::GetGameTime().count()) + step.get<uint32>("days_ahead") * DAY,
                !step.get<bool>("background", false));
        else if (action == "economy_log_keep_days")
        {
            uint32 const previous = CoAEconomyLog::SetKeepDays(step.get<uint32>("days"),
                uint32(GameTime::GetGameTime().count()));
            if (!_economyLogKeepDays)
                _economyLogKeepDays.emplace(previous);
        }
        else if (action == "start_challenge")
        {
            WorldPacket packet(CMSG_COA_START_CHALLENGE, 8);
            packet << uint32(step.get<uint32>("challenge")) << uint32(step.get<uint32>("level"));
            sScriptMgr->CanPacketReceive(player->GetSession(), packet);
            record.put("result", "submitted; verify the answer with assertions");
        }
        else if (action == "stop_challenge")
        {
            WorldPacket packet(CMSG_COA_STOP_CHALLENGE, 4);
            packet << uint32(step.get<uint32>("challenge"));
            sScriptMgr->CanPacketReceive(player->GetSession(), packet);
            record.put("result", "submitted; verify the answer with assertions");
        }
        else if (action == "gossip_hello")
        {
            ObjectGuid guid = player->GetCritterGUID();
            if (auto target = step.get_optional<std::string>("target"))
                guid = GetUnit(*target)->GetGUID();
            else if (auto entry = step.get_optional<uint32>("entry"))
            {
                Creature* creature = player->FindNearestCreature(*entry, 40.0f, true);
                Require(creature != nullptr, "Gossip needs a living creature of that entry within 40 yards");
                if (!creature->IsWithinDistInMap(player, INTERACTION_DISTANCE))
                    player->UpdatePosition(creature->GetPositionX(), creature->GetPositionY(),
                                           creature->GetPositionZ(), player->GetOrientation(), true);
                guid = creature->GetGUID();
            }
            Require(!guid.IsEmpty(), "Gossip needs a target, a creature entry or a summoned companion");
            player->PlayerTalkClass->ClearMenus();
            WorldPacket packet(CMSG_GOSSIP_HELLO, 8);
            packet << guid;
            player->GetSession()->HandleGossipHelloOpcode(packet);
        }
        else if (action == "gossip_select")
        {
            auto const& menu = player->PlayerTalkClass->GetGossipMenu();
            WorldPacket packet(CMSG_GOSSIP_SELECT_OPTION, 16);
            packet << menu.GetSenderGUID() << menu.GetMenuId() << step.get<uint32>("option");
            if (auto const code = step.get_optional<std::string>("code"))
                packet << *code;
            else if (auto const codeActor = step.get_optional<std::string>("code_actor"))
                packet << _actors.at(*codeActor).name;
            player->GetSession()->HandleGossipSelectOptionOpcode(packet);
        }
        else if (action == "sell_item")
        {
            Creature* vendor = GetGiver(player, step.get<uint32>("entry"));
            Require(vendor != nullptr, "No vendor of that entry is within reach of the player");
            Item* item = player->GetItemByEntry(step.get<uint32>("item"));
            Require(item != nullptr, "The player carries no item of that entry");
            WorldPacket packet(CMSG_SELL_ITEM, 20);
            packet << vendor->GetGUID() << item->GetGUID() << uint32(step.get<uint32>("count", 0));
            WorldPackets::Item::SellItem request(std::move(packet));
            request.Read();
            player->GetSession()->HandleSellItemOpcode(request);
        }
        else if (action == "who")
        {
            sWhoListCacheMgr->Update();
            WorldPacket request(CMSG_WHO, 32);
            std::string name;
            if (auto target = step.get_optional<std::string>("target"))
                name = _actors.at(*target).name;
            request << uint32(1) << uint32(255) << name << std::string();
            request << step.get<uint32>("race_mask", UINT32_MAX) << step.get<uint32>("class_mask", UINT32_MAX);
            request << uint32(0) << uint32(0);
            uint32 before = _actors.at(step.get<std::string>("actor")).whoResponses;
            player->GetSession()->HandleWhoOpcode(request);
            Require(_actors.at(step.get<std::string>("actor")).whoResponses == before + 1,
                "Who request did not produce a native response");
        }
        else if (action == "summon")
        {
            std::string id = step.get<std::string>("as");
            Require(!_actors.count(id) && !_targets.count(id), "Duplicate actor id");
            Position position = player->GetPosition();
            position.m_positionX += step.get<float>("distance", 5);
            TempSummon* creature = step.get<bool>("unowned", false)
                ? player->GetMap()->SummonCreature(step.get<uint32>("entry"), position)
                : player->SummonCreature(step.get<uint32>("entry"), position, TEMPSUMMON_MANUAL_DESPAWN);
            Require(creature != nullptr, "Could not summon creature: " + id);
            _targets.emplace(id, Target{ creature->GetMapId(), creature->GetInstanceId(), creature->GetGUID() });
            creature->SetPhaseMask(player->GetPhaseMask(), true);
            if (auto aiAction = step.get_optional<int32>("ai_action"))
            {
                Require(creature->AI() != nullptr, "Summoned creature has no AI for its action");
                creature->AI()->DoAction(*aiAction);
            }
            record.put("result", creature->GetCreatureTemplate()->Entry);
        }
        else if (action == "bind_nearby")
        {
            std::string id = step.get<std::string>("as");
            Require(!_actors.count(id) && !_targets.count(id), "Duplicate actor id");
            Creature* creature = player->FindNearestCreature(step.get<uint32>("entry"),
                step.get<float>("radius", 60.0f), true);
            Require(creature != nullptr, "Could not find nearby creature: " + id);
            _targets.emplace(id, Target{ creature->GetMapId(), creature->GetInstanceId(), creature->GetGUID(), true });
            record.put("result", creature->GetCreatureTemplate()->Entry);
        }
        else if (action == "pet_stance")
        {
            Pet* pet = player->GetPet();
            Require(pet != nullptr, "Pet stance requires a current pet");
            uint32 const stance = step.get<uint32>("stance");
            Require(stance == REACT_PASSIVE || stance == REACT_DEFENSIVE || stance == REACT_AGGRESSIVE,
                "Pet stance must be a react state");
            WorldPacket packet(CMSG_PET_ACTION, 20);
            packet << pet->GetGUID() << uint32(stance | (uint32(ACT_REACTION) << 24)) << ObjectGuid::Empty;
            player->GetSession()->HandlePetAction(packet);
        }
        else if (action == "attack")
        {
            Unit* target = GetUnit(step.get<std::string>("target"));
            Require(player->IsValidAttackTarget(target), "Invalid melee attack target");
            if (step.get<bool>("pet", false))
            {
                Pet* pet = player->GetPet();
                Require(pet != nullptr, "Pet attack requires a current pet");
                WorldPacket packet(CMSG_PET_ACTION, 20);
                packet << pet->GetGUID() << uint32(COMMAND_ATTACK | (uint32(ACT_COMMAND) << 24)) << target->GetGUID();
                player->GetSession()->HandlePetAction(packet);
            }
            else
                SubmitAttackSwing(player, target);
        }
        else if (action == "cancel_aura")
        {
            Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown aura cancellation spell");
            WorldPacket packet(CMSG_CANCEL_AURA, 4);
            packet << spell;
            player->GetSession()->HandleCancelAuraOpcode(packet);
        }
        else if (action == "reconnect")
        {
            Actor& actor = _actors.at(step.get<std::string>("actor"));
            std::unique_ptr<WorldSession> previous = std::move(actor.session);
            CreateSession(actor);
            actor.worldStates.clear();
            previous->SetPlayer(nullptr);
            actor.session->SetPlayer(player);
            player->SetSession(actor.session.get());
            delete player->PlayerTalkClass;
            player->PlayerTalkClass = new PlayerMenu(actor.session.get());
            actor.session->HandlePlayerLoginToCharInWorld(player);
        }
        else if (action == "cancel_mount")
        {
            WorldPacket packet(CMSG_CANCEL_MOUNT_AURA, 0);
            player->GetSession()->HandleCancelMountAuraOpcode(packet);
        }
        else if (action == "set_aura")
        {
            Unit* recipient = player;
            if (step.get<bool>("pet", false))
                recipient = player->GetGuardianPet();
            if (auto entry = step.get_optional<uint32>("owned_entry"))
                recipient = GetOwnedCreature(player, *entry);
            if (auto target = step.get_optional<std::string>("target"))
                recipient = GetUnit(*target);
            Require(recipient != nullptr, "Aura fixture requires its selected player, pet or owned creature");
            SpellInfo const* info = sSpellMgr->GetSpellInfo(spell);
            Require(info != nullptr, "Unknown fixture aura");
            auto const casterId = step.get_optional<std::string>("caster");
            Unit* auraCaster = casterId ? GetUnit(*casterId) : recipient;
            ObjectGuid const casterGuid = casterId ? auraCaster->GetGUID() : ObjectGuid::Empty;
            uint32 stacks = step.get<uint32>("stacks");
            Require(stacks <= std::max<uint32>(1, info->CalcMaxAuraStacks(recipient)),
                "Fixture aura exceeds its stack limit");
            if (!stacks)
                recipient->RemoveAurasDueToSpell(spell, casterGuid);
            else
            {
                Aura* aura = recipient->GetAura(spell, casterGuid);
                if (!aura)
                    aura = auraCaster->AddAura(spell, recipient);
                bool const refusable = step.get<bool>("refusable", false);
                if (refusable)
                    record.put("applied", aura != nullptr);
                Require(aura != nullptr || refusable, "Could not apply fixture aura");
                if (aura)
                {
                    aura->SetStackAmount(uint8(stacks));
                    if (aura->GetMaxDuration() == 0)
                    {
                        aura->SetMaxDuration(60000);
                        aura->SetDuration(60000);
                    }
                    if (auto amount = step.get_optional<int32>("amount"))
                    {
                        AuraEffect* effect = aura->GetEffect(uint8(step.get<uint32>("effect", EFFECT_0)));
                        Require(effect != nullptr, "Fixture aura has no such effect");
                        effect->ChangeAmount(*amount);
                    }
                }
            }
        }
        else if (action == "repair_at")
        {
            ObjectGuid npc;
            if (Creature* owned = GetOwnedCreature(GetPlayer(step.get<std::string>("owner")), step.get<uint32>("entry")))
                npc = owned->GetGUID();
            record.put("npc_found", !npc.IsEmpty());
            WorldPacket packet(CMSG_REPAIR_ITEM, 8 + 8 + 1);
            packet << npc << ObjectGuid::Empty << uint8(0);
            player->GetSession()->HandleRepairItemOpcode(packet);
        }
        else if (action == "durability_loss")
        {
            double const percent = step.get<double>("percent");
            Require(percent > 0.0 && percent <= 100.0, "Durability loss needs a percent in (0, 100]");
            player->DurabilityLossAll(percent / 100.0, false);
        }
        else if (action == "money")
        {
            int32 const copper = step.get<int32>("copper");
            Require(copper > 0, "Money fixture needs a positive copper amount");
            player->ModifyMoney(copper);
            Require(player->GetMoney() >= uint32(copper), "Money fixture failed");
        }
        else if (action == "grant_resource")
        {
            int32 amount = int32(step.get<int32>("amount", 1));
            Require(HandleAscensionReaperResource(player, spell, amount),
                "Resource spell does not belong to this class");
        }
        else if (action == "set_action_button")
        {
            uint8 button = uint8(step.get<uint32>("button"));
            uint32 const barSpell = step.get_optional<uint32>("wildcard_slot")
                ? WildcardSpell(WildcardSlot(player, step.get<uint32>("wildcard_slot"))) : spell;
            Require(player->addActionButton(button, barSpell, ACTION_BUTTON_SPELL) != nullptr,
                "Action button could not be set");
        }
        else if (action == "learn")
        {
            player->learnSpell(spell);
            Require(player->HasSpell(spell), "Spell learning failed");
        }
        else if (action == "unlearn")
            player->removeSpell(spell, step.get<bool>("all_specs", false) ? SPEC_MASK_ALL :
                player->GetActiveSpecMask(), false);
        else if (action == "spell_mod_mutant")
            AddSpellModMutant(player, step, record);
        else if (action == "pet_autocast")
        {
            Pet* pet = player->GetPet();
            Require(pet != nullptr, "Pet autocast request needs a current pet");
            bool const enabled = step.get<bool>("enabled");
            if (step.get<std::string>("via", "autocast") == "set_action")
            {
                CharmInfo* charmInfo = pet->GetCharmInfo();
                Require(charmInfo != nullptr, "Pet action bar request needs charm info");
                uint32 slot = MAX_UNIT_ACTION_BAR_INDEX;
                for (uint32 index = 0; index < MAX_UNIT_ACTION_BAR_INDEX; ++index)
                    if (charmInfo->GetActionBarEntry(index)->GetAction() == spell)
                        slot = index;
                Require(slot < MAX_UNIT_ACTION_BAR_INDEX, "Pet action bar does not hold the spell");
                WorldPacket packet(CMSG_PET_SET_ACTION, 16);
                packet << pet->GetGUID() << slot
                       << uint32(MAKE_UNIT_ACTION_BUTTON(spell, enabled ? ACT_ENABLED : ACT_DISABLED));
                player->GetSession()->HandlePetSetAction(packet);
            }
            else
            {
                WorldPacket packet(CMSG_PET_SPELL_AUTOCAST, 13);
                packet << pet->GetGUID() << spell << enabled;
                WorldPackets::Pet::PetSpellAutocast request(std::move(packet));
                request.Read();
                player->GetSession()->HandlePetSpellAutocastOpcode(request);
            }
        }
        else if (action == "trainer_buy")
        {
            Unit* trainer = step.get_optional<std::string>("target")
                ? GetUnit(step.get<std::string>("target")) : nullptr;
            ObjectGuid guid = trainer ? trainer->GetGUID() : player->GetCritterGUID();
            Require(!guid.IsEmpty(), "Trainer purchase needs a trainer");
            Require(spell != 0, "Trainer purchase needs a spell");

            WorldPacket packet(CMSG_TRAINER_BUY_SPELL, 12);
            packet << guid << int32(spell);
            if (sScriptMgr->CanPacketReceive(player->GetSession(), packet))
            {
                WorldPacket purchase(packet);
                WorldPackets::NPC::TrainerBuySpell request(std::move(purchase));
                request.Read();
                player->GetSession()->HandleTrainerBuySpellOpcode(request);
            }
        }
        else if (action == "talent")
        {
            uint32 rank = step.get<uint32>("rank");
            auto* talent = sTalentStore.LookupEntry(step.get<uint32>("talent"));
            Require(talent && rank < MAX_TALENT_RANK && talent->RankID[rank], "Invalid talent/rank");
            player->LearnTalent(talent->TalentID, rank, step.get<bool>("command", false));
            Require(player->HasTalent(talent->RankID[rank], player->GetActiveSpec()), "Talent learning rejected");
        }
        else if (action == "reset_talents")
        {
            player->resetTalents(true);
            Require(player->GetFreeTalentPoints() == player->CalculateTalentsPoints(), "Talent reset rejected");
        }
        else if (action == "cast" || action == "cast_no_target" || action == "cast_charm" || action == "use_item")
        {
            bool const noExplicitTarget = action == "cast_no_target";
            _actors.at(step.get<std::string>("actor")).castFailureReason.erase(spell);
            SpellCastTargets targets;
            Unit* caster = action != "cast_charm" ? player :
                step.get<bool>("pet", false) ? static_cast<Unit*>(player->GetPet()) : player->GetCharm();
            Require(caster != nullptr, "Player has no charmed unit or pet");
            Unit* target = step.get_optional<std::string>("target") ? GetUnit(step.get<std::string>("target")) : caster;
            if (step.get<bool>("target_pet", false))
            {
                target = player->GetPet();
                Require(target != nullptr, "Cast at a pet needs a current pet");
            }
            if (auto ownedEntry = step.get_optional<uint32>("target_owned_entry"))
            {
                auto const targetOwner = step.get_optional<std::string>("target_owner");
                target = GetOwnedCreature(targetOwner ? GetPlayer(*targetOwner) : player, *ownedEntry);
                Require(target != nullptr, "Cast at an owned creature needs a living creature of that entry");
            }
            if (auto targetItem = step.get_optional<uint32>("target_item"))
            {
                Item* item = player->GetItemByEntry(*targetItem);
                Require(item != nullptr, "Target item is missing");
                targets.SetItemTarget(item);
            }
            else if (auto targetObject = step.get_optional<uint32>("target_gameobject"))
            {
                GameObject* object = player->FindNearestGameObject(*targetObject, 20.0f);
                Require(object != nullptr, "Target gameobject is not nearby");
                targets.SetGOTarget(object);
            }
            else if (!noExplicitTarget)
                targets.SetUnitTarget(target);
            if (auto destination = step.get_child_optional("destination"))
                targets.SetDst(destination->get<float>("x"), destination->get<float>("y"),
                    destination->get<float>("z"), caster->GetOrientation());
            else if (auto anchor = step.get_optional<std::string>("destination_unit"))
            {
                Unit const* unit = GetUnit(*anchor);
                targets.SetDst(unit->GetPositionX(), unit->GetPositionY(), unit->GetPositionZ(),
                    caster->GetOrientation());
                record.put("destination_x", unit->GetPositionX());
                record.put("destination_y", unit->GetPositionY());
            }
            auto const trajectory = step.get_child_optional("trajectory");
            record.put("spell_active", caster->IsPlayer() ? caster->ToPlayer()->HasActiveSpell(spell) :
                caster->HasSpell(spell));
            record.put("line_of_sight", caster->IsWithinLOSInMap(target));
            record.put("target_visible", caster->CanSeeOrDetect(target));
            record.put("target_friendly", caster->IsFriendlyTo(target));
            record.put("caster_faction", caster->GetFaction());
            record.put("target_faction", target->GetFaction());
            if (SpellInfo const* info = sSpellMgr->GetSpellInfo(spell))
                record.put("target_check", uint32(info->CheckTarget(caster, target, false)));
            WorldPacket packet(action == "cast" || action == "cast_no_target" ? CMSG_CAST_SPELL :
                action == "cast_charm" ? CMSG_PET_CAST_SPELL : CMSG_USE_ITEM, 64);
            if (action == "cast" || action == "cast_no_target" || action == "cast_charm")
            {
                if (action == "cast_charm")
                    packet << caster->GetGUID();
                packet << uint8(++_castCount) << spell << uint8(trajectory ? 0x02 : 0);
            }
            else
            {
                Item* item = player->GetItemByEntry(step.get<uint32>("item"));
                Require(item != nullptr, "Item is missing");
                packet << item->GetBagSlot() << item->GetSlot() << uint8(++_castCount) << spell;
                packet << item->GetGUID() << uint32(0) << uint8(0);
            }
            targets.Write(packet);
            if (trajectory && action != "use_item")
                packet << trajectory->get<float>("elevation") << trajectory->get<float>("speed") << uint8(0);
            if (action == "cast" || action == "cast_no_target")
            {
                Actor& actor = _actors.at(step.get<std::string>("actor"));
                actor.clientReadyAtAttempt[spell] = ClientCooldownReady(actor, spell, GameNowMs());
                if (step.get<bool>("ignore_gcd", false))
                {
                    SpellInfo const* gcdInfo = sSpellMgr->GetSpellInfo(spell);
                    Require(gcdInfo != nullptr, "ignore_gcd needs a known spell");
                    player->GetGlobalCooldownMgr().CancelGlobalCooldown(gcdInfo);
                    record.put("gcd_ignored", true);
                }
                player->GetSession()->HandleCastSpellOpcode(packet);
            }
            else if (action == "cast_charm")
                player->GetSession()->HandlePetCastSpellOpcode(packet);
            else
                player->GetSession()->HandleUseItemOpcode(packet);
            record.put("result", "submitted; verify effects with assertions");
        }
        else if (action == "use_gameobject")
        {
            Player* owner = player;
            if (auto id = step.get_optional<std::string>("owner"))
                owner = GetPlayer(*id);
            std::list<GameObject*> objects = OwnedGameObjects(owner, step.get<uint32>("entry"));
            GameObject* chosen = ChosenGameObject(player, objects, step.get<bool>("nearest", false),
                "Gameobject use needs exactly one owned object");
            WorldPacket packet(CMSG_GAMEOBJ_USE, 8);
            packet << chosen->GetGUID();
            ScopedFishingPoolCapture capture(_fishingPools);
            player->GetSession()->HandleGameObjectUseOpcode(packet);
            record.put("result", "submitted; verify effects with assertions");
        }
        else if (action == "summon_gameobject" || action == "hook_fish")
            RunSummonGameObjectStep(action, player, step, record);
        else if (action == "loot_gameobject")
        {
            std::list<GameObject*> objects = OwnedGameObjects(player, step.get<uint32>("entry"));
            Require(objects.size() == 1, "Gameobject loot needs exactly one owned object");
            Require(objects.front()->GetGoType() == GAMEOBJECT_TYPE_CHEST, "Gameobject loot needs a chest");
            player->SendLoot(objects.front()->GetGUID(), LOOT_SKINNING);
            Require(player->GetLootGUID() == objects.front()->GetGUID(), "The chest did not open its loot");
        }
        else if (action == "add_item" || action == "add_bank_item")
            AddFixtureItem(action, player, step);
        else if (action == "set_item_random_property")
        {
            Item* item = player->GetItemByEntry(step.get<uint32>("item"));
            Require(item != nullptr && !item->IsEquipped(), "Random property fixture requires an unequipped item");
            item->SetInt32Value(ITEM_FIELD_RANDOM_PROPERTIES_ID, 0);
            item->SetUInt32Value(ITEM_FIELD_PROPERTY_SEED, 0);
            for (uint8 slot = PROP_ENCHANTMENT_SLOT_0; slot < MAX_ENCHANTMENT_SLOT; ++slot)
                item->ClearEnchantment(EnchantmentSlot(slot));
            item->SetItemRandomProperties(step.get<int32>("property"));
        }
        else if (action == "fill_bags")
        {
            uint32 const target = step.get<uint32>("slots", 0);
            uint32 filled = 0;
            auto fillWithArmor = [&](bool allowUsable)
            {
                for (auto const& stored : *sObjectMgr->GetItemTemplateStore())
                {
                    if (player->GetFreeInventorySpace() <= target)
                        return;

                    ItemTemplate const& proto = stored.second;
                    if (proto.Class != ITEM_CLASS_ARMOR || proto.GetMaxStackSize() > 1 ||
                        proto.MaxCount > 0 || proto.ItemLevel < 1 || player->GetItemCount(stored.first))
                        continue;

                    if (!allowUsable && player->CanUseItem(&proto) == EQUIP_ERR_OK)
                        continue;

                    if (player->AddItem(stored.first, 1))
                        ++filled;
                }
            };
            fillWithArmor(false);
            fillWithArmor(true);
            Require(player->GetFreeInventorySpace() <= target,
                "The bags could not be filled for the full inventory fixture");
            LOG_DEBUG("coa", "gameplay test filled {} bag slots for {}",
                filled, player->GetGUID().ToString());
        }
        else if (action == "equip")
        {
            Item* item = player->GetItemByEntry(step.get<uint32>("item"));
            Require(item != nullptr, "Item must be granted before equipping");
            uint32 slot = step.get<uint32>("slot");
            Require(slot < INVENTORY_SLOT_BAG_END, "Invalid equipment slot");
            WorldPacket packet(CMSG_AUTOEQUIP_ITEM_SLOT, 9);
            packet << item->GetGUID() << uint8(slot);
            WorldPackets::Item::AutoEquipItemSlot request(std::move(packet));
            request.Read();
            Require(request.ItemGuid == item->GetGUID() && request.DestinationSlot == slot,
                "Equipment packet did not round-trip");
            player->GetSession()->HandleAutoEquipItemSlotOpcode(request);
            if (step.get<bool>("rejected", false))
            {
                Require(player->GetItemByPos(INVENTORY_SLOT_BAG_0, uint8(slot)) != item,
                    "Equipment change was expected to be rejected");
                uint16 destination = 0;
                record.put("result", std::to_string(player->CanEquipItem(uint8(slot), destination, item, true)));
            }
            else if (player->GetItemByPos(INVENTORY_SLOT_BAG_0, uint8(slot)) != item)
            {
                uint16 destination = 0;
                InventoryResult equip = player->CanEquipItem(uint8(slot), destination, item, true);
                InventoryResult unequip = player->CanUnequipItem(uint16(INVENTORY_SLOT_BAG_0 << 8) | slot, true);
                throw std::runtime_error("Equipment change rejected: equip error " + std::to_string(equip)
                    + ", unequip error " + std::to_string(unequip) + ", combat "
                    + std::to_string(player->IsInCombat()) + ", casting "
                    + std::to_string(player->IsNonMeleeSpellCast(false)));
            }
        }
        else if (action == "set_skill")
        {
            uint32 const skill = step.get<uint32>("skill");
            Require(sSkillLineStore.LookupEntry(skill) != nullptr, "Unknown fixture skill");
            player->SetSkill(skill, 1, step.get<uint16>("value"), step.get<uint16>("maximum"));
            if (step.get<bool>("refresh_stats", false))
                player->UpdateAllStats();
        }
        else if (action == "gather_skill")
        {
            uint32 const skill = step.get<uint32>("skill");
            player->UpdateGatherSkill(skill, player->GetPureSkillValue(skill), step.get<uint32>("required"));
        }
        else if (action == "give_xp")
            player->GiveXP(step.get<uint32>("amount"), nullptr);
        else if (action == "set_xp_enabled")
        {
            if (step.get<bool>("enabled"))
                player->RemovePlayerFlag(PLAYER_FLAGS_NO_XP_GAIN);
            else
                player->SetPlayerFlag(PLAYER_FLAGS_NO_XP_GAIN);
        }
        else if (action == "set_reputation")
        {
            FactionEntry const* faction = sFactionStore.LookupEntry(step.get<uint32>("id"));
            Require(faction != nullptr && faction->CanHaveReputation(), "Unknown reputation fixture faction");
            int32 const standing = step.get<int32>("value");
            Require(standing >= ReputationMgr::Reputation_Bottom && standing <= ReputationMgr::Reputation_Cap,
                "Invalid fixture reputation");
            player->GetReputationMgr().SetOneFactionReputation(faction, float(standing), false);
            player->GetReputationMgr().SendStates();
        }
        else if (action == "set_level")
        {
            uint32 const level = step.get<uint32>("value");
            Require(level >= 1 && level <= 80, "Invalid fixture level");
            player->GiveLevel(uint8(level));
        }
        else if (action == "reset_cooldown")
        {
            uint32 spell = step.get<uint32>("spell");
            Require(sSpellMgr->GetSpellInfo(spell) != nullptr, "Unknown cooldown fixture spell");
            player->RemoveSpellCooldown(spell, true);
        }
        else if (action == "clear_diminishing")
        {
            Unit* target = player;
            if (auto id = step.get_optional<std::string>("target"))
                target = GetUnit(*id);
            target->ClearDiminishings();
        }
        else if (action == "restore_charges")
        {
            uint32 spell = step.get<uint32>("spell");
            SpellInfo const* info = sSpellMgr->GetSpellInfo(spell);
            Require(info && info->MaxCharges, "Charge fixture needs a spell with native charges");
            player->RestoreSpellCharge(spell, info->MaxCharges);
        }
        else if (action == "set_health")
        {
            Unit* target = player;
            if (step.get<bool>("pet", false))
            {
                target = player->GetPet();
                Require(target != nullptr, "Health fixture needs a current pet");
            }
            uint32 health = step.get<uint32>("value");
            if (auto maximum = step.get_optional<uint32>("maximum"))
            {
                Require(*maximum > 0 && *maximum <= INT32_MAX && health <= *maximum,
                    "Invalid maximum health fixture");
                target->SetMaxHealth(*maximum);
            }
            Require(health > 0 && health <= target->GetMaxHealth(), "Health fixture outside valid range");
            target->SetHealth(health);
        }
        else if (action == "set_combat_avoidance")
        {
            Unit* target = player;
            if (auto id = step.get_optional<std::string>("target"))
                target = GetUnit(*id);
            Require(target != nullptr && target->IsPlayer(), "Combat avoidance fixture needs a player target");
            float dodge = step.get<float>("dodge", 0.0f);
            float parry = step.get<float>("parry", 0.0f);
            target->ToPlayer()->SetRealDodgeParryForTest(dodge, parry);
            if (auto block = step.get_optional<float>("block"))
            {
                Player* blocker = target->ToPlayer();
                Require(*block >= 0.0f && *block <= 100.0f, "Block fixture is a percent from 0 to 100");
                int32& applied = _blockRatingFixtures[blocker->GetGUID()];
                if (applied)
                    blocker->ApplyRatingMod(CR_BLOCK, applied, false);
                applied = 0;
                float const multiplier = blocker->GetRatingMultiplier(CR_BLOCK);
                Require(multiplier > 0.0f, "Block fixture needs a block rating multiplier");
                applied = int32(std::ceil((*block - blocker->GetFloatValue(PLAYER_BLOCK_PERCENTAGE)) / multiplier));
                if (applied)
                    blocker->ApplyRatingMod(CR_BLOCK, applied, true);
                bool const reached = blocker->GetUnitBlockChance() + 0.001f >= *block;
                if (!reached && applied)
                {
                    blocker->ApplyRatingMod(CR_BLOCK, applied, false);
                    applied = 0;
                }
                record.put("block_rating", applied);
                record.put("block_chance", blocker->GetUnitBlockChance());
                if (step.get<bool>("rejected", false))
                {
                    Require(!reached, "Block fixture was accepted");
                    record.put("result", "rejected");
                }
                else
                    Require(reached, "Block fixture needs an equipped, unbroken shield and an unclamped block chance");
            }
        }
        else if (action == "set_health_pct")
        {
            Creature* creature = nullptr;
            if (step.get_optional<std::string>("target"))
            {
                creature = GetUnit(step.get<std::string>("target"))->ToCreature();
                Require(creature != nullptr, "Health threshold target must be a creature");
            }
            else
            {
                std::list<Creature*> creatures;
                player->GetCreatureListWithEntryInGrid(creatures, step.get<uint32>("entry"), 100.0f);
                creatures.remove_if([](Creature* candidate)
                {
                    return !candidate->IsInWorld() || !candidate->IsAlive();
                });
                Require(!creatures.empty(), "No living creature of that entry within 100 yards");
                creatures.sort([player](Creature* first, Creature* second)
                {
                    return player->GetExactDist(first) < player->GetExactDist(second);
                });
                creature = creatures.front();
            }
            Require(creature->IsAlive(), "Health threshold target is not alive");
            uint32 wanted = creature->CountPctFromMaxHealth(step.get<uint32>("pct"));
            Require(wanted > 0, "Health threshold rounds to zero health");
            Require(wanted <= creature->GetHealth(), "set_health_pct cannot raise health");
            Unit::DealDamage(player, creature, creature->GetHealth() - wanted, nullptr, DIRECT_DAMAGE,
                SPELL_SCHOOL_MASK_NORMAL);
            Require(creature->IsAlive() && creature->GetHealth() == wanted,
                "Health threshold left health " + std::to_string(creature->GetHealth()));
        }
        else if (action == "set_power")
        {
            Unit* target = player;
            if (step.get<bool>("pet", false))
            {
                target = player->GetPet();
                Require(target != nullptr, "Power fixture needs a current pet");
            }
            if (auto id = step.get_optional<std::string>("target"))
                target = GetUnit(*id);
            uint32 power = step.get<uint32>("power", POWER_MANA);
            Require(power < MAX_POWERS, "Invalid power index");
            uint32 value = step.get<uint32>("value");
            Require(value <= target->GetMaxPower(Powers(power)), "Power fixture exceeds maximum");
            target->SetPower(Powers(power), value);
        }
        else if (action == "ascension_dungeon_difficulty_packet")
        {
            uint32 const difficulty = step.get<uint32>("value");
            Require(difficulty < MAX_DUNGEON_DIFFICULTY, "Invalid dungeon difficulty");
            WorldPacket packet(CMSG_COA_SET_DUNGEON_DIFFICULTY, 1);
            packet << uint8(difficulty);
            Require(!sScriptMgr->CanPacketReceiveEarly(player->GetSession(), packet),
                "Ascension dungeon difficulty request was not consumed");
            WorldSessionFilter filter(player->GetSession());
            player->GetSession()->Update(0, filter);
        }
        else if (action == "dungeon_difficulty_packet")
        {
            uint32 const difficulty = step.get<uint32>("value");
            Require(difficulty < MAX_DUNGEON_DIFFICULTY, "Invalid dungeon difficulty");
            WorldPacket packet(MSG_SET_DUNGEON_DIFFICULTY, 4);
            packet << difficulty;
            if (sScriptMgr->CanPacketReceive(player->GetSession(), packet))
            {
                WorldPackets::Instance::SetDungeonDifficultyClient request(std::move(packet));
                request.Read();
                player->GetSession()->HandleSetDungeonDifficultyOpcode(request);
            }
        }
        else if (action == "raid_difficulty_packet")
        {
            uint32 const difficulty = step.get<uint32>("value");
            Require(difficulty < MAX_RAID_DIFFICULTY, "Invalid raid difficulty");
            WorldPacket packet(MSG_SET_RAID_DIFFICULTY, 4);
            packet << difficulty;
            if (sScriptMgr->CanPacketReceive(player->GetSession(), packet))
            {
                WorldPackets::Instance::SetRaidDifficultyClient request(std::move(packet));
                request.Read();
                player->GetSession()->HandleSetRaidDifficultyOpcode(request);
            }
        }
        else if (action == "teleport")
        {
            uint32 map = step.get<uint32>("map");
            float x = step.get<float>("x");
            float y = step.get<float>("y");
            float z = step.get<float>("z");
            float o = step.get<float>("o", 0.0f);
            Require(sMapStore.LookupEntry(map) != nullptr, "Unknown map to teleport to");
            uint32 options = step.get<bool>("ignore_access", false) ? TELE_TO_GM_MODE : 0;
            if (step.get<bool>("keep_combat", false))
                options |= TELE_TO_NOT_LEAVE_COMBAT;
            player->TeleportTo(map, x, y, z, o, options);
            record.put("result", "teleport sent");
        }
        else if (action == "teleport_to_spawn")
        {
            ObjectGuid::LowType const spawnId = step.get<ObjectGuid::LowType>("guid");
            CreatureData const* spawn = sObjectMgr->GetCreatureData(spawnId);
            Require(spawn != nullptr, "Unknown creature spawn to teleport to");
            Position destination(spawn->posX, spawn->posY, spawn->posZ, spawn->orientation);
            if (spawn->mapid == player->GetMapId())
            {
                auto const spawned = player->GetMap()->GetCreatureBySpawnIdStore().equal_range(spawnId);
                if (spawned.first != spawned.second && spawned.first->second->IsInWorld())
                    destination = spawned.first->second->GetPosition();
            }
            player->TeleportTo(spawn->mapid, destination.GetPositionX(), destination.GetPositionY(),
                destination.GetPositionZ(), destination.GetOrientation());
            record.put("result", "teleport sent");
        }
        else if (action == "discover_taxi_node")
        {
            uint32 const node = step.get<uint32>("entry");
            Require(sTaxiNodesStore.LookupEntry(node) != nullptr, "Unknown taxi node");
            player->m_taxi.SetTaximaskNode(node);
        }
        else if (action == "quest_accept" || action == "quest_turn_in")
        {
            uint32 quest = step.get<uint32>("quest");
            Require(sObjectMgr->GetQuestTemplate(quest) != nullptr, "Unknown quest");

            Object* giver = GetQuestGiver(player, step);
            Require(giver != nullptr, "No giver of that entry is within reach of the player");

            if (action == "quest_turn_in")
            {
                WorldPacket request(CMSG_QUESTGIVER_REQUEST_REWARD, 16);
                request << giver->GetGUID() << quest;
                _actors.at(id).lastQuestWindow = 0;
                bool const openToCore = sScriptMgr->CanPacketReceive(player->GetSession(), request);
                record.put("request_handled_by_script", !openToCore);
                if (openToCore)
                    player->GetSession()->HandleQuestgiverRequestRewardOpcode(request);

                if (!openToCore)
                {
                    uint32 const window = _actors.at(id).lastQuestWindow;
                    record.put("window_after_claim", window == SMSG_QUESTGIVER_OFFER_REWARD
                        ? "SMSG_QUESTGIVER_OFFER_REWARD" : "not the reward window");
                    Require(window == SMSG_QUESTGIVER_OFFER_REWARD,
                        "Claiming the reward did not open the reward window");
                }

                WorldPacket choose(CMSG_QUESTGIVER_CHOOSE_REWARD, 16);
                choose << giver->GetGUID() << quest << step.get<uint32>("reward", 0);
                bool const chooseToCore = sScriptMgr->CanPacketReceive(player->GetSession(), choose);
                record.put("reward_handled_by_script", !chooseToCore);
                if (chooseToCore)
                    player->GetSession()->HandleQuestgiverChooseRewardOpcode(choose);
            }
            else
            {
                WorldPacket packet(CMSG_QUESTGIVER_ACCEPT_QUEST, 16);
                packet << giver->GetGUID() << quest << uint32(0);
                bool const openToCore = sScriptMgr->CanPacketReceive(player->GetSession(), packet);
                record.put("accept_handled_by_script", !openToCore);
                if (openToCore)
                    player->GetSession()->HandleQuestgiverAcceptQuestOpcode(packet);
            }

            record.put("result", "dispatched as the server's packet loop does");
        }
        else if (action == "quest_open")
        {
            uint32 quest = step.get<uint32>("quest");
            Require(sObjectMgr->GetQuestTemplate(quest) != nullptr, "Unknown quest");

            Creature* giver = GetGiver(player, step.get<uint32>("entry"));
            Require(giver != nullptr, "No giver of that entry is within reach of the player");

            WorldPacket packet(CMSG_QUESTGIVER_QUERY_QUEST, 16);
            packet << giver->GetGUID() << quest << uint8(0);
            bool const openToCore = sScriptMgr->CanPacketReceive(player->GetSession(), packet);
            record.put("query_handled_by_script", !openToCore);
            Require(!openToCore, "A click on a listed name reached the core instead of the giver's script");
        }
        else if (action == "quest_click")
        {
            uint32 quest = step.get<uint32>("quest");
            Require(sObjectMgr->GetQuestTemplate(quest) != nullptr, "Unknown quest");

            Creature* giver = GetGiver(player, step.get<uint32>("entry"));
            Require(giver != nullptr, "No giver of that entry is within reach of the player");

            WorldPacket packet(CMSG_QUESTGIVER_COMPLETE_QUEST, 16);
            packet << giver->GetGUID() << quest;
            _actors.at(id).lastQuestWindow = 0;
            bool const clickToCore = sScriptMgr->CanPacketReceive(player->GetSession(), packet);
            record.put("click_handled_by_script", !clickToCore);
            Require(!clickToCore, "A click on a carried name reached the core instead of the giver's script");

            uint32 const window = _actors.at(id).lastQuestWindow;
            record.put("window_after_click", window == SMSG_QUESTGIVER_OFFER_REWARD ? "SMSG_QUESTGIVER_OFFER_REWARD"
                : window == SMSG_QUESTGIVER_REQUEST_ITEMS ? "SMSG_QUESTGIVER_REQUEST_ITEMS" : "no window");
            Require(window == SMSG_QUESTGIVER_OFFER_REWARD || window == SMSG_QUESTGIVER_REQUEST_ITEMS,
                "A click on a carried name was answered with no quest window");
        }
        else if (action == "quest_complete")
        {
            uint32 quest = step.get<uint32>("quest");
            Require(sObjectMgr->GetQuestTemplate(quest) != nullptr, "Unknown quest");
            player->CompleteQuest(quest);
            record.put("result", "quest marked complete as a fixture");
        }
        else if (action == "quest_abandon")
        {
            uint16 const slot = step.get<uint16>("slot", player->FindQuestSlot(step.get<uint32>("quest")));
            Require(slot < MAX_QUEST_LOG_SIZE, "The quest is not in the quest log");
            WorldPacket packet(CMSG_QUESTLOG_REMOVE_QUEST, 1);
            packet << uint8(slot);
            WorldPackets::Quest::QuestLogRemoveQuest request(std::move(packet));
            request.Read();
            player->GetSession()->HandleQuestLogRemoveQuest(request);
            record.put("slot", slot);
        }
        else
            throw std::runtime_error("Unknown action: " + action);
    }

    static AscensionCoATalentState::HasSpell SpellbookOf(Player const* player)
    {
        return [player](uint32 spellId) { return player->HasSpell(spellId); };
    }

    static std::vector<AscensionCoATalentState::KnownEntry> KnownEntriesWithRank(Player const* player, uint32 entryId,
        uint32 rank)
    {
        std::vector<AscensionCoATalentState::KnownEntry> known = GetAscensionKnownTalentEntries(player);
        std::erase_if(known, [entryId](AscensionCoATalentState::KnownEntry const& item)
        {
            return item.EntryId == entryId;
        });
        if (rank)
            known.push_back({ entryId, rank });
        return known;
    }

    static WorldPacket KnownEntriesUpload(std::vector<AscensionCoATalentState::KnownEntry> const& known)
    {
        std::vector<uint8> const body = AscensionCoATalentState::KnownEntriesPayload(known);
        WorldPacket upload(KnownEntriesUploadOpcode, body.size());
        upload.append(body.data(), body.size());
        return upload;
    }

    static bool ReceiveEarly(Player* player, WorldPacket const& packet)
    {
        WorldSession* session = player->GetSession();
        return std::async(std::launch::async, [session, &packet]
        {
            return !sScriptMgr->CanPacketReceiveEarly(session, packet);
        }).get();
    }

    static char const* DeliverToSession(Player* player, WorldPacket& packet)
    {
        if (packet.GetOpcode() >= NUM_OPCODE_HANDLERS)
            return nullptr;

        ClientOpcodeHandler const* handler = opcodeTable[static_cast<OpcodeClient>(packet.GetOpcode())];
        if (!handler || handler->Status != STATUS_LOGGEDIN || !player->IsInWorld())
            return nullptr;

        packet.rpos(0);
        handler->Call(player->GetSession(), packet);
        return handler->Name;
    }

    void Advance()
    {
        ++_nextStep;
        ++_completed;
        _stepStarted = false;
        _untilAuraAttempts = 0;
        _swingWaitStarted = false;
        _swingStartCount = 0;
        _talentRequestSent = false;
        _characterQueueMarked = false;
        _characterQueueReached = false;
        _relogging = false;
        _relogSave.reset();
    }

    std::vector<FishingPoolSpawn> _fishingPools;
    bool _relogging = false;
    std::optional<TransactionCallback> _relogSave;
    bool _targetsCreated = false;
    bool _stepStarted = false;
    bool _stepWaiting = false;
    uint64 _stepWindow = 0;
    uint32 _untilAuraAttempts = 0;
    bool _swingWaitStarted = false;
    uint32 _swingStartCount = 0;
    std::unordered_map<ObjectGuid, int32> _blockRatingFixtures;
    bool _talentRequestSent = false;
    uint32 _talentResultsBefore = 0;
    bool _characterQueueMarked = false;
    bool _characterQueueReached = false;
    bool _measured = false;
    uint8 _castCount = 0;
    uint32 _schema = 1;
    uint32 _timeout = 90000;
    uint32 _assertions = 0;
    uint32 _completed = 0;
    uint32 _ticks = 0;
    uint32 _maxStepMs = 0;
    uint32 _phase;
    uint64 _setupRealMs = 0;
    std::string _runId;
    std::string _resultPath;
    CoAGameplay::NameAllocator* _names;
    std::map<char, std::string> _legacyNames;
    Clock::time_point _admitted;
    std::optional<TimePoint> _admittedGame;
    std::optional<TimePoint> _readyAt;
    TimePoint _stepTime;
    Tree _scenario;
    Tree _steps;
    Tree::const_iterator _nextStep;
    Tree _report;
    Tree _records;
    std::map<std::string, Actor> _actors;
    std::map<std::string, Target> _targets;
    std::map<std::string, double> _snapshots;
    std::map<std::pair<std::string, uint32>, uint32> _creatureCastResults;
    std::optional<Target> _encounterBoss;
    QueryCallbackProcessor _queries;
    std::optional<CreatureScaling::TestOverride> _creatureScaling;
    std::optional<DungeonTuning::TestOverride> _dungeonDifficulty;
    std::optional<DungeonSpellDamage::TestOverride> _dungeonSpellDamage;
    std::optional<PtrCharacterCopy::TestOverride> _ptrCharacterCopy;
    std::optional<AscensionVanityOwnership::TestOverride> _vanityOwnership;
    std::optional<TwoSideConfig> _twoSide;
    std::optional<ClassModelConfig> _classModel;
    std::optional<CreatureLootRows> _creatureLootRows;
    std::optional<ChatLogConfig> _chatLog;
    std::optional<AscensionPingConfig::TestOverride> _pingConfig;
    std::optional<BattlegroundKillXpConfig> _battlegroundKillXp;
    std::optional<HighRiskMaterialsGuaranteedConfig> _highRiskMaterialsGuaranteed;
    std::optional<ToggleXpDisabledConfig> _toggleXpDisabled;
    std::optional<FishingEventsConfig> _fishingEvents;
    std::optional<BattlegroundRankCatchUpConfig> _battlegroundRankCatchUp;
    std::optional<BattlegroundClassTuningLiftConfig> _battlegroundClassTuningLift;
    std::optional<ClassTuningOverridesConfig> _classTuningOverrides;
    std::optional<BattlegroundStatTermParityConfig> _battlegroundStatTermParity;
    std::optional<QuestLogSizeConfig> _questLogSize;
    std::optional<MaxPlayerLevelConfig> _maxPlayerLevel;
    std::optional<LfgMailItemOnFullInventoryConfig> _lfgMailItemOnFullInventory;
    std::optional<EconomyLogConfig> _economyLog;
    std::optional<EconomyLogKeepDays> _economyLogKeepDays;
    GameEventStates _gameEvents;
    std::optional<ArenaSeasonOverride> _arenaSeason;
    ConsoleRestores _consoleRestores;
    std::optional<PlacementAuditTotals> _placementAudit;
};

enum class TeardownStage
{
    Idle,
    Settling,
    Clearing
};

struct QueuedCase
{
    uint32 sequence = 0;
    bool stop = false;
    bool exclusive = false;
    bool realPace = false;
    std::optional<uint32> hour;
    std::string runId;
    std::string scenarioFile;
    std::string resultFile;
};

struct Lane
{
    uint32 index = 0;
    uint32 phase = 0;
    uint32 sequence = 0;
    bool exclusive = false;
    bool realPace = false;
    TeardownStage stage = TeardownStage::Idle;
    Clock::time_point teardownStarted;
    Clock::time_point lastDeletion;
    std::unique_ptr<GameplayCase> gameplayCase;
    CaseOutcome outcome;
    std::vector<uint32> deletedAccounts;

    bool Idle() const
    {
        return !gameplayCase && stage == TeardownStage::Idle;
    }
};

class CoAGameplayTest final : public WorldScript
{
public:
    CoAGameplayTest() : WorldScript("CoAGameplayTest", { WORLDHOOK_ON_STARTUP,
        WORLDHOOK_ON_UPDATE, WORLDHOOK_ON_SHUTDOWN }) { }

    void OnStartup() override
    {
        if (!sConfigMgr->GetOption<bool>("CoAGameplayTest.Enable", false))
            return;

        _enabled = true;
        StartupMaxPlayerLevel();
        _started = Clock::now();
        ProcCounter::Begin();
        AuraApplyCounter::Begin();
        SummonCounter::Begin();
        _caseDirectory = sConfigMgr->GetOption<std::string>("CoAGameplayTest.CaseDirectory", "", false);
        if (_caseDirectory.empty())
            StartSingle();
        else
            StartQueue();
    }

    void OnUpdate(uint32 diff) override
    {
        if (!_enabled || _finished)
            return;

        if (_caseDirectory.empty())
            UpdateSingle(diff);
        else
            UpdateQueue(diff);
    }

    void OnShutdown() override
    {
        if (!_enabled)
            return;

        if (_caseDirectory.empty())
        {
            if (!_finished)
                Finish(false, InterruptedMessage);
            return;
        }

        bool interrupted = false;
        for (Lane& lane : _lanes)
        {
            if (lane.gameplayCase)
                AbandonCase(lane);
            else if (lane.stage != TeardownStage::Idle && !_aborted)
                FailOutcome(lane, "Server shut down before the case teardown completed");
            else
                continue;
            interrupted = true;
        }
        if (interrupted)
            World::StopNow(ERROR_EXIT_CODE);
    }

private:
    static constexpr char const* InterruptedMessage = "Server shut down before the scenario completed";

    void CheckIsolation()
    {
        std::string worldId = sConfigMgr->GetOption<std::string>("CoAGameplayTest.WorldDatabaseId", _runId);
        Require(IsRunId(worldId), "WorldDatabaseId must be twelve lowercase hexadecimal characters");
        for (auto const& [key, suffix] : std::map<std::string, std::string>{
            { "LoginDatabaseInfo", "auth" }, { "CharacterDatabaseInfo", "characters" },
            { "WorldDatabaseInfo", "world" } })
        {
            std::string connection = sConfigMgr->GetOption<std::string>(key, "");
            auto first = connection.find(';');
            auto last = connection.rfind(';');
            Require(first != std::string::npos && last != first, "Invalid database connection");
            std::string host = connection.substr(0, first);
            Require(host == "127.0.0.1" || host == "localhost" || host == "::1", "Test DB must be local");
            std::string databaseId = suffix == "world" ? worldId : _runId;
            Require(connection.substr(last + 1) == "coa_test_" + databaseId + "_" + suffix,
                "Harness requires its own named test databases");
        }
        Require(sConfigMgr->GetOption<std::string>("BindIP", "") == "127.0.0.1", "BindIP must be loopback");
        Require(sConfigMgr->GetOption<uint32>("MapUpdate.Threads", 1) == 0, "Map workers must be disabled");
    }

    void ReadRunId()
    {
        _runId = sConfigMgr->GetOption<std::string>("CoAGameplayTest.RunId", "");
        Require(IsRunId(_runId), "RunId must be twelve lowercase hexadecimal characters");
        CheckIsolation();
    }

    void ReadStartFile()
    {
        _startFile = sConfigMgr->GetOption<std::string>("CoAGameplayTest.StartFile", "");
        Require(_startFile.empty() || !std::filesystem::exists(_startFile), "Start file already exists");
    }

    static std::string ConfiguredClock()
    {
        return sConfigMgr->GetOption<std::string>("CoAGameplayTest.Clock", RealClock, false);
    }

    static uint32 ConfiguredLanes()
    {
        return sConfigMgr->GetOption<uint32>("CoAGameplayTest.Lanes", 1, false);
    }

    static Milliseconds ConfiguredStep(std::string const& name, Milliseconds fallback)
    {
        uint32 const value = sConfigMgr->GetOption<uint32>("CoAGameplayTest." + name, uint32(fallback.count()), false);
        Require(value >= CoAGameplay::MinimumStep.count() && value <= CoAGameplay::MaximumStep.count(),
            name + " must be between 1 and 2000 ms");
        return Milliseconds(value);
    }

    void ReadClock()
    {
        _clock = ConfiguredClock();
        Require(_clock == RealClock || _clock == SimulatedClock, "Clock must be real or simulated");
        uint32 const lanes = ConfiguredLanes();
        Require(lanes >= 1 && lanes <= CoAGameplay::MaxLanes, "Lanes must be between 1 and 15");
        Require(lanes == 1 || _clock == SimulatedClock, "Several lanes need the simulated clock");
        _policy.step = ConfiguredStep("StepMs", _policy.step);
        _freezeUnseenWorld = sConfigMgr->GetOption<bool>("CoAGameplayTest.FreezeUnseenWorld", true, false);
        _policy.activeWaitCap = ConfiguredStep("ActiveWaitCapMs", _policy.activeWaitCap);
        _policy.pollCap = ConfiguredStep("PollCapMs", _policy.pollCap);
        _lanes = std::vector<Lane>(lanes);
        for (uint32 index = 0; index < lanes; ++index)
        {
            _lanes[index].index = index;
            _lanes[index].phase = CoAGameplay::LanePhase(index);
        }
        _simulated = _clock == SimulatedClock;
        if (!_simulated)
            return;
        _startHour = sConfigMgr->GetOption<uint32>("CoAGameplayTest.StartHour", DefaultStartHour, false);
        Require(_startHour < HoursPerDay, "StartHour must be between 0 and 23");
        SystemTimePoint const start = NextRealmLocalHour(std::chrono::system_clock::now(), _startHour);
        GameTime::EnableSimulation();
        GameTime::SetSimulatedSystemAnchor(start);
        LOG_INFO("coa.gameplay_test", "Simulated realm-local time starts at {}",
            RealmLocalText(std::chrono::floor<Seconds>(start.time_since_epoch())));
    }

    static std::string CharacterDatabaseIsolation()
    {
        QueryResult const result = CharacterDatabase.Query("SELECT @@SESSION.transaction_isolation");
        Require(result != nullptr, "Could not read the character database transaction isolation");
        return result->Fetch()[0].Get<std::string>();
    }

    void WriteReady()
    {
        Tree ready;
        ready.put("run_id", _runId);
        ready.put("status", "ready");
        ready.put("waiting_for_start", !_startFile.empty());
        if (!_caseDirectory.empty())
        {
            ready.put("mode", "queue");
            ready.put("clock", _clock);
            ready.put("lanes", uint32(_lanes.size()));
            if (_simulated)
                ready.put("start_hour", _startHour);
            ready.put("character_db_workers",
                sConfigMgr->GetOption<uint32>("CharacterDatabase.WorkerThreads", 1, false));
            ready.put("character_db_isolation", CharacterDatabaseIsolation());
        }
        WriteResult(sConfigMgr->GetOption<std::string>("CoAGameplayTest.ReadyFile", ""), ready);
    }

    bool Released()
    {
        Require(Elapsed(_started) < RunnerPatienceMs, "Runner did not release the startup barrier");
        std::ifstream startStream(_startFile);
        if (!startStream.is_open())
            return false;
        Tree start;
        boost::property_tree::read_json(startStream, start);
        Require(start.get<std::string>("run_id") == _runId, "Start file belongs to another run");
        _startFile.clear();
        _started = Clock::now();
        return true;
    }

    void StartSingle()
    {
        std::string resultPath;
        try
        {
            ReadRunId();
            Require(ConfiguredClock() == RealClock && ConfiguredLanes() == 1,
                "A single scenario runs on the real clock in one lane");
            resultPath = sConfigMgr->GetOption<std::string>("CoAGameplayTest.ResultFile", "");
            Require(!std::filesystem::exists(resultPath), "Result file already exists");
            ReadStartFile();
            _case = std::make_unique<GameplayCase>(_runId, resultPath);
            _case->Load(sConfigMgr->GetOption<std::string>("CoAGameplayTest.ScenarioFile", ""));
            WriteReady();
            LOG_INFO("coa.gameplay_test", "Gameplay harness ready: {}", _runId);
        }
        catch (std::exception const& error)
        {
            if (!_case)
                _case = std::make_unique<GameplayCase>(_runId, resultPath);
            Finish(false, error.what());
        }
    }

    void UpdateSingle(uint32 diff)
    {
        try
        {
            if (!_startFile.empty())
            {
                if (!Released())
                    return;
                _case->RestartClock();
            }
            if (_case->Tick(diff))
                Finish(true, "All assertions passed");
        }
        catch (std::exception const& error)
        {
            Finish(false, error.what());
        }
    }

    void Finish(bool passed, std::string const& message)
    {
        if (_finished)
            return;
        _finished = true;
        _case->Conclude(passed, message);
        _case->Dismiss(false);
        passed = _case->Write() && passed;
        LOG_INFO("coa.gameplay_test", "Gameplay test {}: {}", passed ? "passed" : "failed", message);
        World::StopNow(passed ? SHUTDOWN_EXIT_CODE : ERROR_EXIT_CODE);
    }

    void StartQueue()
    {
        try
        {
            ReadRunId();
            Require(sConfigMgr->GetOption<std::string>("CoAGameplayTest.ScenarioFile", "").empty()
                && sConfigMgr->GetOption<std::string>("CoAGameplayTest.ResultFile", "").empty(),
                "Queue mode takes scenario and result files from its cases");
            Require(sConfigMgr->GetOption<uint32>("LoginDatabase.WorkerThreads", 1) == 1,
                "Queue mode needs one asynchronous login database worker");
            Require(!sConfigMgr->GetOption<bool>("Cluster.Enabled", false),
                "Queue mode needs cluster mode disabled to disband fixture groups");
            Require(std::filesystem::is_directory(_caseDirectory), "Case directory does not exist");
            ReadStartFile();
            ReadClock();
            WriteReady();
            _idleSince = Clock::now();
            LOG_INFO("coa.gameplay_test", "Gameplay queue ready: {} ({} clock, {} lanes)", _runId, _clock,
                _lanes.size());
        }
        catch (std::exception const& error)
        {
            Abort(error.what());
        }
    }

    void UpdateQueue(uint32 diff)
    {
        try
        {
            if (!_startFile.empty())
            {
                if (!Released())
                    return;
                _idleSince = Clock::now();
            }
            for (Lane& lane : _lanes)
            {
                UpdateLane(lane, diff);
                if (_finished)
                    return;
            }
            Admit();
            if (_finished)
                return;
            if (!AllLanesIdle())
                _idleSince = Clock::now();
            RequestWorldStep();
        }
        catch (std::exception const& error)
        {
            Abort(error.what());
        }
    }

    void Abort(std::string const& message)
    {
        _finished = true;
        _aborted = true;
        LOG_ERROR("coa.gameplay_test", "Gameplay queue stopped: {}", message);
        World::StopNow(ERROR_EXIT_CODE);
    }

    bool AllLanesIdle() const
    {
        return std::ranges::all_of(_lanes, [](Lane const& lane) { return lane.Idle(); });
    }

    Lane* FreeLane(bool exclusive)
    {
        if (std::ranges::any_of(_lanes, [](Lane const& lane) { return lane.exclusive && !lane.Idle(); }))
            return nullptr;
        if (exclusive && !AllLanesIdle())
            return nullptr;
        auto const free = std::ranges::find_if(_lanes, [](Lane const& lane) { return lane.Idle(); });
        return free == _lanes.end() ? nullptr : &*free;
    }

    void Admit()
    {
        while (_next || ReadNextCase())
        {
            if (_next->stop)
            {
                if (AllLanesIdle())
                    Stop(_next->sequence);
                return;
            }
            Lane* lane = FreeLane(_next->exclusive);
            if (!lane || !ReachHour(_next->hour))
                return;
            QueuedCase const next = std::move(*_next);
            _next.reset();
            StartCase(*lane, next);
            if (_finished)
                return;
        }
    }

    bool ReachHour(std::optional<uint32> hour)
    {
        if (!_simulated)
            return true;
        Seconds const gameTime = GameTime::GetGameTime();
        if (hour)
            _awayFromStartHour = true;
        else if (!_awayFromStartHour || uint32(RealmLocalTime(gameTime).tm_hour) == _startHour)
        {
            _awayFromStartHour = false;
            return true;
        }
        uint32 const target = hour.value_or(_startHour);
        if (InFirstMinuteOfHour(gameTime, target))
            return true;
        if (!AllLanesIdle())
            return false;
        SystemTimePoint const now = GameTime::GetSystemTime();
        GameTime::AdvanceSimulation(std::chrono::ceil<Milliseconds>(NextRealmLocalHour(now, target) - now));
        return false;
    }

    void Stop(uint32 sequence)
    {
        _finished = true;
        LOG_INFO("coa.gameplay_test", "Gameplay queue stopped after {} cases", sequence);
        World::StopNow(SHUTDOWN_EXIT_CODE);
    }

    bool ReadNextCase()
    {
        std::filesystem::path const path = std::filesystem::path(_caseDirectory) /
            Acore::StringFormat("case-{:06}.json", _sequence);
        if (!std::filesystem::exists(path))
        {
            if (AllLanesIdle())
                Require(Elapsed(_idleSince) < RunnerPatienceMs, "Runner did not provide the next case");
            return false;
        }

        Tree record;
        boost::property_tree::read_json(path.string(), record);
        Require(record.get<uint32>("schema") == 1, "Unsupported case schema");
        Require(record.get<std::string>("batch_id") == _runId, "Case belongs to another batch");
        Require(record.get<uint32>("sequence") == _sequence, "Case is out of sequence");
        QueuedCase next;
        next.sequence = _sequence;
        if (record.count("stop"))
        {
            Require(record.get<bool>("stop") && !record.count("run_id") && !record.count("scenario_file")
                && !record.count("result_file") && !record.count("exclusive") && !record.count("pace")
                && !record.count("hour"), "Malformed stop case");
            next.stop = true;
        }
        else
        {
            next.runId = record.get<std::string>("run_id");
            Require(IsRunId(next.runId) && next.runId != _runId && _runIds.insert(next.runId).second,
                "Case run id must be twelve lowercase hexadecimal characters not used before");
            next.scenarioFile = record.get<std::string>("scenario_file");
            next.resultFile = record.get<std::string>("result_file");
            Require(!next.scenarioFile.empty(), "Case needs a scenario file");
            Require(!next.resultFile.empty() && !std::filesystem::exists(next.resultFile),
                "Case result file must be new");
            if (record.count("exclusive"))
            {
                auto const exclusive = record.get_optional<bool>("exclusive");
                Require(exclusive.is_initialized(), "Case exclusive must be a boolean");
                next.exclusive = *exclusive;
            }
            if (auto pace = record.get_optional<std::string>("pace"))
            {
                Require(*pace == RealClock, "Case pace must be real");
                next.realPace = true;
            }
            if (record.count("hour"))
            {
                auto const hour = record.get_optional<uint32>("hour");
                Require(hour && *hour < HoursPerDay, "Case hour must be an integer from 0 to 23");
                next.hour = *hour;
                next.exclusive = true;
            }
        }
        _next = std::move(next);
        ++_sequence;
        return true;
    }

    void StartCase(Lane& lane, QueuedCase const& next)
    {
        lane.sequence = next.sequence;
        lane.exclusive = next.exclusive;
        lane.realPace = next.realPace;
        lane.outcome = CaseOutcome{};
        lane.gameplayCase = std::make_unique<GameplayCase>(next.runId, next.resultFile, lane.phase,
            _lanes.size() > 1 ? &_names : nullptr);
        lane.gameplayCase->PlaceInBatch(_runId, next.sequence, _clock, lane.index);
        LOG_INFO("coa.gameplay_test", "Gameplay case {} started in lane {}: {}", next.sequence, lane.index,
            next.runId);
        std::string failure;
        try
        {
            lane.gameplayCase->Load(next.scenarioFile, _simulated && !next.realPace);
            if (next.hour)
                RequireRealmLocalHour(*next.hour);
            return;
        }
        catch (std::exception const& error)
        {
            failure = error.what();
        }
        EndCase(lane, false, failure);
    }

    void UpdateLane(Lane& lane, uint32 diff)
    {
        if (lane.gameplayCase)
        {
            RunCase(lane, diff);
            return;
        }
        if (lane.stage == TeardownStage::Idle)
            return;
        try
        {
            Settle(lane);
        }
        catch (std::exception const& error)
        {
            FailTeardown(lane, error.what());
        }
    }

    void RunCase(Lane& lane, uint32 diff)
    {
        bool completed = false;
        try
        {
            completed = lane.gameplayCase->Tick(diff);
        }
        catch (std::exception const& error)
        {
            EndCase(lane, false, error.what());
            return;
        }
        if (completed)
            EndCase(lane, true, "All assertions passed");
    }

    void EndCase(Lane& lane, bool passed, std::string const& message)
    {
        try
        {
            CompleteCase(lane, passed, message);
        }
        catch (std::exception const& error)
        {
            FailTeardown(lane, error.what());
        }
    }

    void CompleteCase(Lane& lane, bool passed, std::string const& message)
    {
        lane.gameplayCase->Conclude(passed, message);
        LOG_INFO("coa.gameplay_test", "Gameplay case {} {} in lane {}: {}", lane.sequence,
            passed ? "passed" : "failed", lane.index, message);
        lane.outcome = lane.gameplayCase->Outcome();
        lane.deletedAccounts.clear();
        lane.teardownStarted = Clock::now();
        lane.stage = TeardownStage::Settling;
        bool ungrouped = false;
        try
        {
            ungrouped = lane.gameplayCase->Dismiss(true);
        }
        catch (std::exception const&)
        {
            StrandCaseWithoutSecondLogout(lane);
            throw;
        }
        lane.gameplayCase.reset();
        Require(ungrouped, "A fixture group survived teardown");
        if (!lane.outcome.accounts.namesReusable)
        {
            ReleaseLane(lane);
            return;
        }
        DeleteAccounts(lane);
        lane.lastDeletion = Clock::now();
        lane.stage = TeardownStage::Clearing;
    }

    void AbandonCase(Lane& lane)
    {
        try
        {
            if (!_aborted)
            {
                lane.gameplayCase->Conclude(false, InterruptedMessage);
                lane.gameplayCase->Write();
            }
            lane.gameplayCase->Dismiss(false);
            lane.gameplayCase.reset();
        }
        catch (std::exception const& error)
        {
            LOG_ERROR("coa.gameplay_test", "Could not abandon gameplay case {}: {}", lane.sequence, error.what());
            StrandCaseWithoutSecondLogout(lane);
        }
    }

    static void StrandCaseWithoutSecondLogout(Lane& lane)
    {
        static_cast<void>(lane.gameplayCase.release());
    }

    void FailOutcome(Lane& lane, std::string const& failure)
    {
        lane.stage = TeardownStage::Idle;
        std::string const message = lane.outcome.report.get<std::string>("status", "") == "passed" ? failure
            : lane.outcome.report.get<std::string>("message", "") + "; " + failure;
        lane.outcome.report.put("status", "failed");
        lane.outcome.report.put("message", message);
        WriteCaseResult(lane.outcome.resultPath, lane.outcome.report);
        LOG_ERROR("coa.gameplay_test", "Gameplay case {} ({}) failed: {}", lane.sequence,
            lane.outcome.report.get<std::string>("run_id", ""), message);
    }

    void FailTeardown(Lane& lane, std::string const& reason)
    {
        FailOutcome(lane, "Teardown failed: " + reason);
        Abort("Teardown of case " + std::to_string(lane.sequence) + " failed: " + reason);
    }

    static void Settle(Lane& lane)
    {
        Require(Elapsed(lane.teardownStarted) < RunnerPatienceMs, "Case teardown did not finish");
        if (Elapsed(lane.lastDeletion) < TeardownRecheckMs)
            return;
        if (TeardownComplete(lane))
        {
            ReleaseLane(lane);
            return;
        }
        DeleteAccounts(lane);
        lane.lastDeletion = Clock::now();
    }

    static void ReleaseLane(Lane& lane)
    {
        lane.stage = TeardownStage::Idle;
        Require(WriteCaseResult(lane.outcome.resultPath, lane.outcome.report),
            "Could not write the result of case " + std::to_string(lane.sequence));
    }

    static void DeleteAccounts(Lane& lane)
    {
        for (std::string const& account : lane.outcome.accounts.accounts)
            if (uint32 const id = AccountMgr::GetId(account);
                id && std::ranges::find(lane.deletedAccounts, id) == lane.deletedAccounts.end())
            {
                Require(AccountMgr::DeleteAccount(id) == AOR_OK, "Could not delete case account " + account);
                lane.deletedAccounts.push_back(id);
            }
        for (std::string name : lane.outcome.accounts.characters)
        {
            CharacterDatabase.EscapeString(name);
            if (QueryResult result = CharacterDatabase.Query("SELECT guid FROM characters WHERE name = '{}'", name))
                Player::DeleteFromDB(result->Fetch()[0].Get<uint32>(), 0, false, true);
        }
    }

    static bool TeardownComplete(Lane const& lane)
    {
        for (std::string const& account : lane.outcome.accounts.accounts)
            if (AccountMgr::GetId(account))
                return false;
        for (uint32 const id : lane.deletedAccounts)
        {
            std::string name;
            if (AccountMgr::GetName(id, name) || AccountMgr::GetCharactersCount(id))
                return false;
        }
        for (std::string const& name : lane.outcome.accounts.characters)
        {
            if (sCharacterCache->GetCharacterGuidByName(name))
                return false;
            CharacterDatabasePreparedStatement* statement = CharacterDatabase.GetPreparedStatement(CHAR_SEL_CHECK_NAME);
            statement->SetData(0, name);
            if (CharacterDatabase.Query(statement))
                return false;
        }
        return true;
    }

    void RequestWorldStep() const
    {
        if (!_simulated)
            return;
        std::vector<StepRequest> requests;
        uint32 phases = 0;
        if (_freezeUnseenWorld)
        {
            phases = CoAGameplay::LanePhases(uint32(_lanes.size()));
            for (Lane const& lane : _lanes)
                if (lane.gameplayCase)
                    phases |= lane.gameplayCase->VisiblePhases();
        }
        Map::SetSimulatedUpdatePhases(phases);
        for (Lane const& lane : _lanes)
        {
            if (!lane.gameplayCase)
                continue;
            if (lane.realPace)
                return;
            requests.push_back(lane.gameplayCase->StepNeed());
        }
        if (std::optional<Milliseconds> const step = CoAGameplay::ChooseStep(requests, _policy))
            GameTime::RequestStep(*step);
    }

    bool _enabled = false;
    bool _finished = false;
    bool _aborted = false;
    bool _simulated = false;
    bool _awayFromStartHour = false;
    bool _freezeUnseenWorld = true;
    uint32 _sequence = 0;
    uint32 _startHour = DefaultStartHour;
    std::string _runId;
    std::string _startFile;
    std::string _caseDirectory;
    std::string _clock = RealClock;
    Clock::time_point _started;
    Clock::time_point _idleSince;
    CoAGameplay::ClockPolicy _policy;
    CoAGameplay::NameAllocator _names;
    std::unique_ptr<GameplayCase> _case;
    std::vector<Lane> _lanes;
    std::optional<QueuedCase> _next;
    std::unordered_set<std::string> _runIds;
};

class CoAGameplayTestProcCounter final : public AllSpellScript
{
public:
    CoAGameplayTestProcCounter() : AllSpellScript("CoAGameplayTestProcCounter", { ALLSPELLHOOK_ON_CAST }) { }

    void OnSpellCast(Spell* spell, Unit* caster, SpellInfo const* info, bool) override
    {
        if (!caster || !spell)
            return;
        if (info)
        {
            ProcCounter::RecordCast(caster, info->Id, spell->IsTriggered());
            TimelineRecorder::Record(caster, { 0, CoAGameplay::TimelineEventKind::Cast, caster->GetGUID(),
                spell->m_targets.GetUnitTargetGUID(), CreatureEntry(caster), info->Id, 0 });
        }
        if (SpellInfo const* triggeredBy = spell->GetTriggeredByAuraSpellInfo())
            ProcCounter::Record(caster, triggeredBy->Id);
    }
};

class CoAGameplayTestTimelineUnits final : public UnitScript
{
public:
    CoAGameplayTestTimelineUnits() : UnitScript("CoAGameplayTestTimelineUnits", true, { UNITHOOK_ON_AURA_APPLY,
        UNITHOOK_ON_AURA_REMOVE, UNITHOOK_ON_AURA_STACK_AMOUNT_CHANGE, UNITHOOK_ON_UNIT_DEATH,
        UNITHOOK_ON_UNIT_ENTER_COMBAT, UNITHOOK_ON_UNIT_ENTER_EVADE_MODE }) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (!unit || !aura)
            return;
        AuraApplyCounter::Record(unit->GetGUID(), aura->GetId());
        if (!TimelineRecorder::Active())
            return;
        TimelineRecorder::Record(unit, { 0, CoAGameplay::TimelineEventKind::AuraApplied, aura->GetCasterGUID(),
            unit->GetGUID(), CreatureEntry(aura->GetCaster()), aura->GetId(), aura->GetStackAmount() });
    }

    void OnAuraRemove(Unit* unit, AuraApplication* application, AuraRemoveMode mode) override
    {
        if (unit && application)
            SpellModMutants::Release(unit, application->GetBase());
        if (!TimelineRecorder::Active() || !unit || !application)
            return;
        Aura const* aura = application->GetBase();
        TimelineRecorder::Record(unit, { 0, CoAGameplay::TimelineEventKind::AuraRemoved, aura->GetCasterGUID(),
            unit->GetGUID(), CreatureEntry(aura->GetCaster()), aura->GetId(), uint32(mode) });
    }

    void OnAuraStackAmountChange(Unit* unit, Aura* aura, uint8 oldStackAmount) override
    {
        if (!TimelineRecorder::Active() || !unit || !aura)
            return;
        TimelineRecorder::Record(unit, { 0, CoAGameplay::TimelineEventKind::AuraStack, aura->GetCasterGUID(),
            unit->GetGUID(), CreatureEntry(aura->GetCaster()), aura->GetId(), aura->GetStackAmount(),
            oldStackAmount });
    }

    void OnUnitDeath(Unit* unit, Unit*) override
    {
        if (unit)
            TimelineRecorder::Record(unit, { 0, CoAGameplay::TimelineEventKind::Death, unit->GetGUID(),
                unit->GetGUID(), CreatureEntry(unit), 0, 0 });
    }

    void OnUnitEnterCombat(Unit* unit, Unit* victim) override
    {
        if (!unit)
            return;
        TimelineRecorder::Record(unit, { 0, CoAGameplay::TimelineEventKind::EnterCombat, unit->GetGUID(),
            victim ? victim->GetGUID() : ObjectGuid::Empty, CreatureEntry(unit), 0, 0 });
        TimelineRecorder::Engage(unit);
    }

    void OnUnitEnterEvadeMode(Unit* unit, uint8 reason) override
    {
        if (unit)
            TimelineRecorder::Record(unit, { 0, CoAGameplay::TimelineEventKind::Evade, unit->GetGUID(),
                ObjectGuid::Empty, CreatureEntry(unit), 0, reason });
    }
};

class CoAGameplayTestTimelineSpawns final : public AllCreatureScript
{
public:
    CoAGameplayTestTimelineSpawns() : AllCreatureScript("CoAGameplayTestTimelineSpawns") { }

    void OnCreatureAddWorld(Creature* creature) override
    {
        SummonCounter::Record(creature);
        UnownedFixtureSummons::Record(creature);
        if (creature)
            TimelineRecorder::Record(creature, { 0, CoAGameplay::TimelineEventKind::Spawn, creature->GetGUID(),
                ObjectGuid::Empty, creature->GetEntry(), 0, 0 });
    }
};

class CoAGameplayTestTimelineBossStates final : public GlobalScript
{
public:
    CoAGameplayTestTimelineBossStates() : GlobalScript("CoAGameplayTestTimelineBossStates",
        { GLOBALHOOK_ON_BEFORE_SET_BOSS_STATE }) { }

    void OnBeforeSetBossState(uint32, EncounterState newState, EncounterState oldState, Map* instance) override
    {
        if (newState != oldState)
            TimelineRecorder::Record(instance, { 0, CoAGameplay::TimelineEventKind::BossState, ObjectGuid::Empty,
                ObjectGuid::Empty, 0, 0, uint32(newState) });
    }
};
}

void CoAFishingEvents::TrackPoolForGameplayTest(GameObject const& pool)
{
    if (CapturedFishingPools)
        CapturedFishingPools->emplace_back(pool.GetMapId(), pool.GetInstanceId(), pool.GetGUID());
}

void AddCoAGameplayTestScripts()
{
    new CoAGameplayTest();
    new CoAGameplayTestRegeneration();
    new CoAGameplayTestProcCounter();
    new CoAGameplayTestTimelineUnits();
    new CoAGameplayTestTimelineSpawns();
    new CoAGameplayTestTimelineBossStates();
}
