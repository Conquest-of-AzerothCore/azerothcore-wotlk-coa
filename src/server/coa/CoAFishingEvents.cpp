/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#include "CoAFishingEvents.h"
#include "AscensionBazaarTokenCap.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "CoAEconomyLog.h"
#include "CommandScript.h"
#include "Config.h"
#include "CreatureAI.h"
#include "DBCStores.h"
#include "DatabaseEnv.h"
#include "Field.h"
#include "GameEventMgr.h"
#include "GameObject.h"
#include "GameTime.h"
#include "Item.h"
#include "Log.h"
#include "LootMgr.h"
#include "Mail.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PlayerScript.h"
#include "QueryResult.h"
#include "Random.h"
#include "TemporarySummon.h"
#include "Timer.h"
#include "UnitScript.h"
#include "WorldScript.h"
#include "WorldSession.h"
#include <algorithm>
#include <mutex>
#include <optional>
#include <shared_mutex>
#include <unordered_map>
#include <vector>

using namespace Acore::ChatCommands;
using CoAFishingEventsPolicy::Currency;
using CoAFishingEventsPolicy::EventRow;
using CoAFishingEventsPolicy::EventType;
using CoAFishingEventsPolicy::Reward;

static_assert(CoAFishingEventsPolicy::MaxDurationSeconds == 4294967);

namespace
{
    constexpr uint32 RUNE_OF_DESCENSION = 375250;
    constexpr uint32 TIRAXIS = 900007;
    constexpr uint64 UNKILLED_HOSTILE_GRACE_SECONDS = 3600;

    std::shared_mutex EventsLock;
    std::unordered_map<uint32, std::vector<EventRow>> Events;

    CoAFishingEventsPolicy::PlayerEventState PlayerState;
    CoAFishingEventsPolicy::PendingKills PendingHostileKills;

    uint64 MapKey(Map const* map)
    {
        return (uint64(map->GetId()) << 32) | map->GetInstanceId();
    }

    uint32 GiveRunes(Player* player, uint32 amount)
    {
        ItemPosCountVec dest;
        if (player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, RUNE_OF_DESCENSION, amount) == EQUIP_ERR_OK)
        {
            Item* runes = player->StoreNewItem(dest, RUNE_OF_DESCENSION, true);
            if (!runes)
                return 0;
            player->SendNewItem(runes, amount, true, false, true);
            return amount;
        }

        Item* runes = Item::CreateItem(RUNE_OF_DESCENSION, amount, player);
        if (!runes)
            return 0;
        CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
        runes->SaveToDB(trans);
        MailDraft("Runes of Descension", "Your bags were full, so your Runes of Descension were sent by mail.")
            .AddItem(runes)
            .SendMailTo(trans, MailReceiver(player), MailSender(MAIL_CREATURE, TIRAXIS));
        CharacterDatabase.CommitTransaction(trans);
        return amount;
    }

    void PayReward(Player* fisher, EventRow const& row)
    {
        std::optional<Reward> const reward = CoAFishingEventsPolicy::ChooseReward(row, rand32());
        if (!reward)
            return;

        uint32 itemId = RUNE_OF_DESCENSION;
        uint32 paid = 0;
        if (reward->currency == Currency::Tokens)
        {
            itemId = AscensionBazaarTokenCap::TOKEN_ITEM;
            paid = AscensionBazaarTokenCap::Give(fisher, reward->amount);
            CoAEconomyLog::AddTokensEarned(fisher, int32(paid), CoATokenSource::Other);
        }
        else
            paid = GiveRunes(fisher, reward->amount);

        if (!paid)
            return;
        if (ItemTemplate const* item = sObjectMgr->GetItemTemplate(itemId))
            ChatHandler(fisher->GetSession()).PSendSysMessage("You earned {} {}.", paid, item->Name1);
    }

    std::mutex SettingsOverrideLock;
    std::optional<CoAFishingEvents::Settings> SettingsOverride;

    CoAFishingEvents::Settings CurrentSettings()
    {
        {
            std::lock_guard lock(SettingsOverrideLock);
            if (SettingsOverride)
                return *SettingsOverride;
        }
        return CoAFishingEvents::Settings{
            sConfigMgr->GetOption<bool>("CoA.FishingEvents.Enable", false),
            sConfigMgr->GetOption<float>("CoA.FishingEvents.Chance", 0.0f),
            sConfigMgr->GetOption<float>("CoA.FishingEvents.ContestChance", 0.0f),
            sConfigMgr->GetOption<uint32>("CoA.FishingEvents.CooldownSeconds", 0),
            sConfigMgr->GetOption<uint32>("CoA.FishingEvents.PityCatches", 0) };
    }

    bool IsGameEventActive(uint16 eventId)
    {
        return sGameEventMgr->IsActiveEvent(eventId);
    }

    std::optional<EventRow> RollEvent(Player* player, uint32 areaId, uint32 zoneId, int32 zoneSkill, uint64 now,
        CoAFishingEvents::Settings const& settings)
    {
        uint64 const guid = player->GetGUID().GetRawValue();
        if (!settings.enable || !PlayerState.IsReady(guid, now, settings.cooldownSeconds))
            return std::nullopt;

        std::vector<EventRow> candidates;
        bool contest = false;
        {
            std::shared_lock lock(EventsLock);
            std::vector<EventRow> const* rows = CoAFishingEventsPolicy::SelectRows(Events, areaId, zoneId);
            if (!rows)
                return std::nullopt;
            contest = CoAFishingEventsPolicy::HasActiveContest(*rows, IsGameEventActive);
            candidates = CoAFishingEventsPolicy::FilterByContest(*rows, IsGameEventActive);
        }

        float const chance = CoAFishingEventsPolicy::EffectiveChance(settings.chance, settings.contestChance, contest);
        if (!CoAFishingEventsPolicy::PityDue(PlayerState.CatchesWithoutEvent(guid), settings.pityCatches)
            && !CoAFishingEventsPolicy::RollHits(chance, frand(0.0f, 100.0f)))
            return std::nullopt;

        candidates = CoAFishingEventsPolicy::FilterBySkill(candidates, player->GetSkillValue(SKILL_FISHING), zoneSkill);
        candidates = CoAFishingEventsPolicy::FilterGiantFish(candidates, [areaId, zoneId](uint32 itemId)
            {
                return CoAFishingEvents::IsGiantFishAllowed(areaId, zoneId, itemId);
            });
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
        bobber->loot.lootOwnerGUID = player->GetGUID();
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

        if (row.rewardTokens || row.rewardRunes)
        {
            uint64 const now = GameTime::GetGameTime().count();
            PendingHostileKills.Prune(now);
            PendingHostileKills.Track(creature->GetGUID().GetRawValue(), MapKey(creature->GetMap()),
                player->GetGUID().GetRawValue(), row, now + row.durationSeconds + UNKILLED_HOSTILE_GRACE_SECONDS);
        }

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

        GameObject* pool = bobber->SummonGameObject(row.entry, bobber->GetPositionX(), bobber->GetPositionY(),
            bobber->GetPositionZ(), bobber->GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f, row.durationSeconds);
        if (!pool)
            return false;

        pool->setActive(true);
        pool->DespawnOrUnsummon(Milliseconds(row.durationSeconds * IN_MILLISECONDS));
        CoAFishingEvents::TrackPoolForGameplayTest(*pool);

        ChatHandler(player->GetSession()).PSendSysMessage("A {} appears nearby!", poolTemplate->name);
        return true;
    }

    bool RunEvent(Player* player, GameObject* bobber, EventRow const& row, uint32 areaId, uint32 zoneId)
    {
        switch (row.type)
        {
            case EventType::GiantFish:
                if (!HookGiantFish(player, bobber, row, areaId, zoneId))
                    return false;
                PayReward(player, row);
                return true;
            case EventType::HostilePull:
                return PullHostile(player, bobber, row);
            case EventType::RarePool:
                if (!RaisePool(player, bobber, row))
                    return false;
                PayReward(player, row);
                return true;
        }
        return false;
    }

    bool FishingLootContains(uint32 lootId, uint32 itemId)
    {
        LootTemplate const* loot = LootTemplates_Fishing.GetLootFor(lootId);
        if (!loot)
            return false;

        std::vector<LootStoreItem const*> items;
        loot->CollectItems(items, 0, LOOT_MODE_DEFAULT);
        return std::any_of(items.begin(), items.end(),
            [itemId](LootStoreItem const* item) { return item->itemid == itemId; });
    }

    uint32 ParentZone(uint32 zoneOrArea)
    {
        AreaTableEntry const* area = sAreaTableStore.LookupEntry(zoneOrArea);
        return area ? area->zone : 0;
    }

    char const* TemplateProblem(EventType type, uint32 entry)
    {
        switch (type)
        {
            case EventType::GiantFish:
                return sObjectMgr->GetItemTemplate(entry) ? nullptr : "item does not exist";
            case EventType::HostilePull:
                return sObjectMgr->GetCreatureTemplate(entry) ? nullptr : "creature does not exist";
            case EventType::RarePool:
            {
                GameObjectTemplate const* pool = sObjectMgr->GetGameObjectTemplate(entry);
                if (!pool)
                    return "gameobject does not exist";
                return pool->type == GAMEOBJECT_TYPE_FISHINGHOLE ? nullptr : "gameobject is not a fishing hole";
            }
        }
        return "unknown event_type";
    }

    bool GameEventExists(uint32 eventId)
    {
        GameEventMgr::GameEventDataMap const& events = sGameEventMgr->GetEventMap();
        return eventId < events.size() && events[eventId].isValid();
    }

    char const* InvalidReason(uint32 zoneOrArea, uint32 typeValue, uint32 entry, uint32 weight, uint32 durationSeconds,
        uint32 gameEvent)
    {
        if (!CoAFishingEventsPolicy::IsValidEventType(typeValue))
            return "unknown event_type";
        if (!weight)
            return "weight 0";
        if (gameEvent && !GameEventExists(gameEvent))
            return "game_event does not exist";

        EventType const type = static_cast<EventType>(typeValue);
        if (char const* problem = TemplateProblem(type, entry))
            return problem;
        if (!CoAFishingEventsPolicy::IsValidDuration(type, durationSeconds))
            return "duration_s must be 1 to 4294967 seconds";
        if (type != EventType::GiantFish)
            return nullptr;

        uint32 const parent = ParentZone(zoneOrArea);
        uint32 const lootOwner = CoAFishingEventsPolicy::ResolveLootOwner(zoneOrArea, parent,
            LootTemplates_Fishing.HaveLootFor(zoneOrArea), parent && LootTemplates_Fishing.HaveLootFor(parent));
        return FishingLootContains(lootOwner, entry) ? nullptr : "item is not in this zone's fishing loot";
    }

    class CoAFishingEventsWorldScript final : public WorldScript
    {
    public:
        CoAFishingEventsWorldScript() : WorldScript("CoAFishingEventsWorldScript",
            { WORLDHOOK_ON_STARTUP, WORLDHOOK_ON_UPDATE }) { }

        void OnStartup() override
        {
            CoAFishingEvents::Load();
        }

        void OnUpdate(uint32 diff) override
        {
            if (diff < _untilPrune)
            {
                _untilPrune -= diff;
                return;
            }

            _untilPrune = MINUTE * IN_MILLISECONDS;
            PlayerState.PruneLoggedOut(GameTime::GetGameTime().count(), CurrentSettings().cooldownSeconds);
        }

    private:
        uint32 _untilPrune = MINUTE * IN_MILLISECONDS;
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
            PlayerState.Logout(player->GetGUID().GetRawValue(), GameTime::GetGameTime().count(),
                CurrentSettings().cooldownSeconds);
        }
    };

    class CoAFishingEventsUnitScript final : public UnitScript
    {
    public:
        CoAFishingEventsUnitScript() : UnitScript("CoAFishingEventsUnitScript", true, { UNITHOOK_ON_UNIT_DEATH }) { }

        void OnUnitDeath(Unit* unit, Unit*) override
        {
            Creature* creature = unit->ToCreature();
            if (!creature || !creature->IsSummon())
                return;

            std::optional<std::pair<uint64, EventRow>> const pending =
                PendingHostileKills.Take(creature->GetGUID().GetRawValue(), MapKey(creature->GetMap()));
            if (!pending)
                return;

            Player* fisher = ObjectAccessor::FindPlayer(ObjectGuid(pending->first));
            if (fisher && fisher->IsInMap(creature) && creature->isTappedBy(fisher))
                PayReward(fisher, pending->second);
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
            Optional<uint32> durationSeconds, Optional<uint32> rewardTokens, Optional<uint32> rewardRunes)
        {
            std::optional<EventType> const type = ParseEventType(typeName);
            if (!type)
            {
                handler->SendErrorMessage("Event type must be giant, hostile or pool.", false);
                return false;
            }

            uint32 const duration = durationSeconds.value_or(0);
            if (!CoAFishingEventsPolicy::IsValidDuration(*type, duration))
            {
                handler->SendErrorMessage("Hostile and pool events need a duration of 1 to {} seconds.",
                    CoAFishingEventsPolicy::MaxDurationSeconds);
                return false;
            }

            if (char const* problem = TemplateProblem(*type, entry))
            {
                handler->SendErrorMessage("Entry {}: {}.", entry, problem);
                return false;
            }

            CoAFishingEvents::Arm(handler->GetPlayer()->GetGUID(), EventRow{ *type, entry, 1, duration,
                rewardTokens.value_or(0), rewardRunes.value_or(0) });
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
        "SELECT `zone_or_area`, `event_type`, `entry`, `weight`, `duration_s`, `reward_tokens`, `reward_runes`, "
        "`game_event` FROM `coa_fishing_event`"))
    {
        do
        {
            Field* fields = result->Fetch();
            uint32 const zoneOrArea = fields[0].Get<uint32>();
            uint32 const type = fields[1].Get<uint8>();
            uint32 const entry = fields[2].Get<uint32>();
            uint32 const weight = fields[3].Get<uint32>();
            uint32 const durationSeconds = fields[4].Get<uint32>();
            uint16 const gameEvent = fields[7].Get<uint16>();

            if (char const* reason = InvalidReason(zoneOrArea, type, entry, weight, durationSeconds, gameEvent))
            {
                LOG_ERROR("sql.sql",
                    "Table `coa_fishing_event`: zone_or_area {} event_type {} entry {} game_event {} skipped: {}",
                    zoneOrArea, type, entry, gameEvent, reason);
                continue;
            }

            events[zoneOrArea].push_back({ static_cast<EventType>(type), entry, weight, durationSeconds,
                fields[5].Get<uint32>(), fields[6].Get<uint32>(), gameEvent });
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
    uint64 const guid = player->GetGUID().GetRawValue();
    Settings const settings = CurrentSettings();

    std::optional<EventRow> event = PlayerState.TakeArmed(guid);
    if (!event)
        event = RollEvent(player, areaId, zoneId, zoneSkill, now, settings);

    if (event && RunEvent(player, bobber, *event, areaId, zoneId))
        PlayerState.Record(guid, now);
    else if (settings.enable)
        PlayerState.CountMiss(guid);
}

std::optional<CoAFishingEvents::Settings> CoAFishingEvents::SetSettingsOverride(std::optional<Settings> settings)
{
    std::lock_guard lock(SettingsOverrideLock);
    std::optional<Settings> previous = SettingsOverride;
    SettingsOverride = settings;
    return previous;
}

uint32 CoAFishingEvents::CatchesWithoutEvent(ObjectGuid player)
{
    return PlayerState.CatchesWithoutEvent(player.GetRawValue());
}

void CoAFishingEvents::Arm(ObjectGuid player, EventRow row)
{
    PlayerState.Arm(player.GetRawValue(), row);
}

bool CoAFishingEvents::IsArmed(ObjectGuid player)
{
    return PlayerState.IsArmed(player.GetRawValue());
}

void AddSC_CoAFishingEvents()
{
    new CoAFishingEventsWorldScript();
    new CoAFishingEventsPlayerScript();
    new CoAFishingEventsUnitScript();
    new CoAFishingEventsCommands();
}
