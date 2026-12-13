/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "Player.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"

namespace
{
constexpr uint32 SPELL_NATS_FISHING_CHAIR = 42766;
constexpr uint32 SPELL_TWINEWEAVE_LINE = 802601;

class spell_coa_nats_fishing_chair : public SpellScript
{
    PrepareSpellScript(spell_coa_nats_fishing_chair);

    bool Validate(SpellInfo const* info) override
    {
        return info->Id == SPELL_NATS_FISHING_CHAIR && ValidateSpellInfo({ SPELL_TWINEWEAVE_LINE });
    }

    void ApplyTwineweaveLine()
    {
        Unit* caster = GetCaster();
        caster->CastSpell(caster, SPELL_TWINEWEAVE_LINE, true);
        int32 const chairDuration = GetSpellInfo()->GetDuration();
        if (Aura* line = caster->GetAura(SPELL_TWINEWEAVE_LINE, caster->GetGUID()); line && chairDuration > 0)
        {
            line->SetMaxDuration(chairDuration);
            line->SetDuration(chairDuration);
        }
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_coa_nats_fishing_chair::ApplyTwineweaveLine);
    }
};
}

void AddCoANatsFishingChairScripts()
{
    RegisterSpellScript(spell_coa_nats_fishing_chair);
}
