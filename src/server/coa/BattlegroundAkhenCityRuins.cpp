/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "BattlegroundAkhenCityRuins.h"
#include "BattlegroundMgr.h"
#include "GameGraveyard.h"
#include "GameObject.h"
#include "Log.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "World.h"
#include "WorldPacket.h"
#include "WorldStateDefines.h"
#include "WorldStatePackets.h"
#include <cmath>

using namespace AkhenCityRuins;

namespace
{
    struct Placement
    {
        float X;
        float Y;
        float Z;
        float O;
    };

    constexpr float Pi = 3.14159265f;

    constexpr Placement AllianceGate { 4022.5f, 1784.25f, 5.83f, 0.0f };
    constexpr Placement HordeGate { 4378.0f, 1784.25f, 6.55f, Pi };
    constexpr Placement AllianceStand { 4005.0f, 1784.25f, 6.21f, 0.0f };
    constexpr Placement HordeStand { 4395.5f, 1784.25f, 6.79f, Pi };
    constexpr float AllianceSpiritFacing = 2.0131705f;
    constexpr float HordeSpiritFacing = 5.0150065f;

    constexpr uint32 DefaultUnknownTwoState = 2;

    Placement const& OwnStand(TeamId teamId)
    {
        return teamId == TEAM_ALLIANCE ? AllianceStand : HordeStand;
    }

    void ClickDroppedFlag(Player* player, GameObject* gameObject, Battleground* bg)
    {
        if (IsCaptureTheFlagType(bg->GetBgTypeID(true)))
            bg->EventPlayerClickedOnFlag(player, gameObject);
    }

    void FillZoneWorldStates(Battleground* bg, WorldPackets::WorldState::InitWorldStates& packet)
    {
        if (bg && bg->GetBgTypeID(true) == BATTLEGROUND_ACR)
        {
            bg->FillInitialWorldStates(packet);
            return;
        }

        packet.Worldstates.reserve(8);
        packet.Worldstates.emplace_back(WORLD_STATE_BATTLEGROUND_WS_FLAG_CAPTURES_ALLIANCE, 0);
        packet.Worldstates.emplace_back(WORLD_STATE_BATTLEGROUND_WS_FLAG_CAPTURES_HORDE, 0);
        packet.Worldstates.emplace_back(WORLD_STATE_BATTLEGROUND_WS_UNK_0, 0);
        packet.Worldstates.emplace_back(WORLD_STATE_BATTLEGROUND_WS_UNK_1, 0);
        packet.Worldstates.emplace_back(WORLD_STATE_BATTLEGROUND_WS_UNK_2, DefaultUnknownTwoState);
        packet.Worldstates.emplace_back(WORLD_STATE_BATTLEGROUND_WS_FLAG_CAPTURES_MAX, MaxTeamScore);
        packet.Worldstates.emplace_back(WORLD_STATE_BATTLEGROUND_WS_FLAG_STATE_HORDE, FLAG_STATE_ON_BASE);
        packet.Worldstates.emplace_back(WORLD_STATE_BATTLEGROUND_WS_FLAG_STATE_ALLIANCE, FLAG_STATE_ON_BASE);
    }
}

bool IsCaptureTheFlagType(BattlegroundTypeId typeId)
{
    return typeId == BATTLEGROUND_WS || typeId == BATTLEGROUND_ACR;
}

bool CanCaptureFlag(float distanceToOwnStand, bool ownFlagAtStand)
{
    return ownFlagAtStand && distanceToOwnStand <= CaptureRadius;
}

TeamId TimeoutWinner(uint32 allianceScore, uint32 hordeScore, TeamId lastCapturer)
{
    if (allianceScore == hordeScore)
        return lastCapturer;

    return hordeScore > allianceScore ? TEAM_HORDE : TEAM_ALLIANCE;
}

void BattlegroundAkhenCityRuinsScore::UpdateScore(uint32 type, uint32 value)
{
    switch (type)
    {
        case SCORE_FLAG_CAPTURES:
            FlagCaptures += value;
            break;
        case SCORE_FLAG_RETURNS:
            FlagReturns += value;
            break;
        default:
            BattlegroundScore::UpdateScore(type, value);
            break;
    }
}

void BattlegroundAkhenCityRuinsScore::BuildObjectivesBlock(WorldPacket& data)
{
    data << uint32(2);
    data << uint32(FlagCaptures);
    data << uint32(FlagReturns);
}

BattlegroundAkhenCityRuins::BattlegroundAkhenCityRuins()
{
    BgObjects.resize(OBJECT_MAX);
    BgCreatures.resize(CREATURE_MAX);

    StartMessageIds[BG_STARTING_EVENT_SECOND] = TEXT_START_ONE_MINUTE;
    StartMessageIds[BG_STARTING_EVENT_THIRD] = TEXT_START_HALF_MINUTE;
    StartMessageIds[BG_STARTING_EVENT_FOURTH] = TEXT_BATTLE_HAS_BEGUN;

    _flagState[TEAM_ALLIANCE] = FLAG_STATE_ON_BASE;
    _flagState[TEAM_HORDE] = FLAG_STATE_ON_BASE;
    _lastFlagCaptureTeam = TEAM_NEUTRAL;
    _honorWinKills = 0;
    _honorEndKills = 0;
}

void BattlegroundAkhenCityRuins::PostUpdateImpl(uint32 diff)
{
    if (GetStatus() != STATUS_IN_PROGRESS)
        return;

    CheckCapture(TEAM_ALLIANCE);
    CheckCapture(TEAM_HORDE);

    if (GetStatus() != STATUS_IN_PROGRESS)
        return;

    _bgEvents.Update(diff);
    switch (_bgEvents.ExecuteEvent())
    {
        case EVENT_UPDATE_GAME_TIME:
            UpdateWorldState(WORLD_STATE_BATTLEGROUND_WS_STATE_TIMER, GetMatchTime());
            _bgEvents.ScheduleEvent(EVENT_UPDATE_GAME_TIME,
                Milliseconds(((TotalGameTime - GetStartTime()) % (MINUTE * IN_MILLISECONDS)) + 1));
            break;
        case EVENT_NO_TIME_LEFT:
            EndBattleground(TimeoutWinner(GetTeamScore(TEAM_ALLIANCE), GetTeamScore(TEAM_HORDE), _lastFlagCaptureTeam));
            break;
        case EVENT_RESPAWN_BOTH_FLAGS:
            SpawnBGObject(OBJECT_FLAG_HORDE, RESPAWN_IMMEDIATELY);
            SpawnBGObject(OBJECT_FLAG_ALLIANCE, RESPAWN_IMMEDIATELY);
            SendBroadcastText(TEXT_FLAGS_PLACED, CHAT_MSG_BG_SYSTEM_NEUTRAL);
            PlaySoundToAll(SOUND_FLAG_PLACED);
            break;
        case EVENT_ALLIANCE_DROP_FLAG:
            RespawnFlagAfterDrop(TEAM_ALLIANCE);
            break;
        case EVENT_HORDE_DROP_FLAG:
            RespawnFlagAfterDrop(TEAM_HORDE);
            break;
        case EVENT_BOTH_FLAGS_KEPT10:
            for (TeamId teamId : { TEAM_ALLIANCE, TEAM_HORDE })
                if (Player* player = ObjectAccessor::GetPlayer(FindBgMap(), GetFlagPickerGUID(teamId)))
                    player->CastSpell(player, SPELL_FOCUSED_ASSAULT, true);
            break;
        case EVENT_BOTH_FLAGS_KEPT15:
            for (TeamId teamId : { TEAM_ALLIANCE, TEAM_HORDE })
                if (Player* player = ObjectAccessor::GetPlayer(FindBgMap(), GetFlagPickerGUID(teamId)))
                {
                    player->RemoveAurasDueToSpell(SPELL_FOCUSED_ASSAULT);
                    player->CastSpell(player, SPELL_BRUTAL_ASSAULT, true);
                }
            break;
        case EVENT_DESPAWN_GATES:
            SpawnBGObject(OBJECT_GATE_ALLIANCE, RESPAWN_ONE_DAY);
            SpawnBGObject(OBJECT_GATE_HORDE, RESPAWN_ONE_DAY);
            break;
    }
}

void BattlegroundAkhenCityRuins::CheckCapture(TeamId teamId)
{
    Player* player = ObjectAccessor::GetPlayer(FindBgMap(), GetFlagPickerGUID(GetOtherTeamId(teamId)));
    if (!player || !player->IsAlive())
        return;

    Placement const& stand = OwnStand(teamId);
    if (CanCaptureFlag(player->GetExactDist(stand.X, stand.Y, stand.Z), GetFlagState(teamId) == FLAG_STATE_ON_BASE))
        EventPlayerCapturedFlag(player);
}

void BattlegroundAkhenCityRuins::StartingEventCloseDoors()
{
    for (uint32 i = OBJECT_GATE_ALLIANCE; i <= OBJECT_GATE_HORDE; ++i)
    {
        DoorClose(i);
        SpawnBGObject(i, RESPAWN_IMMEDIATELY);
    }

    for (uint32 i = OBJECT_FLAG_ALLIANCE; i <= OBJECT_FLAG_HORDE; ++i)
        SpawnBGObject(i, RESPAWN_ONE_DAY);
}

void BattlegroundAkhenCityRuins::StartingEventOpenDoors()
{
    for (uint32 i = OBJECT_GATE_ALLIANCE; i <= OBJECT_GATE_HORDE; ++i)
        DoorOpen(i);

    for (uint32 i = OBJECT_FLAG_ALLIANCE; i <= OBJECT_FLAG_HORDE; ++i)
        SpawnBGObject(i, RESPAWN_IMMEDIATELY);

    StartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, StartBattleEvent);
    UpdateWorldState(WORLD_STATE_BATTLEGROUND_WS_STATE_TIMER_ACTIVE, 1);
    _bgEvents.ScheduleEvent(EVENT_UPDATE_GAME_TIME, 0ms);
    _bgEvents.ScheduleEvent(EVENT_NO_TIME_LEFT, Milliseconds(TotalGameTime - 2 * MINUTE * IN_MILLISECONDS));
    _bgEvents.ScheduleEvent(EVENT_DESPAWN_GATES, GateDespawnTime);
}

void BattlegroundAkhenCityRuins::AddPlayer(Player* player)
{
    Battleground::AddPlayer(player);
    PlayerScores.emplace(player->GetGUID().GetCounter(), new BattlegroundAkhenCityRuinsScore(player->GetGUID()));
}

void BattlegroundAkhenCityRuins::RespawnFlagAfterDrop(TeamId teamId)
{
    if (GetStatus() != STATUS_IN_PROGRESS || GetFlagState(teamId) != FLAG_STATE_ON_GROUND)
        return;

    UpdateFlagState(teamId, FLAG_STATE_ON_BASE);
    SpawnBGObject(teamId == TEAM_ALLIANCE ? OBJECT_FLAG_ALLIANCE : OBJECT_FLAG_HORDE, RESPAWN_IMMEDIATELY);
    SendBroadcastText(TEXT_FLAGS_PLACED, CHAT_MSG_BG_SYSTEM_NEUTRAL);
    PlaySoundToAll(SOUND_FLAG_PLACED);

    if (GameObject* flag = GetBgMap()->GetGameObject(_droppedFlagGUID[teamId]))
        flag->Delete();

    SetDroppedFlagGUID(ObjectGuid::Empty, teamId);
    _bgEvents.CancelEvent(EVENT_BOTH_FLAGS_KEPT10);
    _bgEvents.CancelEvent(EVENT_BOTH_FLAGS_KEPT15);
    RemoveAssaultAuras();
}

void BattlegroundAkhenCityRuins::EventPlayerCapturedFlag(Player* player)
{
    if (GetStatus() != STATUS_IN_PROGRESS)
        return;

    TeamId const teamId = player->GetTeamId();

    player->RemoveAurasWithInterruptFlags(AURA_INTERRUPT_FLAG_ENTER_PVP_COMBAT);
    RemoveAssaultAuras();

    m_TeamScores[teamId] += 1;
    SetFlagPicker(ObjectGuid::Empty, GetOtherTeamId(teamId));
    UpdateFlagState(GetOtherTeamId(teamId), FLAG_STATE_ON_BASE);

    if (teamId == TEAM_ALLIANCE)
    {
        player->RemoveAurasDueToSpell(SPELL_HORDE_FLAG);
        PlaySoundToAll(SOUND_FLAG_CAPTURED_ALLIANCE);
        SendBroadcastText(TEXT_CAPTURED_HORDE_FLAG, CHAT_MSG_BG_SYSTEM_ALLIANCE, player);
    }
    else
    {
        player->RemoveAurasDueToSpell(SPELL_ALLIANCE_FLAG);
        PlaySoundToAll(SOUND_FLAG_CAPTURED_HORDE);
        SendBroadcastText(TEXT_CAPTURED_ALLIANCE_FLAG, CHAT_MSG_BG_SYSTEM_HORDE, player);
    }

    SpawnBGObject(OBJECT_FLAG_HORDE, FlagRespawnTime);
    SpawnBGObject(OBJECT_FLAG_ALLIANCE, FlagRespawnTime);

    UpdateWorldState(teamId == TEAM_ALLIANCE ? WORLD_STATE_BATTLEGROUND_WS_FLAG_CAPTURES_ALLIANCE :
        WORLD_STATE_BATTLEGROUND_WS_FLAG_CAPTURES_HORDE, GetTeamScore(teamId));
    UpdatePlayerScore(player, SCORE_FLAG_CAPTURES, 1);
    _lastFlagCaptureTeam = teamId;

    RewardHonorToTeam(GetBonusHonorFromKill(2), teamId);

    _bgEvents.CancelEvent(EVENT_BOTH_FLAGS_KEPT10);
    _bgEvents.CancelEvent(EVENT_BOTH_FLAGS_KEPT15);

    if (GetTeamScore(TEAM_ALLIANCE) >= MaxTeamScore || GetTeamScore(TEAM_HORDE) >= MaxTeamScore)
    {
        UpdateWorldState(WORLD_STATE_BATTLEGROUND_WS_STATE_TIMER_ACTIVE, 0);
        EndBattleground(GetTeamScore(TEAM_HORDE) >= MaxTeamScore ? TEAM_HORDE : TEAM_ALLIANCE);
    }
    else
        _bgEvents.ScheduleEvent(EVENT_RESPAWN_BOTH_FLAGS, Milliseconds(FlagRespawnTime));
}

void BattlegroundAkhenCityRuins::EventPlayerDroppedFlag(Player* player)
{
    if (GetFlagPickerGUID(TEAM_HORDE) != player->GetGUID() && GetFlagPickerGUID(TEAM_ALLIANCE) != player->GetGUID())
        return;

    SetFlagPicker(ObjectGuid::Empty, GetOtherTeamId(player->GetTeamId()));
    player->RemoveAurasDueToSpell(player->GetTeamId() == TEAM_ALLIANCE ? SPELL_HORDE_FLAG : SPELL_ALLIANCE_FLAG);
    player->RemoveAurasDueToSpell(SPELL_FOCUSED_ASSAULT);
    player->RemoveAurasDueToSpell(SPELL_BRUTAL_ASSAULT);

    if (GetStatus() != STATUS_IN_PROGRESS)
        return;

    player->CastSpell(player, SPELL_RECENTLY_DROPPED_FLAG, true);
    if (player->GetTeamId() == TEAM_ALLIANCE)
    {
        UpdateFlagState(TEAM_HORDE, FLAG_STATE_ON_GROUND);
        player->CastSpell(player, SPELL_HORDE_FLAG_DROPPED, true);
        SendBroadcastText(TEXT_HORDE_FLAG_DROPPED, CHAT_MSG_BG_SYSTEM_HORDE, player);
        _bgEvents.RescheduleEvent(EVENT_HORDE_DROP_FLAG, FlagDropTime);
    }
    else
    {
        UpdateFlagState(TEAM_ALLIANCE, FLAG_STATE_ON_GROUND);
        player->CastSpell(player, SPELL_ALLIANCE_FLAG_DROPPED, true);
        SendBroadcastText(TEXT_ALLIANCE_FLAG_DROPPED, CHAT_MSG_BG_SYSTEM_ALLIANCE, player);
        _bgEvents.RescheduleEvent(EVENT_ALLIANCE_DROP_FLAG, FlagDropTime);
    }
}

void BattlegroundAkhenCityRuins::PickUpFlag(Player* player, TeamId flagTeam)
{
    SetFlagPicker(player->GetGUID(), flagTeam);
    UpdateFlagState(flagTeam, FLAG_STATE_ON_PLAYER);
    player->CastSpell(player, flagTeam == TEAM_ALLIANCE ? SPELL_ALLIANCE_FLAG : SPELL_HORDE_FLAG, true);

    if (flagTeam == TEAM_ALLIANCE)
    {
        PlaySoundToAll(SOUND_ALLIANCE_FLAG_PICKED_UP);
        SendBroadcastText(TEXT_ALLIANCE_FLAG_PICKED_UP, CHAT_MSG_BG_SYSTEM_HORDE, player);
    }
    else
    {
        PlaySoundToAll(SOUND_HORDE_FLAG_PICKED_UP);
        SendBroadcastText(TEXT_HORDE_FLAG_PICKED_UP, CHAT_MSG_BG_SYSTEM_ALLIANCE, player);
    }
}

void BattlegroundAkhenCityRuins::ReturnFlag(Player* player, TeamId flagTeam)
{
    UpdateFlagState(flagTeam, FLAG_STATE_ON_BASE);
    SpawnBGObject(flagTeam == TEAM_ALLIANCE ? OBJECT_FLAG_ALLIANCE : OBJECT_FLAG_HORDE, RESPAWN_IMMEDIATELY);
    UpdatePlayerScore(player, SCORE_FLAG_RETURNS, 1);

    PlaySoundToAll(SOUND_FLAG_RETURNED);
    if (flagTeam == TEAM_ALLIANCE)
        SendBroadcastText(TEXT_ALLIANCE_FLAG_RETURNED, CHAT_MSG_BG_SYSTEM_ALLIANCE, player);
    else
        SendBroadcastText(TEXT_HORDE_FLAG_RETURNED, CHAT_MSG_BG_SYSTEM_HORDE, player);

    _bgEvents.CancelEvent(EVENT_BOTH_FLAGS_KEPT10);
    _bgEvents.CancelEvent(EVENT_BOTH_FLAGS_KEPT15);
    RemoveAssaultAuras();
}

void BattlegroundAkhenCityRuins::EventPlayerClickedOnFlag(Player* player, GameObject* gameObject)
{
    if (GetStatus() != STATUS_IN_PROGRESS)
        return;

    player->RemoveAurasWithInterruptFlags(AURA_INTERRUPT_FLAG_ENTER_PVP_COMBAT);

    for (TeamId flagTeam : { TEAM_ALLIANCE, TEAM_HORDE })
    {
        uint32 const standSlot = flagTeam == TEAM_ALLIANCE ? OBJECT_FLAG_ALLIANCE : OBJECT_FLAG_HORDE;
        if (player->GetTeamId() != flagTeam && GetFlagState(flagTeam) == FLAG_STATE_ON_BASE &&
            BgObjects[standSlot] == gameObject->GetGUID())
        {
            SpawnBGObject(standSlot, RESPAWN_ONE_DAY);
            PickUpFlag(player, flagTeam);
            player->StartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_SPELL_TARGET,
                flagTeam == TEAM_ALLIANCE ? SPELL_ALLIANCE_FLAG_PICKED : SPELL_HORDE_FLAG_PICKED);

            if (GetFlagState(GetOtherTeamId(flagTeam)) != FLAG_STATE_ON_BASE)
            {
                _bgEvents.RescheduleEvent(EVENT_BOTH_FLAGS_KEPT10, FocusedAssaultTime);
                _bgEvents.RescheduleEvent(EVENT_BOTH_FLAGS_KEPT15, BrutalAssaultTime);
            }
            return;
        }
    }

    if (player->IsMounted())
    {
        player->Dismount();
        player->RemoveAurasByType(SPELL_AURA_MOUNTED);
    }

    for (TeamId flagTeam : { TEAM_ALLIANCE, TEAM_HORDE })
    {
        uint32 const droppedEntry = flagTeam == TEAM_ALLIANCE ? GO_FLAG_DROPPED_ALLIANCE : GO_FLAG_DROPPED_HORDE;
        if (GetFlagState(flagTeam) != FLAG_STATE_ON_GROUND || !player->IsWithinDistInMap(gameObject, 10.0f) ||
            gameObject->GetEntry() != droppedEntry)
            continue;

        SetDroppedFlagGUID(ObjectGuid::Empty, flagTeam);
        if (player->GetTeamId() == flagTeam)
            ReturnFlag(player, flagTeam);
        else
        {
            PickUpFlag(player, flagTeam);
            if (uint32 assaultSpellId = GetAssaultSpellId())
                player->CastSpell(player, assaultSpellId, true);
        }
        return;
    }
}

void BattlegroundAkhenCityRuins::RemovePlayer(Player* player)
{
    if (GetFlagPickerGUID(TEAM_ALLIANCE) == player->GetGUID() || GetFlagPickerGUID(TEAM_HORDE) == player->GetGUID())
        EventPlayerDroppedFlag(player);
}

void BattlegroundAkhenCityRuins::UpdateFlagState(TeamId teamId, uint8 value)
{
    _flagState[teamId] = value;
    UpdateWorldState(teamId == TEAM_ALLIANCE ? WORLD_STATE_BATTLEGROUND_WS_FLAG_STATE_HORDE :
        WORLD_STATE_BATTLEGROUND_WS_FLAG_STATE_ALLIANCE, value);
}

void BattlegroundAkhenCityRuins::HandleAreaTrigger(Player* /*player*/, uint32 /*trigger*/)
{
}

bool BattlegroundAkhenCityRuins::SetupBattleground()
{
    if (sBattlegroundMgr->IsBGWeekend(GetBgTypeID(true)))
    {
        _honorWinKills = 3;
        _honorEndKills = 4;
    }
    else
    {
        _honorWinKills = 1;
        _honorEndKills = 2;
    }

    auto addPlaced = [this](uint32 slot, uint32 entry, Placement const& at)
    {
        return AddObject(slot, entry, at.X, at.Y, at.Z, at.O, 0, 0, std::sin(at.O / 2.0f), std::cos(at.O / 2.0f),
            RESPAWN_IMMEDIATELY);
    };

    addPlaced(OBJECT_GATE_ALLIANCE, GO_GATE_ALLIANCE, AllianceGate);
    addPlaced(OBJECT_GATE_HORDE, GO_GATE_HORDE, HordeGate);
    addPlaced(OBJECT_FLAG_ALLIANCE, GO_FLAG_STAND_ALLIANCE, AllianceStand);
    addPlaced(OBJECT_FLAG_HORDE, GO_FLAG_STAND_HORDE, HordeStand);

    for (uint32 i = OBJECT_GATE_ALLIANCE; i < OBJECT_MAX; ++i)
        if (!BgObjects[i])
        {
            LOG_ERROR("sql.sql", "BattlegroundAkhenCityRuins: object slot {} not spawned, battleground not created.", i);
            return false;
        }

    GraveyardStruct const* allianceGraveyard = sGraveyard->GetGraveyard(GRAVEYARD_FIELD_ALLIANCE);
    GraveyardStruct const* hordeGraveyard = sGraveyard->GetGraveyard(GRAVEYARD_FIELD_HORDE);
    if (!allianceGraveyard || !hordeGraveyard)
    {
        LOG_ERROR("sql.sql", "BattlegroundAkhenCityRuins: graveyard {} or {} missing, battleground not created.",
            uint32(GRAVEYARD_FIELD_ALLIANCE), uint32(GRAVEYARD_FIELD_HORDE));
        return false;
    }

    if (!AddSpiritGuide(SPIRIT_ALLIANCE, allianceGraveyard->x, allianceGraveyard->y, allianceGraveyard->z,
            AllianceSpiritFacing, TEAM_ALLIANCE) ||
        !AddSpiritGuide(SPIRIT_HORDE, hordeGraveyard->x, hordeGraveyard->y, hordeGraveyard->z, HordeSpiritFacing,
            TEAM_HORDE))
    {
        LOG_ERROR("sql.sql", "BattlegroundAkhenCityRuins: failed to spawn spirit guides, battleground not created.");
        return false;
    }

    return true;
}

void BattlegroundAkhenCityRuins::Init()
{
    Battleground::Init();

    _bgEvents.Reset();
    _flagKeepers[TEAM_ALLIANCE].Clear();
    _flagKeepers[TEAM_HORDE].Clear();
    _droppedFlagGUID[TEAM_ALLIANCE].Clear();
    _droppedFlagGUID[TEAM_HORDE].Clear();
    _flagState[TEAM_ALLIANCE] = FLAG_STATE_ON_BASE;
    _flagState[TEAM_HORDE] = FLAG_STATE_ON_BASE;
    _lastFlagCaptureTeam = TEAM_NEUTRAL;
}

void BattlegroundAkhenCityRuins::EndBattleground(TeamId winnerTeamId)
{
    RewardHonorToTeam(GetBonusHonorFromKill(_honorWinKills), winnerTeamId);
    RewardHonorToTeam(GetBonusHonorFromKill(_honorEndKills), TEAM_ALLIANCE);
    RewardHonorToTeam(GetBonusHonorFromKill(_honorEndKills), TEAM_HORDE);

    Battleground::EndBattleground(winnerTeamId);
}

void BattlegroundAkhenCityRuins::HandleKillPlayer(Player* player, Player* killer)
{
    if (GetStatus() != STATUS_IN_PROGRESS)
        return;

    EventPlayerDroppedFlag(player);
    Battleground::HandleKillPlayer(player, killer);
}

bool BattlegroundAkhenCityRuins::UpdatePlayerScore(Player* player, uint32 type, uint32 value, bool doAddHonor)
{
    if (!Battleground::UpdatePlayerScore(player, type, value, doAddHonor))
        return false;

    switch (type)
    {
        case SCORE_FLAG_CAPTURES:
            player->UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BG_OBJECTIVE_CAPTURE, OBJECTIVE_CAPTURE_FLAG);
            break;
        case SCORE_FLAG_RETURNS:
            player->UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BG_OBJECTIVE_CAPTURE, OBJECTIVE_RETURN_FLAG);
            break;
    }

    return true;
}

GraveyardStruct const* BattlegroundAkhenCityRuins::GetClosestGraveyard(Player* player)
{
    bool const alliance = player->GetTeamId() == TEAM_ALLIANCE;
    if (GetStatus() == STATUS_IN_PROGRESS)
        return sGraveyard->GetGraveyard(alliance ? GRAVEYARD_FIELD_ALLIANCE : GRAVEYARD_FIELD_HORDE);

    return sGraveyard->GetGraveyard(alliance ? GRAVEYARD_START_ALLIANCE : GRAVEYARD_START_HORDE);
}

void BattlegroundAkhenCityRuins::FillInitialWorldStates(WorldPackets::WorldState::InitWorldStates& packet)
{
    packet.Worldstates.reserve(7);
    packet.Worldstates.emplace_back(WORLD_STATE_BATTLEGROUND_WS_FLAG_CAPTURES_ALLIANCE, GetTeamScore(TEAM_ALLIANCE));
    packet.Worldstates.emplace_back(WORLD_STATE_BATTLEGROUND_WS_FLAG_CAPTURES_HORDE, GetTeamScore(TEAM_HORDE));
    packet.Worldstates.emplace_back(WORLD_STATE_BATTLEGROUND_WS_FLAG_CAPTURES_MAX, MaxTeamScore);
    packet.Worldstates.emplace_back(WORLD_STATE_BATTLEGROUND_WS_STATE_TIMER_ACTIVE,
        GetStatus() == STATUS_IN_PROGRESS ? 1 : 0);
    packet.Worldstates.emplace_back(WORLD_STATE_BATTLEGROUND_WS_STATE_TIMER, GetMatchTime());
    packet.Worldstates.emplace_back(WORLD_STATE_BATTLEGROUND_WS_FLAG_STATE_HORDE, GetFlagState(TEAM_HORDE));
    packet.Worldstates.emplace_back(WORLD_STATE_BATTLEGROUND_WS_FLAG_STATE_ALLIANCE, GetFlagState(TEAM_ALLIANCE));
}

TeamId BattlegroundAkhenCityRuins::GetPrematureWinner()
{
    if (GetTeamScore(TEAM_ALLIANCE) > GetTeamScore(TEAM_HORDE))
        return TEAM_ALLIANCE;

    return GetTeamScore(TEAM_HORDE) > GetTeamScore(TEAM_ALLIANCE) ? TEAM_HORDE : Battleground::GetPrematureWinner();
}

uint32 BattlegroundAkhenCityRuins::GetMatchTime() const
{
    return 1 + (TotalGameTime - GetStartTime()) / (MINUTE * IN_MILLISECONDS);
}

uint32 BattlegroundAkhenCityRuins::GetAssaultSpellId() const
{
    if ((!GetFlagPickerGUID(TEAM_ALLIANCE) && GetFlagState(TEAM_ALLIANCE) != FLAG_STATE_ON_GROUND) ||
        (!GetFlagPickerGUID(TEAM_HORDE) && GetFlagState(TEAM_HORDE) != FLAG_STATE_ON_GROUND) ||
        _bgEvents.HasTimeUntilEvent(EVENT_BOTH_FLAGS_KEPT10))
        return 0;

    return _bgEvents.HasTimeUntilEvent(EVENT_BOTH_FLAGS_KEPT15) ? SPELL_FOCUSED_ASSAULT : SPELL_BRUTAL_ASSAULT;
}

void BattlegroundAkhenCityRuins::RemoveAssaultAuras()
{
    for (TeamId teamId : { TEAM_ALLIANCE, TEAM_HORDE })
        if (Player* player = ObjectAccessor::GetPlayer(FindBgMap(), GetFlagPickerGUID(teamId)))
        {
            player->RemoveAurasDueToSpell(SPELL_FOCUSED_ASSAULT);
            player->RemoveAurasDueToSpell(SPELL_BRUTAL_ASSAULT);
        }
}

void AddSC_BattlegroundAkhenCityRuins()
{
    BattlegroundMgr::bgToQueue[BATTLEGROUND_ACR] = BATTLEGROUND_QUEUE_ACR;
    BattlegroundMgr::queueToBg[BATTLEGROUND_QUEUE_ACR] = BATTLEGROUND_ACR;
    if (!BattlegroundMgr::bgtypeToBattleground.count(BATTLEGROUND_ACR))
        BattlegroundMgr::bgtypeToBattleground[BATTLEGROUND_ACR] = new BattlegroundAkhenCityRuins;
    BattlegroundMgr::bgTypeToTemplate[BATTLEGROUND_ACR] = [](Battleground* bg) -> Battleground*
    {
        return new BattlegroundAkhenCityRuins(*static_cast<BattlegroundAkhenCityRuins*>(bg));
    };

    Player::bgZoneIdToFillWorldStates[ZoneId] = &FillZoneWorldStates;
    GameObject::gameObjectToEventFlag[GO_FLAG_DROPPED_ALLIANCE] = &ClickDroppedFlag;
    GameObject::gameObjectToEventFlag[GO_FLAG_DROPPED_HORDE] = &ClickDroppedFlag;
}
