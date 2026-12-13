#pragma once

#include "Define.h"
#include <cstddef>

class Player;
class Unit;
class WorldPacket;

namespace AscensionDisplayPatch
{
inline constexpr uint32 Wand = 5019;
uint32 WandReleaseSpell(Player* player);
void SendWandRelease(Unit* caster, WorldPacket const& data, std::size_t spellIdPos);
void ResendSkillLineAbilityRows(Player* player, uint32 spellId = 0);
}
