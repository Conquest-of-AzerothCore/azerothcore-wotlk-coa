/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_BATTLEGROUND_COMBAT_H
#define ASCENSION_BATTLEGROUND_COMBAT_H

#include "AscensionBattlegroundBracketsPolicy.h"
#include "Define.h"
#include <utility>
#include <vector>

class SpellInfo;
class Unit;

namespace AscensionBattlegroundCombat
{
    uint8 SharedTopLevel(Unit const* self, Unit const* other);
    uint8 StealthDetectionLevel(Unit const* detector, Unit const* stealthed);
    float OutputRatio(Unit const* unit);
    uint32 ScaledOutput(Unit const* source, Unit const* target, uint32 amount, SpellInfo const* spell, bool healing,
        bool absorb = false);
    float UnscaledFactor(Unit const* source, Unit const* target, SpellInfo const* spell, bool healing,
        bool absorb = false);
    float UnitUnscaledFactor(Unit const* unit);
    AscensionBattlegroundBracketsPolicy::RankCatchUpDirections SetRankCatchUpDirections(
        AscensionBattlegroundBracketsPolicy::RankCatchUpDirections directions);
    void SetRankChains(std::vector<std::vector<AscensionBattlegroundBracketsPolicy::RankStep>> chains,
        std::vector<std::pair<uint32, uint8>> const& excludedEffects);
    int32 RankCatchUpBasePoints(Unit const* caster, SpellInfo const* spell, uint8 effIndex, int32 basePoints);
    bool SetStatTermParity(bool enabled);
    bool StatTermParityEnabled();
}

#endif
