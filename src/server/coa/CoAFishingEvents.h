/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef COA_FISHING_EVENTS_H
#define COA_FISHING_EVENTS_H

#include "CoAFishingEventsPolicy.h"
#include "Define.h"
#include "ObjectGuid.h"
#include <optional>

class GameObject;
class Player;

namespace CoAFishingEvents
{
struct Settings
{
    bool enable;
    float chance;
    float contestChance;
    uint32 cooldownSeconds;
    uint32 pityCatches;
};

void Load();
void TrackPoolForGameplayTest(GameObject const& pool);
std::optional<Settings> SetSettingsOverride(std::optional<Settings> settings);
[[nodiscard]] uint32 CatchesWithoutEvent(ObjectGuid player);
[[nodiscard]] bool IsGiantFishAllowed(uint32 areaId, uint32 zoneId, uint32 itemId);
void OnOpenWaterCatch(Player* player, GameObject* bobber, int32 zoneSkill);
void Arm(ObjectGuid player, CoAFishingEventsPolicy::EventRow row);
[[nodiscard]] bool IsArmed(ObjectGuid player);
}

#endif
