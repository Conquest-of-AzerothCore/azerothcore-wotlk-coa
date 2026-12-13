/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionReaperSpectralScythe.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include <algorithm>

namespace
{
constexpr uint32 SpellReapedSoul = 500363;
constexpr uint32 SpellScytheSweep = 500489;
constexpr uint32 SpellSpectralScythe = 500484;
constexpr uint32 SpellSpectralScytheSpiritCulling = 500576;
constexpr uint32 NpcSpectralScythe = 250305;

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
        if (!caster || !info->SpellLevel || caster->GetLevel() == info->SpellLevel)
            return;

        CreatureBaseStats const* scythe = sObjectMgr->GetCreatureBaseStats(caster->GetLevel(), caster->getClass());
        CreatureBaseStats const* spell = sObjectMgr->GetCreatureBaseStats(info->SpellLevel, caster->getClass());
        if (scythe && spell && spell->BaseDamage[0] > 0.0f)
            SetEffectValue(int32(GetEffectValue() * scythe->BaseDamage[0] / spell->BaseDamage[0]));
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_ascension_reaper_scythe_sweep::ScaleWithScytheLevel,
            EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

struct npc_ascension_reaper_spectral_scythe : public ScriptedAI
{
    explicit npc_ascension_reaper_spectral_scythe(Creature* creature) : ScriptedAI(creature) { }

    void UpdateAI(uint32) override
    {
        Unit* victim = me->GetVictim();
        if (!victim || !victim->IsAlive() || !me->IsValidAttackTarget(victim))
            victim = AssistOwner();

        if (!victim)
            return;

        if (!me->GetCurrentSpell(CURRENT_MELEE_SPELL) && !me->HasUnitState(UNIT_STATE_CASTING))
            me->CastSpell(victim, SpellScytheSweep, false);

        DoMeleeAttackIfReady();
    }

private:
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
};
}

void SendAscensionReaperScythesToSoulStrikeTarget(Player* owner, Unit* target)
{
    if (!owner || !target || !target->IsAlive())
        return;

    for (Unit* controlled : owner->m_Controlled)
    {
        Creature* scythe = controlled ? controlled->ToCreature() : nullptr;
        if (!scythe || scythe->GetEntry() != NpcSpectralScythe || !scythe->IsAlive() || !scythe->IsAIEnabled ||
            scythe->GetVictim() == target || !scythe->IsValidAttackTarget(target))
            continue;

        uint32 const createdBy = scythe->GetUInt32Value(UNIT_CREATED_BY_SPELL);
        if (createdBy == SpellSpectralScythe || createdBy == SpellSpectralScytheSpiritCulling)
            scythe->AI()->AttackStart(target);
    }
}

void AddSC_AscensionReaperSpectralScythe()
{
    RegisterSpellScript(spell_ascension_reaper_spectral_scythe);
    RegisterSpellScript(spell_ascension_reaper_scythe_sweep);
    RegisterCreatureAI(npc_ascension_reaper_spectral_scythe);
}
