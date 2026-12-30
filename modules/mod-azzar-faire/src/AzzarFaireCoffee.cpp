#include "Player.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"

class spell_azzar_faire_coffee : public SpellScript
{
    PrepareSpellScript(spell_azzar_faire_coffee);

    void SoberUp(SpellEffIndex /*effIndex*/)
    {
        if (Player* drinker = GetHitPlayer())
            drinker->SetDrunkValue(0);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_azzar_faire_coffee::SoberUp, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_azzar_faire_coffee()
{
    RegisterSpellScript(spell_azzar_faire_coffee);
}
