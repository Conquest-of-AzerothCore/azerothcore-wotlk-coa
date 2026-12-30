/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#include "AllCreatureScript.h"
#include "Creature.h"
#include "DatabaseEnv.h"
#include "DungeonHealth.h"
#include "Field.h"
#include "Log.h"
#include "Map.h"
#include "QueryResult.h"
#include "TemporarySummon.h"
#include "WorldScript.h"
#include <set>
#include <tuple>

namespace
{
    std::set<std::tuple<uint32, uint8, uint32>> authoredHealth;

    bool SummonedByCreature(Creature const* creature)
    {
        TempSummon const* summon = creature->ToTempSummon();
        if (!summon || summon->GetSummonerGUID().IsPlayer())
            return false;
        Unit const* summoner = summon->GetSummonerUnit();
        return !summoner || (!summoner->IsControlledByPlayer() && !summoner->GetCharmerOrOwnerPlayerOrPlayerItself());
    }

    class CoADungeonSummonHealthWorld final : public WorldScript
    {
    public:
        CoADungeonSummonHealthWorld() : WorldScript("CoADungeonSummonHealthWorld", {WORLDHOOK_ON_STARTUP}) { }

        void OnStartup() override
        {
            authoredHealth.clear();
            if (QueryResult result = WorldDatabase.Query(
                "SELECT map_id, difficulty, creature_entry FROM coa_dungeon_health WHERE difficulty IN (1, 2)"))
            {
                do
                {
                    Field* fields = result->Fetch();
                    authoredHealth.insert({fields[0].Get<uint32>(), fields[1].Get<uint8>(), fields[2].Get<uint32>()});
                } while (result->NextRow());
            }
            LOG_INFO("server.loading", ">> Loaded {} dungeon health targets for creature summons", authoredHealth.size());
        }
    };

    class CoADungeonSummonHealth final : public AllCreatureScript
    {
    public:
        CoADungeonSummonHealth() : AllCreatureScript("CoADungeonSummonHealth") { }

        void OnCreatureSelectLevel(CreatureTemplate const* cInfo, Creature* creature) override
        {
            Map const* map = creature->FindMap();
            if (!map || !DungeonHealth::IsVanillaDungeon(map->GetId()))
                return;
            uint8 const difficulty = uint8(map->GetSpawnMode());
            if (difficulty != 1 && difficulty != 2)
                return;
            if (creature->IsPet() || creature->IsTotem() || creature->IsTrigger() || !SummonedByCreature(creature))
                return;
            if (!cInfo || cInfo->Entry != creature->GetEntry() || cInfo->DifficultyEntry[0] || cInfo->DifficultyEntry[1])
                return;
            if (authoredHealth.count({map->GetId(), difficulty, creature->GetEntry()})
                || (difficulty == 2 && authoredHealth.count({map->GetId(), uint8(1), creature->GetEntry()})))
                return;

            double const multiplier = difficulty == 1 ? 2.33 : 2.33 * DungeonHealth::MythicFromHeroic(
                cInfo->rank == CREATURE_ELITE_WORLDBOSS);
            uint32 const health = DungeonHealth::Scale(creature->GetCreateHealth(), multiplier);
            creature->SetCreateHealth(health);
            creature->SetStatFlatModifier(UNIT_MOD_HEALTH, BASE_VALUE, float(health));
            creature->SetMaxHealth(health);
            creature->SetHealth(health);
            creature->ResetPlayerDamageReq();
        }
    };
}

void AddSC_CoADungeonSummonHealth()
{
    new CoADungeonSummonHealthWorld();
    new CoADungeonSummonHealth();
}
