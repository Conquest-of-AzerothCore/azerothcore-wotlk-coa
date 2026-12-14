/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#ifndef ASCENSION_GLOBAL_COOLDOWN_H
#define ASCENSION_GLOBAL_COOLDOWN_H

#include "SpellInfo.h"
#include <algorithm>
#include <array>

namespace AscensionGlobalCooldown
{
constexpr std::array<uint32, 7> GuardianReprisalRanks = { 800316, 802739, 802740, 802741, 802742, 802743, 802744 };

// Ascension lets these spells cast while their global cooldown category is running; casting one still starts
// the global cooldown its StartRecoveryTime asks for, without shortening a longer one already running. The client
// receives them without that category, because its own global cooldown check would refuse the cast before the
// server sees it.
inline bool IsUsableDuringGlobalCooldown(uint32 spellId)
{
    return std::find(GuardianReprisalRanks.begin(), GuardianReprisalRanks.end(), spellId) !=
        GuardianReprisalRanks.end();
}

inline bool IsUsableDuringGlobalCooldown(SpellInfo const* spellInfo)
{
    return spellInfo && IsUsableDuringGlobalCooldown(spellInfo->Id);
}
}

#endif
