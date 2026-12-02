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

uint32 WorldforgedRequiredProcSpell(uint32 auraId);
uint32 WorldforgedConsumedMark(uint32 auraId);
std::span<WorldforgedTierDamage const> WorldforgedWhetstoneTierDamage(uint32 auraId);
uint32 WorldforgedCorruptedEssence(uint32 auraId);
int32 WorldforgedItemLevelDamage(uint32 spellId, uint32 itemLevel);

#endif
