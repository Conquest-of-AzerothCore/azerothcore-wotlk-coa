/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#pragma once

#include "CellImpl.h"
#include "DynamicObject.h"
#include "GameTime.h"
#include "GridDefines.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Map.h"
#include "Timer.h"
#include "Unit.h"
#include <algorithm>
#include <list>
#include <vector>

namespace AscensionAreaPool
{
inline float SearchRadius(Unit const* caster)
{
    return std::min(caster->GetMap()->GetVisibilityRange(), 100.0f);
}

inline std::list<WorldObject*> CollectPools(Unit const* caster, uint32 spellId)
{
    std::list<WorldObject*> objects;
    auto check = [caster, spellId](WorldObject* object)
    {
        DynamicObject const* dyn = object->ToDynObject();
        return dyn && dyn->IsInWorld() && dyn->GetSpellId() == spellId &&
            dyn->GetCasterGUID() == caster->GetGUID() && dyn->InSamePhase(caster);
    };
    Acore::WorldObjectListSearcher<decltype(check)> searcher(caster, objects, check,
        GRID_MAP_TYPE_MASK_DYNAMICOBJECT);
    Cell::VisitObjects(caster, searcher, SearchRadius(caster));
    return objects;
}

inline bool HasFreshOverlap(Unit const* caster, Position const& dest, uint32 spellId, float overlapRange,
    uint32 refreshCooldownMs)
{
    if (!caster || !caster->IsInWorld() || !caster->FindMap() || !dest.IsPositionValid() || refreshCooldownMs == 0)
        return false;

    uint32 const nowMs = uint32(GameTime::GetGameTimeMS().count());
    for (WorldObject* object : CollectPools(caster, spellId))
    {
        DynamicObject const* dyn = object->ToDynObject();
        if (dyn && dyn->GetExactDist2d(dest) <= overlapRange &&
            getMSTimeDiff(dyn->GetUInt32Value(DYNAMICOBJECT_CASTTIME), nowMs) < refreshCooldownMs)
            return true;
    }
    return false;
}

inline bool PreparePool(Unit* caster, Position const& dest, uint32 spellId, uint32 maxPools, float overlapRange,
    uint32 refreshCooldownMs)
{
    if (!caster || !caster->IsInWorld() || !caster->FindMap() || !dest.IsPositionValid() || maxPools == 0)
        return false;

    std::list<WorldObject*> objects = CollectPools(caster, spellId);
    uint32 const nowMs = uint32(GameTime::GetGameTimeMS().count());
    std::vector<DynamicObject*> toRemove;
    std::vector<DynamicObject*> remaining;
    remaining.reserve(objects.size());

    for (WorldObject* object : objects)
    {
        DynamicObject* dyn = object->ToDynObject();
        if (!dyn)
            continue;
        bool const overlaps = dyn->GetExactDist2d(dest) <= overlapRange;
        if (overlaps)
        {
            uint32 const ageMs = getMSTimeDiff(dyn->GetUInt32Value(DYNAMICOBJECT_CASTTIME), nowMs);
            if (refreshCooldownMs > 0 && ageMs < refreshCooldownMs)
                return false;
            toRemove.push_back(dyn);
        }
        else
            remaining.push_back(dyn);
    }

    while (remaining.size() >= maxPools)
    {
        auto oldest = std::max_element(remaining.begin(), remaining.end(),
            [nowMs](DynamicObject const* a, DynamicObject const* b)
            {
                uint32 const ageA = getMSTimeDiff(a->GetUInt32Value(DYNAMICOBJECT_CASTTIME), nowMs);
                uint32 const ageB = getMSTimeDiff(b->GetUInt32Value(DYNAMICOBJECT_CASTTIME), nowMs);
                if (ageA != ageB)
                    return ageA < ageB;
                return a->GetGUID().GetCounter() > b->GetGUID().GetCounter();
            });
        toRemove.push_back(*oldest);
        remaining.erase(oldest);
    }

    for (DynamicObject* dyn : toRemove)
        dyn->Remove();

    return true;
}
}
