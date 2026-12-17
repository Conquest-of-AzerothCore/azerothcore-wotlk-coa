/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "CoAWinterVeilGreench.h"
#include "Chat.h"
#include "Containers.h"
#include "CreatureScript.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "GameTime.h"
#include "Log.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PoolMgr.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuras.h"
#include "TemporarySummon.h"
#include "ThreatManager.h"
#include <algorithm>
#include <cmath>

using namespace Greench;

namespace
{
enum Events : uint32
{
    EVENT_SCALE = 1,
    EVENT_LUMP_OF_COAL,
    EVENT_HEART_SHRINK,
    EVENT_HEART_SHRINK_GROW,
    EVENT_PRESENTS,
    EVENT_BELLY_FLOP,
    EVENT_SNOWBALL_BARRAGE,
    EVENT_BLIZZARD,
    EVENT_BLIZZARD_ICE,
    EVENT_PRESENT_BOMBS,
    EVENT_STOCKING_STUFFERS,
    EVENT_WIPE_CHECK,
    EVENT_GIFT_WRAP,
    EVENT_AVALANCHE,
    EVENT_NEXT_WAVE,
    EVENT_WAVE_CHECK,
};

constexpr float SACK_TREE_OFFSET = 8.0f;
constexpr uint32 SACKS_PER_TREE = 4;
constexpr float BOMB_BOT_TREE_OFFSET = 4.0f;
constexpr float WINTERS_WEIGHT_PCT = 35.0f;
constexpr uint32 BLIZZARD_ZONE_MS = 8000;
constexpr uint32 BLIZZARD_ICE_MS = 1000;
constexpr float PULL_FLOOR_PCT = 95.0f;
constexpr float REINDEER_HEALTH_PCT = 5.0f;
constexpr uint32 AUTO_PULL_MS = 10000;
constexpr uint32 AUTO_PULL_RETRY_MS = 5000;
constexpr uint32 BOARD_RETRY_MS = 10000;
constexpr Milliseconds WAVE_DELAY = 5s;
constexpr float WAVE_SPREAD = 4.0f;
constexpr float SURRENDER_PCT = 1.0f;
constexpr float TANTRUM_FIRST_PCT = 20.0f;
constexpr float TANTRUM_SECOND_PCT = 10.0f;
constexpr uint32 GREENCH_SURRENDER_FACTION = 35;
constexpr uint8 GIFT_LEVEL = 60;
constexpr uint32 CLEAR_HOLD_SECONDS = 600;
constexpr uint32 CLEAR_REFRESH_MS = 30000;

uint32 PctOf(Unit const* unit, float pct)
{
    return std::max<uint32>(1, unit->CountPctFromMaxHealth(int32(pct)));
}

std::vector<ObjectGuid::LowType> ArenaSpawns(Map const* map, Position const& center, float radius)
{
    std::vector<ObjectGuid::LowType> spawns;
    if (radius <= 0.0f)
        return spawns;

    for (auto const& [spawnId, data] : sObjectMgr->GetAllCreatureData())
    {
        if (data.mapid != map->GetId() || center.GetExactDist2d(data.posX, data.posY) > radius)
            continue;
        if (sPoolMgr->IsPartOfAPool<Creature>(spawnId))
            continue;
        CreatureTemplate const* info = sObjectMgr->GetCreatureTemplate(data.id);
        if (!info || info->npcflag || data.npcflag)
            continue;
        spawns.push_back(spawnId);
    }
    return spawns;
}

void SetArenaRespawn(Map* map, std::vector<ObjectGuid::LowType> const& spawns, uint32 seconds, bool despawnLiving)
{
    for (ObjectGuid::LowType spawnId : spawns)
    {
        GuidVector guids;
        auto const bounds = map->GetCreatureBySpawnIdStore().equal_range(spawnId);
        for (auto itr = bounds.first; itr != bounds.second; ++itr)
            guids.push_back(itr->second->GetGUID());

        bool const inWorld = !guids.empty();
        for (ObjectGuid const& guid : guids)
        {
            Creature* creature = map->GetCreature(guid);
            if (!creature || !creature->IsInWorld())
                continue;
            if (creature->IsAlive() && !despawnLiving)
                continue;
            if (creature->getDeathState() != DeathState::Dead)
                creature->DespawnOrUnsummon();
            creature->SetRespawnTime(seconds);
            creature->SaveRespawnTime();
        }

        if (!inWorld && (despawnLiving || map->GetCreatureRespawnTime(spawnId)))
        {
            time_t respawnTime = GameTime::GetGameTime().count() + seconds;
            map->SaveCreatureRespawnTime(spawnId, respawnTime);
        }
    }
}
}

struct boss_winter_veil_greench : public ScriptedAI
{
    explicit boss_winter_veil_greench(Creature* creature) : ScriptedAI(creature), _summons(creature) { }

    ~boss_winter_veil_greench() override
    {
        EndCombatLog(false);
        if (Active().guid == me->GetGUID())
            Active() = ActiveBoss();
    }

    void InitializeAI() override
    {
        _settings = LoadSettings();
        ApplyMaxHealth(_settings.baseHealth, true);
        Active() = ActiveBoss{ me->GetGUID(), me->GetMapId() };
        ScriptedAI::InitializeAI();
    }

    void Reset() override
    {
        _events.Reset();
        _participants.Reset();
        _phase = PHASE_PATROL;
        _waveNumber = 0;
        _wavesSinceSwoop = 0;
        _reindeerFreed = 0;
        _waveCleared = true;
        _waveMobs.clear();
        ClearBlizzardIce();
        me->SetImmuneToPC(!_pullAllowed);
        _tantrumFirst = false;
        _tantrumSecond = false;
        _settings = LoadSettings();
        ApplyMaxHealth(_settings.baseHealth, true);
    }

    void JustEngagedWith(Unit*) override
    {
        Engage();
    }

    void Engage()
    {
        if (_engaged)
            return;
        SetUpArena();
        if (_phase == PHASE_PATROL && !ObjectAccessor::GetCreature(*me, _sleighGuid))
        {
            EnterEvadeMode(EVADE_REASON_OTHER);
            return;
        }
        _settings = LoadSettings();
        _engaged = true;
        StartCombatLog();
        _events.Reset();
        Talk(SAY_AGGRO);
        _events.ScheduleEvent(EVENT_SCALE, 1s);
        if (_phase == PHASE_PATROL)
            StartSleighFight();
        else
            ScheduleGroundPhase();
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        if (_phase == PHASE_DONE)
            return;

        EndCombatLog(false);

        ClearRaidAuras();
        if (Creature* sleigh = ObjectAccessor::GetCreature(*me, _sleighGuid))
            sleigh->AI()->DoAction(ACTION_RESET);
        _summons.DespawnAll();
        DespawnWreck();
        DespawnLooseObjects(GO_SUSPICIOUS_PRESENT);
        _sleighGuid.Clear();
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);
        me->SetCanFly(false);
        me->SetDisableGravity(false);
        me->GetMotionMaster()->Clear();
        if (_phase == PHASE_SLEIGH || _phase == PHASE_PATROL)
        {
            Position home = me->GetHomePosition();
            me->NearTeleportTo(home);
        }
        RestoreGroundScale();
        ReleaseFlopRoot();
        _phase = PHASE_PATROL;
        _engaged = false;
        _boardPending = true;
        _pullAllowed = false;
        _autoPullTimer = 0;
        _pullCalled = false;
        ScriptedAI::EnterEvadeMode(why);
        _events.Reset();
        ClearBlizzardIce();
        _participants.Reset();
        _tantrumFirst = false;
        _tantrumSecond = false;
        ApplyMaxHealth(_settings.baseHealth, true);
    }

    void JustDied(Unit*) override
    {
        RecordDefeat();
        EndCombatLog(true);
        if (Creature* sleigh = ObjectAccessor::GetCreature(*me, _sleighGuid))
            sleigh->AI()->DoAction(ACTION_RESET);
        if (Creature* winter = ObjectAccessor::GetCreature(*me, _winterGuid))
            winter->DespawnOrUnsummon();
        _summons.DespawnAll();
        DespawnWreck();
        ClearRaidAuras();
        _phase = PHASE_DONE;
        ReleaseArenaSpawns();
        DespawnLooseObjects();
    }

    void JustSummoned(Creature* summon) override
    {
        if (summon->GetEntry() == NPC_GREATFATHER_WINTER)
        {
            _winterGuid = summon->GetGUID();
            return;
        }
        _summons.Summon(summon);
    }

    void SummonedCreatureDespawn(Creature* summon) override
    {
        _summons.Despawn(summon);
    }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType, SpellSchoolMask) override
    {
        if (attacker)
            if (Player* player = attacker->GetCharmerOrOwnerPlayerOrPlayerItself())
                _participants.OnHelp(player->GetGUID());

        uint32 floor = 0;
        switch (_phase)
        {
            case PHASE_GROUND:
                floor = PctOf(me, WINTERS_WEIGHT_PCT);
                break;
            case PHASE_CRASH:
                floor = PctOf(me, SURRENDER_PCT);
                break;
            case PHASE_PATROL:
                floor = PctOf(me, PULL_FLOOR_PCT);
                break;
            default:
                damage = 0;
                return;
        }

        uint32 const health = me->GetHealth();
        if (health <= floor)
            damage = 0;
        else if (health - floor < damage)
            damage = health - floor;
    }

    float GetLeashRadius() const override
    {
        return _settings.radii.leash;
    }

    bool CanAIAttack(Unit const* target) const override
    {
        return target->IsPlayer() || target->IsControlledByPlayer();
    }

    void AttackStart(Unit* who) override
    {
        if (_phase == PHASE_SLEIGH || _phase == PHASE_PATROL)
            return;
        ScriptedAI::AttackStart(who);
    }

    void DamageDealt(Unit*, uint32& damage, DamageEffectType type, SpellSchoolMask) override
    {
        if (type == DIRECT_DAMAGE && MeleeDamagePct() != 100)
            damage = uint32(uint64(damage) * MeleeDamagePct() / 100);
    }

    void SetGUID(ObjectGuid const& guid, int32 id) override
    {
        if (id == DATA_SLEIGH_WRECK)
            _wreckGuid = guid;
        else if (id == DATA_HEALER && _phase != PHASE_PATROL && _phase != PHASE_DONE)
            _participants.OnHelp(guid);
    }

    void DoAction(int32 action) override
    {
        switch (action)
        {
            case ACTION_CRASH:
                if (_phase == PHASE_SLEIGH)
                    Crash();
                break;
            case ACTION_SWOOP_START:
                if (Creature* sleigh = ObjectAccessor::GetCreature(*me, _sleighGuid))
                    sleigh->AI()->DoAction(ACTION_SWOOP_START);
                break;
            case ACTION_DESPAWN:
                DespawnAll();
                break;
            case ACTION_FLY_AWAY:
                _leaving = true;
                break;
            case ACTION_STAY:
                _leaving = false;
                break;
            case ACTION_ALLOW_PULL:
                _pullAllowed = true;
                if (_phase == PHASE_PATROL)
                {
                    me->SetImmuneToPC(false);
                    _autoPullTimer = AUTO_PULL_MS;
                    _pullCalled = true;
                }
                break;
            case ACTION_REINDEER_FREED:
                if (_phase == PHASE_SLEIGH)
                {
                    ++_reindeerFreed;
                    uint32 const loss = PctOf(me, REINDEER_HEALTH_PCT);
                    me->SetHealth(me->GetHealth() > loss ? me->GetHealth() - loss : 1);
                }
                break;
            case ACTION_FORCE_CRASH:
                if (_phase != PHASE_SLEIGH)
                    break;
                if (Creature* sleigh = ObjectAccessor::GetCreature(*me, _sleighGuid))
                    sleigh->AI()->DoAction(ACTION_RESET);
                Crash();
                break;
            case ACTION_FORCE_SURRENDER:
                if (_phase == PHASE_PATROL || _phase == PHASE_DONE)
                    break;
                if (_phase == PHASE_SLEIGH)
                {
                    if (Creature* sleigh = ObjectAccessor::GetCreature(*me, _sleighGuid))
                        sleigh->AI()->DoAction(ACTION_RESET);
                    Crash();
                }
                Surrender();
                break;
            default:
                break;
        }
    }

    uint32 GetData(uint32 type) const override
    {
        if (type == DATA_PHASE)
            return _phase;
        if (type == DATA_SWOOPING)
        {
            Creature* sleigh = ObjectAccessor::GetCreature(*me, _sleighGuid);
            return sleigh && sleigh->AI() ? sleigh->AI()->GetData(DATA_SWOOPING) : 0;
        }
        if (type == DATA_PEAK)
            return _participants.PeakCount();
        if (type == DATA_MIN_PLAYERS)
            return _settings.minPlayers;
        if (type == DATA_PULL_ALLOWED)
            return _pullAllowed ? 1 : 0;
        if (type == DATA_WAVE)
            return _waveNumber;
        return 0;
    }

    void UpdateAI(uint32 diff) override
    {
        SetUpArena();

        if (_phase == PHASE_DONE)
            return;

        if (_clearTimer <= diff)
        {
            SetArenaRespawn(me->GetMap(), _clearedSpawns, CLEAR_HOLD_SECONDS, true);
            _clearTimer = CLEAR_REFRESH_MS;
        }
        else
            _clearTimer -= diff;

        if (_engaged && !me->IsInCombat())
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        if (!me->IsInCombat())
        {
            if (_leaving && !_pullCalled)
            {
                FlyAway();
                return;
            }
            if (_boardPending && !me->HasUnitState(UNIT_STATE_EVADE))
            {
                if (_boardRetryTimer <= diff)
                    Board();
                else
                    _boardRetryTimer -= diff;
            }
            if (_autoPullTimer && _phase == PHASE_PATROL)
            {
                if (_autoPullTimer <= diff)
                {
                    _autoPullTimer = AUTO_PULL_RETRY_MS;
                    _pullCalled = false;
                    for (Player* player : ArenaPlayers())
                    {
                        me->EngageWithTarget(player);
                        if (!_autoPullTimer)
                            break;
                    }
                    if (_engaged)
                        _autoPullTimer = 0;
                }
                else
                    _autoPullTimer -= diff;
            }
            return;
        }

        if (!_engaged)
            Engage();

        if (_phase == PHASE_SLEIGH)
        {
            UpdateFlight(diff);
            return;
        }

        if (ThreatPlayers().empty())
        {
            EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
            return;
        }

        if (CheckHealthThresholds())
            return;

        if (!UpdateVictim())
            return;

        _events.Update(diff);

        if (_flopRooted && !me->HasUnitState(UNIT_STATE_CASTING))
            ReleaseFlopRoot();

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SCALE:
                    UpdateScaling();
                    _events.Repeat(1s);
                    break;
                case EVENT_BLIZZARD_ICE:
                    ReplayBlizzardIce();
                    break;
                case EVENT_WIPE_CHECK:
                    if (ThreatPlayers().empty())
                    {
                        EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                        return;
                    }
                    _events.Repeat(1s);
                    break;
                case EVENT_LUMP_OF_COAL:
                    if (Unit* tank = me->GetVictim())
                        me->CastSpell(tank, SPELL_LUMP_OF_COAL, true);
                    _events.Repeat(8s);
                    break;
                case EVENT_HEART_SHRINK:
                    for (Unit* target : RandomPlayers(MechanicCount(2, 5), Tanks()))
                        me->CastSpell(target, SPELL_HEART_SHRINK, true);
                    _events.Repeat(25s);
                    break;
                case EVENT_HEART_SHRINK_GROW:
                    GrowHeartShrink();
                    _events.Repeat(10s);
                    break;
                case EVENT_PRESENTS:
                    SpawnPresents(MechanicCount(1, 10));
                    SpawnBombBots();
                    _events.Repeat(30s);
                    break;
                case EVENT_BELLY_FLOP:
                    _events.Repeat(25s);
                    me->StopMoving();
                    me->SetControlled(true, UNIT_STATE_ROOT);
                    _flopRooted = true;
                    DoCastSelf(SPELL_BELLY_FLOP);
                    return;
                case EVENT_SNOWBALL_BARRAGE:
                    for (Unit* target : RandomPlayers(MechanicCount(3, 5)))
                        me->CastSpell(target, SPELL_SNOWBALL_BARRAGE, true);
                    _events.Repeat(20s);
                    break;
                case EVENT_GIFT_WRAP:
                    for (Unit* target : RandomPlayers(MechanicCount(3, 5)))
                        WrapPlayer(target);
                    _events.Repeat(30s);
                    break;
                case EVENT_PRESENT_BOMBS:
                    DropPresentBombs();
                    _events.Repeat(8s);
                    break;
                case EVENT_AVALANCHE:
                    for (Player* player : ThreatPlayers())
                        me->CastSpell(player, SPELL_AVALANCHE, true);
                    _events.Repeat(10s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        DoMeleeAttackIfReady();
    }

private:
    void ScheduleGroundPhase()
    {
        _events.ScheduleEvent(EVENT_WIPE_CHECK, 1s);
        _events.ScheduleEvent(EVENT_AVALANCHE, 10s);
        _events.ScheduleEvent(EVENT_LUMP_OF_COAL, 8s);
        _events.ScheduleEvent(EVENT_SNOWBALL_BARRAGE, 10s);
        _events.ScheduleEvent(EVENT_BELLY_FLOP, 15s);
        _events.ScheduleEvent(EVENT_HEART_SHRINK, 25s);
        _events.ScheduleEvent(EVENT_HEART_SHRINK_GROW, 5s);
        _events.ScheduleEvent(EVENT_PRESENTS, 30s);
    }

    bool CheckHealthThresholds()
    {
        float const pct = me->GetHealthPct();
        if (_phase == PHASE_GROUND && me->GetHealth() <= PctOf(me, WINTERS_WEIGHT_PCT))
        {
            StartWintersWeight();
            return true;
        }

        if (_phase != PHASE_CRASH)
            return false;

        uint32 tantrums = 0;
        if (!_tantrumFirst && pct <= TANTRUM_FIRST_PCT)
        {
            _tantrumFirst = true;
            ++tantrums;
        }
        if (!_tantrumSecond && pct <= TANTRUM_SECOND_PCT)
        {
            _tantrumSecond = true;
            ++tantrums;
        }
        if (tantrums)
            me->InterruptNonMeleeSpells(false);
        for (uint32 i = 0; i < tantrums; ++i)
            DoCastSelf(SPELL_TANTRUM, true);

        if (me->GetHealth() <= PctOf(me, SURRENDER_PCT))
        {
            Surrender();
            return true;
        }
        return false;
    }

    void SetUpArena()
    {
        if (_arenaSpawned)
            return;
        _arenaSpawned = true;
        SpawnArena();
        _clearedSpawns = ArenaSpawns(me->GetMap(), me->GetHomePosition(), _settings.radii.clear);
        Board();
    }

    void Board()
    {
        _boardPending = false;
        _phase = PHASE_PATROL;
        me->SetReactState(REACT_PASSIVE);
        me->SetImmuneToPC(!_pullAllowed);
        me->SetCanFly(true);
        me->SetDisableGravity(true);
        me->SetDisplayId(DISPLAY_INVISIBLE);
        _inSleigh = true;
        me->GetMotionMaster()->Clear();

        if (Creature* sleigh = me->SummonCreature(NPC_SLEIGH, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 2.0f,
            me->GetOrientation(), TEMPSUMMON_MANUAL_DESPAWN))
        {
            _sleighGuid = sleigh->GetGUID();
            return;
        }

        LOG_ERROR("scripts", "The Abominable Greench's sleigh could not be summoned; trying again in {} s.", BOARD_RETRY_MS / 1000);
        _boardPending = true;
        _boardRetryTimer = BOARD_RETRY_MS;
    }

    void StartSleighFight()
    {
        _phase = PHASE_SLEIGH;
        _waveNumber = 0;
        _wavesSinceSwoop = 0;
        _reindeerFreed = 0;
        _waveCleared = true;
        _events.ScheduleEvent(EVENT_BLIZZARD, 3s);
        _events.ScheduleEvent(EVENT_PRESENT_BOMBS, 8s);
        _events.ScheduleEvent(EVENT_STOCKING_STUFFERS, 20s);
        _events.ScheduleEvent(EVENT_WIPE_CHECK, 1s);
        _events.ScheduleEvent(EVENT_NEXT_WAVE, WAVE_DELAY);
        _events.ScheduleEvent(EVENT_WAVE_CHECK, 1s);

        me->InterruptNonMeleeSpells(false);
        me->AttackStop();
        me->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        Talk(SAY_FLIGHT);
        if (Creature* sleigh = ObjectAccessor::GetCreature(*me, _sleighGuid))
            sleigh->AI()->DoAction(ACTION_SLEIGH_ENGAGE);
    }

    void StartWintersWeight()
    {
        _phase = PHASE_CRASH;
        Talk(SAY_WINTERS_WEIGHT);
        _events.Reset();
        _events.ScheduleEvent(EVENT_SCALE, 1s);
        _events.ScheduleEvent(EVENT_LUMP_OF_COAL, 8s);
        _events.ScheduleEvent(EVENT_SNOWBALL_BARRAGE, 10s);
        _events.ScheduleEvent(EVENT_BELLY_FLOP, 15s);
        _events.ScheduleEvent(EVENT_GIFT_WRAP, 20s);
        _events.ScheduleEvent(EVENT_PRESENT_BOMBS, 8s);
        _events.ScheduleEvent(EVENT_AVALANCHE, 10s);
        _events.ScheduleEvent(EVENT_WIPE_CHECK, 1s);
    }

    void SpawnWave()
    {
        ++_waveNumber;
        _waveCleared = false;
        _waveMobs.clear();
        if (_bombBotSpots.empty())
            return;

        auto spawn = [this](uint32 entry, uint32 count)
        {
            for (uint32 i = 0; i < count; ++i)
            {
                Position const& spot = Acore::Containers::SelectRandomContainerElement(_bombBotSpots);
                float const angle = frand(0.0f, 2.0f * float(M_PI));
                float const distance = frand(0.0f, WAVE_SPREAD);
                float x = spot.GetPositionX() + distance * std::cos(angle);
                float y = spot.GetPositionY() + distance * std::sin(angle);
                float z = spot.GetPositionZ();
                me->UpdateGroundPositionZ(x, y, z);
                if (Creature* mob = me->SummonCreature(entry, x, y, z, spot.GetOrientation(), TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000))
                    _waveMobs.push_back(mob->GetGUID());
            }
        };
        spawn(NPC_WAVE_BRUTE, MechanicCount(1, 10));
        spawn(NPC_WAVE_GREMLIN, MechanicCount(4, 5));
        spawn(NPC_WAVE_SNOWMAN, MechanicCount(2, 10));
    }

    void CheckWave()
    {
        if (_waveCleared || !_waveNumber)
            return;
        for (ObjectGuid const& guid : _waveMobs)
            if (Creature* mob = ObjectAccessor::GetCreature(*me, guid))
                if (mob->IsAlive())
                    return;

        _waveCleared = true;
        if (++_wavesSinceSwoop >= CoAGreench::WavesBeforeSwoop(_reindeerFreed))
        {
            _wavesSinceSwoop = 0;
            if (Creature* sleigh = ObjectAccessor::GetCreature(*me, _sleighGuid))
                sleigh->AI()->DoAction(ACTION_SWOOP_START);
        }
        _events.ScheduleEvent(EVENT_NEXT_WAVE, WAVE_DELAY);
    }

    void UpdateFlight(uint32 diff)
    {
        _events.Update(diff);
        while (uint32 eventId = _events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_SCALE:
                    UpdateScaling();
                    _events.Repeat(1s);
                    break;
                case EVENT_BLIZZARD:
                {
                    for (Player* player : ArenaPlayers())
                        me->EngageWithTarget(player);
                    uint32 const zones = CoAGreench::BlizzardZones(_participants.PeakCount(), _settings.minPlayers);
                    _blizzardSpots.clear();
                    for (Unit* target : RandomPlayers(zones, Tanks()))
                    {
                        Position const spot = target->GetPosition();
                        if (me->CastSpell(target, SPELL_BLIZZARD, true) != SPELL_CAST_OK)
                            continue;
                        _blizzardSpots.push_back(spot);
                        me->SummonCreature(NPC_BLIZZARD_RING, spot, TEMPSUMMON_TIMED_DESPAWN, BLIZZARD_ZONE_MS);
                    }
                    _blizzardIceLeft = BLIZZARD_ZONE_MS / BLIZZARD_ICE_MS - 1;
                    if (!_blizzardSpots.empty())
                        _events.ScheduleEvent(EVENT_BLIZZARD_ICE, Milliseconds(BLIZZARD_ICE_MS));
                    _events.Repeat(Milliseconds(2 * BLIZZARD_ZONE_MS));
                    break;
                }
                case EVENT_BLIZZARD_ICE:
                    ReplayBlizzardIce();
                    break;
                case EVENT_PRESENT_BOMBS:
                    DropPresentBombs();
                    _events.Repeat(8s);
                    break;
                case EVENT_STOCKING_STUFFERS:
                    SpawnBombBots();
                    _events.Repeat(20s);
                    break;
                case EVENT_NEXT_WAVE:
                    SpawnWave();
                    break;
                case EVENT_WAVE_CHECK:
                    CheckWave();
                    _events.Repeat(1s);
                    break;
                case EVENT_WIPE_CHECK:
                    if (ThreatPlayers().empty())
                    {
                        EnterEvadeMode(EVADE_REASON_NO_HOSTILES);
                        return;
                    }
                    _events.Repeat(1s);
                    break;
                default:
                    break;
            }
        }
    }

    void Crash()
    {
        _phase = PHASE_GROUND;
        Talk(SAY_CRASH);
        _sleighGuid.Clear();
        me->GetMotionMaster()->Clear();
        me->SetCanFly(false);
        me->SetDisableGravity(false);
        RestoreGroundScale();
        Position const& home = me->GetHomePosition();
        float x = home.GetPositionX();
        float y = home.GetPositionY();
        float z = home.GetPositionZ();
        me->UpdateGroundPositionZ(x, y, z);
        me->NearTeleportTo(x, y, z, me->GetOrientation());
        me->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        me->SetReactState(REACT_AGGRESSIVE);

        for (ObjectGuid const& guid : _waveMobs)
            if (Creature* mob = ObjectAccessor::GetCreature(*me, guid))
                mob->DespawnOrUnsummon();
        _waveMobs.clear();
        _waveCleared = true;

        Milliseconds const nextIce = _events.GetTimeUntilEvent(EVENT_BLIZZARD_ICE);
        _events.Reset();
        _events.ScheduleEvent(EVENT_SCALE, 1s);
        if (nextIce != Milliseconds::max())
            _events.ScheduleEvent(EVENT_BLIZZARD_ICE, std::max(nextIce, Milliseconds::zero()));
        else
            ClearBlizzardIce();
        ScheduleGroundPhase();
    }

    void Surrender()
    {
        _phase = PHASE_DONE;
        _events.Reset();
        me->InterruptNonMeleeSpells(false);
        me->AttackStop();
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        me->SetFaction(GREENCH_SURRENDER_FACTION);
        Talk(SAY_SURRENDER);

        ClearRaidAuras();
        me->CombatStop(true);
        RecordDefeat();
        EndCombatLog(true);
        GrantRewards(me, _participants);
        _summons.DespawnAll();

        Creature* winter = ObjectAccessor::GetCreature(*me, _winterGuid);
        if (!winter)
            winter = me->SummonCreature(NPC_GREATFATHER_WINTER, me->GetPositionX() + 4.0f, me->GetPositionY(), me->GetPositionZ(),
                me->GetOrientation(), TEMPSUMMON_MANUAL_DESPAWN);
        if (winter)
        {
            if (winter->AI())
                winter->AI()->Talk(1, nullptr, 4s);
            winter->DespawnOrUnsummon(30s);
        }

        me->DespawnOrUnsummon(15s);
    }

    void OnDespawn() override
    {
        EndCombatLog(false);
        if (_phase != PHASE_DONE)
            ReleaseEncounterActors();
        ReleaseArenaSpawns();
        DespawnLooseObjects();
    }

    void ReleaseEncounterActors()
    {
        ClearRaidAuras();
        if (Creature* sleigh = ObjectAccessor::GetCreature(*me, _sleighGuid))
            sleigh->AI()->DoAction(ACTION_RESET);
        if (Creature* winter = ObjectAccessor::GetCreature(*me, _winterGuid))
            winter->DespawnOrUnsummon();
        _summons.DespawnAll();
        DespawnWreck();
    }

    void DespawnWreck()
    {
        if (Creature* wreck = ObjectAccessor::GetCreature(*me, _wreckGuid))
            wreck->DespawnOrUnsummon();
        _wreckGuid.Clear();
    }

    void DespawnAll()
    {
        EndCombatLog(false);
        ReleaseEncounterActors();
        _phase = PHASE_DONE;
        ReleaseArenaSpawns();
        DespawnLooseObjects();
        me->DespawnOrUnsummon();
    }

    void FlyAway()
    {
        if (!ObjectAccessor::GetCreature(*me, _sleighGuid))
            Board();
        if (Creature* sleigh = ObjectAccessor::GetCreature(*me, _sleighGuid))
        {
            _summons.Despawn(sleigh);
            sleigh->AI()->DoAction(ACTION_FLY_AWAY);
        }
        _sleighGuid.Clear();
        ChatHandler(nullptr).SendWorldText("The Abominable Greench has flown away from Winterspring!");
        DespawnAll();
    }

    void ReleaseFlopRoot()
    {
        if (_flopRooted)
            me->SetControlled(false, UNIT_STATE_ROOT);
        _flopRooted = false;
    }

    void RestoreGroundScale()
    {
        if (_inSleigh)
        {
            uint32 const display = me->GetNativeDisplayId();
            CreatureModel const* model = me->GetCreatureTemplate()->GetModelWithDisplayId(display);
            me->SetDisplayId(display, model ? model->DisplayScale : 1.0f);
        }
        _inSleigh = false;
    }

    GameObject* SummonUsableObject(uint32 entry, float x, float y, float z, float angle, uint32 respawnTime)
    {
        std::erase_if(_looseObjects, [this](ObjectGuid const& guid) { return !me->GetMap()->GetGameObject(guid); });
        GameObject* go = me->GetMap()->SummonGameObject(entry, x, y, z, angle, 0.0f, 0.0f, 0.0f, 0.0f, respawnTime);
        if (!go)
            return nullptr;
        go->SetPhaseMask(me->GetPhaseMask(), true);
        if (go->AI())
            go->AI()->SetGUID(me->GetGUID(), 0);
        _looseObjects.push_back(go->GetGUID());
        return go;
    }

    void DespawnLooseObjects()
    {
        for (ObjectGuid const& guid : _looseObjects)
            if (GameObject* go = me->GetMap()->GetGameObject(guid))
                go->Delete();
        _looseObjects.clear();
    }

    void DespawnLooseObjects(uint32 entry)
    {
        std::erase_if(_looseObjects, [this, entry](ObjectGuid const& guid)
        {
            GameObject* go = me->GetMap()->GetGameObject(guid);
            if (!go)
                return true;
            if (go->GetEntry() != entry)
                return false;
            go->Delete();
            return true;
        });
    }

    void SpawnBombBots()
    {
        for (Position const& spot : _bombBotSpots)
            me->SummonCreature(NPC_BOMB_BOT, spot, TEMPSUMMON_TIMED_DESPAWN, 30000);
    }

    void ReleaseArenaSpawns()
    {
        SetArenaRespawn(me->GetMap(), _clearedSpawns, LoadSettings().clearRespawnSeconds, false);
        _clearedSpawns.clear();
    }

    void WrapPlayer(Unit* target)
    {
        Creature* present = me->SummonCreature(NPC_WRAPPED_PRESENT, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 30000);
        if (!present)
            return;
        present->AI()->SetGUID(target->GetGUID());
        if (me->CastSpell(target, SPELL_GIFT_WRAP, true) != SPELL_CAST_OK || !target->HasAura(SPELL_GIFT_WRAP))
            present->DespawnOrUnsummon();
    }

    void ClearRaidAuras()
    {
        for (ObjectGuid const& guid : _participants.All())
        {
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
            {
                player->RemoveAurasDueToSpell(SPELL_AVALANCHE);
                player->RemoveAurasDueToSpell(SPELL_GIFT_WRAP);
                player->RemoveAurasDueToSpell(SPELL_HEART_SHRINK);
                player->RemoveAurasDueToSpell(SPELL_COAL_DUST);
            }
        }
        me->RemoveDynObject(SPELL_BLIZZARD);
    }

    uint32 MechanicCount(uint32 base, uint32 playersPerExtra) const
    {
        return CoAGreench::MechanicCount(base, _participants.PeakCount(), playersPerExtra, _settings.minPlayers);
    }

    std::vector<Player*> ThreatPlayers() const
    {
        std::vector<Player*> players;
        for (ThreatReference const* ref : me->GetThreatMgr().GetUnsortedThreatList())
            if (Player* player = ref->GetVictim()->ToPlayer())
                if (player->IsAlive() && !player->IsGameMaster() && InEncounter(player))
                    players.push_back(player);
        return players;
    }

    bool InEncounter(Player const* player) const
    {
        Position const& home = me->GetHomePosition();
        return player->GetExactDist2d(home.GetPositionX(), home.GetPositionY()) <= _settings.radii.encounter;
    }

    std::vector<Player*> ArenaPlayers() const
    {
        std::vector<Player*> players;
        Position const& home = me->GetHomePosition();
        me->GetMap()->DoForAllPlayers([&](Player* player)
        {
            if (player->IsAlive() && !player->IsGameMaster() && player->GetLevel() >= GIFT_LEVEL && player->InSamePhase(me)
                && player->GetExactDist2d(home.GetPositionX(), home.GetPositionY()) <= _settings.radii.arena)
                players.push_back(player);
        });
        return players;
    }

    std::vector<Unit*> RandomPlayers(uint32 count, GuidSet const& exclude = {}) const
    {
        std::vector<Player*> players = ThreatPlayers();
        Acore::Containers::RandomShuffle(players);
        std::vector<Unit*> targets;
        for (Player* player : players)
        {
            if (targets.size() >= count)
                break;
            if (!exclude.count(player->GetGUID()))
                targets.push_back(player);
        }
        return targets;
    }

    GuidSet Tanks() const
    {
        GuidSet tanks;
        if (Unit* victim = me->GetVictim())
            tanks.insert(victim->GetGUID());
        for (ObjectGuid const& guid : _waveMobs)
            if (Creature* mob = ObjectAccessor::GetCreature(*me, guid))
                if (mob->IsAlive())
                    if (Unit* victim = mob->GetVictim())
                        tanks.insert(victim->GetGUID());
        return tanks;
    }

    void UpdateScaling()
    {
        std::vector<Player*> players = ThreatPlayers();
        for (Player* player : players)
            _participants.OnThreat(player->GetGUID());
        uint32 const peak = _participants.UpdatePeak(uint32(players.size()));
        ApplyMaxHealth(CoAGreench::ScaledHealth(_settings.baseHealth, peak, _settings.healthPerExtraPlayer, _settings.minPlayers), false);
    }

    void ApplyMaxHealth(uint32 maxHealth, bool full)
    {
        maxHealth = std::max<uint32>(1, maxHealth);
        if (!full && me->GetMaxHealth() == maxHealth)
            return;
        float const pct = full ? 100.0f : me->GetHealthPct();
        me->SetCreateHealth(maxHealth);
        me->SetStatFlatModifier(UNIT_MOD_HEALTH, BASE_VALUE, float(maxHealth));
        me->SetMaxHealth(maxHealth);
        me->SetHealth(std::max<uint32>(1, uint32(double(maxHealth) * pct / 100.0 + 0.5)));
    }

    void GrowHeartShrink()
    {
        for (ObjectGuid const& guid : _participants.All())
            if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                if (InEncounter(player))
                    if (Aura* aura = player->GetAura(SPELL_HEART_SHRINK))
                        aura->ModStackAmount(1);
    }

    void ClearBlizzardIce()
    {
        _blizzardSpots.clear();
        _blizzardIceLeft = 0;
    }

    void ReplayBlizzardIce()
    {
        for (Position const& spot : _blizzardSpots)
            me->CastSpell(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), SPELL_BLIZZARD_ICE, true);
        if (_blizzardIceLeft && --_blizzardIceLeft)
            _events.ScheduleEvent(EVENT_BLIZZARD_ICE, Milliseconds(BLIZZARD_ICE_MS));
        else
            _blizzardSpots.clear();
    }

    void DropPresentBombs()
    {
        for (Unit* target : RandomPlayers(MechanicCount(3, 5)))
            me->SummonCreature(NPC_PRESENT_BOMB, target->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 6000);
    }

    void SpawnPresents(uint32 presents)
    {
        for (Unit* target : RandomPlayers(presents))
        {
            float const angle = frand(0.0f, 2.0f * float(M_PI));
            float const distance = frand(3.0f, 6.0f);
            float x = target->GetPositionX() + distance * std::cos(angle);
            float y = target->GetPositionY() + distance * std::sin(angle);
            float z = target->GetPositionZ();
            me->UpdateGroundPositionZ(x, y, z);
            SummonUsableObject(GO_SUSPICIOUS_PRESENT, x, y, z, angle, 40);
        }
    }

    void SpawnArena()
    {
        Position const& home = me->GetHomePosition();
        for (uint32 i = 0; i < 4; ++i)
        {
            float const angle = float(M_PI) / 4.0f + float(i) * float(M_PI) / 2.0f;
            float x = home.GetPositionX() + _settings.radii.trees * std::cos(angle);
            float y = home.GetPositionY() + _settings.radii.trees * std::sin(angle);
            float z = home.GetPositionZ();
            me->UpdateGroundPositionZ(x, y, z);
            me->SummonGameObject(GO_TREE, x, y, z, angle, 0.0f, 0.0f, 0.0f, 0.0f, 0);

            for (uint32 sack = 0; sack < SACKS_PER_TREE; ++sack)
            {
                float const around = angle + float(M_PI) + float(sack) * 2.0f * float(M_PI) / SACKS_PER_TREE;
                float sx = x + SACK_TREE_OFFSET * std::cos(around);
                float sy = y + SACK_TREE_OFFSET * std::sin(around);
                float sz = z;
                me->UpdateGroundPositionZ(sx, sy, sz);
                SummonUsableObject(GO_LASSO_SACK, sx, sy, sz, angle, 0);
            }

            float bx = home.GetPositionX() + (_settings.radii.trees - BOMB_BOT_TREE_OFFSET) * std::cos(angle);
            float by = home.GetPositionY() + (_settings.radii.trees - BOMB_BOT_TREE_OFFSET) * std::sin(angle);
            float bz = z;
            me->UpdateGroundPositionZ(bx, by, bz);
            _bombBotSpots.emplace_back(bx, by, bz, angle + float(M_PI));
        }
    }

    void StartCombatLog()
    {
        if (_combatLogOpen)
            return;
        Map* map = me->FindMap();
        if (!map)
            return;
        _combatLogOpen = true;
        Position const& home = me->GetHomePosition();
        sScriptMgr->OnCombatLogOpenWorldEncounterStart(map, LOCKOUT_MAP, me, home.GetPositionX(),
            home.GetPositionY(), _settings.radii.encounter);
    }

    void EndCombatLog(bool kill)
    {
        if (!_combatLogOpen)
            return;
        _combatLogOpen = false;
        if (Map* map = me->FindMap())
            sScriptMgr->OnCombatLogOpenWorldEncounterEnd(map, LOCKOUT_MAP, me, kill);
    }

    Settings _settings;
    Participants _participants;
    EventMap _events;
    SummonList _summons;
    ObjectGuid _sleighGuid;
    ObjectGuid _wreckGuid;
    ObjectGuid _winterGuid;
    std::vector<ObjectGuid::LowType> _clearedSpawns;
    std::vector<Position> _bombBotSpots;
    GuidVector _looseObjects;
    GuidVector _waveMobs;
    uint32 _waveNumber = 0;
    uint32 _wavesSinceSwoop = 0;
    uint32 _reindeerFreed = 0;
    bool _waveCleared = true;
    bool _pullAllowed = false;
    uint32 _autoPullTimer = 0;
    bool _pullCalled = false;
    bool _boardPending = false;
    uint32 _boardRetryTimer = 0;
    bool _inSleigh = false;
    bool _flopRooted = false;
    uint32 _clearTimer = 0;
    std::vector<Position> _blizzardSpots;
    uint32 _blizzardIceLeft = 0;
    bool _leaving = false;
    uint32 _phase = PHASE_PATROL;
    bool _arenaSpawned = false;
    bool _engaged = false;
    bool _tantrumFirst = false;
    bool _tantrumSecond = false;
    bool _combatLogOpen = false;
};

struct npc_greench_wrapped_present : public ScriptedAI
{
    explicit npc_greench_wrapped_present(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        ScriptedAI::InitializeAI();
    }

    void SetGUID(ObjectGuid const& guid, int32) override
    {
        _wrapped = guid;
    }

    void JustDied(Unit*) override
    {
        Release();
        me->DespawnOrUnsummon(1s);
    }

    void UpdateAI(uint32) override
    {
        if (!_wrapped)
            return;
        Player* player = ObjectAccessor::GetPlayer(*me, _wrapped);
        if (!player || !player->IsAlive() || !player->HasAura(SPELL_GIFT_WRAP))
            me->DespawnOrUnsummon();
    }

private:
    void Release()
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, _wrapped))
            player->RemoveAurasDueToSpell(SPELL_GIFT_WRAP);
    }

    ObjectGuid _wrapped;
};

struct npc_greench_present_bomb : public ScriptedAI
{
    explicit npc_greench_present_bomb(Creature* creature) : ScriptedAI(creature) { }

    void InitializeAI() override
    {
        me->SetReactState(REACT_PASSIVE);
        ScriptedAI::InitializeAI();
    }

    void UpdateAI(uint32 diff) override
    {
        if (_exploded)
            return;
        if (!_ringPlaced)
        {
            _ringPlaced = true;
            Creature* ring = me->SummonCreature(NPC_PRESENT_BOMB_RING, me->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, _timer);
            if (!ring)
            {
                _exploded = true;
                me->DespawnOrUnsummon();
                return;
            }
            _ringGuid = ring->GetGUID();
        }
        if (_timer > diff)
        {
            _timer -= diff;
            return;
        }
        _exploded = true;
        DoCastSelf(SPELL_PRESENT_BOMB, true);
        me->DespawnOrUnsummon(1s);
    }

    void OnDespawn() override
    {
        if (Creature* ring = ObjectAccessor::GetCreature(*me, _ringGuid))
            ring->DespawnOrUnsummon();
    }

private:
    ObjectGuid _ringGuid;
    uint32 _timer = 3000;
    bool _ringPlaced = false;
    bool _exploded = false;
};

void AddSC_CoAWinterVeilGreenchBoss()
{
    RegisterCreatureAI(boss_winter_veil_greench);
    RegisterCreatureAI(npc_greench_wrapped_present);
    RegisterCreatureAI(npc_greench_present_bomb);
}
