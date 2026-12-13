/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_BATTLEGROUND_CATCH_UP_H
#define ASCENSION_BATTLEGROUND_CATCH_UP_H

#include "Define.h"

class SpellInfo;
class Unit;

namespace AscensionBattlegroundCatchUp
{
    bool SetClassTuningFollowsLiftLevel(bool enabled);
    uint8 EffectiveClassTuningLevel(Unit const* caster, SpellInfo const* info, uint8 index);
    float OutputRatio(Unit const* unit);
    uint32 ScaledOutput(Unit const* source, Unit const* target, uint32 amount, SpellInfo const* spell, bool healing,
        bool absorb = false);
    float UnscaledFactor(Unit const* source, Unit const* target, SpellInfo const* spell, bool healing,
        bool absorb = false);
}

#endif
