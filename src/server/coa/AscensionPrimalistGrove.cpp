/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "DBCStores.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"

#include <algorithm>
#include <vector>

namespace
{
constexpr uint32 GroveGuardianEnemies = 504824;
constexpr uint32 GroveGuardianEnemyRoot = 504825;
constexpr uint32 GroveGuardianAllies = 505208;
constexpr uint32 GroveGuardianAllyDispel = 505209;
constexpr uint32 SpellRangeAnywhere = 13;
constexpr uint32 NaturesCall = 800146;
constexpr uint32 NaturesCallTaunt = 680430;
constexpr std::size_t NaturesCallMaxEnemies = 3;

class spell_ascension_natures_call : public SpellScript
{
    PrepareSpellScript(spell_ascension_natures_call);

    bool Validate(SpellInfo const* info) override
    {
        return info->Id == NaturesCall && ValidateSpellInfo({NaturesCallTaunt});
    }

    bool Load() override
    {
        return GetCaster()->IsPlayer() && GetCaster()->getClass() == CLASS_WILDWALKER;
    }

    void Redirect(SpellEffIndex)
    {
        Unit* caster = GetCaster();
        Unit* ally = GetHitUnit();
        if (!ally)
            return;

        std::vector<Unit*> attackers;
        for (Unit* attacker : ally->getAttackers())
            if (attacker->IsAlive() && attacker->IsInWorld() && caster->IsHostileTo(attacker))
                attackers.push_back(attacker);
        std::sort(attackers.begin(), attackers.end(), [ally](Unit const* left, Unit const* right)
        {
            float leftDistance = ally->GetExactDistSq(left);
            float rightDistance = ally->GetExactDistSq(right);
            return leftDistance == rightDistance ? left->GetGUID() < right->GetGUID() : leftDistance < rightDistance;
        });
        if (attackers.size() > NaturesCallMaxEnemies)
            attackers.resize(NaturesCallMaxEnemies);

        for (Unit* attacker : attackers)
            caster->CastSpell(attacker, NaturesCallTaunt, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ascension_natures_call::Redirect, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

class primalist_grove_metadata : public GlobalScript
{
public:
    primalist_grove_metadata() : GlobalScript("primalist_grove_metadata",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (!info || info->SpellFamilyName != 37)
            return;
        if (info->Id == GroveGuardianAllies)
        {
            for (SpellEffectInfo& effect : info->Effects)
                if (effect.Effect == SPELL_EFFECT_PERSISTENT_AREA_AURA &&
                    effect.TargetA.GetTarget() == TARGET_UNIT_DEST_AREA_ALLY && effect.TargetB.GetTarget() == 0)
                    effect.TargetB = SpellImplicitTargetInfo(TARGET_UNIT_DEST_AREA_ALLY);
            info->_InitializeExplicitTargetMask();
        }
        else if (info->Id == GroveGuardianAllyDispel)
        {
            if (SpellRangeEntry const* range = sSpellRangeStore.LookupEntry(SpellRangeAnywhere))
                info->RangeEntry = range;
            info->AttributesEx6 |= SPELL_ATTR6_CAN_TARGET_UNTARGETABLE | SPELL_ATTR6_CAN_ASSIST_IMMUNE_PC;
        }
        else if (info->Id == GroveGuardianEnemyRoot)
        {
            if (SpellRangeEntry const* range = sSpellRangeStore.LookupEntry(SpellRangeAnywhere))
                info->RangeEntry = range;
        }
    }
};

class aura_ascension_grove_guardian_pulse : public AuraScript
{
    PrepareAuraScript(aura_ascension_grove_guardian_pulse);

    bool Validate(SpellInfo const* info) override
    {
        return (info->Id == GroveGuardianEnemies || info->Id == GroveGuardianAllies) &&
            ValidateSpellInfo({GroveGuardianEnemyRoot, GroveGuardianAllyDispel});
    }

    void Pulse(AuraEffect const* effect)
    {
        PreventDefaultAction();
        Unit* caster = GetCaster();
        Unit* target = GetTarget();
        if (!caster || !caster->IsAlive() || !target || !target->IsAlive())
            return;
        uint32 const triggerSpell = effect->GetSpellInfo()->Effects[EFFECT_1].TriggerSpell;
        if (!triggerSpell)
            return;
        caster->CastSpell(target, triggerSpell, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_ascension_grove_guardian_pulse::Pulse,
            EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};
}

void AddSC_AscensionPrimalistGrove()
{
    new primalist_grove_metadata();
    RegisterSpellScript(spell_ascension_natures_call);
    RegisterSpellScript(aura_ascension_grove_guardian_pulse);
}
