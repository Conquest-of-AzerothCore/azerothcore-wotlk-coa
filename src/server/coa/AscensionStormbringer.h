/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#ifndef ASCENSION_STORMBRINGER_H
#define ASCENSION_STORMBRINGER_H
#include "SpellInfo.h"
class Player;
namespace AscensionStormbringer
{
constexpr uint32 SPELL_ATMOSPHERIC_PRESSURE = 803565;

void ApplyContracts(SpellInfo* info);
void AddDrowningStack(Player* player);
}
#endif
