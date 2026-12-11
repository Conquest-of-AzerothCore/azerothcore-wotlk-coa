#ifndef AZZAR_FAIRE_DUCK_HUNT_STARTS_H
#define AZZAR_FAIRE_DUCK_HUNT_STARTS_H

#include "ObjectGuid.h"
#include <optional>
#include <string>
#include <utility>
#include <vector>

class Player;

namespace AzzarFaire::DuckHunt
{
    struct PendingStart
    {
        ObjectGuid starter;
        std::vector<std::pair<ObjectGuid, std::string>> members;
        uint32 createdMs = 0;
    };

    bool HasPendingStart(ObjectGuid player);
    bool RegisterStart(Player* starter);
    std::optional<PendingStart> ClaimStartFor(ObjectGuid player);
}

#endif
