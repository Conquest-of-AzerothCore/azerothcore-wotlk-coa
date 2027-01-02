/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef AZEROTHCORE_WORLD_BOSS_KILL_H
#define AZEROTHCORE_WORLD_BOSS_KILL_H

#include "DatabaseEnv.h"
#include "Map.h"
#include "ObjectGuid.h"
#include <vector>

// Opt-in for a single persistent boss per instance. Only Unit::Kill opens the
// transaction, so forced despawns and ordinary respawn updates stay independent.
struct WorldBossKill : DataMap::Base
{
    static constexpr char const* Key = "CoA.WorldBossKill";
    uint32 spawnId = 0;
    bool couldReset = false;
    CharacterDatabaseTransaction transaction;
    std::vector<ObjectGuid> players;

    void Commit(Map* map, uint32 bossEntry);

    static WorldBossKill* Find(Map* map, uint32 spawn)
    {
        if (!spawn || !map || !map->IsRaid())
            return nullptr;
        auto* kill = map->CustomData.Get<WorldBossKill>(Key);
        return kill && kill->spawnId == spawn ? kill : nullptr;
    }
};

#endif
