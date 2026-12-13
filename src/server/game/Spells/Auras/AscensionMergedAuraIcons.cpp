/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionMergedAuraIcons.h"
#include "SpellAuras.h"
#include "Unit.h"
#include <algorithm>

namespace
{
constexpr uint32 SPELL_XOROTH_HELLFIRE_IMP = 805916;

bool SharesOneIcon(uint32 spellId)
{
    return spellId == SPELL_XOROTH_HELLFIRE_IMP;
}
}

namespace Ascension::MergedAuraIcons
{
SentIcon Resolve(AuraApplication const& application)
{
    uint32 const spellId = application.GetBase()->GetId();
    if (!SharesOneIcon(spellId))
        return {};

    AuraApplication const* shown = nullptr;
    uint32 count = 0;
    for (auto const& [slot, visible] : *application.GetTarget()->GetVisibleAuras())
    {
        (void)slot;
        if (visible->GetBase()->GetId() != spellId)
            continue;
        if (!shown)
            shown = visible;
        ++count;
    }
    return { true, shown != &application, uint8(std::min<uint32>(count, 255)) };
}

void RefreshShownIcon(AuraApplication const& changed)
{
    uint32 const spellId = changed.GetBase()->GetId();
    if (!SharesOneIcon(spellId))
        return;

    for (auto const& [slot, visible] : *changed.GetTarget()->GetVisibleAuras())
    {
        (void)slot;
        if (visible == &changed || visible->GetBase()->GetId() != spellId)
            continue;
        visible->SetNeedClientUpdate();
        changed.GetTarget()->UpdateAuraForGroup(visible->GetSlot());
        return;
    }
}
}
