#pragma once

#include "Define.h"

class Player;

namespace AscensionDisplayPatch
{
inline constexpr uint32 Wand = 5019;
uint32 WandReleaseSpell(Player* player);
void ResendSkillLineAbilityRows(Player* player, uint32 spellId = 0);
}
