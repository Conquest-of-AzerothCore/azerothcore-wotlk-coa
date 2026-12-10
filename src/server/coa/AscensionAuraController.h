/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_AURA_CONTROLLER_H
#define ASCENSION_AURA_CONTROLLER_H

#include "ObjectGuid.h"
#include "SharedDefines.h"
#include <optional>

class Aura;
class Player;
class Unit;

namespace AscensionAuraController
{
struct PlayerState
{
    TeamId Team = TEAM_NEUTRAL;
    bool Pve = false;
    bool Mercenary = false;
    bool PveProtected = false;
};

ObjectGuid Source(Aura const* aura, Unit const* caster);
std::optional<PlayerState> Current(ObjectGuid const& player);
void Publish(Player const* player, bool pveProtected);
}

#endif
