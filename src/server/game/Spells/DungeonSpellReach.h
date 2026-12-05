/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#ifndef DUNGEON_SPELL_REACH_H
#define DUNGEON_SPELL_REACH_H

#include "Define.h"

class SpellInfo;
class Unit;
struct SpellRangeEntry;

// Dungeon spell reach corrections that hold only on some dungeon modes (DungeonMode.h). The spell keeps its shorter
// range, so creature AI never casts from too far away; the longer range and the line of sight requirement are applied
// here, per cast, on the modes that ask for them.
namespace DungeonSpellReach
{
    struct Limit
    {
        SpellRangeEntry const* widerRange = nullptr;
        uint8 widerRangeModes = 0;
        uint8 sightModes = 0;
    };

    void Set(uint32 spellId, Limit const& limit);
    SpellRangeEntry const* WiderRange(Unit const* caster, SpellInfo const* spellInfo);
    bool RequiresSight(Unit const* caster, SpellInfo const* spellInfo);
}

#endif
