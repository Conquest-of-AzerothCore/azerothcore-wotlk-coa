/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#ifndef COA_FIERCE_BLOW_H
#define COA_FIERCE_BLOW_H

#include "SpellInfo.h"

namespace CoAFierceBlowSpell
{
    constexpr uint32 SpellId = 975011;

    inline bool Is(SpellInfo const* spellInfo)
    {
        return spellInfo && spellInfo->Id == SpellId;
    }
}

#endif
