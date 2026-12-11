#ifndef AZZAR_FAIRE_PORTAL_H
#define AZZAR_FAIRE_PORTAL_H

#include <cstdint>

namespace AzzarFaire
{
    constexpr uint32_t CityPortalEntry = 2300600;
    constexpr uint32_t HiddenPhaseMask = 0x80000000;

    constexpr bool IsCityPortalHidden(bool enabled, uint32_t entry)
    {
        return !enabled && entry == CityPortalEntry;
    }

    constexpr uint32_t CityPortalPhaseMask(bool enabled, uint32_t spawnPhaseMask)
    {
        return enabled ? spawnPhaseMask : HiddenPhaseMask;
    }
}

#endif
