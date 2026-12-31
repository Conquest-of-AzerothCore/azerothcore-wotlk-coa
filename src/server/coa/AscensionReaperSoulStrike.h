/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_REAPER_SOUL_STRIKE_H
#define ASCENSION_REAPER_SOUL_STRIKE_H

#include "Define.h"
#include <array>

class Player;
class Spell;
class Unit;

inline constexpr std::array<uint32, 6> AscensionReaperSoulStrikeRanks =
    { 500517, 500518, 500519, 500520, 500521, 500646 };

void HandleAscensionReaperDecimateHit(Spell* spell, Player* player, Unit* target, uint8 missInfo);
void FinishAscensionReaperDecimate(Spell const* spell, Player* player);
void HandleAscensionReaperSoulStrikeHit(Spell* spell, Player* player,
    Unit* target, uint8 missInfo);

#endif
