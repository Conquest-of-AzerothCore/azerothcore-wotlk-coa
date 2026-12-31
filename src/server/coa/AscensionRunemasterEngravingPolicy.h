/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_RUNEMASTER_ENGRAVING_POLICY_H
#define ASCENSION_RUNEMASTER_ENGRAVING_POLICY_H

#include <cstdint>

namespace AscensionRunemasterEngravingPolicy
{
inline constexpr float WEAPON_SHARE = 0.5f;

constexpr float WeaponDps(float minimumDamage, float maximumDamage, std::uint32_t attackTimeMs)
{
    return attackTimeMs ? (minimumDamage + maximumDamage) * 500.0f / float(attackTimeMs) : 0.0f;
}

constexpr float DamageFactor(float weaponDps, std::uint8_t level)
{
    return 1.0f - WEAPON_SHARE + WEAPON_SHARE * weaponDps / float(level);
}
}

#endif
