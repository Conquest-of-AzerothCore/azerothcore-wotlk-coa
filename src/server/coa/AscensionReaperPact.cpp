/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "Unit.h"
#include <optional>
#include <utility>

namespace
{
constexpr uint32 ReapersPact = 804001;
constexpr char ReapersPactScript[] = "aura_ascension_reaper_pact";
constexpr float LinkRange = 30.0f;
constexpr uint32 LowHealthPercent = 20;
constexpr uint32 HeaviestShareHealthPercent = 12;

class aura_ascension_reaper_pact : public AuraScript
{
    PrepareAuraScript(aura_ascension_reaper_pact);

public:
    bool TakePendingShare()
    {
        return std::exchange(_sharePending, false);
    }

private:
    bool Validate(SpellInfo const* info) override
    {
        return info->Id == ReapersPact;
    }

    bool Load() override
    {
        return GetCaster() && GetCaster()->IsPlayer() && GetCaster()->getClass() == CLASS_REAPER;
    }

    void Share(AuraEffect*, DamageInfo&, uint32&)
    {
        _sharePending = true;
    }

    void CheckLink(AuraEffect const*)
    {
        PreventDefaultAction();
        Unit const* reaper = GetCaster();
        if (!reaper || !reaper->IsAlive() || reaper->HealthBelowPct(LowHealthPercent) ||
            !GetTarget()->IsWithinDistInMap(reaper, LinkRange))
            Remove();
    }

    void Register() override
    {
        OnEffectSplit += AuraEffectSplitFn(aura_ascension_reaper_pact::Share, EFFECT_0);
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_ascension_reaper_pact::CheckLink,
            EFFECT_2, SPELL_AURA_PERIODIC_DUMMY);
    }

    bool _sharePending = false;
};

Aura* FindPact(Unit* reaper)
{
    if (!reaper || !reaper->IsPlayer() || reaper->getClass() != CLASS_REAPER)
        return nullptr;
    for (Aura* aura : reaper->GetSingleCastAuras())
        if (aura->GetId() == ReapersPact && !aura->IsRemoved())
            return aura;
    return nullptr;
}

class reaper_pact_breaks : public UnitScript
{
public:
    reaper_pact_breaks() : UnitScript("reaper_pact_breaks", true,
        {UNITHOOK_DEAL_DAMAGE, UNITHOOK_ON_HEALTH_CHANGED}) { }

    uint32 DealDamage(Unit*, Unit* victim, uint32 damage, DamageEffectType, std::optional<uint32>*) override
    {
        if (Aura* pact = FindPact(victim))
            if (auto* script = pact->GetScript<aura_ascension_reaper_pact>(ReapersPactScript);
                script && script->TakePendingShare() &&
                damage > victim->CountPctFromMaxHealth(HeaviestShareHealthPercent))
                pact->Remove();
        return damage;
    }

    void OnHealthChanged(Unit* unit) override
    {
        if (Aura* pact = FindPact(unit); pact && unit->HealthBelowPct(LowHealthPercent))
            pact->Remove();
    }
};
}

void AddSC_AscensionReaperPact()
{
    new reaper_pact_breaks();
    RegisterSpellScript(aura_ascension_reaper_pact);
}
