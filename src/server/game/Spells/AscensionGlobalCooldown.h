/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#ifndef ASCENSION_GLOBAL_COOLDOWN_H
#define ASCENSION_GLOBAL_COOLDOWN_H

#include "SpellInfo.h"

namespace AscensionGlobalCooldown
{
constexpr uint32 GuardianReprisal = 800316;

// Ascension lets these spells cast while their global cooldown category is running; casting one still starts
// the global cooldown its StartRecoveryTime asks for.
inline bool IsUsableDuringGlobalCooldown(SpellInfo const* spellInfo)
{
    return spellInfo && spellInfo->GetFirstRankSpell()->Id == GuardianReprisal;
}
}

#endif
