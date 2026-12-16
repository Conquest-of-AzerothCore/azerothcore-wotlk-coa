/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "CoAWinterVeilGreench.h"
#include "Chat.h"
#include "CreatureScript.h"
#include "GameObject.h"
#include "GameObjectScript.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "TemporarySummon.h"
#include <algorithm>
#include <array>
#include <cmath>

using namespace Greench;

namespace
{
enum SleighEvents : uint32
{
    EVENT_SWOOP_START = 1,
    EVENT_SWOOP_END,
    EVENT_NEXT_POINT,
    EVENT_HARNESS,
    EVENT_FORMATION,
    EVENT_FIND_WINTER,
};

enum SleighPoints : uint32
{
    POINT_CIRCLE = 1,
    POINT_CRASH  = 2,
    POINT_SWOOP_CENTER = 3,
    POINT_TEAM = 4,
    POINT_WINTER = 5,
    POINT_LEAVE = 6,
};

constexpr float FLIGHT_HEIGHT = 35.0f;
constexpr float SWOOP_HEIGHT = 8.0f;
constexpr uint32 CIRCLE_POINTS = 8;
constexpr float PATROL_HEIGHT = 35.0f;
constexpr uint32 PATROL_POINTS = 12;
constexpr uint32 REINDEER_COUNT = 4;
constexpr Milliseconds SWOOP_WINDOW = 10s;
constexpr Milliseconds SWOOP_GAP = 5s;
constexpr float FREED_SLOWDOWN = 0.85f;
constexpr float RIDE_HEIGHT = 1.0f;
constexpr float SEAT_FORWARD = 1.0f;
constexpr float SLEIGH_SCALE = 1.0f;
constexpr float LEAVE_DISTANCE = 150.0f;
constexpr float LEAVE_CLIMB = 60.0f;
constexpr Milliseconds LEAVE_DESPAWN = 30s;

struct FormationSlot
{
    uint32 entry;
    float forward;
    float side;
};

constexpr std::array<FormationSlot, REINDEER_COUNT> FORMATION =
{{
    { NPC_METZEN, 0.0f, 1.4f },
    { NPC_HARNESSED_REINDEER, 0.0f, -1.4f },
    { NPC_HARNESSED_REINDEER + 1, -5.0f, 1.4f },
    { NPC_HARNESSED_REINDEER + 2, -5.0f, -1.4f },
}};

constexpr float BODY_FORWARD = -9.0f;

constexpr uint32 FORMATION_UPDATE_MS = 250;
constexpr float FORMATION_LEAD_SECONDS = 0.35f;
constexpr float FORMATION_MIN_SPEED = 0.5f;
constexpr float FORMATION_MAX_SPEED = 3.0f;

bool IsHarnessedReindeer(uint32 entry)
{
    return entry == NPC_METZEN || (entry >= NPC_HARNESSED_REINDEER && entry <= NPC_HARNESSED_REINDEER + 2);
}

Creature* SummonerCreature(Creature* me)
{
    if (TempSummon* summon = me->ToTempSummon())
        if (Unit* summoner = summon->GetSummonerUnit())
            return summoner->ToCreature();
    return nullptr;
}
}

struct npc_greench_sleigh : public ScriptedAI
{
    explicit npc_greench_sleigh(Creature* creature) : ScriptedAI(creature), _reindeer(creature) { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _center = summoner->ToUnit() && summoner->ToCreature() ? summoner->ToCreature()->GetHomePosition() : me->GetPosition();
        _radii = LoadSettings().radii;
        me->SetCanFly(true);
        me->SetDisableGravity(true);
        me->SetReactState(REACT_PASSIVE);
        me->SetDisplayId(DISPLAY_INVISIBLE);
        _speed = me->GetSpeed(MOVE_RUN);
        _events.ScheduleEvent(EVENT_FORMATION, 1ms);
        Harness();
        MoveToNextPoint();
    }

    void Harness()
    {
        for (size_t i = 0; i < FORMATION.size(); ++i)
            if (!_harnessed[i] && me->SummonCreature(FORMATION[i].entry, me->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN))
                _harnessed[i] = true;
        if (!_bodyGuid)
            if (Creature* body = me->SummonCreature(NPC_SLEIGH_BODY, me->GetPosition(), TEMPSUMMON_MANUAL_DESPAWN))
            {
                body->SetCanFly(true);
                body->SetDisableGravity(true);
                body->SetReactState(REACT_PASSIVE);
                body->SetDisplayId(DISPLAY_SLEIGH_WITH_GREENCH, SLEIGH_SCALE);
                _bodyGuid = body->GetGUID();
            }
        if (!_bodyGuid || std::find(_harnessed.begin(), _harnessed.end(), false) != _harnessed.end())
            _events.ScheduleEvent(EVENT_HARNESS, 1s);
    }

    void JustSummoned(Creature* summon) override
    {
        _reindeer.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _reindeer.Despawn(summon);
    }

    uint32 GetData(uint32 type) const override
    {
        if (type == DATA_SWOOPING)
            return _swooping ? 1 : 0;
        return 0;
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_SWOOP_START:
                StartSwoop();
                break;
            case ACTION_SLEIGH_ENGAGE:
                if (!_patrol)
                    break;
                _patrol = false;
                _point = 0;
                _events.CancelEvent(EVENT_NEXT_POINT);
                MoveToNextPoint();
                break;
            case ACTION_REINDEER_FREED:
                ++_freed;
                _speed *= FREED_SLOWDOWN;
                if (Creature* boss = SummonerCreature(me))
                    if (boss->AI())
                        boss->AI()->DoAction(ACTION_REINDEER_FREED);
                if (_freed >= REINDEER_COUNT)
                    Crash();
                else if (_swooping)
                {
                    _swooping = false;
                    _events.CancelEvent(EVENT_SWOOP_END);
                    _events.CancelEvent(EVENT_NEXT_POINT);
                    MoveToNextPoint();
                    ScheduleQueuedSwoop();
                }
                break;
            case ACTION_RESET:
                _events.Reset();
                _reindeer.DespawnAll();
                me->DespawnOrUnsummon();
                break;
            case ACTION_FLY_AWAY:
                FlyAway();
                break;
            default:
                break;
        }
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        if (id == POINT_LEAVE)
        {
            _reindeer.DespawnAll();
            me->DespawnOrUnsummon();
        }
        else if (_leaving)
            return;
        else if (id == POINT_SWOOP_CENTER && !_crashing)
        {
            _point = (_point + CIRCLE_POINTS / 2 - 1) % CIRCLE_POINTS;
            _events.ScheduleEvent(EVENT_SWOOP_END, SWOOP_WINDOW);
            _events.ScheduleEvent(EVENT_NEXT_POINT, 1ms);
        }
        else if (id == POINT_CIRCLE && !_crashing)
            _events.ScheduleEvent(EVENT_NEXT_POINT, 1ms);
        else if (id == POINT_CRASH)
        {
            me->SetDisableGravity(false);
            if (Creature* body = ObjectAccessor::GetCreature(*me, _bodyGuid))
                body->SetDisplayId(DISPLAY_SLEIGH, SLEIGH_SCALE);
            if (Creature* boss = SummonerCreature(me))
                boss->AI()->DoAction(ACTION_CRASH);
            me->DespawnOrUnsummon();
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (_crashing)
            return;

        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SWOOP_START:
                    StartSwoop();
                    break;
                case EVENT_SWOOP_END:
                    _swooping = false;
                    _events.CancelEvent(EVENT_NEXT_POINT);
                    MoveToNextPoint();
                    ScheduleQueuedSwoop();
                    break;
                case EVENT_NEXT_POINT:
                    MoveToNextPoint();
                    break;
                case EVENT_HARNESS:
                    Harness();
                    break;
                case EVENT_FORMATION:
                    KeepFormation();
                    _events.ScheduleEvent(EVENT_FORMATION, Milliseconds(FORMATION_UPDATE_MS));
                    break;
                default:
                    break;
            }
        }
    }

private:
    void StartSwoop()
    {
        if (_crashing || _patrol || _leaving)
            return;
        if (_swooping)
        {
            ++_queuedSwoops;
            return;
        }
        if (_events.HasTimeUntilEvent(EVENT_SWOOP_START))
        {
            _events.CancelEvent(EVENT_SWOOP_START);
            ++_queuedSwoops;
        }
        _events.CancelEvent(EVENT_SWOOP_END);
        _events.CancelEvent(EVENT_NEXT_POINT);
        _swooping = true;
        MoveTeam(POINT_SWOOP_CENTER, _center.GetPositionX(), _center.GetPositionY(), _center.GetPositionZ() + SWOOP_HEIGHT);
    }

    void ScheduleQueuedSwoop()
    {
        if (!_queuedSwoops)
            return;
        --_queuedSwoops;
        _events.ScheduleEvent(EVENT_SWOOP_START, SWOOP_GAP);
    }

    void MoveToNextPoint()
    {
        if (_patrol)
        {
            _point = (_point + 1) % PATROL_POINTS;
            float const angle = float(_point) * 2.0f * float(M_PI) / float(PATROL_POINTS);
            MoveTeam(POINT_CIRCLE, _center.GetPositionX() + _radii.patrol * std::cos(angle),
                _center.GetPositionY() + _radii.patrol * std::sin(angle), _center.GetPositionZ() + PATROL_HEIGHT);
            return;
        }

        _point = (_point + 1) % CIRCLE_POINTS;
        float const angle = float(_point) * 2.0f * float(M_PI) / float(CIRCLE_POINTS);
        float const height = _swooping ? SWOOP_HEIGHT : FLIGHT_HEIGHT;
        MoveTeam(POINT_CIRCLE, _center.GetPositionX() + _radii.sleighCircle * std::cos(angle),
            _center.GetPositionY() + _radii.sleighCircle * std::sin(angle), _center.GetPositionZ() + height);
    }

    void MoveTeam(uint32 pointId, float x, float y, float z)
    {
        me->GetMotionMaster()->MovePoint(pointId, x, y, z, FORCED_MOVEMENT_NONE, _speed, 0.0f, false);
        KeepFormation();
    }

    void KeepFormation()
    {
        float const heading = me->GetOrientation();
        float const lead = me->isMoving() ? _speed * FORMATION_LEAD_SECONDS : 0.0f;
        float const forwardX = std::cos(heading);
        float const forwardY = std::sin(heading);
        auto follow = [&](Creature* follower, float forward, float side, float height)
        {
            if (!follower || !follower->IsAlive())
                return;
            float const x = me->GetPositionX() + (forward + lead) * forwardX - side * forwardY;
            float const y = me->GetPositionY() + (forward + lead) * forwardY + side * forwardX;
            float const z = me->GetPositionZ() + height;
            float const distance = follower->GetExactDist(x, y, z);
            if (distance < 0.5f)
                return;
            float const speed = std::clamp(distance / FORMATION_LEAD_SECONDS, _speed * FORMATION_MIN_SPEED,
                _speed * FORMATION_MAX_SPEED);
            follower->GetMotionMaster()->MovePoint(POINT_TEAM, x, y, z, FORCED_MOVEMENT_NONE, speed, 0.0f, false);
        };

        for (ObjectGuid const& guid : _reindeer)
            if (Creature* reindeer = ObjectAccessor::GetCreature(*me, guid))
                for (FormationSlot const& slot : FORMATION)
                    if (slot.entry == reindeer->GetEntry())
                        follow(reindeer, slot.forward, slot.side, 0.0f);

        follow(ObjectAccessor::GetCreature(*me, _bodyGuid), BODY_FORWARD, 0.0f, 0.0f);
        follow(SummonerCreature(me), BODY_FORWARD + SEAT_FORWARD, 0.0f, RIDE_HEIGHT);
    }

    void FlyAway()
    {
        if (_crashing || _leaving)
            return;
        _leaving = true;
        _swooping = false;
        _queuedSwoops = 0;
        _events.Reset();
        _events.ScheduleEvent(EVENT_FORMATION, Milliseconds(FORMATION_UPDATE_MS));
        float const heading = std::atan2(me->GetPositionY() - _center.GetPositionY(),
            me->GetPositionX() - _center.GetPositionX());
        MoveTeam(POINT_LEAVE, me->GetPositionX() + LEAVE_DISTANCE * std::cos(heading),
            me->GetPositionY() + LEAVE_DISTANCE * std::sin(heading), me->GetPositionZ() + LEAVE_CLIMB);
        me->DespawnOrUnsummon(LEAVE_DESPAWN);
    }

    void Crash()
    {
        _crashing = true;
        _swooping = false;
        _queuedSwoops = 0;
        _events.Reset();
        for (ObjectGuid const& guid : _reindeer)
            if (Creature* reindeer = ObjectAccessor::GetCreature(*me, guid))
                if (reindeer->GetEntry() != NPC_SLEIGH_BODY)
                    reindeer->DespawnOrUnsummon();
        float x = _center.GetPositionX() + 6.0f;
        float y = _center.GetPositionY();
        float z = _center.GetPositionZ();
        me->UpdateGroundPositionZ(x, y, z);
        me->GetMotionMaster()->MovePoint(POINT_CRASH, x, y, z, FORCED_MOVEMENT_NONE, _speed, 0.0f, false);
        if (Creature* body = ObjectAccessor::GetCreature(*me, _bodyGuid))
        {
            if (body->AI())
                body->AI()->DoAction(ACTION_CRASH);
            body->GetMotionMaster()->MovePoint(POINT_TEAM, x, y, z, FORCED_MOVEMENT_NONE, _speed, 0.0f, false);
            body->DespawnOrUnsummon(25s);
        }
        if (Creature* boss = SummonerCreature(me))
        {
            if (boss->AI())
                boss->AI()->SetGUID(_bodyGuid, DATA_SLEIGH_WRECK);
            if (boss->IsAlive())
                boss->GetMotionMaster()->MovePoint(POINT_TEAM, x, y, z + RIDE_HEIGHT, FORCED_MOVEMENT_NONE, _speed, 0.0f, false);
        }
    }

    EventMap _events;
    SummonList _reindeer;
    ObjectGuid _bodyGuid;
    Position _center;
    CoAGreench::ArenaRadii _radii = LoadSettings().radii;
    uint32 _point = 0;
    uint32 _freed = 0;
    std::array<bool, REINDEER_COUNT> _harnessed{};
    float _speed = 0.0f;
    bool _swooping = false;
    uint32 _queuedSwoops = 0;
    bool _patrol = true;
    bool _crashing = false;
    bool _leaving = false;
};

struct npc_greench_reindeer : public ScriptedAI
{
    explicit npc_greench_reindeer(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetCanFly(true);
        me->SetDisableGravity(true);
        me->SetReactState(REACT_PASSIVE);
        ScriptedAI::InitializeAI();
    }

    void DamageTaken(Unit*, uint32& damage, DamageEffectType, SpellSchoolMask) override
    {
        damage = 0;
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_CRASH)
            _wreck = true;
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        _bound = summoner && summoner->ToCreature();
    }

    void UpdateAI(uint32) override
    {
        if (_wreck || !_bound)
            return;
        Creature* pacer = SummonerCreature(me);
        if (!pacer || !pacer->IsInWorld() || !pacer->IsAlive())
            me->DespawnOrUnsummon();
    }

private:
    bool _wreck = false;
    bool _bound = false;
};

struct npc_greench_sleigh_body : public npc_greench_reindeer
{
    explicit npc_greench_sleigh_body(Creature* creature) : npc_greench_reindeer(creature) { }
};

struct npc_greench_freed_reindeer : public ScriptedAI
{
    explicit npc_greench_freed_reindeer(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        ScriptedAI::InitializeAI();
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToAll(true);
        me->SetWalk(false);
    }

    void DamageTaken(Unit*, uint32& damage, DamageEffectType, SpellSchoolMask) override
    {
        damage = 0;
    }

    void MovementInform(uint32 type, uint32 id) override
    {
        if (type != POINT_MOTION_TYPE || id != POINT_WINTER)
            return;
        _atWinter = true;
        if (Creature* winter = me->FindNearestCreature(NPC_GREATFATHER_WINTER, WINTER_SEARCH_RANGE))
            me->SetFacingToObject(winter);
    }

    void UpdateAI(uint32 diff) override
    {
        if (_atWinter)
            return;

        _events.Update(diff);
        if (_events.ExecuteEvent() != EVENT_FIND_WINTER)
            return;
        _events.ScheduleEvent(EVENT_FIND_WINTER, Milliseconds(WINTER_SEARCH_MS));

        Creature* winter = me->FindNearestCreature(NPC_GREATFATHER_WINTER, WINTER_SEARCH_RANGE);
        if (!winter || me->GetMotionMaster()->GetCurrentMovementGeneratorType() == POINT_MOTION_TYPE)
            return;
        float const angle = frand(0.0f, 2.0f * float(M_PI));
        float const distance = frand(WINTER_MIN_DISTANCE, WINTER_MAX_DISTANCE);
        float x = winter->GetPositionX() + distance * std::cos(angle);
        float y = winter->GetPositionY() + distance * std::sin(angle);
        float z = winter->GetPositionZ();
        me->UpdateGroundPositionZ(x, y, z);
        me->GetMotionMaster()->MovePoint(POINT_WINTER, x, y, z);
    }

private:
    static constexpr uint32 WINTER_SEARCH_MS = 1000;
    static constexpr float WINTER_SEARCH_RANGE = 200.0f;
    static constexpr float WINTER_MIN_DISTANCE = 3.0f;
    static constexpr float WINTER_MAX_DISTANCE = 6.0f;

    bool _atWinter = false;
    EventMap _events = [] { EventMap events; events.ScheduleEvent(EVENT_FIND_WINTER, 1ms); return events; }();
};

class go_greench_candy_cane_pile : public GameObjectScript
{
public:
    go_greench_candy_cane_pile() : GameObjectScript("go_greench_candy_cane_pile") { }

    GameObjectAI* GetAI(GameObject* go) const override
    {
        return NewBossBoundAI(go);
    }

    bool OnGossipHello(Player* player, GameObject*) override
    {
        if (player->HasItemCount(ITEM_CANDY_CANE_LASSO, 1, false))
            return true;
        if (player->HasItemCount(ITEM_CANDY_CANE_LASSO, 1, true))
        {
            ChatHandler(player->GetSession()).SendSysMessage("Your Candy Cane Lasso is in your bank. Take it out to free the reindeer.");
            return true;
        }
        player->AddItem(ITEM_CANDY_CANE_LASSO, 1);
        return true;
    }
};

class spell_greench_candy_cane_lasso : public SpellScript
{
    PrepareSpellScript(spell_greench_candy_cane_lasso);

    SpellCastResult CheckCast()
    {
        Unit* target = GetExplTargetUnit();
        Creature* reindeer = target ? target->ToCreature() : nullptr;
        if (!reindeer || !IsHarnessedReindeer(reindeer->GetEntry()) || reindeer->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
            return SPELL_FAILED_BAD_TARGETS;

        Creature* sleigh = SummonerCreature(reindeer);
        if (!sleigh || !sleigh->AI() || !sleigh->AI()->GetData(DATA_SWOOPING))
            return SPELL_FAILED_NOT_READY;

        return SPELL_CAST_OK;
    }

    void HandleDummy(SpellEffIndex)
    {
        Creature* reindeer = GetHitCreature();
        if (!reindeer || !IsHarnessedReindeer(reindeer->GetEntry()) || reindeer->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
            return;
        reindeer->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);

        Creature* sleigh = SummonerCreature(reindeer);
        Creature* boss = sleigh ? SummonerCreature(sleigh) : nullptr;
        float x = reindeer->GetPositionX();
        float y = reindeer->GetPositionY();
        float z = reindeer->GetPositionZ();
        reindeer->UpdateGroundPositionZ(x, y, z);
        if (boss)
            boss->SummonCreature(NPC_FREED_REINDEER, x, y, z, reindeer->GetOrientation(), TEMPSUMMON_MANUAL_DESPAWN);
        reindeer->DespawnOrUnsummon();
        if (sleigh && sleigh->AI())
            sleigh->AI()->DoAction(ACTION_REINDEER_FREED);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_greench_candy_cane_lasso::CheckCast);
        OnEffectHitTarget += SpellEffectFn(spell_greench_candy_cane_lasso::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_CoAWinterVeilGreenchSleigh()
{
    RegisterCreatureAI(npc_greench_sleigh);
    RegisterCreatureAI(npc_greench_reindeer);
    RegisterCreatureAI(npc_greench_sleigh_body);
    RegisterCreatureAI(npc_greench_freed_reindeer);
    new go_greench_candy_cane_pile();
    RegisterSpellScript(spell_greench_candy_cane_lasso);
}
