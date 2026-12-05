/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "DungeonMode.h"
#include "Map.h"

std::uint8_t DungeonMode::Of(Map const* map)
{
    if (!map)
        return Normal;

    return Of(map->IsNonRaidDungeon(), map->GetSpawnMode(), map->IsScriptedPrivateInstance());
}

bool DungeonMode::Allows(Map const* map, std::uint8_t modes)
{
    return CoversAll(modes) || Allows(modes, Of(map));
}
