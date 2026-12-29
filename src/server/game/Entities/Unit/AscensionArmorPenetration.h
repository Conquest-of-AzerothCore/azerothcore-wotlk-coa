/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_ARMOR_PENETRATION_H
#define ASCENSION_ARMOR_PENETRATION_H

#include "Define.h"

class Player;
class SpellInfo;

namespace AscensionArmorPenetration
{
// MiscValueB of a SPELL_AURA_MOD_ARMOR_PENETRATION_PCT effect that raises the rating by its percentage.
constexpr int32 PercentOfRating = 1;

float GetPercent(Player const* player, SpellInfo const* spellInfo = nullptr);
int32 GetRatingBonusPercent(Player const* player);
uint32 GetRatingWithoutBonus(Player const* player);
}

#endif
