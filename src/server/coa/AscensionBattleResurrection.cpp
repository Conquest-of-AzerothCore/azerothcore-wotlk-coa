/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionBattleResurrection.h"
#include "AscensionBattleResurrectionWorldStates.h"
#include "AscensionRaidEncounter.h"
#include "Chat.h"
#include "DataMap.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "StringFormat.h"
#include "WorldStatePackets.h"
#include <map>
#include <mutex>
#include <string>
#include <utility>

namespace
{
using namespace Ascension::BattleResurrection;

constexpr char const* BudgetKey = "AscensionBattleResurrection";
constexpr char const* NoChargesMessage = "No battle resurrections left.";
constexpr uint32 WorldStateCounterShown = 6000;
constexpr uint32 WorldStateChargesLeft = 6001;

std::mutex& OverridesLock()
{
    static std::mutex lock;
    return lock;
}

std::map<std::pair<uint32, uint32>, uint32>& Overrides()
{
    static std::map<std::pair<uint32, uint32>, uint32> overrides;
    return overrides;
}

struct InstanceBudget final : DataMap::Base
{
    Budget budget;
    bool mythicPlus = false;
    bool counterShown = false;
};

void SendCounter(Player* player, InstanceBudget const* state)
{
    bool const shown = state && state->counterShown;
    player->SendUpdateWorldState(WorldStateCounterShown, shown ? 1 : 0);
    if (shown)
        player->SendUpdateWorldState(WorldStateChargesLeft, state->budget.Remaining());
}

void SendCounter(Map* map, InstanceBudget const* state)
{
    map->DoForAllPlayers([state](Player* player) { SendCounter(player, state); });
}

bool IsBattleResurrection(Spell const* spell)
{
    SpellInfo const* info = spell->GetSpellInfo();
    return !spell->IsTriggered() && spell->GetCaster()->IsPlayer()
        && (info->HasEffect(SPELL_EFFECT_RESURRECT) || info->HasEffect(SPELL_EFFECT_RESURRECT_NEW));
}

InstanceBudget* ActiveBudget(Unit const* caster)
{
    if (!caster->IsInCombat())
        return nullptr;

    Map* map = caster->GetMap();
    InstanceBudget* state = map->CustomData.Get<InstanceBudget>(BudgetKey);
    if (!state || state->mythicPlus)
        return state;

    return CoARaidEncounterInProgress(map) ? state : nullptr;
}

class AscensionBattleResurrectionEncounters final : public GlobalScript
{
public:
    AscensionBattleResurrectionEncounters() : GlobalScript("AscensionBattleResurrectionEncounters",
        {GLOBALHOOK_ON_BEFORE_SET_BOSS_STATE}) { }

    void OnBeforeSetBossState(uint32 bossId, EncounterState newState, EncounterState oldState, Map* instance) override
    {
        if (newState != IN_PROGRESS || oldState == IN_PROGRESS || !CoAIsRaidRulesMap(instance)
            || CoARaidEncounterInProgress(instance))
            return;

        StartEncounter(instance, bossId);
    }
};

class AscensionBattleResurrectionSpells final : public AllSpellScript
{
public:
    AscensionBattleResurrectionSpells() : AllSpellScript("AscensionBattleResurrectionSpells",
        {ALLSPELLHOOK_ON_SPELL_CHECK_CAST, ALLSPELLHOOK_ON_CAST}) { }

    void OnSpellCheckCast(Spell* spell, bool, SpellCastResult& result) override
    {
        if (result != SPELL_CAST_OK || !IsBattleResurrection(spell))
            return;

        InstanceBudget const* state = ActiveBudget(spell->GetCaster());
        if (!state || state->budget.Available())
            return;

        result = SPELL_FAILED_DONT_REPORT;
        ChatHandler(spell->GetCaster()->ToPlayer()->GetSession()).SendNotification(NoChargesMessage);
    }

    void OnSpellCast(Spell* spell, Unit* caster, SpellInfo const*, bool) override
    {
        if (!IsBattleResurrection(spell))
            return;

        InstanceBudget* state = ActiveBudget(caster);
        if (!state || !state->budget.Consume())
            return;

        if (state->counterShown)
            SendCounter(caster->GetMap(), state);

        std::string const text = Acore::StringFormat("{} used a battle resurrection: {} of {} left.",
            caster->GetName(), state->budget.Remaining(), state->budget.Total());
        caster->GetMap()->DoForAllPlayers([&text](Player* player)
        {
            ChatHandler(player->GetSession()).SendNotification(text);
        });
    }
};

class AscensionBattleResurrectionCounterMap final : public AllMapScript
{
public:
    AscensionBattleResurrectionCounterMap() : AllMapScript("AscensionBattleResurrectionCounterMap",
        {ALLMAPHOOK_ON_MAP_UPDATE}) { }

    void OnMapUpdate(Map* map, uint32) override
    {
        InstanceBudget* state = map->CustomData.Get<InstanceBudget>(BudgetKey);
        if (!state || !state->counterShown || CoARaidEncounterInProgress(map))
            return;

        state->counterShown = false;
        SendCounter(map, state);
    }
};

class AscensionBattleResurrectionCounterPlayer final : public PlayerScript
{
public:
    AscensionBattleResurrectionCounterPlayer() : PlayerScript("AscensionBattleResurrectionCounterPlayer",
        {PLAYERHOOK_ON_UPDATE_ZONE}) { }

    void OnPlayerUpdateZone(Player* player, uint32, uint32) override
    {
        Map* map = player->FindMap();
        SendCounter(player, map ? map->CustomData.Get<InstanceBudget>(BudgetKey) : nullptr);
    }
};
}

void AscensionBattleResurrectionWorldStates::Fill(Player* player, WorldPackets::WorldState::InitWorldStates& packet)
{
    Map* map = player->FindMap();
    InstanceBudget const* state = map ? map->CustomData.Get<InstanceBudget>(BudgetKey) : nullptr;
    if (!state || !state->counterShown)
        return;

    packet.Worldstates.emplace_back(WorldStateCounterShown, 1);
    packet.Worldstates.emplace_back(WorldStateChargesLeft, state->budget.Remaining());
}

void Ascension::BattleResurrection::SetEncounterCharges(uint32 mapId, uint32 bossId, uint32 charges)
{
    std::lock_guard<std::mutex> guard(OverridesLock());
    Overrides()[{mapId, bossId}] = charges;
}

uint32 Ascension::BattleResurrection::EncounterCharges(uint32 mapId, uint32 bossId, uint32 players)
{
    std::lock_guard<std::mutex> guard(OverridesLock());
    auto const found = Overrides().find({mapId, bossId});
    return found != Overrides().end() ? found->second : RaidCharges(players);
}

void Ascension::BattleResurrection::StartMythicPlusRun(Map* map)
{
    InstanceBudget* state = map->CustomData.GetDefault<InstanceBudget>(BudgetKey);
    state->mythicPlus = true;
    state->budget.Start(MythicPlusCharges);
}

void Ascension::BattleResurrection::StartEncounter(Map* map, uint32 bossId)
{
    InstanceBudget* state = map->CustomData.GetDefault<InstanceBudget>(BudgetKey);
    if (state->mythicPlus)
        return;

    state->budget.Start(EncounterCharges(map->GetId(), bossId, map->GetPlayersCountExceptGMs()));
    state->counterShown = true;
    SendCounter(map, state);
}

void AddSC_AscensionBattleResurrection()
{
    new AscensionBattleResurrectionEncounters();
    new AscensionBattleResurrectionSpells();
    new AscensionBattleResurrectionCounterMap();
    new AscensionBattleResurrectionCounterPlayer();
}
