/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "Unit.h"
#include <algorithm>

namespace
{
constexpr uint32 SharedCooldownMarker = 985813;

bool StartsSharedCooldown(SpellInfo const* info)
{
    return std::any_of(info->Effects.begin(), info->Effects.end(), [](SpellEffectInfo const& effect)
    {
        return effect.TriggerSpell == SharedCooldownMarker;
    });
}

class high_risk_weapon_enchant_cooldown : public AllSpellScript
{
public:
    high_risk_weapon_enchant_cooldown() : AllSpellScript("high_risk_weapon_enchant_cooldown",
        {ALLSPELLHOOK_CAN_PREPARE}) { }

    bool CanPrepare(Spell* spell, SpellCastTargets const*, AuraEffect const* triggeredByAura) override
    {
        return !triggeredByAura || !StartsSharedCooldown(triggeredByAura->GetSpellInfo()) ||
            !spell->GetCaster()->HasAura(SharedCooldownMarker);
    }
};
}

void AddSC_AscensionHighRiskWeaponEnchants()
{
    new high_risk_weapon_enchant_cooldown();
}
