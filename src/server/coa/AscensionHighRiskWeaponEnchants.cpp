/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "Unit.h"

namespace
{
constexpr uint32 SharedCooldownMarker = 985813;

class aura_ascension_high_risk_weapon_enchant : public AuraScript
{
    PrepareAuraScript(aura_ascension_high_risk_weapon_enchant);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SharedCooldownMarker});
    }

    void RefuseDuringSharedCooldown(ProcEventInfo&)
    {
        if (GetTarget()->HasAura(SharedCooldownMarker))
            PreventDefaultAction();
    }

    void Register() override
    {
        OnProc += AuraProcFn(aura_ascension_high_risk_weapon_enchant::RefuseDuringSharedCooldown);
    }
};
}

void AddSC_AscensionHighRiskWeaponEnchants()
{
    RegisterSpellScript(aura_ascension_high_risk_weapon_enchant);
}
