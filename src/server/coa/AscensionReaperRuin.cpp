/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "Unit.h"

namespace
{
constexpr uint32 SPELL_RUIN_TALENT = 805198;
constexpr uint32 SPELL_RUIN = 805199;
constexpr uint32 SPELL_RUINOUS_FRENZY = 524692;

class spell_ascension_reaper_ruin_mark : public SpellScript
{
    PrepareSpellScript(spell_ascension_reaper_ruin_mark);

    void MarkTarget(SpellEffIndex)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target || !caster->HasAura(SPELL_RUIN_TALENT))
            return;

        caster->CastSpell(target, SPELL_RUIN, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ascension_reaper_ruin_mark::MarkTarget,
            EFFECT_0, SPELL_EFFECT_ANY);
    }
};

class spell_ascension_reaper_ruinous_frenzy : public SpellScript
{
    PrepareSpellScript(spell_ascension_reaper_ruinous_frenzy);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({ SPELL_RUIN, SPELL_RUINOUS_FRENZY });
    }

    void GrantFrenzy(SpellEffIndex)
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target || !target->HasAura(SPELL_RUIN, caster->GetGUID()))
            return;

        caster->CastSpell(caster, SPELL_RUINOUS_FRENZY, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ascension_reaper_ruinous_frenzy::GrantFrenzy,
            EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};
}

void AddSC_AscensionReaperRuin()
{
    RegisterSpellScript(spell_ascension_reaper_ruin_mark);
    RegisterSpellScript(spell_ascension_reaper_ruinous_frenzy);
}
