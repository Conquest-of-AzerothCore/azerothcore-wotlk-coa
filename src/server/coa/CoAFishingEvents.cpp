/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#include "CoAFishingEvents.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "CommandScript.h"
#include "Config.h"
#include "CreatureAI.h"
#include "DBCStores.h"
#include "DatabaseEnv.h"
#include "Field.h"
#include "GameObject.h"
#include "GameTime.h"
#include "Log.h"
#include "LootMgr.h"
#include "Map.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PlayerScript.h"
#include "QueryResult.h"
#include "Random.h"
#include "TemporarySummon.h"
#include "Timer.h"
#include "WorldScript.h"
#include "WorldSession.h"
#include <algorithm>
#include <mutex>
#include <optional>
#include <shared_mutex>
#include <unordered_map>
#include <vector>

using namespace Acore::ChatCommands;
using CoAFishingEventsPolicy::EventRow;
using CoAFishingEventsPolicy::EventType;

namespace
{
    std::shared_mutex EventsLock;
    std::unordered_map<uint32, std::vector<EventRow>> Events;

    std::mutex PlayerStateLock;
    std::unordered_map<ObjectGuid, uint64> LastEventTimes;
    std::unordered_map<ObjectGuid, EventRow> ArmedEvents;

    std::optional<EventRow> TakeArmedEvent(ObjectGuid player)
    {
        std::lock_guard lock(PlayerStateLock);
        auto const itr = ArmedEvents.find(player);
        if (itr == ArmedEvents.end())
            return std::nullopt;
        EventRow const row = itr->second;
        ArmedEvents.erase(itr);
        return row;
    }

    bool CooldownElapsed(ObjectGuid player, uint64 now)
    {
        uint32 const cooldown = sConfigMgr->GetOption<uint32>("CoA.FishingEvents.CooldownSeconds", 0);
        std::lock_guard lock(PlayerStateLock);
        auto const itr = LastEventTimes.find(player);
        return itr == LastEventTimes.end() || CoAFishingEventsPolicy::CooldownElapsed(now, itr->second, cooldown);
    }

    void RecordEvent(ObjectGuid player, uint64 now)
    {
        std::lock_guard lock(PlayerStateLock);
        LastEventTimes[player] = now;
    }

    void ForgetPlayer(ObjectGuid player)
    {
        std::lock_guard lock(PlayerStateLock);
        LastEventTimes.erase(player);
        ArmedEvents.erase(player);
    }

    std::optional<EventRow> RollEvent(Player* player, uint32 areaId, uint32 zoneId, int32 zoneSkill, uint64 now)
    {
        if (!sConfigMgr->GetOption<bool>("CoA.FishingEvents.Enable", false) || !CooldownElapsed(player->GetGUID(), now))
            return std::nullopt;
        if (!CoAFishingEventsPolicy::RollHits(sConfigMgr->GetOption<float>("CoA.FishingEvents.Chance", 0.0f),
            frand(0.0f, 100.0f)))
            return std::nullopt;

        std::vector<EventRow> candidates;
        {
            std::shared_lock lock(EventsLock);
            std::vector<EventRow> const* rows = CoAFishingEventsPolicy::SelectRows(Events, areaId, zoneId);
            if (!rows)
                return std::nullopt;
            candidates = CoAFishingEventsPolicy::FilterBySkill(*rows, player->GetSkillValue(SKILL_FISHING), zoneSkill);
        }
        return CoAFishingEventsPolicy::PickEvent(candidates, (uint64(rand32()) << 32) | rand32());
    }

    bool HookGiantFish(Player* player, GameObject* bobber, EventRow const& row, uint32 areaId, uint32 zoneId)
    {
        ChatHandler chat(player->GetSession());
        ItemTemplate const* item = sObjectMgr->GetItemTemplate(row.entry);
        if (!item || !CoAFishingEvents::IsGiantFishAllowed(areaId, zoneId, row.entry))
        {
            chat.SendSysMessage("That fish does not live in these waters.");
            return false;
        }

        bobber->loot.clear();
        bobber->loot.AddItem(LootStoreItem(row.entry, 0, 100.0f, false, LOOT_MODE_DEFAULT, 0, 1, 1));
        bobber->SetLootState(GO_ACTIVATED);
        chat.PSendSysMessage("You hooked a giant fish: {}!", item->Name1);
        return true;
    }

    bool PullHostile(Player* player, GameObject* bobber, EventRow const& row)
    {
        CreatureTemplate const* creatureTemplate = sObjectMgr->GetCreatureTemplate(row.entry);
        if (!creatureTemplate)
            return false;

        Position position = bobber->GetPosition();
        position.SetOrientation(bobber->GetAngle(player));
        TempSummon* creature = bobber->SummonCreature(row.entry, position, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT,
            row.durationSeconds * IN_MILLISECONDS);
        if (!creature)
            return false;

        if (CreatureAI* ai = creature->AI())
            ai->AttackStart(player);
        ChatHandler(player->GetSession()).PSendSysMessage("{} was pulled from the water!", creatureTemplate->Name);
        return true;
    }

    bool RaisePool(Player* player, GameObject* bobber, EventRow const& row)
    {
        GameObjectTemplate const* poolTemplate = sObjectMgr->GetGameObjectTemplate(row.entry);
        if (!poolTemplate)
            return false;

        if (!bobber->SummonGameObject(row.entry, bobber->GetPositionX(), bobber->GetPositionY(),
            bobber->GetPositionZ(), bobber->GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f, row.durationSeconds))
            return false;

        ChatHandler(player->GetSession()).PSendSysMessage("A {} appears nearby!", poolTemplate->name);
        return true;
    }

    bool RunEvent(Player* player, GameObject* bobber, EventRow const& row, uint32 areaId, uint32 zoneId)
    {
        switch (row.type)
        {
            case EventType::GiantFish:
                return HookGiantFish(player, bobber, row, areaId, zoneId);
            case EventType::HostilePull:
                return PullHostile(player, bobber, row);
            case EventType::RarePool:
                return RaisePool(player, bobber, row);
        }
        return false;
    }

    bool FishingLootContains(uint32 lootId, uint32 itemId)
    {
        LootTemplate const* loot = LootTemplates_Fishing.GetLootFor(lootId);
        if (!loot)
            return false;

        std::vector<LootStoreItem const*> items;
        loot->CollectItems(items);
        return std::any_of(items.begin(), items.end(),
            [itemId](LootStoreItem const* item) { return item->itemid == itemId; });
    }

    uint32 ParentZone(uint32 zoneOrArea)
    {
        AreaTableEntry const* area = sAreaTableStore.LookupEntry(zoneOrArea);
        return area ? area->zone : 0;
    }

    char const* InvalidReason(uint32 zoneOrArea, uint32 type, uint32 entry, uint32 weight, uint32 durationSeconds)
    {
        if (!CoAFishingEventsPolicy::IsValidEventType(type))
            return "unknown event_type";
        if (!weight)
            return "weight 0";

        switch (static_cast<EventType>(type))
        {
            case EventType::GiantFish:
            {
                if (!sObjectMgr->GetItemTemplate(entry))
                    return "item does not exist";
                uint32 const parent = ParentZone(zoneOrArea);
                uint32 const lootOwner = CoAFishingEventsPolicy::ResolveLootOwner(zoneOrArea, parent,
                    LootTemplates_Fishing.HaveLootFor(zoneOrArea), parent && LootTemplates_Fishing.HaveLootFor(parent));
                if (!FishingLootContains(lootOwner, entry))
                    return "item is not in this zone's fishing loot";
                return nullptr;
            }
            case EventType::HostilePull:
                if (!sObjectMgr->GetCreatureTemplate(entry))
                    return "creature does not exist";
                return durationSeconds ? nullptr : "duration_s 0";
            case EventType::RarePool:
            {
                GameObjectTemplate const* pool = sObjectMgr->GetGameObjectTemplate(entry);
                if (!pool)
                    return "gameobject does not exist";
                if (pool->type != GAMEOBJECT_TYPE_FISHINGHOLE)
                    return "gameobject is not a fishing hole";
                return durationSeconds ? nullptr : "duration_s 0";
            }
        }
        return "unknown event_type";
    }

    class CoAFishingEventsWorldScript final : public WorldScript
    {
    public:
        CoAFishingEventsWorldScript() : WorldScript("CoAFishingEventsWorldScript", { WORLDHOOK_ON_STARTUP }) { }

        void OnStartup() override
        {
            CoAFishingEvents::Load();
        }
    };

    class CoAFishingEventsPlayerScript final : public PlayerScript
    {
    public:
        CoAFishingEventsPlayerScript() : PlayerScript("CoAFishingEventsPlayerScript",
            { PLAYERHOOK_ON_OPEN_WATER_FISHING_CATCH, PLAYERHOOK_ON_LOGOUT }) { }

        void OnPlayerOpenWaterFishingCatch(Player* player, GameObject* bobber, int32 zoneSkill) override
        {
            CoAFishingEvents::OnOpenWaterCatch(player, bobber, zoneSkill);
        }

        void OnPlayerLogout(Player* player) override
        {
            ForgetPlayer(player->GetGUID());
        }
    };

    std::optional<EventType> ParseEventType(std::string_view name)
    {
        if (name == "giant")
            return EventType::GiantFish;
        if (name == "hostile")
            return EventType::HostilePull;
        if (name == "pool")
            return EventType::RarePool;
        return std::nullopt;
    }

    bool TemplateExists(EventType type, uint32 entry)
    {
        switch (type)
        {
            case EventType::GiantFish:
                return sObjectMgr->GetItemTemplate(entry) != nullptr;
            case EventType::HostilePull:
                return sObjectMgr->GetCreatureTemplate(entry) != nullptr;
            case EventType::RarePool:
                return sObjectMgr->GetGameObjectTemplate(entry) != nullptr;
        }
        return false;
    }

    class CoAFishingEventsCommands final : public CommandScript
    {
    public:
        CoAFishingEventsCommands() : CommandScript("CoAFishingEventsCommands") { }

        ChatCommandTable GetCommands() const override
        {
            static ChatCommandTable fishingEventCommands =
            {
                { "force", HandleForce, SEC_GAMEMASTER, Console::No }
            };
            static ChatCommandTable commands =
            {
                { "fishingevent", fishingEventCommands }
            };
            return commands;
        }

        static bool HandleForce(ChatHandler* handler, std::string_view typeName, uint32 entry,
            Optional<uint32> durationSeconds)
        {
            std::optional<EventType> const type = ParseEventType(typeName);
            if (!type)
            {
                handler->SendErrorMessage("Event type must be giant, hostile or pool.", false);
                return false;
            }

            uint32 const duration = durationSeconds.value_or(0);
            if (*type != EventType::GiantFish && !duration)
            {
                handler->SendErrorMessage("Hostile and pool events need a duration in seconds.", false);
                return false;
            }

            if (!TemplateExists(*type, entry))
            {
                handler->SendErrorMessage("No template exists for entry {}.", entry);
                return false;
            }

            CoAFishingEvents::Arm(handler->GetPlayer()->GetGUID(), EventRow{ *type, entry, 1, duration });
            handler->SendSysMessage("Fishing event armed for your next catch.");
            return true;
        }
    };
}

void CoAFishingEvents::Load()
{
    uint32 const startTime = getMSTime();
    std::unordered_map<uint32, std::vector<EventRow>> events;
    std::size_t count = 0;

    if (QueryResult result = WorldDatabase.Query(
        "SELECT `zone_or_area`, `event_type`, `entry`, `weight`, `duration_s` FROM `coa_fishing_event`"))
    {
        do
        {
            Field* fields = result->Fetch();
            uint32 const zoneOrArea = fields[0].Get<uint32>();
            uint32 const type = fields[1].Get<uint8>();
            uint32 const entry = fields[2].Get<uint32>();
            uint32 const weight = fields[3].Get<uint32>();
            uint32 const durationSeconds = fields[4].Get<uint32>();

            if (char const* reason = InvalidReason(zoneOrArea, type, entry, weight, durationSeconds))
            {
                LOG_ERROR("sql.sql", "Table `coa_fishing_event`: zone_or_area {} event_type {} entry {} skipped: {}",
                    zoneOrArea, type, entry, reason);
                continue;
            }

            events[zoneOrArea].push_back({ static_cast<EventType>(type), entry, weight, durationSeconds });
            ++count;
        } while (result->NextRow());
    }

    {
        std::unique_lock lock(EventsLock);
        Events = std::move(events);
    }
    LOG_INFO("server.loading", ">> Loaded {} fishing events in {} ms", count, GetMSTimeDiffToNow(startTime));
}

bool CoAFishingEvents::IsGiantFishAllowed(uint32 areaId, uint32 zoneId, uint32 itemId)
{
    for (uint32 const lootId : { areaId, zoneId, 1u })
        if (LootTemplates_Fishing.HaveLootFor(lootId))
            return FishingLootContains(lootId, itemId);
    return false;
}

void CoAFishingEvents::OnOpenWaterCatch(Player* player, GameObject* bobber, int32 zoneSkill)
{
    if (!player->GetSession() || player->GetSession()->IsBot())
        return;

    Map* map = bobber->GetMap();
    if (!map->IsWorldMap() || map->GetInstanceId())
        return;

    uint32 zoneId = 0;
    uint32 areaId = 0;
    bobber->GetZoneAndAreaId(zoneId, areaId);
    uint64 const now = GameTime::GetGameTime().count();

    std::optional<EventRow> event = TakeArmedEvent(player->GetGUID());
    if (!event)
        event = RollEvent(player, areaId, zoneId, zoneSkill, now);

    if (event && RunEvent(player, bobber, *event, areaId, zoneId))
        RecordEvent(player->GetGUID(), now);
}

void CoAFishingEvents::Arm(ObjectGuid player, EventRow row)
{
    std::lock_guard lock(PlayerStateLock);
    ArmedEvents[player] = row;
}

void AddSC_CoAFishingEvents()
{
    new CoAFishingEventsWorldScript();
    new CoAFishingEventsPlayerScript();
    new CoAFishingEventsCommands();
}
