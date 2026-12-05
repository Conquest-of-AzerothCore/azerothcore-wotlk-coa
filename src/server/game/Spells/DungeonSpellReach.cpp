/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "DungeonSpellReach.h"
#include "DungeonMode.h"
#include "SpellInfo.h"
#include "Unit.h"
#include <unordered_map>

namespace
{
    std::unordered_map<uint32, DungeonSpellReach::Limit> Limits;

    DungeonSpellReach::Limit const* Find(SpellInfo const* spellInfo)
    {
        if (!spellInfo || Limits.empty())
            return nullptr;

        auto const itr = Limits.find(spellInfo->Id);
        return itr != Limits.end() ? &itr->second : nullptr;
    }
}

void DungeonSpellReach::Set(uint32 spellId, Limit const& limit)
{
    Limits[spellId] = limit;
}

SpellRangeEntry const* DungeonSpellReach::WiderRange(Unit const* caster, SpellInfo const* spellInfo)
{
    Limit const* limit = Find(spellInfo);
    if (!limit || !limit->widerRange || !caster)
        return nullptr;

    return DungeonMode::Allows(caster->FindMap(), limit->widerRangeModes) ? limit->widerRange : nullptr;
}

bool DungeonSpellReach::RequiresSight(Unit const* caster, SpellInfo const* spellInfo)
{
    Limit const* limit = Find(spellInfo);
    if (!limit || !limit->sightModes || !caster)
        return false;

    return DungeonMode::Allows(caster->FindMap(), limit->sightModes);
}
