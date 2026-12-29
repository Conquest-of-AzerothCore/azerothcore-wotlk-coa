/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#ifndef ASCENSION_RANGER_DAMAGE_H
#define ASCENSION_RANGER_DAMAGE_H

#include "Define.h"

class Player;
class Spell;
class SpellInfo;
class Unit;

void ApplyAscensionRangerDamageContracts(SpellInfo* spellInfo);
uint32 AscensionRangerShownDamage(Spell const* spell, Player const* player, Unit const* target, uint32 damage);

#endif
