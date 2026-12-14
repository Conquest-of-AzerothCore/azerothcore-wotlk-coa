/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_DREAMWAY_EXIT_H
#define ASCENSION_DREAMWAY_EXIT_H

#include "Creature.h"
#include <algorithm>
#include <array>

namespace AscensionDreamwayExit
{
constexpr std::array<uint32, 4> Teleports = {804741, 804742, 804743, 804744};

inline bool IsTeleport(uint32 spellId)
{
    return std::find(Teleports.begin(), Teleports.end(), spellId) != Teleports.end();
}

inline bool CarriesExitAura(Unit const* unit)
{
    return std::any_of(Teleports.begin(), Teleports.end(),
        [unit](uint32 spellId) { return unit->HasAura(spellId); });
}

inline bool IgnoredByMonster(Creature const* creature, Unit const* target)
{
    return target->IsPlayer() && !creature->IsControlledByPlayer() && !creature->IsGuard() &&
        CarriesExitAura(target) && !creature->IsInCombatWith(target);
}
}

#endif
