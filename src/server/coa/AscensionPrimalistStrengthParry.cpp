/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "ScriptMgr.h"
#include "SpellInfo.h"
#include "Unit.h"

namespace
{
constexpr uint32 StrengthToParryConversion = 818049;
constexpr uint32 HeroSpellFamily = 11;
constexpr int32 ParryRatingMask = 1 << CR_PARRY;
constexpr int32 PrimalistParryRatingPercentOfStrength = 25;

class primalist_strength_parry_metadata : public GlobalScript
{
public:
    primalist_strength_parry_metadata() : GlobalScript("primalist_strength_parry_metadata",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (info->Id != StrengthToParryConversion || info->SpellFamilyName != HeroSpellFamily)
            return;
        SpellEffectInfo& conversion = info->Effects[EFFECT_0];
        if (!conversion.IsAura(SPELL_AURA_MOD_RATING_FROM_STAT) || conversion.MiscValue != ParryRatingMask ||
            conversion.MiscValueB != STAT_STRENGTH || conversion.DieSides != 1)
            return;
        conversion.BasePoints = PrimalistParryRatingPercentOfStrength - 1;
    }
};
}

void AddSC_AscensionPrimalistStrengthParry()
{
    new primalist_strength_parry_metadata();
}
