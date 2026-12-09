/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#include "DatabaseEnv.h"
#include "Field.h"
#include "Log.h"
#include "Map.h"
#include "Pet.h"
#include "PetScript.h"
#include "QueryResult.h"
#include "WorldScript.h"
#include <map>
#include <tuple>

namespace
{
    std::map<std::tuple<uint32, uint8, uint32>, uint32> petHealth;

    class CoADungeonPetHealthWorld final : public WorldScript
    {
    public:
        CoADungeonPetHealthWorld() : WorldScript("CoADungeonPetHealthWorld", {WORLDHOOK_ON_STARTUP}) { }

        void OnStartup() override
        {
            petHealth.clear();
            if (QueryResult result = WorldDatabase.Query(
                "SELECT map_id, difficulty, creature_entry, max_health FROM coa_dungeon_health WHERE difficulty IN (1, 2)"))
            {
                do
                {
                    Field* fields = result->Fetch();
                    petHealth[{fields[0].Get<uint32>(), fields[1].Get<uint8>(), fields[2].Get<uint32>()}] =
                        fields[3].Get<uint32>();
                } while (result->NextRow());
            }
            LOG_INFO("server.loading", ">> Loaded {} dungeon health targets for creature-owned pets", petHealth.size());
        }
    };

    class CoADungeonPetHealth final : public PetScript
    {
    public:
        CoADungeonPetHealth() : PetScript("CoADungeonPetHealth", {PETHOOK_ON_INIT_STATS_FOR_LEVEL}) { }

        void OnInitStatsForLevel(Guardian* guardian, uint8) override
        {
            Unit* owner = guardian->GetOwner();
            if (!owner || owner->GetCharmerOrOwnerPlayerOrPlayerItself() || !guardian->GetMap())
                return;
            auto const it = petHealth.find({guardian->GetMapId(), uint8(guardian->GetMap()->GetSpawnMode()),
                guardian->GetEntry()});
            if (it == petHealth.end() || !it->second)
                return;
            guardian->SetCreateHealth(it->second);
            guardian->SetStatFlatModifier(UNIT_MOD_HEALTH, BASE_VALUE, float(it->second));
        }
    };
}

void AddSC_CoADungeonPetHealth()
{
    new CoADungeonPetHealthWorld();
    new CoADungeonPetHealth();
}
