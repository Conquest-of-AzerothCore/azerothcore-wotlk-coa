/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef COA_FISHING_EVENTS_H
#define COA_FISHING_EVENTS_H

#include "CoAFishingEventsPolicy.h"
#include "Define.h"
#include "ObjectGuid.h"

class GameObject;
class Player;

namespace CoAFishingEvents
{
void Load();
void TrackPoolForGameplayTest(GameObject const& pool);
[[nodiscard]] bool IsGiantFishAllowed(uint32 areaId, uint32 zoneId, uint32 itemId);
void OnOpenWaterCatch(Player* player, GameObject* bobber, int32 zoneSkill);
void Arm(ObjectGuid player, CoAFishingEventsPolicy::EventRow row);
[[nodiscard]] bool IsArmed(ObjectGuid player);
}

#endif
