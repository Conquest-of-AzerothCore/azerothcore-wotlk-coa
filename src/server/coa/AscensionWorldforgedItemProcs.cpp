/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionWorldforgedItemProcRules.h"
#include "AscensionWorldforgedSpellContracts.h"
#include "Item.h"
#include "Player.h"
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
        return spell && WorldforgedIsInstantCast(spell->GetCastTime(), spell->GetSpellInfo()->IsChanneled());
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

class aura_worldforged_whetstone_marker : public AuraScript
{
    PrepareAuraScript(aura_worldforged_whetstone_marker);

    void DropEnchant(AuraEffect const*, AuraEffectHandleModes)
    {
        Player* player = GetTarget()->ToPlayer();
        if (!player || !player->IsInWorld() || player->GetSession()->PlayerLogout() ||
            GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_DEFAULT)
            return;

        uint32 const enchant = WorldforgedWhetstoneEnchant(GetId());
        for (WorldforgedMarkerEnchant const& entry : WorldforgedWhetstoneMarkerEnchants())
            if (entry.enchant == enchant && player->HasAura(entry.marker))
                return;

        for (uint8 slot : { EQUIPMENT_SLOT_MAINHAND, EQUIPMENT_SLOT_OFFHAND, EQUIPMENT_SLOT_RANGED })
        {
            Item* weapon = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot);
            if (!weapon || weapon->GetEnchantmentId(TEMP_ENCHANTMENT_SLOT) != enchant)
                continue;

            player->ApplyEnchantment(weapon, TEMP_ENCHANTMENT_SLOT, false);
            weapon->ClearEnchantment(TEMP_ENCHANTMENT_SLOT);
        }
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(aura_worldforged_whetstone_marker::DropEnchant, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

class aura_worldforged_whetstone_enchant : public AuraScript
{
    PrepareAuraScript(aura_worldforged_whetstone_enchant);

    void ClearWhenStored(AuraEffect const*, AuraEffectHandleModes)
    {
        Player* player = GetTarget()->ToPlayer();
        if (!player || !player->IsInWorld() || player->GetSession()->PlayerLogout())
            return;

        ObjectGuid const weaponGuid = GetAura()->GetCastItemGUID();
        uint32 const enchant = WorldforgedWhetstonePassiveEnchant(GetId());
        player->m_Events.AddEventAtOffset([player, weaponGuid, enchant]
        {
            Item* weapon = player->GetItemByGuid(weaponGuid);
            if (weapon && !weapon->IsEquipped() && weapon->GetEnchantmentId(TEMP_ENCHANTMENT_SLOT) == enchant)
                weapon->ClearEnchantment(TEMP_ENCHANTMENT_SLOT);
        }, 0ms);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(aura_worldforged_whetstone_enchant::ClearWhenStored, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

class aura_worldforged_corrupted_essence : public AuraScript
{
    PrepareAuraScript(aura_worldforged_corrupted_essence);

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        SpellInfo const* spell = eventInfo.GetSpellInfo();
        if (!spell)
            return false;

        for (SpellEffects effect : { SPELL_EFFECT_SCHOOL_DAMAGE, SPELL_EFFECT_HEALTH_LEECH, SPELL_EFFECT_HEAL,
                 SPELL_EFFECT_HEAL_PCT, SPELL_EFFECT_HEAL_MECHANICAL })
            if (spell->HasEffect(effect))
                return true;

        for (AuraType aura : { SPELL_AURA_PERIODIC_DAMAGE, SPELL_AURA_PERIODIC_DAMAGE_PERCENT,
                 SPELL_AURA_PERIODIC_LEECH, SPELL_AURA_PERIODIC_HEAL, SPELL_AURA_OBS_MOD_HEALTH })
            if (spell->HasAura(aura))
                return true;

        return false;
    }

    void HandleProc(AuraEffect const*, ProcEventInfo&)
    {
        Aura* essence = GetTarget()->GetAura(WorldforgedCorruptedEssence(GetId()));
        if (!essence || !WorldforgedEssenceResets(essence->GetStackAmount(), essence->GetSpellInfo()->StackAmount))
            return;

        PreventDefaultAction();
        essence->Remove();
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_worldforged_corrupted_essence::CheckProc);
        OnEffectProc += AuraEffectProcFn(aura_worldforged_corrupted_essence::HandleProc, EFFECT_1,
            SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

class aura_worldforged_shadows_strength : public AuraScript
{
    PrepareAuraScript(aura_worldforged_shadows_strength);

    void HandlePeriodic(AuraEffect const*)
    {
        if (!GetTarget()->HasStealthAura())
            PreventDefaultAction();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_worldforged_shadows_strength::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

class spell_worldforged_rapid_mutation : public SpellScript
{
    PrepareSpellScript(spell_worldforged_rapid_mutation);

    static constexpr uint32 MutationCount = 7;

    static uint32 FirstMutation(uint32 tickSpellId)
    {
        switch (tickSpellId)
        {
            case 201036: return 201037;
            case 312261: return 312262;
            case 316261: return 316262;
            case 320261: return 320262;
            default: return 0;
        }
    }

    bool Validate(SpellInfo const* spellInfo) override
    {
        uint32 const first = FirstMutation(spellInfo->Id);
        if (!first)
            return false;

        for (uint32 offset = 0; offset < MutationCount; ++offset)
            if (!ValidateSpellInfo({ first + offset }))
                return false;
        return true;
    }

    void HandleRandomMutation(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        if (Unit* caster = GetCaster())
            caster->CastSpell(caster, FirstMutation(GetSpellInfo()->Id) + urand(0, MutationCount - 1),
                TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_worldforged_rapid_mutation::HandleRandomMutation, EFFECT_0,
            SPELL_EFFECT_ASCENSION_TRIGGER_RANDOM_SPELL);
    }
};

class worldforged_item_spell_contracts : public GlobalScript
{
public:
    worldforged_item_spell_contracts() : GlobalScript("worldforged_item_spell_contracts",
        { GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR }) { }

    void OnLoadSpellCustomAttr(SpellInfo* spellInfo) override { ApplyWorldforgedItemSpellContracts(spellInfo); }
};
}

void AddSC_AscensionWorldforgedItemProcs()
{
    new worldforged_item_spell_contracts();
    RegisterSpellScript(aura_worldforged_proc_from_spell);
    RegisterSpellScript(aura_worldforged_instant_cast_proc);
    RegisterSpellScript(aura_worldforged_chill_mark_proc);
    RegisterSpellScript(aura_worldforged_whetstone_tier);
    RegisterSpellScript(aura_worldforged_whetstone_marker);
    RegisterSpellScript(aura_worldforged_whetstone_enchant);
    RegisterSpellScript(aura_worldforged_corrupted_essence);
    RegisterSpellScript(aura_worldforged_shadows_strength);
    RegisterSpellScript(spell_worldforged_rapid_mutation);
}
