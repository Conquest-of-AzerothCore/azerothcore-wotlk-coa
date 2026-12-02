/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionWorldforgedItemProcRules.h"
#include "Item.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "Unit.h"

namespace
{
class aura_worldforged_proc_from_spell : public AuraScript
{
    PrepareAuraScript(aura_worldforged_proc_from_spell);

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        SpellInfo const* spell = eventInfo.GetSpellInfo();
        return spell && spell->Id == WorldforgedRequiredProcSpell(GetId());
    }

    void Register() override { DoCheckProc += AuraCheckProcFn(aura_worldforged_proc_from_spell::CheckProc); }
};

class aura_worldforged_instant_cast_proc : public AuraScript
{
    PrepareAuraScript(aura_worldforged_instant_cast_proc);

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        Spell const* spell = eventInfo.GetProcSpell();
        return spell && spell->GetCastTime() == 0;
    }

    void Register() override { DoCheckProc += AuraCheckProcFn(aura_worldforged_instant_cast_proc::CheckProc); }
};

class aura_worldforged_chill_mark_proc : public AuraScript
{
    PrepareAuraScript(aura_worldforged_chill_mark_proc);

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        Unit* target = eventInfo.GetActionTarget();
        uint32 const mark = WorldforgedConsumedMark(GetId());
        return target && mark && target->HasAura(mark, GetTarget()->GetGUID());
    }

    void ConsumeMark(AuraEffect const*, ProcEventInfo& eventInfo)
    {
        if (Unit* target = eventInfo.GetActionTarget())
            target->RemoveAurasDueToSpell(WorldforgedConsumedMark(GetId()), GetTarget()->GetGUID());
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_worldforged_chill_mark_proc::CheckProc);
        AfterEffectProc += AuraEffectProcFn(aura_worldforged_chill_mark_proc::ConsumeMark, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

class aura_worldforged_whetstone_tier : public AuraScript
{
    PrepareAuraScript(aura_worldforged_whetstone_tier);

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
    {
        Unit* owner = GetTarget();
        Unit* target = eventInfo.GetActionTarget();
        if (!target)
            return;

        for (WorldforgedTierDamage const& tier : WorldforgedWhetstoneTierDamage(GetId()))
        {
            if (!owner->HasAura(tier.marker))
                continue;

            PreventDefaultAction();
            owner->CastSpell(target, tier.damage, true, nullptr, aurEff);
            return;
        }
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(aura_worldforged_whetstone_tier::HandleProc, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

class aura_worldforged_corrupted_essence : public AuraScript
{
    PrepareAuraScript(aura_worldforged_corrupted_essence);

    void HandleProc(AuraEffect const*, ProcEventInfo&)
    {
        Aura* essence = GetTarget()->GetAura(WorldforgedCorruptedEssence(GetId()));
        if (essence && essence->GetStackAmount() >= essence->GetSpellInfo()->StackAmount)
            essence->Remove();
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(aura_worldforged_corrupted_essence::HandleProc, EFFECT_1,
            SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

class spell_worldforged_item_level_damage : public SpellScript
{
    PrepareSpellScript(spell_worldforged_item_level_damage);

    void SetDamage(SpellEffIndex)
    {
        Item* item = GetCastItem();
        if (!item)
            return;

        if (int32 const damage = WorldforgedItemLevelDamage(GetSpellInfo()->Id, item->GetTemplate()->ItemLevel))
            SetEffectValue(damage);
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_worldforged_item_level_damage::SetDamage, EFFECT_0,
            SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};
}

void AddSC_AscensionWorldforgedItemProcs()
{
    RegisterSpellScript(aura_worldforged_proc_from_spell);
    RegisterSpellScript(aura_worldforged_instant_cast_proc);
    RegisterSpellScript(aura_worldforged_chill_mark_proc);
    RegisterSpellScript(aura_worldforged_whetstone_tier);
    RegisterSpellScript(aura_worldforged_corrupted_essence);
    RegisterSpellScript(spell_worldforged_item_level_damage);
}
