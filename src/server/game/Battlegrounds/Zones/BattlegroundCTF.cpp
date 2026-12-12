#include "BattlegroundCTF.h"
#include "BattlegroundMgr.h"
#include "BattlegroundSeasonData.h"
#include "GameGraveyard.h"
#include "GameObject.h"
#include "Log.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "World.h"
#include "WorldStateDefines.h"
#include "WorldStatePackets.h"
#include <cmath>

namespace
{
    uint32 BuffRespawnTime(uint32 entry)
    {
        switch (entry)
        {
            case BG_OBJECTID_SPEEDBUFF_ENTRY:
                return SPEED_BUFF_RESPAWN_TIME;
            case BG_OBJECTID_REGENBUFF_ENTRY:
                return RESTORATION_BUFF_RESPAWN_TIME;
            default:
                return BERSERKING_BUFF_RESPAWN_TIME;
        }
    }

    Battleground* CloneTemplate(Battleground* bg)
    {
        return new BattlegroundCTF(*static_cast<BattlegroundCTF*>(bg));
    }

    void FillWorldStates(Battleground* bg, WorldPackets::WorldState::InitWorldStates& packet)
    {
        if (bg)
            bg->FillInitialWorldStates(packet);
    }
}

BattlegroundCTF::BattlegroundCTF(Ctf::MapData const* data) : _data(data)
{
    BgObjects.resize(BG_WS_OBJECT_MAX + data->Objects.size());
    StartMessageIds[BG_STARTING_EVENT_SECOND] = data->StartTextOneMinute;
    StartMessageIds[BG_STARTING_EVENT_THIRD] = data->StartTextHalfMinute;
}

void BattlegroundCTF::RegisterLoadedMaps()
{
    for (Ctf::MapData const* data : Ctf::All())
    {
        BattlegroundQueueTypeId const queue = sBattlegroundMgr->RegisterCustomBattlegroundType(data->TypeId,
            new BattlegroundCTF(data), &CloneTemplate);
        if (queue == BATTLEGROUND_QUEUE_NONE)
        {
            LOG_ERROR("bg.battleground", "No free battleground queue for CTF battleground {}, it is not registered.",
                uint32(data->TypeId));
            continue;
        }

        if (data->ZoneId && !Player::bgZoneIdToFillWorldStates.contains(data->ZoneId))
            Player::bgZoneIdToFillWorldStates[data->ZoneId] = &FillWorldStates;
    }
}

bool BattlegroundCTF::SetupBattleground()
{
    bool const weekend = sBattlegroundMgr->IsBGWeekend(GetCreditTypeID());
    _honorWinKills = weekend ? 3 : 1;
    _honorEndKills = weekend ? 4 : 2;
    _reputationCapture = CountsAsWarsong()
        ? uint32((weekend ? 45 : 35) * sWorld->getRate(RATE_REPUTATION_GAIN_WSG)) : 0;

    for (std::size_t i = 0; i < _data->Objects.size(); ++i)
    {
        Ctf::ObjectSpawn const& spawn = _data->Objects[i];
        uint32 const respawn = spawn.Kind == Ctf::ObjectKind::Gate ? RESPAWN_IMMEDIATELY : BuffRespawnTime(spawn.Entry);
        if (!AddObject(ObjectSlot(i), spawn.Entry, spawn.Pos.GetPositionX(), spawn.Pos.GetPositionY(),
            spawn.Pos.GetPositionZ(), spawn.Pos.GetOrientation(), spawn.Rotation[0], spawn.Rotation[1],
            spawn.Rotation[2], spawn.Rotation[3], respawn))
        {
            LOG_ERROR("sql.sql", "BattlegroundCTF {}: failed to spawn gameobject {}, battleground not created.",
                uint32(_data->TypeId), spawn.Entry);
            return false;
        }
    }

    for (TeamId team : {TEAM_ALLIANCE, TEAM_HORDE})
    {
        GraveyardStruct const* graveyard = sGraveyard->GetGraveyard(_data->RezGraveyards[team]);
        Position const rez(graveyard ? graveyard->x : 0.0f, graveyard ? graveyard->y : 0.0f,
            graveyard ? graveyard->z : 0.0f);
        uint32 const slot = team == TEAM_ALLIANCE ? WS_SPIRIT_MAIN_ALLIANCE : WS_SPIRIT_MAIN_HORDE;
        if (!graveyard || !AddSpiritGuide(slot, rez.GetPositionX(), rez.GetPositionY(), rez.GetPositionZ(),
            rez.GetAbsoluteAngle(_data->FlagStands[team]), team))
        {
            LOG_ERROR("sql.sql", "BattlegroundCTF {}: failed to spawn a spirit guide, battleground not created.",
                uint32(_data->TypeId));
            return false;
        }
    }

    return true;
}

void BattlegroundCTF::Init()
{
    BattlegroundWS::Init();
    if (!CountsAsWarsong())
        _configurableMaxTeamScore = _data->CapturesToWin;

    _flagReturnAfterCaptureMs = _data->FlagReturnAfterCaptureSeconds * IN_MILLISECONDS;
    _pendingGateDespawns.clear();
}

bool BattlegroundCTF::CountsAsWarsong() const
{
    return BattlegroundSeason::CreditType(_data->TypeId) == BATTLEGROUND_WS;
}

void BattlegroundCTF::SpawnObjectsOfKind(Ctf::ObjectKind kind, uint32 respawnTime)
{
    for (std::size_t i = 0; i < _data->Objects.size(); ++i)
        if (_data->Objects[i].Kind == kind)
            SpawnBGObject(ObjectSlot(i), respawnTime);
}

void BattlegroundCTF::AddStandFlags()
{
    for (TeamId team : {TEAM_ALLIANCE, TEAM_HORDE})
    {
        Position const& stand = _data->FlagStands[team];
        float const o = stand.GetOrientation();
        uint32 const slot = team == TEAM_ALLIANCE ? BG_WS_OBJECT_A_FLAG : BG_WS_OBJECT_H_FLAG;
        uint32 const entry = team == TEAM_ALLIANCE ? BG_OBJECT_A_FLAG_WS_ENTRY : BG_OBJECT_H_FLAG_WS_ENTRY;
        if (!AddObject(slot, entry, stand.GetPositionX(), stand.GetPositionY(), stand.GetPositionZ(), o, 0.0f, 0.0f,
            std::sin(o / 2.0f), std::cos(o / 2.0f), RESPAWN_IMMEDIATELY))
            LOG_ERROR("bg.battleground", "BattlegroundCTF {}: failed to spawn the {} flag.", uint32(_data->TypeId),
                team == TEAM_ALLIANCE ? "Alliance" : "Horde");
    }
}

void BattlegroundCTF::StartingEventCloseDoors()
{
    for (std::size_t i = 0; i < _data->Objects.size(); ++i)
    {
        if (_data->Objects[i].Kind != Ctf::ObjectKind::Gate)
            continue;

        DoorClose(ObjectSlot(i));
        SpawnBGObject(ObjectSlot(i), RESPAWN_IMMEDIATELY);
        if (GameObject* gate = GetBGObject(ObjectSlot(i)))
            gate->SetGameObjectFlag(GO_FLAG_NOT_SELECTABLE);
    }

    SpawnObjectsOfKind(Ctf::ObjectKind::Buff, RESPAWN_ONE_DAY);
}

void BattlegroundCTF::StartingEventOpenDoors()
{
    for (std::size_t i = 0; i < _data->Objects.size(); ++i)
    {
        Ctf::ObjectSpawn const& spawn = _data->Objects[i];
        if (spawn.Kind != Ctf::ObjectKind::Gate)
            continue;

        DoorOpen(ObjectSlot(i));
        if (spawn.DespawnAfterSeconds)
            _pendingGateDespawns.emplace_back(ObjectSlot(i), spawn.DespawnAfterSeconds * IN_MILLISECONDS);
        else
            SpawnBGObject(ObjectSlot(i), RESPAWN_ONE_DAY);
    }

    AddStandFlags();
    SpawnObjectsOfKind(Ctf::ObjectKind::Buff, RESPAWN_IMMEDIATELY);

    if (CountsAsWarsong())
        StartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, WS_EVENT_START_BATTLE);

    UpdateWorldState(WORLD_STATE_BATTLEGROUND_WS_STATE_TIMER_ACTIVE, 1);
    _bgEvents.ScheduleEvent(BG_WS_EVENT_UPDATE_GAME_TIME, 0ms);
    _bgEvents.ScheduleEvent(BG_WS_EVENT_NO_TIME_LEFT,
        Milliseconds(BG_WS_TOTAL_GAME_TIME - 2 * MINUTE * IN_MILLISECONDS));
}

void BattlegroundCTF::PostUpdateImpl(uint32 diff)
{
    BattlegroundWS::PostUpdateImpl(diff);

    if (_pendingGateDespawns.empty() || GetStatus() != STATUS_IN_PROGRESS)
        return;

    for (auto itr = _pendingGateDespawns.begin(); itr != _pendingGateDespawns.end();)
    {
        if (itr->second > diff)
        {
            itr->second -= diff;
            ++itr;
            continue;
        }

        SpawnBGObject(itr->first, RESPAWN_ONE_DAY);
        itr = _pendingGateDespawns.erase(itr);
    }
}

void BattlegroundCTF::UpdateEveryTick()
{
    CaptureFlagsAtStands();
}

bool BattlegroundCTF::UpdatePlayerScore(Player* player, uint32 type, uint32 value, bool doAddHonor)
{
    if (CountsAsWarsong())
        return BattlegroundWS::UpdatePlayerScore(player, type, value, doAddHonor);

    return Battleground::UpdatePlayerScore(player, type, value, doAddHonor);
}

void BattlegroundCTF::CaptureFlagsAtStands()
{
    for (TeamId team : {TEAM_ALLIANCE, TEAM_HORDE})
    {
        if (GetStatus() != STATUS_IN_PROGRESS || GetFlagState(team) != BG_WS_FLAG_STATE_ON_BASE)
            continue;

        Player* carrier = ObjectAccessor::GetPlayer(FindBgMap(), GetFlagPickerGUID(GetOtherTeamId(team)));
        if (!carrier || !carrier->IsAlive() || carrier->GetTeamId() != team)
            continue;

        if (Ctf::InCaptureRange(carrier->GetPosition(), _data->FlagStands[team], _data->CaptureRadius))
            EventPlayerCapturedFlag(carrier);
    }
}

GraveyardStruct const* BattlegroundCTF::GetClosestGraveyard(Player* player)
{
    return sGraveyard->GetGraveyard(_data->RezGraveyards[player->GetTeamId()]);
}
