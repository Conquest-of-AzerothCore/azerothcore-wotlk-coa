/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"

namespace
{
constexpr uint32 SpiritRender = 570340;
constexpr uint32 ArmorPenetrationRatingPercent = 20;

class aura_ascension_reaper_spirit_render : public AuraScript
{
    PrepareAuraScript(aura_ascension_reaper_spirit_render);

    bool Validate(SpellInfo const* info) override
    {
        return info->Id == SpiritRender;
    }

    bool Load() override
    {
        return GetUnitOwner()->IsPlayer() && GetUnitOwner()->getClass() == CLASS_REAPER;
    }

    void AddArmorPenetration(AuraEffect const*, int32& amount, bool& canBeRecalculated)
    {
        canBeRecalculated = true;
        uint32 const rating = GetUnitOwner()->GetUInt32Value(
            static_cast<uint16>(PLAYER_FIELD_COMBAT_RATING_1) + static_cast<uint16>(CR_ARMOR_PENETRATION));
        amount -= int32(CalculatePct(rating, ArmorPenetrationRatingPercent));
    }

    void FollowRating(AuraEffect const*)
    {
        PreventDefaultAction();
        if (AuraEffect* penetration = GetEffect(EFFECT_0))
            penetration->RecalculateAmount();
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(aura_ascension_reaper_spirit_render::AddArmorPenetration,
            EFFECT_0, SPELL_AURA_MOD_TARGET_RESISTANCE);
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_ascension_reaper_spirit_render::FollowRating,
            EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
    }
};
}

void AddSC_AscensionReaperSpiritRender()
{
    RegisterSpellScript(aura_ascension_reaper_spirit_render);
}
