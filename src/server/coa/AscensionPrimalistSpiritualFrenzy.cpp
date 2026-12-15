/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "CellImpl.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "ObjectAccessor.h"
#include "Pet.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"

#include <algorithm>
#include <limits>
#include <list>
#include <vector>

namespace
{
enum SpiritualFrenzySpells : uint32
{
    SpiritualFrenzy = 707367,
    FrenziedPet = 707369,
    FrenziedStrike = 707370
};

constexpr char const* FrenziedSwingKey = "coa_spiritual_frenzy_swing";

struct FrenziedSwing final : DataMap::Base
{
    ObjectGuid Victim;
    uint32 DamageBeforeMitigation = 0;
    uint64 CriticalDamageBeforeMitigation = 0;
};

uint64 AttackerCriticalDamage(Unit const* attacker, Unit const* target, uint32 damage)
{
    float const criticalDamageBonusPct =
        float(attacker->GetTotalCritDamageBonusAuraModifier(attacker->GetMeleeDamageSchoolMask(),
            SPELL_DAMAGE_CLASS_MELEE)) +
        float(attacker->GetTotalAuraModifierByMiscMask(SPELL_AURA_MOD_CRIT_PERCENT_VERSUS,
            target->GetCreatureTypeMask())) +
        float(attacker->GetAscensionConditionalCombatModifier(target, nullptr, ASCENSION_CONDITIONAL_CRIT_DAMAGE));
    int32 criticalBonus = int32(std::min<uint32>(damage, std::numeric_limits<int32>::max()));
    if (criticalBonus && criticalDamageBonusPct != 0.0f)
        AddPct(criticalBonus, criticalDamageBonusPct);
    return uint64(damage) + uint64(std::max(criticalBonus, 0));
}

class primalist_spiritual_frenzy_swing : public UnitScript
{
public:
    primalist_spiritual_frenzy_swing() : UnitScript("primalist_spiritual_frenzy_swing", true,
        {UNITHOOK_MODIFY_MELEE_DAMAGE}) { }

    void ModifyMeleeDamage(Unit* target, Unit* attacker, uint32& damage) override
    {
        if (!target || !attacker || !attacker->IsPet() || !attacker->HasAura(FrenziedPet))
            return;

        FrenziedSwing* swing = attacker->CustomData.GetDefault<FrenziedSwing>(FrenziedSwingKey);
        swing->Victim = target->GetGUID();
        swing->DamageBeforeMitigation = damage;
        swing->CriticalDamageBeforeMitigation = AttackerCriticalDamage(attacker, target, damage);
    }
};

class aura_ascension_spiritual_frenzy : public AuraScript
{
    PrepareAuraScript(aura_ascension_spiritual_frenzy);

    bool Check(ProcEventInfo& event)
    {
        Player* owner = GetTarget()->ToPlayer();
        return owner && owner->getClass() == CLASS_WILDWALKER && owner->IsAlive() &&
            event.GetActor() == owner && owner->GetPet() && owner->GetPet()->IsAlive();
    }

    void Remove(AuraEffect const*, AuraEffectHandleModes)
    {
        if (Player* owner = GetTarget()->ToPlayer())
            if (Pet* pet = owner->GetPet())
                pet->RemoveAurasDueToSpell(FrenziedPet);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_spiritual_frenzy::Check);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_spiritual_frenzy::Remove,
            EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

class aura_ascension_spiritual_frenzy_pet : public AuraScript
{
    PrepareAuraScript(aura_ascension_spiritual_frenzy_pet);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({ FrenziedStrike });
    }

    bool Check(ProcEventInfo& event)
    {
        Pet* pet = GetTarget()->ToPet();
        Player* owner = pet && pet->GetOwner() ? pet->GetOwner()->ToPlayer() : nullptr;
        DamageInfo const* damage = event.GetDamageInfo();
        return pet && pet->IsAlive() && owner && owner->getClass() == CLASS_WILDWALKER &&
            owner->IsAlive() && owner->HasAura(SpiritualFrenzy, owner->GetGUID()) &&
            event.GetActor() == pet && !event.GetSpellInfo() && damage && damage->GetDamage() &&
            event.GetActionTarget() && (event.GetTypeMask() & PROC_FLAG_DONE_MELEE_AUTO_ATTACK);
    }

    void Strike(AuraEffect const*, ProcEventInfo& event)
    {
        PreventDefaultAction();
        Unit* pet = GetTarget();
        Unit* victim = event.GetActionTarget();
        FrenziedSwing const* swing = pet->CustomData.Get<FrenziedSwing>(FrenziedSwingKey);
        if (!swing || swing->Victim != victim->GetGUID() || !swing->DamageBeforeMitigation)
            return;

        uint64 const base = (event.GetHitMask() & PROC_HIT_CRITICAL) ? swing->CriticalDamageBeforeMitigation :
            swing->DamageBeforeMitigation;
        int32 const damage = int32(std::min<uint64>(base, std::numeric_limits<int32>::max()));
        pet->CustomData.Erase(FrenziedSwingKey);
        std::list<Unit*> units;
        float radius = pet->GetCombatReach() + NOMINAL_MELEE_RANGE;
        Acore::AnyUnitInObjectRangeCheck check(pet, radius);
        Acore::UnitListSearcher<Acore::AnyUnitInObjectRangeCheck> search(pet, units, check);
        Cell::VisitObjects(pet, search, radius);
        units.remove_if([pet, victim](Unit* unit)
        {
            return unit == victim || !unit->IsAlive() || !pet->InSamePhase(unit) ||
                !pet->IsValidAttackTarget(unit) || !pet->IsWithinMeleeRange(unit) || !pet->IsWithinLOSInMap(unit);
        });
        units.sort([pet](Unit* left, Unit* right)
        {
            float lhs = pet->GetExactDistSq(left);
            float rhs = pet->GetExactDistSq(right);
            return lhs != rhs ? lhs < rhs : left->GetGUID() < right->GetGUID();
        });
        uint32 maxTargets = sSpellMgr->GetSpellInfo(FrenziedStrike)->MaxAffectedTargets;
        std::vector<ObjectGuid> targets = { victim->GetGUID() };
        for (Unit* unit : units)
        {
            if (targets.size() >= maxTargets)
                break;
            targets.push_back(unit->GetGUID());
        }
        for (ObjectGuid guid : targets)
            if (Unit* unit = ObjectAccessor::GetUnit(*pet, guid); pet->IsAlive() && unit && unit->IsAlive())
                pet->CastCustomSpell(FrenziedStrike, SPELLVALUE_BASE_POINT0, damage, unit, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_spiritual_frenzy_pet::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_spiritual_frenzy_pet::Strike, EFFECT_0, SPELL_AURA_DUMMY);
    }
};
}

void AddSC_AscensionPrimalistSpiritualFrenzy()
{
    RegisterSpellScript(aura_ascension_spiritual_frenzy);
    RegisterSpellScript(aura_ascension_spiritual_frenzy_pet);
    new primalist_spiritual_frenzy_swing();
}
