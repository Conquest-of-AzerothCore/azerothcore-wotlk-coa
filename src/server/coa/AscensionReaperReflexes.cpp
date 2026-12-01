/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellMgr.h"
#include "SpellScript.h"

namespace
{
enum ReflexesSpells : uint32
{
    SpiritualReflexes = 705436,
    SpiritualReflexesDodge = 707454,
    SoulHarvest = 573050
};

constexpr int32 ReflexesHealthPct = 35;

bool WantsReflexesDodge(Unit const* reaper)
{
    return reaper->IsAlive() && reaper->HealthBelowPct(ReflexesHealthPct) && reaper->HasAura(SpiritualReflexes);
}

void SyncReflexesDodge(Unit* reaper, bool talent)
{
    bool const wanted = talent && WantsReflexesDodge(reaper);
    if (wanted == reaper->HasAura(SpiritualReflexesDodge, reaper->GetGUID()))
        return;

    if (wanted)
        reaper->AddAura(SpiritualReflexesDodge, reaper);
    else
        reaper->RemoveAurasDueToSpell(SpiritualReflexesDodge, reaper->GetGUID());
}

class aura_ascension_spiritual_reflexes : public AuraScript
{
    PrepareAuraScript(aura_ascension_spiritual_reflexes);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SoulHarvest, SpiritualReflexesDodge}) &&
            sSpellMgr->AssertSpellInfo(SpiritualReflexesDodge)->Effects[EFFECT_0].IsAura(SPELL_AURA_MOD_DODGE_PERCENT);
    }

    bool CheckProc(ProcEventInfo& event)
    {
        Unit* owner = GetTarget();
        Unit* attacker = event.GetActor();
        return owner->IsPlayer() && owner->getClass() == CLASS_REAPER && owner->IsAlive() &&
            owner->IsInWorld() && owner->HealthBelowPct(ReflexesHealthPct) && event.GetActionTarget() == owner &&
            (event.GetHitMask() & PROC_HIT_DODGE) && attacker && attacker->IsAlive() &&
            owner->IsValidAttackTarget(attacker);
    }

    void Harvest(AuraEffect const*, ProcEventInfo& event)
    {
        PreventDefaultAction();
        if (CheckProc(event))
            GetTarget()->CastSpell(event.GetActor(), SoulHarvest, true);
    }

    void Learned(AuraEffect const*, AuraEffectHandleModes)
    {
        SyncReflexesDodge(GetTarget(), true);
    }

    void Unlearned(AuraEffect const*, AuraEffectHandleModes)
    {
        SyncReflexesDodge(GetTarget(), false);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_spiritual_reflexes::CheckProc);
        OnEffectProc += AuraEffectProcFn(aura_ascension_spiritual_reflexes::Harvest, EFFECT_0, SPELL_AURA_DUMMY);
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_spiritual_reflexes::Learned, EFFECT_0, SPELL_AURA_DUMMY,
            AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_spiritual_reflexes::Unlearned, EFFECT_0,
            SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

class reaper_spiritual_reflexes_threshold : public UnitScript
{
public:
    reaper_spiritual_reflexes_threshold() : UnitScript("reaper_spiritual_reflexes_threshold", true,
        {UNITHOOK_ON_HEALTH_CHANGED}) { }

    void OnHealthChanged(Unit* unit) override
    {
        if (unit && unit->IsPlayer() && unit->getClass() == CLASS_REAPER && unit->IsInWorld())
            SyncReflexesDodge(unit, true);
    }
};
}

void AddSC_AscensionReaperReflexes()
{
    RegisterSpellScript(aura_ascension_spiritual_reflexes);
    new reaper_spiritual_reflexes_threshold();
}
