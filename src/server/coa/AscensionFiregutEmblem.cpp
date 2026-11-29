/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionFiregutEmblem.h"
#include "ItemTemplate.h"
#include "SpellInfo.h"
#include <algorithm>
#include <array>

namespace
{
constexpr std::array<uint32, 4> FIREGUT_EMBLEM_BREATHS = { 201179, 312481, 316481, 320481 };
}

void ApplyAscensionFiregutEmblemContract(SpellInfo* info)
{
    if (!info || info->EquippedItemClass != ITEM_CLASS_WEAPON ||
        std::ranges::find(FIREGUT_EMBLEM_BREATHS, info->Id) == FIREGUT_EMBLEM_BREATHS.end())
        return;

    info->EquippedItemClass = -1;
    info->EquippedItemSubClassMask = 0;
    info->EquippedItemInventoryTypeMask = 0;
}
