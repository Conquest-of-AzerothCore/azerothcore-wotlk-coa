/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef DUNGEON_MODE_H
#define DUNGEON_MODE_H

#include "DungeonModePolicy.h"

class Map;

namespace DungeonMode
{
    std::uint8_t Of(Map const* map);
    bool Allows(Map const* map, std::uint8_t modes);
}

#endif
