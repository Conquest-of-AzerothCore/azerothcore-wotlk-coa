/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#pragma once

#include "AscensionSmartHealPolicy.h"
#include "Define.h"
#include <list>

class Player;
class SpellImplicitTargetInfo;
class SpellInfo;
class Unit;
class WorldObject;

namespace AscensionSmartHeal
{
Tier ClassifyUnit(Unit const* unit);
bool IsPlayerOwnedCaster(Unit const* caster);
bool IsSmartHealSpell(SpellInfo const* spellInfo, uint32 effMask, SpellImplicitTargetInfo const& targetType);
void SelectTargets(std::list<WorldObject*>& targets, uint32 maxTargets, TieBreak tieBreak = TieBreak::Random,
    WorldObject* priorityFirst = nullptr);
void SelectUnits(std::list<Unit*>& targets, uint32 maxTargets, TieBreak tieBreak = TieBreak::Random,
    bool keepOrder = true);
std::list<Unit*> CollectRaidAllies(Player* player, Unit* center, float range, uint32 count = 0,
    bool requireLos = false, SpellInfo const* spellInfo = nullptr, TieBreak tieBreak = TieBreak::Random,
    bool excludeTotems = true);
bool IsBetterChainHealTarget(Unit const* candidate, Unit const* best);
}
