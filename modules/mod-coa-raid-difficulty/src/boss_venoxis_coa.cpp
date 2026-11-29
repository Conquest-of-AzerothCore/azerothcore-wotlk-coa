/*
 * High Priest Venoxis with Ascension's spells.
 *
 * Kit: Ascension's block 2118000-2118087. Timings: a Bronzebeard kill on video
 * (Ascension's mechanics, read off his cast bar at 10 frames a second), see
 * raid-difficulty-werkzeug/zg-video-zeitplan.json. Holy Nova, Renew and Fierce Blow
 * repeat as in the CoA combat log of 2026-08-02.
 *
 *   Troll form
 *     Holy Nova     first 7s,  every 17s   15 yards around him; heals him and
 *                                          his cobras for 6% of his health
 *     Renew         first 16s, every 28s   on himself, 2% of his health every 3s
 *     Holy Wrath    first 18s, every 15s   on the tank, arcs on
 *     Holy Fire     first 22s, every 10s   random player, hit and burn
 *
 *   At 50% (the video: 47-50%) he drains the Avatar of Hethiss (see LoaAvatar),
 *   taking ~1% damage while it dies; then the Gift of the Blood God and his
 *   snake form.
 *
 *   Snake form, when the avatar dies
 *     Toxic Bombardement  first 1s,  every 15s   toxic cloud at a random player
 *     Parasitic Poison    first 3s,  every 15s   random player; when it ends or
 *                                                is dispelled, three Parasitic
 *                                                Serpents break out
 *     Venom Spit          first 5s,  every 10s   everyone in front, stacks
 *                                                Virulent Poison
 *     Corpse Explosion    first 20s, every 40s   every snake corpse nearby
 *                                                bursts and leaves acid; Mythic
 *                                                and Ascended only (tester, round
 *                                                5; live logs: 19.9-21.4s after
 *                                                Poisonous Fangs)
 *     Poisonous Fangs     passive, his hits apply Virulent Poison
 *
 *   Both forms
 *     Fierce Blow   tank, first 6.7-17.3s, then every 6-10s
 *
 * Decided here, not in the data:
 *   - Holy Wrath jumps up to 4 times, 10 yards each, +50% per jump minus 2%
 *     per player above 10 (the tooltip's rule);
 *   - the transform is his own Aspect of Hethiss (2118023) instead of the
 *     stock snake spell;
 *   - Thrash and the frenzy at 20% stay from stock.
 */

#include "CreatureScript.h"
#include "ScriptedCreature.h"
#include "SmartAI.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "../../../src/server/scripts/EasternKingdoms/ZulGurub/zulgurub.h"
#include "zg_coa_common.h"
#include "zg_coa_leash.h"

#include <list>

using namespace coa_zg;

namespace
{
    enum Says
    {
        SAY_TRANSFORM = 1,
        SAY_DEATH     = 2
    };

    enum Spells
    {
        SPELL_THRASH               = 3391,
        SPELL_FRENZY               = 8269,

        SPELL_RENEW                = 2118001,
        SPELL_HOLY_NOVA            = 2118002,
        SPELL_HOLY_NOVA_HIT        = 2118003,
        SPELL_HOLY_NOVA_HEAL       = 2118007,
        INFO_HOLY_FIRE             = 2118008,
        SPELL_HOLY_FIRE            = 2118012,
        SPELL_HOLY_FIRE_DOT        = 2118013,
        SPELL_HOLY_FIRE_HIT        = 2118014,
        INFO_HOLY_WRATH            = 2118016,
        SPELL_HOLY_WRATH           = 2118020,
        SPELL_HOLY_WRATH_HIT       = 2118021,
        SPELL_DRAIN_POWER          = 2118022,
        SPELL_ASPECT_OF_HETHISS    = 2118023,
        SPELL_GIFT_OF_THE_BLOOD_GOD = 2118024,
        SPELL_POISONOUS_FANGS      = 2118025,
        SPELL_VIRULENT_POISON      = 2118026,
        SPELL_VENOM_SPIT           = 2118030,
        SPELL_VENOM_SPIT_HIT       = 2118031,
        SPELL_TOXIC_BOMBARDEMENT   = 2118035,
        SPELL_PARASITIC_POISON     = 2118040,
        SPELL_PARASITIC_POISON_DOT = 2118041,
        SPELL_CORPSE_EXPLOSION     = 2118045,
        SPELL_ACID_BURST           = 2118078,
        SPELL_ACID_POOL            = 2118082,
    };

    enum Npcs
    {
        NPC_VENOXIS           = 14507,
        NPC_RAZZASHI_COBRA    = 11373,
        NPC_PARASITIC_SERPENT = 14884,
        NPC_WORLD_TRIGGER     = 12999,
        NPC_AVATAR_OF_HETHISS = 666991
    };

    enum Events
    {
        EVENT_THRASH = 1,
        EVENT_HOLY_NOVA,
        EVENT_RENEW,
        EVENT_HOLY_WRATH,
        EVENT_HOLY_FIRE,
        EVENT_TOXIC_BOMBARDEMENT,
        EVENT_PARASITIC_POISON,
        EVENT_VENOM_SPIT,
        EVENT_CORPSE_EXPLOSION,
        EVENT_FIERCE_BLOW,
    };

    enum Phases
    {
        PHASE_TROLL = 1,
        PHASE_SNAKE = 2
    };

    constexpr float HOLY_NOVA_RANGE  = 15.0f;
    constexpr float WRATH_JUMP_RANGE = 10.0f;
    constexpr uint8 WRATH_JUMPS      = 4;
    constexpr uint8 PARASITIC_SERPENTS = 3;
    constexpr float SERPENT_PREY_THREAT = 1000000.0f;
    constexpr float SPIT_RANGE       = 60.0f;
    constexpr float SPIT_ARC         = float(M_PI) / 2;
    constexpr float CORPSE_RANGE     = 80.0f;
    constexpr float VENOXIS_RANGE    = 200.0f;
    constexpr uint8 CORPSE_EXPLOSION_MIN_SPAWN_MODE = 2;
    // His four arena cobras stand 6.6 to 15.8 yards from his spawn; no other cobra is this close.
    constexpr float COBRA_POST_RANGE = 30.0f;

    struct boss_venoxis_coa : public BossAI
    {
        boss_venoxis_coa(Creature* creature) : BossAI(creature, DATA_VENOXIS)
        {
            SetBoundary(coa_zg::LeashFor(DATA_VENOXIS));
        }

        void Reset() override
        {
            BossAI::Reset();
            me->RemoveAllAuras();
            me->RemoveAllDynObjects();
            _avatar.Restore(me);
            _snake = false;
            _frenzied = false;
            _burst.clear();
        }

        void JustEngagedWith(Unit* who) override
        {
            BossAI::JustEngagedWith(who);
            _avatar.Restore(me);
            _companions = Companions(me, NPC_RAZZASHI_COBRA, COBRA_POST_RANGE);

            events.SetPhase(PHASE_TROLL);
            events.ScheduleEvent(EVENT_THRASH, 8s);
            events.ScheduleEvent(EVENT_HOLY_NOVA, 7s, 0, PHASE_TROLL);
            events.ScheduleEvent(EVENT_RENEW, 16s, 0, PHASE_TROLL);
            events.ScheduleEvent(EVENT_HOLY_WRATH, 18s, 0, PHASE_TROLL);
            events.ScheduleEvent(EVENT_HOLY_FIRE, 22s, 0, PHASE_TROLL);
            events.ScheduleEvent(EVENT_FIERCE_BLOW, FIERCE_BLOW_FIRST_MIN, FIERCE_BLOW_FIRST_MAX);
        }

        void JustDied(Unit* killer) override
        {
            BossAI::JustDied(killer);
            Talk(SAY_DEATH);
            _avatar.Release(me);
            me->RemoveAllAuras();
            me->RemoveAllDynObjects();
        }

        void EnterEvadeMode(EvadeReason why) override
        {
            ResetEncounter(me, why, _companions);
            BossAI::EnterEvadeMode(why);
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType type, SpellSchoolMask school) override
        {
            BossAI::DamageTaken(attacker, damage, type, school);

            if (!_snake && me->HealthBelowPctDamaged(50, damage))
            {
                _snake = true;
                if (!_avatar.Drain(me))
                    TakeSnakeForm();
            }

            if (!_frenzied && me->HealthBelowPctDamaged(20, damage))
            {
                _frenzied = true;
                DoCastSelf(SPELL_FRENZY, true);
            }
        }

        void TakeSnakeForm()
        {
            me->InterruptNonMeleeSpells(false);
            DoCastSelf(SPELL_GIFT_OF_THE_BLOOD_GOD, true);
            DoCastSelf(SPELL_ASPECT_OF_HETHISS, true);
            DoCastSelf(SPELL_POISONOUS_FANGS, true);
            Talk(SAY_TRANSFORM);
            DoResetThreatList();

            events.SetPhase(PHASE_SNAKE);
            events.ScheduleEvent(EVENT_TOXIC_BOMBARDEMENT, 1s, 0, PHASE_SNAKE);
            events.ScheduleEvent(EVENT_PARASITIC_POISON, 3s, 0, PHASE_SNAKE);
            events.ScheduleEvent(EVENT_VENOM_SPIT, 5s, 0, PHASE_SNAKE);
            if (me->GetMap()->GetSpawnMode() >= CORPSE_EXPLOSION_MIN_SPAWN_MODE)
                events.ScheduleEvent(EVENT_CORPSE_EXPLOSION, 20s, 0, PHASE_SNAKE);
        }

        // The casts are dummies; what they do happens when they finish.
        void OnSpellCast(SpellInfo const* spell) override
        {
            BossAI::OnSpellCast(spell);

            switch (spell->Id)
            {
                case SPELL_HOLY_NOVA:
                    HolyNova();
                    break;
                case SPELL_HOLY_WRATH:
                    HolyWrath();
                    break;
                case SPELL_HOLY_FIRE:
                    if (Unit* target = ObjectAccessor::GetUnit(*me, _target))
                    {
                        Hit(me, target, SPELL_HOLY_FIRE_HIT, Info(me, INFO_HOLY_FIRE, 0));
                        Hit(me, target, SPELL_HOLY_FIRE_DOT, Info(me, INFO_HOLY_FIRE, 1));
                    }
                    break;
                case SPELL_VENOM_SPIT:
                {
                    uint32 const poison = sSpellMgr->GetSpellIdForDifficulty(SPELL_VIRULENT_POISON, me);
                    for (Player* p : PlayersInFront(me, SPIT_RANGE, SPIT_ARC))
                    {
                        me->CastSpell(p, SPELL_VENOM_SPIT_HIT, true);
                        AddStack(me, p, poison);
                    }
                    break;
                }
                case SPELL_PARASITIC_POISON:
                    if (Unit* target = ObjectAccessor::GetUnit(*me, _target))
                        me->CastSpell(target, SPELL_PARASITIC_POISON_DOT, true);
                    break;
                case SPELL_CORPSE_EXPLOSION:
                    CorpseExplosion();
                    break;
                default:
                    break;
            }
        }

        void HolyNova()
        {
            for (Player* p : PlayersWithin(me, HOLY_NOVA_RANGE))
                me->CastSpell(p, SPELL_HOLY_NOVA_HIT, true);

            int32 heal = int32(me->CountPctFromMaxHealth(6));
            std::list<Creature*> allies;
            me->GetCreatureListWithEntryInGrid(allies, NPC_RAZZASHI_COBRA, HOLY_NOVA_RANGE);
            allies.push_back(me);
            for (Creature* ally : allies)
                if (ally->IsAlive())
                    me->CastCustomSpell(ally, SPELL_HOLY_NOVA_HEAL, &heal, nullptr, nullptr, true);
        }

        void HolyWrath()
        {
            Unit* first = ObjectAccessor::GetUnit(*me, _target);
            Player* current = first ? first->ToPlayer() : nullptr;
            if (!current)
                return;

            int32 const players = int32(Players(me, [](Player*) { return true; }).size());
            float const step = 1.0f + std::max(0, (Info(me, INFO_HOLY_WRATH, 1) - 1) - 2 * std::max(0, players - 10)) / 100.0f;
            float amount = float(Info(me, INFO_HOLY_WRATH, 0));

            std::vector<Player*> hit;
            for (uint8 i = 0; current && i <= WRATH_JUMPS; ++i)
            {
                Hit(me, current, SPELL_HOLY_WRATH_HIT, int32(amount));
                hit.push_back(current);
                amount *= step;
                current = NextInChain(me, current, WRATH_JUMP_RANGE, hit);
            }
        }

        // Every snake corpse nearby bursts once and leaves a pool of acid.
        void CorpseExplosion()
        {
            std::list<Creature*> corpses;
            me->GetCreatureListWithEntryInGrid(corpses, NPC_RAZZASHI_COBRA, CORPSE_RANGE);
            std::list<Creature*> serpents;
            me->GetCreatureListWithEntryInGrid(serpents, NPC_PARASITIC_SERPENT, CORPSE_RANGE);
            corpses.splice(corpses.end(), serpents);

            for (Creature* corpse : corpses)
            {
                if (corpse->IsAlive() || _burst.count(corpse->GetGUID()))
                    continue;
                _burst.insert(corpse->GetGUID());

                if (Creature* spot = me->SummonCreature(NPC_WORLD_TRIGGER, corpse->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN))
                {
                    spot->SetFaction(me->GetFaction());
                    spot->CastSpell(spot, SPELL_ACID_BURST, true, nullptr, nullptr, me->GetGUID());
                    spot->CastSpell(spot, SPELL_ACID_POOL, true, nullptr, nullptr, me->GetGUID());
                }
                corpse->DespawnOrUnsummon(1s);
            }
        }

        void CastOnRandom(uint32 spell)
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
            {
                _target = target->GetGUID();
                DoCast(target, spell);
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (_avatar.Consumed(me))
                TakeSnakeForm();

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            while (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_THRASH:
                        DoCastSelf(SPELL_THRASH, true);
                        events.ScheduleEvent(EVENT_THRASH, 10s, 20s);
                        break;
                    case EVENT_HOLY_NOVA:
                        DoCastSelf(SPELL_HOLY_NOVA);
                        events.ScheduleEvent(EVENT_HOLY_NOVA, 17s, 0, PHASE_TROLL);
                        break;
                    case EVENT_RENEW:
                    {
                        int32 heal = int32(me->CountPctFromMaxHealth(2));
                        me->CastCustomSpell(me, SPELL_RENEW, &heal, nullptr, nullptr, false);
                        events.ScheduleEvent(EVENT_RENEW, 28s, 0, PHASE_TROLL);
                        break;
                    }
                    case EVENT_HOLY_WRATH:
                        if (Unit* tank = me->GetVictim())
                        {
                            _target = tank->GetGUID();
                            DoCast(tank, SPELL_HOLY_WRATH);
                        }
                        events.ScheduleEvent(EVENT_HOLY_WRATH, 15s, 0, PHASE_TROLL);
                        break;
                    case EVENT_HOLY_FIRE:
                        CastOnRandom(SPELL_HOLY_FIRE);
                        events.ScheduleEvent(EVENT_HOLY_FIRE, 10s, 0, PHASE_TROLL);
                        break;
                    case EVENT_TOXIC_BOMBARDEMENT:
                        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                            me->CastSpell(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(), SPELL_TOXIC_BOMBARDEMENT, false);
                        events.ScheduleEvent(EVENT_TOXIC_BOMBARDEMENT, 15s, 0, PHASE_SNAKE);
                        break;
                    case EVENT_PARASITIC_POISON:
                        CastOnRandom(SPELL_PARASITIC_POISON);
                        events.ScheduleEvent(EVENT_PARASITIC_POISON, 15s, 0, PHASE_SNAKE);
                        break;
                    case EVENT_VENOM_SPIT:
                        DoCastVictim(SPELL_VENOM_SPIT);
                        events.ScheduleEvent(EVENT_VENOM_SPIT, 10s, 0, PHASE_SNAKE);
                        break;
                    case EVENT_CORPSE_EXPLOSION:
                        DoCastSelf(SPELL_CORPSE_EXPLOSION);
                        events.ScheduleEvent(EVENT_CORPSE_EXPLOSION, 40s, 0, PHASE_SNAKE);
                        break;
                }

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    break;
            }

            DoMeleeAttackIfReady();
        }

    private:
        bool _snake = false;
        bool _frenzied = false;
        LoaAvatar _avatar{ NPC_AVATAR_OF_HETHISS, SPELL_DRAIN_POWER };
        ObjectGuid _target;
        GuidSet _burst;
        SpawnIds _companions;
    };

    // A cobra that cannot reach its target drops it for another one, or goes
    // back to its post when no other target is left (tester, round 12). Its
    // path to a player on the Coil stairs or wall ends below the ledge, out of
    // melee range: the chase stops there without marking the target
    // unreachable, and in a raid the core only regenerates a creature that is
    // marked, so the cobra stood there for the rest of the fight. The cobra
    // keeps its own timer for standing still out of reach, the core's 10 s; a
    // rooted or stunned cobra is held, not stuck, and keeps its target.
    struct npc_razzashi_cobra_coa : public SmartAI
    {
        npc_razzashi_cobra_coa(Creature* creature) : SmartAI(creature) { }

        void UpdateAI(uint32 diff) override
        {
            SmartAI::UpdateAI(diff);

            Unit* victim = me->GetVictim();
            if (!victim || me->IsWithinMeleeRange(victim) || me->HasUnitState(UNIT_STATE_NOT_MOVE)
                || me->GetExactDist(&_standingAt) > 1.0f)
            {
                _standingAt.Relocate(me);
                _outOfReachFor = 0;
                return;
            }

            _outOfReachFor += diff;
            if (_outOfReachFor >= CombatManager::EVADE_TIMER_DURATION)
            {
                _outOfReachFor = 0;
                GiveUp(victim);
            }
        }

        void EvadeTimerExpired() override
        {
            GiveUp(ObjectAccessor::GetUnit(*me, me->GetCannotReachTarget()));
        }

    private:
        void GiveUp(Unit* unreachable)
        {
            ThreatManager& threat = me->GetThreatMgr();
            if (unreachable && threat.GetThreatListSize() > 1 && threat.IsThreatenedBy(unreachable))
            {
                _outOfReachFor = 0;
                threat.ClearThreat(unreachable);
                me->SetCannotReachTarget();
                return;
            }

            EnterEvadeMode(EVADE_REASON_NO_PATH);
        }

        Position _standingAt;
        uint32 _outOfReachFor = 0;
    };

    // Parasitic Poison: when it ends, run out or removed, three Parasitic
    // Serpents break out of the target (live log: three per poison). Each one
    // hunts its own random player from Venoxis's threat list (live: six groups,
    // every serpent on a different player). A serpent stays until killed and
    // turns on the rest of the raid when its prey dies.
    class spell_venoxis_coa_parasitic_poison : public AuraScript
    {
        PrepareAuraScript(spell_venoxis_coa_parasitic_poison);

        void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            Unit* target = GetTarget();
            Unit* caster = GetCaster();
            if (!target || !caster || !caster->IsAlive())
                return;
            Creature* boss = caster->ToCreature();
            if (!boss || !boss->AI())
                return;

            std::list<Unit*> prey;
            boss->AI()->SelectTargetList(prey, PARASITIC_SERPENTS, SelectTargetMethod::Random, 0, [](Unit* u)
            {
                return u->IsPlayer() && u->IsAlive();
            });
            if (prey.empty())
                prey.push_back(target);

            auto next = prey.begin();
            for (uint8 i = 0; i < PARASITIC_SERPENTS; ++i)
            {
                Unit* victim = *next;
                if (++next == prey.end())
                    next = prey.begin();

                Position const spot = target->GetNearPosition(2.0f, float(2 * M_PI) * i / PARASITIC_SERPENTS);
                if (Creature* serpent = boss->SummonCreature(NPC_PARASITIC_SERPENT, spot, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 120000))
                {
                    serpent->AI()->DoZoneInCombat();
                    serpent->GetThreatMgr().AddThreat(victim, SERPENT_PREY_THREAT);
                    serpent->AI()->AttackStart(victim);
                }
            }
        }

        void Register() override
        {
            AfterEffectRemove += AuraEffectRemoveFn(spell_venoxis_coa_parasitic_poison::AfterRemove, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
        }
    };

    // Poisonous Fangs of his snakes: their hits add Virulent Poison on behalf of
    // Venoxis while he fights, so it stacks with his own; otherwise the snake's.
    class spell_venoxis_coa_snake_fangs : public AuraScript
    {
        PrepareAuraScript(spell_venoxis_coa_snake_fangs);

        void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
        {
            PreventDefaultAction();
            Unit* snake = GetTarget();
            Unit* victim = eventInfo.GetActionTarget();
            if (!victim || victim == snake || !victim->IsAlive())
                return;

            Unit* source = snake;
            if (Creature* venoxis = snake->FindNearestCreature(NPC_VENOXIS, VENOXIS_RANGE))
                if (venoxis->IsInCombat())
                    source = venoxis;
            AddStack(source, victim, sSpellMgr->GetSpellIdForDifficulty(SPELL_VIRULENT_POISON, source));
        }

        void Register() override
        {
            OnEffectProc += AuraEffectProcFn(spell_venoxis_coa_snake_fangs::HandleProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
        }
    };
}

void AddCoaVenoxisScripts()
{
    RegisterZulGurubCreatureAI(boss_venoxis_coa);
    RegisterZulGurubCreatureAI(npc_razzashi_cobra_coa);
    RegisterSpellScript(spell_venoxis_coa_parasitic_poison);
    RegisterSpellScript(spell_venoxis_coa_snake_fangs);
}
