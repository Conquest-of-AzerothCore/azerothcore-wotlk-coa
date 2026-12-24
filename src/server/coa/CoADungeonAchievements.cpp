/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#include "Creature.h"
#include "Map.h"
#include "Player.h"
#include "ScriptMgr.h"
#include <algorithm>
#include <array>

namespace
{
constexpr uint32 VaultsMapId = 936;
constexpr uint32 OtherSideMapId = 937;
constexpr uint8 HeroicSpawnMode = 1;
constexpr uint8 MythicSpawnMode = 2;
constexpr uint32 HeroicCriteriaOffset = 10000;
constexpr uint32 MythicCriteriaOffset = 30000;

constexpr std::array<uint32, 7> VaultsCredits = {{162700, 162703, 162704, 162734, 162737, 162748, 162999}};
constexpr std::array<uint32, 7> OtherSideCredits = {{162711, 162715, 162716, 162770, 162776, 162980, 162988}};

bool IsAchievementCredit(uint32 mapId, uint32 entry)
{
    if (mapId != VaultsMapId && mapId != OtherSideMapId)
        return false;

    std::array<uint32, 7> const& credits = mapId == VaultsMapId ? VaultsCredits : OtherSideCredits;
    return std::find(credits.begin(), credits.end(), entry) != credits.end();
}

class CoADungeonAchievements final : public PlayerScript
{
public:
    CoADungeonAchievements() : PlayerScript("CoADungeonAchievements", { PLAYERHOOK_ON_CREATURE_CREDIT }) { }

    void OnPlayerCreatureCredit(Player* player, uint32 entry, Creature* creature) override
    {
        Map const* map = player->FindMap();
        if (!map || !IsAchievementCredit(map->GetId(), entry))
            return;

        if (map->GetSpawnMode() >= HeroicSpawnMode)
            Credit(player, entry + HeroicCriteriaOffset, creature);

        if (map->GetSpawnMode() >= MythicSpawnMode)
            Credit(player, entry + MythicCriteriaOffset, creature);
    }

private:
    static void Credit(Player* player, uint32 entry, Creature* creature)
    {
        player->UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_KILL_CREATURE, entry, 1, creature);
    }
};
}

void AddSC_CoADungeonAchievements()
{
    new CoADungeonAchievements();
}
