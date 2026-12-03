/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_AURA_CONTROLLER_H
#define ASCENSION_AURA_CONTROLLER_H

#include "ObjectGuid.h"
#include "SharedDefines.h"
#include <optional>

class Aura;

namespace AscensionAuraController
{
struct Controller
{
    ObjectGuid Guid;
    TeamId Team = TEAM_NEUTRAL;
    bool Pve = false;
    bool Mercenary = false;
};

std::optional<Controller> Recorded(Aura const* aura);
}

#endif
