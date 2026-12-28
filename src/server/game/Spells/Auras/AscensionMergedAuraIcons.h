/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_MERGED_AURA_ICONS_H
#define ASCENSION_MERGED_AURA_ICONS_H

#include "Define.h"

class AuraApplication;
class Unit;

namespace Ascension::MergedAuraIcons
{
struct SentIcon
{
    bool merged = false;
    bool hidden = false;
    uint8 count = 0;
};

SentIcon Resolve(AuraApplication const& application);
void RefreshShownIcon(AuraApplication const& changed);
AuraApplication const* GetShownIcon(Unit& target, uint8 slot);
void UpdateCappedRaidIcons(Unit& target);
}

#endif
