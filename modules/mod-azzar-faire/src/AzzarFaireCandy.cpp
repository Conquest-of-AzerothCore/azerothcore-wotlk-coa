#include "ScriptMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include <array>

namespace
{
    constexpr std::array<uint32, 4> CandySideEffects = { 255939, 255940, 255941, 255947 };
    constexpr Milliseconds CandySideEffectDelay = 300ms;
}

class spell_azzar_faire_noggenfogger_candy : public SpellScript
{
    PrepareSpellScript(spell_azzar_faire_noggenfogger_candy);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ CandySideEffects[0], CandySideEffects[1], CandySideEffects[2], CandySideEffects[3] });
    }

    void RollSideEffect()
    {
        Unit* eater = GetCaster();
        if (!eater)
            return;

        uint32 const sideEffect = CandySideEffects[urand(0, CandySideEffects.size() - 1)];
        eater->m_Events.AddEventAtOffset([eater, sideEffect]()
        {
            eater->CastSpell(eater, sideEffect, true);
        }, CandySideEffectDelay);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_azzar_faire_noggenfogger_candy::RollSideEffect);
    }
};

void AddSC_azzar_faire_candy()
{
    RegisterSpellScript(spell_azzar_faire_noggenfogger_candy);
}
