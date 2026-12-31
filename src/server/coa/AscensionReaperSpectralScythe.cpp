/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionReaperSpectralScythe.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "Unit.h"
#include <algorithm>
#include <vector>

namespace
{
constexpr uint32 SpellReapedSoul = 500363;
constexpr uint32 SpellSpectralSweep = 500486;
constexpr uint32 SpellScytheSweep = 500489;
constexpr uint32 SpellSpectralSmash = 500492;
constexpr uint32 SpellSpectralScythe = 500484;
constexpr uint32 SpellSpectralScytheSpiritCulling = 500576;
constexpr uint32 NpcSpectralScythe = 250305;
constexpr float ScytheSweepAttackPowerCoefficient = 0.14f;
constexpr float SpectralSweepAttackPowerCoefficient = 0.15f;

class spell_ascension_reaper_spectral_scythe : public SpellScript
{
    PrepareSpellScript(spell_ascension_reaper_spectral_scythe);

    void SummonOneScythePerReapedSoul(SpellEffIndex)
    {
        Unit* caster = GetCaster();
        if (Aura const* souls = caster ? caster->GetAura(SpellReapedSoul) : nullptr)
            SetEffectValue(std::max<int32>(1, souls->GetStackAmount()));
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_ascension_reaper_spectral_scythe::SummonOneScythePerReapedSoul,
            EFFECT_0, SPELL_EFFECT_SUMMON);
    }
};

class spell_ascension_reaper_scythe_sweep : public SpellScript
{
    PrepareSpellScript(spell_ascension_reaper_scythe_sweep);

    void ScaleWithScytheLevel(SpellEffIndex)
    {
        Unit* caster = GetCaster();
        SpellInfo const* info = GetSpellInfo();
        if (!caster)
            return;

        int32 value = GetEffectValue();
        if (info->SpellLevel && caster->GetLevel() != info->SpellLevel)
        {
            CreatureBaseStats const* scythe = sObjectMgr->GetCreatureBaseStats(caster->GetLevel(), caster->getClass());
            CreatureBaseStats const* spell = sObjectMgr->GetCreatureBaseStats(info->SpellLevel, caster->getClass());
            if (scythe && spell && spell->BaseDamage[0] > 0.0f)
                value = int32(value * scythe->BaseDamage[0] / spell->BaseDamage[0]);
        }

        if (Unit* owner = caster->GetOwner(); owner && owner->IsPlayer() && owner->getClass() == CLASS_REAPER)
            value += int32(std::max(0.0f, owner->GetTotalAttackPowerValue(BASE_ATTACK)) *
                ScytheSweepAttackPowerCoefficient);

        SetEffectValue(value);
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_ascension_reaper_scythe_sweep::ScaleWithScytheLevel,
            EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

class reaper_spectral_scythe_scaling : public UnitScript
{
public:
    reaper_spectral_scythe_scaling() : UnitScript("reaper_spectral_scythe_scaling", true,
        {UNITHOOK_MODIFY_SPELL_EFFECT_BASE_VALUE}) { }

    void ModifySpellEffectBaseValue(Unit const* caster, SpellInfo const* info, uint8 index, float& value) override
    {
        if (!caster || caster->GetEntry() != NpcSpectralScythe || !info || info->Id != SpellSpectralSweep ||
            info->SpellFamilyName != 36 || index != EFFECT_0)
            return;

        if (Unit* owner = caster->GetOwner(); owner && owner->IsPlayer() && owner->getClass() == CLASS_REAPER)
            value += std::max(0.0f, owner->GetTotalAttackPowerValue(BASE_ATTACK)) *
                SpectralSweepAttackPowerCoefficient;
    }
};

class reaper_spectral_summon_crits : public AllSpellScript
{
public:
    reaper_spectral_summon_crits() : AllSpellScript("reaper_spectral_summon_crits",
        {ALLSPELLHOOK_ON_CRIT_CHANCE}) { }

    void OnSpellCritChance(Spell* spell, Unit*, float& chance) override
    {
        uint32 const id = spell->GetSpellInfo()->Id;
        if (id != SpellSpectralSmash && id != SpellScytheSweep && id != SpellSpectralSweep)
            return;

        if (Unit const* owner = spell->GetCaster()->GetOwner();
            owner && owner->IsPlayer() && owner->getClass() == CLASS_REAPER)
            chance = owner->GetFloatValue(PLAYER_CRIT_PERCENTAGE);
    }
};

struct npc_ascension_reaper_spectral_scythe : public ScriptedAI
{
    explicit npc_ascension_reaper_spectral_scythe(Creature* creature) : ScriptedAI(creature) { }

    void EnterEvadeMode(EvadeReason why = EVADE_REASON_OTHER) override
    {
        _pendingSweepTarget.Clear();
        ScriptedAI::EnterEvadeMode(why);
    }

    void TriggerSpectralSweep(Unit* target)
    {
        if (!target || !target->IsAlive() || !me->IsValidAttackTarget(target))
            return;

        if (IsInSpectralSweepRange(target))
        {
            _pendingSweepTarget.Clear();
            me->CastSpell(me, SpellSpectralSweep, true);
        }
        else
            _pendingSweepTarget = target->GetGUID();
    }

    void UpdateAI(uint32) override
    {
        Unit* victim = me->GetVictim();
        if (!victim || !victim->IsAlive() || !me->IsValidAttackTarget(victim))
            victim = AssistOwner();

        if (!victim)
            return;

        if (_pendingSweepTarget)
        {
            Unit* sweepTarget = ObjectAccessor::GetUnit(*me, _pendingSweepTarget);
            if (!sweepTarget || !sweepTarget->IsAlive() || !me->IsValidAttackTarget(sweepTarget))
                _pendingSweepTarget.Clear();
            else if (IsInSpectralSweepRange(sweepTarget))
            {
                _pendingSweepTarget.Clear();
                me->CastSpell(me, SpellSpectralSweep, true);
            }
        }

        if (!me->GetCurrentSpell(CURRENT_MELEE_SPELL) && !me->HasUnitState(UNIT_STATE_CASTING))
            me->CastSpell(victim, SpellScytheSweep, false);

        DoMeleeAttackIfReady();
    }

private:
    bool IsInSpectralSweepRange(Unit const* target)
    {
        SpellInfo const* sweep = sSpellMgr->GetSpellInfo(SpellSpectralSweep);
        float range = sweep ? sweep->Effects[EFFECT_0].CalcRadius(me) : 5.0f;
        if (range <= 0.0f)
            range = 5.0f;
        if (!target->IsControlledByPlayer())
            range += target->GetCombatReach();
        return me->GetExactDist(target) <= std::max(0.5f, range - 0.1f);
    }

    Unit* AssistOwner()
    {
        Unit* owner = me->GetOwner();
        Unit* target = owner ? owner->GetVictim() : nullptr;
        if (!target || !target->IsAlive() || !me->IsValidAttackTarget(target) ||
            (owner->IsPlayer() && !owner->IsInCombatWith(target)))
        {
            if (me->GetVictim() || me->GetMotionMaster()->GetCurrentMovementGeneratorType() != FOLLOW_MOTION_TYPE)
                EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return nullptr;
        }

        AttackStart(target);
        return me->GetVictim();
    }

    ObjectGuid _pendingSweepTarget;
};
}

void SendAscensionReaperScythesToSoulStrikeTarget(Player* owner, Unit* target)
{
    if (!owner || !target || !target->IsAlive())
        return;

    std::vector<ObjectGuid> scythes;
    for (Unit* controlled : owner->m_Controlled)
    {
        Creature* scythe = controlled ? controlled->ToCreature() : nullptr;
        if (!scythe || scythe->GetEntry() != NpcSpectralScythe || !scythe->IsAlive() || !scythe->IsAIEnabled ||
            !scythe->IsValidAttackTarget(target))
            continue;

        uint32 const createdBy = scythe->GetUInt32Value(UNIT_CREATED_BY_SPELL);
        if (createdBy != SpellSpectralScythe && createdBy != SpellSpectralScytheSpiritCulling)
            continue;

        scythes.push_back(scythe->GetGUID());
    }

    for (ObjectGuid const& guid : scythes)
    {
        Creature* scythe = ObjectAccessor::GetCreature(*owner, guid);
        if (!scythe || !scythe->IsAlive() || !scythe->IsAIEnabled || !target->IsAlive() ||
            !scythe->IsValidAttackTarget(target))
            continue;

        if (scythe->GetVictim() != target)
            scythe->AI()->AttackStart(target);

        if (auto* ai = dynamic_cast<npc_ascension_reaper_spectral_scythe*>(scythe->AI()))
            ai->TriggerSpectralSweep(target);
    }
}

void AddSC_AscensionReaperSpectralScythe()
{
    RegisterSpellScript(spell_ascension_reaper_spectral_scythe);
    RegisterSpellScript(spell_ascension_reaper_scythe_sweep);
    new reaper_spectral_scythe_scaling();
    new reaper_spectral_summon_crits();
    RegisterCreatureAI(npc_ascension_reaper_spectral_scythe);
}
