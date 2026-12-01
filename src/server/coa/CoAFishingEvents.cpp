/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#include "CoAFishingEvents.h"
#include "DBCStores.h"
#include "DatabaseEnv.h"
#include "Field.h"
#include "Log.h"
#include "LootMgr.h"
#include "ObjectMgr.h"
#include "QueryResult.h"
#include "Timer.h"
#include "WorldScript.h"
#include <algorithm>
#include <shared_mutex>
#include <unordered_map>
#include <vector>

using CoAFishingEventsPolicy::EventRow;
using CoAFishingEventsPolicy::EventType;

namespace
{
    std::shared_mutex EventsLock;
    std::unordered_map<uint32, std::vector<EventRow>> Events;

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

void AddSC_CoAFishingEvents()
{
    new CoAFishingEventsWorldScript();
}
