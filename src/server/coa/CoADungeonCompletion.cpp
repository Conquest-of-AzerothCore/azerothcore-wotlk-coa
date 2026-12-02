/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#include "CoADungeonCompletion.h"
#include "GameTime.h"
#include "GlobalScript.h"
#include "Log.h"
#include "Map.h"
#include "Player.h"
#include "PlayerScript.h"
#include "UnitScript.h"

namespace
{
constexpr Milliseconds CompletedCombatQuietTime = 3s;
std::string const CompletedMapKey = "CoADungeonCompleted";
std::string const CompletedPlayerKey = "CoADungeonCompletedCombat";

struct CompletedMapMarker : DataMap::Base
{
};

struct CompletedCombatState : DataMap::Base
{
    Milliseconds lastActivity = 0ms;
};

bool IsCompletedDungeon(Map* map)
{
    return map && map->IsNonRaidDungeon() && map->CustomData.Get<CompletedMapMarker>(CompletedMapKey);
}

void MarkCompletedCombat(Player* player)
{
    CompletedCombatState* state = player->CustomData.GetDefault<CompletedCombatState>(CompletedPlayerKey);
    if (state->lastActivity == 0ms)
        state->lastActivity = GameTime::GetGameTimeMS();
}

void NoteCombatActivity(Unit* unit)
{
    Player* player = unit ? unit->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
    if (!player)
        return;

    if (CompletedCombatState* state = player->CustomData.Get<CompletedCombatState>(CompletedPlayerKey))
        state->lastActivity = GameTime::GetGameTimeMS();
}
}

void CoAResurrectDeadPlayers(Map* map)
{
    if (!map)
        return;
    map->DoForAllPlayers([map](Player* player)
    {
        if (player->IsAlive() || !player->IsInWorld())
            return;
        player->ResurrectPlayer(1.0f);
        player->SpawnCorpseBones();
        LOG_INFO("module", "Dungeon complete: {} resurrected on map {} instance {}", player->GetName(), map->GetId(),
            map->GetInstanceId());
    });
}

class CoADungeonCompletion final : public GlobalScript
{
public:
    CoADungeonCompletion() : GlobalScript("CoADungeonCompletion", { GLOBALHOOK_ON_AFTER_UPDATE_ENCOUNTER_STATE }) { }

    void OnAfterUpdateEncounterState(Map* map, EncounterCreditType, uint32, Unit*, Difficulty,
        std::list<DungeonEncounter const*> const*, uint32 dungeonCompleted, bool) override
    {
        if (!dungeonCompleted || !map || !map->IsNonRaidDungeon())
            return;

        CoAResurrectDeadPlayers(map);
        map->CustomData.GetDefault<CompletedMapMarker>(CompletedMapKey);
        map->DoForAllPlayers([](Player* player) { MarkCompletedCombat(player); });
    }
};

class CoADungeonCompletedCombatActivity final : public UnitScript
{
public:
    CoADungeonCompletedCombatActivity()
        : UnitScript("CoADungeonCompletedCombatActivity", true, { UNITHOOK_ON_DAMAGE }) { }

    void OnDamage(Unit* attacker, Unit* victim, uint32&) override
    {
        NoteCombatActivity(attacker);
        NoteCombatActivity(victim);
    }
};

class CoADungeonCompletedCombat final : public PlayerScript
{
public:
    CoADungeonCompletedCombat() : PlayerScript("CoADungeonCompletedCombat", { PLAYERHOOK_ON_UPDATE }) { }

    void OnPlayerUpdate(Player* player, uint32) override
    {
        bool const inCompletedDungeon = IsCompletedDungeon(player->FindMap());
        CompletedCombatState* state = player->CustomData.Get<CompletedCombatState>(CompletedPlayerKey);
        if (!state)
        {
            if (!inCompletedDungeon)
                return;
            MarkCompletedCombat(player);
            state = player->CustomData.Get<CompletedCombatState>(CompletedPlayerKey);
        }

        Milliseconds const now = GameTime::GetGameTimeMS();
        if (!player->IsInCombat())
        {
            if (!inCompletedDungeon)
                player->CustomData.Erase(CompletedPlayerKey);
            else
                state->lastActivity = now;
            return;
        }

        if (now - state->lastActivity < CompletedCombatQuietTime)
            return;

        player->CombatStopWithPets();
        state->lastActivity = now;
    }
};

void AddSC_CoADungeonCompletion()
{
    new CoADungeonCompletion();
    new CoADungeonCompletedCombatActivity();
    new CoADungeonCompletedCombat();
}
