/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#ifndef CLASS_DEVICE_TARGETING_H
#define CLASS_DEVICE_TARGETING_H

#include "Define.h"
#include <list>

class Unit;
class WorldObject;

// Hostile creatures in dungeons and raids never pick a player's stationary class device (turret, beacon, ward, idol,
// trap, standard...) as a random or threat-ordered target, as a target of a spell with a maximum target count or as a
// chain jump (#12526). Uncapped area spells, melee and proximity aggro still reach the devices, and allies can still
// heal or buff them.
namespace ClassDevice
{
    bool IsDeviceEntry(uint32 entry);
    bool Ignores(Unit const* caster, Unit const* target);
    void RemoveIgnored(Unit const* caster, std::list<Unit*>& targets);
    void RemoveIgnored(Unit const* caster, std::list<WorldObject*>& targets);
}

#endif
