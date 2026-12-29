/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellScript.h"

#include <algorithm>

namespace
{
enum UrsocSpells : uint32
{
    SavageFrenzyOwner = 807286,
    SonOfUrsoc = 706176,
    UrsocForm = 806048,
    Bearskin = 800094
};

constexpr uint64 BearskinIncapacitateMechanics = (1ULL << MECHANIC_KNOCKOUT) | (1ULL << MECHANIC_SAPPED) |
    (1ULL << MECHANIC_POLYMORPH) | (1ULL << MECHANIC_SLEEP) | (1ULL << MECHANIC_DISORIENTED);

int32 StrongestMechanicDurationMod(Unit const* target, uint64 mechanics, int32 incapacitateMod)
{
    int32 stacking = 0;
    int32 notStacking = 0;
    for (uint8 mechanic = 1; mechanic <= MECHANIC_ENRAGED; ++mechanic)
    {
        if (!(mechanics & (1ULL << mechanic)) ||
            (mechanic == MECHANIC_SNARE && (mechanics & (1ULL << MECHANIC_DISORIENTED))))
            continue;
        int32 total = target->GetTotalAuraModifierByMiscValue(SPELL_AURA_MECHANIC_DURATION_MOD, mechanic);
        if (BearskinIncapacitateMechanics & (1ULL << mechanic))
            total += incapacitateMod;
        stacking = std::min(stacking, total);
        notStacking = std::min(notStacking,
            target->GetMaxNegativeAuraModifierByMiscValue(SPELL_AURA_MECHANIC_DURATION_MOD_NOT_STACK, mechanic));
    }
    return std::min(stacking, notStacking);
}

class primalist_bearskin_incapacitate_duration : public UnitScript
{
public:
    primalist_bearskin_incapacitate_duration() : UnitScript("primalist_bearskin_incapacitate_duration", true,
        {UNITHOOK_ON_AURA_APPLY}) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (!unit || !aura || !unit->IsPlayer() || unit->getClass() != CLASS_WILDWALKER)
            return;
        if (aura->GetType() != UNIT_AURA_TYPE || aura->GetOwner() != unit)
            return;
        SpellInfo const* info = aura->GetSpellInfo();
        if (info->Id == Bearskin || aura->GetMaxDuration() <= 0 || aura->GetDuration() != aura->GetMaxDuration() ||
            info->HasAttribute(SPELL_ATTR7_NO_TARGET_DURATION_MOD))
            return;
        AuraApplication const* application = aura->GetApplicationOfTarget(unit->GetGUID());
        if (!application || application->IsPositive())
            return;
        uint64 mechanics = info->GetSpellMechanicMaskByEffectMask(aura->GetEffectMask());
        if (!(mechanics & BearskinIncapacitateMechanics))
            return;
        AuraEffect const* bearskin = unit->GetAuraEffect(Bearskin, EFFECT_1, unit->GetGUID());
        if (!bearskin || bearskin->GetAuraType() != SPELL_AURA_MECHANIC_DURATION_MOD || bearskin->GetAmount() >= 0)
            return;

        int32 engineMod = StrongestMechanicDurationMod(unit, mechanics, 0);
        int32 bearskinMod = StrongestMechanicDurationMod(unit, mechanics, bearskin->GetAmount());
        if (bearskinMod >= engineMod || engineMod <= -100)
            return;
        int32 duration = int32(int64(aura->GetMaxDuration()) * std::max(0, 100 + bearskinMod) / (100 + engineMod));
        aura->SetMaxDuration(duration);
        aura->SetDuration(duration);
    }
};

class aura_ascension_son_of_ursoc : public AuraScript
{
    PrepareAuraScript(aura_ascension_son_of_ursoc);

    bool Validate(SpellInfo const* info) override
    {
        return info->Id == SavageFrenzyOwner && ValidateSpellInfo({SonOfUrsoc, UrsocForm});
    }

    bool Load() override
    {
        Unit* owner = GetUnitOwner();
        return owner->IsPlayer() && owner->getClass() == CLASS_WILDWALKER &&
            GetCasterGUID() == owner->GetGUID();
    }

    void Apply(AuraEffect const*, AuraEffectHandleModes)
    {
        Unit* owner = GetTarget();
        if (owner->HasAura(SonOfUrsoc) && owner->IsInWorld())
        {
            owner->RemoveMovementImpairingAuras(true);
            owner->CastSpell(owner, UrsocForm, true);
        }
    }

    void Remove(AuraEffect const*, AuraEffectHandleModes)
    {
        GetTarget()->RemoveAurasDueToSpell(UrsocForm, GetCasterGUID());
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_son_of_ursoc::Apply,
            EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_son_of_ursoc::Remove,
            EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, AURA_EFFECT_HANDLE_REAL);
    }
};

class primalist_ursoc_metadata : public GlobalScript
{
public:
    primalist_ursoc_metadata() : GlobalScript("primalist_ursoc_metadata",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (info->Id == UrsocForm)
            info->AttributesCu |= SPELL_ATTR0_CU_AURA_CANNOT_BE_SAVED;
        if (info->Id == Bearskin && info->SpellFamilyName == 37 &&
            info->Effects[EFFECT_1].IsAura(SPELL_AURA_MECHANIC_DURATION_MOD) &&
            info->Effects[EFFECT_1].MiscValue == MECHANIC_FEAR)
            info->Effects[EFFECT_1].MiscValue = MECHANIC_ROOT;
    }
};
}

void AddSC_AscensionPrimalistUrsoc()
{
    new primalist_ursoc_metadata();
    new primalist_bearskin_incapacitate_duration();
    RegisterSpellScript(aura_ascension_son_of_ursoc);
}
