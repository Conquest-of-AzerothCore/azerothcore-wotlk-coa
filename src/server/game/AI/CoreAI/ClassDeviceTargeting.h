/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#ifndef CLASS_DEVICE_TARGETING_H
#define CLASS_DEVICE_TARGETING_H

#include "Define.h"
#include <list>

class Unit;
class WorldObject;

// Creatures that are not friendly to a player's stationary class device (turret, beacon, ward, idol, trap,
// standard...) never pick it in dungeons and raids as a random or threat-ordered target, as a target of a spell with a
// maximum target count or as a chain jump (#12526), unless someone rides it. Uncapped area spells, targets trimmed only
// by a spell script, melee and proximity aggro still reach the devices, and allies can still heal or buff them.
namespace ClassDevice
{
    bool IsDeviceEntry(uint32 entry);
    bool Ignores(Unit const* caster, Unit const* target);
    void RemoveIgnored(Unit const* caster, std::list<Unit*>& targets);
    void RemoveIgnored(Unit const* caster, std::list<WorldObject*>& targets);
}

#endif
