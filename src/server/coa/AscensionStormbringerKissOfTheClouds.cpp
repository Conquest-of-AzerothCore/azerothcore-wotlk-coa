/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "Unit.h"

namespace
{
enum KissOfTheCloudsSpells : uint32
{
    KissOfTheCloudsShield = 500292
};

class stormbringer_kiss_of_the_clouds_intellect : public UnitScript
{
public:
    stormbringer_kiss_of_the_clouds_intellect() : UnitScript("stormbringer_kiss_of_the_clouds_intellect", true,
        {UNITHOOK_ON_AFTER_AURA_EFFECT_CALCULATE_AMOUNT}) { }

    void OnAfterAuraEffectCalculateAmount(AuraEffect const* effect, Unit* caster, int32& amount) override
    {
        if (caster && caster->IsPlayer() && caster->getClass() == CLASS_STORMBRINGER &&
            effect->GetId() == KissOfTheCloudsShield && effect->GetEffIndex() == EFFECT_0 &&
            effect->GetAuraType() == SPELL_AURA_SCHOOL_ABSORB)
            amount += int32(caster->GetStat(STAT_INTELLECT));
    }
};
}

void AddSC_AscensionStormbringerKissOfTheClouds()
{
    new stormbringer_kiss_of_the_clouds_intellect();
}
