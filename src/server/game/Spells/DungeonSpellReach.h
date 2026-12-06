/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#ifndef DUNGEON_SPELL_REACH_H
#define DUNGEON_SPELL_REACH_H

#include "DungeonModePolicy.h"
#include <algorithm>

class SpellInfo;
class Unit;
struct SpellRangeEntry;

// Dungeon spell reach corrections that hold only on some dungeon modes (DungeonMode.h). The spell keeps its shorter
// maximum for each target type, so creature AI never casts from too far away. Cast checks use the full
// range entry for their mode.
namespace DungeonSpellReach
{
    struct Limit
    {
        SpellRangeEntry const* originalRange = nullptr;
        SpellRangeEntry const* modeRange = nullptr;
        std::uint8_t rangeModes = 0;
        std::uint8_t sightModes = 0;

        SpellRangeEntry const* RangeForMode(std::uint8_t mode) const
        {
            return DungeonMode::Allows(rangeModes, mode) ? modeRange : originalRange;
        }
    };

    template<class Range>
    Range ConservativeRange(Range const& original, Range const& correction)
    {
        Range range = original;
        for (int slot = 0; slot < 2; ++slot)
            range.RangeMax[slot] = std::min(original.RangeMax[slot], correction.RangeMax[slot]);
        return range;
    }

    template<class Caster, class Target>
    int RangeSlot(Caster const* caster, Target const* target)
    {
        return target && caster->IsHostileTo(target) ? 0 : 1;
    }

    SpellRangeEntry const* Set(std::uint32_t spellId, Limit const& limit);
    SpellRangeEntry const* CastRange(Unit const* caster, SpellInfo const* spellInfo);
    bool RequiresSight(Unit const* caster, SpellInfo const* spellInfo);
}

#endif
