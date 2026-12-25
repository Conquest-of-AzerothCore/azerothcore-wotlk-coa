/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionWisdomball.h"

#include "Chat.h"
#include "Creature.h"
#include "DBCStores.h"
#include "DatabaseEnv.h"
#include "GossipDef.h"
#include "Log.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "ObjectGuid.h"
#include "ObjectMgr.h"
#include "PassiveAI.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptedGossip.h"
#include "ScriptMgr.h"
#include "Timer.h"
#include <algorithm>
#include <iterator>
#include <list>
#include <mutex>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace
{
constexpr uint32 SenderMore = 79027;

constexpr uint32 GreetingTextId = 790250;

constexpr uint8 QuestIconAvailable = 2;
constexpr uint8 QuestIconActive = 4;

constexpr uint32 PageSize = 30;

constexpr float InteractionRange = 30.0f;

constexpr uint32 StatusCheckIntervalMs = 2000;

constexpr uint32 QuestsCompletedWithoutPlayerAction[] = { 3801, 3981, 3982, 4001, 4002, 4004, 4122, 4128, 4133, 4264, 4324, 4341, 4342, 4361, 4363, 5722, 5724, 7498, 7499, 7500, 7501, 7502, 7503, 7504, 7505, 7506, 7507, 7508, 8619, 8948, 11454, 11486, 11487, 12062 };

constexpr uint32 QuestsStartedByTheirEscort[] = { 2904 };

struct OverworldQuestSort
{
    uint32 mapId;
    uint32 questSortAreaId;
};

constexpr uint32 RazorfenKraulMapId = 47;
constexpr uint32 RazorfenKraulOverworldQuestSortAreaId = 1717;

constexpr uint32 UldamanMapId = 70;
constexpr uint32 UldamanOverworldQuestSortAreaId = 1517;

constexpr uint32 GnomereganMapId = 90;
constexpr uint32 GnomereganQuestSortAreaId = 133;

constexpr uint32 ZulFarrakMapId = 209;
constexpr uint32 ZulFarrakOverworldQuestSortAreaId = 978;

constexpr OverworldQuestSort OverworldQuestSorts[] = {
    { RazorfenKraulMapId, RazorfenKraulOverworldQuestSortAreaId },
    { UldamanMapId, UldamanOverworldQuestSortAreaId },
    { GnomereganMapId, GnomereganQuestSortAreaId },
    { ZulFarrakMapId, ZulFarrakOverworldQuestSortAreaId }
};

struct DungeonQuests
{
    std::vector<uint32> starters;
};

enum class MenuKind : uint8
{
    Available,
    Carried
};

struct MenuEntry
{
    uint32 quest;
    MenuKind kind;
};

struct StatusState
{
    uint32 nextCheckMs = 0;
    ObjectGuid ball;
    uint32 mapId = 0;
    uint8 status = 0;
    bool known = false;
};

std::mutex _questLock;
std::unordered_map<uint32, DungeonQuests> _questsByMap;

std::mutex _dungeonQuestLock;
bool _dungeonQuestsLoaded = false;
std::vector<uint32> _dungeonQuests;
std::vector<uint32> _questsEndedInDungeons;

std::mutex _objectiveMapLock;
bool _objectiveMapsLoaded = false;
std::unordered_map<uint32, std::vector<uint32>> _objectiveMaps;

std::mutex _statusLock;
std::unordered_map<uint32, StatusState> _statusByPlayer;

void ReadQuestIds(std::vector<uint32>& out, std::string const& query)
{
    QueryResult result = WorldDatabase.Query(query.c_str());
    if (!result)
        return;

    do
    {
        out.push_back(result->Fetch()[0].Get<uint32>());
    } while (result->NextRow());
}

void SortUnique(std::vector<uint32>& ids)
{
    std::sort(ids.begin(), ids.end());
    ids.erase(std::unique(ids.begin(), ids.end()), ids.end());
}

std::string IdList(std::vector<uint32> const& ids)
{
    std::string list = std::to_string(ids.front());
    for (size_t i = 1; i < ids.size(); ++i)
        list += "," + std::to_string(ids[i]);

    return list;
}

std::vector<uint32> ExtraQuestSortAreas(uint32 mapId)
{
    std::vector<uint32> areas;

    for (OverworldQuestSort const& sort : OverworldQuestSorts)
        if (sort.mapId == mapId)
            areas.push_back(sort.questSortAreaId);

    return areas;
}

std::vector<uint32> AreasOfMap(uint32 mapId)
{
    std::vector<uint32> areas;

    for (uint32 i = 0; i < sAreaTableStore.GetNumRows(); ++i)
        if (AreaTableEntry const* area = sAreaTableStore.LookupEntry(i))
            if (area->mapid == mapId)
                areas.push_back(area->ID);

    for (uint32 extra : ExtraQuestSortAreas(mapId))
        areas.push_back(extra);

    return areas;
}

std::string ObjectiveSourcesQuery()
{
    std::string items;
    for (uint8 i = 1; i <= QUEST_ITEM_OBJECTIVES_COUNT; ++i)
    {
        std::string const column = "RequiredItemId" + std::to_string(i);
        items += std::string(i > 1 ? " UNION " : "") + "SELECT ID quest, " + column +
            " obj FROM quest_template WHERE " + column +
            " > 0 AND " + column + " <> StartItem";
    }

    std::string npcs;
    for (uint8 i = 1; i <= QUEST_OBJECTIVES_COUNT; ++i)
    {
        std::string const column = "RequiredNpcOrGo" + std::to_string(i);
        npcs += std::string(i > 1 ? " UNION " : "") + "SELECT ID quest, " + column +
            " obj FROM quest_template WHERE " + column +
            " <> 0";
    }

    std::string const itemSources =
        "SELECT l.Item item, c.map map FROM creature c JOIN creature_template t ON t.entry = c.id "
        "JOIN creature_loot_template l ON l.Entry = t.lootid WHERE l.Reference = 0 "
        "UNION SELECT r.Item, c.map FROM creature c JOIN creature_template t ON t.entry = c.id "
        "JOIN creature_loot_template l ON l.Entry = t.lootid JOIN reference_loot_template r ON r.Entry = l.Reference "
        "UNION SELECT l.Item, g.map FROM gameobject g JOIN gameobject_template t ON t.entry = g.id AND t.type = 3 "
        "JOIN gameobject_loot_template l ON l.Entry = t.Data1 WHERE l.Reference = 0 "
        "UNION SELECT r.Item, g.map FROM gameobject g JOIN gameobject_template t ON t.entry = g.id AND t.type = 3 "
        "JOIN gameobject_loot_template l ON l.Entry = t.Data1 JOIN reference_loot_template r ON r.Entry = l.Reference";

    std::string const npcSources =
        "SELECT c.id who, c.map map FROM creature c "
        "UNION SELECT t.KillCredit1, c.map FROM creature c JOIN creature_template t ON t.entry = c.id "
        "WHERE t.KillCredit1 > 0 "
        "UNION SELECT t.KillCredit2, c.map FROM creature c JOIN creature_template t ON t.entry = c.id "
        "WHERE t.KillCredit2 > 0 "
        "UNION SELECT -CAST(g.id AS SIGNED), g.map FROM gameobject g";

    return "SELECT o.quest, s.map FROM (" + items + ") o JOIN (" + itemSources + ") s ON s.item = o.obj "
        "UNION SELECT o.quest, n.map FROM (" + npcs + ") o JOIN (" + npcSources + ") n ON n.who = o.obj";
}

void EnsureObjectiveMapsLoaded()
{
    std::lock_guard<std::mutex> lock(_objectiveMapLock);
    if (_objectiveMapsLoaded)
        return;

    std::unordered_map<uint32, std::vector<uint32>> maps;
    if (QueryResult result = WorldDatabase.Query(ObjectiveSourcesQuery()))
    {
        do
        {
            Field* fields = result->Fetch();
            maps[fields[0].Get<uint32>()].push_back(fields[1].Get<uint32>());
        } while (result->NextRow());
    }

    for (auto& entry : maps)
        SortUnique(entry.second);

    _objectiveMaps = std::move(maps);
    _objectiveMapsLoaded = true;
}

std::vector<uint32> const* ObjectiveMaps(uint32 questId)
{
    EnsureObjectiveMapsLoaded();
    auto const itr = _objectiveMaps.find(questId);
    return itr == _objectiveMaps.end() ? nullptr : &itr->second;
}

bool TakesPlaceOn(uint32 questId, uint32 mapId)
{
    std::vector<uint32> const* maps = ObjectiveMaps(questId);
    return !maps || std::binary_search(maps->begin(), maps->end(), mapId);
}

bool TakesPlaceInADungeon(uint32 questId, std::vector<uint32> const& dungeonMaps)
{
    std::vector<uint32> const* maps = ObjectiveMaps(questId);
    if (!maps)
        return true;

    for (uint32 map : *maps)
        if (std::binary_search(dungeonMaps.begin(), dungeonMaps.end(), map))
            return true;

    return false;
}

DungeonQuests LoadDungeonQuests(uint32 mapId)
{
    DungeonQuests quests;
    std::string const map = std::to_string(mapId);

    ReadQuestIds(quests.starters,
        "SELECT DISTINCT qs.quest FROM creature c JOIN creature_queststarter qs ON qs.id = c.id WHERE c.map = " + map);
    ReadQuestIds(quests.starters,
        "SELECT DISTINCT qs.quest FROM gameobject g JOIN gameobject_queststarter qs ON qs.id = g.id WHERE g.map = " + map);

    std::vector<uint32> const areas = AreasOfMap(mapId);
    if (!areas.empty())
        ReadQuestIds(quests.starters, "SELECT ID FROM quest_template WHERE QuestSortID IN (" + IdList(areas) + ")");

    SortUnique(quests.starters);
    quests.starters.erase(std::remove_if(quests.starters.begin(), quests.starters.end(),
        [mapId](uint32 questId) { return !TakesPlaceOn(questId, mapId); }), quests.starters.end());
    return quests;
}

DungeonQuests QuestsForMap(uint32 mapId)
{
    {
        std::lock_guard<std::mutex> lock(_questLock);
        auto const itr = _questsByMap.find(mapId);
        if (itr != _questsByMap.end())
            return itr->second;
    }

    DungeonQuests loaded = LoadDungeonQuests(mapId);

    std::lock_guard<std::mutex> lock(_questLock);
    auto const itr = _questsByMap.find(mapId);
    if (itr != _questsByMap.end())
        return itr->second;

    _questsByMap.emplace(mapId, loaded);
    return loaded;
}

bool Contains(std::vector<uint32> const& ids, uint32 questId)
{
    return std::binary_search(ids.begin(), ids.end(), questId);
}

bool HasPlayerObjective(Quest const* quest)
{
    if (quest->IsAutoComplete())
        return false;

    if (quest->HasSpecialFlag(QUEST_SPECIAL_FLAGS_KILL | QUEST_SPECIAL_FLAGS_CAST | QUEST_SPECIAL_FLAGS_SPEAKTO |
        QUEST_SPECIAL_FLAGS_PLAYER_KILL | QUEST_SPECIAL_FLAGS_EXPLORATION_OR_EVENT))
        return true;

    if (quest->GetRewOrReqMoney() < 0 || quest->GetRepObjectiveFaction() || quest->GetRepObjectiveFaction2())
        return true;

    for (uint8 i = 0; i < QUEST_ITEM_OBJECTIVES_COUNT; ++i)
        if (quest->RequiredItemId[i] && quest->RequiredItemId[i] != quest->GetSrcItemId())
            return true;

    return false;
}

bool CompletesWithoutPlayerAction(Quest const* quest)
{
    for (uint32 excluded : QuestsCompletedWithoutPlayerAction)
        if (excluded == quest->GetQuestId())
            return true;

    return !HasPlayerObjective(quest);
}

std::vector<uint32> DungeonMaps()
{
    std::vector<uint32> maps;

    for (uint32 i = 0; i < sMapStore.GetNumRows(); ++i)
        if (MapEntry const* map = sMapStore.LookupEntry(i))
            if (map->IsDungeon())
                maps.push_back(map->MapID);

    SortUnique(maps);
    return maps;
}

struct DungeonQuestIndex
{
    std::vector<uint32> quests;
    std::vector<uint32> endedInside;
};

DungeonQuestIndex LoadAllDungeonQuests()
{
    DungeonQuestIndex index;
    std::vector<uint32>& ids = index.quests;

    std::vector<uint32> const maps = DungeonMaps();
    if (maps.empty())
        return index;

    std::string const mapList = IdList(maps);

    std::vector<uint32> areas;
    for (uint32 i = 0; i < sAreaTableStore.GetNumRows(); ++i)
        if (AreaTableEntry const* area = sAreaTableStore.LookupEntry(i))
            if (std::binary_search(maps.begin(), maps.end(), area->mapid))
                areas.push_back(area->ID);

    for (uint32 map : maps)
        for (uint32 extra : ExtraQuestSortAreas(map))
            areas.push_back(extra);

    if (!areas.empty())
        ReadQuestIds(ids, "SELECT ID FROM quest_template WHERE QuestSortID IN (" + IdList(areas) + ")");

    ReadQuestIds(ids,
        "SELECT DISTINCT qs.quest FROM creature c JOIN creature_queststarter qs ON qs.id = c.id WHERE c.map IN (" + mapList + ")");
    ReadQuestIds(index.endedInside,
        "SELECT DISTINCT qe.quest FROM creature c JOIN creature_questender qe ON qe.id = c.id WHERE c.map IN (" + mapList + ")");
    ReadQuestIds(ids,
        "SELECT DISTINCT qs.quest FROM gameobject g JOIN gameobject_queststarter qs ON qs.id = g.id WHERE g.map IN (" + mapList + ")");
    ReadQuestIds(index.endedInside,
        "SELECT DISTINCT qe.quest FROM gameobject g JOIN gameobject_questender qe ON qe.id = g.id WHERE g.map IN (" + mapList + ")");

    SortUnique(index.endedInside);
    ids.insert(ids.end(), index.endedInside.begin(), index.endedInside.end());
    SortUnique(ids);
    ids.erase(std::remove_if(ids.begin(), ids.end(),
        [&maps](uint32 questId) { return !TakesPlaceInADungeon(questId, maps); }), ids.end());
    return index;
}

void EnsureDungeonQuestsLoaded()
{
    if (_dungeonQuestsLoaded)
        return;

    DungeonQuestIndex index = LoadAllDungeonQuests();
    _dungeonQuests = std::move(index.quests);
    _questsEndedInDungeons = std::move(index.endedInside);
    _dungeonQuestsLoaded = true;
}

std::vector<uint32> const& AllDungeonQuests()
{
    std::lock_guard<std::mutex> lock(_dungeonQuestLock);
    EnsureDungeonQuestsLoaded();
    return _dungeonQuests;
}

std::vector<uint32> const& QuestsEndedInDungeons()
{
    std::lock_guard<std::mutex> lock(_dungeonQuestLock);
    EnsureDungeonQuestsLoaded();
    return _questsEndedInDungeons;
}

bool InDungeon(Player* player)
{
    Map* map = player->GetMap();
    return map && (map->IsDungeon() || map->IsRaid());
}

bool IsPlaceholder(Quest const* quest)
{
    if (!quest)
        return true;

    std::string const& title = quest->GetTitle();
    return title.empty() || title.front() == '<';
}

std::vector<uint32> CarriedDungeonQuests(Player* player)
{
    std::vector<uint32> carried;
    std::vector<uint32> const& dungeons = AllDungeonQuests();
    std::vector<uint32> const& endedInside = QuestsEndedInDungeons();

    for (auto const& status : player->getQuestStatusMap())
    {
        if (status.second.Status != QUEST_STATUS_INCOMPLETE && status.second.Status != QUEST_STATUS_COMPLETE)
            continue;

        if (!Contains(dungeons, status.first))
            continue;

        if (InDungeon(player) && !Contains(QuestsForMap(player->GetMapId()).starters, status.first) &&
            !(ObjectiveMaps(status.first) && TakesPlaceOn(status.first, player->GetMapId())))
            continue;

        Quest const* quest = sObjectMgr->GetQuestTemplate(status.first);
        if (IsPlaceholder(quest) || quest->IsRepeatable())
            continue;

        if (CompletesWithoutPlayerAction(quest) && Contains(endedInside, status.first))
            continue;

        carried.push_back(status.first);
    }

    std::sort(carried.begin(), carried.end());
    return carried;
}

bool StartedByItsEscort(uint32 questId)
{
    return std::find(std::begin(QuestsStartedByTheirEscort), std::end(QuestsStartedByTheirEscort), questId) !=
        std::end(QuestsStartedByTheirEscort);
}

bool CanOffer(Player* player, uint32 questId)
{
    if (StartedByItsEscort(questId))
        return false;

    Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
    if (!quest || IsPlaceholder(quest))
        return false;

    if (CompletesWithoutPlayerAction(quest))
        return false;

    if (quest->HasFlag(QUEST_FLAGS_UNAVAILABLE))
        return false;

    if (quest->IsRepeatable())
        return false;

    if (player->GetQuestStatus(questId) != QUEST_STATUS_NONE)
        return false;

    if (player->IsQuestRewarded(questId) && !quest->IsRepeatable())
        return false;

    if (!player->SatisfyQuestRace(quest, false))
        return false;

    if (!player->SatisfyQuestExclusiveGroup(quest, false))
        return false;

    return true;
}

void SendCarriedWindow(Player* player, Creature* ball, Quest const* quest, bool closeOnCancel)
{
    player->PlayerTalkClass->SendQuestGiverRequestItems(quest, ball->GetGUID(),
        player->CanRewardQuest(quest, false), closeOnCancel);
}

std::vector<MenuEntry> PlayerEntries(Player* player)
{
    std::vector<MenuEntry> entries;

    if (InDungeon(player))
        for (uint32 questId : QuestsForMap(player->GetMapId()).starters)
            if (CanOffer(player, questId))
                entries.push_back({ questId, MenuKind::Available });

    std::vector<MenuEntry> ready;
    std::vector<MenuEntry> ongoing;

    for (uint32 questId : CarriedDungeonQuests(player))
        (player->GetQuestStatus(questId) == QUEST_STATUS_COMPLETE ? ready : ongoing)
            .push_back({ questId, MenuKind::Carried });

    entries.insert(entries.end(), ready.begin(), ready.end());
    entries.insert(entries.end(), ongoing.begin(), ongoing.end());
    return entries;
}

bool Listed(Player* player, uint32 questId)
{
    for (MenuEntry const& entry : PlayerEntries(player))
        if (entry.quest == questId)
            return true;

    return false;
}

void SendPage(Player* player, Creature* ball, uint32 page)
{
    std::vector<MenuEntry> const entries = PlayerEntries(player);

    ClearGossipMenuFor(player);

    size_t const first = size_t(page) * PageSize;
    size_t const last = std::min(first + PageSize, entries.size());

    for (size_t i = first; i < last; ++i)
        player->PlayerTalkClass->GetQuestMenu().AddMenuItem(entries[i].quest,
            entries[i].kind == MenuKind::Available ? QuestIconAvailable : QuestIconActive);

    if (last < entries.size())
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "More quests...", SenderMore, page + 1);

    SendGossipMenuFor(player, GreetingTextId, ball->GetGUID());
}

bool CanUseBall(Player* player, Creature const* ball)
{
    if (!player || !AscensionWisdomball::IsWisdomball(ball) || !ball->IsAlive())
        return false;

    if (ball->GetMapId() != player->GetMapId())
        return false;

    if (!player->IsWithinDistInMap(ball, InteractionRange))
        return false;

    return player->InSamePhase(ball);
}

Creature* UsableBallAt(Player* player, ObjectGuid guid)
{
    Creature* ball = ObjectAccessor::GetCreatureOrPetOrVehicle(*player, guid);
    return CanUseBall(player, ball) ? ball : nullptr;
}

void PushStatus(Player* player, Creature* ball, uint8 status)
{
    player->PlayerTalkClass->SendQuestGiverStatus(status, ball->GetGUID());

    std::lock_guard<std::mutex> lock(_statusLock);
    StatusState& state = _statusByPlayer[player->GetGUID().GetCounter()];
    state.ball = ball->GetGUID();
    state.mapId = player->GetMapId();
    state.status = status;
    state.known = true;
}

class npc_wondrous_wisdomball_ai : public PassiveAI
{
public:
    explicit npc_wondrous_wisdomball_ai(Creature* creature) : PassiveAI(creature) { }
};

class npc_wondrous_wisdomball : public CreatureScript
{
public:
    npc_wondrous_wisdomball() : CreatureScript("npc_wondrous_wisdomball") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_wondrous_wisdomball_ai(creature);
    }

    uint32 GetDialogStatus(Player* player, Creature* creature) override
    {
        if (!player)
            return DIALOG_STATUS_NONE;

        return AscensionWisdomball::DialogStatus(player, creature);
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (!AscensionWisdomball::IsWisdomball(creature))
            return false;

        SendPage(player, creature, 0);
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override
    {
        if (!AscensionWisdomball::IsWisdomball(creature))
            return false;

        if (sender != SenderMore)
            return false;

        SendPage(player, creature, action);
        return true;
    }
};

class wisdomball_player_script : public PlayerScript
{
public:
    wisdomball_player_script() : PlayerScript("wisdomball_player_script") { }

    void OnPlayerUpdate(Player* player, uint32) override
    {
        if (!player->HasSpell(AscensionWisdomball::SummonSpell))
            return;

        uint32 const now = getMSTime();
        {
            std::lock_guard<std::mutex> lock(_statusLock);
            StatusState& state = _statusByPlayer[player->GetGUID().GetCounter()];
            if (now < state.nextCheckMs)
                return;

            state.nextCheckMs = now + StatusCheckIntervalMs;
        }

        Creature* ball = AscensionWisdomball::ActiveBall(player);
        uint8 const status = ball ? AscensionWisdomball::DialogStatus(player, ball) : uint8(DIALOG_STATUS_NONE);
        ObjectGuid const ballGuid = ball ? ball->GetGUID() : ObjectGuid::Empty;
        uint32 const mapId = player->GetMapId();

        bool changed = false;
        {
            std::lock_guard<std::mutex> lock(_statusLock);
            StatusState& state = _statusByPlayer[player->GetGUID().GetCounter()];
            changed = !state.known || state.ball != ballGuid || state.mapId != mapId || state.status != status;
            state.ball = ballGuid;
            state.mapId = mapId;
            state.status = status;
            state.known = true;
        }

        if (changed && ball)
            player->PlayerTalkClass->SendQuestGiverStatus(status, ballGuid);
    }

    void OnPlayerMapChanged(Player* player) override
    {
        AscensionWisdomball::Forget(player);
    }

    void OnPlayerLogout(Player* player) override
    {
        AscensionWisdomball::Forget(player);
    }

    void OnPlayerCompleteQuest(Player* player, Quest const*) override
    {
        AscensionWisdomball::Forget(player);
    }
};

class wisdomball_packet_script : public ServerScript
{
public:
    wisdomball_packet_script()
        : ServerScript("wisdomball_packet_script", { SERVERHOOK_CAN_PACKET_RECEIVE })
    {
    }

    bool CanPacketReceive(WorldSession* session, WorldPacket const& packet) override
    {
        if (packet.GetOpcode() != CMSG_QUESTGIVER_QUERY_QUEST &&
            packet.GetOpcode() != CMSG_QUESTGIVER_COMPLETE_QUEST &&
            packet.GetOpcode() != CMSG_QUESTGIVER_ACCEPT_QUEST &&
            packet.GetOpcode() != CMSG_QUESTGIVER_REQUEST_REWARD &&
            packet.GetOpcode() != CMSG_QUESTGIVER_CHOOSE_REWARD)
            return true;

        Player* player = session ? session->GetPlayer() : nullptr;
        if (!player)
            return true;

        return !AscensionWisdomball::HandlePacket(player, packet);
    }
};
}

namespace AscensionWisdomball
{
bool IsWisdomball(Creature const* creature)
{
    return creature && creature->GetEntry() == CreatureEntry;
}

Creature* ActiveBall(Player* player)
{
    std::list<Creature*> creatures;
    player->GetCreatureListWithEntryInGrid(creatures, CreatureEntry, InteractionRange);

    for (Creature* creature : creatures)
        if (creature->IsAlive() && creature->GetOwnerGUID() == player->GetGUID() && player->InSamePhase(creature))
            return creature;

    return nullptr;
}

Creature* UsableBall(Player* player)
{
    std::list<Creature*> creatures;
    player->GetCreatureListWithEntryInGrid(creatures, CreatureEntry, InteractionRange);

    for (Creature* creature : creatures)
        if (CanUseBall(player, creature))
            return creature;

    return nullptr;
}

std::vector<uint32> OfferedQuests(Player* player)
{
    std::vector<uint32> offered;
    for (MenuEntry const& entry : PlayerEntries(player))
        if (entry.kind == MenuKind::Available)
            offered.push_back(entry.quest);

    return offered;
}

std::vector<uint32> CarriedQuests(Player* player)
{
    std::vector<uint32> carried;
    for (MenuEntry const& entry : PlayerEntries(player))
        if (entry.kind == MenuKind::Carried)
            carried.push_back(entry.quest);

    return carried;
}

std::vector<uint32> TurnInQuests(Player* player)
{
    std::vector<uint32> ready;
    for (uint32 questId : CarriedDungeonQuests(player))
        if (player->GetQuestStatus(questId) == QUEST_STATUS_COMPLETE)
            ready.push_back(questId);

    return ready;
}

uint8 DialogStatus(Player* player, Creature* ball)
{
    if (!player || !IsWisdomball(ball))
        return DIALOG_STATUS_NONE;

    bool handIn = false;
    bool takeable = false;

    for (MenuEntry const& entry : PlayerEntries(player))
    {
        if (entry.kind == MenuKind::Available)
            takeable = true;
        else if (player->GetQuestStatus(entry.quest) == QUEST_STATUS_COMPLETE)
            handIn = true;
    }

    if (handIn)
        return DIALOG_STATUS_REWARD;

    if (takeable)
        return DIALOG_STATUS_AVAILABLE;

    return DIALOG_STATUS_NONE;
}

bool Accept(Player* player, Creature* ball, Quest const* quest)
{
    if (!player || !IsWisdomball(ball) || !quest)
        return false;

    if (!CanUseBall(player, ball))
        return false;

    uint32 const questId = quest->GetQuestId();

    if (!InDungeon(player) || !Contains(QuestsForMap(player->GetMapId()).starters, questId) || !CanOffer(player, questId))
        return false;

    if (!player->CanAddQuest(quest, true))
        return false;

    LOG_DEBUG("scripts", "Wisdomball: {} takes quest {} in map {} from the ball",
        player->GetName(), questId, player->GetMapId());

    player->AddQuestAndCheckCompletion(quest, ball);
    PushStatus(player, ball, DialogStatus(player, ball));
    return true;
}

bool HandlePacket(Player* player, WorldPacket const& packet)
{
    switch (packet.GetOpcode())
    {
        case CMSG_QUESTGIVER_ACCEPT_QUEST:
        {
            WorldPacket copy(packet);
            ObjectGuid guid;
            uint32 questId = 0;
            uint8 unk = 0;
            copy >> guid >> questId >> unk;

            Creature* ball = UsableBallAt(player, guid);
            if (!ball)
                return false;

            if (Quest const* quest = sObjectMgr->GetQuestTemplate(questId))
                Accept(player, ball, quest);

            player->PlayerTalkClass->SendCloseGossip();
            return true;
        }
        case CMSG_QUESTGIVER_QUERY_QUEST:
        {
            WorldPacket copy(packet);
            ObjectGuid guid;
            uint32 questId = 0;
            uint8 unk = 0;
            copy >> guid >> questId >> unk;

            Creature* ball = UsableBallAt(player, guid);
            if (!ball)
                return false;

            Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
            if (!quest || !Listed(player, questId))
            {
                player->PlayerTalkClass->SendCloseGossip();
                return true;
            }

            if (player->GetQuestStatus(questId) == QUEST_STATUS_NONE)
            {
                player->PlayerTalkClass->SendQuestGiverQuestDetails(quest, ball->GetGUID(), true);
            }
            else
            {
                SendCarriedWindow(player, ball, quest, true);
            }

            return true;
        }
        case CMSG_QUESTGIVER_COMPLETE_QUEST:
        {
            WorldPacket copy(packet);
            ObjectGuid guid;
            uint32 questId = 0;
            copy >> guid >> questId;

            Creature* ball = UsableBallAt(player, guid);
            if (!ball)
                return false;

            Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
            if (!quest || !Listed(player, questId))
            {
                player->PlayerTalkClass->SendCloseGossip();
                return true;
            }

            if (player->GetQuestStatus(questId) == QUEST_STATUS_NONE)
            {
                player->PlayerTalkClass->SendQuestGiverQuestDetails(quest, ball->GetGUID(), true);
            }
            else
            {
                SendCarriedWindow(player, ball, quest, false);
            }

            return true;
        }
        case CMSG_QUESTGIVER_REQUEST_REWARD:
        {
            WorldPacket copy(packet);
            ObjectGuid guid;
            uint32 questId = 0;
            copy >> guid >> questId;

            Creature* ball = UsableBallAt(player, guid);
            if (!ball)
                return false;

            Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
            if (!quest || !Listed(player, questId))
            {
                player->PlayerTalkClass->SendCloseGossip();
                return true;
            }

            if (player->CanCompleteQuest(questId))
                player->CompleteQuest(questId);

            if (player->GetQuestStatus(questId) == QUEST_STATUS_COMPLETE)
                player->PlayerTalkClass->SendQuestGiverOfferReward(quest, ball->GetGUID(), true);
            else
                SendCarriedWindow(player, ball, quest, false);

            return true;
        }
        case CMSG_QUESTGIVER_CHOOSE_REWARD:
        {
            WorldPacket copy(packet);
            ObjectGuid guid;
            uint32 questId = 0;
            uint32 reward = 0;
            copy >> guid >> questId >> reward;

            Creature* ball = UsableBallAt(player, guid);
            if (!ball)
                return false;

            if (reward >= QUEST_REWARD_CHOICES_COUNT)
                return true;

            Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
            if (!quest)
                return true;

            if (player->GetQuestStatus(questId) != QUEST_STATUS_COMPLETE &&
                !quest->IsAutoComplete() && quest->GetQuestMethod())
                return true;

            if (player->CanRewardQuest(quest, reward, true))
            {
                player->RewardQuest(quest, reward, ball);
                PushStatus(player, ball, DialogStatus(player, ball));
            }

            return true;
        }
        default:
            return false;
    }
}

void Forget(Player* player)
{
    if (!player)
        return;

    std::lock_guard<std::mutex> lock(_statusLock);
    _statusByPlayer.erase(player->GetGUID().GetCounter());
}
}

class wisdomball_world_script : public WorldScript
{
public:
    wisdomball_world_script() : WorldScript("wisdomball_world_script", { WORLDHOOK_ON_STARTUP }) { }

    void OnStartup() override
    {
        EnsureObjectiveMapsLoaded();
    }
};

void AddSC_AscensionWisdomball()
{
    new npc_wondrous_wisdomball();
    new wisdomball_player_script();
    new wisdomball_packet_script();
    new wisdomball_world_script();
}
