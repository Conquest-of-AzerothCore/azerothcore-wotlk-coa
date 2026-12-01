/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef COA_FISHING_EVENTS_H
#define COA_FISHING_EVENTS_H

#include "CoAFishingEventsPolicy.h"
#include "Define.h"

namespace CoAFishingEvents
{
void Load();
[[nodiscard]] bool IsGiantFishAllowed(uint32 areaId, uint32 zoneId, uint32 itemId);
}

#endif
