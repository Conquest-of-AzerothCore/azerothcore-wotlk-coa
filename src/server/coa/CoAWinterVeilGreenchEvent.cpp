/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "CoAWinterVeilGreench.h"
#include "AscensionClientSpellPatches.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "CommandScript.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "DBCStores.h"
#include "GameEventMgr.h"
#include "GameEventScript.h"
#include "GameTime.h"
#include "Log.h"
#include "StringFormat.h"
#include "Map.h"
#include "MapMgr.h"
#include "ObjectAccessor.h"
#include "Opcodes.h"
#include "Player.h"
#include "PlayerScript.h"
#include "WorldPacket.h"
#include <atomic>
#include <shared_mutex>
#include "TemporarySummon.h"
#include "WorldScript.h"
#include "WorldState.h"
#include <cmath>
#include <mutex>

using namespace Acore::ChatCommands;
using namespace Greench;

namespace
{
constexpr uint8 SAY_WINTER_ARRIVAL = 0;
constexpr uint32 SCHEDULE_CHECK_MS = 10000;
constexpr uint32 WORLD_STATE_LAST_DEFEAT = 20140;
constexpr std::time_t LANDING_RETRY_SECONDS = 60;
constexpr uint32 PIN_CACHE_ID = 9426000;
constexpr uint32 PIN_FLAGS = 0x10;
constexpr uint32 PIN_CHECK_MS = 1000;

std::atomic<bool>& PinShown()
{
    static std::atomic<bool> shown{false};
    return shown;
}

std::string PinPayload(Settings const& settings, bool visible)
{
    if (!visible)
        return "{\"Apply\":false,\"ID\":\"winter-veil-greench\"}";
    uint32 const zone = sMapMgr->GetZoneId(PHASEMASK_NORMAL, WorldLocation(settings.arenaMap, settings.arenaX, settings.arenaY,
        settings.arenaZ));
    return Acore::StringFormat(
        "{{\"Apply\":true,\"ZoneId\":{},\"ID\":\"winter-veil-greench\",\"Name\":\"The Abominable Greench\","
        "\"Description\":\"Winter Veil world boss: talk to Greatfather Winter, then knock the Greench out of the sky.\","
        "\"X\":{:.4f},\"Y\":{:.4f},\"Z\":{:.4f},\"TextureId\":\"elementalstorm-boss-water\",\"Scale\":0.35,\"POIFlags\":{}}}",
        zone, settings.arenaX, settings.arenaY, settings.arenaZ, PIN_FLAGS);
}

void SendPin(Player* player, std::string const& payload)
{
    WorldPacket packet(SMSG_COA_AREA_POI_PAYLOAD, 4 + payload.size() + 1);
    packet << uint32(PIN_CACHE_ID);
    packet << payload;
    player->SendDirectMessage(&packet);
}

std::mutex& ShownPinMutex()
{
    static std::mutex mutex;
    return mutex;
}

std::string& ShownPinPayload()
{
    static std::string payload;
    return payload;
}

void BroadcastPin(bool visible)
{
    std::string const payload = PinPayload(LoadSettings(), visible);
    {
        std::lock_guard lock(ShownPinMutex());
        ShownPinPayload() = visible ? payload : std::string();
    }
    PinShown() = visible;
    std::shared_lock lock(*HashMapHolder<Player>::GetLock());
    for (auto const& [guid, player] : ObjectAccessor::GetPlayers())
        if (player->IsInWorld())
            SendPin(player, payload);
}

std::string WarningText(uint32 minutes)
{
    return Acore::StringFormat("Greatfather Winter's sleigh has been spotted over Winterspring! The Abominable Greench lands in {} minutes.",
        minutes);
}

void Announce(std::string const& text)
{
    ChatHandler(nullptr).SendWorldText("{}", text);
}

ObjectGuid& LeavingGuid()
{
    static ObjectGuid guid;
    return guid;
}

std::time_t NextLanding(Settings const& settings, std::time_t now)
{
    std::time_t lastDefeat = std::time_t(sWorldState->getWorldState(WORLD_STATE_LAST_DEFEAT));
    if (lastDefeat > now)
    {
        lastDefeat = now;
        sWorldState->setWorldState(WORLD_STATE_LAST_DEFEAT, uint64(now));
    }
    return CoAGreench::NextLanding(now, lastDefeat, settings.respawnSeconds);
}

Creature* Land(Settings const& settings)
{
    if (FindActiveBoss())
        return nullptr;

    if (!sMapStore.LookupEntry(settings.arenaMap))
    {
        LOG_ERROR("scripts", "The Abominable Greench cannot land: map {} in CoA.WinterVeilGreench.Arena does not exist.", settings.arenaMap);
        return nullptr;
    }

    Map* map = sMapMgr->CreateBaseMap(settings.arenaMap);
    if (!map || map->Instanceable())
        return nullptr;

    if (!Acore::IsValidMapCoord(settings.arenaX, settings.arenaY, settings.arenaZ))
    {
        LOG_ERROR("scripts", "The Abominable Greench cannot land: CoA.WinterVeilGreench.Arena {} {} {} is outside the map.",
            settings.arenaX, settings.arenaY, settings.arenaZ);
        return nullptr;
    }

    if (!Acore::IsValidMapCoord(settings.winterX, settings.winterY, settings.winterZ, settings.winterO))
    {
        LOG_ERROR("scripts", "The Abominable Greench cannot land: CoA.WinterVeilGreench.GreatfatherWinter {} {} {} {} is outside the map.",
            settings.winterX, settings.winterY, settings.winterZ, settings.winterO);
        return nullptr;
    }

    map->LoadGrid(settings.arenaX, settings.arenaY);
    Position const pos(settings.arenaX, settings.arenaY, settings.arenaZ, settings.arenaO);
    TempSummon* boss = map->SummonCreature(NPC_GREENCH, pos);
    if (!boss)
        return nullptr;

    boss->setActive(true);
    float x = settings.winterX;
    float y = settings.winterY;
    float z = settings.winterZ;
    boss->UpdateGroundPositionZ(x, y, z);
    Creature* winter = boss->SummonCreature(NPC_GREATFATHER_WINTER, x, y, z, settings.winterO, TEMPSUMMON_MANUAL_DESPAWN);
    if (!winter)
    {
        LOG_ERROR("scripts", "The Abominable Greench did not land: Greatfather Winter could not be summoned.");
        boss->DespawnOrUnsummon();
        return nullptr;
    }
    if (winter->AI())
        winter->AI()->Talk(SAY_WINTER_ARRIVAL);

    Announce("The Abominable Greench has landed in Winterspring!");
    BroadcastPin(true);
    LOG_INFO("scripts", "The Abominable Greench landed at map {} ({}, {}, {}).", settings.arenaMap, settings.arenaX,
        settings.arenaY, settings.arenaZ);
    return boss;
}
}

void Greench::RecordDefeat()
{
    sWorldState->setWorldState(WORLD_STATE_LAST_DEFEAT, uint64(GameTime::GetGameTime().count()));
}

Creature* Greench::FindActiveBoss()
{
    ActiveBoss const active = Active().Get();
    if (!active.guid)
        return nullptr;
    Map* map = sMapMgr->FindBaseNonInstanceMap(active.mapId);
    Creature* boss = map ? map->GetCreature(active.guid) : nullptr;
    return boss && boss->IsInWorld() && boss->IsAlive() ? boss : nullptr;
}

class winter_veil_greench_schedule : public WorldScript
{
public:
    winter_veil_greench_schedule() : WorldScript("winter_veil_greench_schedule") { }

    void OnUpdate(uint32 diff) override
    {
        _pinTimer += diff;
        if (_pinTimer >= PIN_CHECK_MS)
        {
            _pinTimer = 0;
            if (PinShown() && !FindActiveBoss())
                BroadcastPin(false);
        }

        _timer += diff;
        if (_timer < SCHEDULE_CHECK_MS)
            return;
        _timer = 0;

        Settings const settings = LoadSettings();
        bool const mayLand = CoAGreench::MayLand(settings.enabled,
            sGameEventMgr->IsActiveEvent(GAME_EVENT_WINTER_VEIL));
        Creature* boss = FindActiveBoss();
        if (LeavingGuid())
        {
            if (boss && boss->GetGUID() == LeavingGuid() && boss->AI())
            {
                boss->AI()->DoAction(ACTION_FLY_AWAY);
                return;
            }
            LeavingGuid().Clear();
        }
        if (!mayLand || boss)
            return;

        std::time_t const now = std::time_t(GameTime::GetGameTime().count());
        std::time_t const landing = NextLanding(settings, now);
        if (now >= landing)
        {
            if (now >= _retryAt && !Land(settings))
                _retryAt = now + LANDING_RETRY_SECONDS;
            return;
        }
        if (now >= CoAGreench::AnnounceTime(landing, settings.warningMinutes) && landing != _announcedLanding)
        {
            _announcedLanding = landing;
            Announce(WarningText(uint32((landing - now + 59) / 60)));
        }
    }

private:
    uint32 _timer = 0;
    uint32 _pinTimer = 0;
    std::time_t _announcedLanding = 0;
    std::time_t _retryAt = 0;
};

class winter_veil_greench_event : public GameEventScript
{
public:
    winter_veil_greench_event() : GameEventScript("winter_veil_greench_event",
        { GAMEEVENTHOOK_ON_START, GAMEEVENTHOOK_ON_STOP }) { }

    void OnStart(uint16 eventId) override
    {
        if (eventId != GAME_EVENT_WINTER_VEIL)
            return;
        if (Creature* boss = FindActiveBoss())
            if (boss->GetGUID() == LeavingGuid() && boss->AI())
                boss->AI()->DoAction(ACTION_STAY);
        LeavingGuid().Clear();
    }

    void OnStop(uint16 eventId) override
    {
        if (eventId != GAME_EVENT_WINTER_VEIL)
            return;
        Creature* boss = FindActiveBoss();
        LeavingGuid() = boss ? boss->GetGUID() : ObjectGuid::Empty;
    }
};

class winter_veil_greench_commands : public CommandScript
{
public:
    winter_veil_greench_commands() : CommandScript("winter_veil_greench_commands") { }

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable tuneTable =
        {
            { "minplayers", HandleTuneMinPlayers, SEC_GAMEMASTER, Console::Yes },
            { "melee",      HandleTuneMelee,      SEC_GAMEMASTER, Console::Yes },
            { "respawn",    HandleTuneRespawn,    SEC_GAMEMASTER, Console::Yes },
            { "spells",     HandleTuneSpells,     SEC_GAMEMASTER, Console::Yes },
            { "return",     HandleTuneReturn,     SEC_GAMEMASTER, Console::Yes },
            { "enable",     HandleTuneEnable,     SEC_GAMEMASTER, Console::Yes },
            { "gift",       HandleTuneGift,       SEC_GAMEMASTER, Console::Yes },
        };
        static ChatCommandTable greenchTable =
        {
            { "start",   HandleStart,   SEC_GAMEMASTER, Console::Yes },
            { "status",  HandleStatus,  SEC_GAMEMASTER, Console::Yes },
            { "despawn", HandleDespawn, SEC_GAMEMASTER, Console::Yes },
            { "tune",    tuneTable },
            { "swoop",   HandleSwoop,   SEC_GAMEMASTER, Console::Yes },
            { "crash",   HandleCrash,   SEC_GAMEMASTER, Console::Yes },
            { "pull",    HandlePull,    SEC_GAMEMASTER, Console::Yes },
            { "surrender", HandleSurrender, SEC_GAMEMASTER, Console::Yes },
        };
        static ChatCommandTable commandTable =
        {
            { "greench", greenchTable },
        };
        return commandTable;
    }

    static bool HandleStart(ChatHandler* handler)
    {
        if (FindActiveBoss())
        {
            handler->SendSysMessage("The Greench is already in Winterspring.");
            return true;
        }
        if (!Land(LoadSettings()))
        {
            handler->SendErrorMessage("The Greench could not land.");
            return false;
        }
        handler->SendSysMessage("The Greench has landed.");
        return true;
    }

    static bool HandleStatus(ChatHandler* handler)
    {
        Settings const settings = LoadSettings();
        std::time_t const now = std::time_t(GameTime::GetGameTime().count());
        std::time_t const landing = NextLanding(settings, now);
        handler->PSendSysMessage("Greench: {} | Winter Veil {} | next landing in {} minutes | minimum players {}.",
            settings.enabled ? "enabled" : "disabled",
            sGameEventMgr->IsActiveEvent(GAME_EVENT_WINTER_VEIL) ? "active" : "inactive",
            uint32((std::max(landing, now) - now + 59) / 60), settings.minPlayers);
        if (Creature* boss = FindActiveBoss())
            handler->PSendSysMessage("Active Greench: phase {}, health {}/{} ({:.1f}%).", boss->AI()->GetData(DATA_PHASE),
                boss->GetHealth(), boss->GetMaxHealth(), boss->GetHealthPct());
        else
            handler->SendSysMessage("No Greench is active.");
        return true;
    }

    static bool HandleDespawn(ChatHandler* handler)
    {
        Creature* boss = FindActiveBoss();
        if (!boss)
        {
            handler->SendSysMessage("No Greench is active.");
            return true;
        }
        boss->AI()->DoAction(ACTION_DESPAWN);
        RecordDefeat();
        handler->SendSysMessage("The Greench has left.");
        return true;
    }

    static bool HandleTuneMinPlayers(ChatHandler* handler, uint32 minPlayers)
    {
        MinPlayersOverride() = minPlayers;
        handler->PSendSysMessage("Greench minimum players: {}.", LoadSettings().minPlayers);
        return true;
    }

    static bool HandleTuneMelee(ChatHandler* handler, uint32 pct)
    {
        pct = CoAGreench::ClampTunePct(pct);
        MeleeDamagePct() = pct;
        handler->PSendSysMessage("Greench melee damage: {}%.", pct);
        return true;
    }

    static bool HandleTuneSpells(ChatHandler* handler, uint32 pct)
    {
        pct = CoAGreench::ClampTunePct(pct);
        SpellDamagePct() = pct;
        handler->PSendSysMessage("Greench spell damage: {}%.", pct);
        return true;
    }

    static bool HandleTuneRespawn(ChatHandler* handler, uint32 seconds)
    {
        ClearRespawnSecondsOverride() = seconds;
        handler->PSendSysMessage("Creatures around the arena respawn {} seconds after the Greench is gone.",
            LoadSettings().clearRespawnSeconds);
        return true;
    }

    static bool HandleTuneReturn(ChatHandler* handler, uint32 seconds)
    {
        RespawnSecondsOverride() = std::min<uint32>(seconds, DAY);
        handler->PSendSysMessage("The Greench lands again {} seconds after a defeat.", LoadSettings().respawnSeconds);
        return true;
    }

    static bool HandleTuneEnable(ChatHandler* handler, bool enable)
    {
        EnabledOverride() = enable;
        handler->PSendSysMessage("The Greench stays in Winterspring during Winter Veil: {}.",
            LoadSettings().enabled ? "yes" : "no");
        return true;
    }

    static bool HandleTuneGift(ChatHandler* handler, Optional<uint32> days, Optional<uint32> hours)
    {
        if (days)
            GiftPeriodOverride() = CoAGreench::GiftPeriodSeconds(*days, hours.value_or(0));
        else
            GiftPeriodOverride().reset();

        int64 const seconds = LoadSettings().giftPeriodSeconds;
        if (seconds)
            handler->PSendSysMessage("Each character can earn the Greench's gift once every {} hours.", seconds / HOUR);
        else
            handler->PSendSysMessage("The Greench's gift has no lockout.");
        return true;
    }

    static bool HandleSwoop(ChatHandler* handler)
    {
        Creature* boss = FlyingBoss(handler);
        if (!boss)
            return false;
        boss->AI()->DoAction(ACTION_SWOOP_START);
        if (!boss->AI()->GetData(DATA_SWOOPING))
        {
            handler->SendErrorMessage("The sleigh cannot swoop right now.");
            return false;
        }
        handler->SendSysMessage("The sleigh swoops low.");
        return true;
    }

    static bool HandlePull(ChatHandler* handler)
    {
        Creature* boss = FindActiveBoss();
        if (!boss || !boss->AI())
        {
            handler->SendErrorMessage("No Greench is active.");
            return false;
        }
        if (boss->AI()->GetData(DATA_PHASE) != PHASE_PATROL)
        {
            handler->SendErrorMessage("The Greench can only be pulled while he circles the arena before the fight.");
            return false;
        }
        boss->AI()->DoAction(ACTION_ALLOW_PULL);
        handler->SendSysMessage("The Greench can be pulled.");
        return true;
    }

    static bool HandleCrash(ChatHandler* handler)
    {
        Creature* boss = FlyingBoss(handler);
        if (!boss)
            return false;
        boss->AI()->DoAction(ACTION_FORCE_CRASH);
        handler->SendSysMessage("The sleigh crashes.");
        return true;
    }

    static bool HandleSurrender(ChatHandler* handler)
    {
        Creature* boss = FindActiveBoss();
        uint32 const phase = boss && boss->AI() ? boss->AI()->GetData(DATA_PHASE) : PHASE_DONE;
        if (phase == PHASE_PATROL || phase == PHASE_DONE)
        {
            handler->SendErrorMessage("No Greench is in a fight.");
            return false;
        }
        boss->AI()->DoAction(ACTION_FORCE_SURRENDER);
        handler->SendSysMessage("The Greench surrenders.");
        return true;
    }

private:
    static Creature* FlyingBoss(ChatHandler* handler)
    {
        Creature* boss = FindActiveBoss();
        if (!boss || !boss->AI() || boss->AI()->GetData(DATA_PHASE) != PHASE_SLEIGH)
        {
            handler->SendErrorMessage("The Greench is not in the air.");
            return nullptr;
        }
        return boss;
    }
};

class winter_veil_greench_pin : public PlayerScript
{
public:
    winter_veil_greench_pin() : PlayerScript("winter_veil_greench_pin", { PLAYERHOOK_ON_LOGIN }) { }

    void OnPlayerLogin(Player* player) override
    {
        std::string payload;
        {
            std::lock_guard lock(ShownPinMutex());
            payload = ShownPinPayload();
        }
        if (!payload.empty())
            SendPin(player, payload);
    }
};

class winter_veil_greench_map_leave : public PlayerScript
{
public:
    winter_veil_greench_map_leave() : PlayerScript("winter_veil_greench_map_leave", { PLAYERHOOK_ON_MAP_CHANGED }) { }

    void OnPlayerMapChanged(Player* player) override
    {
        Creature* boss = FindActiveBoss();
        if (boss && boss->GetMapId() == player->GetMapId())
            return;
        for (uint32 spell : { SPELL_AVALANCHE, SPELL_GIFT_WRAP, SPELL_HEART_SHRINK, SPELL_COAL_DUST })
            player->RemoveAurasDueToSpell(spell);
    }
};

void AddSC_CoAWinterVeilGreench()
{
    for (uint32 item : { ITEM_CANDY_CANE_LASSO, ITEM_RETURNED_PRESENT, ITEM_LITTLE_GREENCH,
        ITEM_RED_CHRISTMAS_VESTMENTS, ITEM_GREEN_CHRISTMAS_VESTMENTS })
        Ascension::ClientItemPatches::Instance().Register(item);
    new winter_veil_greench_schedule();
    new winter_veil_greench_event();
    new winter_veil_greench_pin();
    new winter_veil_greench_map_leave();
    new winter_veil_greench_commands();
}
