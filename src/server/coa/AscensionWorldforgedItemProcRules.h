/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_WORLDFORGED_ITEM_PROC_RULES_H
#define ASCENSION_WORLDFORGED_ITEM_PROC_RULES_H

#include "Define.h"
#include <span>

struct WorldforgedTierDamage
{
    uint32 marker;
    uint32 damage;
};

struct WorldforgedMarkerEnchant
{
    uint32 marker;
    uint32 enchant;
};

uint32 WorldforgedRequiredProcSpell(uint32 auraId);
uint32 WorldforgedConsumedMark(uint32 auraId);
std::span<WorldforgedTierDamage const> WorldforgedWhetstoneTierDamage(uint32 auraId);
uint32 WorldforgedCorruptedEssence(uint32 auraId);
bool WorldforgedIsInstantCast(int32 castTime, bool channeled);
bool WorldforgedEssenceResets(uint32 stacks, uint32 maxStacks);
uint32 WorldforgedWhetstoneEnchant(uint32 markerAura);
std::span<WorldforgedMarkerEnchant const> WorldforgedWhetstoneMarkerEnchants();
uint32 WorldforgedWhetstonePassiveEnchant(uint32 passiveAura);
uint32 WorldforgedNibyCollarBuff(uint32 collarAura);
uint32 WorldforgedBlazeRunningDamage(uint32 bootsAura);
std::span<uint32 const> WorldforgedBlazeRunnersAuras();
bool WorldforgedMoltenFangFires(uint32 landedAttacks);
uint32 WorldforgedFollowUpSpell(uint32 spellId);

#endif
