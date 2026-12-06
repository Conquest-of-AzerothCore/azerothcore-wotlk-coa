/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef DUNGEON_MODE_POLICY_H
#define DUNGEON_MODE_POLICY_H

#include <cstdint>

namespace DungeonMode
{
    enum Mask : std::uint8_t
    {
        Normal = 0x01,
        Heroic = 0x02,
        Mythic = 0x04,
        Manastorm = 0x08,
        All = Normal | Heroic | Mythic | Manastorm,
    };

    constexpr std::uint8_t SpawnModeHeroic = 1;
    constexpr std::uint8_t SpawnModeMythic = 2;

    // Manastorm floors load the dungeon at its Normal spawn mode, so the scripted private owner decides first.
    constexpr std::uint8_t Of(bool dungeon, std::uint8_t spawnMode, bool scriptedPrivateInstance)
    {
        if (scriptedPrivateInstance)
            return Manastorm;

        if (!dungeon)
            return Normal;

        switch (spawnMode)
        {
            case SpawnModeHeroic:
                return Heroic;
            case SpawnModeMythic:
                return Mythic;
            default:
                return Normal;
        }
    }

    constexpr bool Allows(std::uint8_t modes, std::uint8_t mode)
    {
        return (modes & mode) != 0;
    }

    constexpr bool CoversAll(std::uint8_t modes)
    {
        return (modes & All) == All;
    }

    constexpr bool IsValid(std::uint32_t modes)
    {
        return modes != 0 && (modes & ~std::uint32_t(All)) == 0;
    }
}

#endif
