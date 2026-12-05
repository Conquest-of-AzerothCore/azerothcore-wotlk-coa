/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionRaidEncounter.h"
#include "AscensionBattleResurrection.h"
#include "Creature.h"
#include "DataMap.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ScriptMgr.h"

#include <unordered_set>

namespace
{
constexpr char const* TrackedBossesKey = "ascension_raid_encounter_bosses";
constexpr uint32 MAP_BATTLE_ROYALE = 800;
constexpr uint32 MAP_HELYA_REVENGE = 951;
constexpr uint32 MAP_THE_ABYSS = 968;

struct TrackedBosses : DataMap::Base
{
    std::unordered_set<ObjectGuid> fighting;
};

InstanceScript const* ScriptOf(Map const* map)
{
    InstanceMap const* instanceMap = map->ToInstanceMap();
    return instanceMap ? instanceMap->GetInstanceScript() : nullptr;
}

bool TracksBosses(Map const* map)
{
    return CoAIsRaidRulesMap(map) && !ScriptOf(map);
}

bool IsBoss(Unit const* unit)
{
    Creature const* creature = unit->ToCreature();
    return creature && creature->GetCreatureTemplate()->rank == CREATURE_ELITE_WORLDBOSS;
}

bool StillFighting(Map* map, ObjectGuid const& guid)
{
    Creature* creature = map->GetCreature(guid);
    return creature && creature->IsInWorld() && creature->IsAlive() && creature->IsInCombat();
}

class ascension_raid_encounter_bosses : public UnitScript
{
public:
    ascension_raid_encounter_bosses()
        : UnitScript("ascension_raid_encounter_bosses", true, {UNITHOOK_ON_UNIT_ENTER_COMBAT}) { }

    void OnUnitEnterCombat(Unit* unit, Unit* victim) override
    {
        if (!victim || !IsBoss(unit) || !victim->GetCharmerOrOwnerPlayerOrPlayerItself())
            return;

        Map* map = unit->GetMap();
        if (!TracksBosses(map))
            return;

        TrackedBosses* tracked = map->CustomData.GetDefault<TrackedBosses>(TrackedBossesKey);
        bool const started = tracked->fighting.empty();
        tracked->fighting.insert(unit->GetGUID());
        if (started)
            Ascension::BattleResurrection::StartEncounter(map, 0);
    }
};

class ascension_raid_encounter_map : public AllMapScript
{
public:
    ascension_raid_encounter_map()
        : AllMapScript("ascension_raid_encounter_map", {ALLMAPHOOK_ON_MAP_UPDATE}) { }

    void OnMapUpdate(Map* map, uint32) override
    {
        TrackedBosses* tracked = map->CustomData.Get<TrackedBosses>(TrackedBossesKey);
        if (!tracked)
            return;

        std::erase_if(tracked->fighting, [map](ObjectGuid const& guid) { return !StillFighting(map, guid); });
        if (tracked->fighting.empty())
            map->CustomData.Erase(TrackedBossesKey);
    }
};
}

bool CoAIsRaidRulesMap(Map const* map)
{
    if (!map->IsRaid() || map->IsScriptedPrivateInstance())
        return false;

    uint32 const mapId = map->GetId();
    return mapId != MAP_BATTLE_ROYALE && mapId != MAP_HELYA_REVENGE && mapId != MAP_THE_ABYSS;
}

bool CoARaidEncounterInProgress(Map const* map)
{
    if (!CoAIsRaidRulesMap(map))
        return false;

    if (InstanceScript const* instance = ScriptOf(map))
        return instance->IsEncounterInProgress();

    TrackedBosses const* tracked = map->CustomData.Get<TrackedBosses>(TrackedBossesKey);
    return tracked && !tracked->fighting.empty();
}

void AddSC_AscensionRaidEncounter()
{
    new ascension_raid_encounter_bosses();
    new ascension_raid_encounter_map();
}
