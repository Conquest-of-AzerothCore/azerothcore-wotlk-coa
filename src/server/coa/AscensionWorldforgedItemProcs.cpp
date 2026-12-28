/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionWorldforgedItemProcRules.h"
#include "AscensionWorldforgedSpellContracts.h"
#include "Containers.h"
#include "Item.h"
#include "Pet.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "Unit.h"
#include <algorithm>
#include <array>

namespace
{
constexpr std::array<uint32, 23> ProcFromProcsClearedAuras =
{
    201174, 312475, 316475, 320475,
    201168, 312464, 316464, 320464,
    304222, 313414, 317414, 321414,
    201178, 312480, 316480, 320480,
    355105, 802514, 802515,
    312915, 316915, 320915,
    21747
};

constexpr std::array<uint32, 19> ProcSuppressCasterPayloads =
{
    303001, 312856, 316856, 320856,
    304074, 313110, 317110, 321110,
    304223, 313415, 317415, 321415,
    312465, 316465, 320465,
    312916, 316916, 320916,
    21403
};

void ApplyWorldforgedProcAttrGuards(SpellInfo* spellInfo)
{
    if (!spellInfo)
        return;
    if (std::ranges::find(ProcFromProcsClearedAuras, spellInfo->Id) != ProcFromProcsClearedAuras.end())
        spellInfo->AttributesEx3 &= ~SPELL_ATTR3_CAN_PROC_FROM_PROCS;
    if (std::ranges::find(ProcSuppressCasterPayloads, spellInfo->Id) != ProcSuppressCasterPayloads.end())
    {
        spellInfo->AttributesEx3 &= ~SPELL_ATTR3_CAN_PROC_FROM_PROCS;
        spellInfo->AttributesEx3 |= SPELL_ATTR3_SUPPRESS_CASTER_PROCS;
    }
}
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

class spell_worldforged_owlbeast_talon_random : public SpellScript
{
    PrepareSpellScript(spell_worldforged_owlbeast_talon_random);

    using BuffPool = std::array<uint32, 5>;

    static BuffPool const* PoolFor(uint32 randomizerSpellId)
    {
        static constexpr BuffPool Base = { 202153, 202154, 202155, 202156, 202157 };
        static constexpr BuffPool TierOne = { 312759, 312760, 312763, 312764, 312765 };
        static constexpr BuffPool TierTwo = { 316759, 316760, 316763, 316764, 316765 };
        static constexpr BuffPool TierThree = { 320759, 320760, 320763, 320764, 320765 };

        switch (randomizerSpellId)
        {
            case 202151: return &Base;
            case 312762: return &TierOne;
            case 316762: return &TierTwo;
            case 320762: return &TierThree;
            default: return nullptr;
        }
    }

    bool Validate(SpellInfo const* spellInfo) override
    {
        BuffPool const* pool = PoolFor(spellInfo->Id);
        return pool && ValidateSpellInfo(*pool);
    }

    void HandleRandomBuff(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);
        BuffPool const* pool = PoolFor(GetSpellInfo()->Id);
        if (Unit* caster = GetCaster(); caster && pool)
            caster->CastSpell(caster, Acore::Containers::SelectRandomContainerElement(*pool), TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_worldforged_owlbeast_talon_random::HandleRandomBuff, EFFECT_0,
            SPELL_EFFECT_ASCENSION_TRIGGER_RANDOM_SPELL);
    }
};

class aura_worldforged_steam_pressure : public AuraScript
{
    PrepareAuraScript(aura_worldforged_steam_pressure);

    static AuraEffect* WaterShield(Unit* owner)
    {
        return owner->GetAuraEffect(SPELL_AURA_PROC_TRIGGER_SPELL, SPELLFAMILY_SHAMAN, 0x00000000, 0x00000020,
            0x00000000, owner->GetGUID());
    }

    bool CheckProc(ProcEventInfo&)
    {
        return WaterShield(GetTarget()) != nullptr;
    }

    void ConsumeOrb(AuraEffect const* aurEff, ProcEventInfo&)
    {
        PreventDefaultAction();
        Unit* owner = GetTarget();
        AuraEffect* waterShield = WaterShield(owner);
        if (!waterShield)
            return;

        owner->CastSpell(owner, waterShield->GetSpellInfo()->Effects[waterShield->GetEffIndex()].TriggerSpell, true,
            nullptr, aurEff);
        waterShield->GetBase()->DropCharge();
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_worldforged_steam_pressure::CheckProc);
        OnEffectProc += AuraEffectProcFn(aura_worldforged_steam_pressure::ConsumeOrb, EFFECT_1,
            SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

class aura_worldforged_molten_fang_counter : public AuraScript
{
    PrepareAuraScript(aura_worldforged_molten_fang_counter);

    uint32 _landedAttacks = 0;

    bool CheckProc(ProcEventInfo&)
    {
        return WorldforgedMoltenFangFires(++_landedAttacks);
    }

    void Register() override { DoCheckProc += AuraCheckProcFn(aura_worldforged_molten_fang_counter::CheckProc); }
};

class spell_worldforged_grant_next_spell : public SpellScript
{
    PrepareSpellScript(spell_worldforged_grant_next_spell);

    bool Validate(SpellInfo const* spellInfo) override
    {
        uint32 const next = WorldforgedFollowUpSpell(spellInfo->Id);
        return next && ValidateSpellInfo({ next });
    }

    void GrantNextSpell(SpellEffIndex)
    {
        PreventHitAura();
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (caster && target)
            caster->CastSpell(target, WorldforgedFollowUpSpell(GetSpellInfo()->Id), true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_worldforged_grant_next_spell::GrantNextSpell, EFFECT_0,
            SPELL_EFFECT_APPLY_AURA);
    }
};

class aura_worldforged_niby_training_collar : public AuraScript
{
    PrepareAuraScript(aura_worldforged_niby_training_collar);

    bool Validate(SpellInfo const* spellInfo) override
    {
        uint32 const buff = WorldforgedNibyCollarBuff(spellInfo->Id);
        return buff && ValidateSpellInfo({ buff });
    }

    static std::array<Unit*, 2> Demons(Player* owner)
    {
        std::array<Unit*, 2> demons = { owner->GetPet(), owner->GetCharm() };
        for (Unit*& demon : demons)
            if (demon && demon->GetCreatureType() != CREATURE_TYPE_DEMON)
                demon = nullptr;
        return demons;
    }

    void Empower()
    {
        Player* owner = GetTarget()->ToPlayer();
        if (!owner)
            return;

        uint32 const buff = WorldforgedNibyCollarBuff(GetId());
        for (Unit* demon : Demons(owner))
            if (demon && demon->IsAlive() && !demon->HasAura(buff))
                demon->CastSpell(demon, buff, true);
    }

    void HandleApply(AuraEffect const*, AuraEffectHandleModes) { Empower(); }

    void HandlePeriodic(AuraEffect const*) { Empower(); }

    void HandleRemove(AuraEffect const*, AuraEffectHandleModes)
    {
        Player* owner = GetTarget()->ToPlayer();
        if (!owner)
            return;

        uint32 const buff = WorldforgedNibyCollarBuff(GetId());
        for (Unit* demon : Demons(owner))
            if (demon)
                demon->RemoveAurasDueToSpell(buff);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_worldforged_niby_training_collar::HandleApply, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_worldforged_niby_training_collar::HandlePeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(aura_worldforged_niby_training_collar::HandleRemove, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

constexpr uint32 BlazeRunning = 985806;

class aura_worldforged_blaze_running : public AuraScript
{
    PrepareAuraScript(aura_worldforged_blaze_running);

    void HandleTick(AuraEffect const*)
    {
        PreventDefaultAction();
        Unit* runner = GetTarget();
        for (uint32 boots : WorldforgedBlazeRunnersAuras())
        {
            if (!runner->HasAura(boots))
                continue;

            runner->CastSpell(runner, WorldforgedBlazeRunningDamage(boots), true);
            return;
        }
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_worldforged_blaze_running::HandleTick, EFFECT_1,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

class worldforged_blaze_runners_fall : public PlayerScript
{
public:
    worldforged_blaze_runners_fall() : PlayerScript("worldforged_blaze_runners_fall",
        { PLAYERHOOK_ON_PLAYER_ENVIRONMENTAL_DAMAGE }) { }

    bool OnPlayerEnvironmentalDamage(Player* player, uint32 type, uint32 damage) override
    {
        if (type != DAMAGE_FALL || !damage)
            return true;

        for (uint32 boots : WorldforgedBlazeRunnersAuras())
        {
            if (!player->HasAura(boots))
                continue;

            player->CastSpell(player, BlazeRunning, true);
            break;
        }
        return true;
    }
};

class aura_worldforged_ishthel_falesh_rotation : public AuraScript
{
    PrepareAuraScript(aura_worldforged_ishthel_falesh_rotation);

    static constexpr uint32 SchoolCount = 6;

    bool Validate(SpellInfo const* spellInfo) override
    {
        uint32 const fire = spellInfo->Effects[EFFECT_0].TriggerSpell;
        return fire && ValidateSpellInfo({ fire, fire + 1, fire + 2, fire + 3, fire + 4, fire + 5 });
    }

    uint32 SchoolBuff(uint32 school) const
    {
        return GetSpellInfo()->Effects[EFFECT_0].TriggerSpell + school;
    }

    void GrantNextSchool(AuraEffect const*)
    {
        PreventDefaultAction();
        GetTarget()->CastSpell(GetTarget(), SchoolBuff(_nextSchool), true);
        _nextSchool = (_nextSchool + 1) % SchoolCount;
    }

    void EndRotation(AuraEffect const*, AuraEffectHandleModes)
    {
        for (uint32 school = 0; school < SchoolCount; ++school)
            GetTarget()->RemoveAurasDueToSpell(SchoolBuff(school));
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_worldforged_ishthel_falesh_rotation::GrantNextSchool,
            EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        AfterEffectRemove += AuraEffectRemoveFn(aura_worldforged_ishthel_falesh_rotation::EndRotation,
            EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }

    uint32 _nextSchool = 0;
};

class aura_worldforged_ishthel_falesh_school : public AuraScript
{
    PrepareAuraScript(aura_worldforged_ishthel_falesh_school);

    void LeaveNextSchoolToRotation(AuraEffect const*)
    {
        PreventDefaultAction();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_worldforged_ishthel_falesh_school::LeaveNextSchoolToRotation,
            EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

class worldforged_item_spell_contracts : public GlobalScript
{
public:
    worldforged_item_spell_contracts() : GlobalScript("worldforged_item_spell_contracts",
        { GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR }) { }

    void OnLoadSpellCustomAttr(SpellInfo* spellInfo) override
    {
        ApplyWorldforgedItemSpellContracts(spellInfo);
        ApplyWorldforgedProcAttrGuards(spellInfo);
    }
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
    RegisterSpellScript(spell_worldforged_owlbeast_talon_random);
    RegisterSpellScript(aura_worldforged_steam_pressure);
    RegisterSpellScript(aura_worldforged_molten_fang_counter);
    RegisterSpellScript(spell_worldforged_grant_next_spell);
    RegisterSpellScript(aura_worldforged_niby_training_collar);
    RegisterSpellScript(aura_worldforged_blaze_running);
    RegisterSpellScript(aura_worldforged_ishthel_falesh_rotation);
    RegisterSpellScript(aura_worldforged_ishthel_falesh_school);
    new worldforged_blaze_runners_fall();
}
