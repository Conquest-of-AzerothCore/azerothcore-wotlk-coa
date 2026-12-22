/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "CoAWinterVeilGreench.h"
#include "CellImpl.h"
#include "EventMap.h"
#include "Containers.h"
#include "CreatureScript.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "ObjectAccessor.h"
#include "GameObjectScript.h"
#include "GridNotifiers.h"
#include "Player.h"
#include "PlayerScript.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "TemporarySummon.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "UnitScript.h"
#include "SpellScriptLoader.h"
#include <list>

using namespace Greench;

namespace
{
constexpr float BOMB_BOT_TRIGGER_RANGE = 3.0f;
constexpr float BOMB_BOT_SEARCH_RANGE = 60.0f;
constexpr float BOMB_BOT_WALK_RATE = 0.432f;
constexpr float BOMB_BOT_RUN_RATE = 0.411429f;
constexpr float TREE_CLEANSE_RANGE = 5.0f;
constexpr float TREE_SAFE_DISTANCE = 20.0f;
constexpr float BELLY_FLOP_TANK_PCT = 15.0f;
constexpr float AVALANCHE_PCT_PER_STACK = 0.56f;
constexpr float WAVE_SEARCH_RANGE = 80.0f;
constexpr float SNOWMAN_RANGE = 25.0f;
constexpr uint32 SNOWMAN_THROW_MS = 4000;
constexpr float SNOWMAN_SNOWBALL_PCT = 4.0f;
constexpr uint32 NPC_TEXT_GREATFATHER = 9426000;
constexpr uint8 SAY_WINTER_PULL = 2;
constexpr uint32 BOSS_BOUND_CHECK_MS = 2000;
constexpr uint32 TREE_CHECK_MS = 500;

enum GreenchAddEvents : uint32
{
    EVENT_SNOWBALL = 1,
    EVENT_CHECK,
};

struct WaveMobStats
{
    uint32 health;
    float meleePct;
};

WaveMobStats StatsFor(uint32 entry)
{
    switch (entry)
    {
        case NPC_WAVE_BRUTE:   return { 300000, 8.0f };
        case NPC_WAVE_GREMLIN: return { 40000, 2.0f };
        default:               return { 80000, 2.0f };
    }
}

std::list<Player*> PlayersNear(WorldObject* source, float range, bool skipGameMasters)
{
    std::list<Player*> players;
    Acore::AnyPlayerInObjectRangeCheck check(source, range, true, skipGameMasters);
    Acore::PlayerListSearcher<Acore::AnyPlayerInObjectRangeCheck> searcher(source, players, check);
    Cell::VisitObjects(source, searcher, range);
    return players;
}

bool InsideArena(Creature* me, Unit const* who)
{
    TempSummon* summon = me->ToTempSummon();
    Unit* summoner = summon ? summon->GetSummonerUnit() : nullptr;
    Creature* boss = summoner ? summoner->ToCreature() : nullptr;
    if (!boss)
        return true;
    Position const& home = boss->GetHomePosition();
    return who->GetExactDist2d(home.GetPositionX(), home.GetPositionY()) <= LoadSettings().radii.encounter;
}
}

struct npc_greench_bomb_bot : public ScriptedAI
{
    explicit npc_greench_bomb_bot(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        me->SetReactState(REACT_PASSIVE);
        me->SetSpeedRate(MOVE_WALK, BOMB_BOT_WALK_RATE);
        me->SetSpeedRate(MOVE_RUN, BOMB_BOT_RUN_RATE);
    }

    void Reset() override
    {
        _exploded = false;
    }

    void AttackStart(Unit*) override { }

    void JustDied(Unit*) override
    {
        ClearBeam();
        me->DespawnOrUnsummon(2s);
    }

    void UpdateAI(uint32) override
    {
        if (_exploded || !me->IsAlive())
            return;

        Player* target = ObjectAccessor::GetPlayer(*me, _target);
        if (!target || !target->IsAlive() || target->IsGameMaster() || !target->IsInMap(me) || !InsideArena(me, target))
        {
            target = nullptr;
            std::list<Player*> players = PlayersNear(me, BOMB_BOT_SEARCH_RANGE, true);
            players.remove_if([this](Player* player) { return !InsideArena(me, player); });
            if (players.empty())
            {
                if (_target)
                {
                    _target.Clear();
                    me->GetMotionMaster()->Clear();
                    me->StopMoving();
                }
                ClearBeam();
                return;
            }
            target = Acore::Containers::SelectRandomContainerElement(players);
            _target = target->GetGUID();
            me->GetMotionMaster()->Clear();
            me->GetMotionMaster()->MoveFollow(target, 0.5f, 0.0f);
            me->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, target->GetGUID());
            me->SetUInt32Value(UNIT_CHANNEL_SPELL, SPELL_BOMB_BOT_BEAM);
        }

        if (me->IsWithinDistInMap(target, BOMB_BOT_TRIGGER_RANGE))
        {
            _exploded = true;
            ClearBeam();
            DoCastSelf(SPELL_BOMB_BOT_EXPLOSION, true);
            me->DespawnOrUnsummon(500ms);
        }
    }

private:
    void ClearBeam()
    {
        me->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, ObjectGuid::Empty);
        me->SetUInt32Value(UNIT_CHANNEL_SPELL, 0);
    }

    ObjectGuid _target;
    bool _exploded = false;
};

struct npc_greench_wave_mob : public ScriptedAI
{
    explicit npc_greench_wave_mob(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        uint32 const health = StatsFor(me->GetEntry()).health;
        me->SetCreateHealth(health);
        me->SetStatFlatModifier(UNIT_MOD_HEALTH, BASE_VALUE, float(health));
        me->SetMaxHealth(health);
        me->SetHealth(health);
    }

    void IsSummonedBy(WorldObject*) override
    {
        PickTarget();
    }

    bool CanAIAttack(Unit const* target) const override
    {
        return (target->IsPlayer() || target->IsControlledByPlayer()) && InsideArena(me, target);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (who->IsPlayer() || who->IsControlledByPlayer())
            ScriptedAI::MoveInLineOfSight(who);
    }

    void AttackStart(Unit* who) override
    {
        if (me->GetEntry() != NPC_WAVE_SNOWMAN)
        {
            ScriptedAI::AttackStart(who);
            return;
        }
        if (who && me->Attack(who, true))
            me->GetMotionMaster()->MoveChase(who, SNOWMAN_RANGE);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
        {
            PickTarget();
            return;
        }

        if (me->GetEntry() == NPC_WAVE_SNOWMAN)
        {
            _events.Update(diff);
            if (_events.ExecuteEvent() == EVENT_SNOWBALL)
            {
                Unit* victim = me->GetVictim();
                if (me->IsWithinDistInMap(victim, SNOWMAN_RANGE + 5.0f) && me->IsWithinLOSInMap(victim))
                {
                    me->CastSpell(victim, SPELL_SNOWBALL_BARRAGE, true);
                    _events.ScheduleEvent(EVENT_SNOWBALL, Milliseconds(SNOWMAN_THROW_MS));
                }
                else
                    _events.ScheduleEvent(EVENT_SNOWBALL, 1ms);
            }
        }

        DoMeleeAttackIfReady();
    }

private:
    void PickTarget()
    {
        std::list<Player*> players = PlayersNear(me, WAVE_SEARCH_RANGE, true);
        players.remove_if([this](Player* player) { return !InsideArena(me, player); });
        if (players.empty())
            return;
        Player* target = Acore::Containers::SelectRandomContainerElement(players);
        me->EngageWithTarget(target);
        AttackStart(target);
    }

    EventMap _events = [] { EventMap events; events.ScheduleEvent(EVENT_SNOWBALL, 2s); return events; }();
};

class npc_greench_greatfather_winter : public CreatureScript
{
public:
    npc_greench_greatfather_winter() : CreatureScript("npc_greench_greatfather_winter") { }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        ClearGossipMenuFor(player);
        if (Creature* boss = Boss(creature))
            if (!boss->AI()->GetData(DATA_PULL_ALLOWED) && boss->AI()->GetData(DATA_PHASE) == PHASE_PATROL)
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, "We will bring him down, Greatfather. Leave him to us!", GOSSIP_SENDER_MAIN,
                    GOSSIP_ACTION_INFO_DEF + 1);
        SendGossipMenuFor(player, NPC_TEXT_GREATFATHER, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32, uint32 action) override
    {
        CloseGossipMenuFor(player);
        if (action != GOSSIP_ACTION_INFO_DEF + 1)
            return true;
        Creature* boss = Boss(creature);
        if (!boss || boss->AI()->GetData(DATA_PULL_ALLOWED))
            return true;
        boss->AI()->DoAction(ACTION_ALLOW_PULL);
        if (creature->AI())
            creature->AI()->Talk(SAY_WINTER_PULL, player);
        return true;
    }

private:
    static Creature* Boss(Creature* winter)
    {
        TempSummon* summon = winter->ToTempSummon();
        Unit* summoner = summon ? summon->GetSummonerUnit() : nullptr;
        Creature* boss = summoner ? summoner->ToCreature() : nullptr;
        return boss && boss->IsAlive() && boss->AI() ? boss : nullptr;
    }
};

struct go_greench_boss_bound : public GameObjectAI
{
    explicit go_greench_boss_bound(GameObject* go) : GameObjectAI(go) { }

    void SetGUID(ObjectGuid const& guid, int32) override
    {
        _boss = guid;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!_boss)
            return;
        _events.Update(diff);
        if (_events.ExecuteEvent() != EVENT_CHECK)
            return;
        _events.ScheduleEvent(EVENT_CHECK, Milliseconds(BOSS_BOUND_CHECK_MS));

        Creature* boss = ObjectAccessor::GetCreature(*me, _boss);
        if (!boss || !boss->IsInWorld() || !boss->IsAlive())
        {
            _boss.Clear();
            me->Delete();
        }
    }

private:
    ObjectGuid _boss;
    EventMap _events = [] { EventMap events; events.ScheduleEvent(EVENT_CHECK, Milliseconds(BOSS_BOUND_CHECK_MS)); return events; }();
};

GameObjectAI* Greench::NewBossBoundAI(GameObject* go)
{
    return new go_greench_boss_bound(go);
}

struct go_greench_tree : public GameObjectAI
{
    explicit go_greench_tree(GameObject* go) : GameObjectAI(go) { }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);
        if (_events.ExecuteEvent() != EVENT_CHECK)
            return;
        _events.ScheduleEvent(EVENT_CHECK, Milliseconds(TREE_CHECK_MS));

        if (Creature* boss = FindActiveBoss())
            if (boss->IsInMap(me) && boss->GetExactDist2d(me) < TREE_SAFE_DISTANCE)
                return;

        for (Player* player : PlayersNear(me, TREE_CLEANSE_RANGE, false))
            player->RemoveAurasDueToSpell(SPELL_HEART_SHRINK);
    }

private:
    EventMap _events = [] { EventMap events; events.ScheduleEvent(EVENT_CHECK, Milliseconds(TREE_CHECK_MS)); return events; }();
};

class go_greench_suspicious_present : public GameObjectScript
{
public:
    go_greench_suspicious_present() : GameObjectScript("go_greench_suspicious_present") { }

    GameObjectAI* GetAI(GameObject* go) const override
    {
        return new go_greench_boss_bound(go);
    }

    bool OnGossipHello(Player* player, GameObject* go) override
    {
        if (!go->isSpawned() || go->HasGameObjectFlag(GO_FLAG_IN_USE))
            return true;
        go->SetGameObjectFlag(GO_FLAG_IN_USE);
        player->CastSpell(player, SPELL_FESTIVE_CHEER, true);
        go->SetRespawnTime(0);
        go->Delete();
        return true;
    }
};

class spell_greench_health_pct_damage : public SpellScript
{
    PrepareSpellScript(spell_greench_health_pct_damage);

    void HandleDamage(SpellEffIndex)
    {
        Unit* target = GetHitUnit();
        if (!target)
            return;

        float pct = 0.0f;
        switch (GetSpellInfo()->Id)
        {
            case SPELL_LUMP_OF_COAL:       pct = 8.0f; break;
            case SPELL_BOMB_BOT_EXPLOSION: pct = 60.0f; break;
            case SPELL_PRESENT_BOMB:       pct = 15.0f; break;
            case SPELL_SNOWBALL_BARRAGE:
                pct = GetCaster() && GetCaster()->GetEntry() == NPC_WAVE_SNOWMAN ? SNOWMAN_SNOWBALL_PCT : 15.0f;
                break;
            case SPELL_TANTRUM:            pct = 20.0f; break;
            case SPELL_BELLY_FLOP:
            {
                Unit* caster = GetCaster();
                if (caster && caster->GetVictim() == target)
                {
                    pct = BELLY_FLOP_TANK_PCT;
                    break;
                }
                float const dist = caster ? caster->GetDistance(target) : 0.0f;
                pct = CoAGreench::FalloffPct(dist, 25.0f, 6.0f, 10.0f, 40.0f);
                break;
            }
            default:
                return;
        }

        SetEffectValue(int32(CoAGreench::PctOfMaxHealth(target->GetMaxHealth(), pct * float(SpellDamagePct()) / 100.0f)));
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_greench_health_pct_damage::HandleDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

class spell_greench_avalanche : public AuraScript
{
    PrepareAuraScript(spell_greench_avalanche);

    void CalculateAmount(AuraEffect const*, int32& amount, bool& canBeRecalculated)
    {
        canBeRecalculated = true;
        if (Unit* owner = GetUnitOwner())
            amount = int32(CoAGreench::PctOfMaxHealth(owner->GetMaxHealth(), AVALANCHE_PCT_PER_STACK * float(SpellDamagePct()) / 100.0f));
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_greench_avalanche::CalculateAmount, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
    }
};

class spell_greench_blizzard : public AuraScript
{
    PrepareAuraScript(spell_greench_blizzard);

    void CalculateAmount(AuraEffect const*, int32& amount, bool&)
    {
        amount = amount * int32(SpellDamagePct()) / 100;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_greench_blizzard::CalculateAmount, EFFECT_0,
            SPELL_AURA_PERIODIC_DAMAGE_PERCENT);
    }
};

class greench_percent_tick : public UnitScript
{
public:
    greench_percent_tick() : UnitScript("greench_percent_tick", true,
        { UNITHOOK_MODIFY_PERIODIC_DAMAGE_AURAS_TICK }) { }

    void ModifyPeriodicDamageAurasTick(Unit*, Unit*, uint32& damage, SpellInfo const* spellInfo) override
    {
        if (!spellInfo || SpellDamagePct() == 100)
            return;
        if (spellInfo->Id == SPELL_HEART_SHRINK || spellInfo->Id == SPELL_GIFT_WRAP)
            damage = uint32(uint64(damage) * SpellDamagePct() / 100);
    }
};

class greench_heart_shrink_leave_combat : public PlayerScript
{
public:
    greench_heart_shrink_leave_combat() : PlayerScript("greench_heart_shrink_leave_combat",
        { PLAYERHOOK_ON_PLAYER_LEAVE_COMBAT }) { }

    void OnPlayerLeaveCombat(Player* player) override
    {
        player->RemoveAurasDueToSpell(SPELL_HEART_SHRINK);
    }
};

class greench_healer_credit : public UnitScript
{
public:
    greench_healer_credit() : UnitScript("greench_healer_credit", true, { UNITHOOK_ON_HEAL }) { }

    void OnHeal(Unit* healer, Unit* receiver, uint32& gain) override
    {
        if (!gain || !healer || !receiver)
            return;
        Player* player = healer->GetCharmerOrOwnerPlayerOrPlayerItself();
        if (!player || !receiver->IsPlayer() || receiver->GetCharmerOrOwnerPlayerOrPlayerItself() == player)
            return;
        if (healer->GetZoneId() != CoAGreench::WinterspringZone)
            return;
        ActiveBoss const active = Active().Get();
        if (!active.guid || healer->GetMapId() != active.mapId)
            return;
        Creature* boss = healer->GetMap()->GetCreature(active.guid);
        if (boss && boss->IsAlive() && boss->AI() && receiver->IsInCombatWith(boss))
            boss->AI()->SetGUID(player->GetGUID(), DATA_HEALER);
    }
};

class greench_wave_melee : public UnitScript
{
public:
    greench_wave_melee() : UnitScript("greench_wave_melee", true, { UNITHOOK_MODIFY_MELEE_DAMAGE }) { }

    void ModifyMeleeDamage(Unit* target, Unit* attacker, uint32& damage) override
    {
        if (!target || !attacker || !attacker->IsCreature())
            return;
        switch (attacker->GetEntry())
        {
            case NPC_WAVE_BRUTE:
            case NPC_WAVE_GREMLIN:
            case NPC_WAVE_SNOWMAN:
                damage = target->MeleeDamageBonusTaken(attacker, uint32(uint64(CoAGreench::PctOfMaxHealth(
                    target->GetMaxHealth(), StatsFor(attacker->GetEntry()).meleePct)) * MeleeDamagePct() / 100),
                    BASE_ATTACK);
                break;
            default:
                break;
        }
    }
};

void AddSC_CoAWinterVeilGreenchAdds()
{
    RegisterCreatureAI(npc_greench_bomb_bot);
    RegisterCreatureAI(npc_greench_wave_mob);
    new greench_wave_melee();
    new greench_percent_tick();
    new greench_healer_credit();
    new greench_heart_shrink_leave_combat();
    new npc_greench_greatfather_winter();
    RegisterGameObjectAI(go_greench_tree);
    new go_greench_suspicious_present();
    RegisterSpellScript(spell_greench_health_pct_damage);
    RegisterSpellScript(spell_greench_avalanche);
    RegisterSpellScript(spell_greench_blizzard);
}
