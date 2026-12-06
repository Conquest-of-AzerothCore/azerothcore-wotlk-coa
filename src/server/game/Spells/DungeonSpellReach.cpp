/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "DungeonSpellReach.h"
#include "DBCStructure.h"
#include "DungeonMode.h"
#include "SpellInfo.h"
#include "Unit.h"
#include <unordered_map>

namespace
{
    struct Entry
    {
        DungeonSpellReach::Limit limit;
        SpellRangeEntry aiRange;
    };

    std::unordered_map<uint32, Entry> Limits;

    DungeonSpellReach::Limit const* Find(SpellInfo const* spellInfo)
    {
        if (!spellInfo || Limits.empty())
            return nullptr;

        auto const itr = Limits.find(spellInfo->Id);
        return itr != Limits.end() ? &itr->second.limit : nullptr;
    }
}

SpellRangeEntry const* DungeonSpellReach::Set(uint32 spellId, Limit const& limit)
{
    Entry& entry = Limits[spellId];
    entry.limit = limit;
    if (!limit.modeRange)
        return nullptr;

    entry.aiRange = ConservativeRange(*limit.originalRange, *limit.modeRange);
    return &entry.aiRange;
}

SpellRangeEntry const* DungeonSpellReach::CastRange(Unit const* caster, SpellInfo const* spellInfo)
{
    Limit const* limit = Find(spellInfo);
    if (!limit || !limit->modeRange || !caster)
        return nullptr;

    return limit->RangeForMode(DungeonMode::Of(caster->FindMap()));
}

bool DungeonSpellReach::RequiresSight(Unit const* caster, SpellInfo const* spellInfo)
{
    Limit const* limit = Find(spellInfo);
    if (!limit || !limit->sightModes || !caster)
        return false;

    return DungeonMode::Allows(caster->FindMap(), limit->sightModes);
}
