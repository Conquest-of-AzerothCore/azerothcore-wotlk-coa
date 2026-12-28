/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "CreatureScript.h"
#include "MoveSplineInit.h"
#include "PassiveAI.h"
#include "ScriptedCreature.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include "gnomeregan.h"

#define RegisterGnomereganCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetGnomereganAI)

enum Spells
{
    SPELL_FIERCE_BLOW           = 975011,
    SPELL_LAG                   = 2102809,
    SPELL_LOW_PING              = 2102810,
    SPELL_HIGH_PING             = 2102811,
    SPELL_BAN_HAMMER            = 2102812,
    SPELL_DUPE_BUG_DETECTED     = 2102813,
    SPELL_DUPE                  = 2102815,
    SPELL_HOT_FIX               = 2102816,
    SPELL_BATTLE_DOT_NET        = 2102818,
    SPELL_HOT_FIX_HEAL          = 2102822
};

enum Events
{
    EVENT_FIERCE_BLOW           = 1,
    EVENT_BAN_HAMMER            = 2,
    EVENT_LAG                   = 3,
    EVENT_DUPE_BUG_DETECTED     = 4,
    EVENT_HOT_FIX               = 5,
    EVENT_BATTLE_DOT_NET        = 6
};

enum Misc
{
    DATA_LIVING_BUGS            = 1,
    NPC_BUG                     = 7732,
    BUG_NORMAL_LEVEL            = 26,
    BUG_NORMAL_HEALTH           = 137,
    BUG_SAFETY_LIMIT            = 40
};

constexpr Milliseconds BugLifetime = 30s;
constexpr float BugWanderDistance = 5.0f;
constexpr float BattleDotNetRange = 100.0f;

struct boss_techbot : public ScriptedAI
{
    explicit boss_techbot(Creature* creature) : ScriptedAI(creature), _bugs(creature) { }

    void Reset() override
    {
        _events.Reset();
        _bugs.DespawnAll();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        _events.ScheduleEvent(EVENT_FIERCE_BLOW, 8s);
        _events.ScheduleEvent(EVENT_BAN_HAMMER, 10s);
        _events.ScheduleEvent(EVENT_LAG, 27s);
        _events.ScheduleEvent(EVENT_HOT_FIX, 41s);
        _events.ScheduleEvent(EVENT_BATTLE_DOT_NET, 45s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _events.Reset();
        _bugs.DespawnAll();
    }

    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() != NPC_BUG)
            return;

        _bugs.Summon(summon);
        summon->SetFaction(me->GetFaction());
        if (me->GetMap()->GetSpawnMode() != DUNGEON_DIFFICULTY_NORMAL)
            return;

        summon->SetLevel(BUG_NORMAL_LEVEL);
        summon->SetCreateHealth(BUG_NORMAL_HEALTH);
        summon->SetStatFlatModifier(UNIT_MOD_HEALTH, BASE_VALUE, BUG_NORMAL_HEALTH);
        summon->SetMaxHealth(BUG_NORMAL_HEALTH);
        summon->SetHealth(BUG_NORMAL_HEALTH);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _bugs.Despawn(summon);
    }

    void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
    {
        _bugs.Despawn(summon);
    }

    uint32 GetData(uint32 type) const override
    {
        return type == DATA_LIVING_BUGS ? _bugs.size() : 0;
    }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id == SPELL_LAG)
            _events.ScheduleEvent(EVENT_DUPE_BUG_DETECTED, 0ms);
        else if (spell->Id == SPELL_HOT_FIX)
            ConsumeBugs();
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        StopPatrolWalk();
        _events.Update(diff);
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (IsFierceBlowAboutToLand())
        {
            DoMeleeAttackIfReady();
            return;
        }

        switch (_events.ExecuteEvent())
        {
            case EVENT_FIERCE_BLOW:
                RepeatAfter(DoCastVictim(SPELL_FIERCE_BLOW), randtime(5s, 23s));
                break;
            case EVENT_BAN_HAMMER:
                RepeatAfter(DoCastVictim(SPELL_BAN_HAMMER), 40s);
                break;
            case EVENT_LAG:
                RepeatAfter(DoCastSelf(SPELL_LAG), 40s);
                break;
            case EVENT_DUPE_BUG_DETECTED:
                if (DoCastSelf(SPELL_DUPE_BUG_DETECTED) != SPELL_CAST_OK)
                    _events.Repeat(1s);
                break;
            case EVENT_HOT_FIX:
                RepeatAfter(DoCastSelf(SPELL_HOT_FIX), 20s);
                break;
            case EVENT_BATTLE_DOT_NET:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, BattleDotNetRange, true, false))
                    RepeatAfter(DoCast(target, SPELL_BATTLE_DOT_NET), 40s);
                else
                    _events.Repeat(40s);
                break;
            default:
                break;
        }

        DoMeleeAttackIfReady();
    }

private:
    void StopPatrolWalk()
    {
        if (me->HasUnitState(UNIT_STATE_ROAMING_MOVE) && !me->HasUnitState(UNIT_STATE_CHASE_MOVE))
            me->StopMoving();
    }

    bool IsFierceBlowAboutToLand() const
    {
        return me->GetCurrentSpell(CURRENT_MELEE_SPELL) && me->IsWithinMeleeRange(me->GetVictim());
    }

    void RepeatAfter(SpellCastResult result, Milliseconds interval)
    {
        _events.Repeat(result == SPELL_CAST_OK ? interval : 1s);
    }

    void ConsumeBugs()
    {
        GuidList const bugs(_bugs.begin(), _bugs.end());
        for (ObjectGuid const& guid : bugs)
        {
            Creature* bug = ObjectAccessor::GetCreature(*me, guid);
            if (!bug || !bug->IsAlive())
                continue;

            bug->CastCustomSpell(SPELL_HOT_FIX_HEAL, SPELLVALUE_BASE_POINT0, int32(bug->GetMaxHealth()), me, true);
            bug->KillSelf();
        }
    }

    EventMap _events;
    SummonList _bugs;
};

struct npc_techbot_bug : public PassiveAI
{
    explicit npc_techbot_bug(Creature* creature) : PassiveAI(creature) { }

    void OnSpellCast(SpellInfo const* spell) override
    {
        if (spell->Id != SPELL_DUPE)
            return;

        TempSummon* summon = me->ToTempSummon();
        Creature* techbot = summon ? summon->GetSummonerCreatureBase() : nullptr;
        if (techbot && techbot->IsAlive() && techbot->IsInCombat() &&
            techbot->AI()->GetData(DATA_LIVING_BUGS) < BUG_SAFETY_LIMIT)
            techbot->SummonCreature(NPC_BUG, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, BugLifetime.count());
    }

    void UpdateAI(uint32 /*diff*/) override
    {
        if (!me->HasUnitState(UNIT_STATE_CASTING))
            DoCastSelf(SPELL_DUPE);

        if (me->movespline->Finalized() && !me->HasUnitState(UNIT_STATE_ROOT | UNIT_STATE_LOST_CONTROL))
            WalkToRandomPoint();
    }

private:
    void WalkToRandomPoint()
    {
        Position destination = me->GetHomePosition();
        me->MovePositionToFirstCollision(destination, frand(1.0f, BugWanderDistance), frand(0.0f, 2.0f * float(M_PI)));

        Movement::MoveSplineInit init(me);
        init.MoveTo(destination.GetPositionX(), destination.GetPositionY(), destination.GetPositionZ(), true);
        init.SetWalk(true);
        init.Launch();
    }
};

class spell_techbot_lag : public AuraScript
{
    PrepareAuraScript(spell_techbot_lag);

    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_LOW_PING, SPELL_HIGH_PING });
    }

    void OnPeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* target = GetTarget();
        target->CastSpell(target, RAND(SPELL_LOW_PING, SPELL_HIGH_PING), true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_techbot_lag::OnPeriodic, EFFECT_0,
            SPELL_AURA_PERIODIC_DUMMY);
    }
};

void AddSC_boss_techbot()
{
    RegisterGnomereganCreatureAI(boss_techbot);
    RegisterGnomereganCreatureAI(npc_techbot_bug);
    RegisterSpellScript(spell_techbot_lag);
}
